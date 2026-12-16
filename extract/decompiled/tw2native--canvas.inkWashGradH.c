struct s_7843e0_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint8_t pad_10[0x18];
    uint64_t field_28;
    uint64_t field_30;
};
// assumes: go_internal_amd64 at 4 calls with inferred arguments
void main___canvas__inkWashGradH(struct s_7843e0_1 *rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8, uint64_t r9) {
    extern uint64_t g_aa9e08, g_aa9708, g_aa9760, g_aa9688, g_aa93b0, g_aa9838;
    uint64_t v25, v26, v31, v32;
    uint128_t v30, v45;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdi;
    uint64_t v5 = rbx;
    uint64_t v6 = rsi;
    uint64_t v7 = rcx;
    uint128_t v8 = xmm0;
    uint128_t v9 = xmm1;
    uint64_t v10 = r8;
    struct s_7843e0_1 *v11 = rax;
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
        v11 = (struct s_7843e0_1 *)*(uint64_t*)(unknown_rsp_784635 + 8);
        v5 = *(uint64_t*)(unknown_rsp_784635 + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_784635 + 0x18);
        v4 = *(uint64_t*)(unknown_rsp_784635 + 0x20);
        v6 = *(uint64_t*)(unknown_rsp_784635 + 0x28);
        v10 = *(uint32_t*)(unknown_rsp_784635 + 0x30);
        v12 = *(uint32_t*)(unknown_rsp_784635 + 0x34);
        v8 = (uint128_t)*(uint64_t*)(unknown_rsp_784635 + 0x38);
        v9 = (uint128_t)*(uint64_t*)(unknown_rsp_784635 + 0x40);
        v1 = unknown_rsp_784635;
        v2 = unknown_r14_784635;
        v3 = unknown_rbp_784635;
        v13 = unknown_mxcsr_784635;
    }
    *(uint64_t*)(v1 - 8) = v3;
    if ((int64_t)v4 <= (int64_t)v5 || (int64_t)v6 <= (int64_t)v7) return;
    uint64_t v14 = v1 + 0x10;
    *(uint64_t*)v14 = v5;
    uint64_t v15 = v1 + 0x20;
    *(uint64_t*)v15 = v4;
    uint64_t v16 = v1 + 0x28;
    *(uint64_t*)v16 = v6;
    uint64_t v17 = v1 + 0x38;
    *(uint64_t*)v17 = v8;
    uint64_t v18 = v1 + 0x40;
    *(uint64_t*)v18 = v9;
    uint64_t v19 = v1 - 0x2c;
    *(uint32_t*)v19 = v10;
    uint64_t v20 = v1 + 8;
    *(uint64_t*)v20 = (uint64_t)v11;
    uint64_t v21 = v1 - 0x30;
    *(uint32_t*)v21 = v12;
    uint128_t v22 = __x86_float_bits64_integer_bits64_from_signed__xmm2(mxcsr=v13, xmm2=0, src=v4 - v5 - 1);
    uint64_t v23 = v1 - 0x20;
    *(uint64_t*)v23 = v22;
    while ((int64_t)v6 > (int64_t)v7) {
        if ((int64_t)v7 >= 0 && (int64_t)v11->field_8 > (int64_t)v7) {
            uint64_t v24 = v1 - 0x28;
            *(uint64_t*)v24 = v7;
            v25 = v5;
            while ((int64_t)v4 > (int64_t)v25) {
                if ((int64_t)v25 >= 0) {
                    v26 = v11->field_0;
                    if ((int64_t)v25 < (int64_t)v26) {
                        uint64_t v27 = v25 - v5;
                        uint128_t v28 = __x86_float_bits64_integer_bits64_from_signed__xmm3(mxcsr=v13, xmm3=0, src=v27);
                        uint128_t v29 = __x86_float_bits64_divide__xmm3(mxcsr=v13, xmm3=v28, src=(uint64_t)v22);
                        if ((int64_t)v11->field_8 <= (int64_t)v7 || (v31 = v11->field_28, v32 = v11->field_30, v31 == 0)) {
                            v30 = (uint128_t)g_aa9708;
                        } else {
                            uint64_t v33 = v26 * v7 + v25;
                            if (v32 <= v33) {
                                runtime_panicIndex(v33, v27, v32, v5, v6, v10, v12, v33, v25) /* arguments inferred */;
                                __no_fallthrough(); /* inferred after call */
                            }
                            v26 = *(uint8_t*)(v31 + v33);
                            uint128_t v34 = __x86_float_bits64_integer_bits32_from_signed__xmm4(mxcsr=v13, xmm4=0, src=(uint32_t)v26);
                            v30 = __x86_float_bits64_divide__xmm4(mxcsr=v13, xmm4=v34, src=(uint64_t)g_aa9e08);
                        }
                        uint128_t v35 = __x86_float_bits64_subtract__xmm1(mxcsr=v13, xmm1=v9, src=(uint64_t)v8);
                        uint128_t v36 = __x86_float_bits64_multiply__xmm1(mxcsr=v13, xmm1=v35, src=(uint64_t)v29);
                        uint128_t v37 = __x86_float_bits64_add__xmm1(mxcsr=v13, xmm1=v36, src=(uint64_t)v8);
                        uint128_t v38 = __x86_float_bits64_multiply__xmm4(mxcsr=v13, xmm4=v30, src=(uint64_t)g_aa9760);
                        uint128_t v39 = __x86_float_bits64_add__xmm4(mxcsr=v13, xmm4=v38, src=(uint64_t)g_aa9688);
                        uint128_t v40 = __x86_float_bits64_multiply__xmm4(mxcsr=v13, xmm4=v39, src=(uint64_t)v37);
                        flags_t v41 = __x86_float_bits64_compare_unordered__flags(mxcsr=v13, xmm1=(uint128_t)g_aa93b0, src=(uint64_t)v40);
                        if (__x86_cond_b(v41)) {
                            uint64_t v42 = v1 - 0x10;
                            *(uint64_t*)v42 = v25;
                            uint64_t v43 = v1 - 0x18;
                            *(uint64_t*)v43 = v40;
                            uint32_t v44 = main_mixColor((uint32_t)v10, (uint32_t)v12, v7, v5, v6, v10, v12, v26, v25) /* arguments inferred */;
                            v45 = (uint128_t)*(uint64_t*)v43;
                            flags_t v46 = __x86_float_bits64_compare_unordered__flags(mxcsr=v13, xmm1=0, src=(uint64_t)v45);
                            if (__x86_cond_be(v46)) {
                                flags_t v47 = __x86_float_bits64_compare_unordered__flags(mxcsr=v13, xmm2=v45, src=(uint64_t)g_aa9838);
                                if (!__x86_cond_be(v47)) v45 = (uint128_t)g_aa9838;
                            } else {
                                v45 = 0;
                            }
                            uint128_t v48 = __x86_float_bits64_multiply__xmm2(mxcsr=v13, xmm2=v45, src=(uint64_t)g_aa9e08);
                            uint64_t v49 = __x86_float_bits64_integer_bits32_to_signed_truncate__rsi(mxcsr=v13, src=(uint64_t)v48);
                            main___canvas__blend(*(uint64_t*)v20, *(uint64_t*)v42, *(uint64_t*)v24, v44, v49, v10, v12, v26, v25) /* arguments inferred */;
                            v11 = (struct s_7843e0_1 *)*(uint64_t*)v20;
                            v7 = *(uint64_t*)v24;
                            v4 = *(uint64_t*)v15;
                            v25 = *(uint64_t*)v42;
                            v6 = *(uint64_t*)v16;
                            v5 = *(uint64_t*)v14;
                            v10 = *(uint32_t*)v19;
                            v12 = *(uint32_t*)v21;
                            v8 = (uint128_t)*(uint64_t*)v17;
                            v9 = (uint128_t)*(uint64_t*)v18;
                            v22 = (uint128_t)*(uint64_t*)v23;
                        }
                    }
                }
                v25 = v25 + 1;
            }
        }
        v7 = v7 + 1;
    }
}
