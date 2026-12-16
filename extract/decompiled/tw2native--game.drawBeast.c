struct s_7891a0_1 {
    uint32_t field_0;
    uint8_t pad_4[0x64];
    uint8_t field_68;
};
struct s_7891a0_2 {
    uint8_t pad_0[0x30];
    uint64_t field_30;
    uint64_t field_38;
    uint8_t pad_40[0x28];
    uint8_t field_68;
};
struct s_7891a0_3 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_7891a0_4 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
// assumes: go_internal_amd64 at 30 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main___game__drawBeast(uint64_t rax, uint64_t rbx, uint64_t *rcx, uint64_t rdi, uint64_t rsi, uint64_t r8, uint64_t r9) {
    extern uint32_t g_193bc50;
    extern uint64_t g_aa98a8, g_aa95d8, g_aaa208, g_aa97f8, g_aa9510, g_aa98b0, g_aa95d0, g_aa95a8, g_aa9948, g_aa9648, g_aa98e8, g_aa9838, g_18e3cf8, g_aa9b60;
    uint64_t v14, v35, v42, v44, v45, v46, v47, v48, v61, v62, v71, v75, v82, v95, v96, v97, v142, v143, v148;
    uint128_t v32, v67, v70, v87, v90, v132;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = r8;
    uint64_t *v5 = rcx;
    uint128_t v6 = xmm1;
    uint64_t v7 = r9;
    uint64_t v8 = rdi;
    uint64_t v9 = rsi;
    uint128_t v10 = xmm0;
    uint64_t v11 = rbx;
    uint64_t v12 = rax;
    uint64_t v13 = mxcsr;
    while (true) {
        v14 = v1 - 0x1c0;
        if (v14 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v12;
        *(uint64_t*)(v1 + 0x10) = v11;
        *(uint64_t*)(v1 + 0x18) = (uint64_t)v5;
        *(uint64_t*)(v1 + 0x20) = v10;
        *(uint64_t*)(v1 + 0x28) = v6;
        *(uint64_t*)(v1 + 0x30) = v8;
        *(uint64_t*)(v1 + 0x38) = v9;
        *(uint64_t*)(v1 + 0x40) = v4;
        *(uint64_t*)(v1 + 0x48) = v7;
        runtime_morestack_noctxt(/* unknown arguments */);
        v12 = *(uint64_t*)(unknown_rsp_789c60 + 8);
        v11 = *(uint64_t*)(unknown_rsp_789c60 + 0x10);
        v5 = *(uint64_t **)(unknown_rsp_789c60 + 0x18);
        v10 = (uint128_t)*(uint64_t*)(unknown_rsp_789c60 + 0x20);
        v6 = (uint128_t)*(uint64_t*)(unknown_rsp_789c60 + 0x28);
        v8 = *(uint64_t*)(unknown_rsp_789c60 + 0x30);
        v9 = *(uint64_t*)(unknown_rsp_789c60 + 0x38);
        v4 = *(uint64_t*)(unknown_rsp_789c60 + 0x40);
        v7 = *(uint64_t*)(unknown_rsp_789c60 + 0x48);
        v1 = unknown_rsp_789c60;
        v2 = unknown_r14_789c60;
        v3 = unknown_rbp_789c60;
        v13 = unknown_mxcsr_789c60;
    }
    uint64_t v15 = v1 - 8;
    *(uint64_t*)v15 = v3;
    *(uint64_t*)(v1 + 0x40) = v4;
    uint64_t v16 = v1 + 0x18;
    *(uint64_t*)v16 = (uint64_t)v5;
    uint64_t v17 = v1 + 0x28;
    *(uint64_t*)v17 = v6;
    uint64_t v18 = v1 + 0x48;
    *(uint64_t*)v18 = v7;
    uint64_t v19 = v1 - 0x170;
    *(uint64_t*)v19 = v8;
    uint64_t v20 = v1 - 0x78;
    *(uint64_t*)v20 = v4;
    uint64_t v21 = v1 - 0x178;
    *(uint64_t*)v21 = v9;
    uint64_t v22 = v1 + 0x20;
    *(uint64_t*)v22 = v10;
    uint64_t v23 = v1 - 0x80;
    *(uint64_t*)v23 = v11;
    uint64_t v24 = v5[0xc];
    uint32_t v25;
    uint32_t v26 = main_beastLook(v5[0xa], v5[0xb], v24, v8, v9, v4, v7, v24, &rbx=v25) /* arguments inferred */;
    uint128_t v27 = __result_xmm0();
    uint64_t v28 = v1 - 0x200;
    *(uint32_t*)v28 = v26;
    uint64_t v29 = v1 - 0x1fc;
    *(uint32_t*)v29 = v25;
    uint64_t v30 = v1 - 0x1b8;
    *(uint64_t*)v30 = v27;
    struct s_7891a0_1 *v31 = (struct s_7891a0_1 *)*(uint64_t*)v16;
    if (v31->field_68 == 0) {
        v32 = 0;
    } else {
        uint64_t v33 = v1 - 0x70;
        *(uint64_t*)v33 = *(uint64_t*)v19;
        *(uint64_t*)(v1 - 0x68) = *(uint64_t*)v21;
        *(uint64_t*)(v1 - 0x60) = *(uint64_t*)v20;
        uint64_t v34 = *(uint64_t*)v33;
        v35 = (!((v34 >> 63) & 1)) ? *(uint64_t*)v21 : ((v34 << 1) >> 0x1f) + 0xdd7b17f80;
        uint64_t v36 = (uint64_t)((uint64_t)0x431bde82d7b634db * (uint64_t)((uint64_t)(int32_t)((uint32_t)v34 & 0x3fffffff)));
        math_sin(v36, v35 * 0x3e8, v31->field_0) /* arguments inferred */;
        uint128_t v37 = __result_xmm0();
        v32 = __x86_float_bits64_multiply__xmm1(mxcsr=v13, xmm1=(uint128_t)g_aa98a8, src=(uint64_t)v37);
    }
    uint128_t v38 = __x86_float_bits64_add__xmm1(mxcsr=v13, xmm1=v32, src=(uint64_t)*(uint64_t*)v17);
    uint64_t v39 = v1 - 0x180;
    *(uint64_t*)v39 = v38;
    main___canvas__ellipse(*(uint64_t*)v23, 0x3a403c, 0x37) /* arguments inferred */;
    main___canvas__ellipse(*(uint64_t*)v23, (uint64_t)(*(uint8_t*)(*(uint64_t*)v16 + 0x68) != 0 ? *(uint32_t*)v28 : 0x8a8d84), 0xffffffeb) /* arguments inferred */;
    uint64_t v40 = main___canvas__ellipse(*(uint64_t*)v23, *(uint32_t*)v29, 0xffffffd2) /* arguments inferred */;
    uint64_t *v41 = *(uint64_t **)v16;
    if (*(uint8_t*)(v41 + 0xd /* 0x68 bytes */) != 0) {
        v42 = v1 - 0x118;
        uint64_t v43 = v1 - 0x250;
        *(uint64_t*)v43 = v15;
        sub_462ae2(v40) /* arguments inferred */;
        v15 = *(uint64_t*)v43;
        v44 = 0;
        v45 = 8;
        v46 = 0;
        while (true) {
            v47 = v1 - 0x1d0;
            *(uint64_t*)v47 = v44;
            v48 = v1 - 0x90;
            *(uint64_t*)v48 = v42;
            if ((int64_t)v46 >= 5) break;
            uint64_t v49 = v1 - 0x1b0;
            *(uint64_t*)v49 = v46;
            uint64_t v50 = v1 - 0x1c8;
            *(uint64_t*)v50 = v45;
            uint128_t v51 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v13, xmm0=0, src=v46);
            uint128_t v52 = __x86_float_bits64_multiply__xmm0(mxcsr=v13, xmm0=v51, src=(uint64_t)g_aa95d8);
            uint128_t v53 = __x86_float_bits64_add__xmm0(mxcsr=v13, xmm0=v52, src=(uint64_t)g_aaa208);
            uint64_t v54 = v1 - 0x1a8;
            *(uint64_t*)v54 = v53;
            uint64_t v56;
            uint64_t v55;
            uint64_t v57 = math_cos(v46, v42, v44, &rbx=v56, &rcx=v55) /* arguments inferred */;
            uint128_t v58 = __result_xmm0();
            uint64_t v59 = v1 - 0x1e8;
            *(uint64_t*)v59 = v58;
            math_sin(v57, /*?*/ v56, /*?*/ v55) /* arguments inferred */;
            uint128_t v60 = __result_xmm0();
            v61 = *(uint64_t*)v47;
            v62 = v61 + 1;
            uint128_t v63 = (uint128_t)*(uint64_t*)v30;
            uint128_t v64 = __x86_float_bits64_multiply__xmm1(mxcsr=v13, xmm1=(uint128_t)*(uint64_t*)v59, src=(uint64_t)v63);
            uint128_t v65 = (uint128_t)g_aa97f8;
            uint128_t v66 = __x86_float_bits64_multiply__xmm1(mxcsr=v13, xmm1=v64, src=(uint64_t)v65);
            v67 = __x86_float_bits64_add__xmm1(mxcsr=v13, xmm1=v66, src=(uint64_t)*(uint64_t*)v22);
            uint128_t v68 = __x86_float_bits64_multiply__xmm0(mxcsr=v13, xmm0=v60, src=(uint64_t)v63);
            uint128_t v69 = __x86_float_bits64_multiply__xmm0(mxcsr=v13, xmm0=v68, src=(uint64_t)v65);
            v70 = __x86_float_bits64_add__xmm0(mxcsr=v13, xmm0=v69, src=(uint64_t)*(uint64_t*)v39);
            v71 = *(uint64_t*)v50;
            if (v71 < v62) {
                uint64_t v72 = v1 - 0x198;
                *(uint64_t*)v72 = v67;
                uint64_t v73 = v1 - 0x1a0;
                *(uint64_t*)v73 = v70;
                uint64_t v74;
                v75 = runtime_growslice(&g_7d82c0, *(uint64_t*)v48, v61, v71, v62, &rbx=v74, &rcx=v71) /* arguments inferred */;
                v62 = v74 + 1;
                v70 = (uint128_t)*(uint64_t*)v73;
                v67 = (uint128_t)*(uint64_t*)v72;
                v61 = *(uint64_t*)v47;
            } else {
                v75 = *(uint64_t*)v48;
            }
            *(uint64_t*)v48 = v75;
            *(uint64_t*)v47 = v62;
            *(uint64_t*)v50 = v71;
            uint64_t v76 = v75 + (v61 << 4);
            *(uint64_t*)v76 = v67;
            *(uint64_t*)(v76 + 8) = v70;
            uint128_t v77 = __x86_float_bits64_add__xmm1(mxcsr=v13, xmm1=(uint128_t)*(uint64_t*)v54, src=(uint64_t)g_aa9510);
            *(uint64_t*)(v1 - 0x1e0) = v77;
            uint64_t v78 = math_cos(v75) /* arguments inferred */;
            uint128_t v79 = __result_xmm0();
            uint64_t v80 = v1 - 0x1f0;
            *(uint64_t*)v80 = v79;
            math_sin(v78) /* arguments inferred */;
            uint128_t v81 = __result_xmm0();
            v82 = *(uint64_t*)v47;
            v44 = v82 + 1;
            uint128_t v83 = (uint128_t)*(uint64_t*)v30;
            uint128_t v84 = __x86_float_bits64_multiply__xmm1(mxcsr=v13, xmm1=(uint128_t)*(uint64_t*)v80, src=(uint64_t)v83);
            uint128_t v85 = (uint128_t)g_aa98b0;
            uint128_t v86 = __x86_float_bits64_multiply__xmm1(mxcsr=v13, xmm1=v84, src=(uint64_t)v85);
            v87 = __x86_float_bits64_add__xmm1(mxcsr=v13, xmm1=v86, src=(uint64_t)*(uint64_t*)v22);
            uint128_t v88 = __x86_float_bits64_multiply__xmm0(mxcsr=v13, xmm0=v81, src=(uint64_t)v83);
            uint128_t v89 = __x86_float_bits64_multiply__xmm0(mxcsr=v13, xmm0=v88, src=(uint64_t)v85);
            v90 = __x86_float_bits64_add__xmm0(mxcsr=v13, xmm0=v89, src=(uint64_t)*(uint64_t*)v39);
            v45 = *(uint64_t*)v50;
            if (v45 < v44) {
                uint64_t v91 = v1 - 0x198;
                *(uint64_t*)v91 = v87;
                uint64_t v92 = v1 - 0x1a0;
                *(uint64_t*)v92 = v90;
                uint64_t v93;
                v42 = runtime_growslice(&g_7d82c0, *(uint64_t*)v48, v82, v45, v44, &rbx=v93, &rcx=v45) /* arguments inferred */;
                v44 = v93 + 1;
                v90 = (uint128_t)*(uint64_t*)v92;
                v87 = (uint128_t)*(uint64_t*)v91;
                v82 = *(uint64_t*)v47;
            } else {
                v42 = *(uint64_t*)v48;
            }
            uint64_t v94 = v42 + (v82 << 4);
            *(uint64_t*)v94 = v87;
            *(uint64_t*)(v94 + 8) = v90;
            v46 = *(uint64_t*)v49 + 1;
        }
        v95 = *(uint64_t*)v23;
        v96 = *(uint32_t*)v29;
        v97 = 0;
        while (true) {
            uint64_t v98 = v97 + 2;
            if ((int64_t)v44 <= (int64_t)v98) break;
            uint64_t v99 = v1 - 0x148;
            *(uint128_t*)v99 = unknown_xmm15_78946a;
            uint64_t v100 = v1 - 0x138;
            *(uint128_t*)v100 = unknown_xmm15_78946a;
            uint64_t v101 = v1 - 0x128;
            *(uint128_t*)v101 = unknown_xmm15_78946a;
            if (v44 <= v97) {
                runtime_panicIndex(v97, v42, v44, v97, v96) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint64_t v102 = v97 << 4;
            uint64_t *v103 = (uint64_t *)(v42 + v102);
            uint64_t v104 = v103[1];
            *(uint64_t*)v99 = *v103;
            *(uint64_t*)(v1 - 0x140) = v104;
            uint64_t v105 = v97 + 1;
            if (v44 <= v105) {
                runtime_panicIndex(v105, v42, v44, v102, v96) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint64_t v106 = v42 + (v105 << 4);
            uint64_t v107 = *(uint64_t*)(v106 + 8);
            *(uint64_t*)v100 = *(uint64_t*)v106;
            *(uint64_t*)(v1 - 0x130) = v107;
            if (v44 <= v98) {
                runtime_panicIndex(v98, v42, v44, v102, v96) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint64_t v108 = v1 - 0x188;
            *(uint64_t*)v108 = v98;
            uint64_t v109 = v42 + (v98 << 4);
            uint64_t v110 = *(uint64_t*)(v109 + 8);
            *(uint64_t*)v101 = *(uint64_t*)v109;
            *(uint64_t*)(v1 - 0x120) = v110;
            main___canvas__poly(v95, v99, 3, 3, v96, 0xffffffbe, v98 << 4, v105 << 4) /* arguments inferred */;
            v95 = *(uint64_t*)v23;
            v96 = *(uint32_t*)v29;
            v44 = *(uint64_t*)v47;
            v97 = *(uint64_t*)v108;
            v42 = *(uint64_t*)v48;
        }
        uint128_t v111 = (uint128_t)*(uint64_t*)v30;
        uint128_t v112 = __x86_float_bits64_multiply__xmm3(mxcsr=v13, xmm3=(uint128_t)g_aa95d0, src=(uint64_t)v111);
        *(uint64_t*)(v1 - 0x198) = v112;
        uint128_t v113 = __x86_float_bits64_multiply__xmm6(mxcsr=v13, xmm6=(uint128_t)g_aa95a8, src=(uint64_t)v111);
        uint128_t v114 = __x86_float_bits64_subtract__xmm1(mxcsr=v13, xmm1=(uint128_t)*(uint64_t*)v39, src=(uint64_t)v113);
        *(uint64_t*)(v1 - 0x1a0) = v114;
        uint64_t v115;
        uint64_t v116;
        main___canvas__disc(v95, 0xb8452a, 0xffffffeb, v97, v96, &rdi=v115, &rsi=v116) /* arguments inferred */;
        main___canvas__disc(*(uint64_t*)v23, 0xb8452a, 0xffffffeb, /*?*/ v115, /*?*/ v116) /* arguments inferred */;
        v41 = *(uint64_t **)v16;
    }
    if ((int64_t)v41[7] > 0) {
        uint128_t v117 = (uint128_t)*(uint64_t*)v30;
        uint128_t v118 = __x86_float_bits64_multiply__xmm0(mxcsr=v13, xmm0=(uint128_t)g_aa9948, src=(uint64_t)v117);
        uint64_t v119 = v1 - 0x1d8;
        *(uint64_t*)v119 = v118;
        uint128_t v120 = __x86_float_bits64_multiply__xmm2(mxcsr=v13, xmm2=(uint128_t)g_aa9648, src=(uint64_t)v118);
        uint128_t v121 = __x86_float_bits64_subtract__xmm3(mxcsr=v13, xmm3=(uint128_t)*(uint64_t*)v22, src=(uint64_t)v120);
        uint128_t v122 = __x86_float_bits64_multiply__xmm2(mxcsr=v13, xmm2=(uint128_t)g_aa98e8, src=(uint64_t)v117);
        uint128_t v123 = __x86_float_bits64_subtract__xmm5(mxcsr=v13, xmm5=(uint128_t)*(uint64_t*)v39, src=(uint64_t)v122);
        uint64_t v124 = __x86_float_bits64_integer_bits64_to_signed_truncate__rbx(mxcsr=v13, src=(uint64_t)v121);
        uint64_t v125 = v1 - 0x188;
        *(uint64_t*)v125 = v124;
        uint64_t v126 = __x86_float_bits64_integer_bits64_to_signed_truncate__rcx(mxcsr=v13, src=(uint64_t)v123);
        uint64_t v127 = v1 - 0x190;
        *(uint64_t*)v127 = v126;
        uint64_t v128 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdi(mxcsr=v13, src=(uint64_t)v118);
        main___canvas__rect(*(uint64_t*)v23, v124, v126, v128, 4, 0x6a6f66, 0x46) /* arguments inferred */;
        struct s_7891a0_2 *v129 = (struct s_7891a0_2 *)*(uint64_t*)v16;
        uint128_t v130 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v13, xmm0=0, src=v129->field_30);
        uint128_t v131 = __x86_float_bits64_integer_bits64_from_signed__xmm1(mxcsr=v13, xmm1=0, src=v129->field_38);
        v132 = __x86_float_bits64_divide__xmm0(mxcsr=v13, xmm0=v130, src=(uint64_t)v131);
        flags_t v133 = __x86_float_bits64_compare_unordered__flags(mxcsr=v13, xmm1=0, src=(uint64_t)v132);
        if (__x86_cond_be(v133)) {
            flags_t v134 = __x86_float_bits64_compare_unordered__flags(mxcsr=v13, xmm0=v132, src=(uint64_t)g_aa9838);
            if (!__x86_cond_be(v134)) v132 = (uint128_t)g_aa9838;
        } else {
            v132 = 0;
        }
        uint128_t v135 = __x86_float_bits64_multiply__xmm0(mxcsr=v13, xmm0=v132, src=(uint64_t)*(uint64_t*)v119);
        uint64_t v136 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdi(mxcsr=v13, src=(uint64_t)v135);
        main___canvas__rect(*(uint64_t*)v23, *(uint64_t*)v125, *(uint64_t*)v127, v136, 4, (uint64_t)(uint32_t)(v129->field_68 != 0 ? 0xb8452a : 0x8a8d84), 0xffffffeb, 0xb8452a) /* arguments inferred */;
        v41 = *(uint64_t **)v16;
    }
    uint64_t v137 = v41[0xb];
    uint64_t v138 = v41[0xa];
    if (v137 != 0) {
        *(uint64_t*)v14 = v137;
        uint64_t v139 = v1 - 0x88;
        *(uint64_t*)v139 = v138;
        uint8_t v140;
        struct s_7891a0_3 *v141 = (struct s_7891a0_3 *)runtime_mapaccess2_faststr(&g_7cd900, g_18e3cf8, v138, v137, &rbx=v140) /* arguments inferred */;
        v142 = v141->field_0;
        v143 = v141->field_8;
        if (v140 == 0) {
            v41 = *(uint64_t **)v16;
            v143 = *(uint64_t*)v14;
            v142 = *(uint64_t*)v139;
        } else {
            v41 = *(uint64_t **)v16;
        }
    } else {
        v143 = 6;
        v142 = (uint64_t)&g_7fc672;
    }
    uint64_t v144 = v41[0xc];
    if ((int64_t)v144 > 0) {
        uint64_t v145 = v1 - 0x1f8;
        *(uint64_t*)v145 = v143;
        uint64_t v146 = v1 - 0x98;
        *(uint64_t*)v146 = v142;
        uint64_t v147 = strconv_FormatInt(v144, 0xa) /* arguments inferred */;
        v148 = runtime_concatstring3(v1 - 0x168, &g_7fc768, 6, v147) /* arguments inferred */;
        v143 = *(uint64_t*)v145;
        v142 = *(uint64_t*)v146;
    } else {
        v148 = 0;
    }
    uint64_t v149 = v1 - 0x58;
    uint64_t v150 = v1 - 0x250;
    *(uint64_t*)v150 = v15;
    uint64_t v151 = sub_462e5a(v142) /* arguments inferred */;
    uint64_t v152 = *(uint64_t*)v150;
    uint64_t v153;
    uint64_t v154 = runtime_concatstring2(0, v151, v143, v148, &rbx=v153) /* arguments inferred */;
    *(uint64_t*)v149 = v154;
    *(uint64_t*)(v1 - 0x50) = v153;
    *(uint64_t*)(v1 - 0x48) = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v13, src=(uint64_t)*(uint64_t*)v22);
    uint128_t v155 = __x86_float_bits64_multiply__xmm0(mxcsr=v13, xmm0=(uint128_t)g_aa98e8, src=(uint64_t)*(uint64_t*)v30);
    uint128_t v156 = __x86_float_bits64_subtract__xmm1(mxcsr=v13, xmm1=(uint128_t)*(uint64_t*)v39, src=(uint64_t)v155);
    uint128_t v157 = __x86_float_bits64_subtract__xmm1(mxcsr=v13, xmm1=v156, src=(uint64_t)g_aa9b60);
    *(uint64_t*)(v1 - 0x40) = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v13, src=(uint64_t)v157);
    struct s_7891a0_4 *v158 = (struct s_7891a0_4 *)*(uint64_t*)v18;
    uint64_t v159 = v158->field_8;
    uint64_t v160 = v158->field_0;
    uint64_t v161 = v158->field_10;
    uint64_t v162 = v159 + 1;
    if (v161 < v162) {
        uint64_t v163;
        v160 = runtime_growslice(&g_7ef1e0, v160, v159, v161, v162, &rbx=v159, &rcx=v163) /* arguments inferred */;
        v158 = (struct s_7891a0_4 *)*(uint64_t*)v18;
        v158->field_10 = v163;
        if (g_193bc50 != 0) {
            runtime_gcWriteBarrier(v160) /* arguments inferred */;
        } else {
            v158->field_0 = v160;
        }
        v154 = v160;
    }
    v158->field_8 = v159 + 1;
    uint64_t v164 = v160 + ((v159 + v159 * 4) << 4);
    if (g_193bc50 != 0) {
        runtime_typedmemmove(&g_7ef1e0, v164, v149, v164) /* arguments inferred */;
    } else {
        *(uint64_t*)v150 = v152;
        sub_462e5a(v154, v160) /* arguments inferred */;
    }
}
