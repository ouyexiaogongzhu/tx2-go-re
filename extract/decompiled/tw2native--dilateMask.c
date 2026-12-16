// assumes: go_internal_amd64 at 7 calls with inferred arguments
uint64_t main_dilateMask(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8) {
    extern uint64_t g_aa9838, g_aa9688, g_aa9e08;
    uint32_t v34, v42;
    uint64_t v26, v28, v31, v33, v35, v39, v46;
    uint128_t v45, v51, v58;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    uint64_t v6 = r8;
    uint64_t v7 = rdi;
    uint64_t v8 = rsi;
    uint64_t v9 = rcx;
    uint64_t v10 = mxcsr;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v9;
        *(uint64_t*)(v1 + 0x20) = v7;
        *(uint64_t*)(v1 + 0x28) = v8;
        *(uint64_t*)(v1 + 0x30) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_7a10a4 + 8);
        v4 = *(uint64_t*)(unknown_rsp_7a10a4 + 0x10);
        v9 = *(uint64_t*)(unknown_rsp_7a10a4 + 0x18);
        v7 = *(uint64_t*)(unknown_rsp_7a10a4 + 0x20);
        v8 = *(uint64_t*)(unknown_rsp_7a10a4 + 0x28);
        v6 = *(uint64_t*)(unknown_rsp_7a10a4 + 0x30);
        v1 = unknown_rsp_7a10a4;
        v2 = unknown_r14_7a10a4;
        v3 = unknown_rbp_7a10a4;
        v10 = unknown_mxcsr_7a10a4;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v11 = v1 + 0x10;
    *(uint64_t*)v11 = v4;
    uint64_t v12 = v1 + 8;
    *(uint64_t*)v12 = v5;
    if ((int64_t)v6 <= 0) {
        uint64_t v13 = runtime_mallocgc(v4, 0, 0, v7, v8, v6) /* arguments inferred */;
        uint64_t v14 = v1 - 0x10;
        *(uint64_t*)v14 = v13;
        runtime_memmove(v13, *(uint64_t*)v12, *(uint64_t*)v11) /* arguments inferred */;
        return *(uint64_t*)v14;
    }
    uint64_t v15 = v1 + 0x20;
    *(uint64_t*)v15 = v7;
    uint64_t v16 = v1 + 0x28;
    *(uint64_t*)v16 = v8;
    uint64_t v17 = v1 + 0x30;
    *(uint64_t*)v17 = v6;
    uint64_t v18 = runtime_makeslice(&g_7c35c0, v4, v4, v7, v8, v6) /* arguments inferred */;
    uint64_t v19 = *(uint64_t*)v17;
    uint64_t v20 = v19 * v19;
    uint64_t v21 = *(uint64_t*)v12;
    uint64_t v22 = *(uint64_t*)v11;
    uint64_t v23 = *(uint64_t*)v15;
    uint64_t v24 = *(uint64_t*)v16;
    uint64_t v25 = 0;
    while ((int64_t)v24 > (int64_t)v25) {
        v26 = 0;
        while ((int64_t)v23 > (int64_t)v26) {
            uint64_t v27 = v25 * v23;
            v28 = v26 + v27;
            if (v22 <= v28) {
                runtime_panicIndex(v28, v27, v22, v21, v19, v23, v24, v26, v25) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint8_t v29 = *(uint8_t*)(v21 + v28);
            if (v29 <= 0x28) {
                uint64_t v30 = v1 - 0x18;
                *(uint64_t*)v30 = v28;
                v31 = 0 - v19;
                uint64_t v32 = v1 - 0x30;
                *(uint64_t*)v32 = v31;
                v33 = v31;
                v34 = 0;
                while ((int64_t)v19 >= (int64_t)v33) {
                    v35 = v33 + v25;
                    if ((int64_t)v35 >= 0 && (int64_t)v24 > (int64_t)v35) {
                        uint64_t v36 = v1 - 0x20;
                        *(uint64_t*)v36 = v33;
                        uint64_t v37 = v1 - 0x38;
                        *(uint64_t*)v37 = v35;
                        while ((int64_t)v19 >= (int64_t)v31) {
                            uint64_t v38 = v1 - 0x28;
                            *(uint64_t*)v38 = v31;
                            if ((int64_t)v20 >= (int64_t)(v33 * v33 + v31 * v31)) {
                                v39 = *(uint64_t*)v38;
                                uint64_t v40 = v39 + v26;
                                if ((int64_t)v40 >= 0 && (int64_t)v23 > (int64_t)v40) {
                                    uint64_t v41 = v40 + v35 * v23;
                                    if (v22 <= v41) {
                                        runtime_panicIndex(v41, v24, v22, v21, v39, v23, v41, v26, v25) /* arguments inferred */;
                                        __no_fallthrough(); /* inferred after call */
                                    }
                                    v42 = *(uint8_t*)(v21 + v41);
                                    if ((uint8_t)v34 >= *(uint8_t*)(v21 + v41)) v42 = v34;
                                    v35 = *(uint64_t*)v37;
                                    v34 = v42;
                                }
                            } else {
                                v39 = *(uint64_t*)v38;
                            }
                            v31 = v39 + 1;
                            v33 = *(uint64_t*)v36;
                        }
                        v31 = *(uint64_t*)v32;
                    }
                    v33 = v33 + 1;
                    v28 = *(uint64_t*)v30;
                }
                uint8_t v43 = v34;
                if (v43 != 0) {
                    uint64_t v44 = v1 - 0x39;
                    *(uint8_t*)v44 = v43;
                    v45 = (uint128_t)g_aa9838;
                    v46 = v31;
                    while (true) {
                        if ((int64_t)v19 < (int64_t)v31) break;
                        flags_t v47 = __x86_float_bits64_compare_unordered__flags(mxcsr=v10, xmm0=v45, src=(uint64_t)0);
                        if (!__x86_cond_a(v47)) break;
                        while ((int64_t)v19 >= (int64_t)v46) {
                            uint64_t v48 = v31 + v25;
                            uint64_t v49 = v46 + v26;
                            if ((int64_t)v48 >= 0 && (int64_t)v24 > (int64_t)v48 && (int64_t)v49 >= 0 && (int64_t)v23 > (int64_t)v49) {
                                uint64_t v50 = v48 * v23 + v49;
                                if (v22 <= v50) {
                                    runtime_panicIndex(v50, v31, v22, v21, v46, v23, v24, v26, v25) /* arguments inferred */;
                                    __no_fallthrough(); /* inferred after call */
                                }
                                if (*(uint8_t*)(v21 + v50) <= 0x28) {
                                    v51 = v45;
                                } else {
                                    uint128_t v52 = __x86_float_bits64_integer_bits64_from_signed__xmm2(mxcsr=v10, xmm2=0, src=v46 * v46 + v31 * v31);
                                    uint128_t v53 = __x86_float_bits64_integer_bits64_from_signed__xmm3(mxcsr=v10, xmm3=0, src=v20);
                                    v51 = __x86_float_bits64_divide__xmm2(mxcsr=v10, xmm2=v52, src=(uint64_t)v53);
                                    flags_t v54 = __x86_float_bits64_compare_unordered__flags(mxcsr=v10, xmm0=v45, src=(uint64_t)v51);
                                    if (!__x86_cond_a(v54)) v51 = v45;
                                }
                                v45 = v51;
                            }
                            v46 = v46 + 1;
                            v28 = *(uint64_t*)v30;
                            v34 = *(uint8_t*)v44;
                        }
                        v31 = v31 + 1;
                        v46 = *(uint64_t*)v32;
                    }
                    uint128_t v55 = __x86_float_bits64_integer_bits32_from_signed__xmm2(mxcsr=v10, xmm2=0, src=(uint32_t)(uint8_t)v34);
                    uint128_t v56 = __x86_float_bits64_multiply__xmm0(mxcsr=v10, xmm0=v45, src=(uint64_t)g_aa9688);
                    uint128_t v57 = __x86_float_bits64_subtract__xmm4(mxcsr=v10, xmm4=(uint128_t)g_aa9838, src=(uint64_t)v56);
                    v58 = __x86_float_bits64_multiply__xmm4(mxcsr=v10, xmm4=v57, src=(uint64_t)v55);
                    flags_t v59 = __x86_float_bits64_compare_unordered__flags(mxcsr=v10, xmm1=0, src=(uint64_t)v58);
                    if (__x86_cond_be(v59)) {
                        flags_t v60 = __x86_float_bits64_compare_unordered__flags(mxcsr=v10, xmm4=v58, src=(uint64_t)g_aa9e08);
                        if (!__x86_cond_be(v60)) v58 = (uint128_t)g_aa9e08;
                    } else {
                        v58 = 0;
                    }
                    *(uint8_t*)(v18 + v28) = __x86_float_bits64_integer_bits32_to_signed_truncate__rsi(mxcsr=v10, src=(uint64_t)v58);
                }
            } else {
                *(uint8_t*)(v18 + v28) = v29;
            }
            v26 = v26 + 1;
        }
        v25 = v25 + 1;
    }
    return v18;
}
