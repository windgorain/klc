
IF_NAME=eth0
if [ "$1" ];then
    IF_NAME=$1
fi

sudo tc qdisc add dev ${IF_NAME} clsact
sudo tc filter add dev ${IF_NAME} egress bpf direct-action obj tc_egress_evob_ev_klc.o sec tc
sudo tc filter show dev ${IF_NAME} egress

