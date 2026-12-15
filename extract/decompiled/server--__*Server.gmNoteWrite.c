// assumes: go_internal_amd64 at 4 calls with inferred arguments; the return value is not shown: every call in the image (19 sites) overwrites the result registers before reading them
void tx2_internal_server___Server__gmNoteWrite(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    uint128_t v6 = xmm15;
    uint64_t v7 = rcx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v7;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_9fe5f3 + 8);
        v4 = *(uint64_t*)(unknown_rsp_9fe5f3 + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_9fe5f3 + 0x18);
        v1 = unknown_rsp_9fe5f3;
        v2 = unknown_r14_9fe5f3;
        v3 = unknown_rbp_9fe5f3;
        v6 = unknown_xmm15_9fe5f3;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 0x10) = v4;
    uint64_t v8 = v1 + 8;
    *(uint64_t*)v8 = v5;
    uint64_t v9 = v1 - 0x18;
    *(uint128_t*)v9 = v6;
    uint64_t v10 = runtime_convTstring(v4, v7, v7) /* arguments inferred */;
    *(uint64_t*)v9 = (uint64_t)&g_c42c20;
    *(uint64_t*)(v1 - 0x10) = v10;
    uint64_t v11 = fmt_Sprintf(&g_ce1857, 0x11, v9, 1, 1) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)(*(uint64_t*)v8), v11) /* arguments inferred */;
}
