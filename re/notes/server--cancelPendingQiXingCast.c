// assumes: go_internal_amd64 at 7 calls with inferred arguments
uint64_t tx2_internal_server_cancelPendingQiXingCast(uint64_t rax) {
    extern uint32_t g_19d76e0;
    extern uint64_t g_197e478;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint32_t v4 = rax;
    uint128_t v5 = xmm15;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint32_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint32_t*)(unknown_rsp_b16ab5 + 8);
        v1 = unknown_rsp_b16ab5;
        v2 = unknown_r14_b16ab5;
        v3 = unknown_rbp_b16ab5;
        v5 = unknown_xmm15_b16ab5;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v6 = v1 - 0x10;
    *(uint64_t*)v6 = 0;
    uint32_t v7 = v4;
    uint64_t v8 = v1 - 0x34;
    *(uint32_t*)v8 = v7;
    uint64_t v9 = v1 - 0x35;
    *(uint8_t*)v9 = 0;
    uint64_t v10 = v1 - 0x30;
    *(uint64_t*)v10 = 0;
    uint64_t v11 = v1 - 0x36;
    *(uint8_t*)v11 = 0;
    uint64_t v12 = v7;
    uint32_t v13 = g_19d76e0;
    bool v14 = v13 == 0;
    g_19d76e0 = v14 ? 1 : v13;
    if (!v14) {
        sync___Mutex__lockSlow(&g_19d76e0) /* arguments inferred */;
        v12 = *(uint32_t*)v8;
        v5 = unknown_xmm15_b169c0;
    }
    uint64_t v15 = v1 - 0x20;
    *(uint128_t*)v15 = v5;
    *(uint64_t*)v15 = (uint64_t)tx2_internal_server_cancelPendingQiXingCast_func1 /* 0xb16ae0 */;
    *(uint64_t*)(v1 - 0x18) = (uint64_t)&g_19d76e0;
    *(uint64_t*)v6 = v15;
    *(uint8_t*)v9 = 1;
    uint64_t v16 = *(uint64_t*)runtime_mapaccess1_fast32(&g_c57c80, g_197e478, v12) /* arguments inferred */;
    if (v16 == 0) {
        *(uint64_t*)v10 = 0;
        *(uint8_t*)v11 = 0;
        *(uint8_t*)v9 = 0;
        uint64_t v17 = *(uint64_t*)(*(uint64_t*)v6);
        ((uint64_t (*)())v17)(v17) /* arguments inferred */;
        return *(uint64_t*)v10;
    }
    uint64_t v18 = v1 - 0x28;
    *(uint64_t*)v18 = v16;
    runtime_closechan(*(uint64_t*)v16) /* arguments inferred */;
    uint64_t v19 = runtime_mapdelete_fast32(&g_c57c80, g_197e478, *(uint32_t*)v8) /* arguments inferred */;
    *(uint64_t*)v10 = *(uint64_t*)v18;
    *(uint8_t*)v11 = 1;
    *(uint8_t*)v9 = 0;
    ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v6))(v19) /* arguments inferred */;
    return *(uint64_t*)v10;
}
