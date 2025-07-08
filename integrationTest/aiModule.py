import time
import lcm
from motor import lcm_event
from sensor import lcm_imu
from sensor import imu_data
import csv
import time

output_file = open("received_data.csv", "w", newline='')
csv_writer = csv.writer(output_file)

# 헤더 쓰기
csv_writer.writerow([
    "timestamp",
    "shank_acc_x", "shank_acc_y", "shank_acc_z",
    "shank_roll", "shank_pitch", "shank_yaw",
    "shank_gyro_x", "shank_gyro_y", "shank_gyro_z",
    "thigh_acc_x", "thigh_acc_y", "thigh_acc_z",
    "thigh_roll", "thigh_pitch", "thigh_yaw",
    "thigh_gyro_x", "thigh_gyro_y", "thigh_gyro_z"
])

def imu_handler(channel, data):
    msg = lcm_imu.decode(data)

    row = [
        msg.timestamp,
        msg.left_shank.acc_x, msg.left_shank.acc_y, msg.left_shank.acc_z,
        msg.left_shank.roll, msg.left_shank.pitch, msg.left_shank.yaw,
        msg.left_shank.gyro_x, msg.left_shank.gyro_y, msg.left_shank.gyro_z,

        msg.left_thigh.acc_x, msg.left_thigh.acc_y, msg.left_thigh.acc_z,
        msg.left_thigh.roll, msg.left_thigh.pitch, msg.left_thigh.yaw,
        msg.left_thigh.gyro_x, msg.left_thigh.gyro_y, msg.left_thigh.gyro_z
    ]

    csv_writer.writerow(row)

lc = lcm.LCM()
subscription = lc.subscribe("SENSOR", imu_handler)

try:
    while True:
        lc.handle()

        # 주기적으로 publish (예: 0.09초 주기)
        pubData = lcm_event()
        pubData.event[0] = 1
        pubData.event[1] = 1
        pubData.event[2] = 1
        pubData.event[3] = 1

        lc.publish("JUDGEMENT_RESULT", pubData.encode())
        print("Published JUDGEMENT_RESULT!")
        time.sleep(0.09)
except KeyboardInterrupt:
    print("Exiting...")
finally:
    output_file.close()