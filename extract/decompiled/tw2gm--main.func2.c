// assumes: go_internal_amd64 at 4 calls with inferred arguments
uint64_t main_main_func2() {
    extern uint64_t g_db7b50;
    uint8_t v11;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack(/* unknown arguments */);
        v1 = unknown_rsp_8c94b8;
        v2 = unknown_r14_8c94b8;
        v3 = unknown_rbp_8c94b8;
        v4 = unknown_rdx_8c94b8;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = v1 - 0x18;
    uint64_t v6 = *(uint64_t*)(v4 + 0x10);
    uint64_t v7 = *(uint64_t*)(v4 + 0x18);
    *(uint64_t*)v5 = *(uint64_t*)(v4 + 0x20);
    uint64_t v8;
    uint64_t v9 = net_http___Server__Serve(*(uint64_t*)(v4 + 8), v6, v7, &rbx=v8) /* arguments inferred */;
    if (v9 == 0) return v9;
    if (g_db7b50 == v9) {
        uint64_t v10 = v1 - 0x20;
        *(uint64_t*)v10 = v9;
        *(uint64_t*)(v1 - 0x10) = v8;
        v11 = runtime_ifaceeq(v9) /* arguments inferred */ ^ 1;
        v9 = *(uint64_t*)v10;
    } else {
        v11 = 1;
    }
    if (v11 == 0) return v9;
    return tx2_internal_logg___Logger__Error(*(uint64_t*)v5, &g_9536a4, 0xf, v9) /* arguments inferred */;
}
