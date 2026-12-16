struct s_af3740_1 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 9 calls with inferred arguments
uint64_t main_main_func4() {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdx;
    uint128_t v5 = xmm15;
    while (v1 - 0x28 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack(/* unknown arguments */);
        v1 = unknown_rsp_af38c6;
        v2 = unknown_r14_af38c6;
        v3 = unknown_rbp_af38c6;
        v4 = unknown_rdx_af38c6;
        v5 = unknown_xmm15_af38c6;
    }
    uint64_t v6 = v1 - 0xa8;
    uint64_t v7 = v1 - 8;
    *(uint64_t*)v7 = v3;
    struct s_af3740_1 *v8 = (struct s_af3740_1 *)*(uint64_t*)(v4 + 8);
    uint64_t v9 = v1 - 0x18;
    *(uint128_t*)v9 = v5;
    uint64_t v10 = v8->field_0;
    if (v10 == 0 || v10 == (uint64_t)&g_17285f4) {
        *(uint128_t*)v9 = v5;
    } else {
        uint64_t v11 = v8->field_8;
        *(uint64_t*)v9 = v10;
        *(uint64_t*)(v1 - 0x10) = v11;
    }
    uint64_t v12 = *(uint64_t*)(v1 - 0x10);
    if (*(uint64_t*)v9 == 0) {
        return fmt_Errorf(&g_bdd1a4, 0x23, 0, 0, 0, v10) /* arguments inferred */;
    }
    if (*(uint64_t*)v9 != (uint64_t)&g_b91a20) {
        runtime_panicdottypeE(*(uint64_t*)v9, (uint64_t)&g_b91a20, &g_b38960) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v13 = v1 - 0x20;
    *(uint64_t*)v13 = v12;
    uint64_t v15;
    uint64_t v14 = tx2_internal_cluster___Node__ServiceOf(v12, 1, &rbx=v15) /* arguments inferred */;
    if (v15 != 0) {
        uint64_t v16 = v1 + 8;
        *(uint32_t*)v16 = *(uint32_t*)v14;
        uint64_t v17 = tx2_internal_cluster___Node__ID(*(uint64_t*)v13) /* arguments inferred */;
        *(uint32_t*)(v1 + 0xc) = v17;
        *(uint64_t*)v6 = *(uint64_t*)v16;
        *(uint64_t*)(v1 - 0xb8) = v7;
        uint64_t v18 = sub_465870(v17) /* arguments inferred */;
        uint64_t v19 = tx2_internal_cluster_SessionMigrate_Encode(v18) /* arguments inferred */;
        return tx2_internal_cluster___Node__Send(*(uint64_t*)v13, v19) /* arguments inferred */;
    }
    return fmt_Errorf(&g_bdc48e, 0x22, 0, 0, 0) /* arguments inferred */;
}
