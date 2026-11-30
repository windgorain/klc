
IF_NAME=eth0
if [ "$1" ];then
    IF_NAME=$1
fi

sudo tc filter del dev ${IF_NAME} egress
sudo tc qdisc del dev ${IF_NAME} clsact

