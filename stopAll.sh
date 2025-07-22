#!/bin/bash

# Judgement_Engine
first_python_pid=$(ps -ef | grep '[J]udgement' | awk 'NR==1 {print $2}')
if [ -n "$first_python_pid" ]; then
    echo "Killing python PID: $first_python_pid"
    kill -9 $first_python_pid
fi

# Rule_Base_Engine
first_python_pid=$(ps -ef | grep '[R]ule' | awk 'NR==1 {print $2}')
if [ -n "$first_python_pid" ]; then
    echo "Killing python PID: $first_python_pid"
    kill -9 $first_python_pid
fi

# motorMock
first_mock_pid=$(ps -ef | grep '[m]otorMock' | awk 'NR==1 {print $2}')
if [ -n "$first_mock_pid" ]; then
    echo "Killing Mock PID: $first_mock_pid"
    kill -9 $first_mock_pid
fi

# sensorMock
first_mock_pid=$(ps -ef | grep '[s]ensorMock' | awk 'NR==1 {print $2}')
if [ -n "$first_mock_pid" ]; then
    echo "Killing Mock PID: $first_mock_pid"
    kill -9 $first_mock_pid
fi

# sensorMock
first_mock_pid=$(ps -ef | grep '[A]I_Engine' | awk 'NR==1 {print $2}')
if [ -n "$first_mock_pid" ]; then
    echo "Killing Mock PID: $first_mock_pid"
    kill -9 $first_mock_pid
fi