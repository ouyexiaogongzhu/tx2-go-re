struct s_7a5520_1 {
    uint8_t pad_0[0xa8];
    uint64_t field_a8;
    uint8_t pad_b0[8];
    uint64_t field_b8;
};
struct s_7a5520_2 {
    uint8_t pad_0[0xa8];
    uint64_t field_a8;
    uint8_t pad_b0[8];
    uint64_t field_b8;
};
struct s_7a5520_3 {
    uint8_t pad_0[0xa8];
    uint64_t field_a8;
    uint64_t field_b0;
    uint64_t field_b8;
};
struct s_7a5520_4 {
    uint8_t pad_0[0x40];
    uint64_t field_40;
    uint64_t field_48;
};
struct s_7a5520_5 {
    uint64_t field_0;
    uint8_t pad_8[0x30];
    uint64_t field_38;
    uint64_t field_40;
    uint8_t pad_48[0x60];
    uint64_t field_a8;
    uint64_t field_b0;
    uint64_t field_b8;
};
// assumes: go_internal_amd64 at 49 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main___app__drawLogin(uint64_t rax) {
    extern uint8_t g_193afa6;
    extern uint32_t g_193bc50;
    extern uint64_t g_18e4428;
    uint64_t v5, v67, v68, v70, v73, v75, v79, v95, v102, v103, v104, v108, v110, v115, v116, v120;
    uint64_t *v69;
    uint64_t *v72;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    while (true) {
        v5 = v1 - 0x2d0;
        if (v5 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_7a6222 + 8);
        v1 = unknown_rsp_7a6222;
        v2 = unknown_r14_7a6222;
        v3 = unknown_rbp_7a6222;
    }
    uint64_t v6 = v1 - 0x350;
    uint64_t v7 = v1 - 8;
    *(uint64_t*)v7 = v3;
    uint64_t v8 = v1 + 8;
    *(uint64_t*)v8 = v4;
    uint64_t v9 = v1 - 0x268;
    *(uint64_t*)v9 = *(uint64_t*)(v4 + 0x38);
    uint64_t v12;
    uint64_t v11;
    uint64_t v13;
    uint64_t v10 = main_inkFonts(v4, &rbx=v12, &rcx=v11, &rdi=v13) /* arguments inferred */;
    uint64_t v14 = v1 - 0x240;
    *(uint64_t*)v14 = v10;
    uint64_t v15 = v1 - 0x298;
    *(uint64_t*)v15 = v12;
    uint64_t v16 = v1 - 0x238;
    *(uint64_t*)v16 = v11;
    uint64_t v17 = v1 - 0x290;
    *(uint64_t*)v17 = v13;
    uint64_t v19;
    uint64_t v18 = main_inkMeasureV(&g_7fe0c6, 9, 0x42, v10, &rbx=v19) /* arguments inferred */;
    *(uint64_t*)v5 = v18;
    uint64_t v20 = v1 - 0x2a0;
    *(uint64_t*)v20 = v19;
    uint64_t v21 = main_inkMeasurePlainV(&g_7fe009, 9, 0x1e, *(uint64_t*)v16, *(uint64_t*)v17, 1, 1, 4) /* arguments inferred */;
    uint64_t v22 = v1 - 0x2d8;
    *(uint64_t*)v22 = v21;
    uint64_t v24;
    uint64_t v23 = main_inkMeasurePlainV(&g_7fb19d, 3, 0x1e, *(uint64_t*)v16, *(uint64_t*)v17, 1, 1, 4, &rbx=v24) /* arguments inferred */;
    uint64_t v25 = v1 - 0x2a8;
    *(uint64_t*)v25 = v24;
    uint64_t v26 = v1 - 0x360;
    *(uint64_t*)v26 = v7;
    sub_462af0(v23) /* arguments inferred */;
    uint64_t v27 = *(uint64_t*)v26;
    uint64_t v28 = runtime_convT64(*(uint64_t*)v5) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x58) = (uint64_t)&g_7c2cc0;
    *(uint64_t*)(v1 - 0x50) = v28;
    uint64_t v29 = runtime_convT64(*(uint64_t*)v20) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x48) = (uint64_t)&g_7c2cc0;
    *(uint64_t*)(v1 - 0x40) = v29;
    uint64_t v30 = runtime_convT64(*(uint64_t*)v22) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x38) = (uint64_t)&g_7c2cc0;
    *(uint64_t*)(v1 - 0x30) = v30;
    uint64_t v31 = runtime_convT64(*(uint64_t*)v25) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x28) = (uint64_t)&g_7c2cc0;
    *(uint64_t*)(v1 - 0x20) = v31;
    uint64_t v32 = *(uint64_t*)v20 - *(uint64_t*)v25 + 0x4e;
    uint64_t v33 = v1 - 0x2c0;
    *(uint64_t*)v33 = v32;
    uint64_t v34 = runtime_convT64(v32) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x18) = (uint64_t)&g_7c2cc0;
    *(uint64_t*)(v1 - 0x10) = v34;
    uint64_t v35 = (uint64_t)((int64_t)((*(uint64_t*)v9 >> 0x3f) + *(uint64_t*)v9) >> 1);
    uint64_t v36 = v1 - 0x288;
    *(uint64_t*)v36 = v35;
    uint64_t v37 = *(uint64_t*)v22 - *(uint64_t*)v5;
    uint64_t v38 = v35 - (uint64_t)((int64_t)(v37 + ((v37 + 0x20) >> 0x3f) + 0x20) >> 1);
    uint64_t v39 = v1 - 0x2c8;
    *(uint64_t*)v39 = v38;
    uint64_t v40 = v1 - 0x2b8;
    *(uint64_t*)v40 = v38 + (uint64_t)((int64_t)(*(uint64_t*)v5 + (*(uint64_t*)v5 >> 0x3f)) >> 1) + 0x20;
    if (g_193afa6 != 0) {
        uint64_t v41 = runtime_concatstring3(v1 - 0x260, &g_7fc0a2, 6, &g_815032, 0x27, &g_aaa5a0, 1) /* arguments inferred */;
        fmt_Fprintf(&g_aab880, g_18e4428, v41) /* arguments inferred */;
        v38 = *(uint64_t*)v39;
    }
    uint64_t v42 = *(uint64_t*)(*(uint64_t*)v8 + 0x30);
    *(uint8_t*)v6 = 0;
    uint64_t v43 = v1 - 0x348;
    *(uint64_t*)v43 = 5;
    uint64_t v44 = v1 - 0x340;
    *(uint64_t*)v44 = 7;
    uint64_t v45 = v1 - 0x338;
    *(uint32_t*)v45 = 0x1f1811;
    uint64_t v46 = v1 - 0x330;
    *(uint64_t*)v46 = 0xa;
    main_drawInkShadowV(v42, v38, 0x4e, &g_7fe0c6, 9, 0x42, *(uint64_t*)v14, *(uint64_t*)v15, 1) /* arguments inferred */;
    uint64_t v47 = *(uint64_t*)(*(uint64_t*)v8 + 0x30);
    *(uint8_t*)v6 = 0;
    *(uint64_t*)(v1 - 0x34c) = 0xdc3c1c00b8892c;
    *(uint32_t*)(v1 - 0x344) = 0x6b0d05;
    *(uint64_t*)v44 = 0xa;
    main_drawInkTitleV(v47, *(uint64_t*)v39, 0x4e, &g_7fe0c6, 9, 0x42, *(uint64_t*)v14, *(uint64_t*)v15, 1) /* arguments inferred */;
    uint64_t v48 = *(uint64_t*)(*(uint64_t*)v8 + 0x30);
    *(uint64_t*)v6 = *(uint64_t*)v14;
    *(uint64_t*)v43 = *(uint64_t*)v15;
    *(uint8_t*)v44 = 1;
    *(uint64_t*)v45 = 3;
    *(uint64_t*)v46 = 0xc;
    main_drawInkSealV(v48, *(uint64_t*)v40, *(uint64_t*)v33, &g_7fe009, 9, 0x1e, *(uint64_t*)v16, *(uint64_t*)v17, 1) /* arguments inferred */;
    main___app__poemRight(*(uint64_t*)v8) /* arguments inferred */;
    main___app__panelGlass(*(uint64_t*)v8, *(uint64_t*)v36 - 0xa0, 0x16e, 0x140, 0xd6) /* arguments inferred */;
    main___app__orchid(*(uint64_t*)v8) /* arguments inferred */;
    uint64_t v49 = v1 - 0x218;
    *(uint128_t*)v49 = unknown_xmm15_7a59c8;
    uint64_t v50 = v1 - 0x208;
    *(uint128_t*)v50 = unknown_xmm15_7a59c8;
    uint64_t v51 = v1 - 0x1f8;
    *(uint128_t*)v51 = unknown_xmm15_7a59c8;
    *(uint64_t*)v49 = (uint64_t)&g_7fc720;
    *(uint64_t*)(v1 - 0x210) = 6;
    *(uint64_t*)v50 = (uint64_t)&g_7fc60c;
    *(uint64_t*)(v1 - 0x200) = 6;
    *(uint64_t*)v51 = (uint64_t)&g_7fe012;
    *(uint64_t*)(v1 - 0x1f0) = 9;
    uint64_t v52 = 0;
    while (true) {
        uint64_t v53 = v1 - 0x2b0;
        *(uint64_t*)v53 = v52;
        uint64_t v54 = v1 - 0x220;
        *(uint64_t*)v54 = v49;
        uint64_t v55 = v1 - 0x228;
        *(uint64_t*)v55 = *(uint64_t*)v49;
        uint64_t v56 = *(uint64_t*)(v49 + 8);
        *(uint64_t*)v9 = v56;
        uint64_t v57 = v52 << 5;
        uint64_t v58 = v1 - 0x270;
        *(uint64_t*)v58 = v57;
        uint64_t *v59 = *(uint64_t **)v8;
        uint64_t v60 = v57 + v52;
        uint64_t v61 = v1 - 0x278;
        uint64_t v62 = v59[6];
        *(uint64_t*)v61 = v60 + 0x194;
        uint64_t v63 = *(uint64_t*)v36;
        uint64_t v64 = v1 - 0x280;
        *(uint64_t*)v64 = v63 - 0x48;
        main___canvas__inkWash(v62, v63 - 0x48, v60 + 0x194, v63 + 0x60, v60 + 0x1b0, 0xfdfaf3, v56, v52, v59) /* arguments inferred */;
        uint64_t v65 = main___canvas__inkFrame(*(uint64_t*)(*(uint64_t*)v8 + 0x30), *(uint64_t*)v64, *(uint64_t*)v61, 0xa8, 0x1c, 0x1d2127) /* arguments inferred */;
        uint64_t v66 = v1 - 0xa8;
        *(uint64_t*)v26 = v27;
        sub_462e5a(v65) /* arguments inferred */;
        v27 = *(uint64_t*)v26;
        *(uint64_t*)v66 = *(uint64_t*)v55;
        *(uint64_t*)(v1 - 0xa0) = *(uint64_t*)v9;
        v67 = *(uint64_t*)v36;
        *(uint64_t*)(v1 - 0x98) = v67 - 0x86;
        v68 = *(uint64_t*)v53;
        *(uint64_t*)(v1 - 0x90) = *(uint64_t*)v58 + v68 + 0x195;
        v69 = *(uint64_t **)v8;
        v70 = v69[0x16];
        uint64_t v71 = v70 + 1;
        v72 = v69 + 0x15 /* 0xa8 bytes */;
        v73 = *v72;
        uint64_t v74 = v69[0x17];
        v75 = v1 - 0x230;
        *(uint64_t*)v75 = (uint64_t)v72;
        if (v74 < v71) {
            uint64_t v76;
            v73 = runtime_growslice(&g_7ef1e0, v73, v70, v74, v71, &rbx=v70, &rcx=v76) /* arguments inferred */;
            struct s_7a5520_1 *v77 = (struct s_7a5520_1 *)*(uint64_t*)v8;
            v77->field_b8 = v76;
            if (g_193bc50 != 0) {
                v72 = *(uint64_t **)v75;
                runtime_gcWriteBarrier(v73) /* arguments inferred */;
            } else {
                v77->field_a8 = v73;
                v72 = *(uint64_t **)v75;
            }
            v67 = *(uint64_t*)v36;
            v68 = *(uint64_t*)v53;
            v69 = *(uint64_t **)v8;
        }
        v69[0x16] = v70 + 1;
        uint64_t v78 = v73 + ((v70 + v70 * 4) << 4);
        if (g_193bc50 != 0) {
            runtime_typedmemmove(&g_7ef1e0, v78, v66, v78) /* arguments inferred */;
            v79 = *(uint64_t*)v8;
            v67 = *(uint64_t*)v36;
            v68 = *(uint64_t*)v53;
            v72 = *(uint64_t **)v75;
        } else {
            *(uint64_t*)v26 = v27;
            v79 = sub_462e5a(v69, v73) /* arguments inferred */;
            v27 = *(uint64_t*)v26;
        }
        v52 = v68 + 1;
        if ((int64_t)v52 >= 3) break;
        v49 = *(uint64_t*)v54 + 0x10;
    }
    uint64_t v81;
    uint64_t v82;
    uint64_t v83;
    uint64_t v80 = main___app__sealMark(v79, v67 + 0x6e, 0x17a, 0x1e, &g_7fc648, 6, v52, v72, &r8=v81, &r9=v82, &r10=v83) /* arguments inferred */;
    uint64_t v84 = v1 - 0xf8;
    *(uint64_t*)v26 = v27;
    sub_462e5a(v80) /* arguments inferred */;
    uint64_t v85 = *(uint64_t*)v26;
    uint64_t v86 = *(uint64_t*)v36;
    *(uint64_t*)(v1 - 0xe8) = v86;
    *(uint64_t*)(v1 - 0xe0) = 0x179;
    struct s_7a5520_3 *v87 = (struct s_7a5520_3 *)*(uint64_t*)v8;
    uint64_t v88 = v87->field_b0;
    uint64_t v89 = v87->field_a8;
    uint64_t v90 = v87->field_b8;
    uint64_t v91 = v88 + 1;
    if (v90 < v91) {
        uint64_t v92;
        v89 = runtime_growslice(&g_7ef1e0, v89, v88, v90, v91, /*?*/ v81, /*?*/ v82, /*?*/ v83, &rbx=v88, &rcx=v92) /* arguments inferred */;
        struct s_7a5520_2 *v93 = (struct s_7a5520_2 *)*(uint64_t*)v8;
        v93->field_b8 = v92;
        if (g_193bc50 != 0) {
            runtime_gcWriteBarrier(v89) /* arguments inferred */;
        } else {
            v93->field_a8 = v89;
        }
        v86 = *(uint64_t*)v36;
        v87 = (struct s_7a5520_3 *)*(uint64_t*)v8;
    }
    v87->field_b0 = v88 + 1;
    uint64_t v94 = v89 + ((v88 + v88 * 4) << 4);
    if (g_193bc50 != 0) {
        runtime_typedmemmove(&g_7ef1e0, v94, v84, v94) /* arguments inferred */;
        v95 = *(uint64_t*)v8;
        v86 = *(uint64_t*)v36;
    } else {
        *(uint64_t*)v26 = v85;
        v95 = sub_462e5a(v87, v89) /* arguments inferred */;
        v85 = *(uint64_t*)v26;
    }
    *(uint8_t*)v6 = 1;
    main___app__button(v95, &g_7fbb25, 5, &g_7fcee5, 7, v86 - 0x5e, 0x1fc, 0x58, 0x18) /* arguments inferred */;
    *(uint8_t*)v6 = 0;
    uint64_t v97;
    uint64_t v98;
    uint64_t v99;
    uint64_t v96 = main___app__button(*(uint64_t*)v8, &g_7fb023, 3, &g_7fcf24, 7, *(uint64_t*)v36 + 7, 0x1fc, 0x58, 0x18, &r9=v97, &r10=v98, &r11=v99) /* arguments inferred */;
    struct s_7a5520_5 *v100 = (struct s_7a5520_5 *)*(uint64_t*)v8;
    if (*(uint64_t*)(v100->field_0 + 0x48) == 0) {
        uint64_t v101 = v1 - 0x198;
        *(uint64_t*)v26 = v85;
        sub_462e5a(v96) /* arguments inferred */;
        v102 = *(uint64_t*)v26;
        *(uint64_t*)(v1 - 0x188) = *(uint64_t*)v36;
        *(uint64_t*)(v1 - 0x180) = 0x21c;
        v103 = v100->field_b0;
        v104 = v100->field_a8;
        uint64_t v105 = v100->field_b8;
        uint64_t v106 = v103 + 1;
        if (v105 < v106) {
            uint64_t v107;
            v104 = runtime_growslice(&g_7ef1e0, v104, v103, v105, v106, *(uint64_t*)v36, /*?*/ v97, /*?*/ v98, /*?*/ v99, &rbx=v103, &rcx=v107) /* arguments inferred */;
            v100 = (struct s_7a5520_5 *)*(uint64_t*)v8;
            v100->field_b8 = v107;
            if (g_193bc50 != 0) {
                v108 = *(uint64_t*)v75;
                runtime_gcWriteBarrier(v104) /* arguments inferred */;
            } else {
                v100->field_a8 = v104;
                v108 = *(uint64_t*)v75;
            }
        } else {
            v108 = *(uint64_t*)v75;
        }
        v100->field_b0 = v103 + 1;
        uint64_t v109 = v104 + ((v103 + v103 * 4) << 4);
        if (g_193bc50 != 0) {
            runtime_typedmemmove(&g_7ef1e0, v109, v101, v108) /* arguments inferred */;
            v110 = *(uint64_t*)v75;
            v100 = (struct s_7a5520_5 *)*(uint64_t*)v8;
        } else {
            *(uint64_t*)v26 = v102;
            v110 = sub_462e5a(v108, v109) /* arguments inferred */;
            v102 = *(uint64_t*)v26;
        }
    } else {
        uint64_t v111 = v1 - 0x148;
        *(uint64_t*)v26 = v85;
        sub_462e5a(v96) /* arguments inferred */;
        v102 = *(uint64_t*)v26;
        struct s_7a5520_4 *v112 = (struct s_7a5520_4 *)v100->field_0;
        uint64_t v113 = v112->field_40;
        uint64_t v114 = v112->field_48;
        *(uint64_t*)v111 = v113;
        *(uint64_t*)(v1 - 0x140) = v114;
        *(uint64_t*)(v1 - 0x138) = *(uint64_t*)v36;
        *(uint64_t*)(v1 - 0x130) = 0x21c;
        v115 = v100->field_b0;
        v116 = v100->field_a8;
        uint64_t v117 = v100->field_b8;
        uint64_t v118 = v115 + 1;
        if (v117 < v118) {
            uint64_t v119;
            v116 = runtime_growslice(&g_7ef1e0, v116, v115, v117, v118, *(uint64_t*)v36, v113, /*?*/ v98, /*?*/ v99, &rbx=v115, &rcx=v119) /* arguments inferred */;
            v100 = (struct s_7a5520_5 *)*(uint64_t*)v8;
            v100->field_b8 = v119;
            if (g_193bc50 != 0) {
                v120 = *(uint64_t*)v75;
                runtime_gcWriteBarrier(v116) /* arguments inferred */;
            } else {
                v100->field_a8 = v116;
                v120 = *(uint64_t*)v75;
            }
        } else {
            v120 = *(uint64_t*)v75;
        }
        v100->field_b0 = v115 + 1;
        uint64_t v121 = v116 + ((v115 + v115 * 4) << 4);
        if (g_193bc50 != 0) {
            runtime_typedmemmove(&g_7ef1e0, v121, v111, v120) /* arguments inferred */;
            v110 = *(uint64_t*)v75;
            v100 = (struct s_7a5520_5 *)*(uint64_t*)v8;
        } else {
            *(uint64_t*)v26 = v102;
            v110 = sub_462e5a(v120, v121) /* arguments inferred */;
            v102 = *(uint64_t*)v26;
        }
    }
    uint64_t v122 = v1 - 0x1e8;
    *(uint64_t*)v26 = v102;
    uint64_t v123 = sub_462e5a(v110) /* arguments inferred */;
    uint64_t v124 = *(uint64_t*)v26;
    *(uint64_t*)(v1 - 0x1d8) = v100->field_38 - 0x52;
    uint64_t v125 = v100->field_40 - 0x20;
    *(uint64_t*)(v1 - 0x1d0) = v125;
    uint64_t v126 = v100->field_b0;
    uint64_t v127 = v126 + 1;
    uint64_t v128 = v100->field_a8;
    uint64_t v129 = v100->field_b8;
    if (v129 < v127) {
        uint64_t v130;
        v123 = runtime_growslice(&g_7ef1e0, v128, v126, v129, v127, v125, &rbx=v126, &rcx=v130) /* arguments inferred */;
        v100 = (struct s_7a5520_5 *)*(uint64_t*)v8;
        v100->field_b8 = v130;
        if (g_193bc50 != 0) {
            runtime_gcWriteBarrier(v123) /* arguments inferred */;
        } else {
            v100->field_a8 = v123;
        }
        v128 = v123;
    }
    v100->field_b0 = v126 + 1;
    uint64_t v131 = v128 + ((v126 + v126 * 4) << 4);
    if (g_193bc50 != 0) {
        runtime_typedmemmove(0x7ef1e0, v131, v122, v131) /* arguments inferred */;
    } else {
        *(uint64_t*)v26 = v124;
        sub_462e5a(v123, v128) /* arguments inferred */;
    }
}
