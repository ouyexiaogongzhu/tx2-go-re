// assumes: go_internal_amd64 at 4 calls with inferred arguments
uint64_t main_envInt(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rcx;
    uint64_t v6 = rbx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v6;
        *(uint64_t*)(v1 + 0x18) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_5289a1 + 8);
        v6 = *(uint64_t*)(unknown_rsp_5289a1 + 0x10);
        v5 = *(uint64_t*)(unknown_rsp_5289a1 + 0x18);
        v1 = unknown_rsp_5289a1;
        v2 = unknown_r14_5289a1;
        v3 = unknown_rbp_5289a1;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 8) = v4;
    uint64_t v7 = v1 - 0x10;
    *(uint64_t*)v7 = v5;
    uint64_t v9;
    uint64_t v8 = os_Getenv(v4, v6, v5, &rbx=v9) /* arguments inferred */;
    uint64_t v11;
    uint64_t v10 = strings_TrimSpace(v8, /*?*/ v9, &rbx=v11) /* arguments inferred */;
    if (v11 == 0) return *(uint64_t*)v7;
    uint64_t v13;
    uint64_t v12 = strconv_Atoi(v10, &rbx=v13) /* arguments inferred */;
    if (v13 != 0) return *(uint64_t*)v7;
    return v12;
}
