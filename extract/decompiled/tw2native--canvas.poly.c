// assumes: go_internal_amd64 at 13 calls with inferred arguments
uint64_t main___canvas__poly(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8) {
    extern uint8_t g_193afc3;
    extern uint64_t g_aaa058, g_aaa538, g_aa9648;
    uint32_t v81;
    uint64_t v11, v22, v26, v44, v45, v46, v47, v60, v66, v68, v75, v76, v77, v78, v84, v85;
    uint128_t v42, v63, v83;
    flags_t v82;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rcx;
    uint32_t v6 = rsi;
    uint64_t v7 = rax;
    uint8_t v8 = r8;
    uint64_t v9 = rdi;
    uint64_t v10 = mxcsr;
    while (true) {
        v11 = v1 - 0x248;
        if (v11 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v7;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v5;
        *(uint64_t*)(v1 + 0x20) = v9;
        *(uint32_t*)(v1 + 0x28) = v6;
        *(uint8_t*)(v1 + 0x2c) = v8;
        runtime_morestack_noctxt(/* unknown arguments */);
        v7 = *(uint64_t*)(unknown_rsp_7830f6 + 8);
        v4 = *(uint64_t*)(unknown_rsp_7830f6 + 0x10);
        v5 = *(uint64_t*)(unknown_rsp_7830f6 + 0x18);
        v9 = *(uint64_t*)(unknown_rsp_7830f6 + 0x20);
        v6 = *(uint32_t*)(unknown_rsp_7830f6 + 0x28);
        v8 = *(uint8_t*)(unknown_rsp_7830f6 + 0x2c);
        v1 = unknown_rsp_7830f6;
        v2 = unknown_r14_7830f6;
        v3 = unknown_rbp_7830f6;
        v10 = unknown_mxcsr_7830f6;
    }
    uint64_t v12 = v1 - 0x2c8;
    uint64_t v13 = v1 - 8;
    *(uint64_t*)v13 = v3;
    uint64_t v14 = v1 + 0x10;
    *(uint64_t*)v14 = v4;
    if ((int64_t)v5 < 3) return;
    uint64_t v15 = v1 + 0x18;
    *(uint64_t*)v15 = v5;
    uint64_t v16 = v1 - 0x284;
    *(uint32_t*)v16 = v6;
    uint64_t v17 = v1 + 8;
    *(uint64_t*)v17 = v7;
    *(uint64_t*)v14 = v4;
    uint64_t v18 = v1 - 0x285;
    *(uint8_t*)v18 = v8;
    uint128_t v19 = (uint128_t)g_aaa058;
    uint128_t v20 = (uint128_t)g_aaa538;
    uint64_t v21 = 0;
    while (true) {
        v22 = v1 - 0x220;
        *(uint64_t*)v22 = v21;
        uint64_t v23 = v1 - 0x10;
        *(uint64_t*)v23 = v4;
        uint64_t v24 = v1 - 0x240;
        *(uint64_t*)v24 = v20;
        uint64_t v25 = *(uint64_t*)(v4 + 8);
        v26 = v1 - 0x228;
        *(uint64_t*)v26 = v25;
        *(uint64_t*)v12 = v19;
        uint64_t v27 = v1 - 0x2c0;
        *(uint64_t*)v27 = v25;
        uint64_t v28;
        uint64_t v29;
        uint64_t v30 = math_archMin(v7, v4, v5, &rbx=v28, &rcx=v29) /* arguments inferred */;
        uint64_t v31 = v1 - 0x2b8;
        *(uint64_t*)v11 = *(uint64_t*)v31;
        *(uint64_t*)v12 = *(uint64_t*)v24;
        *(uint64_t*)v27 = *(uint64_t*)v26;
        math_archMax(v30, /*?*/ v28, /*?*/ v29) /* arguments inferred */;
        v7 = *(uint64_t*)v22 + 1;
        v20 = (uint128_t)*(uint64_t*)v31;
        v5 = *(uint64_t*)v15;
        if ((int64_t)v5 <= (int64_t)v7) break;
        v4 = *(uint64_t*)v23 + 0x10;
        v19 = (uint128_t)*(uint64_t*)v11;
        v21 = v7;
    }
    uint64_t v32 = v1 - 0x218;
    *(uint64_t*)(v1 - 0x2d8) = v13;
    sub_462a58(v7) /* arguments inferred */;
    uint128_t v33 = __result_xmm0();
    uint64_t v34 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v10, src=(uint64_t)*(uint64_t*)v11);
    uint64_t v35 = __x86_float_bits64_integer_bits64_to_signed_truncate__r8(mxcsr=v10, src=(uint64_t)v33) + 1;
    uint64_t v36 = v1 - 0x278;
    *(uint64_t*)v36 = v35;
    uint64_t v37 = *(uint64_t*)v14;
    uint64_t v38 = *(uint64_t*)v17;
    uint64_t v39 = 0x40;
    while ((int64_t)v34 <= (int64_t)v35) {
        if ((int64_t)v34 < 0 || (int64_t)*(uint64_t*)(v38 + 8) <= (int64_t)v34) {
        } else {
            uint64_t v40 = v1 - 0x270;
            *(uint64_t*)v40 = v34;
            uint128_t v41 = __x86_float_bits64_integer_bits64_from_signed__xmm1(mxcsr=v10, xmm1=0, src=v34);
            v42 = __x86_float_bits64_add__xmm1(mxcsr=v10, xmm1=v41, src=(uint64_t)g_aa9648);
            uint64_t v43 = v1 - 0x280;
            *(uint64_t*)v43 = v42;
            v44 = 0;
            v45 = 0;
            while (true) {
                v46 = v1 - 0x268;
                *(uint64_t*)v46 = v44;
                if ((int64_t)v5 <= (int64_t)v45) break;
                v47 = v45 + 1;
                uint64_t v48 = (uint64_t)((int64_t)v47 % (int64_t)(v5));
                uint64_t v49 = v37 + (v45 << 4);
                uint128_t v50 = (uint128_t)*(uint64_t*)v49;
                uint128_t v51 = (uint128_t)*(uint64_t*)(v49 + 8);
                if (v48 >= v5) {
                    runtime_panicIndex(v48) /* arguments inferred */;
                    __no_fallthrough(); /* inferred after call */
                }
                flags_t v52 = __x86_float_bits64_compare_unordered__flags(mxcsr=v10, xmm1=v42, src=(uint64_t)v51);
                uint64_t v53 = v37 + (v48 << 4);
                uint128_t v54 = (uint128_t)*(uint64_t*)(v53 + 8);
                flags_t v55 = __x86_float_bits64_compare_unordered__flags(mxcsr=v10, xmm1=v42, src=(uint64_t)v54);
                uint128_t v56 = (uint128_t)*(uint64_t*)v53;
                if ((uint8_t)__x86_cond_ae(v55) != (uint8_t)__x86_cond_ae(v52)) {
                    uint128_t v57 = __x86_float_bits64_subtract__xmm1(mxcsr=v10, xmm1=v42, src=(uint64_t)v51);
                    uint128_t v58 = __x86_float_bits64_subtract__xmm5(mxcsr=v10, xmm5=v54, src=(uint64_t)v51);
                    uint128_t v59 = __x86_float_bits64_divide__xmm1(mxcsr=v10, xmm1=v57, src=(uint64_t)v58);
                    v60 = v44 + 1;
                    uint128_t v61 = __x86_float_bits64_subtract__xmm6(mxcsr=v10, xmm6=v56, src=(uint64_t)v50);
                    uint128_t v62 = __x86_float_bits64_multiply__xmm6(mxcsr=v10, xmm6=v61, src=(uint64_t)v59);
                    v63 = __x86_float_bits64_add__xmm6(mxcsr=v10, xmm6=v62, src=(uint64_t)v50);
                    if (v39 < v60) {
                        uint64_t v64 = v1 - 0x230;
                        *(uint64_t*)v64 = v47;
                        *(uint64_t*)v26 = v63;
                        uint64_t v65;
                        v32 = runtime_growslice(&g_7c2200, v32, v44, &rbx=v65, &rcx=v39) /* arguments inferred */;
                        v60 = v65 + 1;
                        v35 = *(uint64_t*)v36;
                        v37 = *(uint64_t*)v14;
                        v44 = *(uint64_t*)v46;
                        v47 = *(uint64_t*)v64;
                        v34 = *(uint64_t*)v40;
                        v63 = (uint128_t)*(uint64_t*)v26;
                        v42 = (uint128_t)*(uint64_t*)v43;
                        v38 = *(uint64_t*)v17;
                        v5 = *(uint64_t*)v15;
                    }
                    *(uint64_t*)(v32 + v44 * 8) = v63;
                    v44 = v60;
                    v45 = v47;
                } else {
                    v45 = v47;
                }
            }
            if ((int64_t)v44 >= 2) {
                v66 = 1;
                while ((int64_t)v66 < (int64_t)v44) {
                    uint64_t v67 = *(uint64_t*)(v32 + v66 * 8);
                    v68 = v66 - 1;
                    while ((int64_t)v68 >= 0) {
                        uint64_t v69 = v32 + v68 * 8;
                        flags_t v70 = __x86_float_bits64_compare_unordered__flags(mxcsr=v10, xmm3=(uint128_t)*(uint64_t*)v69, src=(uint64_t)v67);
                        if (__x86_cond_be(v70)) break;
                        uint64_t v71 = v68 + 1;
                        if (v44 <= v71) {
                            runtime_panicIndex(v71) /* arguments inferred */;
                            __no_fallthrough(); /* inferred after call */
                        }
                        *(uint64_t*)(v69 + 8) = *(uint64_t*)v69;
                        v68 = v68 - 1;
                    }
                    uint64_t v72 = v68 + 1;
                    if (v44 <= v72) {
                        runtime_panicIndex(v72) /* arguments inferred */;
                        __no_fallthrough(); /* inferred after call */
                    }
                    *(uint64_t*)(v32 + v68 * 8 + 8) = v67;
                    v66 = v66 + 1;
                }
                uint64_t v73 = v1 - 0x260;
                *(uint64_t*)v73 = v39;
                uint64_t v74 = v1 - 0x18;
                *(uint64_t*)v74 = v32;
                v75 = *(uint32_t*)v16;
                v76 = *(uint8_t*)v18;
                v77 = 0;
                while (true) {
                    v78 = v77 + 1;
                    flags_t v79 = __flags_x86_subtract_subtract64(v44, v78);
                    if ((int64_t)v44 <= (int64_t)v78) break;
                    if (v77 >= v44) {
                        runtime_panicIndex(v77) /* arguments inferred */;
                        __no_fallthrough(); /* inferred after call */
                    }
                    uint64_t v80 = v1 - 0x238;
                    *(uint64_t*)v80 = v77;
                    v81 = g_193afc3;
                    if (g_193afc3 == 0) {
                        *(uint64_t*)v22 = v78;
                        math_Floor(v38) /* arguments inferred */;
                        v78 = *(uint64_t*)v22;
                        v5 = *(uint64_t*)v15;
                        v34 = *(uint64_t*)v40;
                        v39 = *(uint64_t*)v73;
                        v32 = *(uint64_t*)v74;
                        v75 = *(uint32_t*)v16;
                        v35 = *(uint64_t*)v36;
                        v44 = *(uint64_t*)v46;
                        v76 = *(uint8_t*)v18;
                        v77 = *(uint64_t*)v80;
                        v81 = g_193afc3;
                        v38 = *(uint64_t*)v17;
                        v82 = __flags_x86_subtract_subtract64(*(uint64_t*)v46, v78);
                    } else {
                        __opaque("instruction semantics are not implemented");
                        v82 = v79;
                    }
                    if (__x86_cond_be(v82)) {
                        runtime_panicIndex(v78) /* arguments inferred */;
                        __no_fallthrough(); /* inferred after call */
                    }
                    if (v81 == 0) {
                        *(uint64_t*)v26 = (uint64_t)unknown_xmm1_782ed7;
                        math_Ceil(v38) /* arguments inferred */;
                        v38 = *(uint64_t*)v17;
                        v5 = *(uint64_t*)v15;
                        v34 = *(uint64_t*)v40;
                        v39 = *(uint64_t*)v73;
                        v32 = *(uint64_t*)v74;
                        v75 = *(uint32_t*)v16;
                        v35 = *(uint64_t*)v36;
                        v44 = *(uint64_t*)v46;
                        v76 = *(uint8_t*)v18;
                        v77 = *(uint64_t*)v80;
                        v83 = (uint128_t)*(uint64_t*)v26;
                    } else {
                        __opaque("instruction semantics are not implemented");
                        v83 = unknown_xmm1_782ed7;
                    }
                    v84 = __x86_float_bits64_integer_bits64_to_signed_truncate__r13(mxcsr=v10, src=(uint64_t)v83);
                    v85 = __x86_float_bits64_integer_bits64_to_signed_truncate__r9(mxcsr=v10, src=(uint64_t)unknown_xmm3_782f72);
                    uint64_t v86 = v1 - 0x258;
                    *(uint64_t*)v86 = v85;
                    while ((int64_t)v84 < (int64_t)v85) {
                        uint64_t v87 = v1 - 0x250;
                        *(uint64_t*)v87 = v84;
                        main___canvas__blend(v38, v84, v34, v75, (uint32_t)v76, v35, v85, v44, v76) /* arguments inferred */;
                        v84 = *(uint64_t*)v87 + 1;
                        v38 = *(uint64_t*)v17;
                        v5 = *(uint64_t*)v15;
                        v34 = *(uint64_t*)v40;
                        v39 = *(uint64_t*)v73;
                        v32 = *(uint64_t*)v74;
                        v75 = *(uint32_t*)v16;
                        v35 = *(uint64_t*)v36;
                        v85 = *(uint64_t*)v86;
                        v44 = *(uint64_t*)v46;
                        v76 = *(uint8_t*)v18;
                        v77 = *(uint64_t*)v80;
                    }
                    v77 = v77 + 2;
                    v37 = *(uint64_t*)v14;
                }
            }
        }
        v34 = v34 + 1;
    }
    return v38;
}
