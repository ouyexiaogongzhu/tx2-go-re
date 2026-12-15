// assumes: go_internal_amd64 at 3 calls with inferred arguments
uint64_t tx2_internal_worldclock_Reset() {
    extern uint32_t g_19d77f8;
    extern uint64_t g_19d7800;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint128_t v4 = xmm15;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_8215ef;
        v2 = unknown_r14_8215ef;
        v3 = unknown_rbp_8215ef;
        v4 = unknown_xmm15_8215ef;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = v1 - 0x10;
    *(uint64_t*)v5 = 0;
    uint64_t v6 = v1 - 0x21;
    *(uint8_t*)v6 = 0;
    uint32_t v7 = g_19d77f8;
    bool v8 = v7 == 0;
    g_19d77f8 = v8 ? 1 : v7;
    if (!v8) {
        sync___Mutex__lockSlow(&g_19d77f8, 1, (0x19d77f8 & 0xffffffffffffff00) | v8) /* arguments inferred */;
        v4 = unknown_xmm15_82158b;
    }
    uint64_t v9 = v1 - 0x20;
    *(uint128_t*)v9 = v4;
    *(uint64_t*)v9 = (uint64_t)tx2_internal_worldclock_Reset_func1 /* 0x821600 */;
    *(uint64_t*)(v1 - 0x18) = (uint64_t)&g_19d77f8;
    *(uint64_t*)v5 = v9;
    g_19d7800 = 0;
    *(uint8_t*)v6 = 0;
    uint64_t v10 = *(uint64_t*)(*(uint64_t*)v5);
    return ((uint64_t (*)())v10)(v10) /* arguments inferred */;
}
