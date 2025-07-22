#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
AI 기반 보행 이벤트 예측 (TensorRT + 확률 정교화)
"""

import lcm
import time
import numpy as np
from collections import deque
from joblib import load
import sys
import tensorrt as trt
import pycuda.driver as cuda
import pycuda.autoinit
import torch
import torch.nn.functional as F
import os
sys.path.append(os.path.abspath(os.path.join(os.path.dirname(__file__), '../../lcm')))
from lcm_header import SensingData as InputMsg  # 입력 메시지 타입
from lcm_header import AI as OutputMsg          # 출력 메시지 타입

# 12개 IMU 센서 피처 인덱스 정의 (2~13번 인덱스)
FEATURE_INDICES = list(range(2, 14))
WINDOW_SIZE = 20  # 슬라이딩 윈도우 길이

# Sigmoid 기반 선명화 함수 (sharpness 조절 가능)
def sharpen(x, threshold=0.7, sharpness=15):
    return 1 / (1 + np.exp(-sharpness * (x - threshold)))

# Others 확률 선명화 및 전체 확률 정규화
def normalize_event_probs(event_probs_raw, threshold=0.7, sharpness=15):
    event_keys = [k for k in event_probs_raw if k != "Others"]
    event_stack = np.stack([event_probs_raw[k] for k in event_keys], axis=1)
    raw_sum = np.sum(event_stack, axis=1)
    raw_others = np.clip(1 - raw_sum, 0, 1)
    p_others = sharpen(raw_others, threshold, sharpness)
    event_total = 1.0 - p_others
    normed = {}
    for i, key in enumerate(event_keys):
        normed[key] = (event_stack[:, i] / (raw_sum + 1e-6)) * event_total
    normed["Others"] = p_others
    return normed

# Phase 확률로부터 Event 확률을 계산
def extract_event_probs_from_phases(phase_probs):
    RHS = phase_probs[:, 0]
    LTO = phase_probs[:, 1]
    LHS = phase_probs[:, 2]
    RTO = phase_probs[:, 3]
    # 다음 시점으로 이동
    RHS_next = np.roll(RHS, -1)
    LTO_next = np.roll(LTO, -1)
    LHS_next = np.roll(LHS, -1)
    RTO_next = np.roll(RTO, -1)
    event_raw = {
        "LTO": np.minimum(RHS, LTO_next),
        "LHS": np.minimum(LTO, LHS_next),
        "RTO": np.minimum(LHS, RTO_next),
        "RHS": np.minimum(RTO, RHS_next)
    }
    return normalize_event_probs(event_raw)

# 실시간 보행 예측 클래스
class RealTimeGaitPredictor:
    def __init__(self, engine_path: str, scaler_path: str):
        self.scaler = load(scaler_path)  # StandardScaler 로드
        TRT_LOGGER = trt.Logger(trt.Logger.WARNING)
        with open(engine_path, 'rb') as f:
            runtime = trt.Runtime(TRT_LOGGER)
            engine = runtime.deserialize_cuda_engine(f.read())
        self.context = engine.create_execution_context()
        self.outFile = open("gaitProb.out", "w")

        # LCM 초기화 및 메시지 구독
        self.set_time = True
        self.lc = lcm.LCM()
        self.lc.subscribe('MSG_SENSINGDATA', self._handle_input)
        self.start_time = 0.0
        self._last_ai_ts = None
        self.buffer = deque(maxlen=WINDOW_SIZE)  # 슬라이딩 윈도우 버퍼

    def close(self):
        if self.outFile:
            self.outFile.close()

    # LCM 메시지를 받아서 추론하는 콜백 함수
    def _handle_input(self, channel, data):
        if self.set_time == True:
            self.start_time = time.perf_counter()
            self.set_time = False

        msg = InputMsg.decode(data)
        current_ts = msg.Timestamp[0]
        if current_ts == self._last_ai_ts:
            return
        self._last_ai_ts = current_ts
        features = np.array([msg.DataSet[i] for i in FEATURE_INDICES], dtype=np.float32)

        # 일부 축에 대해 부호 정리
        features[6] = -features[6]
        features[8] = -features[8]
        features[9] = -features[9]
        features[11] = -features[11]

        self.buffer.append(features)
        sensing_time = msg.Timestamp[0]

        # 버퍼가 충분히 쌓였을 경우 추론 수행
        if len(self.buffer) == WINDOW_SIZE:
            window = np.stack(self.buffer, axis=0)        # (20,12)
            window_T = window.T                           # (12,20)
            scaled_T = self.scaler.transform(window_T)    # 정규화
            inp = scaled_T.reshape((1, 12, 20))            # 입력 형태 변환

            # GPU 메모리 할당 및 복사
            d_input = cuda.mem_alloc(inp.nbytes)
            d_output = cuda.mem_alloc(np.empty((1, 4), dtype=np.float32).nbytes)
            cuda.memcpy_htod(d_input, inp.astype(np.float32))

            # TensorRT 추론 실행
            self.context.execute_v2([int(d_input), int(d_output)])

            output = np.empty((1, 4), dtype=np.float32)
            cuda.memcpy_dtoh(output, d_output)

            # 로짓 → 확률 → 이벤트 추출 및 정규화
            probs = F.softmax(torch.from_numpy(output), dim=1).cpu().numpy()  # (1,4)
            # print(f"Sent: Lhs:{probs[0,2]:.2f}, Lto:{probs[0,1]:.2f}, Rhs:{probs[0,0]:.2f}, Rto:{probs[0,3]:.2f}")

            # 확률 벡터 → 원핫 벡터
            one_hot = np.zeros_like(probs)
            one_hot[0, np.argmax(probs)] = 1

            # 출력
            #print(f"Lhs:{one_hot[0,2]:.0f}, Lto:{one_hot[0,1]:.0f}, Rhs:{one_hot[0,0]:.0f}, Rto:{one_hot[0,3]:.0f}")
            self.outFile.write(f"Lhs:{one_hot[0,2]:.0f}, Lto:{one_hot[0,1]:.0f}, Rhs:{one_hot[0,0]:.0f}, Rto:{one_hot[0,3]:.0f}" + "\n")

            event_probs = extract_event_probs_from_phases(probs)
            final = np.stack([event_probs[k] for k in ["Others","RHS","LTO","LHS","RTO"]], axis=1)[0]
            final = np.round(final, 4)

            # LCM 메시지 생성 및 송신
            out = OutputMsg()
            order = [3, 2, 1, 4, 0]
            for out_idx, src_idx in enumerate(order):
                out.Probability[out_idx] = final[src_idx]
            out.Timestamp[0] = sensing_time
            out.Timestamp[1] = int((time.perf_counter() - self.start_time)* 1000)
            # self.lc.publish('MSG_AI', out.encode())

            # print(f"Sent: Lhs:{final[0]}%, lto:{final[1]}%, rhs:{final[2]}%, Rto:{final[3]}%, other:{final[4]}% ")

    # LCM 메시지 수신 루프
    def run(self):
        print("▶ run() 진입: LCM 메시지 수신 대기 중…")
        while True:
            self.lc.handle()

# 실행 엔트리 포인트
if __name__ == '__main__':
    # 경로 수정 필요함
    ENGINE_PATH = 'aiEngine/best_cnn_sckikt_model.engine'
    SCALER_PATH = 'aiEngine/scaler.pkl'
    p = RealTimeGaitPredictor(ENGINE_PATH, SCALER_PATH)
    try:
        p.run()
    finally:
        p.close()
    