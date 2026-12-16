struct s_8bd9a0_1 {
    uint8_t pad_0[0xb0];
    uint64_t field_b0;
    uint64_t field_b8;
};
struct s_8bd9a0_2 {
    uint8_t pad_0[0x38];
    uint64_t field_38;
    uint64_t field_40;
};
struct s_8bd9a0_3 {
    uint8_t pad_0[0x38];
    uint64_t field_38;
    uint64_t field_40;
};
// assumes: go_internal_amd64 at 25 calls with inferred arguments
uint64_t main___adminAPI__passPassword(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8, uint64_t r9, uint64_t r10) {
    extern uint32_t g_de8f20;
    extern uint64_t g_d8ff70;
    uint64_t v12, v40, v41, v53, v54;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = r10;
    uint64_t v6 = r9;
    uint64_t v7 = rsi;
    uint64_t v8 = rdi;
    uint64_t v9 = rbx;
    uint64_t v10 = r8;
    uint64_t v11 = rcx;
    while (true) {
        v12 = v1 - 0x30;
        if (v12 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 0x18) = v4;
        *(uint64_t*)(v1 + 0x20) = v9;
        *(uint64_t*)(v1 + 0x28) = v11;
        *(uint64_t*)(v1 + 0x30) = v8;
        *(uint64_t*)(v1 + 0x38) = v7;
        *(uint64_t*)(v1 + 0x40) = v10;
        *(uint64_t*)(v1 + 0x48) = v6;
        *(uint64_t*)(v1 + 0x50) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_8bde65 + 0x18);
        v9 = *(uint64_t*)(unknown_rsp_8bde65 + 0x20);
        v11 = *(uint64_t*)(unknown_rsp_8bde65 + 0x28);
        v8 = *(uint64_t*)(unknown_rsp_8bde65 + 0x30);
        v7 = *(uint64_t*)(unknown_rsp_8bde65 + 0x38);
        v10 = *(uint64_t*)(unknown_rsp_8bde65 + 0x40);
        v6 = *(uint64_t*)(unknown_rsp_8bde65 + 0x48);
        v5 = *(uint64_t*)(unknown_rsp_8bde65 + 0x50);
        v1 = unknown_rsp_8bde65;
        v2 = unknown_r14_8bde65;
        v3 = unknown_rbp_8bde65;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v13 = v1 + 0x18;
    *(uint64_t*)v13 = v4;
    uint64_t v14 = v1 + 0x50;
    *(uint64_t*)v14 = v5;
    uint64_t v15 = v1 + 0x48;
    *(uint64_t*)v15 = v6;
    uint64_t v16 = v1 + 0x38;
    *(uint64_t*)v16 = v7;
    uint64_t v17 = v1 + 0x30;
    *(uint64_t*)v17 = v8;
    uint64_t v18 = v1 + 0x20;
    *(uint64_t*)v18 = v9;
    uint64_t v19 = v1 + 0x40;
    *(uint64_t*)v19 = v10;
    uint64_t v20 = v1 + 0x28;
    *(uint64_t*)v20 = v11;
    uint64_t v21 = *(uint64_t*)(v8 + 0xb8);
    uint64_t v24;
    uint64_t v23;
    uint64_t v22 = net_SplitHostPort(*(uint64_t*)(v8 + 0xb0), v21, v11, v8, v7, v10, v6, v5, v21, &rbx=v24, &rsi=v23) /* arguments inferred */;
    if (v23 != 0) {
        struct s_8bd9a0_1 *v25 = (struct s_8bd9a0_1 *)*(uint64_t*)v17;
        v22 = v25->field_b0;
        v24 = v25->field_b8;
    }
    uint64_t v26 = v1 - 0x68;
    *(uint64_t*)v26 = v24;
    uint64_t v27 = v1 - 0x50;
    *(uint64_t*)v27 = v22;
    uint64_t *v28 = *(uint64_t **)(*(uint64_t*)v13);
    uint64_t v29 = main___queryServer__allow(v28, v28[5], v22) /* arguments inferred */;
    if ((uint8_t)v29 == 0) {
        uint64_t v30 = runtime_makemap_small(v29) /* arguments inferred */;
        uint64_t v31 = v1 - 0x38;
        *(uint64_t*)v31 = v30;
        uint64_t *v32 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, v30, &g_9491a7, 2) /* arguments inferred */;
        *v32 = (uint64_t)&g_8e7280;
        if (g_de8f20 != 0) {
            runtime_gcWriteBarrierDX(v32) /* arguments inferred */;
        } else {
            v32[1] = (uint64_t)&g_d53d60;
        }
        uint64_t *v33 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, *(uint64_t*)v31, &g_949572, 3) /* arguments inferred */;
        *v33 = (uint64_t)&g_8e9340;
        if (g_de8f20 != 0) {
            runtime_gcWriteBarrierDX(v33) /* arguments inferred */;
        } else {
            v33[1] = (uint64_t)&g_a7cf10;
        }
        main_writeQueryJSON(*(uint64_t*)v18, *(uint64_t*)v20, 0x1ad, &g_8fa040, *(uint64_t*)v31) /* arguments inferred */;
        return 0;
    }
    if ((uint8_t)main___queryServer__authOKWith(*(uint64_t*)(*(uint64_t*)v13), *(uint64_t*)v17, *(uint64_t*)v16, *(uint64_t*)v19) /* arguments inferred */ != 0) {
        uint64_t *v34 = *(uint64_t **)(*(uint64_t*)v13);
        main___queryServer__note(v34, v34[6], *(uint64_t*)v27, *(uint64_t*)v26) /* arguments inferred */;
        return 1;
    }
    uint64_t *v35 = *(uint64_t **)(*(uint64_t*)v13);
    main___queryServer__note(v35, v35[5], *(uint64_t*)v27, *(uint64_t*)v26) /* arguments inferred */;
    struct s_8bd9a0_2 *v36 = (struct s_8bd9a0_2 *)*(uint64_t*)(*(uint64_t*)v17 + 0x10);
    uint64_t v37 = v1 - 0x40;
    *(uint64_t*)v37 = v36->field_38;
    uint64_t v38 = v1 - 0x60;
    *(uint64_t*)v38 = v36->field_40;
    uint64_t v39;
    strings_TrimSpace(*(uint64_t*)v15, *(uint64_t*)v14, &rbx=v39) /* arguments inferred */;
    if (v39 != 0) {
        v40 = *(uint64_t*)v14;
        v41 = *(uint64_t*)v15;
    } else {
        v40 = *(uint64_t*)v38;
        v41 = *(uint64_t*)v37;
    }
    uint64_t v42 = v1 - 0x70;
    *(uint64_t*)v42 = v40;
    uint64_t v43 = v1 - 0x58;
    *(uint64_t*)v43 = v41;
    uint64_t v44 = v1 - 0x28;
    *(uint128_t*)v44 = unknown_xmm15_8bdaf4;
    uint64_t v45 = v1 - 0x18;
    *(uint128_t*)v45 = unknown_xmm15_8bdaf4;
    uint64_t v46 = runtime_convTstring(*(uint64_t*)v27, *(uint64_t*)v26, v41) /* arguments inferred */;
    *(uint64_t*)v44 = (uint64_t)&g_8e9340;
    *(uint64_t*)(v1 - 0x20) = v46;
    uint64_t v47 = runtime_convTstring(*(uint64_t*)v43, *(uint64_t*)v42, (uint64_t)&g_8e9340) /* arguments inferred */;
    *(uint64_t*)v45 = (uint64_t)&g_8e9340;
    *(uint64_t*)(v1 - 0x10) = v47;
    fmt_Fprintf(&g_a7e520, g_d8ff70, &g_96bbae, 0x31, v44, 2, 2) /* arguments inferred */;
    uint64_t *v48 = *(uint64_t **)v17;
    struct s_8bd9a0_3 *v49 = (struct s_8bd9a0_3 *)v48[2];
    uint64_t v50 = v1 - 0x48;
    *(uint64_t*)v50 = v49->field_38;
    uint64_t v51 = v1 - 0x78;
    *(uint64_t*)v51 = v49->field_40;
    uint64_t v52;
    strings_TrimSpace(*(uint64_t*)v15, *(uint64_t*)v14, v48, &rbx=v52) /* arguments inferred */;
    if (v52 != 0) {
        v53 = *(uint64_t*)v14;
        v54 = *(uint64_t*)v15;
    } else {
        v53 = *(uint64_t*)v51;
        v54 = *(uint64_t*)v50;
    }
    uint64_t v55 = runtime_concatstring2(0, &g_95a291, 0x15, v54, v53) /* arguments inferred */;
    uint64_t v56 = main___adminAPI__audit(*(uint64_t*)v13, *(uint64_t*)v17, v55) /* arguments inferred */;
    uint64_t v57 = runtime_makemap_small(v56) /* arguments inferred */;
    *(uint64_t*)v12 = v57;
    uint64_t *v58 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, v57, &g_9491a7, 2) /* arguments inferred */;
    *v58 = (uint64_t)&g_8e7280;
    if (g_de8f20 != 0) {
        runtime_gcWriteBarrierDX(v58) /* arguments inferred */;
    } else {
        v58[1] = (uint64_t)&g_d53d60;
    }
    uint64_t *v59 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, *(uint64_t*)v12, &g_949572, 3) /* arguments inferred */;
    *v59 = (uint64_t)&g_8e9340;
    if (g_de8f20 != 0) {
        runtime_gcWriteBarrierDX(v59) /* arguments inferred */;
    } else {
        v59[1] = (uint64_t)&g_a7cf20;
    }
    main_writeQueryJSON(*(uint64_t*)v18, *(uint64_t*)v20, 0x191, &g_8fa040, *(uint64_t*)v12) /* arguments inferred */;
    return 0;
}
