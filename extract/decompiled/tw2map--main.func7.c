struct s_af2fe0_1 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 10 calls with inferred arguments
uint64_t main_main_func7(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8) {
    uint64_t v12;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rsi;
    uint64_t v6 = rdx;
    uint64_t v7 = rax;
    uint64_t v8 = rcx;
    uint128_t v9 = xmm15;
    uint64_t v10 = rdi;
    uint64_t v11 = r8;
    while (true) {
        v12 = v1 - 0x30;
        if (v12 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint32_t*)(v1 + 8) = v7;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v8;
        *(uint8_t*)(v1 + 0x20) = v10;
        *(uint64_t*)(v1 + 0x28) = v5;
        *(uint64_t*)(v1 + 0x30) = v11;
        runtime_morestack(/* unknown arguments */);
        v7 = *(uint32_t*)(unknown_rsp_af3229 + 8);
        v4 = *(uint64_t*)(unknown_rsp_af3229 + 0x10);
        v8 = *(uint64_t*)(unknown_rsp_af3229 + 0x18);
        v10 = *(uint8_t*)(unknown_rsp_af3229 + 0x20);
        v5 = *(uint64_t*)(unknown_rsp_af3229 + 0x28);
        v11 = *(uint64_t*)(unknown_rsp_af3229 + 0x30);
        v1 = unknown_rsp_af3229;
        v2 = unknown_r14_af3229;
        v3 = unknown_rbp_af3229;
        v6 = unknown_rdx_af3229;
        v9 = unknown_xmm15_af3229;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 0x10) = v4;
    *(uint64_t*)(v1 + 0x28) = v5;
    uint64_t v13 = *(uint64_t*)(v6 + 0x10);
    struct s_af2fe0_1 *v14 = (struct s_af2fe0_1 *)*(uint64_t*)(v6 + 8);
    uint32_t v15 = v7;
    if (v15 == 0 || v8 == 0) return;
    uint64_t v16 = v1 - 0x58;
    *(uint128_t*)v16 = v9;
    if (v14->field_0 == 0 || v14->field_0 == (uint64_t)&g_17285f4) {
        *(uint128_t*)v16 = v9;
    } else {
        uint64_t v17 = v14->field_8;
        *(uint64_t*)v16 = v14->field_0;
        *(uint64_t*)(v1 - 0x50) = v17;
    }
    uint64_t v18 = v1 - 0x70;
    *(uint64_t*)v18 = v13;
    uint64_t v19 = *(uint64_t*)(v1 - 0x50);
    if (*(uint64_t*)v16 == 0) {
        uint64_t v20 = v1 - 0x48;
        *(uint128_t*)v20 = v9;
        uint64_t v21 = runtime_convT32(v7, v4, v8, v10, v5, v11, v13, v19) /* arguments inferred */;
        *(uint64_t*)v20 = (uint64_t)&g_b2b500;
        *(uint64_t*)(v1 - 0x40) = v21;
        uint64_t v22 = fmt_Sprintf(&g_c02364, 0x66, v20, 1, 1) /* arguments inferred */;
        return tx2_internal_logg___Logger__Info(*(uint64_t*)v18, v22) /* arguments inferred */;
    }
    uint64_t v23 = v1 - 0x60;
    *(uint64_t*)v23 = v19;
    uint64_t v24 = v1 - 0x78;
    *(uint64_t*)v24 = *(uint64_t*)v16;
    uint64_t v25 = v1 + 8;
    *(uint32_t*)v25 = v15;
    uint64_t v26 = v1 - 0x38;
    *(uint128_t*)v26 = v9;
    uint64_t v27 = v1 - 0x28;
    *(uint128_t*)v27 = v9;
    uint64_t v28 = v1 - 0x18;
    *(uint128_t*)v28 = v9;
    *(uint32_t*)v26 = v15;
    *(uint64_t*)v12 = v4;
    *(uint64_t*)v27 = v8;
    uint64_t v29 = v1 - 0x20;
    *(uint8_t*)v29 = v10;
    *(uint64_t*)v28 = v5;
    *(uint64_t*)(v1 - 0x10) = v11;
    uint64_t v30 = tx2_internal_cluster_SessionMigrateAck_Encode(*(uint32_t*)v26, *(uint64_t*)v12, v8, *(uint8_t*)v29, v5, v11, v13, v19) /* arguments inferred */;
    if (*(uint64_t*)v24 != (uint64_t)&g_b91a20) {
        runtime_panicdottypeE(*(uint64_t*)v24, (uint64_t)&g_b91a20, &g_b38960) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v31;
    uint64_t v32 = tx2_internal_cluster___Node__Send(*(uint64_t*)v23, v30, &rbx=v31) /* arguments inferred */;
    if (v32 == 0) return v32;
    *(uint64_t*)(v1 - 0x68) = v31;
    *(uint64_t*)(v1 - 0x80) = v32;
    uint64_t v33 = v1 - 0x48;
    *(uint128_t*)v33 = unknown_xmm15_af3120;
    uint64_t v34 = runtime_convT32(*(uint32_t*)v25) /* arguments inferred */;
    *(uint64_t*)v33 = (uint64_t)&g_b2b500;
    *(uint64_t*)(v1 - 0x40) = v34;
    uint64_t v35 = fmt_Sprintf(&g_be09d2, 0x27, v33, 1, 1) /* arguments inferred */;
    return tx2_internal_logg___Logger__Error(*(uint64_t*)v18, v35) /* arguments inferred */;
}
