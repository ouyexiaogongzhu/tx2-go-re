struct s_8c2060_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c2060_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c2060_3 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c2060_4 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c2060_5 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c2060_6 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c2060_7 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c2060_8 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c2060_9 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c2060_10 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c2060_11 {
    uint64_t field_0;
    struct s_8c2060_12 *field_8;
};
struct s_8c2060_12 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c2060_13 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 17 calls with inferred arguments
uint64_t main___gmServer__mux_func15_1(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi) {
    extern uint32_t g_e0ff30;
    uint64_t v12, v74, v75;
    uint64_t *v68;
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
        v12 = v1 - 0x90;
        if (v12 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint32_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v6;
        *(uint64_t*)(v1 + 0x18) = v7;
        *(uint64_t*)(v1 + 0x20) = v8;
        *(uint64_t*)(v1 + 0x28) = v9;
        runtime_morestack(/* unknown arguments */);
        v5 = *(uint32_t*)(unknown_rsp_8c25b4 + 8);
        v6 = *(uint64_t*)(unknown_rsp_8c25b4 + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_8c25b4 + 0x18);
        v8 = *(uint64_t*)(unknown_rsp_8c25b4 + 0x20);
        v9 = *(uint64_t*)(unknown_rsp_8c25b4 + 0x28);
        v1 = unknown_rsp_8c25b4;
        v2 = unknown_r14_8c25b4;
        v3 = unknown_rbp_8c25b4;
        v4 = unknown_xmm15_8c25b4;
        v10 = unknown_rdx_8c25b4;
        v11 = unknown_mxcsr_8c25b4;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v13 = v1 - 0x18;
    *(uint128_t*)v13 = v4;
    uint64_t v14 = v1 - 0xb5;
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
    *(uint64_t*)v12 = *(uint64_t*)(v10 + 0x30);
    uint64_t v20 = v1 - 0x98;
    *(uint64_t*)v20 = *(uint64_t*)(v10 + 0x88);
    uint64_t v21 = v1 - 0x40;
    uint64_t v22 = *(uint64_t*)(v10 + 0x10);
    uint64_t v23 = *(uint64_t*)(v10 + 0x18);
    uint64_t v24 = *(uint64_t*)(v10 + 0x20);
    uint64_t v25 = *(uint64_t*)(v10 + 0x28);
    *(uint64_t*)v21 = *(uint64_t*)(v10 + 0x38);
    uint64_t v26 = v1 - 0x70;
    *(uint64_t*)v26 = *(uint64_t*)(v10 + 0x40);
    uint64_t v27 = v1 - 0x68;
    *(uint64_t*)v27 = *(uint64_t*)(v10 + 0x48);
    uint64_t v28 = v1 - 0x48;
    *(uint64_t*)v28 = *(uint64_t*)(v10 + 0x50);
    uint64_t v29 = v1 - 0x80;
    *(uint64_t*)v29 = *(uint64_t*)(v10 + 0x58);
    uint64_t v30 = v1 - 0x60;
    *(uint64_t*)v30 = *(uint64_t*)(v10 + 0x60);
    uint64_t v31 = v1 - 0x50;
    *(uint64_t*)v31 = *(uint64_t*)(v10 + 0x68);
    uint64_t v32 = v1 - 0x78;
    *(uint64_t*)v32 = *(uint64_t*)(v10 + 0x70);
    uint64_t v33 = v1 - 0x88;
    *(uint64_t*)v33 = *(uint64_t*)(v10 + 0x78);
    uint64_t v34 = v1 - 0x58;
    *(uint64_t*)v34 = *(uint64_t*)(v10 + 0x80);
    uint64_t v35 = v1 - 0x28;
    uint64_t v36 = *(uint64_t*)(v10 + 8);
    *(uint128_t*)v35 = v4;
    *(uint64_t*)v35 = (uint64_t)main___gmServer__mux_func15_1_1 /* 0x8c2640 */;
    *(uint64_t*)(v1 - 0x20) = v36;
    uint64_t v37 = v1 - 0x10;
    *(uint64_t*)v37 = v35;
    *(uint8_t*)v14 = 1;
    uint64_t v38 = v1 - 0xb4;
    *(uint32_t*)v38 = *(uint32_t*)v15;
    uint64_t v39 = v1 - 0xb0;
    *(uint64_t*)v39 = *(uint64_t*)v17;
    uint64_t v40 = v1 - 0xa0;
    *(uint64_t*)v40 = *(uint64_t*)v18;
    *(uint64_t*)(v1 - 0x110) = v23;
    *(uint64_t*)(v1 - 0x108) = v24;
    *(uint64_t*)(v1 - 0x100) = v25;
    uint64_t v41;
    main___gmServer__postOne(v22, *(uint32_t*)v38, *(uint64_t*)v16, *(uint64_t*)v39, *(uint64_t*)v40, *(uint64_t*)v19, &g_9534a6, 0xf, *(uint64_t*)v16, &rbx=v41) /* arguments inferred */;
    uint64_t v42 = v1 - 0xa8;
    *(uint64_t*)v42 = v41;
    uint32_t *v43 = *(uint32_t **)v12;
    uint32_t v44 = *v43;
    bool v45 = v44 == 0;
    *v43 = v45 ? 1 : v44;
    if (!v45) {
        sync___Mutex__lockSlow(v43) /* arguments inferred */;
        v43 = *(uint32_t **)v12;
    }
    uint64_t v46 = v1 - 0x38;
    *(uint128_t*)v46 = unknown_xmm15_8c2200;
    *(uint64_t*)v46 = (uint64_t)main___gmServer__mux_func15_1_2 /* 0x8c25e0 */;
    *(uint64_t*)(v1 - 0x30) = (uint64_t)v43;
    *(uint64_t*)v13 = v46;
    *(uint8_t*)v14 = 3;
    struct s_8c2060_1 *v47 = (struct s_8c2060_1 *)runtime_mapaccess1_faststr(&g_8fd7e0) /* arguments inferred */;
    uint8_t *v48 = v47->field_8;
    if (v47->field_0 == (uint64_t)&g_8ea1c0 && *v48 != 0) {
        uint64_t *v49 = *(uint64_t **)v21;
        *v49 = *v49 + 1;
        struct s_8c2060_2 *v50 = (struct s_8c2060_2 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v42, &g_94c4f5, 3, (uint64_t)&g_8ea1c0) /* arguments inferred */;
        uint64_t *v51 = v50->field_8;
        if (v50->field_0 == (uint64_t)&g_8eab00) *(uint64_t*)(*(uint64_t*)v26) = *v51;
        struct s_8c2060_3 *v52 = (struct s_8c2060_3 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v42, &g_94c9ef, 4, (uint64_t)&g_8eab00) /* arguments inferred */;
        uint64_t *v53 = v52->field_8;
        if (v52->field_0 == (uint64_t)&g_8eab00) *(uint64_t*)(*(uint64_t*)v27) = *v53;
        struct s_8c2060_4 *v54 = (struct s_8c2060_4 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v42, &g_94c4aa, 3, (uint64_t)&g_8eab00) /* arguments inferred */;
        uint64_t *v55 = v54->field_8;
        if (v54->field_0 == (uint64_t)&g_8eab00) *(uint64_t*)(*(uint64_t*)v28) = *v55;
        struct s_8c2060_5 *v56 = (struct s_8c2060_5 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v42, &g_94c123, 2, (uint64_t)&g_8eab00) /* arguments inferred */;
        uint64_t *v57 = v56->field_8;
        if (v56->field_0 == (uint64_t)&g_8eab00) *(uint64_t*)(*(uint64_t*)v29) = *v57;
        struct s_8c2060_6 *v58 = (struct s_8c2060_6 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v42, &g_94cf7e, 5, (uint64_t)&g_8eab00) /* arguments inferred */;
        uint64_t *v59 = v58->field_8;
        if (v58->field_0 == (uint64_t)&g_8eab00) *(uint64_t*)(*(uint64_t*)v30) = *v59;
        struct s_8c2060_7 *v60 = (struct s_8c2060_7 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v42, &g_94e162, 7, (uint64_t)&g_8eab00) /* arguments inferred */;
        uint64_t *v61 = v60->field_8;
        if (v60->field_0 == (uint64_t)&g_8eab00) *(uint64_t*)(*(uint64_t*)v31) = *v61;
        struct s_8c2060_8 *v62 = (struct s_8c2060_8 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v42, &g_94f5d5, 9, (uint64_t)&g_8eab00) /* arguments inferred */;
        uint64_t *v63 = v62->field_8;
        if (v62->field_0 == (uint64_t)&g_8eab00) {
            uint64_t v64 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v11, src=(uint64_t)*v63);
            uint64_t *v65 = *(uint64_t **)v32;
            *v65 = *v65 + v64;
        }
        struct s_8c2060_9 *v66 = (struct s_8c2060_9 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v42, &g_95007b, 0xa, (uint64_t)&g_8eab00) /* arguments inferred */;
        uint64_t *v67 = v66->field_8;
        if (v66->field_0 != (uint64_t)&g_8eab00) {
            v68 = &g_8eab00;
        } else {
            uint64_t v69 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v11, src=(uint64_t)*v67);
            v68 = *(uint64_t **)v33;
            *v68 = *v68 + v69;
        }
        struct s_8c2060_10 *v70 = (struct s_8c2060_10 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v42, &g_94e177, 7, v68) /* arguments inferred */;
        uint8_t *v71 = v70->field_8;
        if (v70->field_0 == (uint64_t)&g_8ea1c0 && *v71 != 0) *(uint8_t*)(*(uint64_t*)v34) = 1;
        struct s_8c2060_11 *v72 = (struct s_8c2060_11 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v42, &g_94e42c, 7, (uint64_t)&g_8ea1c0) /* arguments inferred */;
        struct s_8c2060_12 *v73 = v72->field_8;
        if (v72->field_0 != (uint64_t)&g_8ec380) {
            v74 = 0;
            v75 = 0;
        } else {
            v74 = v73->field_0;
            v75 = v73->field_8;
        }
        if (v75 != 0) {
            struct s_8c2060_13 *v76 = (struct s_8c2060_13 *)*(uint64_t*)v20;
            v76->field_8 = v75;
            if (g_e0ff30 != 0) {
                runtime_gcWriteBarrier(v74) /* arguments inferred */;
            } else {
                v76->field_0 = v74;
            }
        }
    }
    *(uint8_t*)v14 = 1;
    uint64_t v77 = *(uint64_t*)(*(uint64_t*)v13);
    ((uint64_t (*)())v77)(v77) /* arguments inferred */;
    *(uint8_t*)v14 = 0;
    uint64_t v78 = *(uint64_t*)(*(uint64_t*)v37);
    return ((uint64_t (*)())v78)(v78) /* arguments inferred */;
}
