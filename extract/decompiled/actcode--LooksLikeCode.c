// assumes: go_internal_amd64 at 2 calls with inferred arguments
uint64_t tx2_internal_actcode_LooksLikeCode(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    int64_t v5 = rbx;
    uint64_t v6 = rcx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_7d40e3 + 8);
        v5 = *(uint64_t*)(unknown_rsp_7d40e3 + 0x10);
        v6 = *(uint64_t*)(unknown_rsp_7d40e3 + 0x18);
        v1 = unknown_rsp_7d40e3;
        v2 = unknown_r14_7d40e3;
        v3 = unknown_rbp_7d40e3;
    }
    uint64_t v7 = v1 - 0x30;
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v8 = v1 + 8;
    *(uint64_t*)v8 = v4;
    if (v5 != v6) return 0;
    *(uint64_t*)v8 = v4;
    uint64_t v9 = v1 + 0x10;
    *(uint64_t*)v9 = v5;
    uint64_t v10 = 0;
    while (v5 > (int64_t)v10) {
        uint64_t v11 = v1 - 0x10;
        *(uint64_t*)v11 = v10;
        uint8_t v12 = *(uint8_t*)(v4 + v10);
        *(uint64_t*)v7 = (uint64_t)&g_cfb115;
        *(uint64_t*)(v1 - 0x28) = 0x20;
        *(uint8_t*)(v1 - 0x20) = v12;
        internal_bytealg_IndexByteString(v4, (uint64_t)&g_cfb115, v10) /* arguments inferred */;
        if ((int64_t)*(uint64_t*)(v1 - 0x18) < 0) return 0;
        v10 = *(uint64_t*)v11 + 1;
        v4 = *(uint64_t*)v8;
        v5 = *(uint64_t*)v9;
    }
    return 1;
}
