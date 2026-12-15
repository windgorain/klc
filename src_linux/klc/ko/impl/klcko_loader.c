/******************************************************************************
* Copyright (C), Xingang.Li
* Author:      Xingang.Li  Version: 1.0
* Description:
******************************************************************************/
#include "klcko_impl.h"
#include "ko/ko_nl.h"
#include "ko/ko_utl.h"
#include "klc/klc_nl_def.h"
#include "utl/spf_ctl_def.h"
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

    if (g_spf_ctrl) {
        KO_ErrPrint("Load bare failed. An other bare has loaded. \n");
        return KO_ERR_EXIST;
    }

    ret = KLC_LoadBare(d->data, d->len, NULL, &g_klcko_bare);
    if (ret < 0) {
        return ret;
    }

    p.p[0] = (long)d->data;
    KLC_RunBareMain(&g_klcko_bare, &p);

    g_spf_ctrl = (void*)(long)p.bpf_ret;
    if (! g_spf_ctrl) {
        KO_ErrPrint("Can't get spf ctrl \n");
        return KO_ERR_FAIL;
    }

    return 0;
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
    SPF_RUN_HOOKPOINT_S r = {0};
    SPF_PARAM_S p = {0};

    if (! g_spf_ctrl) {
        KO_ErrPrint("Klc not ready\n");
        return KO_ERR_NOT_READY;
    }

    p.p[0] = argc;
    p.p[1] = (long)argv;
    p.p[2] = (long)reply;
    p.p[3] = reply_size;
    p.p[4] = (long)group_name;

    r.type = SPF_HP_CMD;
    r.param = &p;

    return g_spf_ctrl->spf_ctl(SPF_CTL_RUN_HOOKPOINT, &r);
}

static int _klcko_loader_run_cmd(KLC_SPF_CMD_NL_S *d, OUT char *reply, int reply_size, OUT int *reply_len)
{
    U64 argv64[KLC_SPF_CMD_ARGC_MAX + 2]; 
    int i, ret;
    
    if (d->argc > KLC_SPF_CMD_ARGC_MAX) {
        KO_ErrPrint("argc count exceed \n");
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

static int _klcko_loader_scmd(void *in, int in_len, OUT void *out, int out_size, OUT int *out_len)
{
    int len;

    if (! g_spf_ctrl) {
        KO_ErrPrint("Klc not ready\n");
        return KO_ERR_NOT_READY;
    }

    len = g_spf_ctrl->spf_sctl(in, in_len, out, out_size);
    if (len >= 0) {
        *out_len = len;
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
    } else if (cmd == KLC_NL_SPF_SCMD) {
        return _klcko_loader_scmd(data, data_len, reply, reply_size, reply_len);
    } else if (cmd == KLC_NL_SPF_RUN_CMD) {
        return _klcko_loader_run_cmd(data, reply, reply_size, reply_len);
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

