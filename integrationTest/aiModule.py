import time
import lcm
from motor import lcm_event
from sensor import lcm_imu
from sensor import imu_data
import time

flag = True

def my_handler(channel, data):
    global flag
    msg = lcm_imu.decode(data)
    print("Received message on channel \"%s\"" % channel)
    print("   timestamp   = %s" % str(msg.timestamp))
    print("   shank acc_x    = %s" % str(msg.left_shank.acc_x))
    print("   thigh acc_x = %s" % str(msg.left_thigh.acc_x))
    print("")
    flag = False
###

lc = lcm.LCM()
subscription = lc.subscribe("SENSOR", my_handler)

while flag:
    lc.handle()

print("Sleep 0.09 sec")
time.sleep(0.09)
print("Wake up")

pubData = lcm_event()
pubData.event[0] = 1
pubData.event[1] = 1
pubData.event[2] = 1
pubData.event[3] = 1

lc.publish("JUDGEMENT_RESULT", pubData.encode())
print("published!")