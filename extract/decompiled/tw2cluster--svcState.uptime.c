struct s_528860_1 {
    uint8_t pad_0[0x20];
    uint64_t field_20;
    uint8_t pad_28[0x58];
    uint64_t field_80;
    uint64_t field_88;
    uint64_t field_90;
};
// assumes: go_internal_amd64 at 2 calls with inferred arguments
uint64_t main___svcState__uptime(struct s_528860_1 *rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    uint64_t v10, v11;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdi;
    struct s_528860_1 *v5 = rax;
    uint64_t v6 = rbx;
    uint64_t v7 = rcx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = (uint64_t)v5;
        *(uint64_t*)(v1 + 0x10) = v6;
        *(uint64_t*)(v1 + 0x18) = v7;
        *(uint64_t*)(v1 + 0x20) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = (struct s_528860_1 *)*(uint64_t*)(unknown_rsp_528911 + 8);
        v6 = *(uint64_t*)(unknown_rsp_528911 + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_528911 + 0x18);
        v4 = *(uint64_t*)(unknown_rsp_528911 + 0x20);
        v1 = unknown_rsp_528911;
        v2 = unknown_r14_528911;
        v3 = unknown_rbp_528911;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 0x20) = v4;
    if (v5->field_20 != 2) return 0;
    uint64_t v8 = v5->field_80;
    uint64_t v9 = v5->field_88;
    v10 = (!((v8 >> 63) & 1)) ? v9 : ((v8 << 1) >> 0x1f) + 0xdd7b17f80;
    if (v10 != 0) {
        v11 = v8;
    } else {
        uint32_t v12 = v8 & 0x3fffffff;
        v11 = v12;
        if (v12 == 0) return 0;
    }
    return time_Time_Sub(v6, v7, v4, v8, v9, v5->field_90, v11) /* arguments inferred */;
}
