// assumes: go_internal_amd64 at 9 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void tx2_internal_server___Server__startDiagTimer(uint64_t rax) {
    extern uint8_t g_19d6b92;
    extern uint32_t g_19d7cc0;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_9d410e + 8);
        v1 = unknown_rsp_9d410e;
        v2 = unknown_r14_9d410e;
        v3 = unknown_rbp_9d410e;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = v1 + 8;
    *(uint64_t*)v5 = v4;
    uint64_t v6 = tx2_internal_config_EnvInt(&g_cd7788, 0xb, 0x1388) /* arguments inferred */;
    if (g_19d6b92 == 0 || (int64_t)v6 <= 0) {
        tx2_internal_logg___Logger__Info(*(uint64_t*)(*(uint64_t*)v5), &g_d2da01, 0x53) /* arguments inferred */;
        return;
    }
    *(uint64_t*)(v1 - 0x20) = v6;
    uint64_t v7 = v1 - 0x18;
    *(uint128_t*)v7 = unknown_xmm15_9d400e;
    uint64_t v8 = runtime_convT64(v6) /* arguments inferred */;
    *(uint64_t*)v7 = (uint64_t)&g_c42360;
    *(uint64_t*)(v1 - 0x10) = v8;
    uint64_t v9 = fmt_Sprintf(&g_d56a57, 0xa6, v7, 1, 1) /* arguments inferred */;
    uint64_t v10;
    tx2_internal_logg___Logger__Info(*(uint64_t*)(*(uint64_t*)v5), v9, &rbx=v10) /* arguments inferred */;
    uint64_t *v11 = (uint64_t *)runtime_newobject(&g_c6f440, /*?*/ v10) /* arguments inferred */;
    *v11 = (uint64_t)tx2_internal_server___Server__startDiagTimer_func1 /* 0x9d4120 */;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierDX(v11) /* arguments inferred */;
    } else {
        v11[1] = *(uint64_t*)v5;
    }
    tx2_internal_server___Server__startTicker(/* unknown arguments */);
}
