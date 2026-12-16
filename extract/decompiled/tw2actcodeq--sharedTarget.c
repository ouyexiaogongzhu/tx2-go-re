// assumes: go_internal_amd64 at 6 calls with inferred arguments
uint64_t main_sharedTarget() {
    extern uint64_t g_bf6530, g_bf6558, g_bf6618;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_62f5d9;
        v2 = unknown_r14_62f5d9;
        v3 = unknown_rbp_62f5d9;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v4 = main_getText(g_bf6530) /* arguments inferred */;
    uint64_t v6;
    uint64_t v5 = strings_TrimSpace(v4, &rbx=v6) /* arguments inferred */;
    uint64_t v7 = v1 - 0x10;
    *(uint64_t*)v7 = v5;
    uint64_t v8 = v1 - 0x18;
    *(uint64_t*)v8 = v6;
    uint64_t v9;
    main_getText(g_bf6558, &rbx=v9) /* arguments inferred */;
    if (*(uint64_t*)v8 == 0) {
        if (g_bf6618 != 0) main_setText(g_bf6618, &g_6a2612, 0x21) /* arguments inferred */;
        return 0;
    }
    if (v9 != 0) return *(uint64_t*)v7;
    if (g_bf6618 != 0) main_setText(g_bf6618, &g_69f91e, 0x1b) /* arguments inferred */;
    return 0;
}
