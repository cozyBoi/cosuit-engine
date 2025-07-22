sh integrationTest/setupCan.sh
aiEngine/bin/Rule_Base_Engine &
aiEngine/bin/Judgement_Engine &
python3.10 aiEngine/src/AI_Engine.py &
build/motorMock &
build/sensorMock integrationTest/left.csv integrationTest/right.csv