struct s_77f580_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
};
struct s_77f580_2 {
    uint8_t pad_0[0x20];
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};
struct s_77f580_3 {
    uint64_t field_0;
    uint64_t field_8;
    uint8_t pad_10[8];
    uint64_t field_18;
};
struct s_77f580_4 {
    uint8_t pad_0[0x10];
    uint64_t field_10;
    uint64_t field_18;
};
// assumes: go_internal_amd64 at 30 calls with inferred arguments
uint64_t main_decodeCover(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi) {
    extern uint8_t g_193afa6;
    extern uint32_t g_193bc50;
    extern uint64_t g_aa9648, g_aa9838, g_18e4428;
    uint64_t v10, v79, v80, v85, v89, v90;
    struct s_77f580_3 *v84;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rcx;
    uint64_t v6 = rbx;
    uint64_t v7 = rsi;
    uint64_t v8 = rdi;
    uint64_t v9 = mxcsr;
    while (true) {
        v10 = v1 - 0xa8;
        if (v10 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v6;
        *(uint64_t*)(v1 + 0x18) = v5;
        *(uint64_t*)(v1 + 0x20) = v8;
        *(uint64_t*)(v1 + 0x28) = v7;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_77fe20 + 8);
        v6 = *(uint64_t*)(unknown_rsp_77fe20 + 0x10);
        v5 = *(uint64_t*)(unknown_rsp_77fe20 + 0x18);
        v8 = *(uint64_t*)(unknown_rsp_77fe20 + 0x20);
        v7 = *(uint64_t*)(unknown_rsp_77fe20 + 0x28);
        v1 = unknown_rsp_77fe20;
        v2 = unknown_r14_77fe20;
        v3 = unknown_rbp_77fe20;
        v9 = unknown_mxcsr_77fe20;
    }
    uint64_t v11 = v1 - 0x128;
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v12 = v1 + 8;
    *(uint64_t*)v12 = v4;
    uint64_t v13 = v1 + 0x18;
    *(uint64_t*)v13 = v5;
    uint64_t v14 = v1 + 0x10;
    *(uint64_t*)v14 = v6;
    uint64_t v15 = v1 + 0x28;
    *(uint64_t*)v15 = v7;
    uint64_t v16 = v1 + 0x20;
    *(uint64_t*)v16 = v8;
    uint64_t v17 = (v8 * v7) << 2;
    uint64_t v18 = v1 - 0x70;
    *(uint64_t*)v18 = v17;
    uint64_t v21;
    uint64_t v20;
    uint64_t v23;
    uint64_t v22;
    uint64_t v19 = runtime_makeslice(&g_7c35c0, v17, v17, v17, v7, &rbx=v21, &rcx=v20, &rdi=v23, &rsi=v22) /* arguments inferred */;
    uint64_t v24 = v1 - 0x28;
    *(uint64_t*)v24 = v19;
    uint64_t *v25 = (uint64_t *)runtime_newobject(&g_7e46c0, /*?*/ v21, /*?*/ v20, /*?*/ v23, /*?*/ v22) /* arguments inferred */;
    *v25 = *(uint64_t*)v16;
    v25[1] = *(uint64_t*)v15;
    uint64_t v26 = *(uint64_t*)v18;
    v25[3] = v26;
    v25[4] = v26;
    if (g_193bc50 != 0) {
        v25 = (uint64_t *)runtime_gcWriteBarrierCX(v25) /* arguments inferred */;
    } else {
        v25[2] = *(uint64_t*)v24;
    }
    uint64_t v27 = v1 - 0x38;
    *(uint64_t*)v27 = (uint64_t)v25;
    main___canvas__buildPaper(v25) /* arguments inferred */;
    if ((int64_t)*(uint64_t*)v16 <= 0 || (int64_t)*(uint64_t*)v15 <= 0) return *(uint64_t*)v27;
    struct s_77f580_1 *v28 = (struct s_77f580_1 *)runtime_newobject(&g_7dc680) /* arguments inferred */;
    v28->field_8 = *(uint64_t*)v14;
    v28->field_10 = *(uint64_t*)v13;
    if (g_193bc50 != 0) {
        v28 = (struct s_77f580_1 *)runtime_gcWriteBarrierCX(v28) /* arguments inferred */;
    } else {
        v28->field_0 = *(uint64_t*)v12;
    }
    uint64_t v29 = v1 - 0x48;
    *(uint64_t*)v29 = (uint64_t)v28;
    v28->field_18 = 0;
    v28->field_20 = 0xffffffffffffffff;
    uint64_t v30 = runtime_newobject(&g_7f43e0) /* arguments inferred */;
    uint64_t v33;
    uint64_t v32;
    uint64_t v34;
    uint64_t v31 = image_jpeg___decoder__decode(v30, &g_aab540, *(uint64_t*)v29, 0, &rbx=v33, &rcx=v32, &rdi=v34) /* arguments inferred */;
    if (v32 != 0) {
        uint64_t v35 = v1 - 0x18;
        *(uint128_t*)v35 = unknown_xmm15_77f720;
        if (v32 != 0) v32 = *(uint64_t*)(v32 + 8);
        *(uint64_t*)v35 = v32;
        *(uint64_t*)(v1 - 0x10) = v34;
        if (g_193afa6 != 0) {
            uint64_t v36 = runtime_concatstring3(v1 - 0x68, &g_7fc0a2, 6, &g_810f52, 0x1c, &g_aaa5a0, 1) /* arguments inferred */;
            fmt_Fprintf(&g_aab880, g_18e4428, v36) /* arguments inferred */;
        }
        return *(uint64_t*)v27;
    }
    uint64_t v37 = v1 - 0x20;
    *(uint64_t*)v37 = v33;
    uint64_t v38 = v1 - 0x30;
    *(uint64_t*)v38 = v31;
    uint64_t v41;
    uint64_t v40;
    uint64_t v42;
    uint64_t v39 = ((uint64_t (*)())*(uint64_t*)(v31 + 0x20))(/* unknown arguments */&rbx=v41, &rcx=v40, &rdi=v42);
    *(uint64_t*)v18 = v39;
    uint64_t v43 = v1 - 0x78;
    *(uint64_t*)v43 = v41;
    uint64_t v44 = v40 - v39;
    uint64_t v45 = v1 - 0x90;
    *(uint64_t*)v45 = v44;
    bool v46 = (int64_t)v44 < 0;
    uint64_t v47 = v42 - v41;
    uint64_t v48 = v1 - 0x98;
    *(uint64_t*)v48 = v47;
    bool v49 = (int64_t)v47 < 0;
    uint64_t v50 = v49 ? v47 : 0;
    struct s_77f580_2 *v51 = (struct s_77f580_2 *)image_NewRGBA((v46 ? v44 : 0), v50, (v46 ? 0 : v44), (v49 ? 0 : v47), v50, 0) /* arguments inferred */;
    uint64_t v52 = v1 - 0x40;
    *(uint64_t*)v52 = (uint64_t)v51;
    uint64_t v53 = v51->field_20;
    uint64_t v54 = v51->field_28;
    uint64_t v55 = v51->field_30;
    uint64_t v56 = v51->field_38;
    *(uint64_t*)v11 = *(uint64_t*)v18;
    *(uint64_t*)(v1 - 0x120) = *(uint64_t*)v43;
    *(uint128_t*)(v1 - 0x118) = unknown_xmm15_77f7a1;
    *(uint128_t*)(v1 - 0x108) = unknown_xmm15_77f7a1;
    image_draw_DrawMask(&g_aac7d8, v51, v53, v54, v55, v56, *(uint64_t*)v38, *(uint64_t*)v37, 1) /* arguments inferred */;
    uint64_t v57 = *(uint64_t*)v16;
    uint128_t v58 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v9, xmm0=0, src=v57);
    uint64_t v59 = *(uint64_t*)v45;
    uint128_t v60 = __x86_float_bits64_integer_bits64_from_signed__xmm1(mxcsr=v9, xmm1=0, src=v59);
    uint128_t v61 = __x86_float_bits64_divide__xmm0(mxcsr=v9, xmm0=v58, src=(uint64_t)v60);
    uint64_t v62 = *(uint64_t*)v15;
    uint128_t v63 = __x86_float_bits64_integer_bits64_from_signed__xmm3(mxcsr=v9, xmm3=0, src=v62);
    uint64_t v64 = *(uint64_t*)v48;
    uint128_t v65 = __x86_float_bits64_integer_bits64_from_signed__xmm4(mxcsr=v9, xmm4=0, src=v64);
    uint128_t v66 = __x86_float_bits64_divide__xmm3(mxcsr=v9, xmm3=v63, src=(uint64_t)v65);
    flags_t v67 = __x86_float_bits64_compare_unordered__flags(mxcsr=v9, xmm3=v66, src=(uint64_t)v61);
    if (!__x86_cond_a(v67)) v66 = v61;
    uint128_t v68 = __x86_float_bits64_divide__xmm2(mxcsr=v9, xmm2=v58, src=(uint64_t)v66);
    uint128_t v69 = __x86_float_bits64_divide__xmm5(mxcsr=v9, xmm5=v63, src=(uint64_t)v66);
    uint128_t v70 = __x86_float_bits64_subtract__xmm1(mxcsr=v9, xmm1=v60, src=(uint64_t)v68);
    uint128_t v71 = (uint128_t)g_aa9648;
    uint128_t v72 = __x86_float_bits64_multiply__xmm1(mxcsr=v9, xmm1=v70, src=(uint64_t)v71);
    uint128_t v73 = __x86_float_bits64_subtract__xmm4(mxcsr=v9, xmm4=v65, src=(uint64_t)v69);
    uint128_t v74 = __x86_float_bits64_multiply__xmm4(mxcsr=v9, xmm4=v73, src=(uint64_t)v71);
    uint64_t v75 = 0;
    while ((int64_t)v62 > (int64_t)v75) {
        uint128_t v76 = __x86_float_bits64_integer_bits64_from_signed__xmm2(mxcsr=v9, xmm2=0, src=v75);
        uint128_t v77 = __x86_float_bits64_divide__xmm2(mxcsr=v9, xmm2=v76, src=(uint64_t)v66);
        uint128_t v78 = __x86_float_bits64_add__xmm2(mxcsr=v9, xmm2=v77, src=(uint64_t)v74);
        v79 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdi(mxcsr=v9, src=(uint64_t)v78);
        if ((int64_t)v79 < 0) v79 = 0;
        v80 = v64 - 2;
        if ((int64_t)v79 <= (int64_t)v80) v80 = v79;
        uint64_t v81 = v1 - 0x88;
        *(uint64_t*)v81 = v80;
        uint128_t v82 = __x86_float_bits64_integer_bits64_from_signed__xmm5(mxcsr=v9, xmm5=0, src=v80);
        uint128_t v83 = __x86_float_bits64_subtract__xmm2(mxcsr=v9, xmm2=v78, src=(uint64_t)v82);
        v84 = (struct s_77f580_3 *)*(uint64_t*)v52;
        v85 = 0;
        while ((int64_t)v57 > (int64_t)v85) {
            uint128_t v86 = __x86_float_bits64_integer_bits64_from_signed__xmm5(mxcsr=v9, xmm5=0, src=v85);
            uint128_t v87 = __x86_float_bits64_divide__xmm5(mxcsr=v9, xmm5=v86, src=(uint64_t)v66);
            uint128_t v88 = __x86_float_bits64_add__xmm5(mxcsr=v9, xmm5=v87, src=(uint64_t)v72);
            v89 = __x86_float_bits64_integer_bits64_to_signed_truncate__r10(mxcsr=v9, src=(uint64_t)v88);
            if ((int64_t)v89 < 0) v89 = 0;
            v90 = v59 - 2;
            if ((int64_t)v89 <= (int64_t)v90) v90 = v89;
            uint128_t v91 = __x86_float_bits64_integer_bits64_from_signed__xmm6(mxcsr=v9, xmm6=0, src=v90);
            uint128_t v92 = __x86_float_bits64_subtract__xmm5(mxcsr=v9, xmm5=v88, src=(uint64_t)v91);
            uint64_t v93 = v84->field_18;
            uint64_t v94 = v80 * v93;
            uint64_t v95 = v90 * 4;
            uint64_t v96 = v94 + v95;
            uint64_t v97 = v84->field_8;
            uint8_t *v98 = v84->field_0;
            if (v97 <= v96) {
                runtime_panicIndex(v96, v62, v97, v84, v98, v94, v85, v93, v90) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint8_t *v99 = (uint8_t *)((uint64_t)v98 + v96);
            uint64_t v100 = *v99;
            if (v97 <= v96 + 1) {
                runtime_panicIndex(v96 + 1, v100, v97, v96 + 1, v98, v94, v85, v93, v90) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint64_t v101 = v99[1];
            if (v97 <= v96 + 2) {
                runtime_panicIndex(v96 + 2, v100, v97, v101, v98, v94, v85, v93, v90) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint32_t v102 = v99[2];
            if (v97 <= v96 + 4) {
                runtime_panicIndex(v96 + 4, v100, v97, v101, v98, v94, v85, v93, v90) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint64_t v103 = v1 - 0x9c;
            *(uint32_t*)v103 = v102;
            uint64_t v104 = v1 - 0x80;
            *(uint64_t*)v104 = v85;
            uint8_t *v105 = v98 + (v96 + 4);
            uint64_t v106 = *v105;
            if (v97 <= v96 + 5) {
                runtime_panicIndex(v96 + 5, v100, v97, v101, v98, v94, v106, v93, v90) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint32_t v107 = v105[1];
            if (v97 <= v96 + 6) {
                runtime_panicIndex(v96 + 6, v100, v97, v101, v98, v96 + 6, v106, v93, v90) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint32_t v108 = v105[2];
            uint64_t v109 = (v80 + 1) * v93;
            uint64_t v110 = v109 + v95;
            if (v97 <= v110) {
                runtime_panicIndex(v110, v100, v97, v101, v98, v109, v106, v110, v90) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint64_t v111 = v1 - 0xa0;
            *(uint32_t*)v111 = v108;
            uint8_t *v112 = (uint8_t *)((uint64_t)v98 + v110);
            uint64_t v113 = *v112;
            if (v97 <= v110 + 1) {
                runtime_panicIndex(v110 + 1, v100, v97, v101, v98, v109, v106, v110, v90) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint64_t v114 = v1 - 0xa4;
            *(uint32_t*)v114 = v112[1];
            if (v97 <= v110 + 2) {
                runtime_panicIndex(v110 + 2, v100, v97, v101, v98, v109, v106, v110, v90) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint8_t v115 = v112[2];
            if (v97 <= v110 + 4) {
                runtime_panicIndex(v110 + 4, v100, v97, v101, v98, v109, v106, v115, v90) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            *(uint32_t*)v10 = v107;
            uint64_t v116 = v1 - 0xac;
            *(uint32_t*)v116 = v115;
            uint8_t *v117 = v98 + (v110 + 4);
            uint64_t v118 = *v117;
            if (v97 <= v110 + 5) {
                runtime_panicIndex(v110 + 5, v100, v97, v101, v98, v109, v106, v118, v90) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint64_t v119 = v117[1];
            if (v97 <= v110 + 6) {
                runtime_panicIndex(v110 + 6, v100, v97, v101, v98, v110 + 6, v106, v118, v90) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint128_t v120 = __x86_float_bits64_subtract__xmm6(mxcsr=v9, xmm6=(uint128_t)g_aa9838, src=(uint64_t)v92);
            uint128_t v121 = __x86_float_bits64_integer_bits32_from_signed__xmm7(mxcsr=v9, xmm7=0, src=(uint32_t)v100);
            uint128_t v122 = __x86_float_bits64_multiply__xmm7(mxcsr=v9, xmm7=v121, src=(uint64_t)v120);
            uint128_t v123 = __x86_float_bits64_integer_bits32_from_signed__xmm8(mxcsr=v9, xmm8=0, src=(uint32_t)v106);
            uint128_t v124 = __x86_float_bits64_multiply__xmm8(mxcsr=v9, xmm8=v123, src=(uint64_t)v92);
            uint128_t v125 = __x86_float_bits64_add__xmm8(mxcsr=v9, xmm8=v124, src=(uint64_t)v122);
            uint128_t v126 = __x86_float_bits64_subtract__xmm7(mxcsr=v9, xmm7=(uint128_t)g_aa9838, src=(uint64_t)v83);
            uint128_t v127 = __x86_float_bits64_multiply__xmm8(mxcsr=v9, xmm8=v125, src=(uint64_t)v126);
            uint128_t v128 = __x86_float_bits64_integer_bits32_from_signed__xmm9(mxcsr=v9, xmm9=0, src=(uint32_t)v113);
            uint128_t v129 = __x86_float_bits64_multiply__xmm9(mxcsr=v9, xmm9=v128, src=(uint64_t)v120);
            uint128_t v130 = __x86_float_bits64_integer_bits32_from_signed__xmm10(mxcsr=v9, xmm10=0, src=(uint32_t)v118);
            uint128_t v131 = __x86_float_bits64_multiply__xmm10(mxcsr=v9, xmm10=v130, src=(uint64_t)v92);
            uint128_t v132 = __x86_float_bits64_add__xmm10(mxcsr=v9, xmm10=v131, src=(uint64_t)v129);
            uint128_t v133 = __x86_float_bits64_multiply__xmm10(mxcsr=v9, xmm10=v132, src=(uint64_t)v83);
            uint128_t v134 = __x86_float_bits64_add__xmm10(mxcsr=v9, xmm10=v133, src=(uint64_t)v127);
            uint128_t v135 = __x86_float_bits64_integer_bits32_from_signed__xmm8(mxcsr=v9, xmm8=0, src=(uint32_t)v101);
            uint128_t v136 = __x86_float_bits64_multiply__xmm8(mxcsr=v9, xmm8=v135, src=(uint64_t)v120);
            uint128_t v137 = __x86_float_bits64_integer_bits32_from_signed__xmm9(mxcsr=v9, xmm9=0, src=(uint32_t)*(uint32_t*)v10);
            uint128_t v138 = __x86_float_bits64_multiply__xmm9(mxcsr=v9, xmm9=v137, src=(uint64_t)v92);
            uint128_t v139 = __x86_float_bits64_add__xmm9(mxcsr=v9, xmm9=v138, src=(uint64_t)v136);
            uint128_t v140 = __x86_float_bits64_multiply__xmm9(mxcsr=v9, xmm9=v139, src=(uint64_t)v126);
            uint128_t v141 = __x86_float_bits64_integer_bits32_from_signed__xmm8(mxcsr=v9, xmm8=0, src=(uint32_t)*(uint32_t*)v114);
            uint128_t v142 = __x86_float_bits64_multiply__xmm8(mxcsr=v9, xmm8=v141, src=(uint64_t)v120);
            uint128_t v143 = __x86_float_bits64_integer_bits32_from_signed__xmm11(mxcsr=v9, xmm11=0, src=(uint32_t)v119);
            uint128_t v144 = __x86_float_bits64_multiply__xmm11(mxcsr=v9, xmm11=v143, src=(uint64_t)v92);
            uint128_t v145 = __x86_float_bits64_add__xmm11(mxcsr=v9, xmm11=v144, src=(uint64_t)v142);
            uint128_t v146 = __x86_float_bits64_multiply__xmm11(mxcsr=v9, xmm11=v145, src=(uint64_t)v83);
            uint128_t v147 = __x86_float_bits64_add__xmm11(mxcsr=v9, xmm11=v146, src=(uint64_t)v140);
            uint128_t v148 = __x86_float_bits64_integer_bits32_from_signed__xmm8(mxcsr=v9, xmm8=0, src=(uint32_t)*(uint32_t*)v103);
            uint128_t v149 = __x86_float_bits64_multiply__xmm8(mxcsr=v9, xmm8=v148, src=(uint64_t)v120);
            uint128_t v150 = __x86_float_bits64_integer_bits32_from_signed__xmm9(mxcsr=v9, xmm9=0, src=(uint32_t)*(uint32_t*)v111);
            uint128_t v151 = __x86_float_bits64_multiply__xmm9(mxcsr=v9, xmm9=v150, src=(uint64_t)v92);
            uint128_t v152 = __x86_float_bits64_add__xmm8(mxcsr=v9, xmm8=v149, src=(uint64_t)v151);
            uint128_t v153 = __x86_float_bits64_multiply__xmm7(mxcsr=v9, xmm7=v126, src=(uint64_t)v152);
            uint128_t v154 = __x86_float_bits64_integer_bits32_from_signed__xmm8(mxcsr=v9, xmm8=0, src=(uint32_t)*(uint32_t*)v116);
            uint128_t v155 = __x86_float_bits64_multiply__xmm6(mxcsr=v9, xmm6=v120, src=(uint64_t)v154);
            uint128_t v156 = __x86_float_bits64_integer_bits32_from_signed__xmm8(mxcsr=v9, xmm8=0, src=(uint32_t)v117[2]);
            uint128_t v157 = __x86_float_bits64_multiply__xmm8(mxcsr=v9, xmm8=v156, src=(uint64_t)v92);
            uint128_t v158 = __x86_float_bits64_add__xmm6(mxcsr=v9, xmm6=v155, src=(uint64_t)v157);
            uint128_t v159 = __x86_float_bits64_multiply__xmm6(mxcsr=v9, xmm6=v158, src=(uint64_t)v83);
            uint128_t v160 = __x86_float_bits64_add__xmm6(mxcsr=v9, xmm6=v159, src=(uint64_t)v153);
            uint64_t v161 = *(uint64_t*)v104;
            uint64_t v162 = v161 + v57 * v75;
            struct s_77f580_4 *v163 = (struct s_77f580_4 *)*(uint64_t*)v27;
            uint64_t v164 = v163->field_10;
            if (v163->field_18 <= (v162 << 2)) {
                runtime_panicIndex(v162 << 2, v161, v163->field_18, v162, v162 << 2, v163, v164, v118, v90) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint64_t v165 = v162 * 4;
            uint128_t v166 = __x86_float_bits64_add__xmm6(mxcsr=v9, xmm6=v160, src=(uint64_t)v71);
            *(uint8_t*)(v164 + v165) = __x86_float_bits64_integer_bits32_to_signed_truncate__r10(mxcsr=v9, src=(uint64_t)v166);
            uint64_t v167 = (v162 << 2) + 1;
            if (v163->field_18 <= v167) {
                runtime_panicIndex(v167, v161, v163->field_18, v162, v162 << 2, v163, v163->field_10, v167, v90) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint128_t v168 = __x86_float_bits64_add__xmm11(mxcsr=v9, xmm11=v147, src=(uint64_t)v71);
            uint8_t v169 = __x86_float_bits64_integer_bits32_to_signed_truncate__r10(mxcsr=v9, src=(uint64_t)v168);
            *(uint8_t*)(v163->field_10 + v165 + 1) = v169;
            uint64_t v170 = (v162 << 2) + 2;
            if (v163->field_18 <= v170) {
                runtime_panicIndex(v170, v161, v163->field_18, v162, v162 << 2, v163, v163->field_10, v170, v90) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint128_t v171 = __x86_float_bits64_add__xmm10(mxcsr=v9, xmm10=v134, src=(uint64_t)v71);
            uint64_t v172 = __x86_float_bits64_integer_bits32_to_signed_truncate__r10(mxcsr=v9, src=(uint64_t)v171);
            *(uint8_t*)(v163->field_10 + v165 + 2) = v172;
            uint64_t v173 = (v162 << 2) + 3;
            if (v163->field_18 <= v173) {
                runtime_panicIndex(v173, v161, v163->field_18, v162, v173, v163, v163->field_10, v172, v90) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            *(uint8_t*)(v163->field_10 + v165 + 3) = 0xff;
            v85 = v161 + 1;
            v59 = *(uint64_t*)v45;
            v80 = *(uint64_t*)v81;
            v84 = (struct s_77f580_3 *)*(uint64_t*)v52;
            v62 = *(uint64_t*)v15;
            v64 = *(uint64_t*)v48;
        }
        v75 = v75 + 1;
    }
    return *(uint64_t*)v27;
}
