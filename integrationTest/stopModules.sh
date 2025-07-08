#!/bin/bash

# 가장 첫 번째 python 프로세스를 죽이기
first_python_pid=$(ps -ef | grep '[p]ython' | awk 'NR==1 {print $2}')
if [ -n "$first_python_pid" ]; then
    echo "Killing python PID: $first_python_pid"
    kill -9 $first_python_pid
fi

# 가장 첫 번째 Mock 프로세스를 죽이기
first_mock_pid=$(ps -ef | grep '[M]ock' | awk 'NR==1 {print $2}')
if [ -n "$first_mock_pid" ]; then
    echo "Killing Mock PID: $first_mock_pid"
    kill -9 $first_mock_pid
fi