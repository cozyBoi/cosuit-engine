# 실행방법
```
sh compile.sh
```

# 통합테스트 방법
* can 을 사용할 수 없을 경우 vcan 사용
* CanDriver.hpp 의  #define CAN_PREFIX "can" 를 "vcan" 으로 변경
```
sudo modprobe vcan
sudo ip link add dev vcan0 type vcan
sudo ip link set up vcan0
sudo ip link add dev vcan1 type vcan
sudo ip link set up vcan1
```

* sh compile.sh 를 먼저 실행 후
```
cd integrationTest
sh integrationTest.sh
```