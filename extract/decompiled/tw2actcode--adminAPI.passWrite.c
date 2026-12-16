struct s_8bdea0_1 {
    uint8_t pad_0[0xb0];
    uint64_t field_b0;
    uint64_t field_b8;
};
// assumes: go_internal_amd64 at 24 calls with inferred arguments
uint64_t main___adminAPI__passWrite(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8, uint64_t r9, uint64_t r10) {
    extern uint32_t g_de8f20;
    flags_t v42;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rsi;
    uint64_t v5 = r10;
    uint64_t v6 = r9;
    uint64_t v7 = rcx;
    uint64_t v8 = rbx;
    uint64_t v9 = rdi;
    uint64_t v10 = rax;
    uint64_t v11 = r8;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v10;
        *(uint64_t*)(v1 + 0x10) = v8;
        *(uint64_t*)(v1 + 0x18) = v7;
        *(uint64_t*)(v1 + 0x20) = v9;
        *(uint64_t*)(v1 + 0x28) = v4;
        *(uint64_t*)(v1 + 0x30) = v11;
        *(uint64_t*)(v1 + 0x38) = v6;
        *(uint64_t*)(v1 + 0x40) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v10 = *(uint64_t*)(unknown_rsp_8be2c6 + 8);
        v8 = *(uint64_t*)(unknown_rsp_8be2c6 + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_8be2c6 + 0x18);
        v9 = *(uint64_t*)(unknown_rsp_8be2c6 + 0x20);
        v4 = *(uint64_t*)(unknown_rsp_8be2c6 + 0x28);
        v11 = *(uint64_t*)(unknown_rsp_8be2c6 + 0x30);
        v6 = *(uint64_t*)(unknown_rsp_8be2c6 + 0x38);
        v5 = *(uint64_t*)(unknown_rsp_8be2c6 + 0x40);
        v1 = unknown_rsp_8be2c6;
        v2 = unknown_r14_8be2c6;
        v3 = unknown_rbp_8be2c6;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v12 = v1 + 0x28;
    *(uint64_t*)v12 = v4;
    *(uint64_t*)(v1 + 0x40) = v5;
    *(uint64_t*)(v1 + 0x38) = v6;
    uint64_t v13 = v1 + 0x18;
    *(uint64_t*)v13 = v7;
    uint64_t v14 = v1 + 0x10;
    *(uint64_t*)v14 = v8;
    uint64_t v15 = v1 + 0x20;
    *(uint64_t*)v15 = v9;
    uint64_t v16 = v1 + 8;
    *(uint64_t*)v16 = v10;
    if (*(uint8_t*)(v10 + 0x18) == 0) {
        uint64_t v17 = runtime_concatstring2(0, &g_95e208, 0x18, v4, v11, v11, v6, v5) /* arguments inferred */;
        uint64_t v18 = main___adminAPI__audit(*(uint64_t*)v16, *(uint64_t*)v15, v17) /* arguments inferred */;
        uint64_t v19 = runtime_makemap_small(v18) /* arguments inferred */;
        uint64_t v20 = v1 - 0x30;
        *(uint64_t*)v20 = v19;
        uint64_t *v21 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, v19, &g_9491a7, 2) /* arguments inferred */;
        *v21 = (uint64_t)&g_8e7280;
        if (g_de8f20 != 0) {
            runtime_gcWriteBarrierDX(v21) /* arguments inferred */;
        } else {
            v21[1] = (uint64_t)&g_d53d60;
        }
        uint64_t *v22 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, *(uint64_t*)v20, &g_949572, 3) /* arguments inferred */;
        *v22 = (uint64_t)&g_8e9340;
        if (g_de8f20 != 0) {
            runtime_gcWriteBarrierDX(v22) /* arguments inferred */;
        } else {
            v22[1] = (uint64_t)&g_a7cf30;
        }
        main_writeQueryJSON(*(uint64_t*)v14, *(uint64_t*)v13, 0x193, &g_8fa040, *(uint64_t*)v20) /* arguments inferred */;
        return 0;
    }
    uint64_t v23 = v1 + 0x30;
    *(uint64_t*)v23 = v11;
    *(uint64_t*)v12 = v4;
    uint64_t v25;
    uint64_t v24;
    uint64_t v26 = net_SplitHostPort(*(uint64_t*)(v9 + 0xb0), *(uint64_t*)(v9 + 0xb8), v7, v9, v4, v11, v6, v5, &rbx=v25, &rsi=v24) /* arguments inferred */;
    if (v24 != 0) {
        struct s_8bdea0_1 *v27 = (struct s_8bdea0_1 *)*(uint64_t*)v15;
        v26 = v27->field_b0;
        v25 = v27->field_b8;
    }
    uint64_t v28 = v1 - 0x48;
    *(uint64_t*)v28 = v25;
    uint64_t v29 = v1 - 0x40;
    *(uint64_t*)v29 = v26;
    uint32_t *v30 = *(uint32_t **)v16;
    uint32_t *v31 = v30 + 0xe /* 0x38 bytes */;
    uint32_t v32 = *v31;
    bool v33 = v32 == 0;
    *v31 = v33 ? 1 : v32;
    uint64_t v34 = v1 - 0x38;
    *(uint64_t*)v34 = (uint64_t)v31;
    if (!v33) {
        sync___Mutex__lockSlow(v31) /* arguments inferred */;
        v26 = *(uint64_t*)v29;
        v30 = *(uint32_t **)v16;
    }
    uint8_t v35 = main_allowWin(*(uint64_t*)(v30 + 0x10 /* 0x40 bytes */), v26) /* arguments inferred */;
    uint8_t v36 = v35;
    uint64_t v37 = v1 - 0x49;
    *(uint8_t*)v37 = v36;
    if (v36 != 0) {
        main_noteWin(*(uint64_t*)(*(uint64_t*)v16 + 0x40), *(uint64_t*)v29, *(uint64_t*)v28) /* arguments inferred */;
        v35 = *(uint8_t*)v37;
    }
    uint32_t *v38 = *(uint32_t **)v16;
    uint32_t *v39 = v38 + 0xe /* 0x38 bytes */;
    uint32_t v40 = *v39;
    *v39 = v40 - 1;
    uint32_t v41 = v40 - 1;
    if (v41 != 0) {
        sync___Mutex__unlockSlow(*(uint64_t*)v34, v41) /* arguments inferred */;
        v38 = *(uint32_t **)v16;
        v42 = __flags_x86_logic_and8(*(uint8_t*)v37, *(uint8_t*)v37);
    } else {
        uint8_t v43 = v35;
        v42 = __flags_x86_logic_and8(v43, v43);
    }
    if (__x86_cond_ne(v42)) return 1;
    uint64_t v44 = runtime_concatstring2(0, &g_95584f, 0x12, *(uint64_t*)v12, *(uint64_t*)v23, v38) /* arguments inferred */;
    uint64_t v45 = main___adminAPI__audit(*(uint64_t*)v16, *(uint64_t*)v15, v44) /* arguments inferred */;
    uint64_t v46 = runtime_makemap_small(v45) /* arguments inferred */;
    uint64_t v47 = v1 - 0x20;
    *(uint64_t*)v47 = v46;
    uint64_t *v48 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, v46, &g_9491a7, 2) /* arguments inferred */;
    *v48 = (uint64_t)&g_8e7280;
    if (g_de8f20 != 0) {
        runtime_gcWriteBarrierDX(v48) /* arguments inferred */;
    } else {
        v48[1] = (uint64_t)&g_d53d60;
    }
    uint64_t v49 = v1 - 0x18;
    *(uint128_t*)v49 = unknown_xmm15_8be080;
    *(uint64_t*)v49 = (uint64_t)&g_8e8a80;
    *(uint64_t*)(v1 - 0x10) = (uint64_t)&g_a7c938;
    uint64_t v50 = fmt_Sprintf(&g_96dd0d, 0x3a, v49, 1, 1) /* arguments inferred */;
    uint64_t v51 = runtime_convTstring(v50) /* arguments inferred */;
    uint64_t v52 = v1 - 0x28;
    *(uint64_t*)v52 = v51;
    uint64_t *v53 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, *(uint64_t*)v47, &g_949572, 3) /* arguments inferred */;
    *v53 = (uint64_t)&g_8e9340;
    if (g_de8f20 != 0) {
        runtime_gcWriteBarrierDX(v53) /* arguments inferred */;
    } else {
        v53[1] = *(uint64_t*)v52;
    }
    main_writeQueryJSON(*(uint64_t*)v14, *(uint64_t*)v13, 0x1ad, &g_8fa040, *(uint64_t*)v47) /* arguments inferred */;
    return 0;
}
