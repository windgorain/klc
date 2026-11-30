
IF_NAME=eth0
if [ "$1" ];then
    IF_NAME=$1
fi

sudo ip link set dev ${IF_NAME} xdp off
#sudo ip link set dev ${IF_NAME} xdpgeneric off

