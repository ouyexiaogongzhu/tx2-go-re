struct s_af3a20_1 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 11 calls with inferred arguments
uint64_t main_main_func2(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rdx;
    uint128_t v6 = xmm15;
    uint64_t v7 = rdi;
    uint8_t v8 = rax;
    uint64_t v9 = rcx;
    while (v1 - 0xf8 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint8_t*)(v1 + 0x88) = v8;
        *(uint64_t*)(v1 + 0x90) = v4;
        *(uint64_t*)(v1 + 0x98) = v9;
        *(uint32_t*)(v1 + 0xa0) = v7;
        runtime_morestack(/* unknown arguments */);
        v8 = *(uint8_t*)(unknown_rsp_af3c97 + 0x88);
        v4 = *(uint64_t*)(unknown_rsp_af3c97 + 0x90);
        v9 = *(uint64_t*)(unknown_rsp_af3c97 + 0x98);
        v7 = *(uint32_t*)(unknown_rsp_af3c97 + 0xa0);
        v1 = unknown_rsp_af3c97;
        v2 = unknown_r14_af3c97;
        v3 = unknown_rbp_af3c97;
        v5 = unknown_rdx_af3c97;
        v6 = unknown_xmm15_af3c97;
    }
    uint64_t v10 = v1 - 0x178;
    uint64_t v11 = v1 - 8;
    *(uint64_t*)v11 = v3;
    uint64_t v12 = v1 + 0x90;
    *(uint64_t*)v12 = v4;
    struct s_af3a20_1 *v13 = (struct s_af3a20_1 *)*(uint64_t*)(v5 + 8);
    uint64_t v14 = v1 - 0xc0;
    *(uint128_t*)v14 = v6;
    if (v13->field_0 == 0 || v13->field_0 == (uint64_t)&g_17285f4) {
        *(uint128_t*)v14 = v6;
    } else {
        uint64_t v15 = v13->field_8;
        *(uint64_t*)v14 = v13->field_0;
        *(uint64_t*)(v1 - 0xb8) = v15;
    }
    uint64_t v16 = *(uint64_t*)(v1 - 0xb8);
    if (*(uint64_t*)v14 == 0) {
        return fmt_Errorf(&g_bdd1a4, 0x23, 0, 0, 0, v16) /* arguments inferred */;
    }
    if (*(uint64_t*)v14 != (uint64_t)&g_b91a20) {
        runtime_panicdottypeE(*(uint64_t*)v14, (uint64_t)&g_b91a20, &g_b38960, v7, (uint64_t)&g_b91a20, v16) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v17 = v1 + 0xa0;
    *(uint32_t*)v17 = v7;
    uint64_t v18 = v1 + 0x88;
    *(uint8_t*)v18 = v8;
    uint64_t v19 = v1 - 0xc8;
    *(uint64_t*)v19 = v16;
    uint64_t v20 = v1 + 0x98;
    *(uint64_t*)v20 = v9;
    *(uint64_t*)v12 = v4;
    uint64_t v21;
    uint64_t v22 = tx2_internal_cluster___Node__ServiceOf(v16, 7, v9, v7, (uint64_t)&g_b91a20, v16, &rbx=v21) /* arguments inferred */;
    if (v21 != 0) {
        uint64_t v23 = v1 - 0xd0;
        *(uint64_t*)v23 = v22;
        uint64_t v24 = tx2_internal_cluster___Node__ID(*(uint64_t*)v19) /* arguments inferred */;
        uint64_t v25 = v1 - 0xb0;
        *(uint128_t*)v25 = unknown_xmm15_af3b2a;
        uint64_t v26 = v1 - 0x188;
        *(uint64_t*)v26 = v11;
        uint64_t v27 = sub_465514(v24) /* arguments inferred */;
        *(uint32_t*)v25 = *(uint32_t*)(*(uint64_t*)v23);
        *(uint32_t*)(v1 - 0xac) = v27;
        *(uint8_t*)(v1 - 0xa8) = *(uint8_t*)v18;
        *(uint64_t*)v26 = *(uint64_t*)v26;
        uint64_t v28 = sub_465870(v27) /* arguments inferred */;
        *(uint64_t*)(v1 - 0x20) = *(uint64_t*)v12;
        *(uint64_t*)(v1 - 0x18) = *(uint64_t*)v20;
        *(uint32_t*)(v1 - 0x10) = *(uint32_t*)v17;
        *(uint64_t*)v10 = *(uint64_t*)v25;
        *(uint64_t*)v26 = *(uint64_t*)v26;
        uint64_t v29 = sub_465854(v28) /* arguments inferred */;
        uint64_t v30 = tx2_internal_cluster_TeamAsk_Encode(v29) /* arguments inferred */;
        return tx2_internal_cluster___Node__Send(*(uint64_t*)v19, v30) /* arguments inferred */;
    }
    return fmt_Errorf(&g_be1f14, 0x28, 0, 0, 0) /* arguments inferred */;
}
