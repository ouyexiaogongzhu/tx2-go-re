// assumes: go_internal_amd64 at 3 calls with inferred arguments
uint64_t tx2_internal_worldclock_SetStartMs(uint64_t rax) {
    extern uint32_t g_19d77f8;
    extern uint64_t g_19d7800;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint128_t v5 = xmm15;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_821718 + 8);
        v1 = unknown_rsp_821718;
        v2 = unknown_r14_821718;
        v3 = unknown_rbp_821718;
        v5 = unknown_xmm15_821718;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v6 = v1 - 0x10;
    *(uint64_t*)v6 = 0;
    uint64_t v7 = v1 - 0x29;
    *(uint8_t*)v7 = 0;
    uint32_t v8 = g_19d77f8;
    bool v9 = v8 == 0;
    g_19d77f8 = v9 ? 1 : v8;
    if (!v9) {
        uint64_t v10 = v1 - 0x28;
        *(uint64_t*)v10 = v4;
        sync___Mutex__lockSlow(&g_19d77f8, (0x19d77f8 & 0xffffffffffffff00) | v9, v4) /* arguments inferred */;
        v4 = *(uint64_t*)v10;
        v5 = unknown_xmm15_8216b2;
    }
    uint64_t v11 = v1 - 0x20;
    *(uint128_t*)v11 = v5;
    *(uint64_t*)v11 = (uint64_t)tx2_internal_worldclock_SetStartMs_func1 /* 0x821740 */;
    *(uint64_t*)(v1 - 0x18) = (uint64_t)&g_19d77f8;
    *(uint64_t*)v6 = v11;
    g_19d7800 = v4;
    *(uint8_t*)v7 = 0;
    uint64_t v12 = *(uint64_t*)(*(uint64_t*)v6);
    return ((uint64_t (*)())v12)(v12) /* arguments inferred */;
}
