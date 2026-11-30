/******************************************************************************
* Copyright (C), Xingang.Li
* Author: Xingang.Li  Version: 1.0
* Date: 2026-09-11
* Description: 
******************************************************************************/
#ifndef _TCPCSUM_BPF_H_
#define _TCPCSUM_BPF_H_

#include "ipcsum_bpf.h"
#include "checksum_bpf.h"

#ifdef __cplusplus
extern "C" {
#endif


static inline void TCPBPF_ChangeIP(IP_HEAD_S *ip_hdr, TCP_HEAD_S *tcp_hdr, U32 new_sip, U32 new_dip)
{
    U32 new_ip[2];

    new_ip[0] = new_sip;
    new_ip[1] = new_dip;

    tcp_hdr->usCrc = CHKSUMBPF_Change((void*)&ip_hdr->unSrcIp, 4, (void*)new_ip, 4, tcp_hdr->usCrc);
    IPBPF_ChangeIP(ip_hdr, new_sip, new_dip);
}

static inline void TCPBPF_Checksum(TCP_HEAD_S *tcp_hdr, U32 sip, U32 dip)
{
    tcp_hdr->usCrc = 0;
    tcp_hdr->usCrc = CHKSUMBPF_TcpCheckSum(tcp_hdr, TCP_HEAD_LEN(tcp_hdr), sip, dip);
}


static inline void TCPBPF_BuildHeaderNoCrc(OUT void *buf, U16 src_port, U16 dst_port, U8 tcp_flag, U32 seq, U32 ack)
{
    TCP_HEAD_S *tcph = buf;

    tcph->usSrcPort = src_port;
    tcph->usDstPort = dst_port;
    tcph->ulSequence = seq;
    tcph->ulAckSequence = ack;
    tcph->ucFlag = tcp_flag;
    tcph->usWindow = htons(64240);
    tcph->usCrc = 0;
    tcph->usUrg = 0;
    tcph->ucHeadLenAndOther = 0;
    TCP_SET_HEAD_LEN(tcph, sizeof(TCP_HEAD_S));
}


static inline void TCPBPF_BuildHeader(OUT void *buf, U32 sip, U32 dip, U16 src_port, U16 dst_port,
        U8 tcp_flag, U32 seq, U32 ack)

{
    TCP_HEAD_S *tcph = buf;

    TCPBPF_BuildHeaderNoCrc(buf, src_port, dst_port, tcp_flag, seq, ack);
    tcph->usCrc = CHKSUMBPF_TcpCheckSum(tcph, sizeof(TCP_HEAD_S), sip, dip);
}

#ifdef __cplusplus
}
#endif
#endif 
