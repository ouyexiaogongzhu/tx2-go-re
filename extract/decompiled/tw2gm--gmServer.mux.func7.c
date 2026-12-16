struct s_8c65e0_1 {
    struct s_8c65e0_2 *field_0;
    uint64_t field_8;
};
struct s_8c65e0_2 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 22 calls with inferred arguments
uint64_t main___gmServer__mux_func7(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint32_t g_e0ff30;
    uint64_t v8, v16, v17;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    uint64_t v6 = rdx;
    uint64_t v7 = rcx;
    while (true) {
        v8 = v1 - 0x78;
        if (v8 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v7;
        runtime_morestack(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_8c69a4 + 8);
        v5 = *(uint64_t*)(unknown_rsp_8c69a4 + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_8c69a4 + 0x18);
        v1 = unknown_rsp_8c69a4;
        v2 = unknown_r14_8c69a4;
        v3 = unknown_rbp_8c69a4;
        v6 = unknown_rdx_8c69a4;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v9 = v1 + 8;
    *(uint64_t*)v9 = v4;
    uint64_t v10 = v1 + 0x10;
    *(uint64_t*)v10 = v5;
    uint64_t v11 = v1 - 0x80;
    *(uint64_t*)v11 = *(uint64_t*)(v6 + 8);
    uint64_t v12 = *(uint64_t*)(v7 + 0x10);
    uint64_t v13 = net_url___URL__Query(v12, v5, v12) /* arguments inferred */;
    if (v13 != 0) {
        struct s_8c65e0_1 *v14 = (struct s_8c65e0_1 *)runtime_mapaccess1_faststr(&g_92ca60, v13, &g_94caf7, 4) /* arguments inferred */;
        struct s_8c65e0_2 *v15 = v14->field_0;
        if (v14->field_8 != 0) {
            v16 = v15->field_8;
            v17 = v15->field_0;
        } else {
            v17 = 0;
            v16 = 0;
        }
    } else {
        v17 = 0;
        v16 = 0;
    }
    uint64_t v18 = v1 - 0x88;
    *(uint64_t*)v18 = v17;
    uint64_t v19 = v1 - 0xb8;
    *(uint64_t*)v19 = v16;
    uint64_t v21;
    uint64_t v22;
    uint64_t v24;
    uint64_t v23;
    uint64_t v25;
    uint64_t v26;
    uint64_t v20 = main___gmServer__findByName(*(uint64_t*)v11, v17, v16, &rbx=v21, &rcx=v22, &rdi=v24, &rsi=v23, &r8=v25, &r9=v26) /* arguments inferred */;
    uint64_t v27 = v1 - 0x30;
    *(uint32_t*)v27 = v20;
    uint64_t v28 = v1 - 0x28;
    *(uint64_t*)v28 = v21;
    *(uint64_t*)(v1 - 0x20) = v22;
    uint64_t v29 = v1 - 0x18;
    *(uint64_t*)v29 = v24;
    *(uint64_t*)(v1 - 0x10) = v23;
    uint64_t v30 = v1 - 0x58;
    *(uint64_t*)v30 = *(uint64_t*)v27;
    uint64_t v31 = v1 - 0x50;
    *(uint128_t*)v31 = *(uint128_t*)v28;
    uint64_t v32 = v1 - 0x40;
    *(uint128_t*)v32 = *(uint128_t*)v29;
    if (v25 != 0) {
        uint64_t v33 = v1 - 0xb0;
        *(uint64_t*)v33 = v25;
        *(uint64_t*)v8 = v26;
        uint64_t v34 = runtime_makemap_small(v20) /* arguments inferred */;
        uint64_t v35 = v1 - 0x60;
        *(uint64_t*)v35 = v34;
        uint64_t *v36 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, v34, &g_94c153, 2) /* arguments inferred */;
        *v36 = (uint64_t)&g_8ea1c0;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierCX(v36) /* arguments inferred */;
        } else {
            v36[1] = (uint64_t)&g_d81120;
        }
        uint64_t v37 = ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v33 + 0x18))(*(uint64_t*)v8) /* arguments inferred */;
        uint64_t v38 = runtime_convTstring(v37) /* arguments inferred */;
        uint64_t v39 = v1 - 0x68;
        *(uint64_t*)v39 = v38;
        uint64_t *v40 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v35, &g_94c540, 3) /* arguments inferred */;
        *v40 = (uint64_t)&g_8ec380;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierDX(v40) /* arguments inferred */;
        } else {
            v40[1] = *(uint64_t*)v39;
        }
        return main___gmServer__writeJSON(*(uint64_t*)v11, *(uint64_t*)v9, *(uint64_t*)v10, 0x190, &g_8fd7e0, *(uint64_t*)v35) /* arguments inferred */;
    }
    uint64_t v41 = main_urlQueryEscape(*(uint64_t*)v18, *(uint64_t*)v19) /* arguments inferred */;
    uint64_t v42 = runtime_concatstring2(v1 - 0xa8, &g_959bc1, 0x14, v41) /* arguments inferred */;
    uint8_t v44;
    uint64_t v43 = main___gmServer__getOne(*(uint64_t*)v11, *(uint32_t*)v30, *(uint64_t*)v31, *(uint64_t*)(v1 - 0x48), *(uint64_t*)v32, *(uint64_t*)(v1 - 0x38), v42, &rbx=v44) /* arguments inferred */;
    if (v44 != 0) {
        return main___gmServer__writeJSON(*(uint64_t*)v11, *(uint64_t*)v9, *(uint64_t*)v10, 0xc8, &g_8fd7e0, v43) /* arguments inferred */;
    }
    uint64_t v45 = runtime_makemap_small(v43) /* arguments inferred */;
    uint64_t v46 = v1 - 0x70;
    *(uint64_t*)v46 = v45;
    uint64_t *v47 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, v45, &g_94c153, 2) /* arguments inferred */;
    *v47 = (uint64_t)&g_8ea1c0;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v47) /* arguments inferred */;
    } else {
        v47[1] = (uint64_t)&g_d81120;
    }
    uint64_t *v48 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v46, &g_94c540, 3) /* arguments inferred */;
    *v48 = (uint64_t)&g_8ec380;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v48) /* arguments inferred */;
    } else {
        v48[1] = (uint64_t)&g_aaacd0;
    }
    return main___gmServer__writeJSON(*(uint64_t*)v11, *(uint64_t*)v9, *(uint64_t*)v10, 0x1f6, &g_8fd7e0, *(uint64_t*)v46) /* arguments inferred */;
}
