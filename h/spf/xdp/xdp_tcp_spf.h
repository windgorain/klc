/******************************************************************************
* Copyright (C), Xingang.Li
* Author: Xingang.Li  Version: 1.0
* Date: 2026-09-13
* Description: xdp环境下的一些对tcp报文的常见操作
******************************************************************************/
#ifndef _XDP_TCP_SPF_H_
#define _XDP_TCP_SPF_H_

#include "bpf/ipcsum_bpf.h"
#include "bpf/tcpcsum_bpf.h"

#ifdef __cplusplus
extern "C" {
#endif



static inline int _xdptcp_adjust_2_min_tcp_len(MYBPF_XDP_BUFF_S *ctx)
{
    void *data = (void*)(long)ctx->data;
    void *data_end = (void*)(long)ctx->data_end;
    int data_len = data_end - data;

    if (data_len <= 60) {
        return 0;
    }

    int adjust_len = data_len - 60; 

    if (bpf_xdp_adjust_tail(ctx, 0 - adjust_len) < 0) {
        return -1;
    }

    return 0;
}


static inline int _xdptcp_2_simple_tcp_pkt(MYBPF_XDP_BUFF_S *ctx, TCP_HEAD_S *tcp_hdr, U8 tcp_flag)
{
    U16 sport = tcp_hdr->usSrcPort;
    U16 dport = tcp_hdr->usDstPort;
    U32 seq = tcp_hdr->ulSequence;
    U32 ack = tcp_hdr->ulAckSequence;

    if (TCP_FLAG_IS_SYNACK(tcp_flag)) {
        
        ack = bpf_get_prandom_u32();
    }

    if (_xdptcp_adjust_2_min_tcp_len(ctx) < 0) {
        return -1;
    }

    void *data = (void*)(long)ctx->data;
    void *data_end = (void*)(long)ctx->data_end;

    
    ETHBPF_SwapMac(data);

    
    IP_HEAD_S *ip_hdr = data + sizeof(ETH_HEADER_S);
    ip_hdr->usTotlelen = sizeof(TCP_HEAD_S) + sizeof(IP_HEAD_S);
    ip_hdr->usTotlelen = htons(ip_hdr->usTotlelen);
    IP_SET_HEAD_LEN(ip_hdr, sizeof(*ip_hdr));
    IPBPF_SwapIP(ip_hdr);
    IPBPF_Checksum(ip_hdr);

    
    U32 pkt_ack = ntohl(seq) + 1;
    tcp_hdr = (void*)(ip_hdr + 1);
    TCPBPF_BuildHeader(tcp_hdr, ip_hdr->unSrcIp.uiIp, ip_hdr->unDstIp.uiIp,
            dport, sport, tcp_flag, ack, htonl(pkt_ack));

    
    void *payload = (void*)(tcp_hdr + 1);
    if (payload < data_end) {
        memset(payload, 0, data_end - payload);
    }

    return 0;
}



static inline int XDPTCP_SendSynAck(MYBPF_XDP_BUFF_S *ctx, TCP_HEAD_S *tcp_hdr)
{
    if (! TCP_FLAG_IS_SYN(tcp_hdr->ucFlag)) {
        return -1;
    }

    return _xdptcp_2_simple_tcp_pkt(ctx, tcp_hdr, TCP_FLAG_SYN | TCP_FLAG_ACK);
}



static inline int XDPTCP_SendRst(MYBPF_XDP_BUFF_S *ctx, TCP_HEAD_S *tcp_hdr)
{
    return _xdptcp_2_simple_tcp_pkt(ctx, tcp_hdr, TCP_FLAG_RST);
}

#ifdef __cplusplus
}
#endif
#endif
