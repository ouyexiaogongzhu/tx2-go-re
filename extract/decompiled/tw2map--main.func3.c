struct s_af38e0_1 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 8 calls with inferred arguments
uint64_t main_main_func3() {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdx;
    uint128_t v5 = xmm15;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack(/* unknown arguments */);
        v1 = unknown_rsp_af3a06;
        v2 = unknown_r14_af3a06;
        v3 = unknown_rbp_af3a06;
        v4 = unknown_rdx_af3a06;
        v5 = unknown_xmm15_af3a06;
    }
    uint64_t v6 = v1 - 8;
    *(uint64_t*)v6 = v3;
    struct s_af38e0_1 *v7 = (struct s_af38e0_1 *)*(uint64_t*)(v4 + 8);
    uint64_t v8 = v1 - 0x18;
    *(uint128_t*)v8 = v5;
    uint64_t v9 = v7->field_0;
    if (v9 == 0 || v9 == (uint64_t)&g_17285f4) {
        *(uint128_t*)v8 = v5;
    } else {
        uint64_t v10 = v7->field_8;
        *(uint64_t*)v8 = v9;
        *(uint64_t*)(v1 - 0x10) = v10;
    }
    uint64_t v11 = *(uint64_t*)(v1 - 0x10);
    if (*(uint64_t*)v8 == 0) {
        return fmt_Errorf(&g_bdd1a4, 0x23, 0, 0, 0, v9) /* arguments inferred */;
    }
    if (*(uint64_t*)v8 != (uint64_t)&g_b91a20) {
        runtime_panicdottypeE(*(uint64_t*)v8, (uint64_t)&g_b91a20, &g_b38960) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v12 = v1 - 0x20;
    *(uint64_t*)v12 = v11;
    uint64_t v14;
    uint64_t v13 = tx2_internal_cluster___Node__ServiceOf(v11, 3, &rbx=v14) /* arguments inferred */;
    if (v14 != 0) {
        *(uint64_t*)(v1 - 0x80) = v6;
        uint64_t v15 = sub_46589a(v13) /* arguments inferred */;
        uint64_t v16 = tx2_internal_cluster_ChatFwd_Encode(v15) /* arguments inferred */;
        return tx2_internal_cluster___Node__Send(*(uint64_t*)v12, v16) /* arguments inferred */;
    }
    return fmt_Errorf(&g_bdf5cf, 0x25, 0, 0, 0) /* arguments inferred */;
}
