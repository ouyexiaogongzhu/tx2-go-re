// assumes: go_internal_amd64 at 3 calls with inferred arguments
uint64_t main_spLoadFor(uint64_t rax, uint64_t rbx) {
    uint64_t v7;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_795c20 + 8);
        v4 = *(uint64_t*)(unknown_rsp_795c20 + 0x10);
        v1 = unknown_rsp_795c20;
        v2 = unknown_r14_795c20;
        v3 = unknown_rbp_795c20;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v6 = v1 + 0x10;
    *(uint64_t*)v6 = v4;
    if (v5 != 8) {
        v7 = (v4 == 1) ? (uint64_t)&g_7fb5e1 : (uint64_t)&g_7fb5e5;
    } else if (v4 == 1) {
        v7 = (uint64_t)&g_7fb5e1;
    } else {
        v7 = (uint64_t)&g_7fb6e5;
    }
    uint64_t v8 = main_spLoadTag(v7, 4) /* arguments inferred */;
    if (v8 != 0) return v8;
    return main_spLoadTag((uint64_t)(*(uint64_t*)v6 == 1 ? (uint64_t)&g_7fb5e1 : (uint64_t)&g_7fb5e5), 4, (uint64_t)&g_7fb5e1) /* arguments inferred */;
}
