// assumes: go_internal_amd64 at 4 calls with inferred arguments
void main___canvas__inkWashGradV(uint64_t *rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8, uint64_t r9) {
    extern uint64_t g_aa9838, g_aa9e08, g_aa9708, g_aa9760, g_aa9688, g_aa93b0;
    uint32_t v33;
    uint64_t v41, v42, v46, v47;
    uint128_t v29, v38, v44, v45, v52;
    int64_t v40;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdi;
    int64_t v5 = rbx;
    uint64_t v6 = rsi;
    uint64_t v7 = rcx;
    uint128_t v8 = xmm0;
    uint128_t v9 = xmm1;
    uint64_t v10 = r8;
    uint64_t *v11 = rax;
    uint64_t v12 = r9;
    uint64_t v13 = mxcsr;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = (uint64_t)v11;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v7;
        *(uint64_t*)(v1 + 0x20) = v4;
        *(uint64_t*)(v1 + 0x28) = v6;
        *(uint32_t*)(v1 + 0x30) = v10;
        *(uint32_t*)(v1 + 0x34) = v12;
        *(uint64_t*)(v1 + 0x38) = v8;
        *(uint64_t*)(v1 + 0x40) = v9;
        runtime_morestack_noctxt(/* unknown arguments */);
        v11 = *(uint64_t **)(unknown_rsp_78494f + 8);
        v5 = *(uint64_t*)(unknown_rsp_78494f + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_78494f + 0x18);
        v4 = *(uint64_t*)(unknown_rsp_78494f + 0x20);
        v6 = *(uint64_t*)(unknown_rsp_78494f + 0x28);
        v10 = *(uint32_t*)(unknown_rsp_78494f + 0x30);
        v12 = *(uint32_t*)(unknown_rsp_78494f + 0x34);
        v8 = (uint128_t)*(uint64_t*)(unknown_rsp_78494f + 0x38);
        v9 = (uint128_t)*(uint64_t*)(unknown_rsp_78494f + 0x40);
        v1 = unknown_rsp_78494f;
        v2 = unknown_r14_78494f;
        v3 = unknown_rbp_78494f;
        v13 = unknown_mxcsr_78494f;
    }
    *(uint64_t*)(v1 - 8) = v3;
    if ((int64_t)v4 <= v5 || (int64_t)v6 <= (int64_t)v7) return;
    uint64_t v14 = v1 + 0x10;
    *(uint64_t*)v14 = v5;
    uint64_t v15 = v1 + 0x18;
    *(uint64_t*)v15 = v7;
    uint64_t v16 = v1 + 0x20;
    *(uint64_t*)v16 = v4;
    uint64_t v17 = v1 + 0x28;
    *(uint64_t*)v17 = v6;
    uint64_t v18 = v1 + 0x38;
    *(uint64_t*)v18 = v8;
    uint64_t v19 = v1 + 0x40;
    *(uint64_t*)v19 = v9;
    uint64_t v20 = v1 - 0x34;
    *(uint32_t*)v20 = v10;
    uint64_t v21 = v1 + 8;
    *(uint64_t*)v21 = (uint64_t)v11;
    uint64_t v22 = v1 - 0x38;
    *(uint32_t*)v22 = v12;
    uint128_t v23 = __x86_float_bits64_integer_bits64_from_signed__xmm2(mxcsr=v13, xmm2=0, src=v6 - v7 - 1);
    uint64_t v24 = v1 - 0x18;
    *(uint64_t*)v24 = v23;
    uint64_t v25 = v7;
    while ((int64_t)v6 > (int64_t)v25) {
        if ((int64_t)v25 >= 0 && (int64_t)v11[1] > (int64_t)v25) {
            uint64_t v26 = v1 - 0x28;
            *(uint64_t*)v26 = v25;
            uint64_t v27 = v25 - v7;
            uint128_t v28 = __x86_float_bits64_integer_bits64_from_signed__xmm3(mxcsr=v13, xmm3=0, src=v27);
            v29 = __x86_float_bits64_divide__xmm3(mxcsr=v13, xmm3=v28, src=(uint64_t)v23);
            flags_t v30 = __x86_float_bits64_compare_unordered__flags(mxcsr=v13, xmm4=0, src=(uint64_t)v29);
            if (__x86_cond_be(v30)) {
                flags_t v31 = __x86_float_bits64_compare_unordered__flags(mxcsr=v13, xmm3=v29, src=(uint64_t)g_aa9838);
                if (!__x86_cond_be(v31)) v29 = (uint128_t)g_aa9838;
            } else {
                v29 = 0;
            }
            uint64_t v32 = v1 - 0x30;
            *(uint64_t*)v32 = v29;
            v33 = main_mixColor((uint32_t)v10, (uint32_t)v12, v27, v4, v7, v10, v12) /* arguments inferred */;
            uint64_t v34 = v1 - 0x3c;
            *(uint32_t*)v34 = v33;
            uint128_t v35 = (uint128_t)*(uint64_t*)v18;
            uint128_t v36 = __x86_float_bits64_subtract__xmm1(mxcsr=v13, xmm1=(uint128_t)*(uint64_t*)v19, src=(uint64_t)v35);
            uint128_t v37 = __x86_float_bits64_multiply__xmm1(mxcsr=v13, xmm1=v36, src=(uint64_t)*(uint64_t*)v32);
            v38 = __x86_float_bits64_add__xmm1(mxcsr=v13, xmm1=v37, src=(uint64_t)v35);
            uint64_t v39 = v1 - 0x10;
            *(uint64_t*)v39 = v38;
            v40 = *(uint64_t*)v16;
            v11 = *(uint64_t **)v21;
            v25 = *(uint64_t*)v26;
            v41 = *(uint64_t*)v14;
            v42 = v41;
            while (v40 > (int64_t)v41) {
                if ((int64_t)v41 >= 0) {
                    uint64_t v43 = *v11;
                    if ((int64_t)v41 < (int64_t)v43) {
                        if ((int64_t)v11[1] <= (int64_t)v25 || (v46 = v11[5], v47 = v11[6], v46 == 0)) {
                            v44 = (uint128_t)g_aa9e08;
                            v45 = (uint128_t)g_aa9708;
                        } else {
                            uint64_t v48 = v43 * v25 + v41;
                            if (v47 <= v48) {
                                runtime_panicIndex(v48, v42, v47, v41, v25, v48, v46, v47) /* arguments inferred */;
                                __no_fallthrough(); /* inferred after call */
                            }
                            uint128_t v49 = __x86_float_bits64_integer_bits32_from_signed__xmm4(mxcsr=v13, xmm4=0, src=(uint32_t)*(uint8_t*)(v46 + v48));
                            v44 = (uint128_t)g_aa9e08;
                            v45 = __x86_float_bits64_divide__xmm4(mxcsr=v13, xmm4=v49, src=(uint64_t)v44);
                        }
                        uint128_t v50 = __x86_float_bits64_multiply__xmm4(mxcsr=v13, xmm4=v45, src=(uint64_t)g_aa9760);
                        uint128_t v51 = __x86_float_bits64_add__xmm4(mxcsr=v13, xmm4=v50, src=(uint64_t)g_aa9688);
                        v52 = __x86_float_bits64_multiply__xmm4(mxcsr=v13, xmm4=v51, src=(uint64_t)v38);
                        flags_t v53 = __x86_float_bits64_compare_unordered__flags(mxcsr=v13, xmm8=(uint128_t)g_aa93b0, src=(uint64_t)v52);
                        if (!__x86_cond_ae(v53)) {
                            flags_t v54 = __x86_float_bits64_compare_unordered__flags(mxcsr=v13, xmm0=0, src=(uint64_t)v52);
                            if (__x86_cond_be(v54)) {
                                flags_t v55 = __x86_float_bits64_compare_unordered__flags(mxcsr=v13, xmm4=v52, src=(uint64_t)g_aa9838);
                                if (!__x86_cond_be(v55)) v52 = (uint128_t)g_aa9838;
                            } else {
                                v52 = 0;
                            }
                            uint64_t v56 = v1 - 0x20;
                            *(uint64_t*)v56 = v41;
                            uint128_t v57 = __x86_float_bits64_multiply__xmm4(mxcsr=v13, xmm4=v52, src=(uint64_t)v44);
                            uint64_t v58 = __x86_float_bits64_integer_bits32_to_signed_truncate__r8(mxcsr=v13, src=(uint64_t)v57);
                            main___canvas__blend(v11, v41, v25, v33, (uint32_t)v58, v58) /* arguments inferred */;
                            v33 = *(uint32_t*)v34;
                            v40 = *(uint64_t*)v16;
                            v11 = *(uint64_t **)v21;
                            v42 = *(uint64_t*)v14;
                            v25 = *(uint64_t*)v26;
                            v41 = *(uint64_t*)v56;
                            v38 = (uint128_t)*(uint64_t*)v39;
                        }
                    }
                }
                v41 = v41 + 1;
            }
            v6 = *(uint64_t*)v17;
            v7 = *(uint64_t*)v15;
            v4 = *(uint64_t*)v16;
            v10 = *(uint32_t*)v20;
            v12 = *(uint32_t*)v22;
            v23 = (uint128_t)*(uint64_t*)v24;
        }
        v25 = v25 + 1;
    }
}
