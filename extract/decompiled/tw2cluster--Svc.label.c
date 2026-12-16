struct s_51bee0_1 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
    uint8_t pad_18[0x10];
    uint32_t field_28;
    uint8_t pad_2c[4];
    uint64_t field_30;
    uint64_t field_38;
};
// assumes: go_internal_amd64 at 5 calls with inferred arguments
uint64_t main___Svc__label(struct s_51bee0_1 *rax) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    struct s_51bee0_1 *v4 = rax;
    uint128_t v5 = xmm15;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = (uint64_t)v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = (struct s_51bee0_1 *)*(uint64_t*)(unknown_rsp_51bfe9 + 8);
        v1 = unknown_rsp_51bfe9;
        v2 = unknown_r14_51bfe9;
        v3 = unknown_rbp_51bfe9;
        v5 = unknown_xmm15_51bfe9;
    }
    *(uint64_t*)(v1 - 8) = v3;
    if (v4->field_28 == 0) return v4->field_8;
    uint64_t v6 = v1 + 8;
    *(uint64_t*)v6 = (uint64_t)v4;
    uint64_t v7 = v4->field_38;
    uint64_t v8 = v1 - 0x48;
    *(uint64_t*)v8 = v7;
    uint64_t v9 = v1 - 0x40;
    *(uint64_t*)v9 = v4->field_30;
    uint64_t v10 = v1 - 0x38;
    *(uint128_t*)v10 = v5;
    uint64_t v11 = v1 - 0x28;
    *(uint128_t*)v11 = v5;
    uint64_t v12 = v1 - 0x18;
    *(uint128_t*)v12 = v5;
    uint64_t v13 = runtime_convTstring(v4->field_8, v4->field_10, v7) /* arguments inferred */;
    *(uint64_t*)v10 = (uint64_t)&g_53b540;
    *(uint64_t*)(v1 - 0x30) = v13;
    uint64_t v14 = runtime_convT32(*(uint32_t*)(*(uint64_t*)v6 + 0x28)) /* arguments inferred */;
    *(uint64_t*)v11 = (uint64_t)&g_53b640;
    *(uint64_t*)(v1 - 0x20) = v14;
    bool v15 = *(uint64_t*)v8 == 0;
    uint64_t v16 = runtime_convTstring((v15 ? (uint64_t)&g_562f7a : *(uint64_t*)v9), (v15 ? 1 : *(uint64_t*)v8), (uint64_t)&g_562f7a) /* arguments inferred */;
    *(uint64_t*)v12 = (uint64_t)&g_53b540;
    *(uint64_t*)(v1 - 0x10) = v16;
    return fmt_Sprintf(&g_564b50, 0xc, v10, 3, 3) /* arguments inferred */;
}
