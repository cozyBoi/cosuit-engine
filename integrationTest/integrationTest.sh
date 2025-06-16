sh setupCan.sh
sh startCosuitEngine.sh
sh startModules.sh
# sleep 2 && kill $(ps -ef | grep cosuit | grep -v grep | awk '{print $2}')