# 실행방법
```
sh compile.sh
```

# 테스트 방법
* can 예약
* canInterface.json의 value에 맞추어 setupCan.sh 변경 필요
```
cd integrationTest
sh setupCan.sh
```
* main 프로그램 실행
* 인터페이스 명 json을 매개변수로 넘김
```
build/cosuit_engine json/canConfig.json json/motorConfig.json
```
* 또 다른 쉘에서 AI model mock 프로그램 실행
```
cd integrationTest
sh startModules.sh
```
* 또 다른 쉘에서 can데이터 전송
```
cd integrationTest
sh sendArduino.sh
```