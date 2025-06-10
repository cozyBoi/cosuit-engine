import time
import lcm
from send_4 import gait_phase
from send_5 import ground_slope

def main():
    lc = lcm.LCM()

    # 모든 모듈 메시지 publish
    gp = gait_phase()
    gs = ground_slope()
    
    gp.timestamp = int(time.time() * 1_000_000) 
    gp.isGround = 1
    gp.isHS = 0
    gp.isLeftFoot = 1
    gp.isUp = 0

    gs.timestamp = int(time.time() * 1_000_000)
    gs.isGround = 1
    gs.isUp = 0

    lc.publish("GAIT_PHASE", gp.encode())
    lc.publish("GROUND_SLOPE", gs.encode())

    print("[AI Module] send gait phase, ground slope success!")

if __name__ == "__main__":
    main()
