/******************************************************************************
* Copyright (C), Xingang.Li
* Author: Xingang.Li  Version: 1.0
* Date: 2026-09-11
* Description: 
******************************************************************************/
#ifndef _UDPCSUM_BPF_H_
#define _UDPCSUM_BPF_H_

#ifdef __cplusplus
extern "C" {
#endif



static inline void UDPBPF_ChangeIP(IP_HEAD_S *ip_hdr, UDP_HEAD_S *udp_hdr, U32 new_sip, U32 new_dip)
{
    udp_hdr->usCrc = 0; 
    IPBPF_ChangeIP(ip_hdr, new_sip, new_dip);
}


#ifdef __cplusplus
}
#endif
#endif 
