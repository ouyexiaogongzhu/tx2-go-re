// assumes: go_internal_amd64 at 3 calls with inferred arguments
uint64_t main_atoi(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    uint64_t v6 = rcx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_5225a7 + 8);
        v5 = *(uint64_t*)(unknown_rsp_5225a7 + 0x10);
        v6 = *(uint64_t*)(unknown_rsp_5225a7 + 0x18);
        v1 = unknown_rsp_5225a7;
        v2 = unknown_r14_5225a7;
        v3 = unknown_rbp_5225a7;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 8) = v4;
    if (v5 == 0) return v6;
    uint64_t v7 = v1 - 0x10;
    *(uint64_t*)v7 = v6;
    uint64_t v9;
    uint64_t v8 = strings_TrimSpace(v4, v5, v6, &rbx=v9) /* arguments inferred */;
    uint64_t v11;
    uint64_t v10 = strconv_Atoi(v8, /*?*/ v9, &rbx=v11) /* arguments inferred */;
    if (v11 == 0) return v10;
    return *(uint64_t*)v7;
}
