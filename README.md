# LCM 설치
```
sudo apt update
sudo apt install libglib2.0-dev
git clone https://github.com/lcm-proj/lcm.git
cd lcm
mkdir build
cd build
cmake ..
make -j4
sudo make install
```

# 실행방법
```
sh compile.sh
```

# 테스트 방법
* can 예약
* canInterface.json의 value에 맞추어 setupCan.sh 변경 필요
* 모든 모듈 시작
```
sh startAll.sh
```
* main 프로그램 실행
* 인터페이스 명 json을 매개변수로 넘김
```
build/cosuit_engine json/canConfig.json json/motorConfig.json
```
* 백그라운드에서 동작 중인 모듈들 반드시 종료
```
sh stopAll.sh
```