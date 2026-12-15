// assumes: go_internal_amd64 at 4 calls with inferred arguments
uint64_t tx2_internal_actcode___Manager__Bind(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rsi;
    uint64_t v5 = rdi;
    uint64_t v6 = rcx;
    uint64_t v7 = rbx;
    uint64_t v8 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v8;
        *(uint64_t*)(v1 + 0x10) = v7;
        *(uint64_t*)(v1 + 0x18) = v6;
        *(uint64_t*)(v1 + 0x20) = v5;
        *(uint64_t*)(v1 + 0x28) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v8 = *(uint64_t*)(unknown_rsp_7d61ab + 8);
        v7 = *(uint64_t*)(unknown_rsp_7d61ab + 0x10);
        v6 = *(uint64_t*)(unknown_rsp_7d61ab + 0x18);
        v5 = *(uint64_t*)(unknown_rsp_7d61ab + 0x20);
        v4 = *(uint64_t*)(unknown_rsp_7d61ab + 0x28);
        v1 = unknown_rsp_7d61ab;
        v2 = unknown_r14_7d61ab;
        v3 = unknown_rbp_7d61ab;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v9 = v1 + 0x28;
    *(uint64_t*)v9 = v4;
    uint64_t v10 = v1 + 0x20;
    *(uint64_t*)v10 = v5;
    uint64_t v11 = v1 + 0x18;
    *(uint64_t*)v11 = v6;
    uint64_t v12 = v1 + 0x10;
    *(uint64_t*)v12 = v7;
    uint64_t v13 = v1 + 8;
    *(uint64_t*)v13 = v8;
    uint64_t v14;
    strings_TrimSpace(v7, v6, v6, v5, v4, &rbx=v14) /* arguments inferred */;
    if (v14 != 0) {
        return tx2_internal_store___Db__SetAccountActCode(*(uint64_t*)(*(uint64_t*)v13), *(uint64_t*)v12, *(uint64_t*)v11, *(uint64_t*)v10, *(uint64_t*)v9) /* arguments inferred */;
    }
    return fmt_Errorf(&g_cf1f1a, 0x1a, 0, 0, 0) /* arguments inferred */;
}
