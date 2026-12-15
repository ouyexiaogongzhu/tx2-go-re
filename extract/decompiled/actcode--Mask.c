// assumes: go_internal_amd64 at 3 calls with inferred arguments
uint64_t tx2_internal_actcode_Mask(uint64_t rax, uint64_t rbx) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_7d4186 + 8);
        v5 = *(uint64_t*)(unknown_rsp_7d4186 + 0x10);
        v1 = unknown_rsp_7d4186;
        v2 = unknown_r14_7d4186;
        v3 = unknown_rbp_7d4186;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v6 = v1 + 8;
    *(uint64_t*)v6 = v4;
    if ((int64_t)v5 <= 8) return;
    *(uint64_t*)(v1 + 0x10) = v5;
    *(uint64_t*)v6 = v4;
    uint64_t v7 = strings_Repeat(&g_100ff50, 1, v5 - 8) /* arguments inferred */;
    return runtime_concatstring3(0, *(uint64_t*)v6, 4, v7) /* arguments inferred */;
}
