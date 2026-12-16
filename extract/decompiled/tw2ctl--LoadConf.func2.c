struct s_523660_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_523660_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_523660_3 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 9 calls with inferred arguments
uint64_t main_LoadConf_func2(uint64_t rax, uint64_t rbx) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdx;
    uint64_t v5 = rax;
    uint64_t v6 = rbx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v6;
        runtime_morestack(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_523783 + 8);
        v6 = *(uint64_t*)(unknown_rsp_523783 + 0x10);
        v1 = unknown_rsp_523783;
        v2 = unknown_r14_523783;
        v3 = unknown_rbp_523783;
        v4 = unknown_rdx_523783;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v7 = *(uint64_t*)(v4 + 0x10);
    uint64_t v8 = *(uint64_t*)(v4 + 0x18);
    uint64_t v9 = *(uint64_t*)(v4 + 8);
    if (v5 >= v8) {
        runtime_panicIndex(v5, v6, v8) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v10 = v1 + 0x10;
    *(uint64_t*)v10 = v6;
    uint64_t v11 = v1 - 0x18;
    *(uint64_t*)v11 = v9;
    uint64_t v12 = v1 - 0x10;
    *(uint64_t*)v12 = v7;
    uint64_t v13 = v1 - 0x28;
    *(uint64_t*)v13 = v8;
    uint64_t v14 = v7 + (v5 << 4);
    uint64_t v15 = runtime_mapaccess1_faststr(&g_53dc80, v9, *(uint64_t*)v14, *(uint64_t*)(v14 + 8), v7) /* arguments inferred */;
    struct s_523660_1 *v16 = (struct s_523660_1 *)runtime_mapaccess1_faststr(&g_53dd40, *(uint64_t*)v15, &g_55e2b7, 5) /* arguments inferred */;
    uint64_t v17 = main_atoi(v16->field_0, v16->field_8, 0) /* arguments inferred */;
    if (*(uint64_t*)v10 >= *(uint64_t*)v13) {
        runtime_panicIndex(*(uint64_t*)v10) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v18 = v1 - 0x20;
    *(uint64_t*)v18 = v17;
    struct s_523660_2 *v19 = (struct s_523660_2 *)(*(uint64_t*)v12 + (*(uint64_t*)v10 << 4));
    uint64_t v20 = runtime_mapaccess1_faststr(&g_53dc80, *(uint64_t*)v11, v19->field_0, v19->field_8, *(uint64_t*)v12) /* arguments inferred */;
    struct s_523660_3 *v21 = (struct s_523660_3 *)runtime_mapaccess1_faststr(&g_53dd40, *(uint64_t*)v20, &g_55e2b7, 5) /* arguments inferred */;
    uint64_t v22 = main_atoi(v21->field_0, v21->field_8, 0) /* arguments inferred */;
    return (v22 & 0xffffffffffffff00) | ((int64_t)v22 > (int64_t)*(uint64_t*)v18);
}
