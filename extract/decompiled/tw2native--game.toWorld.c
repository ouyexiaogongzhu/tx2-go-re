struct s_79d740_1 {
    uint32_t field_0;
    uint8_t field_4;
};
// assumes: go_internal_amd64 at 6 calls with inferred arguments
uint64_t main___game__toWorld(uint64_t *rax) {
    extern uint32_t g_193bc50;
    uint64_t v10, v11;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t *v4 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = (uint64_t)v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t **)(unknown_rsp_79d920 + 8);
        v1 = unknown_rsp_79d920;
        v2 = unknown_r14_79d920;
        v3 = unknown_rbp_79d920;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t *v5 = v4 + 4 /* 0x20 bytes */;
    struct s_79d740_1 *v6 = (struct s_79d740_1 *)*v5;
    uint64_t *v7 = v4 + 5 /* 0x28 bytes */;
    if (*v7 == 5 && v6->field_0 == 0x6c726f77 && v6->field_4 == 0x64) return;
    *v7 = 5;
    if (g_193bc50 != 0) {
        v4 = (uint64_t *)runtime_gcWriteBarrierDX(v4) /* arguments inferred */;
    } else {
        *v5 = (uint64_t)&g_7fbd2d;
    }
    v4[9] = 0;
    if (g_193bc50 != 0) {
        v4 = (uint64_t *)runtime_gcWriteBarrierDX(v4) /* arguments inferred */;
    } else {
        v4[8] = 0;
    }
    uint64_t v8 = v1 + 8;
    *(uint64_t*)v8 = (uint64_t)v4;
    v4[0x17] = v4[0x14];
    v4[0x18] = v4[0x15];
    v4[0x19] = v4[0x16];
    int64_t v9 = v4[0x13];
    if (v9 <= 3) {
        if (v9 == 1) {
            v10 = (uint64_t)&g_801423;
            v11 = 0xe;
        } else if (v9 == 2) {
            v10 = (uint64_t)&g_801431;
            v11 = 0xe;
        } else if (v9 != 3) {
            v10 = (uint64_t)&g_7fc636;
            v11 = 6;
        } else {
            v10 = (uint64_t)&g_801415;
            v11 = 0xe;
        }
    } else if (v9 <= 5) {
        if (v9 != 4) {
            v10 = (uint64_t)&g_7fc73e;
            v11 = 6;
        } else {
            v10 = (uint64_t)&g_7fc66c;
            v11 = 6;
        }
    } else if (v9 == 6) {
        v10 = (uint64_t)&g_7fc5e8;
        v11 = 6;
    } else if (v9 != 0xe) {
        v10 = (uint64_t)&g_7fc636;
        v11 = 6;
    } else {
        v10 = (uint64_t)&g_7ffd5c;
        v11 = 0xc;
    }
    uint64_t v12 = runtime_concatstring3(0, &g_7ffc9c, 0xc, v10, v11, &g_7fb197, 3) /* arguments inferred */;
    main___game__logf(*(uint64_t*)v8, v12) /* arguments inferred */;
    return main___game__logf(*(uint64_t*)v8, &g_817408, 0x33, 0x8d6420) /* arguments inferred */;
}
