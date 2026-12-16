// assumes: go_internal_amd64 at 3 calls with inferred arguments
uint64_t main_pickSeal() {
    extern uint64_t g_18dad90, g_18dad98, g_18dada0, g_18dae58, g_18dae50, g_18e5200;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_7a022e;
        v2 = unknown_r14_7a022e;
        v3 = unknown_rbp_7a022e;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5;
    uint64_t v4 = main_pickFace(g_18dad90, g_18dad98, g_18dada0, &rbx=v5) /* arguments inferred */;
    uint64_t v6 = g_18dae58;
    uint64_t v7 = g_18dae50;
    if (v6 == 0) return v4;
    *(uint64_t*)(v1 - 0x30) = v5;
    uint64_t v8 = v1 - 0x20;
    *(uint64_t*)v8 = v6;
    uint64_t v9 = v1 - 0x18;
    *(uint64_t*)v9 = v4;
    int64_t v10 = 0;
    while (true) {
        uint64_t v11 = v1 - 0x28;
        *(uint64_t*)v11 = v10;
        uint64_t v12 = v1 - 0x10;
        *(uint64_t*)v12 = v7;
        if ((uint8_t)strings_EqualFold(v4) /* arguments inferred */ != 0) break;
        v10 = *(uint64_t*)v11 + 1;
        if ((int64_t)*(uint64_t*)v8 <= v10) return *(uint64_t*)v9;
        v7 = *(uint64_t*)v12 + 0x10;
        v4 = *(uint64_t*)v9;
    }
    return g_18e5200;
}
