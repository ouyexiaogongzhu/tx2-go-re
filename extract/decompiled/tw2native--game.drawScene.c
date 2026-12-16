struct s_7878a0_1 {
    uint32_t field_0;
    uint8_t field_4;
};
struct s_7878a0_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_7878a0_3 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_7878a0_4 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
    uint8_t pad_18[8];
    uint64_t field_20;
    uint8_t pad_28[0x10];
    uint64_t field_38;
    uint8_t pad_40[0x18];
    uint64_t field_58;
};
struct s_7878a0_5 {
    uint64_t field_0;
    uint8_t pad_8[8];
    uint64_t field_10;
};
struct s_7878a0_6 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_7878a0_7 {
    uint8_t pad_0[0x10];
    uint64_t field_10;
    uint8_t pad_18[8];
    uint64_t field_20;
    uint8_t pad_28[0x40];
    uint8_t field_68;
};
struct s_7878a0_8 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_7878a0_9 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_7878a0_10 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
// assumes: go_internal_amd64 at 46 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main___game__drawScene(uint64_t *rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8) {
    extern uint32_t g_193bc50;
    extern uint64_t g_aa9610, g_aa9778, g_aa95e0, g_aa94b8, g_aa95a8, g_aa9850, g_aa9628, g_aa9500, g_aa97b0, g_aa9758, g_aa95d0, g_aa97f8, g_aa9540, g_aa9740, g_aa9858, g_aa9648, g_aa99e0, g_aa9a98, g_aa9c38, g_aaa498, g_aa9d28, g_aa9c18, g_aa9fc8;
    uint8_t v54;
    uint64_t v11, v35, v40, v55, v68, v86, v97, v107, v108, v109, v115, v116, v183, v199, v202;
    flags_t v23, v34, v46, v51;
    struct s_7878a0_10 *v198;
    struct s_7878a0_3 *v91;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rsi;
    uint64_t *v5 = rax;
    uint64_t v6 = r8;
    uint64_t v7 = rdi;
    uint64_t v8 = rcx;
    uint64_t v9 = rbx;
    uint64_t v10 = mxcsr;
    while (true) {
        v11 = v1 - 0x238;
        if (v11 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = (uint64_t)v5;
        *(uint64_t*)(v1 + 0x10) = v9;
        *(uint64_t*)(v1 + 0x18) = v8;
        *(uint64_t*)(v1 + 0x20) = v7;
        *(uint64_t*)(v1 + 0x28) = v4;
        *(uint64_t*)(v1 + 0x30) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t **)(unknown_rsp_788ba4 + 8);
        v9 = *(uint64_t*)(unknown_rsp_788ba4 + 0x10);
        v8 = *(uint64_t*)(unknown_rsp_788ba4 + 0x18);
        v7 = *(uint64_t*)(unknown_rsp_788ba4 + 0x20);
        v4 = *(uint64_t*)(unknown_rsp_788ba4 + 0x28);
        v6 = *(uint64_t*)(unknown_rsp_788ba4 + 0x30);
        v1 = unknown_rsp_788ba4;
        v2 = unknown_r14_788ba4;
        v3 = unknown_rbp_788ba4;
        v10 = unknown_mxcsr_788ba4;
    }
    uint64_t v12 = v1 - 8;
    *(uint64_t*)v12 = v3;
    *(uint64_t*)(v1 + 0x28) = v4;
    struct s_7878a0_1 *v13 = (struct s_7878a0_1 *)v5[4];
    if (v5[5] != 5 || v13->field_0 != 0x6c726f77 || v13->field_4 != 0x64) {
        main___scrollBG__draw(v5 + 0x29 /* 0x148 bytes */, v9, v8, v7, v4, v6) /* arguments inferred */;
        return;
    }
    uint64_t v14 = v1 + 0x30;
    *(uint64_t*)v14 = v6;
    uint64_t v15 = v1 + 8;
    *(uint64_t*)v15 = (uint64_t)v5;
    uint64_t v16 = v1 - 0x108;
    *(uint64_t*)v16 = v4;
    uint64_t v17 = v1 - 0x1b8;
    *(uint64_t*)v17 = v7;
    uint64_t v18 = v1 - 0x1c0;
    *(uint64_t*)v18 = v8;
    uint64_t v19 = v1 + 0x10;
    *(uint64_t*)v19 = v9;
    uint64_t v20 = v1 - 0x1c8;
    *(uint64_t*)v20 = *(uint64_t*)(v9 + 8);
    uint64_t v21 = v5[0x13];
    uint64_t v22 = v1 - 0x1d0;
    *(uint64_t*)v22 = v21;
    if (v21 != 0xe) {
        main___canvas__paperFill(v9, 0xdde7e6, 0xe8d9b6, v7, v4, v6, v21) /* arguments inferred */;
        v23 = __flags_x86_subtract_subtract64(*(uint64_t*)v22, 0xe);
    } else {
        main___canvas__paperFill(v9, 0xbcbeb8, 0xcbccc4, v7, v4, v6, v21) /* arguments inferred */;
        v23 = __flags_x86_subtract_subtract64(*(uint64_t*)v22, 0xe);
    }
    uint128_t v24 = __x86_float_bits64_integer_bits64_from_signed__xmm1(mxcsr=v10, xmm1=0, src=*(uint64_t*)v20);
    uint128_t v25 = __x86_float_bits64_multiply__xmm1(mxcsr=v10, xmm1=v24, src=(uint64_t)g_aa9610);
    uint64_t v26 = v1 - 0x1f0;
    *(uint64_t*)v26 = v25;
    uint64_t *v27 = *(uint64_t **)v19;
    uint128_t v28 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v10, xmm0=0, src=*v27);
    uint128_t v29 = __x86_float_bits64_multiply__xmm0(mxcsr=v10, xmm0=v28, src=(uint64_t)g_aa9778);
    *(uint64_t*)(v1 - 0x228) = v29;
    uint128_t v30 = __x86_float_bits64_multiply__xmm3(mxcsr=v10, xmm3=(uint128_t)g_aa95e0, src=(uint64_t)v25);
    *(uint64_t*)(v1 - 0x230) = v30;
    uint32_t v31 = (uint32_t)(__x86_cond_e(v23) ? 0xa63a24 : 0xbf8a49);
    uint64_t v32 = v1 - 0x260;
    *(uint32_t*)v32 = v31;
    main___canvas__glow(v27, v31, 0x1a) /* arguments inferred */;
    uint64_t v33 = main___canvas__disc(*(uint64_t*)v19, *(uint32_t*)v32, 0x3e) /* arguments inferred */;
    if (*(uint64_t*)v22 == 0xe) {
        v34 = __flags_x86_subtract_subtract64(*(uint64_t*)v22, 0xe);
    } else {
        v35 = v1 - 0x198;
        uint64_t v36 = v1 - 0x2c8;
        uint64_t v37 = *(uint64_t*)(*(uint64_t*)v19);
        *(uint64_t*)v36 = v12;
        sub_462aeb(v33) /* arguments inferred */;
        v12 = *(uint64_t*)v36;
        *(uint64_t*)v35 = g_aa94b8;
        *(uint64_t*)(v1 - 0x190) = g_aa95a8;
        *(uint64_t*)(v1 - 0x188) = g_aa9850;
        *(uint64_t*)(v1 - 0x180) = g_aa9628;
        *(uint64_t*)(v1 - 0x178) = g_aa9500;
        *(uint64_t*)(v1 - 0x170) = g_aa97b0;
        *(uint64_t*)(v1 - 0x168) = g_aa9758;
        *(uint64_t*)(v1 - 0x160) = g_aa95d0;
        uint64_t v38 = g_aa97f8;
        *(uint64_t*)(v1 - 0x158) = v38;
        *(uint64_t*)(v1 - 0x150) = v38;
        *(uint64_t*)(v1 - 0x148) = g_aa9540;
        *(uint64_t*)(v1 - 0x140) = g_aa9740;
        uint128_t v39 = __x86_float_bits64_integer_bits64_from_signed__xmm3(mxcsr=v10, xmm3=0, src=v37);
        *(uint64_t*)(v1 - 0x1f8) = v39;
        v40 = 0;
        while (true) {
            uint64_t v41 = v1 - 0x210;
            *(uint64_t*)v41 = v40;
            uint64_t v42 = v1 - 0x110;
            *(uint64_t*)v42 = v35;
            uint64_t v43 = runtime_memmove(v1 - 0x1b0, v35, 0x18) /* arguments inferred */;
            math_mod(v43) /* arguments inferred */;
            main_cloudBand(*(uint64_t*)v19, 0xfcf8ef, *(uint64_t*)v41 + (*(uint64_t*)v41 + *(uint64_t*)v41 * 2) * 4) /* arguments inferred */;
            v40 = *(uint64_t*)v41 + 1;
            if ((int64_t)v40 >= 4) break;
            v35 = *(uint64_t*)v42 + 0x18;
        }
        v34 = __flags_x86_subtract_subtract64(*(uint64_t*)v22, 0xe);
    }
    if (__x86_cond_ne(v34)) {
        uint128_t v44 = __x86_float_bits64_multiply__xmm2(mxcsr=v10, xmm2=(uint128_t)g_aa9850, src=(uint64_t)*(uint64_t*)v26);
        *(uint64_t*)(v1 - 0x1d8) = v44;
        main_inkRidge(*(uint64_t*)v19, 0xd, 0x9aa2a2) /* arguments inferred */;
        uint128_t v45 = __x86_float_bits64_multiply__xmm2(mxcsr=v10, xmm2=(uint128_t)g_aa9858, src=(uint64_t)*(uint64_t*)v26);
        *(uint64_t*)(v1 - 0x1e0) = v45;
        main_inkRidge(*(uint64_t*)v19, 0x29, 0x6f7878) /* arguments inferred */;
        main_inkRidge(*(uint64_t*)v19, 0x43, 0x444b4a) /* arguments inferred */;
        v46 = __flags_x86_subtract_subtract64(*(uint64_t*)v22, 0xe);
    } else {
        uint128_t v47 = __x86_float_bits64_multiply__xmm2(mxcsr=v10, xmm2=(uint128_t)g_aa9850, src=(uint64_t)*(uint64_t*)v26);
        *(uint64_t*)(v1 - 0x1d8) = v47;
        main_inkRidge(*(uint64_t*)v19, 0xd, 0x8e9491) /* arguments inferred */;
        uint128_t v48 = __x86_float_bits64_multiply__xmm2(mxcsr=v10, xmm2=(uint128_t)g_aa9858, src=(uint64_t)*(uint64_t*)v26);
        *(uint64_t*)(v1 - 0x1e0) = v48;
        main_inkRidge(*(uint64_t*)v19, 0x29, 0x6a716f) /* arguments inferred */;
        main_inkRidge(*(uint64_t*)v19, 0x43, 0x434a48) /* arguments inferred */;
        v46 = __flags_x86_subtract_subtract64(*(uint64_t*)v22, 0xe);
    }
    if (__x86_cond_ne(v46)) {
        uint64_t v49 = __x86_float_bits64_integer_bits64_to_signed_truncate__rbx(mxcsr=v10, src=(uint64_t)*(uint64_t*)v26);
        uint64_t *v50 = *(uint64_t **)v19;
        main___canvas__paperBand(v50, v49, v50[1], 0xc2cfb4, 0x9dad93) /* arguments inferred */;
        v51 = __flags_x86_subtract_subtract64(*(uint64_t*)v22, 0xe);
    } else {
        uint64_t v52 = __x86_float_bits64_integer_bits64_to_signed_truncate__rbx(mxcsr=v10, src=(uint64_t)*(uint64_t*)v26);
        uint64_t *v53 = *(uint64_t **)v19;
        main___canvas__paperBand(v53, v52, v53[1], 0xb0b5ae, 0xa6aca5) /* arguments inferred */;
        v51 = __flags_x86_subtract_subtract64(*(uint64_t*)v22, 0xe);
    }
    if (__x86_cond_ne(v51)) {
        v54 = 0x2e;
        v55 = 0x6f7d70;
    } else {
        v54 = 0x34;
        v55 = 0x5f6763;
    }
    uint64_t v56 = v1 - 0x261;
    *(uint8_t*)v56 = v54;
    uint64_t v57 = v1 - 0x25c;
    *(uint32_t*)v57 = v55;
    struct s_7878a0_2 *v58 = (struct s_7878a0_2 *)*(uint64_t*)v19;
    uint64_t v59 = v1 - 0x200;
    uint64_t v60 = v58->field_0;
    *(uint64_t*)v59 = v58->field_8;
    uint128_t v61 = __x86_float_bits64_integer_bits64_from_signed__xmm2(mxcsr=v10, xmm2=0, src=v60);
    uint128_t v62 = __x86_float_bits64_multiply__xmm2(mxcsr=v10, xmm2=v61, src=(uint64_t)g_aa9648);
    uint64_t v63 = v1 - 0x250;
    *(uint64_t*)v63 = v62;
    uint64_t v64 = 0xffffffffffffffff;
    while (true) {
        uint64_t v65 = v1 - 0x218;
        *(uint64_t*)v65 = v64;
        math_mod(*(uint64_t*)v15, v64, v55) /* arguments inferred */;
        uint128_t v66 = __result_xmm0();
        uint128_t v67 = __x86_float_bits64_subtract__xmm2(mxcsr=v10, xmm2=(uint128_t)*(uint64_t*)v63, src=(uint64_t)v66);
        v68 = *(uint64_t*)v65;
        uint128_t v69 = __x86_float_bits64_integer_bits64_from_signed__xmm4(mxcsr=v10, xmm4=0, src=v68);
        uint128_t v70 = __x86_float_bits64_multiply__xmm4(mxcsr=v10, xmm4=v69, src=(uint64_t)g_aa9a98);
        uint128_t v71 = __x86_float_bits64_multiply__xmm4(mxcsr=v10, xmm4=v70, src=(uint64_t)g_aa99e0);
        uint128_t v72 = __x86_float_bits64_add__xmm2(mxcsr=v10, xmm2=v67, src=(uint64_t)v71);
        v55 = *(uint64_t*)v19;
        uint128_t v73 = __x86_float_bits64_integer_bits64_from_signed__xmm4(mxcsr=v10, xmm4=0, src=*(uint64_t*)v55);
        flags_t v74 = __x86_float_bits64_compare_unordered__flags(mxcsr=v10, xmm2=v72, src=(uint64_t)v73);
        if (__x86_cond_a(v74)) break;
        flags_t v75 = __x86_float_bits64_compare_unordered__flags(mxcsr=v10, xmm2=v72, src=(uint64_t)0);
        if (!__x86_cond_b(v75)) {
            uint64_t v76 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v10, src=(uint64_t)*(uint64_t*)v26);
            uint64_t v77 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdi(mxcsr=v10, src=(uint64_t)v72);
            main___canvas__line(v55, v77, v76, v77, *(uint64_t*)(v55 + 8), *(uint32_t*)v57, *(uint8_t*)v56) /* arguments inferred */;
            v68 = *(uint64_t*)v65;
            v55 = *(uint64_t*)v19;
        }
        v64 = v68 + 1;
    }
    uint128_t v78 = __x86_float_bits64_integer_bits64_from_signed__xmm2(mxcsr=v10, xmm2=0, src=*(uint64_t*)v59);
    uint128_t v79 = __x86_float_bits64_multiply__xmm2(mxcsr=v10, xmm2=v78, src=(uint64_t)g_aa9648);
    uint128_t v80 = __x86_float_bits64_add__xmm2(mxcsr=v10, xmm2=v79, src=(uint64_t)g_aa9c38);
    uint64_t v81 = v1 - 0x258;
    *(uint64_t*)v81 = v80;
    uint64_t v82 = 0xffffffffffffffff;
    while (true) {
        uint64_t v83 = v1 - 0x220;
        *(uint64_t*)v83 = v82;
        math_mod(v82) /* arguments inferred */;
        uint128_t v84 = __result_xmm0();
        uint128_t v85 = __x86_float_bits64_subtract__xmm2(mxcsr=v10, xmm2=(uint128_t)*(uint64_t*)v81, src=(uint64_t)v84);
        v86 = *(uint64_t*)v83;
        uint128_t v87 = __x86_float_bits64_integer_bits64_from_signed__xmm4(mxcsr=v10, xmm4=0, src=v86);
        uint128_t v88 = __x86_float_bits64_multiply__xmm4(mxcsr=v10, xmm4=v87, src=(uint64_t)g_aa9a98);
        uint128_t v89 = __x86_float_bits64_multiply__xmm4(mxcsr=v10, xmm4=v88, src=(uint64_t)g_aa99e0);
        uint128_t v90 = __x86_float_bits64_add__xmm2(mxcsr=v10, xmm2=v85, src=(uint64_t)v89);
        v91 = (struct s_7878a0_3 *)*(uint64_t*)v19;
        uint128_t v92 = __x86_float_bits64_integer_bits64_from_signed__xmm4(mxcsr=v10, xmm4=0, src=v91->field_8);
        flags_t v93 = __x86_float_bits64_compare_unordered__flags(mxcsr=v10, xmm2=v90, src=(uint64_t)v92);
        if (__x86_cond_a(v93)) break;
        flags_t v94 = __x86_float_bits64_compare_unordered__flags(mxcsr=v10, xmm2=v90, src=(uint64_t)*(uint64_t*)v26);
        if (!__x86_cond_b(v94)) {
            uint64_t v95 = __x86_float_bits64_integer_bits64_to_signed_truncate__rsi(mxcsr=v10, src=(uint64_t)v90);
            main___canvas__line(v91, 0, v95, v91->field_0, v95, *(uint32_t*)v57, *(uint8_t*)v56) /* arguments inferred */;
            v86 = *(uint64_t*)v83;
        }
        v82 = v86 + 1;
    }
    main___game__pebbles(*(uint64_t*)v15, v91, v91->field_8) /* arguments inferred */;
    uint64_t *v96 = *(uint64_t **)(*(uint64_t*)v15 + 0xe0);
    v97 = (v96 == 0) ? 0 : *v96;
    *(uint64_t*)v11 = v97;
    uint64_t v98 = runtime_makeslice(&g_7bd180, 0, v97) /* arguments inferred */;
    uint64_t v99 = v1 - 0x118;
    *(uint64_t*)v99 = v98;
    uint64_t v100 = v1 - 0x68;
    uint64_t v101 = v1 - 0x2c8;
    uint64_t v102 = *(uint64_t*)(*(uint64_t*)v15 + 0xe0);
    *(uint64_t*)v101 = v12;
    sub_462aeb(v98, v102) /* arguments inferred */;
    uint64_t v103 = *(uint64_t*)v101;
    runtime_mapiterinit(0x7cdc00) /* arguments inferred */;
    uint64_t v104 = *(uint64_t*)v99;
    uint64_t v105 = *(uint64_t*)v11;
    uint64_t v106 = 0;
    while (true) {
        v107 = v1 - 0x240;
        *(uint64_t*)v107 = v106;
        if (*(uint64_t*)v100 == 0) break;
        v108 = *(uint64_t*)(*(uint64_t*)(v1 - 0x60));
        v109 = v106 + 1;
        if (v105 < v109) {
            uint64_t v110 = v1 - 0x130;
            *(uint64_t*)v110 = v108;
            uint64_t v111;
            v104 = runtime_growslice(0x7bd180, v104, v106, v105, v109, v108, &rbx=v111, &rcx=v105) /* arguments inferred */;
            v109 = v111 + 1;
            v108 = *(uint64_t*)v110;
            v106 = *(uint64_t*)v107;
        }
        uint64_t v112 = v1 - 0x138;
        *(uint64_t*)v112 = v104;
        *(uint64_t*)v107 = v109;
        *(uint64_t*)v11 = v105;
        uint64_t v113 = v104 + v106 * 8;
        if (g_193bc50 != 0) {
            runtime_gcWriteBarrierR8(v106) /* arguments inferred */;
        } else {
            *(uint64_t*)v113 = v108;
        }
        runtime_mapiternext(v100) /* arguments inferred */;
        v106 = *(uint64_t*)v107;
        v104 = *(uint64_t*)v112;
        v105 = *(uint64_t*)v11;
    }
    uint64_t v114 = 1;
    while ((int64_t)v114 < (int64_t)v106) {
        v115 = *(uint64_t*)(v104 + v114 * 8);
        v116 = v114 - 1;
        while ((int64_t)v116 >= 0) {
            uint64_t v117 = v104 + v116 * 8;
            uint64_t v118 = *(uint64_t*)v117;
            flags_t v119 = __x86_float_bits64_compare_unordered__flags(mxcsr=v10, xmm2=(uint128_t)*(uint64_t*)(v118 + 0x20), src=(uint64_t)*(uint64_t*)(v115 + 0x20));
            if (__x86_cond_be(v119)) break;
            uint64_t v120 = v116 + 1;
            if (v106 <= v120) {
                runtime_panicIndex(v120) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            if (g_193bc50 != 0) {
                v106 = runtime_gcWriteBarrierDX(v106, &rbx=v114, &rcx=v104, &r10=v115, &r11=v116) /* arguments inferred */;
            } else {
                *(uint64_t*)(v117 + 8) = v118;
            }
            v116 = v116 - 1;
        }
        uint64_t v121 = v116 + 1;
        if (v106 <= v121) {
            runtime_panicIndex(v121) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v122 = v104 + v116 * 8 + 8;
        if (g_193bc50 != 0) {
            v106 = runtime_gcWriteBarrierDX(v106, &rbx=v114, &rcx=v104) /* arguments inferred */;
        } else {
            *(uint64_t*)v122 = v115;
        }
        v114 = v114 + 1;
    }
    uint64_t v123 = v1 - 0x120;
    *(uint64_t*)v123 = v104;
    uint64_t v124 = *(uint64_t*)v15;
    struct s_7878a0_6 *v125 = (struct s_7878a0_6 *)*(uint64_t*)v19;
    uint128_t v126 = (uint128_t)*(uint64_t*)v26;
    uint64_t v127 = 0;
    while ((int64_t)v127 < (int64_t)v106) {
        struct s_7878a0_4 *v128 = (struct s_7878a0_4 *)*(uint64_t*)(v104 + v127 * 8);
        uint128_t v129 = __x86_float_bits64_subtract__xmm0(mxcsr=v10, xmm0=(uint128_t)v128->field_10, src=*(uint64_t*)(v124 + 0xb8));
        uint128_t v130 = (uint128_t)g_aa99e0;
        uint128_t v131 = __x86_float_bits64_multiply__xmm0(mxcsr=v10, xmm0=v129, src=(uint64_t)v130);
        uint128_t v132 = __x86_float_bits64_integer_bits64_from_signed__xmm4(mxcsr=v10, xmm4=0, src=v125->field_0);
        uint128_t v133 = __x86_float_bits64_multiply__xmm5(mxcsr=v10, xmm5=(uint128_t)g_aa9648, src=(uint64_t)v132);
        uint128_t v134 = __x86_float_bits64_add__xmm0(mxcsr=v10, xmm0=v131, src=(uint64_t)v133);
        uint128_t v135 = __x86_float_bits64_subtract__xmm1(mxcsr=v10, xmm1=(uint128_t)v128->field_20, src=*(uint64_t*)(v124 + 0xc8));
        uint128_t v136 = __x86_float_bits64_multiply__xmm1(mxcsr=v10, xmm1=v135, src=(uint64_t)v130);
        uint128_t v137 = __x86_float_bits64_integer_bits64_from_signed__xmm5(mxcsr=v10, xmm5=0, src=v125->field_8);
        uint128_t v138 = __x86_float_bits64_multiply__xmm6(mxcsr=v10, xmm6=(uint128_t)g_aa9648, src=(uint64_t)v137);
        uint128_t v139 = __x86_float_bits64_add__xmm6(mxcsr=v10, xmm6=v138, src=(uint64_t)g_aa9c38);
        uint128_t v140 = __x86_float_bits64_add__xmm1(mxcsr=v10, xmm1=v136, src=(uint64_t)v139);
        flags_t v141 = __x86_float_bits64_compare_unordered__flags(mxcsr=v10, xmm6=(uint128_t)g_aaa498, src=(uint64_t)v134);
        if (!__x86_cond_a(v141)) {
            uint128_t v142 = (uint128_t)g_aa9d28;
            uint128_t v143 = __x86_float_bits64_add__xmm4(mxcsr=v10, xmm4=v132, src=(uint64_t)v142);
            flags_t v144 = __x86_float_bits64_compare_unordered__flags(mxcsr=v10, xmm0=v134, src=(uint64_t)v143);
            if (!__x86_cond_a(v144)) {
                uint128_t v145 = __x86_float_bits64_subtract__xmm2(mxcsr=v10, xmm2=v126, src=(uint64_t)g_aa9c18);
                flags_t v146 = __x86_float_bits64_compare_unordered__flags(mxcsr=v10, xmm2=v145, src=(uint64_t)v140);
                if (__x86_cond_be(v146)) {
                    uint128_t v147 = __x86_float_bits64_add__xmm5(mxcsr=v10, xmm5=v137, src=(uint64_t)v142);
                    flags_t v148 = __x86_float_bits64_compare_unordered__flags(mxcsr=v10, xmm1=v140, src=(uint64_t)v147);
                    if (__x86_cond_be(v148)) {
                        *(uint64_t*)v20 = v127;
                        uint64_t v149 = v128->field_8;
                        if (v149 != 4 || v128->field_58 == 0) {
                            if (v149 == 0x5a || v149 == 0x2b || (int64_t)v128->field_38 > 0) {
                                main___game__drawBeast(v124, v125, v128, *(uint64_t*)v18, *(uint64_t*)v17, *(uint64_t*)v16, *(uint64_t*)v14, v128, v149) /* arguments inferred */;
                            } else {
                                main___game__drawNpc(v124, v125) /* arguments inferred */;
                            }
                        } else {
                            main___game__drawOther(v124, v125, v128, *(uint64_t*)v14, v127) /* arguments inferred */;
                        }
                        v106 = *(uint64_t*)v107;
                        v104 = *(uint64_t*)v123;
                        v124 = *(uint64_t*)v15;
                        v125 = (struct s_7878a0_6 *)*(uint64_t*)v19;
                        v127 = *(uint64_t*)v20;
                        v126 = (uint128_t)*(uint64_t*)v26;
                    }
                }
            }
        }
        v127 = v127 + 1;
    }
    struct s_7878a0_5 *v150 = (struct s_7878a0_5 *)*(uint64_t*)(v124 + 0xf8);
    if (v150 != 0) {
        main_inkDest(v125, *(uint64_t*)v18, *(uint64_t*)v17, *(uint64_t*)v16, v125->field_0, v125->field_8, v150) /* arguments inferred */;
        v124 = *(uint64_t*)v15;
        v125 = (struct s_7878a0_6 *)*(uint64_t*)v19;
    }
    main___game__drawSelf(v124, v125, *(uint64_t*)v18, *(uint64_t*)v17, *(uint64_t*)v16, *(uint64_t*)v14) /* arguments inferred */;
    uint64_t *v151 = *(uint64_t **)v15;
    uint32_t v152 = *(uint32_t*)(v151 + 0x1e /* 0xf0 bytes */);
    if (v152 != 0) {
        struct s_7878a0_7 *v153 = (struct s_7878a0_7 *)*(uint64_t*)runtime_mapaccess1_fast32(0x7cdc00, v151[0x1c], v152) /* arguments inferred */;
        if (v153 != 0 && v153->field_68 != 0) {
            struct s_7878a0_8 *v154 = (struct s_7878a0_8 *)*(uint64_t*)v19;
            main___game__targetMarks(*(uint64_t*)v15, v154, *(uint64_t*)v18, *(uint64_t*)v17, *(uint64_t*)v16, v154->field_8) /* arguments inferred */;
        }
        v151 = *(uint64_t **)v15;
    }
    uint64_t v155 = v151[0x4d];
    uint64_t v156 = v151[0x4c];
    if (v155 == 0) return;
    *(uint64_t*)v20 = v155;
    int64_t v157 = 0;
    while (true) {
        uint64_t v158 = v1 - 0x1e8;
        *(uint64_t*)v158 = v157;
        uint64_t v159 = v1 - 0x128;
        *(uint64_t*)v159 = v156;
        uint64_t v160 = v1 - 0x100;
        *(uint64_t*)v160 = *(uint64_t*)v156;
        *(uint128_t*)(v1 - 0xf8) = *(uint128_t*)(v156 + 8);
        uint64_t v161 = v1 - 0xe8;
        *(uint128_t*)v161 = *(uint128_t*)(v156 + 0x18);
        uint64_t v162 = v1 - 0xd8;
        *(uint128_t*)v162 = *(uint128_t*)(v156 + 0x28);
        uint64_t v163 = v1 - 0xc8;
        *(uint128_t*)v163 = *(uint128_t*)(v156 + 0x38);
        struct s_7878a0_9 *v164 = (struct s_7878a0_9 *)*(uint64_t*)v19;
        uint64_t v165 = v164->field_0;
        uint64_t v166 = v1 - 0x248;
        *(uint64_t*)v166 = v165;
        uint64_t v167 = v1 - 0x208;
        *(uint64_t*)v167 = v164->field_8;
        uint128_t v168 = __x86_float_bits64_subtract__xmm0(mxcsr=v10, xmm0=(uint128_t)*(uint64_t*)v160, src=*(uint64_t*)((uint64_t)v151 + 0xb8));
        uint64_t v169 = v1 - 0x1d8;
        *(uint64_t*)v169 = v168;
        uint128_t v170 = __x86_float_bits64_subtract__xmm1(mxcsr=v10, xmm1=(uint128_t)*(uint64_t*)(v1 - 0xf0), src=*(uint64_t*)((uint64_t)v151 + 0xc8));
        uint64_t v171 = v1 - 0x1e0;
        *(uint64_t*)v171 = v170;
        uint64_t v172 = time_Time_Sub(*(uint64_t*)v18, *(uint64_t*)v17, *(uint64_t*)v16, *(uint64_t*)(v1 - 0xd0), *(uint64_t*)v163, *(uint64_t*)(v1 - 0xc0), v164, v156, v165) /* arguments inferred */;
        uint64_t v173 = v1 - 0xd4;
        uint64_t v174 = v1 - 0xb8;
        *(uint64_t*)v101 = v103;
        uint8_t v175 = *(uint8_t*)v173;
        uint64_t v176 = sub_462e5a(v172) /* arguments inferred */;
        v103 = *(uint64_t*)v101;
        *(uint64_t*)v174 = *(uint64_t*)v161;
        *(uint64_t*)(v1 - 0xb0) = *(uint64_t*)(v1 - 0xe0);
        uint128_t v177 = (uint128_t)g_aa99e0;
        uint128_t v178 = __x86_float_bits64_multiply__xmm0(mxcsr=v10, xmm0=(uint128_t)*(uint64_t*)v169, src=(uint64_t)v177);
        uint128_t v179 = __x86_float_bits64_integer_bits64_from_signed__xmm2(mxcsr=v10, xmm2=0, src=*(uint64_t*)v166);
        uint128_t v180 = (uint128_t)g_aa9648;
        uint128_t v181 = __x86_float_bits64_multiply__xmm2(mxcsr=v10, xmm2=v179, src=(uint64_t)v180);
        uint128_t v182 = __x86_float_bits64_add__xmm0(mxcsr=v10, xmm0=v178, src=(uint64_t)v181);
        *(uint64_t*)(v1 - 0xa8) = __x86_float_bits64_integer_bits64_to_signed_truncate__r9(mxcsr=v10, src=(uint64_t)v182);
        int64_t v184;
        __x86_wide_multiply_bits64_signed__rax__rdx(rax=0x44b82fa09b5a52cc, src=v176, &v183, &v184);
        uint64_t v185 = (uint64_t)(v184 >> 28) - (uint64_t)((int64_t)v176 >> 63);
        uint128_t v186 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v10, xmm0=0, src=v185);
        uint128_t v187 = __x86_float_bits64_integer_bits64_from_signed__xmm2(mxcsr=v10, xmm2=0, src=v176 - v185 * 0x3b9aca00);
        uint128_t v188 = __x86_float_bits64_divide__xmm2(mxcsr=v10, xmm2=v187, src=(uint64_t)g_aa9fc8);
        uint128_t v189 = __x86_float_bits64_add__xmm2(mxcsr=v10, xmm2=v188, src=(uint64_t)v186);
        uint128_t v190 = (uint128_t)g_aa9c38;
        uint128_t v191 = __x86_float_bits64_multiply__xmm2(mxcsr=v10, xmm2=v189, src=(uint64_t)v190);
        uint128_t v192 = __x86_float_bits64_multiply__xmm5(mxcsr=v10, xmm5=(uint128_t)*(uint64_t*)v171, src=(uint64_t)v177);
        uint128_t v193 = __x86_float_bits64_integer_bits64_from_signed__xmm6(mxcsr=v10, xmm6=0, src=*(uint64_t*)v167);
        uint128_t v194 = __x86_float_bits64_multiply__xmm6(mxcsr=v10, xmm6=v193, src=(uint64_t)v180);
        uint128_t v195 = __x86_float_bits64_add__xmm6(mxcsr=v10, xmm6=v194, src=(uint64_t)v190);
        uint128_t v196 = __x86_float_bits64_add__xmm5(mxcsr=v10, xmm5=v192, src=(uint64_t)v195);
        uint128_t v197 = __x86_float_bits64_subtract__xmm5(mxcsr=v10, xmm5=v196, src=(uint64_t)v191);
        *(uint64_t*)(v1 - 0xa0) = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v10, src=(uint64_t)v197) - 0x1a;
        *(uint64_t*)(v1 - 0x98) = (uint64_t)(v175 != 0 ? 0x14 : 0xe);
        *(uint32_t*)(v1 - 0x90) = *(uint32_t*)v162;
        *(uint8_t*)(v1 - 0x8c) = *(uint8_t*)v173;
        v198 = (struct s_7878a0_10 *)*(uint64_t*)v14;
        v199 = v198->field_8;
        uint64_t v200 = v198->field_10;
        uint64_t v201 = v199 + 1;
        v202 = v198->field_0;
        if (v200 < v201) {
            uint64_t v203;
            v183 = runtime_growslice(0x7ef1e0, v202, v199, v200, v201, &rbx=v199, &rcx=v203) /* arguments inferred */;
            v198 = (struct s_7878a0_10 *)*(uint64_t*)v14;
            v198->field_10 = v203;
            if (g_193bc50 != 0) {
                runtime_gcWriteBarrier(v183) /* arguments inferred */;
            } else {
                v198->field_0 = v183;
            }
            v202 = v183;
        }
        v198->field_8 = v199 + 1;
        uint64_t v204 = v202 + ((v199 + v199 * 4) << 4);
        if (g_193bc50 != 0) {
            runtime_typedmemmove(0x7ef1e0, v204, v174, v204) /* arguments inferred */;
        } else {
            *(uint64_t*)v101 = v103;
            sub_462e5a(v183, v202) /* arguments inferred */;
            v103 = *(uint64_t*)v101;
        }
        v157 = *(uint64_t*)v158 + 1;
        if ((int64_t)*(uint64_t*)v20 <= v157) return;
        v156 = *(uint64_t*)v159 + 0x48;
        v151 = *(uint64_t **)v15;
    }
}
