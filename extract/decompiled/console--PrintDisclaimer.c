// assumes: go_internal_amd64 at 4 calls with inferred arguments; the return value is not shown: every call in the image (2 sites) overwrites the result registers before reading them
void tx2_internal_console_PrintDisclaimer() {
    extern uint32_t g_19d75f8;
    extern uint64_t g_197dbe8;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint128_t v4 = xmm15;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_4e3d20;
        v2 = unknown_r14_4e3d20;
        v3 = unknown_rbp_4e3d20;
        v4 = unknown_xmm15_4e3d20;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = v1 - 0x10;
    *(uint64_t*)v5 = 0;
    uint64_t v6 = v1 - 0x21;
    *(uint8_t*)v6 = 0;
    uint32_t v7 = g_19d75f8;
    bool v8 = v7 == 0;
    g_19d75f8 = v8 ? 1 : v7;
    if (!v8) {
        sync___Mutex__lockSlow(&g_19d75f8) /* arguments inferred */;
        v4 = unknown_xmm15_4e3cab;
    }
    uint64_t v9 = v1 - 0x20;
    *(uint128_t*)v9 = v4;
    *(uint64_t*)v9 = (uint64_t)tx2_internal_console_PrintDisclaimer_func1 /* 0x4e3d40 */;
    *(uint64_t*)(v1 - 0x18) = (uint64_t)&g_19d75f8;
    *(uint64_t*)v5 = v9;
    *(uint8_t*)v6 = 1;
    uint64_t v10 = os___File__WriteString(g_197dbe8, &g_d67a0c, 0x160) /* arguments inferred */;
    *(uint8_t*)v6 = 0;
    ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v5))(v10) /* arguments inferred */;
}
