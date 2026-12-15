// assumes: go_internal_amd64 at 4 calls with inferred arguments
uint64_t tx2_internal_worldclock_Authoritative() {
    extern uint8_t g_19d6c09;
    extern uint32_t g_19d77f8;
    extern uint64_t g_19d77e8, g_19d77f0;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint128_t v4 = xmm15;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_820d23;
        v2 = unknown_r14_820d23;
        v3 = unknown_rbp_820d23;
        v4 = unknown_xmm15_820d23;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = v1 - 0x10;
    *(uint64_t*)v5 = 0;
    uint64_t v6 = v1 - 0x31;
    *(uint8_t*)v6 = 0;
    uint64_t v7 = v1 - 0x30;
    *(uint64_t*)v7 = 0;
    uint64_t v8 = v1 - 0x28;
    *(uint64_t*)v8 = 0;
    uint64_t v9 = v1 - 0x32;
    *(uint8_t*)v9 = 0;
    uint32_t v10 = g_19d77f8;
    bool v11 = v10 == 0;
    g_19d77f8 = v11 ? 1 : v10;
    if (!v11) {
        sync___Mutex__lockSlow(&g_19d77f8, 1, (0x19d77f8 & 0xffffffffffffff00) | v11) /* arguments inferred */;
        v4 = unknown_xmm15_820c41;
    }
    uint64_t v12 = v1 - 0x20;
    *(uint128_t*)v12 = v4;
    *(uint64_t*)v12 = (uint64_t)tx2_internal_worldclock_Authoritative_func1 /* 0x820d40 */;
    *(uint64_t*)(v1 - 0x18) = (uint64_t)&g_19d77f8;
    *(uint64_t*)v5 = v12;
    *(uint8_t*)v6 = 1;
    if (g_19d6c09 == 0) {
        *(uint64_t*)v7 = 0;
        *(uint64_t*)v8 = 0;
        *(uint8_t*)v9 = 0;
        *(uint8_t*)v6 = 0;
        uint64_t v13 = *(uint64_t*)(*(uint64_t*)v5);
        ((uint64_t (*)())v13)(v13) /* arguments inferred */;
        return *(uint64_t*)v7;
    }
    uint64_t v14 = g_19d77f0;
    *(uint64_t*)v7 = g_19d77e8;
    *(uint64_t*)v8 = v14;
    *(uint8_t*)v9 = 1;
    *(uint8_t*)v6 = 0;
    uint64_t v15 = *(uint64_t*)(*(uint64_t*)v5);
    ((uint64_t (*)())v15)(v15) /* arguments inferred */;
    return *(uint64_t*)v7;
}
