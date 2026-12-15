struct s_7d5ea0_1 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
};
struct s_7d5ea0_2 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
};
// assumes: go_internal_amd64 at 15 calls with inferred arguments
uint64_t tx2_internal_actcode___Manager__Release(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rsi;
    uint64_t v6 = rdi;
    uint64_t v7 = rcx;
    uint64_t v8 = rbx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v8;
        *(uint64_t*)(v1 + 0x18) = v7;
        *(uint64_t*)(v1 + 0x20) = v6;
        *(uint64_t*)(v1 + 0x28) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_7d60c0 + 8);
        v8 = *(uint64_t*)(unknown_rsp_7d60c0 + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_7d60c0 + 0x18);
        v6 = *(uint64_t*)(unknown_rsp_7d60c0 + 0x20);
        v5 = *(uint64_t*)(unknown_rsp_7d60c0 + 0x28);
        v1 = unknown_rsp_7d60c0;
        v2 = unknown_r14_7d60c0;
        v3 = unknown_rbp_7d60c0;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v9 = v1 + 8;
    *(uint64_t*)v9 = v4;
    uint64_t v10 = v1 + 0x28;
    *(uint64_t*)v10 = v5;
    uint64_t v11 = v1 + 0x20;
    *(uint64_t*)v11 = v6;
    uint64_t v12 = v1 + 0x18;
    *(uint64_t*)v12 = v7;
    uint64_t v13 = v1 + 0x10;
    *(uint64_t*)v13 = v8;
    uint64_t v14;
    strings_TrimSpace(v8, v7, v7, v6, v5, &rbx=v14) /* arguments inferred */;
    if (v14 == 0) {
        return fmt_Errorf(&g_cff867, 0x23, 0, 0, 0) /* arguments inferred */;
    }
    uint64_t v15;
    strings_TrimSpace(*(uint64_t*)v11, *(uint64_t*)v10, &rbx=v15) /* arguments inferred */;
    if (v15 == 0) {
        return fmt_Errorf(&g_cff867, 0x23, 0, 0, 0) /* arguments inferred */;
    }
    uint64_t v17;
    uint8_t v16 = tx2_internal_store___Db__ReleaseActCode(*(uint64_t*)(*(uint64_t*)v9), *(uint64_t*)v13, *(uint64_t*)v12, *(uint64_t*)v11, *(uint64_t*)v10, &rbx=v17) /* arguments inferred */;
    if (v17 != 0) return v17;
    if (v16 == 0) {
        uint64_t v18 = tx2_internal_actcode_Mask(*(uint64_t*)v13, *(uint64_t*)v12) /* arguments inferred */;
        uint64_t v19 = v1 - 0x28;
        *(uint128_t*)v19 = unknown_xmm15_7d6000;
        uint64_t v20 = v1 - 0x18;
        *(uint128_t*)v20 = unknown_xmm15_7d6000;
        uint64_t v21 = runtime_convTstring(v18) /* arguments inferred */;
        *(uint64_t*)v19 = (uint64_t)&g_c42c20;
        *(uint64_t*)(v1 - 0x20) = v21;
        uint64_t v22 = runtime_convTstring(*(uint64_t*)v11, *(uint64_t*)v10, (uint64_t)&g_c42c20) /* arguments inferred */;
        *(uint64_t*)v20 = (uint64_t)&g_c42c20;
        *(uint64_t*)(v1 - 0x10) = v22;
        uint64_t v23 = fmt_Sprintf(&g_d31e65, 0x58, v19, 2, 2) /* arguments inferred */;
        struct s_7d5ea0_2 *v24 = (struct s_7d5ea0_2 *)*(uint64_t*)v9;
        ((uint64_t (*)())*(uint64_t*)(v24->field_8 + 0x20))(v24->field_10, v23) /* arguments inferred */;
        return 0;
    }
    uint64_t v25 = tx2_internal_actcode_Mask(*(uint64_t*)v13, *(uint64_t*)v12) /* arguments inferred */;
    uint64_t v26 = v1 - 0x28;
    *(uint128_t*)v26 = unknown_xmm15_7d5f60;
    uint64_t v27 = v1 - 0x18;
    *(uint128_t*)v27 = unknown_xmm15_7d5f60;
    uint64_t v28 = runtime_convTstring(v25) /* arguments inferred */;
    *(uint64_t*)v26 = (uint64_t)&g_c42c20;
    *(uint64_t*)(v1 - 0x20) = v28;
    uint64_t v29 = runtime_convTstring(*(uint64_t*)v11, *(uint64_t*)v10, (uint64_t)&g_c42c20) /* arguments inferred */;
    *(uint64_t*)v27 = (uint64_t)&g_c42c20;
    *(uint64_t*)(v1 - 0x10) = v29;
    uint64_t v30 = fmt_Sprintf(&g_d32be7, 0x59, v26, 2, 2) /* arguments inferred */;
    struct s_7d5ea0_1 *v31 = (struct s_7d5ea0_1 *)*(uint64_t*)v9;
    ((uint64_t (*)())*(uint64_t*)(v31->field_8 + 0x20))(v31->field_10, v30) /* arguments inferred */;
    return 0;
}
