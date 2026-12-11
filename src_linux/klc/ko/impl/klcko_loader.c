/******************************************************************************
* Copyright (C), Xingang.Li
* Author:      Xingang.Li  Version: 1.0
* Description:
******************************************************************************/
#include "klcko_impl.h"
#include "ko/ko_nl.h"
#include "ko/ko_utl.h"
#include "klc/klc_nl_def.h"
#include "utl/spf_ioctl_lib.h"
#include "utl/spf_loader.h"
#include "utl/spf_bare_def.h"
#include "utl/spf_hookpoint_def.h"
#include "utl/arch_utl.h"
#include "klcko_bpf_helper.h"
#include "klcko_bare.h"
#include "klcko_loader.h"

static SPF_BARE_S g_klcko_bare;
static SPF_LOADER_S *g_spf_ctrl = NULL;

static int _klcko_loader_load_bare(KLC_LOAD_BARE_NL_S *d)
{
    int ret;
    SPF_PARAM_S p = {0};

    ret = KLC_LoadBare(d->data, d->len, NULL, &g_klcko_bare);
    if (ret < 0) {
        return ret;
    }

    p.p[0] = (long)d->data;
    KLC_RunBareMain(&g_klcko_bare, &p);

    g_spf_ctrl = (void*)(long)p.bpf_ret;
    if (! g_spf_ctrl) {
        KO_Print("Can't get spf ctrl \n");
        return KO_ERR_FAIL;
    }

    return 0;
}

static int _klcko_loader_load_spf(KLC_LOAD_SPF_NL_S *d)
{
    SPF_LOADER_PARAM_S p = {0};
    FILE_MEM_S m;

    if (! g_spf_ctrl) {
        KO_Print("Klc not ready\n");
        return KO_ERR_NOT_READY;
    }

    m.data = d->data;
    m.len = d->data_len;

    p.m = &m;
    p.group_name = d->group_name;
    p.instance = d->instance;
    p.filename = d->filename;
    p.flag = d->flag;
    p.maps_fds = d->maps_fd;
    p.map_count = d->map_count;

    if (g_spf_ctrl->load_instance(&p) < 0) {
        return KO_ERR_FAIL;
    }

    return 0;
}

static int _klcko_loader_unload_instance(KLC_GROUP_INSTANCE_NL_S *d)
{
    SPF_GROUP_INSTANCE_MATCH_S gi = {0};

    if (! g_spf_ctrl) {
        KO_Print("Klc not ready\n");
        return KO_ERR_NOT_READY;
    }
    
    if (d->instance[0] == '\0') {
        g_spf_ctrl->unload_group_all_instance(d->group_name);
        return 0;
    }

    gi.match_instance_prefix = d->match_instance_prefix;
    gi.group_name = d->group_name;
    gi.instance = d->instance;

    return g_spf_ctrl->unload_instance(&gi);
}

static void _klcko_loader_fini(void)
{
    if (! g_spf_ctrl) {
        return;
    }

    g_spf_ctrl->finit();
    g_spf_ctrl = NULL;

    KLC_UnloadBare(&g_klcko_bare);
}

static int _klcko_spf_do_cmd(char *group_name, int argc, U64 *argv, OUT void *reply, int reply_size)
{
    SPF_PROG_RUN_S r = {0};
    SPF_PARAM_S p = {0};

    if (! g_spf_ctrl) {
        KO_Print("Klc not ready\n");
        return KO_ERR_NOT_READY;
    }

    p.p[0] = argc;
    p.p[1] = (long)argv;
    p.p[2] = (long)reply;
    p.p[3] = reply_size;
    p.p[4] = (long)group_name;

    r.type = SPF_HP_CMD;
    r.param = &p;

    return g_spf_ctrl->run_hookpoint(&r);
}

static int _klcko_loader_attach_gw(KLC_ATTACH_GW_NL_S *d)
{
    return g_spf_ctrl->attach_gw(d->group_name, d->sub_gw, d->to_gw, d->slot);
}

static int _klcko_loader_detach_gw(KLC_DETACH_GW_NL_S *d)
{
    return g_spf_ctrl->detach_gw(d->group_name, d->from_gw, d->slot);
}

static int _klcko_loader_run_cmd(KLC_SPF_CMD_NL_S *d, OUT char *reply, int reply_size, OUT int *reply_len)
{
    U64 argv64[KLC_SPF_CMD_ARGC_MAX + 2]; 
    int i, ret;
    
    if (d->argc > KLC_SPF_CMD_ARGC_MAX) {
        KO_Print("argc count exceed \n");
        return KO_ERR_BAD_PARAM;
    }

    argv64[0] = (LONG)d->instance;

    for (i=0; i<d->argc; i++) {
        argv64[i+1] = (LONG)d->argv[i];
    }

    argv64[d->argc + 1] = 0;

    if (reply_size > 0) {
        reply[0] = '\0';
    }

    ret = _klcko_spf_do_cmd(d->group_name, d->argc + 1, argv64, reply, reply_size);

    if (reply) {
        *reply_len = strlen(reply);
    }

    return ret;
}

static int _klcko_loader_ioctl(KLC_LOADER_IOCTL_S *d, OUT void *reply, int reply_size, OUT int *reply_len)
{
    SPF_IOCTL_S io = {0};
    int len;

    if (! g_spf_ctrl) {
        KO_Print("Klc not ready\n");
        return KO_ERR_NOT_READY;
    }

    io.in_data = d->in_data;
    io.out_data = reply;
    io.in_data_len = d->in_data_len;
    io.out_data_size = reply_size;

    len = g_spf_ctrl->loader_ioctl(d->cmd, &io);
    if (len > 0) {
        *reply_len = len;
    }

    return len;
}

static int _klcko_module_ioctl(KLC_MODULE_IOCTL_S *d, OUT void *reply, int reply_size, OUT int *reply_len)
{
    SPF_IOCTL_S io = {0};
    SPF_PROG_IOCTL_S io_d = {0};
    int len;

    if (! g_spf_ctrl) {
        KO_Print("Klc not ready\n");
        return KO_ERR_NOT_READY;
    }

    io.in_data = d->in_data;
    io.out_data = reply;
    io.in_data_len = d->in_data_len;
    io.out_data_size = reply_size;

    io_d.match_prefix = d->match_prefix;
    io_d.group_name = d->group_name;
    io_d.instance = d->instance;
    io_d.cmd = d->cmd;
    io_d.ioctl = &io;

    len = g_spf_ctrl->module_ioctl(&io_d);
    if (len > 0) {
        *reply_len = len;
    }

    return len;
}

static int _klcko_load_nl_do(int cmd, void *data, int data_len, OUT void *reply, int reply_size, OUT int *reply_len)
{
    if (! capable(CAP_SYS_ADMIN)) {
        return KO_ERR_NEED_ROOT;
    }

    if (cmd == KLC_NL_LOAD_BARE) {
        return _klcko_loader_load_bare(data);
    } else if (cmd == KLC_NL_LOAD_SPF) {
        return _klcko_loader_load_spf(data);
    } else if (cmd == KLC_NL_UNLOAD_INSTANCE) {
        return _klcko_loader_unload_instance(data);
    } else if (cmd == KLC_NL_SPF_RUN_CMD) {
        return _klcko_loader_run_cmd(data, reply, reply_size, reply_len);
    } else if (cmd == KLC_NL_LOADER_IOCTL) {
        return _klcko_loader_ioctl(data, reply, reply_size, reply_len);
    } else if (cmd == KLC_NL_MODULE_IOCTL) {
        return _klcko_module_ioctl(data, reply, reply_size, reply_len);
    } else if (cmd == KLC_NL_ATTACH_GW) {
        return _klcko_loader_attach_gw(data);
    } else if (cmd == KLC_NL_DETACH_GW) {
        return _klcko_loader_detach_gw(data);
    }

    return KO_ERR_BAD_PARAM;
}

int KlcKoLoad_Init(void)
{
    return KlcKoNl_Reg(KLC_NL_TYPE_LOADER, _klcko_load_nl_do);
}

void KlcKoLoad_Fini(void)
{
    KlcKoNl_Reg(KLC_NL_TYPE_LOADER, NULL);
    _klcko_loader_fini();
}

