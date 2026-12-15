// assumes: go_internal_amd64 at 13 calls with inferred arguments
uint64_t tx2_internal_console_init() {
    extern uint32_t g_19d7cc0;
    extern uint64_t g_197e290, g_197e2a0, g_197e2a8, g_197e298;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_4e42af;
        v2 = unknown_r14_4e42af;
        v3 = unknown_rbp_4e42af;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v4 = runtime_newobject(&g_c83360) /* arguments inferred */;
    uint64_t v5 = v1 - 0x20;
    *(uint64_t*)v5 = v4;
    *(uint64_t*)(v4 + 0x18) = 0xc;
    if (g_19d7cc0 != 0) {
        uint64_t v6 = runtime_gcWriteBarrierCX(v4) /* arguments inferred */;
        runtime_gcWriteBarrier(v6) /* arguments inferred */;
    } else {
        *(uint64_t*)(v4 + 0x10) = (uint64_t)&g_cd8e4b;
        g_197e290 = v4;
    }
    uint64_t v7 = runtime_newobject(&g_c97920) /* arguments inferred */;
    if (g_19d7cc0 != 0) {
        v7 = runtime_gcWriteBarrierCX(v7) /* arguments inferred */;
    } else {
        *(uint64_t*)(v7 + 0x18) = *(uint64_t*)v5;
    }
    *(uint64_t*)(v7 + 0x10) = 0x12;
    *(uint64_t*)(v7 + 8) = (uint64_t)&g_ce1e68;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrier(v7) /* arguments inferred */;
    } else {
        g_197e2a0 = v7;
    }
    uint64_t v8 = v1 - 0x10;
    *(uint64_t*)v8 = g_197e290;
    uint64_t v9 = runtime_newobject(&g_c97920) /* arguments inferred */;
    if (g_19d7cc0 != 0) {
        v9 = runtime_gcWriteBarrierCX(v9) /* arguments inferred */;
    } else {
        *(uint64_t*)(v9 + 0x18) = *(uint64_t*)v8;
    }
    *(uint64_t*)(v9 + 0x10) = 0x12;
    *(uint64_t*)(v9 + 8) = (uint64_t)&g_ce22c4;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrier(v9) /* arguments inferred */;
    } else {
        g_197e2a8 = v9;
    }
    uint64_t v10 = v1 - 0x18;
    *(uint64_t*)v10 = g_197e290;
    uint64_t v11 = runtime_newobject(&g_c97920) /* arguments inferred */;
    if (g_19d7cc0 != 0) {
        v11 = runtime_gcWriteBarrierCX(v11) /* arguments inferred */;
    } else {
        *(uint64_t*)(v11 + 0x18) = *(uint64_t*)v10;
    }
    *(uint64_t*)(v11 + 0x10) = 0xe;
    *(uint64_t*)(v11 + 8) = (uint64_t)&g_cdb1d0;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrier(v11) /* arguments inferred */;
    } else {
        g_197e298 = v11;
    }
    return v11;
}
