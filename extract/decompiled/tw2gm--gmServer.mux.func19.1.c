struct s_8bc0c0_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bc0c0_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bc0c0_3 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bc0c0_4 {
    uint64_t field_0;
    struct s_8bc0c0_5 *field_8;
};
struct s_8bc0c0_5 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bc0c0_6 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bc0c0_7 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 11 calls with inferred arguments
uint64_t main___gmServer__mux_func19_1(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi) {
    extern uint32_t g_e0ff30;
    uint64_t v12, v54, v55;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint128_t v4 = xmm15;
    uint32_t v5 = rax;
    uint64_t v6 = rbx;
    uint64_t v7 = rcx;
    uint64_t v8 = rdi;
    uint64_t v9 = rsi;
    uint64_t v10 = rdx;
    uint64_t v11 = mxcsr;
    while (true) {
        v12 = v1 - 0x60;
        if (v12 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint32_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v6;
        *(uint64_t*)(v1 + 0x18) = v7;
        *(uint64_t*)(v1 + 0x20) = v8;
        *(uint64_t*)(v1 + 0x28) = v9;
        runtime_morestack(/* unknown arguments */);
        v5 = *(uint32_t*)(unknown_rsp_8bc460 + 8);
        v6 = *(uint64_t*)(unknown_rsp_8bc460 + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_8bc460 + 0x18);
        v8 = *(uint64_t*)(unknown_rsp_8bc460 + 0x20);
        v9 = *(uint64_t*)(unknown_rsp_8bc460 + 0x28);
        v1 = unknown_rsp_8bc460;
        v2 = unknown_r14_8bc460;
        v3 = unknown_rbp_8bc460;
        v4 = unknown_xmm15_8bc460;
        v10 = unknown_rdx_8bc460;
        v11 = unknown_mxcsr_8bc460;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v13 = v1 - 0x18;
    *(uint128_t*)v13 = v4;
    uint64_t v14 = v1 - 0x81;
    *(uint8_t*)v14 = 0;
    uint64_t v15 = v1 + 8;
    *(uint32_t*)v15 = v5;
    uint64_t v16 = v1 + 0x10;
    *(uint64_t*)v16 = v6;
    uint64_t v17 = v1 + 0x18;
    *(uint64_t*)v17 = v7;
    uint64_t v18 = v1 + 0x20;
    *(uint64_t*)v18 = v8;
    uint64_t v19 = v1 + 0x28;
    *(uint64_t*)v19 = v9;
    uint64_t v20 = v1 - 0x50;
    *(uint64_t*)v20 = *(uint64_t*)(v10 + 0x30);
    uint64_t v21 = v1 - 0x68;
    *(uint64_t*)v21 = *(uint64_t*)(v10 + 0x50);
    uint64_t v22 = v1 - 0x48;
    *(uint64_t*)v22 = *(uint64_t*)(v10 + 0x58);
    uint64_t v23 = v1 - 0x40;
    uint64_t v24 = *(uint64_t*)(v10 + 0x10);
    uint64_t v25 = *(uint64_t*)(v10 + 0x18);
    uint64_t v26 = *(uint64_t*)(v10 + 0x20);
    uint64_t v27 = *(uint64_t*)(v10 + 0x28);
    *(uint64_t*)v23 = *(uint64_t*)(v10 + 0x38);
    uint64_t v28 = v1 - 0x58;
    *(uint64_t*)v28 = *(uint64_t*)(v10 + 0x40);
    *(uint64_t*)v12 = *(uint64_t*)(v10 + 0x48);
    uint64_t v29 = v1 - 0x28;
    uint64_t v30 = *(uint64_t*)(v10 + 8);
    *(uint128_t*)v29 = v4;
    *(uint64_t*)v29 = (uint64_t)main___gmServer__mux_func19_1_1 /* 0x8bc500 */;
    *(uint64_t*)(v1 - 0x20) = v30;
    uint64_t v31 = v1 - 0x10;
    *(uint64_t*)v31 = v29;
    *(uint8_t*)v14 = 1;
    uint64_t v32 = v1 - 0x80;
    *(uint64_t*)v32 = *(uint64_t*)v17;
    uint64_t v33 = v1 - 0x70;
    *(uint64_t*)v33 = *(uint64_t*)v18;
    *(uint64_t*)(v1 - 0xe0) = v25;
    *(uint64_t*)(v1 - 0xd8) = v26;
    *(uint64_t*)(v1 - 0xd0) = v27;
    uint64_t v34;
    main___gmServer__postOne(v24, *(uint32_t*)v15, *(uint64_t*)v16, *(uint64_t*)v32, *(uint64_t*)v33, *(uint64_t*)v19, &g_952658, 0xe, *(uint64_t*)v16, &rbx=v34) /* arguments inferred */;
    uint64_t v35 = v1 - 0x78;
    *(uint64_t*)v35 = v34;
    uint32_t *v36 = *(uint32_t **)v20;
    uint32_t v37 = *v36;
    bool v38 = v37 == 0;
    *v36 = v38 ? 1 : v37;
    if (!v38) {
        sync___Mutex__lockSlow(v36) /* arguments inferred */;
        v36 = *(uint32_t **)v20;
    }
    uint64_t v39 = v1 - 0x38;
    *(uint128_t*)v39 = unknown_xmm15_8bc20b;
    *(uint64_t*)v39 = (uint64_t)main___gmServer__mux_func19_1_2 /* 0x8bc4a0 */;
    *(uint64_t*)(v1 - 0x30) = (uint64_t)v36;
    *(uint64_t*)v13 = v39;
    *(uint8_t*)v14 = 3;
    struct s_8bc0c0_1 *v40 = (struct s_8bc0c0_1 *)runtime_mapaccess1_faststr(&g_8fd7e0) /* arguments inferred */;
    uint8_t *v41 = v40->field_8;
    if (v40->field_0 == (uint64_t)&g_8ea1c0 && *v41 != 0) {
        uint64_t *v42 = *(uint64_t **)v23;
        *v42 = *v42 + 1;
        struct s_8bc0c0_2 *v43 = (struct s_8bc0c0_2 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v35, &g_94cbb7, 4, (uint64_t)&g_8ea1c0) /* arguments inferred */;
        uint64_t *v44 = v43->field_8;
        if (v43->field_0 == (uint64_t)&g_8eab00) {
            uint64_t v45 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v11, src=(uint64_t)*v44);
            uint64_t *v46 = *(uint64_t **)v28;
            *v46 = *v46 + v45;
        }
        struct s_8bc0c0_3 *v47 = (struct s_8bc0c0_3 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v35, &g_94e45d, 7, (uint64_t)&g_8eab00) /* arguments inferred */;
        uint64_t *v48 = v47->field_8;
        if (v47->field_0 == (uint64_t)&g_8eab00) {
            uint64_t v49 = __x86_float_bits64_integer_bits64_to_signed_truncate__r8(mxcsr=v11, src=(uint64_t)*v48);
            uint64_t *v50 = *(uint64_t **)v12;
            *v50 = *v50 + v49;
        }
        uint64_t *v51 = *(uint64_t **)v21;
        if (v51[1] == 0) {
            struct s_8bc0c0_4 *v52 = (struct s_8bc0c0_4 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v35, &g_94c540, 3, (uint64_t)&g_8eab00, v51) /* arguments inferred */;
            struct s_8bc0c0_5 *v53 = v52->field_8;
            if (v52->field_0 != (uint64_t)&g_8ec380) {
                v54 = 0;
                v55 = 0;
            } else {
                v54 = v53->field_0;
                v55 = v53->field_8;
            }
            if (v55 != 0) {
                struct s_8bc0c0_6 *v56 = (struct s_8bc0c0_6 *)*(uint64_t*)v21;
                v56->field_8 = v55;
                if (g_e0ff30 != 0) {
                    runtime_gcWriteBarrierSI(v52) /* arguments inferred */;
                } else {
                    v56->field_0 = v54;
                }
            }
        }
        uint64_t *v57 = *(uint64_t **)v22;
        if (*v57 == 0) {
            struct s_8bc0c0_7 *v58 = (struct s_8bc0c0_7 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v35, &g_94cf1f, 5, (uint64_t)&g_8eab00, v57) /* arguments inferred */;
            uint64_t *v59 = v58->field_8;
            if (v58->field_0 == (uint64_t)&g_8eab00) {
                uint64_t v60 = __x86_float_bits64_integer_bits64_to_signed_truncate__rax(mxcsr=v11, src=(uint64_t)*v59);
                *(uint64_t*)(*(uint64_t*)v22) = v60;
            }
        }
    }
    *(uint8_t*)v14 = 1;
    uint64_t v61 = *(uint64_t*)(*(uint64_t*)v13);
    ((uint64_t (*)())v61)(v61) /* arguments inferred */;
    *(uint8_t*)v14 = 0;
    uint64_t v62 = *(uint64_t*)(*(uint64_t*)v31);
    return ((uint64_t (*)())v62)(v62) /* arguments inferred */;
}
