import time
import lcm
from motor import lcm_event
from sensor import lcm_imu
import csv

# 수신 개수 카운터
received_count = 0

# 왼쪽 CSV 파일 준비
left_file = open("left_received.csv", "w", newline='')
left_writer = csv.writer(left_file)
left_writer.writerow([
    "timestamp",
    "shank_acc_x", "shank_acc_y", "shank_acc_z",
    "shank_roll", "shank_pitch", "shank_yaw",
    "shank_gyro_x", "shank_gyro_y", "shank_gyro_z",
    "thigh_acc_x", "thigh_acc_y", "thigh_acc_z",
    "thigh_roll", "thigh_pitch", "thigh_yaw",
    "thigh_gyro_x", "thigh_gyro_y", "thigh_gyro_z"
])

# 오른쪽 CSV 파일 준비
right_file = open("right_received.csv", "w", newline='')
right_writer = csv.writer(right_file)
right_writer.writerow([
    "timestamp",
    "shank_acc_x", "shank_acc_y", "shank_acc_z",
    "shank_roll", "shank_pitch", "shank_yaw",
    "shank_gyro_x", "shank_gyro_y", "shank_gyro_z",
    "thigh_acc_x", "thigh_acc_y", "thigh_acc_z",
    "thigh_roll", "thigh_pitch", "thigh_yaw",
    "thigh_gyro_x", "thigh_gyro_y", "thigh_gyro_z"
])

def imu_handler(channel, data):
    global received_count
    msg = lcm_imu.decode(data)

    received_count += 1
    print(f"[AI RECEIVE] {received_count} packets received.")

    # Left data
    left_row = [
        msg.timestamp,
        msg.left_shank.acc_x, msg.left_shank.acc_y, msg.left_shank.acc_z,
        msg.left_shank.roll, msg.left_shank.pitch, msg.left_shank.yaw,
        msg.left_shank.gyro_x, msg.left_shank.gyro_y, msg.left_shank.gyro_z,
        msg.left_thigh.acc_x, msg.left_thigh.acc_y, msg.left_thigh.acc_z,
        msg.left_thigh.roll, msg.left_thigh.pitch, msg.left_thigh.yaw,
        msg.left_thigh.gyro_x, msg.left_thigh.gyro_y, msg.left_thigh.gyro_z
    ]
    left_writer.writerow(left_row)

    # Right data
    right_row = [
        msg.timestamp,
        msg.right_shank.acc_x, msg.right_shank.acc_y, msg.right_shank.acc_z,
        msg.right_shank.roll, msg.right_shank.pitch, msg.right_shank.yaw,
        msg.right_shank.gyro_x, msg.right_shank.gyro_y, msg.right_shank.gyro_z,
        msg.right_thigh.acc_x, msg.right_thigh.acc_y, msg.right_thigh.acc_z,
        msg.right_thigh.roll, msg.right_thigh.pitch, msg.right_thigh.yaw,
        msg.right_thigh.gyro_x, msg.right_thigh.gyro_y, msg.right_thigh.gyro_z
    ]
    right_writer.writerow(right_row)

lc = lcm.LCM()
subscription = lc.subscribe("SENSOR", imu_handler)

try:
    while True:
        lc.handle()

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
    left_file.close()
    right_file.close()
