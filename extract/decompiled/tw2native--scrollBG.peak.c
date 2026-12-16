struct s_791a60_1 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 31 calls with inferred arguments
uint64_t main___scrollBG__peak(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint64_t g_aa9b60, g_aa9ad8, g_aa9e70, g_aa9648, g_aa9f48, g_aa9a18, g_aa9838, g_aaa180, g_aa9408, g_aa9460, g_aa9500, g_aa9988, g_aa9540, g_aa95d0, g_aa9bb8, g_aa9be8, g_aa9e08, g_aa9b48, g_aa9b58, g_aa9ac8, g_aa9498, g_aa9a98, g_aa9a80, g_aa9510, g_aa9a40, g_aa9b70, g_aa9638, g_aa95c0, g_aa9798, g_aa97d8, g_aa9b28, g_aa9778, g_aa9520, g_aa9678, g_aa9628;
    uint64_t v13, v85, v86, v123, v131, v244, v253, v254, v255, v275, v276, v290, v301, v304, v310, v317, v318, v321, v366;
    uint128_t v107, v126, v130, v193, v205, v245, v246, v248, v249, v250, v265, v269, v316, v320;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint128_t v4 = xmm1;
    uint64_t v5 = mxcsr;
    uint128_t v6 = xmm2;
    uint128_t v7 = xmm3;
    uint128_t v8 = xmm0;
    uint64_t v9 = rbx;
    uint128_t v10 = xmm4;
    uint64_t v11 = rcx;
    uint64_t v12 = rax;
    while (true) {
        v13 = v1 - 0x260;
        if (v13 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v12;
        *(uint64_t*)(v1 + 0x10) = v9;
        *(uint64_t*)(v1 + 0x18) = v8;
        *(uint64_t*)(v1 + 0x20) = v4;
        *(uint64_t*)(v1 + 0x28) = v6;
        *(uint64_t*)(v1 + 0x30) = v7;
        *(uint64_t*)(v1 + 0x38) = v11;
        *(uint64_t*)(v1 + 0x40) = v10;
        runtime_morestack_noctxt(/* unknown arguments */);
        v12 = *(uint64_t*)(unknown_rsp_793b80 + 8);
        v9 = *(uint64_t*)(unknown_rsp_793b80 + 0x10);
        v8 = (uint128_t)*(uint64_t*)(unknown_rsp_793b80 + 0x18);
        v4 = (uint128_t)*(uint64_t*)(unknown_rsp_793b80 + 0x20);
        v6 = (uint128_t)*(uint64_t*)(unknown_rsp_793b80 + 0x28);
        v7 = (uint128_t)*(uint64_t*)(unknown_rsp_793b80 + 0x30);
        v11 = *(uint64_t*)(unknown_rsp_793b80 + 0x38);
        v10 = (uint128_t)*(uint64_t*)(unknown_rsp_793b80 + 0x40);
        v1 = unknown_rsp_793b80;
        v2 = unknown_r14_793b80;
        v3 = unknown_rbp_793b80;
        v5 = unknown_mxcsr_793b80;
    }
    uint64_t v14 = v1 - 8;
    *(uint64_t*)v14 = v3;
    uint128_t v15 = __x86_float_bits64_subtract__xmm1(mxcsr=v5, xmm1=v4, src=(uint64_t)v6);
    flags_t v16 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm6=(uint128_t)g_aa9b60, src=(uint64_t)v15);
    if (__x86_cond_a(v16)) return;
    flags_t v17 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm6=(uint128_t)g_aa9ad8, src=(uint64_t)v7);
    if (__x86_cond_a(v17)) return;
    flags_t v18 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm3=v7, src=(uint64_t)g_aa9e70);
    if (!__x86_cond_be(v18)) v7 = (uint128_t)g_aa9e70;
    uint128_t v19 = __x86_float_bits64_add__xmm3(mxcsr=v5, xmm3=v7, src=(uint64_t)v7);
    uint128_t v20 = __x86_float_bits64_multiply__xmm3(mxcsr=v5, xmm3=v19, src=(uint64_t)g_aa9648);
    uint64_t v21 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v5, src=(uint64_t)v20);
    if ((int64_t)(v21 + 1) < 0x18) return;
    uint64_t v22 = v1 - 0x148;
    *(uint64_t*)v22 = v15;
    uint64_t v23 = v1 - 0x150;
    *(uint64_t*)v23 = v7;
    uint64_t v24 = v1 - 0x158;
    *(uint64_t*)v24 = v21;
    uint64_t v25 = v1 - 0x210;
    *(uint64_t*)v25 = v21 + 1;
    uint64_t v26 = v1 + 0x18;
    *(uint64_t*)v26 = v8;
    uint64_t v27 = v1 - 0x160;
    *(uint64_t*)v27 = v4;
    *(uint64_t*)(v1 + 0x28) = v6;
    uint64_t v28 = v1 - 0x68;
    *(uint64_t*)v28 = v9;
    uint64_t v29 = v1 + 0x40;
    *(uint64_t*)v29 = v10;
    uint64_t v30 = v1 + 0x38;
    *(uint64_t*)v30 = v11;
    uint64_t v31 = v11 * 0x165667b1;
    uint64_t v32 = v1 - 0x168;
    *(uint64_t*)v32 = v31;
    uint32_t v33 = v31 + 0x6484649f;
    uint32_t v34 = (v33 ^ (uint32_t)((int32_t)v33 >> 13)) * 0x4bf19f61;
    uint32_t v35 = v34 ^ (uint32_t)((int32_t)v34 >> 16);
    uint64_t v36 = v35 - (uint32_t)(((uint64_t)v35 * 0xd1b71759) >> 0x2d) * 0x2710;
    uint128_t v37 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v5, xmm0=0, src=v36);
    uint128_t v38 = __x86_float_bits64_divide__xmm0(mxcsr=v5, xmm0=v37, src=(uint64_t)g_aa9f48);
    uint128_t v39 = __x86_float_bits64_multiply__xmm2(mxcsr=v5, xmm2=(uint128_t)g_aa9a18, src=(uint64_t)v38);
    uint64_t v40 = __x86_float_bits64_integer_bits64_to_signed_truncate__rsi(mxcsr=v5, src=(uint64_t)v39);
    uint64_t v41 = v1 - 0x218;
    *(uint64_t*)v41 = v40 + 4;
    uint64_t v42 = runtime_makeslice(&g_7c2200, v40 + 4, v40 + 4, v36, v40) /* arguments inferred */;
    uint64_t v43 = v1 - 0x70;
    *(uint64_t*)v43 = v42;
    uint64_t v44 = runtime_makeslice(&g_7c2200, *(uint64_t*)v41, *(uint64_t*)v41) /* arguments inferred */;
    uint64_t v45 = v1 - 0x78;
    *(uint64_t*)v45 = v44;
    uint64_t v46 = runtime_makeslice(&g_7c2200, *(uint64_t*)v41, *(uint64_t*)v41) /* arguments inferred */;
    uint64_t v47 = *(uint64_t*)v41;
    uint64_t v48 = *(uint64_t*)v45;
    uint64_t v49 = *(uint64_t*)v43;
    uint64_t v50 = *(uint64_t*)v30;
    uint64_t v51 = 0;
    while ((int64_t)v51 < (int64_t)v47) {
        uint64_t v52 = (v51 + (v51 + v51 * 2) * 2 + v50) * 0x165667b1;
        uint32_t v53 = v52 - 0x4bd1c503;
        uint32_t v54 = (v53 ^ (uint32_t)((int32_t)v53 >> 13)) * 0x4bf19f61;
        uint32_t v55 = v54 ^ (uint32_t)((int32_t)v54 >> 16);
        uint128_t v56 = __x86_float_bits64_integer_bits64_from_signed__xmm1(mxcsr=v5, xmm1=0, src=(uint64_t)(v55 - (uint32_t)(((uint64_t)v55 * 0xd1b71759) >> 0x2d) * 0x2710));
        uint128_t v57 = (uint128_t)g_aa9f48;
        uint128_t v58 = __x86_float_bits64_divide__xmm1(mxcsr=v5, xmm1=v56, src=(uint64_t)v57);
        uint128_t v59 = __x86_float_bits64_add__xmm1(mxcsr=v5, xmm1=v58, src=(uint64_t)v58);
        uint128_t v60 = __x86_float_bits64_subtract__xmm1(mxcsr=v5, xmm1=v59, src=(uint64_t)g_aa9838);
        uint128_t v61 = __x86_float_bits64_multiply__xmm1(mxcsr=v5, xmm1=v60, src=(uint64_t)g_aa9778);
        uint64_t v62 = v51 * 8;
        *(uint64_t*)(v49 + v62) = v61;
        uint32_t v63 = v52 + 0x3d8115b;
        uint32_t v64 = (v63 ^ (uint32_t)((int32_t)v63 >> 13)) * 0x4bf19f61;
        uint32_t v65 = v64 ^ (uint32_t)((int32_t)v64 >> 16);
        uint128_t v66 = __x86_float_bits64_integer_bits64_from_signed__xmm1(mxcsr=v5, xmm1=0, src=(uint64_t)(v65 - (uint32_t)(((uint64_t)v65 * 0xd1b71759) >> 0x2d) * 0x2710));
        uint128_t v67 = __x86_float_bits64_divide__xmm1(mxcsr=v5, xmm1=v66, src=(uint64_t)v57);
        uint128_t v68 = __x86_float_bits64_multiply__xmm1(mxcsr=v5, xmm1=v67, src=(uint64_t)g_aa9520);
        uint128_t v69 = __x86_float_bits64_add__xmm1(mxcsr=v5, xmm1=v68, src=(uint64_t)g_aa9500);
        *(uint64_t*)(v48 + v62) = v69;
        uint32_t v70 = v52 + 0x5381e7b9;
        uint32_t v71 = (v70 ^ (uint32_t)((int32_t)v70 >> 13)) * 0x4bf19f61;
        uint32_t v72 = v71 ^ (uint32_t)((int32_t)v71 >> 16);
        uint128_t v73 = __x86_float_bits64_integer_bits64_from_signed__xmm1(mxcsr=v5, xmm1=0, src=(uint64_t)(v72 - (uint32_t)(((uint64_t)v72 * 0xd1b71759) >> 0x2d) * 0x2710));
        uint128_t v74 = __x86_float_bits64_divide__xmm1(mxcsr=v5, xmm1=v73, src=(uint64_t)v57);
        uint128_t v75 = __x86_float_bits64_multiply__xmm1(mxcsr=v5, xmm1=v74, src=(uint64_t)g_aa9678);
        uint128_t v76 = __x86_float_bits64_add__xmm1(mxcsr=v5, xmm1=v75, src=(uint64_t)g_aa9628);
        *(uint64_t*)(v46 + v62) = v76;
        v51 = v51 + 1;
    }
    uint64_t v77 = v1 - 0x60;
    *(uint128_t*)v77 = unknown_xmm15_791c0b;
    uint64_t v78 = v1 - 0x88;
    uint64_t v79 = v1 - 0x2f0;
    *(uint64_t*)v79 = v14;
    uint64_t v80;
    uint64_t v81 = sub_462af0(v46, &rsi=v80) /* arguments inferred */;
    uint64_t v82 = *(uint64_t*)v79;
    *(uint64_t*)v77 = (uint64_t)main___scrollBG__peak_func1 /* 0x793bc0 */;
    *(uint64_t*)(v1 - 0x58) = v47;
    *(uint64_t*)(v1 - 0x50) = v49;
    *(uint64_t*)(v1 - 0x48) = v47;
    *(uint64_t*)(v1 - 0x40) = v47;
    *(uint64_t*)(v1 - 0x38) = v80;
    *(uint64_t*)(v1 - 0x30) = v47;
    *(uint64_t*)(v1 - 0x28) = v47;
    *(uint64_t*)(v1 - 0x20) = v81;
    *(uint64_t*)(v1 - 0x18) = v47;
    *(uint64_t*)(v1 - 0x10) = v47;
    uint128_t v83 = 0;
    uint64_t v84 = 0;
    while (true) {
        v85 = v1 - 0x278;
        *(uint64_t*)v85 = v83;
        v86 = *(uint64_t*)v25;
        if ((int64_t)v84 >= (int64_t)v86) break;
        uint64_t v87 = v1 - 0x1c8;
        *(uint64_t*)v87 = v84;
        uint64_t v88 = *(uint64_t*)v77;
        ((uint64_t (*)())v88)(v84, v88, v86) /* arguments inferred */;
        v83 = __result_xmm0();
        uint128_t v89 = (uint128_t)*(uint64_t*)v85;
        flags_t v90 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm0=v83, src=(uint64_t)v89);
        if (!__x86_cond_a(v90)) v83 = v89;
        v84 = *(uint64_t*)v87 + 1;
    }
    flags_t v91 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm1=(uint128_t)g_aa9408, src=(uint64_t)v83);
    if (__x86_cond_a(v91)) return v84;
    *(uint64_t*)v43 = runtime_makeslice(&g_7c2200, v86, v86) /* arguments inferred */;
    uint64_t v92 = 0;
    while ((int64_t)v92 < (int64_t)*(uint64_t*)v25) {
        uint64_t v93 = v1 - 0x1d0;
        *(uint64_t*)v93 = v92;
        uint128_t v94 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v5, xmm0=0, src=v92);
        uint128_t v95 = __x86_float_bits64_add__xmm0(mxcsr=v5, xmm0=v94, src=(uint64_t)v94);
        uint128_t v96 = __x86_float_bits64_integer_bits64_from_signed__xmm1(mxcsr=v5, xmm1=0, src=*(uint64_t*)v25);
        uint128_t v97 = __x86_float_bits64_subtract__xmm1(mxcsr=v5, xmm1=v96, src=(uint64_t)g_aa9838);
        uint128_t v98 = __x86_float_bits64_divide__xmm0(mxcsr=v5, xmm0=v95, src=(uint64_t)v97);
        uint128_t v99 = __x86_float_bits64_add__xmm0(mxcsr=v5, xmm0=v98, src=(uint64_t)g_aaa180);
        *(uint64_t*)(v1 - 0x270) = v99;
        uint64_t v100 = *(uint64_t*)v77;
        ((uint64_t (*)())v100)(v100) /* arguments inferred */;
        uint128_t v101 = __result_xmm0();
        uint64_t v102 = v1 - 0x170;
        *(uint64_t*)v102 = v101;
        main_noise2(*(uint64_t*)v30) /* arguments inferred */;
        uint128_t v103 = __result_xmm0();
        uint128_t v104 = __x86_float_bits64_divide__xmm1(mxcsr=v5, xmm1=(uint128_t)*(uint64_t*)v102, src=(uint64_t)*(uint64_t*)v85);
        uint128_t v105 = __x86_float_bits64_subtract__xmm0(mxcsr=v5, xmm0=v103, src=(uint64_t)g_aa9648);
        uint128_t v106 = __x86_float_bits64_multiply__xmm0(mxcsr=v5, xmm0=v105, src=(uint64_t)g_aa9460);
        v107 = __x86_float_bits64_add__xmm0(mxcsr=v5, xmm0=v106, src=(uint64_t)v104);
        flags_t v108 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm1=0, src=(uint64_t)v107);
        if (__x86_cond_be(v108)) {
            flags_t v109 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm0=v107, src=(uint64_t)g_aa9838);
            if (!__x86_cond_be(v109)) v107 = (uint128_t)g_aa9838;
        } else {
            v107 = 0;
        }
        uint128_t v110 = __x86_float_bits64_multiply__xmm0(mxcsr=v5, xmm0=v107, src=(uint64_t)*(uint64_t*)v22);
        uint128_t v111 = __x86_float_bits64_subtract__xmm7(mxcsr=v5, xmm7=(uint128_t)*(uint64_t*)v27, src=(uint64_t)v110);
        uint64_t v112 = *(uint64_t*)v93;
        *(uint64_t*)(*(uint64_t*)v43 + v112 * 8) = v111;
        v92 = v112 + 1;
    }
    uint64_t v113 = *(uint64_t*)v24 + 3;
    uint64_t v114 = v1 - 0x1b0;
    *(uint64_t*)v114 = v113;
    uint64_t v115 = runtime_makeslice(&g_7d82c0, 0, v113) /* arguments inferred */;
    uint64_t *v116 = *(uint64_t **)v43;
    uint128_t v117 = (uint128_t)*(uint64_t*)v23;
    uint128_t v118 = (uint128_t)*(uint64_t*)v26;
    uint64_t v119 = *(uint64_t*)v25;
    uint64_t v120 = *(uint64_t*)v114;
    uint64_t v121 = 0;
    uint64_t v122 = 0;
    while (true) {
        v123 = v1 - 0x1b8;
        *(uint64_t*)v123 = v121;
        if ((int64_t)v122 >= (int64_t)v119) break;
        uint64_t v124 = v121 + 1;
        uint64_t v125 = v116[v122];
        v126 = (uint128_t)v125;
        uint128_t v127 = __x86_float_bits64_subtract__xmm1(mxcsr=v5, xmm1=v118, src=(uint64_t)v117);
        uint128_t v128 = __x86_float_bits64_integer_bits64_from_signed__xmm4(mxcsr=v5, xmm4=0, src=v122);
        uint128_t v129 = __x86_float_bits64_add__xmm4(mxcsr=v5, xmm4=v128, src=(uint64_t)v128);
        v130 = __x86_float_bits64_add__xmm4(mxcsr=v5, xmm4=v129, src=(uint64_t)v127);
        if (v120 >= v124) {
            v131 = v121;
            v121 = v124;
        } else {
            uint64_t v132 = v1 - 0x1d8;
            *(uint64_t*)v132 = v122;
            uint64_t v133 = v1 - 0x288;
            *(uint64_t*)v133 = v130;
            uint64_t v134 = v1 - 0x170;
            *(uint64_t*)v134 = v125;
            uint64_t v135;
            v115 = runtime_growslice(&g_7d82c0, v115, v121, &rbx=v135, &rcx=v120) /* arguments inferred */;
            v121 = v135 + 1;
            v116 = *(uint64_t **)v43;
            v131 = *(uint64_t*)v123;
            v119 = *(uint64_t*)v25;
            v117 = (uint128_t)*(uint64_t*)v23;
            v126 = (uint128_t)*(uint64_t*)v134;
            v118 = (uint128_t)*(uint64_t*)v26;
            v130 = (uint128_t)*(uint64_t*)v133;
            v122 = *(uint64_t*)v132;
        }
        uint64_t v136 = v115 + (v131 << 4);
        *(uint64_t*)v136 = v130;
        *(uint64_t*)(v136 + 8) = v126;
        v122 = v122 + 1;
    }
    uint64_t v137 = v121 + 2;
    uint128_t v138 = __x86_float_bits64_add__xmm1(mxcsr=v5, xmm1=v118, src=(uint64_t)v117);
    uint128_t v139 = __x86_float_bits64_subtract__xmm2(mxcsr=v5, xmm2=v118, src=(uint64_t)v117);
    uint64_t v140 = v1 - 0x170;
    *(uint64_t*)v140 = v139;
    if (v120 < v137) {
        uint64_t v141 = v1 - 0x178;
        *(uint64_t*)v141 = v138;
        uint64_t v142;
        v115 = runtime_growslice(&g_7d82c0, v115, v121, &rbx=v142, &rcx=v120) /* arguments inferred */;
        v137 = v142 + 2;
        v121 = *(uint64_t*)v123;
        v138 = (uint128_t)*(uint64_t*)v141;
        v139 = (uint128_t)*(uint64_t*)v140;
    }
    uint64_t v143 = v1 - 0x80;
    *(uint64_t*)v143 = v115;
    *(uint64_t*)v123 = v137;
    *(uint64_t*)v114 = v120;
    uint64_t v144 = v115 + (v121 << 4);
    *(uint64_t*)v144 = v138;
    uint64_t v145 = *(uint64_t*)v27;
    *(uint64_t*)(v144 + 8) = v145;
    *(uint64_t*)(v144 + 0x10) = v139;
    *(uint64_t*)(v144 + 0x18) = v145;
    uint32_t v146 = main_mixColor(0x8a7458, 0x1f1912) /* arguments inferred */;
    main___canvas__polyFade(*(uint64_t*)v28, *(uint64_t*)v143, *(uint64_t*)v123, *(uint64_t*)v114, v146, v137) /* arguments inferred */;
    uint64_t v147 = *(uint64_t*)v32;
    uint32_t v148 = v147 - 0x45947c5d;
    uint32_t v149 = (v148 ^ (uint32_t)((int32_t)v148 >> 13)) * 0x4bf19f61;
    uint32_t v150 = v149 ^ (uint32_t)((int32_t)v149 >> 16);
    uint128_t v151 = __x86_float_bits64_integer_bits64_from_signed__xmm1(mxcsr=v5, xmm1=0, src=(uint64_t)(v150 - (uint32_t)(((uint64_t)v150 * 0xd1b71759) >> 0x2d) * 0x2710));
    uint128_t v152 = (uint128_t)g_aa9f48;
    uint128_t v153 = __x86_float_bits64_divide__xmm1(mxcsr=v5, xmm1=v151, src=(uint64_t)v152);
    uint128_t v154 = __x86_float_bits64_multiply__xmm1(mxcsr=v5, xmm1=v153, src=(uint64_t)g_aa9988);
    uint64_t v155 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v5, src=(uint64_t)v154) + 2;
    uint64_t v156 = v1 - 0x230;
    *(uint64_t*)v156 = v155;
    uint128_t v157 = (uint128_t)*(uint64_t*)v23;
    uint128_t v158 = (uint128_t)*(uint64_t*)v27;
    uint64_t v159 = *(uint64_t*)v25;
    uint64_t v160 = *(uint64_t*)v43;
    uint128_t v161 = (uint128_t)*(uint64_t*)v140;
    uint64_t v162 = *(uint64_t*)v24;
    uint64_t v163 = *(uint64_t*)v30;
    uint64_t v164 = 0;
    while ((int64_t)v164 < (int64_t)v155) {
        uint128_t v165 = __x86_float_bits64_integer_bits64_from_signed__xmm6(mxcsr=v5, xmm6=0, src=v162 - 3);
        uint64_t v166 = (v163 + v164) * 0x165667b1;
        uint32_t v167 = v166 + 0xa155a01;
        uint32_t v168 = (v167 ^ (uint32_t)((int32_t)v167 >> 13)) * 0x4bf19f61;
        uint32_t v169 = v168 ^ (uint32_t)((int32_t)v168 >> 16);
        uint128_t v170 = __x86_float_bits64_integer_bits64_from_signed__xmm7(mxcsr=v5, xmm7=0, src=(uint64_t)(v169 - (uint32_t)(((uint64_t)v169 * 0xd1b71759) >> 0x2d) * 0x2710));
        uint128_t v171 = __x86_float_bits64_divide__xmm7(mxcsr=v5, xmm7=v170, src=(uint64_t)v152);
        uint128_t v172 = __x86_float_bits64_multiply__xmm7(mxcsr=v5, xmm7=v171, src=(uint64_t)v165);
        uint64_t v173 = __x86_float_bits64_integer_bits64_to_signed_truncate__r12(mxcsr=v5, src=(uint64_t)v172);
        uint32_t v174 = v166 - 0x5696f943;
        uint32_t v175 = (v174 ^ (uint32_t)((int32_t)v174 >> 13)) * 0x4bf19f61;
        uint32_t v176 = v175 ^ (uint32_t)((int32_t)v175 >> 16);
        uint64_t v177 = v176 - (uint32_t)(((uint64_t)v176 * 0xd1b71759) >> 0x2d) * 0x2710;
        if (v173 + 2 >= v159) {
            runtime_panicIndex(v173 + 2, v177, v159, v160, v159, v162, v163, v166, 0x480a155a01) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v178 = v1 - 0x1f0;
        *(uint64_t*)v178 = v164;
        uint32_t v179 = v166 + 0x48bcb379;
        uint32_t v180 = (v179 ^ (uint32_t)((int32_t)v179 >> 13)) * 0x4bf19f61;
        uint32_t v181 = v180 ^ (uint32_t)((int32_t)v180 >> 16);
        uint128_t v182 = __x86_float_bits64_integer_bits64_from_signed__xmm13(mxcsr=v5, xmm13=0, src=(uint64_t)(v181 - (uint32_t)(((uint64_t)v181 * 0xd1b71759) >> 0x2d) * 0x2710));
        uint128_t v183 = __x86_float_bits64_divide__xmm13(mxcsr=v5, xmm13=v182, src=(uint64_t)v152);
        flags_t v184 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm13=v183, src=(uint64_t)g_aa95d0);
        if (__x86_cond_be(v184)) {
            uint32_t v185 = v166 - 0x17ef9fcb;
            uint32_t v186 = (v185 ^ (uint32_t)((int32_t)v185 >> 13)) * 0x4bf19f61;
            uint32_t v187 = v186 ^ (uint32_t)((int32_t)v186 >> 16);
            uint32_t v188 = (((uint64_t)v187 * 0xd1b71759) >> 0x2d) * 0x2710;
            uint128_t v189 = __x86_float_bits64_integer_bits64_from_signed__xmm13(mxcsr=v5, xmm13=0, src=(uint64_t)(v187 - v188));
            uint128_t v190 = __x86_float_bits64_divide__xmm13(mxcsr=v5, xmm13=v189, src=(uint64_t)v152);
            uint128_t v191 = __x86_float_bits64_multiply__xmm13(mxcsr=v5, xmm13=v190, src=(uint64_t)g_aa9b48);
            uint128_t v192 = __x86_float_bits64_add__xmm13(mxcsr=v5, xmm13=v191, src=(uint64_t)g_aa9b58);
            v193 = __x86_float_bits64_multiply__xmm13(mxcsr=v5, xmm13=v192, src=(uint64_t)*(uint64_t*)v29);
            flags_t v194 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm3=0, src=(uint64_t)v193);
            if (__x86_cond_be(v194)) {
                flags_t v195 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm13=v193, src=(uint64_t)g_aa9e08);
                if (!__x86_cond_be(v195)) v193 = (uint128_t)g_aa9e08;
            } else {
                v193 = 0;
            }
            uint64_t v196 = __x86_float_bits64_integer_bits32_to_signed_truncate__rcx(mxcsr=v5, src=(uint64_t)v193);
            main___canvas__glow(*(uint64_t*)v28, 0xf0e2c4, v196, v160, v159, v162, v163, v188, 0x480a155a01) /* arguments inferred */;
        } else {
            uint32_t v197 = v166 - 0x67997629;
            uint32_t v198 = (v197 ^ (uint32_t)((int32_t)v197 >> 13)) * 0x4bf19f61;
            uint32_t v199 = v198 ^ (uint32_t)((int32_t)v198 >> 16);
            uint32_t v200 = (((uint64_t)v199 * 0xd1b71759) >> 0x2d) * 0x2710;
            uint128_t v201 = __x86_float_bits64_integer_bits64_from_signed__xmm13(mxcsr=v5, xmm13=0, src=(uint64_t)(v199 - v200));
            uint128_t v202 = __x86_float_bits64_divide__xmm13(mxcsr=v5, xmm13=v201, src=(uint64_t)v152);
            uint128_t v203 = __x86_float_bits64_multiply__xmm13(mxcsr=v5, xmm13=v202, src=(uint64_t)g_aa9bb8);
            uint128_t v204 = __x86_float_bits64_add__xmm13(mxcsr=v5, xmm13=v203, src=(uint64_t)g_aa9be8);
            v205 = __x86_float_bits64_multiply__xmm13(mxcsr=v5, xmm13=v204, src=(uint64_t)*(uint64_t*)v29);
            flags_t v206 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm3=0, src=(uint64_t)v205);
            if (__x86_cond_be(v206)) {
                flags_t v207 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm13=v205, src=(uint64_t)g_aa9e08);
                if (!__x86_cond_be(v207)) v205 = (uint128_t)g_aa9e08;
            } else {
                v205 = 0;
            }
            uint64_t v208 = __x86_float_bits64_integer_bits32_to_signed_truncate__rcx(mxcsr=v5, src=(uint64_t)v205);
            main___canvas__glow(*(uint64_t*)v28, 0x14100a, v208, v160, v159, v162, v163, v200, 0x480a155a01) /* arguments inferred */;
        }
        v164 = *(uint64_t*)v178 + 1;
        v155 = *(uint64_t*)v156;
        v157 = (uint128_t)*(uint64_t*)v23;
        v158 = (uint128_t)*(uint64_t*)v27;
        v159 = *(uint64_t*)v25;
        v160 = *(uint64_t*)v43;
        v161 = (uint128_t)*(uint64_t*)v140;
        v162 = *(uint64_t*)v24;
        v163 = *(uint64_t*)v30;
        v147 = *(uint64_t*)v32;
        v152 = (uint128_t)g_aa9f48;
    }
    uint32_t v209 = v147 - 0xd2a6b8b;
    uint32_t v210 = (v209 ^ (uint32_t)((int32_t)v209 >> 13)) * 0x4bf19f61;
    uint32_t v211 = v210 ^ (uint32_t)((int32_t)v210 >> 16);
    uint128_t v212 = __x86_float_bits64_integer_bits64_from_signed__xmm6(mxcsr=v5, xmm6=0, src=(uint64_t)(v211 - (uint32_t)(((uint64_t)v211 * 0xd1b71759) >> 0x2d) * 0x2710));
    uint128_t v213 = __x86_float_bits64_divide__xmm6(mxcsr=v5, xmm6=v212, src=(uint64_t)v152);
    uint128_t v214 = __x86_float_bits64_multiply__xmm7(mxcsr=v5, xmm7=(uint128_t)g_aa9ac8, src=(uint64_t)v213);
    uint64_t v215 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v5, src=(uint64_t)v214) + 7;
    uint64_t v216 = v1 - 0x220;
    *(uint64_t*)v216 = v215;
    uint64_t v217 = 0;
    while ((int64_t)v217 < (int64_t)v215) {
        uint128_t v218 = __x86_float_bits64_integer_bits64_from_signed__xmm6(mxcsr=v5, xmm6=0, src=v162 - 3);
        uint64_t v219 = (v163 + v217) * 0x165667b1;
        uint32_t v220 = v219 + 0x427f6ad3;
        uint32_t v221 = (v220 ^ (uint32_t)((int32_t)v220 >> 13)) * 0x4bf19f61;
        uint32_t v222 = v221 ^ (uint32_t)((int32_t)v221 >> 16);
        uint128_t v223 = __x86_float_bits64_integer_bits64_from_signed__xmm7(mxcsr=v5, xmm7=0, src=(uint64_t)(v222 - (uint32_t)(((uint64_t)v222 * 0xd1b71759) >> 0x2d) * 0x2710));
        uint128_t v224 = __x86_float_bits64_divide__xmm7(mxcsr=v5, xmm7=v223, src=(uint64_t)v152);
        uint128_t v225 = __x86_float_bits64_multiply__xmm7(mxcsr=v5, xmm7=v224, src=(uint64_t)v218);
        uint64_t v226 = __x86_float_bits64_integer_bits64_to_signed_truncate__r12(mxcsr=v5, src=(uint64_t)v225);
        uint128_t v227 = __x86_float_bits64_integer_bits64_from_signed__xmm6(mxcsr=v5, xmm6=0, src=v226 + 2);
        uint128_t v228 = __x86_float_bits64_add__xmm6(mxcsr=v5, xmm6=v227, src=(uint64_t)v227);
        uint128_t v229 = __x86_float_bits64_add__xmm6(mxcsr=v5, xmm6=v228, src=(uint64_t)v161);
        if (v226 + 2 >= v159) {
            runtime_panicIndex(v226 + 2) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint128_t v230 = __x86_float_bits64_subtract__xmm4(mxcsr=v5, xmm4=v158, src=(uint64_t)*(uint64_t*)(v160 + v226 * 8 + 0x10));
        uint32_t v231 = v219 - 0x6dd6becf;
        uint32_t v232 = (v231 ^ (uint32_t)((int32_t)v231 >> 13)) * 0x4bf19f61;
        uint32_t v233 = v232 ^ (uint32_t)((int32_t)v232 >> 16);
        uint128_t v234 = __x86_float_bits64_integer_bits64_from_signed__xmm9(mxcsr=v5, xmm9=0, src=(uint64_t)(v233 - (uint32_t)(((uint64_t)v233 * 0xd1b71759) >> 0x2d) * 0x2710));
        uint128_t v235 = __x86_float_bits64_divide__xmm9(mxcsr=v5, xmm9=v234, src=(uint64_t)v152);
        uint128_t v236 = __x86_float_bits64_multiply__xmm9(mxcsr=v5, xmm9=v235, src=(uint64_t)g_aa9540);
        uint128_t v237 = __x86_float_bits64_add__xmm9(mxcsr=v5, xmm9=v236, src=(uint64_t)g_aa9498);
        uint128_t v238 = __x86_float_bits64_multiply__xmm9(mxcsr=v5, xmm9=v237, src=(uint64_t)v230);
        flags_t v239 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm4=(uint128_t)g_aa9a98, src=(uint64_t)v238);
        if (!__x86_cond_a(v239)) {
            uint64_t v240 = v1 - 0x1f8;
            *(uint64_t*)v240 = v217;
            *(uint64_t*)(v1 - 0x180) = v219;
            uint64_t v241 = v1 - 0x290;
            *(uint64_t*)v241 = v229;
            uint64_t v242 = v1 - 0x1c0;
            *(uint64_t*)v242 = v238;
            uint64_t v243 = v1 - 0xe0;
            *(uint64_t*)v79 = v82;
            v244 = sub_462af0(v217, v160, v147, v1 - 0x110, v159, v162, v163, v219, 0x40427f6ad3) /* arguments inferred */;
            v245 = __result_xmm6();
            v246 = __result_xmm3();
            uint128_t v247 = __result_xmm7();
            v248 = __result_xmm2();
            v249 = __result_xmm9();
            v82 = *(uint64_t*)v79;
            *(uint64_t*)v243 = v245;
            v250 = __x86_float_bits64_add__xmm7(mxcsr=v5, xmm7=v247, src=(uint64_t)v246);
            uint64_t v251 = v250;
            uint64_t v252 = v1 - 0x178;
            *(uint64_t*)v252 = v251;
            *(uint64_t*)(v1 - 0xd8) = v251;
            *(uint64_t*)v78 = v243;
            v253 = 1;
            v254 = 1;
            v255 = 5;
            while ((int64_t)v253 <= 3) {
                uint64_t v256 = v254 + 1;
                uint64_t v257 = (v244 + v244 * 4 + v163 + v253) * 0x165667b1 + 0x40e1d3178f;
                uint64_t v258 = v1 - 0x188;
                *(uint64_t*)v258 = v257;
                uint32_t v259 = (*(uint64_t*)v258 ^ (uint32_t)((int32_t)v257 >> 13)) * 0x4bf19f61;
                uint32_t v260 = v259 ^ (uint32_t)((int32_t)v259 >> 16);
                uint128_t v261 = __x86_float_bits64_integer_bits64_from_signed__xmm12(mxcsr=v5, xmm12=0, src=(uint64_t)(v260 - (uint32_t)(((uint64_t)v260 * 0xd1b71759) >> 0x2d) * 0x2710));
                uint128_t v262 = __x86_float_bits64_divide__xmm12(mxcsr=v5, xmm12=v261, src=(uint64_t)v248);
                uint128_t v263 = __x86_float_bits64_subtract__xmm12(mxcsr=v5, xmm12=v262, src=(uint64_t)g_aa9648);
                uint128_t v264 = __x86_float_bits64_multiply__xmm12(mxcsr=v5, xmm12=v263, src=(uint64_t)g_aa9a80);
                v265 = __x86_float_bits64_add__xmm12(mxcsr=v5, xmm12=v264, src=(uint64_t)v245);
                uint128_t v266 = __x86_float_bits64_integer_bits64_from_signed__xmm4(mxcsr=v5, xmm4=0, src=v253);
                uint128_t v267 = __x86_float_bits64_multiply__xmm4(mxcsr=v5, xmm4=v266, src=(uint64_t)v249);
                uint128_t v268 = __x86_float_bits64_divide__xmm4(mxcsr=v5, xmm4=v267, src=(uint64_t)v246);
                v269 = __x86_float_bits64_add__xmm4(mxcsr=v5, xmm4=v268, src=(uint64_t)v250);
                if (v255 < v256) {
                    uint64_t v270 = v1 - 0x258;
                    *(uint64_t*)v270 = v253;
                    uint64_t v271 = v1 - 0x1a0;
                    *(uint64_t*)v271 = v265;
                    uint64_t v272 = v1 - 0x1a8;
                    *(uint64_t*)v272 = v269;
                    uint64_t v273 = v1 - 0x248;
                    *(uint64_t*)v273 = v254;
                    uint64_t v274;
                    v275 = runtime_growslice(0x7d82c0, *(uint64_t*)v78, v254, &rbx=v274, &rcx=v255) /* arguments inferred */;
                    v254 = v274 + 1;
                    v253 = *(uint64_t*)v270;
                    v163 = *(uint64_t*)v30;
                    v276 = *(uint64_t*)v273;
                    v248 = (uint128_t)g_aa9f48;
                    v246 = (uint128_t)g_aa9988;
                    v269 = (uint128_t)*(uint64_t*)v272;
                    v245 = (uint128_t)*(uint64_t*)v241;
                    v250 = (uint128_t)*(uint64_t*)v252;
                    v249 = (uint128_t)*(uint64_t*)v242;
                    v265 = (uint128_t)*(uint64_t*)v271;
                    v244 = *(uint64_t*)v240;
                } else {
                    v275 = *(uint64_t*)v78;
                    v276 = v254;
                    v254 = v256;
                }
                uint64_t v277 = v275 + (v276 << 4);
                *(uint64_t*)v277 = v265;
                *(uint64_t*)(v277 + 8) = v269;
                v253 = v253 + 1;
                *(uint64_t*)v78 = v275;
            }
            main___canvas__inkStroke(*(uint64_t*)v28, *(uint64_t*)v78, v254) /* arguments inferred */;
            v217 = *(uint64_t*)v240;
            v147 = *(uint64_t*)v32;
            v215 = *(uint64_t*)v216;
            v159 = *(uint64_t*)v25;
            v160 = *(uint64_t*)v43;
            v162 = *(uint64_t*)v24;
            v163 = *(uint64_t*)v30;
            v157 = (uint128_t)*(uint64_t*)v23;
            v152 = (uint128_t)g_aa9f48;
            v161 = (uint128_t)*(uint64_t*)v140;
            v158 = (uint128_t)*(uint64_t*)v27;
        }
        v217 = v217 + 1;
    }
    uint32_t v278 = v147 - 0x2f2f6557;
    uint32_t v279 = (v278 ^ (uint32_t)((int32_t)v278 >> 13)) * 0x4bf19f61;
    uint32_t v280 = v279 ^ (uint32_t)((int32_t)v279 >> 16);
    uint128_t v281 = __x86_float_bits64_integer_bits64_from_signed__xmm6(mxcsr=v5, xmm6=0, src=(uint64_t)(v280 - (uint32_t)(((uint64_t)v280 * 0xd1b71759) >> 0x2d) * 0x2710));
    uint128_t v282 = __x86_float_bits64_divide__xmm6(mxcsr=v5, xmm6=v281, src=(uint64_t)v152);
    uint128_t v283 = (uint128_t)g_aa9a40;
    uint128_t v284 = __x86_float_bits64_multiply__xmm6(mxcsr=v5, xmm6=v282, src=(uint64_t)v283);
    uint64_t v285 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v5, src=(uint64_t)v284);
    uint64_t v286 = v1 - 0x180;
    *(uint64_t*)v286 = v285;
    uint64_t v287 = v285 + 8;
    uint64_t v288 = v1 - 0x268;
    *(uint64_t*)v288 = v287;
    uint64_t v289 = 0;
    while ((int64_t)v289 < (int64_t)v287) {
        v290 = (v163 + v289) * 0x165667b1;
        uint32_t v291 = v290 + 0x207a7107;
        uint32_t v292 = (v291 ^ (uint32_t)((int32_t)v291 >> 13)) * 0x4bf19f61;
        uint32_t v293 = v292 ^ (uint32_t)((int32_t)v292 >> 16);
        uint128_t v294 = __x86_float_bits64_integer_bits64_from_signed__xmm6(mxcsr=v5, xmm6=0, src=(uint64_t)(v293 - (uint32_t)(((uint64_t)v293 * 0xd1b71759) >> 0x2d) * 0x2710));
        uint128_t v295 = __x86_float_bits64_divide__xmm6(mxcsr=v5, xmm6=v294, src=(uint64_t)v152);
        flags_t v296 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm8=(uint128_t)g_aa9510, src=(uint64_t)v295);
        if (!__x86_cond_a(v296)) {
            uint64_t v297 = v289 * v162;
            if (v285 == 0xfffffffffffffff8) {
                runtime_panicdivide(v297) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint64_t v298 = v1 - 0x188;
            *(uint64_t*)v298 = v289;
            uint64_t v299 = v1 - 0x190;
            *(uint64_t*)v299 = v290;
            bool v300 = v287 == 0xffffffffffffffff;
            if (v300) {
                v301 = 0 - v297;
            } else {
                v301 = (uint64_t)((int64_t)v297 / (int64_t)(v287));
            }
            uint64_t v302 = v1 - 0x1e0;
            *(uint64_t*)v302 = v301;
            uint64_t v303 = (v289 + 1) * v162;
            if (v300) {
                v304 = 0 - v303;
            } else {
                v304 = (uint64_t)((int64_t)v303 / (int64_t)(v287));
            }
            uint64_t v305 = v1 - 0x1e8;
            *(uint64_t*)v305 = v304;
            uint64_t v306 = v1 - 0x120;
            *(uint128_t*)v306 = unknown_xmm15_7922aa;
            *(uint128_t*)(v1 - 0x110) = unknown_xmm15_7922aa;
            *(uint128_t*)(v1 - 0x100) = unknown_xmm15_7922aa;
            *(uint128_t*)(v1 - 0xf0) = unknown_xmm15_7922aa;
            uint64_t v307 = v1 - 0x240;
            *(uint64_t*)v307 = 4;
            uint64_t v308 = v1 - 0x250;
            *(uint64_t*)v308 = 0;
            uint64_t v309 = v1 - 0x90;
            *(uint64_t*)v309 = v306;
            v310 = 0;
            while ((int64_t)v310 <= 3) {
                *(uint64_t*)v13 = v310;
                uint64_t v311 = v1 - 0x198;
                *(uint64_t*)v311 = (v304 - v301) * v310;
                uint64_t v312 = (uint64_t)(((__int128)(int64_t)0xaaaaaaaaaaaaaaab * (__int128)(int64_t)(*(uint64_t*)v311)) >> 64);
                uint64_t v313 = (uint64_t)((int64_t)(v312 + *(uint64_t*)v311) >> 1) - (uint64_t)((int64_t)*(uint64_t*)v311 >> 63) + v301;
                if ((int64_t)v159 > (int64_t)v313) v162 = v313;
                uint128_t v314 = __x86_float_bits64_integer_bits64_from_signed__xmm6(mxcsr=v5, xmm6=0, src=v162);
                uint128_t v315 = __x86_float_bits64_add__xmm6(mxcsr=v5, xmm6=v314, src=(uint64_t)v314);
                v316 = __x86_float_bits64_add__xmm6(mxcsr=v5, xmm6=v315, src=(uint64_t)v161);
                if (v162 >= v159) {
                    runtime_panicIndex(v162, v285, v159, v160, v159, v162, v163, v287, v290) /* arguments inferred */;
                    __no_fallthrough(); /* inferred after call */
                }
                v317 = *(uint64_t*)v308;
                v318 = v317 + 1;
                uint64_t v319 = *(uint64_t*)(v160 + v162 * 8);
                v320 = (uint128_t)v319;
                v321 = *(uint64_t*)v307;
                if (v321 < v318) {
                    uint64_t v322 = v1 - 0x298;
                    *(uint64_t*)v322 = v316;
                    uint64_t v323 = v1 - 0x178;
                    *(uint64_t*)v323 = v319;
                    uint64_t v324;
                    uint64_t v325 = runtime_growslice(0x7d82c0, *(uint64_t*)v309, v317, v321, v318, v321, v163, v287, v290, &rbx=v324, &rcx=v321) /* arguments inferred */;
                    v318 = v324 + 1;
                    v317 = *(uint64_t*)v308;
                    v285 = *(uint64_t*)v286;
                    v159 = *(uint64_t*)v25;
                    v160 = *(uint64_t*)v43;
                    v163 = *(uint64_t*)v30;
                    v287 = *(uint64_t*)v288;
                    v290 = *(uint64_t*)v299;
                    v301 = *(uint64_t*)v302;
                    v161 = (uint128_t)*(uint64_t*)v140;
                    v316 = (uint128_t)*(uint64_t*)v322;
                    v320 = (uint128_t)*(uint64_t*)v323;
                    *(uint64_t*)v309 = v325;
                }
                struct s_791a60_1 *v326 = (struct s_791a60_1 *)(*(uint64_t*)v309 + (v317 << 4));
                v326->field_0 = v316;
                v326->field_8 = v320;
                v310 = *(uint64_t*)v13 + 1;
                v304 = *(uint64_t*)v305;
                *(uint64_t*)v307 = v321;
                *(uint64_t*)v308 = v318;
                v162 = *(uint64_t*)v24;
            }
            uint32_t v327 = v290 - 0x4031e23d;
            uint32_t v328 = (v327 ^ (uint32_t)((int32_t)v327 >> 13)) * 0x4bf19f61;
            uint32_t v329 = v328 ^ (uint32_t)((int32_t)v328 >> 16);
            uint32_t v330 = (((uint64_t)v329 * 0xd1b71759) >> 0x2d) * 0x2710;
            main___canvas__inkStroke(*(uint64_t*)v28, *(uint64_t*)v309, *(uint64_t*)v308, *(uint64_t*)v307, 0x1a140d, 0x42bfce1dc3, v330, v329 - v330, v290) /* arguments inferred */;
            v289 = *(uint64_t*)v298;
            v147 = *(uint64_t*)v32;
            v285 = *(uint64_t*)v286;
            v159 = *(uint64_t*)v25;
            v160 = *(uint64_t*)v43;
            v162 = *(uint64_t*)v24;
            v163 = *(uint64_t*)v30;
            v287 = *(uint64_t*)v288;
            v157 = (uint128_t)*(uint64_t*)v23;
            v152 = (uint128_t)g_aa9f48;
            v158 = (uint128_t)*(uint64_t*)v27;
            v161 = (uint128_t)*(uint64_t*)v140;
            v283 = (uint128_t)g_aa9a40;
        }
        v289 = v289 + 1;
    }
    uint128_t v331 = (uint128_t)*(uint64_t*)v29;
    uint128_t v332 = __x86_float_bits64_multiply__xmm8(mxcsr=v5, xmm8=(uint128_t)g_aa9b70, src=(uint64_t)v331);
    uint64_t v333 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v5, src=(uint64_t)v332) + 0xe;
    uint64_t v334 = v1 - 0x228;
    *(uint64_t*)v334 = v333;
    uint64_t v335 = 0;
    while ((int64_t)v335 < (int64_t)v333) {
        uint128_t v336 = __x86_float_bits64_integer_bits64_from_signed__xmm9(mxcsr=v5, xmm9=0, src=v162 - 1);
        uint64_t v337 = v163 + v335;
        uint64_t v338 = v337 * 0x165667b1;
        uint32_t v339 = v338 + 0xf77f421;
        uint32_t v340 = (v339 ^ (uint32_t)((int32_t)v339 >> 13)) * 0x4bf19f61;
        uint32_t v341 = v340 ^ (uint32_t)((int32_t)v340 >> 16);
        uint128_t v342 = __x86_float_bits64_integer_bits64_from_signed__xmm10(mxcsr=v5, xmm10=0, src=(uint64_t)(v341 - (uint32_t)(((uint64_t)v341 * 0xd1b71759) >> 0x2d) * 0x2710));
        uint128_t v343 = __x86_float_bits64_divide__xmm10(mxcsr=v5, xmm10=v342, src=(uint64_t)v152);
        uint128_t v344 = __x86_float_bits64_multiply__xmm9(mxcsr=v5, xmm9=v336, src=(uint64_t)v343);
        uint64_t v345 = __x86_float_bits64_integer_bits64_to_signed_truncate__r13(mxcsr=v5, src=(uint64_t)v344);
        uint32_t v346 = v338 - 0x51345f23;
        uint32_t v347 = (v346 ^ (uint32_t)((int32_t)v346 >> 13)) * 0x4bf19f61;
        uint32_t v348 = v347 ^ (uint32_t)((int32_t)v347 >> 16);
        uint64_t v349 = v348 - (uint32_t)(((uint64_t)v348 * 0xd1b71759) >> 0x2d) * 0x2710;
        if (v345 + 1 >= v159) {
            runtime_panicIndex(v345 + 1, v349, v159, v160, v159, v162, v163, v337, v338) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v350 = v1 - 0x200;
        *(uint64_t*)v350 = v335;
        uint32_t v351 = v338 + 0x4e1f4d99;
        uint32_t v352 = (v351 ^ (uint32_t)((int32_t)v351 >> 13)) * 0x4bf19f61;
        uint32_t v353 = v352 ^ (uint32_t)((int32_t)v352 >> 16);
        uint32_t v354 = (((uint64_t)v353 * 0xd1b71759) >> 0x2d) * 0x2710;
        uint128_t v355 = __x86_float_bits64_integer_bits64_from_signed__xmm4(mxcsr=v5, xmm4=0, src=(uint64_t)(v353 - v354));
        uint128_t v356 = __x86_float_bits64_divide__xmm4(mxcsr=v5, xmm4=v355, src=(uint64_t)v152);
        flags_t v357 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm4=v356, src=(uint64_t)g_aa9638);
        if (__x86_cond_be(v357)) {
            main___canvas__inkDab(*(uint64_t*)v28, 0x3c5a3a, v337, v160, v159, v162, v163, v337, v354) /* arguments inferred */;
        } else {
            main___canvas__inkDab(*(uint64_t*)v28, 0x2a2014, v337, v160, v159, v162, v163, v337, v354) /* arguments inferred */;
        }
        v335 = *(uint64_t*)v350 + 1;
        v333 = *(uint64_t*)v334;
        v163 = *(uint64_t*)v30;
        v159 = *(uint64_t*)v25;
        v160 = *(uint64_t*)v43;
        v162 = *(uint64_t*)v24;
        v147 = *(uint64_t*)v32;
        v157 = (uint128_t)*(uint64_t*)v23;
        v152 = (uint128_t)g_aa9f48;
        v158 = (uint128_t)*(uint64_t*)v27;
        v331 = (uint128_t)*(uint64_t*)v29;
        v283 = (uint128_t)g_aa9a40;
    }
    uint128_t v358 = (uint128_t)g_aa9648;
    flags_t v359 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm6=v331, src=(uint64_t)v358);
    if (!__x86_cond_be(v359)) {
        uint32_t v360 = v147 - 0x6236dc09;
        uint32_t v361 = (v360 ^ (uint32_t)((int32_t)v360 >> 13)) * 0x4bf19f61;
        uint32_t v362 = v361 ^ (uint32_t)((int32_t)v361 >> 16);
        uint128_t v363 = __x86_float_bits64_integer_bits64_from_signed__xmm9(mxcsr=v5, xmm9=0, src=(uint64_t)(v362 - (uint32_t)(((uint64_t)v362 * 0xd1b71759) >> 0x2d) * 0x2710));
        uint128_t v364 = __x86_float_bits64_divide__xmm9(mxcsr=v5, xmm9=v363, src=(uint64_t)v152);
        uint128_t v365 = __x86_float_bits64_add__xmm9(mxcsr=v5, xmm9=v364, src=(uint64_t)v364);
        v366 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v5, src=(uint64_t)v365) + 1;
        uint64_t v367 = v1 - 0x238;
        *(uint64_t*)v367 = v366;
        v335 = 0;
        while ((int64_t)v335 < (int64_t)v366) {
            uint64_t v368 = (v163 + v335) * 0x165667b1;
            uint32_t v369 = v368 - 0x128d05ab;
            uint32_t v370 = (v369 ^ (uint32_t)((int32_t)v369 >> 13)) * 0x4bf19f61;
            uint32_t v371 = v370 ^ (uint32_t)((int32_t)v370 >> 16);
            uint128_t v372 = __x86_float_bits64_integer_bits64_from_signed__xmm9(mxcsr=v5, xmm9=0, src=(uint64_t)(v371 - (uint32_t)(((uint64_t)v371 * 0xd1b71759) >> 0x2d) * 0x2710));
            uint128_t v373 = __x86_float_bits64_divide__xmm9(mxcsr=v5, xmm9=v372, src=(uint64_t)v152);
            uint128_t v374 = __x86_float_bits64_multiply__xmm9(mxcsr=v5, xmm9=v373, src=(uint64_t)g_aa95c0);
            uint128_t v375 = __x86_float_bits64_add__xmm9(mxcsr=v5, xmm9=v374, src=(uint64_t)g_aa95d0);
            uint128_t v376 = __x86_float_bits64_integer_bits64_from_signed__xmm12(mxcsr=v5, xmm12=0, src=v162);
            uint128_t v377 = __x86_float_bits64_multiply__xmm9(mxcsr=v5, xmm9=v375, src=(uint64_t)v376);
            uint64_t v378 = __x86_float_bits64_integer_bits64_to_signed_truncate__r12(mxcsr=v5, src=(uint64_t)v377);
            if ((int64_t)v378 >= 2 && (int64_t)v378 < (int64_t)(v162 - 1)) {
                uint32_t v379 = v368 + 0x3d1cd0b3;
                uint32_t v380 = (v379 ^ (uint32_t)((int32_t)v379 >> 13)) * 0x4bf19f61;
                uint64_t v381 = (uint32_t)(((uint64_t)(v380 ^ (uint32_t)((int32_t)v380 >> 16)) * 0xd1b71759) >> 0x2d) * 0x2710;
                if (v378 >= v159) {
                    runtime_panicIndex(v378) /* arguments inferred */;
                    __no_fallthrough(); /* inferred after call */
                }
                uint64_t v382 = v1 - 0x208;
                *(uint64_t*)v382 = v335;
                uint64_t v383 = v163 + v163 * 4;
                main_treeClump(*(uint64_t*)v28, v335 + v383 + 1, v383, v160, v159, v162, v163, v381, 0x44ed72fa55) /* arguments inferred */;
                v335 = *(uint64_t*)v382;
                v366 = *(uint64_t*)v367;
                v159 = *(uint64_t*)v25;
                v160 = *(uint64_t*)v43;
                v162 = *(uint64_t*)v24;
                v163 = *(uint64_t*)v30;
                v157 = (uint128_t)*(uint64_t*)v23;
                v152 = (uint128_t)g_aa9f48;
                v158 = (uint128_t)*(uint64_t*)v27;
                v331 = (uint128_t)*(uint64_t*)v29;
                v283 = (uint128_t)g_aa9a40;
                v358 = (uint128_t)g_aa9648;
            }
            v335 = v335 + 1;
        }
    }
    flags_t v384 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm6=v331, src=(uint64_t)g_aa9798);
    if (__x86_cond_be(v384)) return v335;
    v335 = 0;
    while ((int64_t)v335 < 0xc) {
        uint64_t v385 = v1 - 0x280;
        *(uint64_t*)v385 = v335;
        uint64_t v386 = v1 - 0x140;
        *(uint128_t*)v386 = unknown_xmm15_7922aa;
        uint64_t v387 = v1 - 0x130;
        *(uint128_t*)v387 = unknown_xmm15_7922aa;
        uint64_t v388 = v163 * 0x27d4eb2f + v335 * 0x165667b1;
        uint32_t v389 = v388 + 0x2c1a53cd;
        uint32_t v390 = (v389 ^ (uint32_t)((int32_t)v389 >> 13)) * 0x4bf19f61;
        uint32_t v391 = v390 ^ (uint32_t)((int32_t)v390 >> 16);
        uint128_t v392 = __x86_float_bits64_integer_bits64_from_signed__xmm3(mxcsr=v5, xmm3=0, src=(uint64_t)(v391 - (uint32_t)(((uint64_t)v391 * 0xd1b71759) >> 0x2d) * 0x2710));
        uint128_t v393 = __x86_float_bits64_divide__xmm3(mxcsr=v5, xmm3=v392, src=(uint64_t)v152);
        uint128_t v394 = __x86_float_bits64_add__xmm3(mxcsr=v5, xmm3=v393, src=(uint64_t)v393);
        uint128_t v395 = __x86_float_bits64_subtract__xmm3(mxcsr=v5, xmm3=v394, src=(uint64_t)g_aa9838);
        uint128_t v396 = __x86_float_bits64_multiply__xmm3(mxcsr=v5, xmm3=v395, src=(uint64_t)g_aa97d8);
        uint128_t v397 = __x86_float_bits64_multiply__xmm3(mxcsr=v5, xmm3=v396, src=(uint64_t)v157);
        uint128_t v398 = __x86_float_bits64_add__xmm3(mxcsr=v5, xmm3=v397, src=(uint64_t)*(uint64_t*)v26);
        *(uint64_t*)v386 = v398;
        uint32_t v399 = v388 + 0x7bc42a2b;
        uint32_t v400 = (v399 ^ (uint32_t)((int32_t)v399 >> 13)) * 0x4bf19f61;
        uint32_t v401 = v400 ^ (uint32_t)((int32_t)v400 >> 16);
        uint128_t v402 = __x86_float_bits64_integer_bits64_from_signed__xmm10(mxcsr=v5, xmm10=0, src=(uint64_t)(v401 - (uint32_t)(((uint64_t)v401 * 0xd1b71759) >> 0x2d) * 0x2710));
        uint128_t v403 = __x86_float_bits64_divide__xmm10(mxcsr=v5, xmm10=v402, src=(uint64_t)v152);
        uint128_t v404 = __x86_float_bits64_multiply__xmm10(mxcsr=v5, xmm10=v403, src=(uint64_t)g_aa9a98);
        uint128_t v405 = __x86_float_bits64_subtract__xmm4(mxcsr=v5, xmm4=v158, src=(uint64_t)v404);
        *(uint64_t*)(v1 - 0x138) = v405;
        uint32_t v406 = v388 - 0x3491ff77;
        uint32_t v407 = (v406 ^ (uint32_t)((int32_t)v406 >> 13)) * 0x4bf19f61;
        uint32_t v408 = v407 ^ (uint32_t)((int32_t)v407 >> 16);
        uint128_t v409 = __x86_float_bits64_integer_bits64_from_signed__xmm10(mxcsr=v5, xmm10=0, src=(uint64_t)(v408 - (uint32_t)(((uint64_t)v408 * 0xd1b71759) >> 0x2d) * 0x2710));
        uint128_t v410 = __x86_float_bits64_divide__xmm10(mxcsr=v5, xmm10=v409, src=(uint64_t)v152);
        uint128_t v411 = __x86_float_bits64_subtract__xmm10(mxcsr=v5, xmm10=v410, src=(uint64_t)v358);
        uint128_t v412 = __x86_float_bits64_multiply__xmm10(mxcsr=v5, xmm10=v411, src=(uint64_t)v283);
        uint128_t v413 = __x86_float_bits64_add__xmm10(mxcsr=v5, xmm10=v412, src=(uint64_t)v398);
        *(uint64_t*)v387 = v413;
        uint128_t v414 = __x86_float_bits64_subtract__xmm4(mxcsr=v5, xmm4=v405, src=(uint64_t)g_aa9a80);
        uint32_t v415 = v388 + 0x1b17d6e7;
        uint32_t v416 = (v415 ^ (uint32_t)((int32_t)v415 >> 13)) * 0x4bf19f61;
        uint32_t v417 = v416 ^ (uint32_t)((int32_t)v416 >> 16);
        uint128_t v418 = __x86_float_bits64_integer_bits64_from_signed__xmm10(mxcsr=v5, xmm10=0, src=(uint64_t)(v417 - (uint32_t)(((uint64_t)v417 * 0xd1b71759) >> 0x2d) * 0x2710));
        uint128_t v419 = __x86_float_bits64_divide__xmm10(mxcsr=v5, xmm10=v418, src=(uint64_t)v152);
        uint128_t v420 = __x86_float_bits64_multiply__xmm10(mxcsr=v5, xmm10=v419, src=(uint64_t)g_aa9b28);
        uint128_t v421 = __x86_float_bits64_subtract__xmm4(mxcsr=v5, xmm4=v414, src=(uint64_t)v420);
        *(uint64_t*)(v1 - 0x128) = v421;
        main___canvas__inkStroke(*(uint64_t*)v28, v386, 2, 2, 0x33432d, 0x462c1a53cd, v163, 0x467bc42a2b, 0x46cb6e0089) /* arguments inferred */;
        v335 = *(uint64_t*)v385 + 1;
        v163 = *(uint64_t*)v30;
        v157 = (uint128_t)*(uint64_t*)v23;
        v152 = (uint128_t)g_aa9f48;
        v158 = (uint128_t)*(uint64_t*)v27;
        v283 = (uint128_t)g_aa9a40;
        v358 = (uint128_t)g_aa9648;
    }
    return v335;
}
