struct s_af34a0_1 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 7 calls with inferred arguments
uint64_t main_main_func5(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8, uint64_t r9) {
    uint64_t v13;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rcx;
    uint64_t v6 = r8;
    uint64_t v7 = rdx;
    uint128_t v8 = xmm15;
    uint64_t v9 = rbx;
    uint64_t v10 = rdi;
    uint64_t v11 = rsi;
    uint64_t v12 = r9;
    while (true) {
        v13 = v1 - 0x58;
        if (v13 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v9;
        *(uint64_t*)(v1 + 0x18) = v5;
        *(uint64_t*)(v1 + 0x20) = v10;
        *(uint64_t*)(v1 + 0x28) = v11;
        *(uint64_t*)(v1 + 0x30) = v6;
        *(uint64_t*)(v1 + 0x38) = v12;
        runtime_morestack(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_af36f5 + 8);
        v9 = *(uint64_t*)(unknown_rsp_af36f5 + 0x10);
        v5 = *(uint64_t*)(unknown_rsp_af36f5 + 0x18);
        v10 = *(uint64_t*)(unknown_rsp_af36f5 + 0x20);
        v11 = *(uint64_t*)(unknown_rsp_af36f5 + 0x28);
        v6 = *(uint64_t*)(unknown_rsp_af36f5 + 0x30);
        v12 = *(uint64_t*)(unknown_rsp_af36f5 + 0x38);
        v1 = unknown_rsp_af36f5;
        v2 = unknown_r14_af36f5;
        v3 = unknown_rbp_af36f5;
        v7 = unknown_rdx_af36f5;
        v8 = unknown_xmm15_af36f5;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v14 = v1 + 8;
    *(uint64_t*)v14 = v4;
    *(uint64_t*)(v1 + 0x18) = v5;
    *(uint64_t*)(v1 + 0x30) = v6;
    uint64_t v15 = *(uint64_t*)(v7 + 0x10);
    struct s_af34a0_1 *v16 = (struct s_af34a0_1 *)*(uint64_t*)(v7 + 8);
    uint64_t v17 = v1 - 0x70;
    *(uint128_t*)v17 = v8;
    if (v16->field_0 == 0 || v16->field_0 == (uint64_t)&g_17285f4) {
        *(uint128_t*)v17 = v8;
    } else {
        uint64_t v18 = v16->field_8;
        *(uint64_t*)v17 = v16->field_0;
        *(uint64_t*)(v1 - 0x68) = v18;
    }
    uint64_t v19 = *(uint64_t*)(v1 - 0x68);
    if (*(uint64_t*)v17 == 0) return;
    if (*(uint64_t*)v17 != (uint64_t)&g_b91a20) {
        runtime_panicdottypeE(*(uint64_t*)v17, (uint64_t)&g_b91a20, &g_b38960, v10, v11, v6, v12) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v20 = v1 - 0x88;
    *(uint64_t*)v20 = v15;
    uint64_t v21 = v1 - 0x78;
    *(uint64_t*)v21 = v19;
    uint64_t v22 = v1 + 0x10;
    *(uint64_t*)v22 = v9;
    *(uint64_t*)v14 = v4;
    uint64_t v23 = v1 - 0x50;
    *(uint128_t*)v23 = v8;
    uint64_t v24 = v1 - 0x48;
    *(uint128_t*)v24 = v8;
    uint64_t v25 = v1 - 0x38;
    *(uint128_t*)v25 = v8;
    uint64_t v26 = v1 - 0x28;
    *(uint128_t*)v26 = v8;
    uint64_t v27 = v1 - 0x18;
    *(uint128_t*)v27 = v8;
    *(uint64_t*)v23 = v4;
    *(uint64_t*)v24 = v9;
    uint64_t v28 = v1 - 0x40;
    *(uint64_t*)v28 = v5;
    *(uint64_t*)v25 = v10;
    uint64_t v29 = v1 - 0x30;
    *(uint64_t*)v29 = v11;
    *(uint64_t*)v26 = v6;
    *(uint64_t*)(v1 - 0x20) = v12;
    *(uint64_t*)v27 = (uint64_t)&g_be65c7;
    *(uint64_t*)(v1 - 0x10) = 0x2e;
    uint64_t v30 = tx2_internal_cluster_CharOnline_Encode(*(uint64_t*)v23, *(uint64_t*)v24, *(uint64_t*)v28, *(uint64_t*)v25, *(uint64_t*)v29, v6, v12, (uint64_t)&g_be65c7, 0x2e) /* arguments inferred */;
    uint64_t v32;
    uint64_t v31 = tx2_internal_cluster___Node__Send(*(uint64_t*)v21, v30, &rbx=v32) /* arguments inferred */;
    if (v31 == 0) return v31;
    *(uint64_t*)(v1 - 0x80) = v32;
    *(uint64_t*)(v1 - 0x90) = v31;
    uint64_t v33 = v1 - 0x60;
    *(uint128_t*)v33 = unknown_xmm15_af3620;
    uint64_t v34 = runtime_convTstring(*(uint64_t*)v14, *(uint64_t*)v22) /* arguments inferred */;
    *(uint64_t*)v33 = (uint64_t)&g_b2b340;
    *(uint64_t*)v13 = v34;
    uint64_t v35 = fmt_Sprintf(&g_c008cf, 0x62, v33, 1, 1) /* arguments inferred */;
    return tx2_internal_logg___Logger__Error(*(uint64_t*)v20, v35) /* arguments inferred */;
}
