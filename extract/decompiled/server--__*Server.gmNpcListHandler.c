struct s_a17740_1 {
    struct s_a17740_2 *field_0;
    uint64_t field_8;
};
struct s_a17740_2 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 28 calls with inferred arguments
uint64_t tx2_internal_server___Server__gmNpcListHandler(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    extern uint32_t g_19d7cc0;
    extern uint64_t g_197f680, g_197f688;
    uint64_t v8, v15, v16, v19, v22, v41;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rcx;
    uint64_t v5 = rbx;
    uint64_t v6 = rax;
    uint64_t v7 = rdi;
    while (true) {
        v8 = v1 - 0x20;
        if (v8 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v6;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v4;
        *(uint64_t*)(v1 + 0x20) = v7;
        runtime_morestack_noctxt(/* unknown arguments */);
        v6 = *(uint64_t*)(unknown_rsp_a17b2f + 8);
        v5 = *(uint64_t*)(unknown_rsp_a17b2f + 0x10);
        v4 = *(uint64_t*)(unknown_rsp_a17b2f + 0x18);
        v7 = *(uint64_t*)(unknown_rsp_a17b2f + 0x20);
        v1 = unknown_rsp_a17b2f;
        v2 = unknown_r14_a17b2f;
        v3 = unknown_rbp_a17b2f;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v9 = v1 + 0x18;
    *(uint64_t*)v9 = v4;
    uint64_t v10 = v1 + 0x10;
    *(uint64_t*)v10 = v5;
    uint64_t v11 = v1 - 0x28;
    *(uint64_t*)v11 = v6;
    uint64_t v12 = net_url___URL__Query(*(uint64_t*)(v7 + 0x10), v5, v4, v7) /* arguments inferred */;
    if (v12 != 0) {
        struct s_a17740_1 *v13 = (struct s_a17740_1 *)runtime_mapaccess1_faststr(&g_c9bd40, v12, &g_cd20df, 5) /* arguments inferred */;
        struct s_a17740_2 *v14 = v13->field_0;
        if (v13->field_8 != 0) {
            v15 = v14->field_8;
            v16 = v14->field_0;
        } else {
            v15 = 0;
            v16 = 0;
        }
    } else {
        v15 = 0;
        v16 = 0;
    }
    if (v15 != 0) {
        uint64_t v17 = v1 - 0x48;
        *(uint64_t*)v17 = v16;
        uint64_t v18 = v1 - 0x60;
        *(uint64_t*)v18 = v15;
        *(uint64_t*)v8 = runtime_newobject(&g_c42360) /* arguments inferred */;
        v19 = runtime_newobject(&g_c42c20) /* arguments inferred */;
        uint64_t v20 = v1 - 0x18;
        *(uint128_t*)v20 = unknown_xmm15_a177f5;
        *(uint64_t*)v20 = (uint64_t)&g_c33300;
        *(uint64_t*)(v1 - 0x10) = *(uint64_t*)v8;
        *(uint64_t*)(v19 + 8) = *(uint64_t*)v18;
        if (g_19d7cc0 != 0) {
            v19 = runtime_gcWriteBarrierDX(v19) /* arguments inferred */;
        } else {
            *(uint64_t*)v19 = *(uint64_t*)v17;
        }
        uint64_t v21;
        fmt_Fscanf(&g_10119c0, v19, &g_cd0742, 2, v20, 1, 1, &rbx=v21) /* arguments inferred */;
        if (v21 != 0 || (int64_t)(v22 = *(uint64_t*)(*(uint64_t*)v8)) <= 0) v22 = 0;
    } else {
        v22 = 0;
    }
    uint32_t v23 = v22;
    uint64_t v24 = v1 - 0x64;
    *(uint32_t*)v24 = v23;
    uint64_t v26;
    uint64_t v25;
    uint64_t v27 = tx2_internal_server___Server__gmNpcRows(*(uint64_t*)v11, v23, v22, &rbx=v26, &rcx=v25) /* arguments inferred */;
    uint64_t v28 = v1 - 0x30;
    *(uint64_t*)v28 = v27;
    uint64_t v29 = v1 - 0x58;
    *(uint64_t*)v29 = v26;
    uint64_t v30 = v1 - 0x50;
    *(uint64_t*)v30 = v25;
    uint64_t v31 = runtime_makemap_small(v27) /* arguments inferred */;
    uint64_t v32 = v1 - 0x38;
    *(uint64_t*)v32 = v31;
    uint64_t *v33 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, v31, &g_cd08cc, 2) /* arguments inferred */;
    *v33 = (uint64_t)&g_c40d60;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierCX(v33) /* arguments inferred */;
    } else {
        v33[1] = (uint64_t)&g_1401908;
    }
    uint64_t v34 = runtime_convT32(*(uint32_t*)v24) /* arguments inferred */;
    uint64_t v35 = v1 - 0x40;
    *(uint64_t*)v35 = v34;
    uint64_t *v36 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v32, &g_cd20df, 5) /* arguments inferred */;
    *v36 = (uint64_t)&g_c42e20;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierCX(v36) /* arguments inferred */;
    } else {
        v36[1] = *(uint64_t*)v35;
    }
    *(uint64_t*)v35 = runtime_convT64(*(uint64_t*)v29) /* arguments inferred */;
    uint64_t *v37 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v32, &g_cd1db0, 5) /* arguments inferred */;
    *v37 = (uint64_t)&g_c42360;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierDX(v37) /* arguments inferred */;
    } else {
        v37[1] = *(uint64_t*)v35;
    }
    *(uint64_t*)v35 = runtime_convTslice(*(uint64_t*)v28, *(uint64_t*)v29, *(uint64_t*)v30) /* arguments inferred */;
    uint64_t *v38 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v32, &g_cd165e, 4) /* arguments inferred */;
    *v38 = (uint64_t)&g_c3f700;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierCX(v38) /* arguments inferred */;
    } else {
        v38[1] = *(uint64_t*)v35;
    }
    *(uint64_t*)v35 = runtime_convTstring(g_197f680, g_197f688) /* arguments inferred */;
    uint64_t v39 = runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v32, &g_cd1562, 4) /* arguments inferred */;
    *(uint64_t*)v39 = (uint64_t)&g_c42c20;
    if (g_19d7cc0 != 0) {
        v39 = *(uint64_t*)v35;
        runtime_gcWriteBarrier(v39) /* arguments inferred */;
    } else {
        *(uint64_t*)(v39 + 8) = *(uint64_t*)v35;
    }
    uint64_t v40 = tx2_internal_guidenpc_Overrides(v39) /* arguments inferred */;
    v41 = (v40 == 0) ? 0 : *(uint64_t*)v40;
    *(uint64_t*)v35 = runtime_convT64(v41) /* arguments inferred */;
    uint64_t *v42 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v32, &g_cd6c7a, 0xa) /* arguments inferred */;
    *v42 = (uint64_t)&g_c42360;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierDX(v42) /* arguments inferred */;
    } else {
        v42[1] = *(uint64_t*)v35;
    }
    return tx2_internal_server_gmWriteJSON(*(uint64_t*)v10, *(uint64_t*)v9, 0xc8, &g_c5a920, *(uint64_t*)v32) /* arguments inferred */;
}
