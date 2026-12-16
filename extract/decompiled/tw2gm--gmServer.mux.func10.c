struct s_8c6340_1 {
    uint8_t pad_0[0x38];
    uint64_t field_38;
    uint64_t field_40;
};
// assumes: go_internal_amd64 at 3 calls with inferred arguments
uint64_t main___gmServer__mux_func10(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8, uint64_t r9, uint64_t r10) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    uint32_t v6 = rdi;
    uint64_t v7 = rsi;
    uint64_t v8 = r8;
    uint64_t v9 = r9;
    uint64_t v10 = r10;
    uint64_t v11 = rcx;
    uint64_t v12 = rdx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 0x20) = v4;
        *(uint64_t*)(v1 + 0x28) = v5;
        *(uint64_t*)(v1 + 0x30) = v11;
        *(uint32_t*)(v1 + 0x38) = v6;
        *(uint64_t*)(v1 + 0x40) = v7;
        *(uint64_t*)(v1 + 0x48) = v8;
        *(uint64_t*)(v1 + 0x50) = v9;
        *(uint64_t*)(v1 + 0x58) = v10;
        runtime_morestack(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_8c6441 + 0x20);
        v5 = *(uint64_t*)(unknown_rsp_8c6441 + 0x28);
        v11 = *(uint64_t*)(unknown_rsp_8c6441 + 0x30);
        v6 = *(uint32_t*)(unknown_rsp_8c6441 + 0x38);
        v7 = *(uint64_t*)(unknown_rsp_8c6441 + 0x40);
        v8 = *(uint64_t*)(unknown_rsp_8c6441 + 0x48);
        v9 = *(uint64_t*)(unknown_rsp_8c6441 + 0x50);
        v10 = *(uint64_t*)(unknown_rsp_8c6441 + 0x58);
        v1 = unknown_rsp_8c6441;
        v2 = unknown_r14_8c6441;
        v3 = unknown_rbp_8c6441;
        v12 = unknown_rdx_8c6441;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v13 = v1 + 0x20;
    *(uint64_t*)v13 = v4;
    uint64_t v14 = v1 + 0x28;
    *(uint64_t*)v14 = v5;
    uint64_t v15 = v1 + 0x38;
    *(uint32_t*)v15 = v6;
    *(uint64_t*)(v1 + 0x40) = v7;
    *(uint64_t*)(v1 + 0x48) = v8;
    *(uint64_t*)(v1 + 0x50) = v9;
    *(uint64_t*)(v1 + 0x58) = v10;
    struct s_8c6340_1 *v16 = (struct s_8c6340_1 *)*(uint64_t*)(v11 + 0x10);
    uint64_t v17 = *(uint64_t*)(v12 + 8);
    uint64_t v18 = v1 - 0x10;
    *(uint64_t*)v18 = v17;
    uint64_t v19 = v16->field_40;
    uint64_t v20 = v16->field_38;
    *(uint64_t*)(v1 - 0x68) = *(uint64_t*)(v1 + 8);
    *(uint64_t*)(v1 - 0x60) = *(uint64_t*)(v1 + 0x10);
    *(uint64_t*)(v1 - 0x58) = *(uint64_t*)(v1 + 0x18);
    uint64_t v21 = main___gmServer__postOne(v17, *(uint32_t*)v15, v7, v8, v9, v10, v20, v19, v19) /* arguments inferred */;
    return main___gmServer__writeJSON(*(uint64_t*)v18, *(uint64_t*)v13, *(uint64_t*)v14, v21, &g_8fd7e0) /* arguments inferred */;
}
