// assumes: go_internal_amd64 at 6 calls with inferred arguments
uint64_t main_openBrowser(uint64_t rax, uint64_t rbx) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_87fdc2 + 8);
        v4 = *(uint64_t*)(unknown_rsp_87fdc2 + 0x10);
        v1 = unknown_rsp_87fdc2;
        v2 = unknown_r14_87fdc2;
        v3 = unknown_rbp_87fdc2;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v6 = v1 + 0x10;
    *(uint64_t*)v6 = v4;
    uint64_t v7 = v1 + 8;
    *(uint64_t*)v7 = v5;
    time_Sleep(0x17d78400, v4) /* arguments inferred */;
    uint64_t v8 = v1 - 0x28;
    *(uint128_t*)v8 = unknown_xmm15_87fd07;
    uint64_t v9 = v1 - 0x18;
    *(uint128_t*)v9 = unknown_xmm15_87fd07;
    *(uint64_t*)v8 = (uint64_t)&g_90acb0;
    *(uint64_t*)(v1 - 0x20) = 0x1b;
    *(uint64_t*)v9 = *(uint64_t*)v7;
    *(uint64_t*)(v1 - 0x10) = *(uint64_t*)v6;
    uint64_t v10 = os_exec_Command(&g_8f6867, 8, v8, 2, 2) /* arguments inferred */;
    uint64_t v11 = os_exec___Cmd__Start(v10) /* arguments inferred */;
    if (v11 == 0) return v11;
    uint64_t v12 = v1 - 0x38;
    *(uint128_t*)v12 = unknown_xmm15_87fd60;
    uint64_t v13 = runtime_convTstring(*(uint64_t*)v7, *(uint64_t*)v6) /* arguments inferred */;
    *(uint64_t*)v12 = (uint64_t)&g_8a0de0;
    *(uint64_t*)(v1 - 0x30) = v13;
    return log_Printf(&g_913fac, 0x30, v12, 1, 1) /* arguments inferred */;
}
