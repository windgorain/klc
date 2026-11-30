/******************************************************************************
* Copyright (C), Xingang.Li
* Author: Xingang.Li  Version: 1.0
* Date: 2026-11-29
* Description: 
******************************************************************************/
#ifndef _KLC_SYM_ROUTE_H_
#define _KLC_SYM_ROUTE_H_

#ifdef __cplusplus
extern "C" {
#endif

typedef struct flowi4 {
    U8 data[80];
}KLC_FLOWI4_S;

typedef struct rtable {
    U8 data[128];
}KLC_RTABLE_S;

struct dst_entry;

static inline KLC_FLOWI4_STRUCT_INFO_S * klc_get_flowi4_struct_info(void)
{
    static KLC_FLOWI4_STRUCT_INFO_S info = {0};

    if (info.struct_size) {
        return &info;
    }

    int (*fn)(void *info) = ulc_sys_get_sym("klc_get_flowi4_struct_info");
    if (fn) {
        fn(&info);
    }

    if (info.struct_size == 0) {
        return NULL;
    }

    return &info;
}

static inline int klc_flowi4_set_saddr(KLC_FLOWI4_S *f, U32 ip)
{
    KLC_FLOWI4_STRUCT_INFO_S *info = klc_get_flowi4_struct_info();
    if (! info) {
        return -1;
    }

    U32 *ptr = (void*)f + info->saddr_off;
    *ptr = ip;
    return 0;
}

static inline int klc_flowi4_set_daddr(KLC_FLOWI4_S *f, U32 ip)
{
    KLC_FLOWI4_STRUCT_INFO_S *info = klc_get_flowi4_struct_info();
    if (! info) {
        return -1;
    }

    U32 *ptr = (void*)f + info->daddr_off;
    *ptr = ip;
    return 0;
}

static inline int klc_flowi4_set_proto(KLC_FLOWI4_S *f, U8 ip_proto)
{
    KLC_FLOWI4_STRUCT_INFO_S *info = klc_get_flowi4_struct_info();
    if (! info) {
        return -1;
    }

    U8 *ptr = (void*)f + info->flowic_proto_off;
    *ptr = ip_proto;
    return 0;
}

static inline int klc_flowi4_set_sport(KLC_FLOWI4_S *f, U16 port)
{
    KLC_FLOWI4_STRUCT_INFO_S *info = klc_get_flowi4_struct_info();
    if (! info) {
        return -1;
    }

    U16 *ptr = (void*)f + info->fl4_sport_off;
    *ptr = port;
    return 0;
}

static inline int klc_flowi4_set_dport(KLC_FLOWI4_S *f, U16 port)
{
    KLC_FLOWI4_STRUCT_INFO_S *info = klc_get_flowi4_struct_info();
    if (! info) {
        return -1;
    }

    U16 *ptr = (void*)f + info->fl4_dport_off;
    *ptr = port;
    return 0;
}

KLC_RTABLE_S * ip_route_output_flow(struct net *net, struct flowi4 *flp4, const struct sock *sk)
{
    static void * (*ip_route_output_flow_fn)(void*, void*, const void*) = NULL;
    if (! ip_route_output_flow_fn) { 
        ip_route_output_flow_fn = ulc_sys_get_sym("ip_route_output_flow");
        if (! ip_route_output_flow_fn) {
            return NULL;
        }
    }

    if (klc_is_sys32()) {
        U64 p1 = (U32)(long)net; p1 |= (((U64)(long)flp4) << 32);
        void * (*ip_route_output_flow_fn32)(U64, const void *) = (void*)ip_route_output_flow_fn;
        return ip_route_output_flow_fn32(p1, sk);
    } else {
        return ip_route_output_flow_fn(net, flp4, sk);
    }
}

void dst_release(void *dst)
{
    static void (*dst_release_fn)(void*) = NULL;

    if (! dst_release_fn) { 
        dst_release_fn = ulc_sys_get_sym("dst_release");
        if (! dst_release_fn) {
            return;
        }
    }

    dst_release_fn(dst);
}

#ifdef __cplusplus
}
#endif
#endif 
