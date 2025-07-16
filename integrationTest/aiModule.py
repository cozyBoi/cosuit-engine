#!/usr/bin/env python3
# -*- coding: utf-8 -*-

import torch
import torch.nn as nn
import numpy as np
import pandas as pd
import torch.nn.functional as F
import time
import psutil
import lcm
from motor import lcm_event
from sensor import lcm_imu

#-------------------------------------------------------------------------------------------------------------------------#
class CustomSeqWeightedAttention(nn.Module):
    def __init__(self, input_dim):
        super(CustomSeqWeightedAttention, self).__init__()
        self.attention = nn.Linear(input_dim, 1)

    def forward(self, x):
        # x: (batch_size, sequence_length, features)
        if x.size(-1) != self.attention.in_features:
            raise ValueError(
                f"Input feature size {x.size(-1)} does not match attention expected size {self.attention.in_features}"
            )

        attn_weights = F.softmax(self.attention(x), dim=1)  # (batch_size, sequence_length, 1)
        context_vector = torch.sum(attn_weights * x, dim=1)  # (batch_size, features)
        return context_vector, attn_weights

class CNNBiLSTMGRUWithAttention(nn.Module):
    def __init__(self, input_dim, conv_filters, lstm_units, num_classes, dropout=0.5):
        super(CNNBiLSTMGRUWithAttention, self).__init__()

        # Conv1D
        self.conv1d = nn.Conv1d(
            in_channels=input_dim,
            out_channels=conv_filters,
            kernel_size=2,   #best - 5
            stride=1,
            padding=1       #best - 2
        )
        self.maxpool = nn.MaxPool1d(kernel_size=2, stride=2)

        # Flatten
        self.flatten = nn.Flatten()

        # LSTM (Backward, unidirectional)
        self.lstm = nn.LSTM(
            input_size=conv_filters,
            hidden_size=lstm_units,
            batch_first=True,
            bidirectional=False  # 단방향 설정
        )

        # GRU (Forward, unidirectional)
        self.gru = nn.GRU(
            input_size=conv_filters,
            hidden_size=lstm_units,
            batch_first=True,
            bidirectional=False  # 단방향 설정
        )

        # Attention
        self.attention = CustomSeqWeightedAttention(input_dim=2 * lstm_units)

        # Fully Connected
        self.fc = nn.Linear(2 * lstm_units, num_classes)
        self.dropout = nn.Dropout(dropout)

    def forward(self, x):
        # Step 1: Conv1D
        x = F.relu(self.conv1d(x))  # (batch_size, conv_filters=64, sequence_length=20)

        # Step 2: MaxPooling1D
        x = self.maxpool(x)  # (batch_size, conv_filters=64, sequence_length=10)

        # Step 3: Flatten
        x = self.flatten(x)  # (batch_size, 640)

        # Step 4: Reshape for RNNs
        batch_size = x.size(0)
        conv_filters = self.conv1d.out_channels
        sequence_length = x.size(1) // conv_filters
        features = conv_filters
        x = x.view(batch_size, sequence_length, features)  # (batch_size, sequence_length, features)

        # Step 5: LSTM (Backward)
        x_reversed = torch.flip(x, dims=[1])  # Reverse the sequence for backward pass
        lstm_out, _ = self.lstm(x_reversed)  # (batch_size, sequence_length, lstm_units)

        # Step 6: GRU (Forward)
        gru_out, _ = self.gru(x)  # (batch_size, sequence_length, lstm_units)

        # Step 7: Concatenate LSTM and GRU outputs
        combined = torch.cat((lstm_out[:, -1, :], gru_out[:, -1, :]), dim=1)  # (batch_size, 2 * lstm_units) -1=마지막 값

        # Step 8: Attention
        context_vector, _ = self.attention(combined.unsqueeze(1))  # (batch_size, 2 * lstm_units)

        # Step 9: Fully Connected Layer
        output = self.fc(self.dropout(context_vector))  # (batch_size, num_classes)

        return output

#-------------------------------------------------------------------------------------------------------------------------#
model = None
device = torch.device("cpu")
def load_model(model_path):
    global model
    global device

    # 모델 정의
    model = CNNBiLSTMGRUWithAttention(
        input_dim=12,       # 입력 피처 수 (센서 데이터 컬럼 개수)
        conv_filters=64,    # Conv1D 필터 수
        lstm_units=800,     # LSTM 및 GRU hidden state 크기
        num_classes=12      # 최종 클래스 개수
    ).to(device)

    # 모델 가중치 로드
    model.load_state_dict(torch.load(model_path, map_location=device))
    model.eval()

def predict(data):
    global device
    # 데이터 텐서로 변환
    segment_tensor = torch.tensor(data, dtype=torch.float32).unsqueeze(0)
    segment_tensor = segment_tensor.permute(0, 2, 1).to(device)  # (1, features, sequence_length)

    # 예측 수행
    with torch.no_grad():
        outputs = model(segment_tensor)
        _, predicted = torch.max(outputs, 1)  # 가장 높은 확률의 클래스 선택
        predictions = predicted.item()
    return predictions
#-------------------------------------------------------------------------------------------------------------------------#
queue = []
def imu_handler(channel, data):
    msg = lcm_imu.decode(data)

    queue.append([msg.left_shank.acc_x, msg.left_shank.acc_y, msg.left_shank.acc_z,
        msg.left_shank.gyro_x, msg.left_shank.gyro_y, msg.left_shank.gyro_z,
        msg.right_shank.acc_x, msg.right_shank.acc_y, msg.right_shank.acc_z,
        msg.right_shank.gyro_x, msg.right_shank.gyro_y, msg.right_shank.gyro_z])
    
    if len(queue) >= 20:
        idx = predict(queue)
        if idx in class_names:
            print("result:", class_names[idx])
        else:
            print(f"Invalid prediction: {idx}")
        # queue.clear()
        del queue[:5]
#-------------------------------------------------------------------------------------------------------------------------#

class_names = {0: "Lv R HS", 1: "Lv L HS", 2: "Lv L TO", 3: "Lv R TO", 
               4: "Stup R HS", 5: "Stup L HS", 6: "Stup L TO", 7: "Stup R TO", 
               8: "Stdn R HS", 9: "Stdn L HS", 10: "Stdn L TO", 11: "Stdn R TO"}  # 예측 클래스 매핑

model_path = 'cnn+att_pretrained_model.pth'

lc = lcm.LCM()
subscription = lc.subscribe("SENSOR", imu_handler)

load_model(model_path)
print("[AI] ready to handle")
try:
    while True:
        lc.handle()
except KeyboardInterrupt:
    print("Exiting...")