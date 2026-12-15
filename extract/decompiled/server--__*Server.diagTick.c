struct s_9d4160_1 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 51 calls with inferred arguments
uint64_t tx2_internal_server___Server__diagTick(uint64_t rax) {
    extern uint32_t g_19d7cc0;
    extern uint64_t g_100f800, g_100ef38;
    uint64_t v7, v13, v38, v49, v51, v52, v53, v70, v74, v111, v131;
    uint128_t v22, v27, v32;
    uint64_t *v73;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    bool v5 = df;
    uint64_t v6 = mxcsr;
    while (true) {
        v7 = v1 - 0x2f98;
        if (v1 >= 0x2f98 && v7 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_9d4d0b + 8);
        v1 = unknown_rsp_9d4d0b;
        v2 = unknown_r14_9d4d0b;
        v3 = unknown_rbp_9d4d0b;
        v5 = unknown_df_9d4d0b;
        v6 = unknown_mxcsr_9d4d0b;
    }
    uint64_t v8 = v1 - 0x3018;
    uint64_t v9 = v1 - 8;
    *(uint64_t*)v9 = v3;
    uint64_t v10 = v1 + 8;
    *(uint64_t*)v10 = v4;
    uint64_t v11 = v1 - 0x18b8;
    __x86_string_element_bits64_store_count(rax=0, rcx=0x2d2, rdi=v11, df=v5);
    runtime_ReadMemStats(v11) /* arguments inferred */;
    __x86_string_element_bits64_move_count(rcx=0x2d2, rdi=v1 - 0x2f48, rsi=v11, df=unknown_df_9d41b3);
    uint32_t v12 = *(uint32_t*)(v1 - 0x1e88);
    v13 = (v12 != 0) ? *(uint64_t*)(v8 + (uint64_t)(uint8_t)(v12 - 1) * 8 + 0x190) : 0;
    uint64_t v14 = v1 - 0x2fc8;
    *(uint64_t*)v14 = v13;
    uint64_t v15 = v1 - 0x108;
    *(uint128_t*)v15 = unknown_xmm15_9d41b3;
    uint64_t v16 = v1 - 0xf8;
    *(uint128_t*)v16 = unknown_xmm15_9d41b3;
    uint64_t v17 = v1 - 0xe8;
    *(uint128_t*)v17 = unknown_xmm15_9d41b3;
    uint64_t v18 = v1 - 0xd8;
    *(uint128_t*)v18 = unknown_xmm15_9d41b3;
    uint64_t v19 = runtime_convT32(*(uint32_t*)(v1 - 0x7f8)) /* arguments inferred */;
    *(uint64_t*)v15 = (uint64_t)&g_c42e20;
    *(uint64_t*)(v1 - 0x100) = v19;
    uint64_t v20 = *(uint64_t*)(v1 - 0x1800);
    if ((int64_t)v20 < 0) {
        uint128_t v21 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v6, xmm0=0, src=((uint32_t)v20 & 1) | (v20 >> 1));
        v22 = __x86_float_bits64_add__xmm0(mxcsr=v6, xmm0=v21, src=(uint64_t)v21);
    } else {
        v22 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v6, xmm0=0, src=v20);
    }
    uint128_t v23 = __x86_float_bits64_divide__xmm0(mxcsr=v6, xmm0=v22, src=(uint64_t)g_100f800);
    uint64_t v24 = runtime_convT64(v23) /* arguments inferred */;
    *(uint64_t*)v16 = (uint64_t)&g_c415a0;
    *(uint64_t*)(v1 - 0xf0) = v24;
    uint64_t v25 = *(uint64_t*)v14;
    if ((int64_t)v25 < 0) {
        uint128_t v26 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v6, xmm0=0, src=((uint32_t)v25 & 1) | (v25 >> 1));
        v27 = __x86_float_bits64_add__xmm0(mxcsr=v6, xmm0=v26, src=(uint64_t)v26);
    } else {
        v27 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v6, xmm0=0, src=v25);
    }
    uint128_t v28 = __x86_float_bits64_divide__xmm0(mxcsr=v6, xmm0=v27, src=(uint64_t)g_100f800);
    uint64_t v29 = runtime_convT64(v28) /* arguments inferred */;
    *(uint64_t*)v17 = (uint64_t)&g_c415a0;
    *(uint64_t*)(v1 - 0xe0) = v29;
    uint64_t v30 = *(uint64_t*)(v1 - 0x18b0);
    if ((int64_t)v30 < 0) {
        uint128_t v31 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v6, xmm0=0, src=((uint32_t)v30 & 1) | (v30 >> 1));
        v32 = __x86_float_bits64_add__xmm0(mxcsr=v6, xmm0=v31, src=(uint64_t)v31);
    } else {
        v32 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v6, xmm0=0, src=v30);
    }
    uint128_t v33 = __x86_float_bits64_multiply__xmm0(mxcsr=v6, xmm0=v32, src=(uint64_t)g_100ef38);
    uint64_t v34 = runtime_convT64(v33) /* arguments inferred */;
    *(uint64_t*)v18 = (uint64_t)&g_c415a0;
    *(uint64_t*)(v1 - 0xd0) = v34;
    uint64_t v35 = fmt_Sprintf(&g_d34928, 0x5b, v15, 4, 4) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)(*(uint64_t*)v10), v35) /* arguments inferred */;
    uint64_t v36 = tx2_internal_server___Server__diagCounts(*(uint64_t*)v10, *(uint64_t*)(v1 - 0x1888) >> 0xa) /* arguments inferred */;
    uint64_t v37 = v1 - 0x1f8;
    *(uint64_t*)v37 = v36;
    v38 = (v36 == 0) ? 0 : *(uint64_t*)v36;
    uint64_t v39 = v1 - 0x2fb0;
    *(uint64_t*)v39 = v38;
    uint64_t v40 = runtime_makeslice(&g_c42c20, 0, v38) /* arguments inferred */;
    uint64_t v41 = v1 - 0x1d8;
    *(uint64_t*)v41 = v40;
    uint64_t v42 = v1 - 0x68;
    uint64_t v43 = v1 - 0x88;
    uint64_t v44 = v1 - 0x3028;
    *(uint64_t*)v44 = v9;
    sub_46562b(v40) /* arguments inferred */;
    uint64_t v45 = *(uint64_t*)v44;
    runtime_mapiterinit(&g_c5a8c0, *(uint64_t*)v37, v42) /* arguments inferred */;
    uint64_t v46 = *(uint64_t*)v39;
    uint64_t v47 = *(uint64_t*)v41;
    uint64_t v48 = 0;
    while (true) {
        v49 = v1 - 0x2fb8;
        *(uint64_t*)v49 = v48;
        struct s_9d4160_1 *v50 = (struct s_9d4160_1 *)*(uint64_t*)v42;
        if (v50 == 0) break;
        v51 = v50->field_0;
        v52 = v50->field_8;
        v53 = v48 + 1;
        if (v46 < v53) {
            *(uint64_t*)v7 = v52;
            uint64_t v54 = v1 - 0x200;
            *(uint64_t*)v54 = v51;
            uint64_t v55;
            v47 = runtime_growslice(&g_c42c20, v47, v48, v46, v53, v52, v51, &rbx=v55, &rcx=v46) /* arguments inferred */;
            v53 = v55 + 1;
            v52 = *(uint64_t*)v7;
            v51 = *(uint64_t*)v54;
            v48 = *(uint64_t*)v49;
        }
        uint64_t v56 = v1 - 0x218;
        *(uint64_t*)v56 = v47;
        *(uint64_t*)v49 = v53;
        *(uint64_t*)v39 = v46;
        uint64_t v57 = v48 << 4;
        uint64_t *v58 = (uint64_t *)(v47 + v57);
        v58[1] = v52;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierR9(v57) /* arguments inferred */;
        } else {
            *v58 = v51;
        }
        runtime_mapiternext(v42) /* arguments inferred */;
        v48 = *(uint64_t*)v49;
        v46 = *(uint64_t*)v39;
        v47 = *(uint64_t*)v56;
    }
    uint64_t v59 = v1 - 0x1e0;
    *(uint64_t*)v59 = v47;
    uint64_t v60 = runtime_convTslice(v47, v48, v46) /* arguments inferred */;
    uint64_t v61;
    sort_Sort(&g_1014088, v60, &rbx=v61) /* arguments inferred */;
    uint64_t *v62 = (uint64_t *)runtime_newobject(&g_c77e80, /*?*/ v61) /* arguments inferred */;
    uint64_t v63 = v1 - 0x1d0;
    *(uint64_t*)v63 = (uint64_t)v62;
    v62[1] = 0;
    uint32_t *v64 = *(uint32_t **)v10;
    uint32_t *v65 = v64 + 0x170 /* 0x5c0 bytes */;
    uint32_t v66 = *v65;
    bool v67 = v66 == 0;
    *v65 = v67 ? 1 : v66;
    uint64_t v68 = v1 - 0x210;
    *(uint64_t*)v68 = (uint64_t)v65;
    if (!v67) {
        sync___Mutex__lockSlow(v65) /* arguments inferred */;
        v65 = *(uint32_t **)v68;
        v62 = *(uint64_t **)v63;
        v64 = *(uint32_t **)v10;
    }
    if (*(uint64_t*)(v64 + 0x172 /* 0x5c8 bytes */) == 0) {
        uint64_t *v69 = *(uint64_t **)v37;
        v70 = (v69 == 0) ? 0 : *v69;
        uint64_t v71 = runtime_makemap(&g_c5a8c0, v70, 0, v70, v69) /* arguments inferred */;
        if (g_19d7cc0 != 0) {
            v64 = *(uint32_t **)v10;
            runtime_gcWriteBarrier(v71) /* arguments inferred */;
        } else {
            v64 = *(uint32_t **)v10;
            *(uint64_t*)(v64 + 0x172 /* 0x5c8 bytes */) = v71;
        }
        v65 = *(uint32_t **)v68;
        v62 = *(uint64_t **)v63;
    }
    uint64_t *v72 = *(uint64_t **)v49;
    if (v72 != 0) {
        v73 = *(uint64_t **)v59;
        v74 = 0;
        while (true) {
            uint64_t v75 = v1 - 0x2f70;
            *(uint64_t*)v75 = v74;
            *(uint64_t*)v59 = (uint64_t)v73;
            uint64_t v76 = *v73;
            uint64_t v77 = v1 - 0x208;
            *(uint64_t*)v77 = v76;
            uint64_t v78 = v73[1];
            uint64_t v79 = v1 - 0x2fa0;
            *(uint64_t*)v79 = v78;
            uint64_t v80 = runtime_mapaccess1_faststr(&g_c5a8c0, *(uint64_t*)v37, v76, v78, v74, v72) /* arguments inferred */;
            uint64_t v81 = v1 - 0x2fc0;
            *(uint64_t*)v81 = *(uint64_t*)v80;
            uint64_t *v82 = *(uint64_t **)v10;
            uint64_t v83 = *(uint64_t*)runtime_mapaccess1_faststr(&g_c5a8c0, v82[0xb9], *(uint64_t*)v77, *(uint64_t*)v79, v82) /* arguments inferred */;
            uint64_t v84 = *(uint64_t*)v81;
            if (v84 != v83) {
                uint64_t v85 = v1 - 0x2f78;
                *(uint64_t*)v85 = v84 - v83;
                uint64_t v86 = v1 - 0x1a8;
                *(uint128_t*)v86 = unknown_xmm15_9d4b27;
                uint64_t v87 = v1 - 0x198;
                *(uint128_t*)v87 = unknown_xmm15_9d4b27;
                uint64_t v88 = v1 - 0x188;
                *(uint128_t*)v88 = unknown_xmm15_9d4b27;
                uint64_t v89 = runtime_convTstring(*(uint64_t*)v77, *(uint64_t*)v79) /* arguments inferred */;
                *(uint64_t*)v86 = (uint64_t)&g_c42c20;
                *(uint64_t*)(v1 - 0x1a0) = v89;
                uint64_t v90 = runtime_convT64(*(uint64_t*)v81) /* arguments inferred */;
                *(uint64_t*)v87 = (uint64_t)&g_c42420;
                *(uint64_t*)(v1 - 0x190) = v90;
                uint64_t v91 = runtime_convT64(*(uint64_t*)v85) /* arguments inferred */;
                *(uint64_t*)v88 = (uint64_t)&g_c42420;
                *(uint64_t*)(v1 - 0x180) = v91;
                fmt_Fprintf(&g_1011e60, *(uint64_t*)v63, &g_cd6fd7, 0xb, v86, 3, 3) /* arguments inferred */;
            } else {
                uint64_t v92 = v1 - 0x1c8;
                *(uint128_t*)v92 = unknown_xmm15_9d4b27;
                uint64_t v93 = v1 - 0x1b8;
                *(uint128_t*)v93 = unknown_xmm15_9d4b27;
                uint64_t v94 = runtime_convTstring(*(uint64_t*)v77, *(uint64_t*)v79) /* arguments inferred */;
                *(uint64_t*)v92 = (uint64_t)&g_c42c20;
                *(uint64_t*)(v1 - 0x1c0) = v94;
                uint64_t v95 = runtime_convT64(*(uint64_t*)v81) /* arguments inferred */;
                *(uint64_t*)v93 = (uint64_t)&g_c42420;
                *(uint64_t*)(v1 - 0x1b0) = v95;
                fmt_Fprintf(&g_1011e60, *(uint64_t*)v63, &g_cd21e3, 6, v92, 2, 2) /* arguments inferred */;
            }
            uint64_t v96 = runtime_mapassign_faststr(&g_c5a8c0, *(uint64_t*)(*(uint64_t*)v10 + 0x5c8), *(uint64_t*)v77, *(uint64_t*)v79) /* arguments inferred */;
            *(uint64_t*)v96 = *(uint64_t*)v81;
            v74 = *(uint64_t*)v75 + 1;
            if ((int64_t)*(uint64_t*)v49 <= (int64_t)v74) break;
            v72 = *(uint64_t **)v59;
            v73 = v72 + 2 /* 0x10 bytes */;
        }
        v65 = *(uint32_t **)v68;
        v62 = *(uint64_t **)v63;
        v64 = *(uint32_t **)v10;
    }
    uint32_t *v97 = v64 + 0x170 /* 0x5c0 bytes */;
    uint32_t v98 = *v97;
    *v97 = v98 - 1;
    uint32_t v99 = v98 - 1;
    if (v99 != 0) {
        sync___Mutex__unlockSlow(v65, v99, v62) /* arguments inferred */;
        v62 = *(uint64_t **)v63;
        v64 = *(uint32_t **)v10;
    }
    uint64_t v100 = *(uint64_t*)v64;
    uint64_t v101 = v1 - 0x1e8;
    *(uint64_t*)v101 = v100;
    uint64_t v102 = runtime_concatstring2(v1 - 0x2f68, &g_ce34fa, 0x12, v62[1], v62[2], v100) /* arguments inferred */;
    uint64_t v103;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v101, v102, &rbx=v103) /* arguments inferred */;
    uint64_t v105;
    uint64_t v104 = tx2_internal_server___tickStats__snapshot(*(uint64_t*)v10 + 0x5a8, /*?*/ v103, &rbx=v105) /* arguments inferred */;
    uint64_t v106 = v1 - 0x220;
    *(uint64_t*)v106 = v104;
    uint64_t v107 = v1 - 0x2fa8;
    *(uint64_t*)v107 = v105;
    uint64_t v110;
    uint64_t v109;
    uint64_t v108 = tx2_internal_config_EnvInt(&g_cdb4d2, 0xe, 5, &rbx=v110, &rcx=v109) /* arguments inferred */;
    if ((int64_t)v108 > 0) {
        v111 = *(uint64_t*)v107;
        if ((int64_t)v108 <= (int64_t)v111) v111 = v108;
    } else {
        v111 = *(uint64_t*)v107;
    }
    if ((int64_t)v111 <= 0) {
        return tx2_internal_logg___Logger__Info(*(uint64_t*)(*(uint64_t*)v10), 0xd35610, 0x5c) /* arguments inferred */;
    }
    uint64_t v112 = v1 - 0x2f70;
    *(uint64_t*)v112 = v111;
    uint64_t v113 = runtime_newobject(&g_c77e80, /*?*/ v110, /*?*/ v109) /* arguments inferred */;
    uint64_t v114 = v1 - 0x1f0;
    *(uint64_t*)v114 = v113;
    *(uint64_t*)(v113 + 8) = 0;
    uint64_t v115 = *(uint64_t*)v112;
    uint64_t v116 = *(uint64_t*)v106;
    uint64_t v117 = *(uint64_t*)v107;
    uint64_t v118 = 0;
    while ((int64_t)v118 < (int64_t)v115) {
        if (v117 <= v118) {
            runtime_panicIndex(v118, v117, v117) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v119 = v1 - 0x2f90;
        *(uint64_t*)v119 = v118;
        uint64_t v120 = v116 + v118 * 0x38;
        uint64_t v121 = v1 - 0x140;
        *(uint64_t*)v121 = *(uint64_t*)v120;
        uint64_t v122 = v1 - 0x138;
        *(uint128_t*)v122 = *(uint128_t*)(v120 + 8);
        uint64_t v123 = v1 - 0x128;
        *(uint128_t*)v123 = *(uint128_t*)(v120 + 0x18);
        uint64_t v124 = v1 - 0x118;
        *(uint128_t*)v124 = *(uint128_t*)(v120 + 0x28);
        uint64_t v125 = *(uint64_t*)(v1 - 0x120);
        uint64_t v126 = v1 - 0x2f80;
        *(uint64_t*)v126 = v125;
        uint64_t v127 = *(uint64_t*)v123;
        uint64_t v128 = v1 - 0x2f88;
        *(uint64_t*)v128 = v127;
        *(uint64_t*)(v1 - 0x178) = *(uint64_t*)v121;
        *(uint128_t*)(v1 - 0x170) = *(uint128_t*)v122;
        *(uint128_t*)(v1 - 0x160) = *(uint128_t*)v123;
        uint64_t v129 = v1 - 0x150;
        *(uint128_t*)v129 = *(uint128_t*)v124;
        uint64_t v130 = *(uint64_t*)(v1 - 0x148);
        if ((int64_t)v130 > 0) {
            v113 = (uint64_t)((int64_t)*(uint64_t*)v129 / (int64_t)(v130));
            v131 = v113;
        } else {
            v131 = 0;
        }
        uint64_t v132 = v1 - 0x2fd0;
        *(uint64_t*)v132 = v131;
        uint64_t v133 = v1 - 0xc8;
        *(uint64_t*)v44 = v45;
        sub_46562b(v113, v117, v115, v17, v118, v125, v127, v130) /* arguments inferred */;
        v45 = *(uint64_t*)v44;
        uint64_t v134 = runtime_convTstring(*(uint64_t*)v121, *(uint64_t*)v122, *(uint64_t*)v121) /* arguments inferred */;
        *(uint64_t*)v133 = (uint64_t)&g_c42c20;
        *(uint64_t*)(v1 - 0xc0) = v134;
        uint64_t v135 = runtime_convT64(*(uint64_t*)(v1 - 0x130)) /* arguments inferred */;
        *(uint64_t*)(v1 - 0xb8) = (uint64_t)&g_c9d680;
        *(uint64_t*)(v1 - 0xb0) = v135;
        uint128_t v136 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v6, xmm0=0, src=*(uint64_t*)v126);
        uint128_t v137 = __x86_float_bits64_divide__xmm0(mxcsr=v6, xmm0=v136, src=(uint64_t)g_100f800);
        uint64_t v138 = runtime_convT64(v137) /* arguments inferred */;
        *(uint64_t*)(v1 - 0xa8) = (uint64_t)&g_c415a0;
        *(uint64_t*)(v1 - 0xa0) = v138;
        uint128_t v139 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v6, xmm0=0, src=*(uint64_t*)v128);
        uint128_t v140 = __x86_float_bits64_divide__xmm0(mxcsr=v6, xmm0=v139, src=(uint64_t)g_100f800);
        uint64_t v141 = runtime_convT64(v140) /* arguments inferred */;
        *(uint64_t*)(v1 - 0x98) = (uint64_t)&g_c415a0;
        *(uint64_t*)(v1 - 0x90) = v141;
        uint128_t v142 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v6, xmm0=0, src=*(uint64_t*)v132);
        uint128_t v143 = __x86_float_bits64_divide__xmm0(mxcsr=v6, xmm0=v142, src=(uint64_t)g_100f800);
        uint64_t v144 = runtime_convT64(v143) /* arguments inferred */;
        *(uint64_t*)v43 = (uint64_t)&g_c415a0;
        *(uint64_t*)(v1 - 0x80) = v144;
        uint64_t v145 = runtime_convT64(*(uint64_t*)(v1 - 0x110)) /* arguments inferred */;
        *(uint64_t*)(v1 - 0x78) = (uint64_t)&g_c42420;
        *(uint64_t*)(v1 - 0x70) = v145;
        fmt_Fprintf(&g_1011e60, *(uint64_t*)v114, &g_d184ab, 0x3b, v133, 6, 6) /* arguments inferred */;
        v118 = *(uint64_t*)v119 + 1;
        v115 = *(uint64_t*)v112;
        v116 = *(uint64_t*)v106;
        v117 = *(uint64_t*)v107;
        v113 = *(uint64_t*)v114;
    }
    uint64_t v146 = v1 - 0x228;
    *(uint64_t*)v146 = *(uint64_t*)(v113 + 8);
    uint64_t v147 = *(uint64_t*)(v113 + 0x10);
    uint64_t v148 = v1 - 0x2fd8;
    *(uint64_t*)v148 = v147;
    uint64_t v149 = v1 - 0x1c8;
    *(uint128_t*)v149 = unknown_xmm15_9d46e9;
    uint64_t v150 = v1 - 0x1b8;
    *(uint128_t*)v150 = unknown_xmm15_9d46e9;
    uint64_t v151 = runtime_convT64(v115, v147, v115) /* arguments inferred */;
    *(uint64_t*)v149 = (uint64_t)&g_c42360;
    *(uint64_t*)(v1 - 0x1c0) = v151;
    uint64_t v152 = runtime_convTstring(*(uint64_t*)v146, *(uint64_t*)v148, (uint64_t)&g_c42360) /* arguments inferred */;
    *(uint64_t*)v150 = 0xc42c20;
    *(uint64_t*)(v1 - 0x1b0) = v152;
    uint64_t v153 = fmt_Sprintf(0xd402a1, 0x6c, v149, 2, 2) /* arguments inferred */;
    return tx2_internal_logg___Logger__Info(*(uint64_t*)(*(uint64_t*)v10), v153) /* arguments inferred */;
}
