// assumes: go_internal_amd64 at 15 calls with inferred arguments
uint64_t main___canvas__polyFade(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi) {
    extern uint8_t g_193afc3;
    extern uint64_t g_aaa058, g_aaa538, g_aa9838, g_aa9648, g_aa93b0, g_aa9e08, g_aa9708, g_aa96f8, g_aa96e8;
    uint32_t v108;
    uint64_t v14, v30, v34, v35, v39, v56, v57, v58, v59, v72, v79, v81, v98, v99, v102, v105, v110;
    uint128_t v53, v54, v75, v87, v93, v104, v109, v119;
    flags_t v103;
    int64_t v106;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rcx;
    uint64_t v6 = mxcsr;
    uint128_t v7 = xmm0;
    uint128_t v8 = xmm1;
    uint128_t v9 = xmm2;
    uint128_t v10 = xmm3;
    uint32_t v11 = rsi;
    uint64_t v12 = rax;
    uint64_t v13 = rdi;
    while (true) {
        v14 = v1 - 0x460;
        if (v14 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v12;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v5;
        *(uint64_t*)(v1 + 0x20) = v13;
        *(uint32_t*)(v1 + 0x28) = v11;
        *(uint64_t*)(v1 + 0x30) = v7;
        *(uint64_t*)(v1 + 0x38) = v8;
        *(uint64_t*)(v1 + 0x40) = v9;
        *(uint64_t*)(v1 + 0x48) = v10;
        runtime_morestack_noctxt(/* unknown arguments */);
        v12 = *(uint64_t*)(unknown_rsp_783a36 + 8);
        v4 = *(uint64_t*)(unknown_rsp_783a36 + 0x10);
        v5 = *(uint64_t*)(unknown_rsp_783a36 + 0x18);
        v13 = *(uint64_t*)(unknown_rsp_783a36 + 0x20);
        v11 = *(uint32_t*)(unknown_rsp_783a36 + 0x28);
        v7 = (uint128_t)*(uint64_t*)(unknown_rsp_783a36 + 0x30);
        v8 = (uint128_t)*(uint64_t*)(unknown_rsp_783a36 + 0x38);
        v9 = (uint128_t)*(uint64_t*)(unknown_rsp_783a36 + 0x40);
        v10 = (uint128_t)*(uint64_t*)(unknown_rsp_783a36 + 0x48);
        v1 = unknown_rsp_783a36;
        v2 = unknown_r14_783a36;
        v3 = unknown_rbp_783a36;
        v6 = unknown_mxcsr_783a36;
    }
    uint64_t v15 = v1 - 0x4e0;
    uint64_t v16 = v1 - 8;
    *(uint64_t*)v16 = v3;
    uint64_t v17 = v1 + 0x10;
    *(uint64_t*)v17 = v4;
    if ((int64_t)v5 < 3) return;
    flags_t v18 = __x86_float_bits64_compare_unordered__flags(mxcsr=v6, xmm4=0, src=(uint64_t)v7);
    if (!__x86_cond_b(v18)) {
        flags_t v19 = __x86_float_bits64_compare_unordered__flags(mxcsr=v6, xmm4=0, src=(uint64_t)v8);
        if (__x86_cond_ae(v19)) return;
    }
    uint64_t v20 = v1 + 0x30;
    *(uint64_t*)v20 = v7;
    uint64_t v21 = v1 + 0x38;
    *(uint64_t*)v21 = v8;
    uint64_t v22 = v1 + 0x40;
    *(uint64_t*)v22 = v9;
    uint64_t v23 = v1 + 0x48;
    *(uint64_t*)v23 = v10;
    uint64_t v24 = v1 + 0x18;
    *(uint64_t*)v24 = v5;
    uint64_t v25 = v1 - 0x49c;
    *(uint32_t*)v25 = v11;
    uint64_t v26 = v1 + 8;
    *(uint64_t*)v26 = v12;
    *(uint64_t*)v17 = v4;
    uint128_t v27 = (uint128_t)g_aaa058;
    uint128_t v28 = (uint128_t)g_aaa538;
    uint64_t v29 = 0;
    while (true) {
        v30 = v1 - 0x420;
        *(uint64_t*)v30 = v29;
        uint64_t v31 = v1 - 0x10;
        *(uint64_t*)v31 = v4;
        uint64_t v32 = v1 - 0x458;
        *(uint64_t*)v32 = v28;
        uint64_t v33 = *(uint64_t*)(v4 + 8);
        v34 = v1 - 0x428;
        *(uint64_t*)v34 = v33;
        *(uint64_t*)v15 = v27;
        v35 = v1 - 0x4d8;
        *(uint64_t*)v35 = v33;
        uint64_t v36;
        uint64_t v37;
        uint64_t v38 = math_archMin(v12, v4, v5, &rbx=v36, &rcx=v37) /* arguments inferred */;
        v39 = v1 - 0x4d0;
        *(uint64_t*)v14 = *(uint64_t*)v39;
        *(uint64_t*)v15 = *(uint64_t*)v32;
        *(uint64_t*)v35 = *(uint64_t*)v34;
        math_archMax(v38, /*?*/ v36, /*?*/ v37) /* arguments inferred */;
        v12 = *(uint64_t*)v30 + 1;
        v28 = (uint128_t)*(uint64_t*)v39;
        v5 = *(uint64_t*)v24;
        if ((int64_t)v5 <= (int64_t)v12) break;
        v4 = *(uint64_t*)v31 + 0x10;
        v27 = (uint128_t)*(uint64_t*)v14;
        v29 = v12;
    }
    uint64_t v40 = v1 - 0x430;
    *(uint64_t*)v40 = *(uint64_t*)v39;
    *(uint64_t*)v15 = g_aa9838;
    uint128_t v41 = __x86_float_bits64_subtract__xmm1(mxcsr=v6, xmm1=(uint128_t)*(uint64_t*)v23, src=(uint64_t)*(uint64_t*)v22);
    *(uint64_t*)v35 = v41;
    uint64_t v42 = math_archMax(v12) /* arguments inferred */;
    uint64_t v43 = v1 - 0x498;
    *(uint64_t*)v43 = *(uint64_t*)v39;
    uint64_t v44 = v1 - 0x418;
    *(uint64_t*)(v1 - 0x4f0) = v16;
    runtime_duffzero(v42) /* arguments inferred */;
    uint128_t v45 = __result_xmm0();
    uint64_t v46 = __x86_float_bits64_integer_bits64_to_signed_truncate__rax(mxcsr=v6, src=(uint64_t)*(uint64_t*)v14);
    uint128_t v47 = (uint128_t)*(uint64_t*)v40;
    uint64_t v48 = *(uint64_t*)v24;
    uint64_t v49 = *(uint64_t*)v17;
    uint64_t *v50 = *(uint64_t **)v26;
    uint64_t v51 = 0x80;
    while (true) {
        if ((int64_t)v46 > (int64_t)(__x86_float_bits64_integer_bits64_to_signed_truncate__r8(mxcsr=v6, src=(uint64_t)v47) + 1)) break;
        if ((int64_t)v46 < 0 || (int64_t)v50[1] <= (int64_t)v46) {
        } else {
            uint64_t v52 = v1 - 0x488;
            *(uint64_t*)v52 = v46;
            v53 = __x86_float_bits64_integer_bits64_from_signed__xmm2(mxcsr=v6, xmm2=0, src=v46);
            *(uint64_t*)v34 = v53;
            v54 = __x86_float_bits64_add__xmm3(mxcsr=v6, xmm3=(uint128_t)g_aa9648, src=(uint64_t)v53);
            uint64_t v55 = v1 - 0x490;
            *(uint64_t*)v55 = v54;
            v56 = 0;
            v57 = 0;
            while (true) {
                v58 = v1 - 0x480;
                *(uint64_t*)v58 = v57;
                if ((int64_t)v48 <= (int64_t)v56) break;
                v59 = v56 + 1;
                uint64_t v60 = (uint64_t)((int64_t)v59 % (int64_t)(v48));
                uint64_t v61 = v49 + (v56 << 4);
                uint128_t v62 = (uint128_t)*(uint64_t*)v61;
                uint128_t v63 = (uint128_t)*(uint64_t*)(v61 + 8);
                if (v60 >= v48) {
                    runtime_panicIndex(v60, v50, v48, v44) /* arguments inferred */;
                    __no_fallthrough(); /* inferred after call */
                }
                flags_t v64 = __x86_float_bits64_compare_unordered__flags(mxcsr=v6, xmm3=v54, src=(uint64_t)v63);
                uint64_t v65 = v49 + (v60 << 4);
                uint128_t v66 = (uint128_t)*(uint64_t*)(v65 + 8);
                flags_t v67 = __x86_float_bits64_compare_unordered__flags(mxcsr=v6, xmm3=v54, src=(uint64_t)v66);
                uint128_t v68 = (uint128_t)*(uint64_t*)v65;
                if ((uint8_t)__x86_cond_ae(v67) != (uint8_t)__x86_cond_ae(v64)) {
                    uint128_t v69 = __x86_float_bits64_subtract__xmm3(mxcsr=v6, xmm3=v54, src=(uint64_t)v63);
                    uint128_t v70 = __x86_float_bits64_subtract__xmm6(mxcsr=v6, xmm6=v66, src=(uint64_t)v63);
                    uint128_t v71 = __x86_float_bits64_divide__xmm3(mxcsr=v6, xmm3=v69, src=(uint64_t)v70);
                    v72 = v57 + 1;
                    uint128_t v73 = __x86_float_bits64_subtract__xmm7(mxcsr=v6, xmm7=v68, src=(uint64_t)v62);
                    uint128_t v74 = __x86_float_bits64_multiply__xmm7(mxcsr=v6, xmm7=v73, src=(uint64_t)v71);
                    v75 = __x86_float_bits64_add__xmm7(mxcsr=v6, xmm7=v74, src=(uint64_t)v62);
                    if (v51 < v72) {
                        uint64_t v76 = v1 - 0x438;
                        *(uint64_t*)v76 = v59;
                        uint64_t v77 = v1 - 0x440;
                        *(uint64_t*)v77 = v75;
                        uint64_t v78;
                        v44 = runtime_growslice(&g_7c2200, v44, v57, &rbx=v78, &rcx=v51) /* arguments inferred */;
                        v72 = v78 + 1;
                        v50 = *(uint64_t **)v26;
                        v57 = *(uint64_t*)v58;
                        v59 = *(uint64_t*)v76;
                        v46 = *(uint64_t*)v52;
                        v49 = *(uint64_t*)v17;
                        v45 = (uint128_t)*(uint64_t*)v43;
                        v47 = (uint128_t)*(uint64_t*)v40;
                        v53 = (uint128_t)*(uint64_t*)v34;
                        v75 = (uint128_t)*(uint64_t*)v77;
                        v54 = (uint128_t)*(uint64_t*)v55;
                        v48 = *(uint64_t*)v24;
                    }
                    *(uint64_t*)(v44 + v57 * 8) = v75;
                    v57 = v72;
                    v56 = v59;
                } else {
                    v56 = v59;
                }
            }
            if ((int64_t)v57 >= 2) {
                v79 = 1;
                while ((int64_t)v79 < (int64_t)v57) {
                    uint64_t v80 = *(uint64_t*)(v44 + v79 * 8);
                    v81 = v79 - 1;
                    while ((int64_t)v81 >= 0) {
                        uint64_t v82 = v44 + v81 * 8;
                        flags_t v83 = __x86_float_bits64_compare_unordered__flags(mxcsr=v6, xmm4=(uint128_t)*(uint64_t*)v82, src=(uint64_t)v80);
                        if (__x86_cond_be(v83)) break;
                        uint64_t v84 = v81 + 1;
                        if (v57 <= v84) {
                            runtime_panicIndex(v84, v50, v57, v44) /* arguments inferred */;
                            __no_fallthrough(); /* inferred after call */
                        }
                        *(uint64_t*)(v82 + 8) = *(uint64_t*)v82;
                        v81 = v81 - 1;
                    }
                    uint64_t v85 = v81 + 1;
                    if (v57 <= v85) {
                        runtime_panicIndex(v85, v50, v57, v44) /* arguments inferred */;
                        __no_fallthrough(); /* inferred after call */
                    }
                    *(uint64_t*)(v44 + v81 * 8 + 8) = v80;
                    v79 = v79 + 1;
                }
                uint128_t v86 = __x86_float_bits64_subtract__xmm2(mxcsr=v6, xmm2=v53, src=(uint64_t)*(uint64_t*)v22);
                v87 = __x86_float_bits64_divide__xmm2(mxcsr=v6, xmm2=v86, src=(uint64_t)v45);
                flags_t v88 = __x86_float_bits64_compare_unordered__flags(mxcsr=v6, xmm4=0, src=(uint64_t)v87);
                if (__x86_cond_be(v88)) {
                    flags_t v89 = __x86_float_bits64_compare_unordered__flags(mxcsr=v6, xmm2=v87, src=(uint64_t)g_aa9838);
                    if (!__x86_cond_be(v89)) v87 = (uint128_t)g_aa9838;
                } else {
                    v87 = 0;
                }
                uint128_t v90 = (uint128_t)*(uint64_t*)v20;
                uint128_t v91 = __x86_float_bits64_subtract__xmm5(mxcsr=v6, xmm5=(uint128_t)*(uint64_t*)v21, src=(uint64_t)v90);
                uint128_t v92 = __x86_float_bits64_multiply__xmm5(mxcsr=v6, xmm5=v91, src=(uint64_t)v87);
                v93 = __x86_float_bits64_add__xmm5(mxcsr=v6, xmm5=v92, src=(uint64_t)v90);
                flags_t v94 = __x86_float_bits64_compare_unordered__flags(mxcsr=v6, xmm2=(uint128_t)g_aa93b0, src=(uint64_t)v93);
                if (!__x86_cond_ae(v94)) {
                    uint64_t v95 = v1 - 0x18;
                    *(uint64_t*)v95 = v44;
                    uint64_t v96 = v1 - 0x478;
                    *(uint64_t*)v96 = v51;
                    uint64_t v97 = v1 - 0x448;
                    *(uint64_t*)v97 = v93;
                    v98 = 0;
                    while (true) {
                        v99 = v98 + 1;
                        flags_t v100 = __flags_x86_subtract_subtract64(v57, v99);
                        if ((int64_t)v57 <= (int64_t)v99) break;
                        if (v98 >= v57) {
                            runtime_panicIndex(v98, v50, v57, v44) /* arguments inferred */;
                            __no_fallthrough(); /* inferred after call */
                        }
                        uint64_t v101 = v1 - 0x450;
                        *(uint64_t*)v101 = v98;
                        v102 = g_193afc3;
                        if (g_193afc3 == 0) {
                            *(uint64_t*)v30 = v99;
                            math_Floor(v46, v50, v48, v44) /* arguments inferred */;
                            v99 = *(uint64_t*)v30;
                            v48 = *(uint64_t*)v24;
                            v49 = *(uint64_t*)v17;
                            v50 = *(uint64_t **)v26;
                            v51 = *(uint64_t*)v96;
                            v44 = *(uint64_t*)v95;
                            v98 = *(uint64_t*)v101;
                            v57 = *(uint64_t*)v58;
                            v102 = g_193afc3;
                            v47 = (uint128_t)*(uint64_t*)v40;
                            v93 = (uint128_t)*(uint64_t*)v97;
                            v46 = *(uint64_t*)v52;
                            v45 = (uint128_t)*(uint64_t*)v43;
                            v103 = __flags_x86_subtract_subtract64(*(uint64_t*)v58, v99);
                        } else {
                            __opaque("instruction semantics are not implemented");
                            v103 = v100;
                        }
                        if (__x86_cond_be(v103)) {
                            runtime_panicIndex(v99, v50, v57, v44) /* arguments inferred */;
                            __no_fallthrough(); /* inferred after call */
                        }
                        if ((uint32_t)v102 == 0) {
                            *(uint64_t*)v34 = (uint64_t)unknown_xmm8_783665;
                            math_Ceil(v46, v50, v48, v44) /* arguments inferred */;
                            v46 = *(uint64_t*)v52;
                            v48 = *(uint64_t*)v24;
                            v49 = *(uint64_t*)v17;
                            v50 = *(uint64_t **)v26;
                            v51 = *(uint64_t*)v96;
                            v44 = *(uint64_t*)v95;
                            v98 = *(uint64_t*)v101;
                            v57 = *(uint64_t*)v58;
                            v102 = g_193afc3;
                            v47 = (uint128_t)*(uint64_t*)v40;
                            v93 = (uint128_t)*(uint64_t*)v97;
                            v104 = (uint128_t)*(uint64_t*)v34;
                            v45 = (uint128_t)*(uint64_t*)v43;
                        } else {
                            __opaque("instruction semantics are not implemented");
                            v104 = unknown_xmm8_783665;
                        }
                        v105 = __x86_float_bits64_integer_bits64_to_signed_truncate__r10(mxcsr=v6, src=(uint64_t)v104);
                        v106 = __x86_float_bits64_integer_bits64_to_signed_truncate__r12(mxcsr=v6, src=(uint64_t)unknown_xmm9_78372b);
                        uint64_t v107 = v1 - 0x470;
                        *(uint64_t*)v107 = v106;
                        v108 = *(uint32_t*)v25;
                        while ((int64_t)v105 < v106) {
                            if ((int64_t)v105 < 0 || (int64_t)v105 >= (int64_t)(v110 = *v50) || (int64_t)v50[1] <= (int64_t)v46) {
                                v109 = (uint128_t)g_aa9708;
                            } else {
                                uint64_t v111 = v50[5];
                                uint64_t v112 = v50[6];
                                if (v111 == 0) {
                                    v102 = g_193afc3;
                                    v109 = (uint128_t)g_aa9708;
                                } else {
                                    uint64_t v113 = v110 * v46 + v105;
                                    if (v112 <= v113) {
                                        runtime_panicIndex(v113, v50, v112, v44, v51, v98, v57, v105, v112) /* arguments inferred */;
                                        __no_fallthrough(); /* inferred after call */
                                    }
                                    uint128_t v114 = __x86_float_bits64_integer_bits32_from_signed__xmm8(mxcsr=v6, xmm8=0, src=(uint32_t)*(uint8_t*)(v111 + v113));
                                    v109 = __x86_float_bits64_divide__xmm8(mxcsr=v6, xmm8=v114, src=(uint64_t)g_aa9e08);
                                    v102 = g_193afc3;
                                }
                            }
                            uint128_t v115 = __x86_float_bits64_multiply__xmm8(mxcsr=v6, xmm8=v109, src=(uint64_t)g_aa96f8);
                            uint128_t v116 = __x86_float_bits64_add__xmm8(mxcsr=v6, xmm8=v115, src=(uint64_t)g_aa96e8);
                            uint128_t v117 = __x86_float_bits64_multiply__xmm8(mxcsr=v6, xmm8=v116, src=(uint64_t)v93);
                            uint128_t v118 = (uint128_t)g_aa9e08;
                            v119 = __x86_float_bits64_multiply__xmm8(mxcsr=v6, xmm8=v117, src=(uint64_t)v118);
                            flags_t v120 = __x86_float_bits64_compare_unordered__flags(mxcsr=v6, xmm4=0, src=(uint64_t)v119);
                            if (__x86_cond_be(v120)) {
                                flags_t v121 = __x86_float_bits64_compare_unordered__flags(mxcsr=v6, xmm8=v119, src=(uint64_t)v118);
                                if (!__x86_cond_be(v121)) v119 = (uint128_t)g_aa9e08;
                            } else {
                                v119 = 0;
                            }
                            uint64_t v122 = v1 - 0x468;
                            *(uint64_t*)v122 = v105;
                            uint64_t v123 = __x86_float_bits64_integer_bits32_to_signed_truncate__rsi(mxcsr=v6, src=(uint64_t)v119);
                            main___canvas__blend(v50, v105, v46, v108, v123, v98, v57, v105, v102) /* arguments inferred */;
                            v105 = *(uint64_t*)v122 + 1;
                            v46 = *(uint64_t*)v52;
                            v48 = *(uint64_t*)v24;
                            v49 = *(uint64_t*)v17;
                            v50 = *(uint64_t **)v26;
                            v51 = *(uint64_t*)v96;
                            v44 = *(uint64_t*)v95;
                            v98 = *(uint64_t*)v101;
                            v57 = *(uint64_t*)v58;
                            v102 = g_193afc3;
                            v106 = *(uint64_t*)v107;
                            v108 = *(uint32_t*)v25;
                            v45 = (uint128_t)*(uint64_t*)v43;
                            v47 = (uint128_t)*(uint64_t*)v40;
                            v93 = (uint128_t)*(uint64_t*)v97;
                        }
                        v98 = v98 + 2;
                    }
                }
            }
        }
        v46 = v46 + 1;
    }
    return v46;
}
