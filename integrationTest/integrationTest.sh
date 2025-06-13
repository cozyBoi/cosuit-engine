sudo modprobe vcan
sudo ip link add dev vcan0 type vcan
sudo ip link set up vcan0
sudo ip link add dev vcan1 type vcan
sudo ip link set up vcan1
sudo ip link add dev vcan2 type vcan
sudo ip link set up vcan2
sudo ip link add dev vcan3 type vcan
sudo ip link set up vcan3
sh startCosuitEngine.sh
sh startModules.sh
# sleep 2 && kill $(ps -ef | grep cosuit | grep -v grep | awk '{print $2}')