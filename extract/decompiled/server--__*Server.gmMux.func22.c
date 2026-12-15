struct s_a0aac0_1 {
    struct s_a0aac0_2 *field_0;
    uint64_t field_8;
};
struct s_a0aac0_2 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 18 calls with inferred arguments
uint64_t tx2_internal_server___Server__gmMux_func22(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint32_t g_19d7cc0;
    uint64_t v17, v18, v21;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    uint64_t v6 = rdx;
    uint64_t v7 = rcx;
    while (v1 - 0x188 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v7;
        runtime_morestack(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_a0add6 + 8);
        v5 = *(uint64_t*)(unknown_rsp_a0add6 + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_a0add6 + 0x18);
        v1 = unknown_rsp_a0add6;
        v2 = unknown_r14_a0add6;
        v3 = unknown_rbp_a0add6;
        v6 = unknown_rdx_a0add6;
    }
    uint64_t v8 = v1 - 8;
    *(uint64_t*)v8 = v3;
    uint64_t v9 = v1 + 8;
    *(uint64_t*)v9 = v4;
    uint64_t v10 = v1 + 0x10;
    *(uint64_t*)v10 = v5;
    uint64_t v11 = v1 - 0x138;
    *(uint64_t*)v11 = *(uint64_t*)(v6 + 0x10);
    uint64_t v12 = v1 - 0x140;
    *(uint64_t*)v12 = *(uint64_t*)(v6 + 8);
    uint64_t v13 = *(uint64_t*)(v7 + 0x10);
    uint64_t v14 = net_url___URL__Query(v13, v5, v13) /* arguments inferred */;
    if (v14 != 0) {
        struct s_a0aac0_1 *v15 = (struct s_a0aac0_1 *)runtime_mapaccess1_faststr(&g_c9bd40, v14, &g_cd20df, 5) /* arguments inferred */;
        struct s_a0aac0_2 *v16 = v15->field_0;
        if (v15->field_8 != 0) {
            v17 = v16->field_8;
            v18 = v16->field_0;
        } else {
            v18 = 0;
            v17 = 0;
        }
    } else {
        v18 = 0;
        v17 = 0;
    }
    if (v17 != 0) {
        uint64_t v19 = v1 - 0x150;
        *(uint64_t*)v19 = v17;
        uint64_t v20 = v1 - 0x148;
        *(uint64_t*)v20 = v18;
        uint64_t v22;
        v21 = strconv_Atoi(v18, v17, v17, &rbx=v22) /* arguments inferred */;
        if (v22 != 0 || (int64_t)v21 < 0) {
            uint64_t v23 = v1 - 0x120;
            *(uint128_t*)v23 = unknown_xmm15_a0ab82;
            uint64_t v24 = runtime_convTstring(*(uint64_t*)v20, *(uint64_t*)v19) /* arguments inferred */;
            *(uint64_t*)v23 = (uint64_t)&g_c42c20;
            *(uint64_t*)(v1 - 0x118) = v24;
            uint64_t v25 = fmt_Sprintf(&g_ced088, 0x17, v23, 1, 1) /* arguments inferred */;
            uint64_t v26 = v1 - 0x110;
            *(uint128_t*)v26 = unknown_xmm15_a0abe6;
            *(uint64_t*)(v1 - 0x218) = v8;
            uint64_t v28;
            uint64_t v27 = sub_46562b(v25, &rbx=v28) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x108) = v27;
            *(uint64_t*)(v1 - 0x100) = v28;
            uint64_t v29 = runtime_convT(&g_cac620, v26) /* arguments inferred */;
            uint64_t v30 = *(uint64_t*)(*(uint64_t*)v12);
            return ((uint64_t (*)())v30)(*(uint64_t*)v9, *(uint64_t*)v10, 0x190, &g_cac620, v29, v30) /* arguments inferred */;
        }
    } else {
        v21 = 0;
    }
    uint64_t v31 = v1 - 0x154;
    *(uint32_t*)v31 = v21;
    uint64_t v32 = runtime_makemap_small(v21) /* arguments inferred */;
    uint64_t v33 = v1 - 0x128;
    *(uint64_t*)v33 = v32;
    uint64_t *v34 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, v32, &g_cd08cc, 2) /* arguments inferred */;
    *v34 = (uint64_t)&g_c40d60;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierCX(v34) /* arguments inferred */;
    } else {
        v34[1] = (uint64_t)&g_1401908;
    }
    uint64_t v35 = tx2_internal_server___Server__sceneMapWithPlayers(*(uint64_t*)v11, *(uint32_t*)v31) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x218) = v8;
    sub_465954(v35) /* arguments inferred */;
    uint64_t v36 = runtime_convT(&g_cb1fa0, v1 - 0xa8) /* arguments inferred */;
    uint64_t v37 = v1 - 0x130;
    *(uint64_t*)v37 = v36;
    uint64_t *v38 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v33, &g_cd0d36, 3) /* arguments inferred */;
    *v38 = (uint64_t)&g_cb1fa0;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierR8(v38) /* arguments inferred */;
    } else {
        v38[1] = *(uint64_t*)v37;
    }
    uint64_t v39 = *(uint64_t*)(*(uint64_t*)v12);
    return ((uint64_t (*)())v39)(*(uint64_t*)v9, *(uint64_t*)v10, 0xc8, &g_c5a920, *(uint64_t*)v33, v39) /* arguments inferred */;
}
