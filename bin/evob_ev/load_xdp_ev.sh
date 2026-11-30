
IF_NAME=eth0
if [ "$1" ];then
    IF_NAME=$1
fi

sudo ip link set dev ${IF_NAME} xdp obj xdp_evob_ev_klc.o sec xdp
#sudo ip link set dev ${IF_NAME} xdpgeneric obj xdp_evob_ev_klc.o sec xdp

