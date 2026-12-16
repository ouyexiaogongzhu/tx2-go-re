struct s_78c880_1 {
    uint8_t pad_0[0x10];
    uint64_t field_10;
    uint64_t field_18;
};
struct s_78c880_2 {
    uint8_t field_0;
    uint8_t field_1;
    uint8_t field_2;
};
// assumes: go_internal_amd64 at 26 calls with inferred arguments
uint64_t main___scrollBG__buildFront(uint64_t rax, uint64_t rbx) {
    extern uint32_t g_193bc50;
    extern uint64_t g_aa9758, g_aa94d0, g_aa96b8, g_aa95a0, g_aa9d08, g_aa93a8;
    uint32_t v81, v113;
    uint64_t v7, v28, v29, v69, v70, v71, v77, v78, v83, v91, v94, v96, v98, v105, v108, v115, v118, v123, v143, v145;
    int64_t v93;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = mxcsr;
    uint64_t v6 = rax;
    while (true) {
        v7 = v1 - 0x80c0;
        if (v1 >= 0x80c0 && v7 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v6;
        *(uint64_t*)(v1 + 0x10) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v6 = *(uint64_t*)(unknown_rsp_78d351 + 8);
        v4 = *(uint64_t*)(unknown_rsp_78d351 + 0x10);
        v1 = unknown_rsp_78d351;
        v2 = unknown_r14_78d351;
        v3 = unknown_rbp_78d351;
        v5 = unknown_mxcsr_78d351;
    }
    *(uint64_t*)(v1 - 8) = v3;
    if (v4 == 0) return;
    uint64_t v8 = *(uint64_t*)v4;
    if (v8 == 0) return;
    uint64_t v9 = *(uint64_t*)(v4 + 8);
    if (v9 == 0) return;
    uint128_t v10 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v5, xmm0=0, src=v9);
    uint128_t v11 = __x86_float_bits64_multiply__xmm1(mxcsr=v5, xmm1=(uint128_t)g_aa9758, src=(uint64_t)v10);
    uint64_t v12 = __x86_float_bits64_integer_bits64_to_signed_truncate__rsi(mxcsr=v5, src=(uint64_t)v11);
    if ((int64_t)v12 <= 0) return;
    uint64_t v13 = v1 + 8;
    *(uint64_t*)v13 = v6;
    uint64_t v14 = v1 + 0x10;
    *(uint64_t*)v14 = v4;
    uint64_t v15 = v1 - 0x8040;
    *(uint64_t*)v15 = v8;
    uint64_t v16 = v1 - 0x8048;
    *(uint64_t*)v16 = v9;
    uint64_t v17 = v1 - 0x80e8;
    *(uint64_t*)v17 = v12;
    uint64_t v18 = v8 * v12;
    uint64_t v19 = v1 - 0x80a8;
    *(uint64_t*)v19 = v18;
    uint64_t v20 = runtime_makeslice(&g_7c35c0, v18, v18) /* arguments inferred */;
    uint64_t v21 = *(uint64_t*)v15;
    struct s_78c880_1 *v22 = (struct s_78c880_1 *)*(uint64_t*)v14;
    uint64_t v23 = *(uint64_t*)v19;
    uint64_t v24 = *(uint64_t*)v17;
    uint64_t v25 = 0;
    while ((int64_t)v25 < (int64_t)v24) {
        uint64_t v26 = v1 - 0x80d8;
        *(uint64_t*)v26 = v25;
        uint64_t v27 = v25 * v21;
        v28 = v25;
        v29 = 0;
        while ((int64_t)v29 < (int64_t)v21) {
            uint64_t v30 = v29 + v27;
            uint64_t v31 = v22->field_18;
            if (v31 <= (v30 << 2)) {
                runtime_panicIndex(v30 << 2, v24, v31, v27, v23, v28, v29, v30 << 2, v30) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            struct s_78c880_2 *v32 = (struct s_78c880_2 *)(v22->field_10 + v30 * 4);
            uint64_t v33 = v32->field_0;
            uint64_t v34 = (v30 << 2) + 1;
            if (v31 <= v34) {
                runtime_panicIndex(v34, v24, v31, v27, v23, v34, v29, v30 << 2, v30) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint128_t v35 = __x86_float_bits64_integer_bits32_from_signed__xmm0(mxcsr=v5, xmm0=0, src=(uint32_t)v33);
            uint128_t v36 = __x86_float_bits64_multiply__xmm0(mxcsr=v5, xmm0=v35, src=(uint64_t)g_aa94d0);
            uint128_t v37 = __x86_float_bits64_integer_bits32_from_signed__xmm2(mxcsr=v5, xmm2=0, src=(uint32_t)v32->field_1);
            uint128_t v38 = __x86_float_bits64_multiply__xmm2(mxcsr=v5, xmm2=v37, src=(uint64_t)g_aa96b8);
            uint128_t v39 = __x86_float_bits64_add__xmm0(mxcsr=v5, xmm0=v36, src=(uint64_t)v38);
            uint64_t v40 = (v30 << 2) + 2;
            if (v31 <= v40) {
                runtime_panicIndex(v40, v24, v31, v27, v23, v40, v29, v30 << 2, v30) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint64_t v41 = v32->field_2;
            uint128_t v42 = __x86_float_bits64_integer_bits32_from_signed__xmm2(mxcsr=v5, xmm2=0, src=(uint32_t)v41);
            uint128_t v43 = __x86_float_bits64_multiply__xmm2(mxcsr=v5, xmm2=v42, src=(uint64_t)g_aa95a0);
            uint128_t v44 = __x86_float_bits64_add__xmm0(mxcsr=v5, xmm0=v39, src=(uint64_t)v43);
            flags_t v45 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm2=(uint128_t)g_aa9d08, src=(uint64_t)v44);
            if (!__x86_cond_be(v45)) {
                if (v23 <= v30) {
                    runtime_panicIndex(v30, v24, v23, v27, v23, v41, v29, v30 << 2, v30) /* arguments inferred */;
                    __no_fallthrough(); /* inferred after call */
                }
                *(uint8_t*)(v20 + v30) = 1;
            }
            v29 = v29 + 1;
            v28 = *(uint64_t*)v26;
        }
        v25 = v28 + 1;
    }
    uint64_t v46 = v1 - 0x10;
    *(uint64_t*)v46 = v20;
    uint64_t v47 = runtime_makeslice(&g_7c1c40, v23, v23, v25, v23) /* arguments inferred */;
    uint64_t v48 = v1 - 0x18;
    *(uint64_t*)v48 = v47;
    uint64_t v49 = runtime_makeslice(&g_7c1c40, *(uint64_t*)v19, *(uint64_t*)v19) /* arguments inferred */;
    uint64_t v50 = v1 - 0x20;
    *(uint64_t*)v50 = v49;
    uint64_t v51 = v1 - 0x4038;
    __x86_string_element_bits64_store_count(rax=0, rcx=0x800, rdi=v51, df=unknown_df_78c9cd);
    uint64_t v52 = v1 - 0x8038;
    __x86_string_element_bits64_store_count(rax=0, rcx=0x800, rdi=v52, df=unknown_df_78c9cd);
    uint64_t v53 = *(uint64_t*)v15;
    uint64_t v54 = *(uint64_t*)v16 * v53;
    *(uint64_t*)v16 = v54;
    uint128_t v55 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v5, xmm0=0, src=v54);
    uint128_t v56 = __x86_float_bits64_multiply__xmm1(mxcsr=v5, xmm1=(uint128_t)g_aa93a8, src=(uint64_t)v55);
    uint64_t v57 = __x86_float_bits64_integer_bits64_to_signed_truncate__rsi(mxcsr=v5, src=(uint64_t)v56);
    uint64_t v58 = v1 - 0x80b0;
    *(uint64_t*)v58 = v57;
    uint64_t v59 = *(uint64_t*)v19;
    uint64_t v60 = *(uint64_t*)v17;
    uint64_t v61 = *(uint64_t*)v46;
    uint64_t v62 = *(uint64_t*)v48;
    int64_t v63 = 0;
    uint64_t v64 = 0x1000;
    uint64_t v65 = 0x1000;
    while (v63 < (int64_t)v60) {
        uint64_t v66 = v1 - 0x80e0;
        *(uint64_t*)v66 = v63;
        uint64_t v67 = v1 - 0x8078;
        *(uint64_t*)v67 = v63;
        uint64_t v68 = v1 - 0x80d0;
        *(uint64_t*)v68 = 0;
        v69 = *(uint64_t*)v67;
        while (true) {
            v70 = *(uint64_t*)v68;
            if ((int64_t)v70 >= (int64_t)v53) break;
            v71 = v69 * v53 + v70;
            if (v59 <= v71) {
                runtime_panicIndex(v71, v53, v59, v59, v57, v60, v61, v62) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            if (*(uint8_t*)(v61 + v71) != 0) {
                uint8_t *v72 = (uint8_t *)(v62 + v71);
                if (*v72 == 0) {
                    *v72 = 1;
                    if (v64 < 1) {
                        uint64_t v73 = v1 - 0x80c8;
                        *(uint64_t*)v73 = v71;
                        uint64_t v74 = v1 - 0x8088;
                        *(uint64_t*)v74 = v65;
                        uint64_t v75 = v1 - 0x30;
                        *(uint64_t*)v75 = v52;
                        uint64_t v76;
                        v51 = runtime_growslice(&g_7c2d40, v51, 0, &rbx=v76, &rcx=v64) /* arguments inferred */;
                        v77 = v76 + 1;
                        v53 = *(uint64_t*)v15;
                        v57 = *(uint64_t*)v58;
                        v59 = *(uint64_t*)v19;
                        v61 = *(uint64_t*)v46;
                        v62 = *(uint64_t*)v48;
                        v65 = *(uint64_t*)v74;
                        v52 = *(uint64_t*)v75;
                        v71 = *(uint64_t*)v73;
                        v54 = *(uint64_t*)v16;
                        v70 = *(uint64_t*)v68;
                    } else {
                        v77 = 1;
                    }
                    *(uint32_t*)v51 = v71;
                    v78 = 0;
                    while (v77 != 0) {
                        *(uint64_t*)v7 = v77;
                        uint64_t v79 = v1 - 0x8090;
                        *(uint64_t*)v79 = v78;
                        uint32_t v80 = *(uint32_t*)(v51 + v77 * 4 - 4);
                        v81 = v80;
                        uint64_t v82 = v1 - 0x80ec;
                        *(uint32_t*)v82 = v80;
                        v83 = v78 + 1;
                        if (v65 < v83) {
                            uint64_t v84 = v1 - 0x80b8;
                            *(uint64_t*)v84 = v64;
                            uint64_t v85 = v1 - 0x38;
                            *(uint64_t*)v85 = v51;
                            uint64_t v86;
                            v52 = runtime_growslice(&g_7c2d40, v52, v78, v65, v83, v77, v83, v62, &rbx=v86, &rcx=v65) /* arguments inferred */;
                            v83 = v86 + 1;
                            v81 = *(uint32_t*)v82;
                            v53 = *(uint64_t*)v15;
                            v57 = *(uint64_t*)v58;
                            v59 = *(uint64_t*)v19;
                            v77 = *(uint64_t*)v7;
                            v62 = *(uint64_t*)v48;
                            v64 = *(uint64_t*)v84;
                            v51 = *(uint64_t*)v85;
                            v54 = *(uint64_t*)v16;
                        }
                        uint64_t v87 = v1 - 0x28;
                        *(uint64_t*)v87 = v52;
                        uint64_t v88 = v1 - 0x8050;
                        *(uint64_t*)v88 = v83;
                        uint64_t v89 = v1 - 0x8058;
                        *(uint64_t*)v89 = v65;
                        uint32_t v90 = v81;
                        v91 = v90;
                        uint64_t v92 = (int32_t)v91;
                        if (v53 == 0xffffffffffffffff) {
                            v93 = 0 - v92;
                            v94 = 0;
                        } else {
                            __x86_divide_bits64_signed__rax__rdx(rax=v92, rdx=(uint64_t)((int64_t)v92 >> 63), src=v53, &v93, &v94);
                        }
                        uint64_t v95 = v1 - 0x80a0;
                        *(uint64_t*)v95 = v93;
                        *(uint32_t*)(v52 + *(uint64_t*)v79 * 4) = v90;
                        v96 = v77 - 1;
                        if ((int64_t)v94 > 0) {
                            uint32_t v97 = v91 - 1;
                            v98 = v97;
                            uint64_t v99 = (int32_t)v98;
                            if (v99 >= v59) {
                                runtime_panicIndex(v99, v53, v59, v59, v57, v77, v99, v62) /* arguments inferred */;
                                __no_fallthrough(); /* inferred after call */
                            }
                            uint64_t v100 = v1 - 0x8098;
                            *(uint64_t*)v100 = v94;
                            uint8_t *v101 = (uint8_t *)(v62 + v99);
                            if (*v101 != 0 || *(uint8_t*)(*(uint64_t*)v46 + v99) == 0) {
                            } else {
                                *v101 = 1;
                                if (v77 > v64) {
                                    uint64_t v102 = v1 - 0x80f0;
                                    *(uint32_t*)v102 = v97;
                                    uint64_t v103;
                                    v51 = runtime_growslice(&g_7c2d40, v51, v96, &rbx=v103, &rcx=v64) /* arguments inferred */;
                                    v96 = v103 + 1;
                                    v77 = *(uint64_t*)v7;
                                    v53 = *(uint64_t*)v15;
                                    v57 = *(uint64_t*)v58;
                                    v59 = *(uint64_t*)v19;
                                    v62 = *(uint64_t*)v48;
                                    v98 = *(uint32_t*)v102;
                                    v93 = *(uint64_t*)v95;
                                    v54 = *(uint64_t*)v16;
                                } else {
                                    v96 = v77;
                                }
                                *(uint32_t*)(v51 + v77 * 4 - 4) = v98;
                            }
                            v94 = *(uint64_t*)v100;
                            v91 = *(uint32_t*)v82;
                            v52 = *(uint64_t*)v87;
                        }
                        if ((int64_t)v94 < (int64_t)(v53 - 1)) {
                            uint32_t v104 = v91 + 1;
                            v105 = v104;
                            uint64_t v106 = (int32_t)v105;
                            if (v106 >= v59) {
                                runtime_panicIndex(v106, v53, v59, v59, v57, v106, v91, v62) /* arguments inferred */;
                                __no_fallthrough(); /* inferred after call */
                            }
                            uint8_t *v107 = (uint8_t *)(v62 + v106);
                            if (*v107 != 0 || *(uint8_t*)(*(uint64_t*)v46 + v106) == 0) {
                                v108 = v96;
                            } else {
                                *v107 = 1;
                                v108 = v96 + 1;
                                if (v64 < v108) {
                                    uint64_t v109 = v1 - 0x80f4;
                                    *(uint32_t*)v109 = v104;
                                    uint64_t v110 = v1 - 0x8060;
                                    *(uint64_t*)v110 = v96;
                                    uint64_t v111;
                                    v51 = runtime_growslice(&g_7c2d40, v51, v96, &rbx=v111, &rcx=v64) /* arguments inferred */;
                                    v108 = v111 + 1;
                                    v105 = *(uint32_t*)v109;
                                    v53 = *(uint64_t*)v15;
                                    v57 = *(uint64_t*)v58;
                                    v59 = *(uint64_t*)v19;
                                    v91 = *(uint32_t*)v82;
                                    v62 = *(uint64_t*)v48;
                                    v96 = *(uint64_t*)v110;
                                    v93 = *(uint64_t*)v95;
                                    v54 = *(uint64_t*)v16;
                                }
                                *(uint32_t*)(v51 + v96 * 4) = v105;
                            }
                            v52 = *(uint64_t*)v87;
                            v96 = v108;
                        }
                        if (v93 > 0) {
                            uint32_t v112 = v91;
                            v113 = v112;
                            uint32_t v114 = v112 - v53;
                            v115 = v114;
                            uint64_t v116 = (int32_t)v115;
                            if (v116 >= v59) {
                                runtime_panicIndex(v116, v53, v59, v59, v57, v116, v115, v62) /* arguments inferred */;
                                __no_fallthrough(); /* inferred after call */
                            }
                            uint8_t *v117 = (uint8_t *)(v62 + v116);
                            if (*v117 != 0 || *(uint8_t*)(*(uint64_t*)v46 + v116) == 0) {
                                v118 = v96;
                            } else {
                                *v117 = 1;
                                v118 = v96 + 1;
                                if (v64 < v118) {
                                    uint64_t v119 = v1 - 0x8068;
                                    *(uint64_t*)v119 = v96;
                                    uint64_t v120 = v1 - 0x80f8;
                                    *(uint32_t*)v120 = v114;
                                    uint64_t v121;
                                    v51 = runtime_growslice(&g_7c2d40, v51, v96, &rbx=v121, &rcx=v64) /* arguments inferred */;
                                    v118 = v121 + 1;
                                    v113 = *(uint32_t*)v82;
                                    v53 = *(uint64_t*)v15;
                                    v57 = *(uint64_t*)v58;
                                    v59 = *(uint64_t*)v19;
                                    v115 = *(uint32_t*)v120;
                                    v62 = *(uint64_t*)v48;
                                    v96 = *(uint64_t*)v119;
                                    v93 = *(uint64_t*)v95;
                                    v54 = *(uint64_t*)v16;
                                }
                                *(uint32_t*)(v51 + v96 * 4) = v115;
                            }
                            v91 = v113;
                            v52 = *(uint64_t*)v87;
                            v96 = v118;
                        }
                        if (v93 >= (int64_t)(*(uint64_t*)v17 - 1)) {
                            v61 = *(uint64_t*)v46;
                            v77 = v96;
                        } else {
                            uint32_t v122 = v91 + v53;
                            v123 = v122;
                            uint64_t v124 = (int32_t)v123;
                            if (v124 >= v59) {
                                runtime_panicIndex(v124, v53, v59, v59, v57, v123, v91, v62) /* arguments inferred */;
                                __no_fallthrough(); /* inferred after call */
                            }
                            uint8_t *v125 = (uint8_t *)(v62 + v124);
                            if (*v125 != 0 || *(uint8_t*)((v61 = *(uint64_t*)v46) + v124) == 0) {
                                v61 = *(uint64_t*)v46;
                                v77 = v96;
                            } else {
                                *v125 = 1;
                                v77 = v96 + 1;
                                if (v64 < v77) {
                                    uint64_t v126 = v1 - 0x80fc;
                                    *(uint32_t*)v126 = v122;
                                    uint64_t v127 = v1 - 0x8070;
                                    *(uint64_t*)v127 = v96;
                                    uint64_t v128;
                                    v51 = runtime_growslice(&g_7c2d40, v51, v96, &rbx=v128, &rcx=v64) /* arguments inferred */;
                                    v77 = v128 + 1;
                                    v53 = *(uint64_t*)v15;
                                    v57 = *(uint64_t*)v58;
                                    v59 = *(uint64_t*)v19;
                                    v123 = *(uint32_t*)v126;
                                    v61 = *(uint64_t*)v46;
                                    v62 = *(uint64_t*)v48;
                                    v96 = *(uint64_t*)v127;
                                    v52 = *(uint64_t*)v87;
                                    v54 = *(uint64_t*)v16;
                                }
                                *(uint32_t*)(v51 + v96 * 4) = v123;
                            }
                        }
                        v65 = *(uint64_t*)v89;
                        v78 = *(uint64_t*)v88;
                        v70 = *(uint64_t*)v68;
                    }
                    if ((int64_t)v78 >= (int64_t)v57) {
                        uint64_t v129 = *(uint64_t*)v50;
                        uint64_t v130 = v1 - 0x8080;
                        *(uint64_t*)v130 = v78;
                        uint64_t v131 = v1 - 0x8050;
                        *(uint64_t*)v131 = 0;
                        int64_t v132 = *(uint64_t*)v130;
                        while (true) {
                            uint64_t v133 = *(uint64_t*)v131;
                            if ((int64_t)v133 >= v132) break;
                            uint64_t v134 = (int32_t)*(uint32_t*)(v52 + v133 * 4);
                            if (v134 >= v59) {
                                runtime_panicIndex(v134, v53, v59, v59, v57, v129, v134, v133) /* arguments inferred */;
                                __no_fallthrough(); /* inferred after call */
                            }
                            *(uint8_t*)(v129 + v134) = 1;
                            *(uint64_t*)v131 = v133 + 1;
                            v61 = *(uint64_t*)v46;
                        }
                        v62 = *(uint64_t*)v48;
                    }
                }
            }
            v60 = *(uint64_t*)v17;
            *(uint64_t*)v68 = v70 + 1;
            v69 = *(uint64_t*)v66;
        }
        v63 = v69 + 1;
    }
    uint64_t v135 = runtime_makeslice(&g_7c35c0, v54, v54, v59, v57, v60, v61, v62) /* arguments inferred */;
    uint64_t v136 = *(uint64_t*)v16;
    uint64_t *v137 = *(uint64_t **)v13;
    v137[0xa] = v137[0xb] = v136;
    if (g_193bc50 != 0) {
        runtime_gcWriteBarrier(v135) /* arguments inferred */;
    } else {
        v137[9] = v135;
    }
    uint64_t v138 = *(uint64_t*)v50;
    uint64_t v139 = *(uint64_t*)v17;
    uint64_t v140 = *(uint64_t*)v15;
    uint64_t v141 = *(uint64_t*)v19;
    uint64_t v142 = 0;
    while ((int64_t)v142 < (int64_t)v140) {
        v143 = 0;
        while (true) {
            if ((int64_t)v143 >= (int64_t)v139) {
                v143 = 0xffffffffffffffff;
                break;
            }
            uint64_t v144 = v143 * v140 + v142;
            if (v141 <= v144) {
                runtime_panicIndex(v144, v139, v141, v140, v137, v144, v143) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            if (*(uint8_t*)(v138 + v144) != 0) break;
            v143 = v143 + 1;
        }
        if ((int64_t)v143 >= 0) {
            v145 = v143;
            while ((int64_t)v145 < (int64_t)v139) {
                uint64_t v146 = v137[9];
                uint64_t v147 = v145 * v140 + v142;
                if (v137[0xa] <= v147) {
                    runtime_panicIndex(v147, v139, v137[0xa], v140, v137, v143, v147, v137[0xa], v146) /* arguments inferred */;
                    __no_fallthrough(); /* inferred after call */
                }
                *(uint8_t*)(v146 + v147) = 0xff;
                v145 = v145 + 1;
            }
            if ((int64_t)v143 > 0) {
                uint64_t v148 = v137[9];
                uint64_t v149 = (v143 - 1) * v140 + v142;
                if (v137[0xa] <= v149) {
                    runtime_panicIndex(v149, v139, v137[0xa], v140, v137, v143, v148, v137[0xa], v149) /* arguments inferred */;
                    __no_fallthrough(); /* inferred after call */
                }
                *(uint8_t*)(v148 + v149) = 0x80;
            }
            if ((int64_t)v143 > 1) {
                uint64_t v150 = v137[9];
                uint64_t v151 = (v143 - 2) * v140 + v142;
                if (v137[0xa] <= v151) {
                    runtime_panicIndex(v151, v139, v137[0xa], v140, v137, v151, v137[0xa], v150) /* arguments inferred */;
                    __no_fallthrough(); /* inferred after call */
                }
                *(uint8_t*)(v150 + v151) = 0x30;
            }
        }
        v142 = v142 + 1;
    }
    return v142;
}
