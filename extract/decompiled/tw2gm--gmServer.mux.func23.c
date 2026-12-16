// assumes: go_internal_amd64 at 13 calls with inferred arguments
uint64_t main___gmServer__mux_func23(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint32_t g_e0ff30;
    uint64_t v8;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    uint64_t v6 = rdx;
    uint64_t v7 = rcx;
    while (true) {
        v8 = v1 - 0x68;
        if (v8 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v7;
        runtime_morestack(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_8b94ad + 8);
        v5 = *(uint64_t*)(unknown_rsp_8b94ad + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_8b94ad + 0x18);
        v1 = unknown_rsp_8b94ad;
        v2 = unknown_r14_8b94ad;
        v3 = unknown_rbp_8b94ad;
        v6 = unknown_rdx_8b94ad;
    }
    uint64_t v9 = v1 - 0xe8;
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v10 = v1 + 8;
    *(uint64_t*)v10 = v4;
    uint64_t v11 = v1 + 0x10;
    *(uint64_t*)v11 = v5;
    uint64_t v12 = *(uint64_t*)(v6 + 0x18);
    uint64_t *v13 = *(uint64_t **)(v6 + 0x10);
    uint64_t v14 = *(uint64_t*)(v6 + 0x20);
    uint64_t v15 = *(uint64_t*)(v6 + 8);
    uint64_t v16 = v1 - 0x80;
    *(uint64_t*)v16 = v15;
    uint32_t *v17 = *(uint32_t **)v7;
    if (*(uint64_t*)(v7 + 8) == 4 && *v17 == 0x54534f50) {
        uint64_t v18 = v1 - 0x70;
        *(uint64_t*)v18 = v12;
        uint64_t v19 = v1 - 0x78;
        *(uint64_t*)v19 = v14;
        uint64_t v20 = v1 + 0x18;
        *(uint64_t*)v20 = v7;
        uint64_t v21 = *v13;
        uint64_t v23;
        uint64_t v27;
        uint64_t v25;
        uint64_t v24;
        uint64_t v26;
        uint64_t v22 = ((uint64_t (*)())v21)(v7, v21, v7, v13, v12, v14, v15, v17, &rbx=v23, &rcx=v27, &rdi=v25, &rsi=v24, &r8=v26) /* arguments inferred */;
        if ((uint8_t)v25 == 0) {
            uint64_t v28 = fmt_Errorf(&g_95cd70, 0x15, 0, 0, 0) /* arguments inferred */;
            return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v18))(*(uint64_t*)v10, *(uint64_t*)v11, v28) /* arguments inferred */;
        }
        uint64_t v29 = v1 - 0x90;
        *(uint64_t*)v29 = v23;
        *(uint64_t*)v8 = v22;
        uint64_t v30 = v1 - 0x88;
        *(uint64_t*)v30 = v27;
        uint64_t v32;
        uint64_t v36;
        uint64_t v34;
        uint64_t v33;
        uint64_t v35;
        uint32_t v31 = main___gmServer__anyLive(*(uint64_t*)v16, /*?*/ v23, /*?*/ v27, /*?*/ v25, /*?*/ v24, /*?*/ v26, &rbx=v32, &rcx=v36, &rdi=v34, &rsi=v33, &r8=v35) /* arguments inferred */;
        uint64_t v37 = v1 - 0x30;
        *(uint32_t*)v37 = v31;
        uint64_t v38 = v1 - 0x28;
        *(uint64_t*)v38 = v32;
        *(uint64_t*)(v1 - 0x20) = v36;
        uint64_t v39 = v1 - 0x18;
        *(uint64_t*)v39 = v34;
        *(uint64_t*)(v1 - 0x10) = v33;
        uint64_t v40 = v1 - 0x58;
        *(uint64_t*)v40 = *(uint64_t*)v37;
        uint64_t v41 = v1 - 0x50;
        *(uint128_t*)v41 = *(uint128_t*)v38;
        uint64_t v42 = v1 - 0x40;
        *(uint128_t*)v42 = *(uint128_t*)v39;
        if (v35 == 0) {
            uint64_t v43 = *(uint64_t*)(*(uint64_t*)v19);
            *(uint64_t*)v9 = *(uint64_t*)v8;
            *(uint64_t*)(v1 - 0xe0) = *(uint64_t*)v29;
            *(uint64_t*)(v1 - 0xd8) = *(uint64_t*)v30;
            return ((uint64_t (*)())v43)(*(uint64_t*)v10, *(uint64_t*)v11, *(uint64_t*)v20, *(uint32_t*)v40, *(uint64_t*)v41, *(uint64_t*)(v1 - 0x48), *(uint64_t*)v42, *(uint64_t*)(v1 - 0x38), v43) /* arguments inferred */;
        }
        return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v18))(*(uint64_t*)v10, *(uint64_t*)v11) /* arguments inferred */;
    }
    uint64_t v45;
    uint64_t v46;
    uint64_t v47;
    uint64_t v48;
    uint64_t v44 = runtime_makemap_small(v4, v5, v7, v13, v12, v14, v15, v17, &rsi=v45, &r8=v46, &r9=v47, &r10=v48) /* arguments inferred */;
    uint64_t v49 = v1 - 0x60;
    *(uint64_t*)v49 = v44;
    uint64_t *v50 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, v44, &g_94c153, 2, /*?*/ v45, /*?*/ v46, /*?*/ v47, /*?*/ v48) /* arguments inferred */;
    *v50 = (uint64_t)&g_8ea1c0;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v50) /* arguments inferred */;
    } else {
        v50[1] = (uint64_t)&g_d81120;
    }
    uint64_t *v51 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v49, &g_94c540, 3) /* arguments inferred */;
    *v51 = (uint64_t)&g_8ec380;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v51) /* arguments inferred */;
    } else {
        v51[1] = (uint64_t)&g_aaac30;
    }
    return main___gmServer__writeJSON(*(uint64_t*)v16, *(uint64_t*)v10, *(uint64_t*)v11, 0x195, &g_8fd7e0, *(uint64_t*)v49) /* arguments inferred */;
}
