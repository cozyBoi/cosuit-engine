#!/usr/bin/env bash
# run.sh

# 1) AI 스크립트와 test_merge 스크립트를 백그라운드로 실행
python3 AI_Engine.py &

# 2) 10초 대기
sleep 12

# 3) rule_base, merge, input 실행
./Rule_Base_Engine &
./Judgement_Engine &

sleep 1

wait
#chmod +x Rule_Base_Engine Judgement_Engine Sensing test_merge.py AI_Engine.py
#chmod +x run.sh