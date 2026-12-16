struct s_7849a0_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint8_t pad_10[0x18];
    uint64_t field_28;
    uint64_t field_30;
};
// assumes: go_internal_amd64 at 3 calls with inferred arguments
void main___canvas__inkDab(struct s_7849a0_1 *rax, uint64_t rbx, uint64_t rcx) {
    extern uint64_t g_aa9688, g_aa9838, g_aa9648, g_aa9858, g_aa9f48, g_aa97d8, g_aa9500, g_aa96c8, g_aa9778, g_aa9e08, g_aa9708, g_aa96f8, g_aa93b0;
    uint64_t v42, v43, v66, v67;
    uint128_t v38, v40, v52, v56, v65, v73;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = mxcsr;
    uint128_t v5 = xmm2;
    uint128_t v6 = xmm0;
    uint128_t v7 = xmm1;
    uint128_t v8 = xmm3;
    uint64_t v9 = rcx;
    struct s_7849a0_1 *v10 = rax;
    uint64_t v11 = rbx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = (uint64_t)v10;
        *(uint64_t*)(v1 + 0x10) = v6;
        *(uint64_t*)(v1 + 0x18) = v7;
        *(uint64_t*)(v1 + 0x20) = v5;
        *(uint32_t*)(v1 + 0x28) = v11;
        *(uint64_t*)(v1 + 0x30) = v8;
        *(uint64_t*)(v1 + 0x38) = v9;
        runtime_morestack_noctxt(/* unknown arguments */);
        v10 = (struct s_7849a0_1 *)*(uint64_t*)(unknown_rsp_784d77 + 8);
        v6 = (uint128_t)*(uint64_t*)(unknown_rsp_784d77 + 0x10);
        v7 = (uint128_t)*(uint64_t*)(unknown_rsp_784d77 + 0x18);
        v5 = (uint128_t)*(uint64_t*)(unknown_rsp_784d77 + 0x20);
        v11 = *(uint32_t*)(unknown_rsp_784d77 + 0x28);
        v8 = (uint128_t)*(uint64_t*)(unknown_rsp_784d77 + 0x30);
        v9 = *(uint64_t*)(unknown_rsp_784d77 + 0x38);
        v1 = unknown_rsp_784d77;
        v2 = unknown_r14_784d77;
        v3 = unknown_rbp_784d77;
        v4 = unknown_mxcsr_784d77;
    }
    *(uint64_t*)(v1 - 8) = v3;
    flags_t v12 = __x86_float_bits64_compare_unordered__flags(mxcsr=v4, xmm4=(uint128_t)g_aa9688, src=(uint64_t)v5);
    if (!__x86_cond_be(v12)) v5 = (uint128_t)g_aa9688;
    uint64_t v13 = v1 + 0x10;
    *(uint64_t*)v13 = v6;
    uint64_t v14 = v1 + 0x18;
    *(uint64_t*)v14 = v7;
    uint64_t v15 = v1 + 0x30;
    *(uint64_t*)v15 = v8;
    uint64_t v16 = v1 + 0x38;
    *(uint64_t*)v16 = v9;
    uint64_t v17 = v1 - 0x10;
    *(uint64_t*)v17 = v5;
    uint64_t v18 = v1 + 8;
    *(uint64_t*)v18 = (uint64_t)v10;
    uint64_t v19 = v1 - 0x44;
    *(uint32_t*)v19 = v11;
    uint128_t v20 = __x86_float_bits64_subtract__xmm0(mxcsr=v4, xmm0=v6, src=(uint64_t)v5);
    uint128_t v21 = (uint128_t)g_aa9838;
    uint128_t v22 = __x86_float_bits64_subtract__xmm0(mxcsr=v4, xmm0=v20, src=(uint64_t)v21);
    uint64_t v23 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v4, src=(uint64_t)v22);
    uint64_t v24 = v1 - 0x28;
    *(uint64_t*)v24 = v23;
    uint128_t v25 = __x86_float_bits64_add__xmm2(mxcsr=v4, xmm2=v5, src=(uint64_t)v6);
    uint128_t v26 = __x86_float_bits64_add__xmm2(mxcsr=v4, xmm2=v25, src=(uint64_t)v21);
    uint64_t v27 = __x86_float_bits64_integer_bits64_to_signed_truncate__r8(mxcsr=v4, src=(uint64_t)v26);
    uint64_t v28 = v1 - 0x30;
    *(uint64_t*)v28 = v27;
    uint128_t v29 = __x86_float_bits64_subtract__xmm1(mxcsr=v4, xmm1=v7, src=(uint64_t)v5);
    uint128_t v30 = __x86_float_bits64_subtract__xmm1(mxcsr=v4, xmm1=v29, src=(uint64_t)v21);
    uint64_t v31 = __x86_float_bits64_integer_bits64_to_signed_truncate__r9(mxcsr=v4, src=(uint64_t)v30);
    uint128_t v32 = __x86_float_bits64_add__xmm0(mxcsr=v4, xmm0=v5, src=(uint64_t)v7);
    uint128_t v33 = __x86_float_bits64_add__xmm0(mxcsr=v4, xmm0=v32, src=(uint64_t)v21);
    uint64_t v34 = __x86_float_bits64_integer_bits64_to_signed_truncate__r10(mxcsr=v4, src=(uint64_t)v33);
    uint64_t v35 = v1 - 0x40;
    *(uint64_t*)v35 = v34;
    while ((int64_t)v31 <= (int64_t)v34) {
        if ((int64_t)v31 >= 0 && (int64_t)v10->field_8 > (int64_t)v31) {
            uint64_t v36 = v1 - 0x38;
            *(uint64_t*)v36 = v31;
            uint128_t v37 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v4, xmm0=0, src=v31);
            v38 = (uint128_t)g_aa9648;
            uint128_t v39 = __x86_float_bits64_add__xmm0(mxcsr=v4, xmm0=v37, src=(uint64_t)v38);
            v40 = __x86_float_bits64_subtract__xmm0(mxcsr=v4, xmm0=v39, src=(uint64_t)v7);
            uint64_t v41 = v1 - 0x18;
            *(uint64_t*)v41 = v40;
            v42 = v23;
            while ((int64_t)v23 <= (int64_t)v27) {
                if ((int64_t)v23 >= 0) {
                    v43 = v10->field_0;
                    if ((int64_t)v23 < (int64_t)v43) {
                        uint128_t v44 = __x86_float_bits64_integer_bits64_from_signed__xmm7(mxcsr=v4, xmm7=0, src=v23);
                        uint128_t v45 = __x86_float_bits64_add__xmm7(mxcsr=v4, xmm7=v44, src=(uint64_t)v38);
                        uint128_t v46 = __x86_float_bits64_subtract__xmm7(mxcsr=v4, xmm7=v45, src=(uint64_t)v6);
                        uint128_t v47 = __x86_float_bits64_multiply__xmm7(mxcsr=v4, xmm7=v46, src=(uint64_t)v46);
                        uint128_t v48 = __x86_float_bits64_multiply__xmm0(mxcsr=v4, xmm0=v40, src=(uint64_t)v40);
                        uint128_t v49 = __x86_float_bits64_add__xmm7(mxcsr=v4, xmm7=v47, src=(uint64_t)v48);
                        uint128_t v50 = __x86_float_bits64_square_root__xmm0(mxcsr=v4, xmm0=v48, src=(uint64_t)v49);
                        uint128_t v51 = __x86_float_bits64_subtract__xmm1(mxcsr=v4, xmm1=v5, src=(uint64_t)v50);
                        v52 = __x86_float_bits64_add__xmm1(mxcsr=v4, xmm1=v51, src=(uint64_t)v38);
                        flags_t v53 = __x86_float_bits64_compare_unordered__flags(mxcsr=v4, xmm0=0, src=(uint64_t)v52);
                        if (__x86_cond_b(v53)) {
                            flags_t v54 = __x86_float_bits64_compare_unordered__flags(mxcsr=v4, xmm1=v52, src=(uint64_t)v21);
                            if (!__x86_cond_be(v54)) v52 = (uint128_t)g_aa9838;
                            flags_t v55 = __x86_float_bits64_compare_unordered__flags(mxcsr=v4, xmm7=v5, src=(uint64_t)g_aa9858);
                            if (__x86_cond_be(v55)) {
                                v56 = (uint128_t)g_aa96c8;
                            } else {
                                uint64_t v57 = (v31 + (v31 + v31 * 4) * 2 + v9) * 0x27d4eb2f;
                                uint32_t v58 = (v23 + (v23 + v23 * 2) * 2 + v9) * 0x165667b1 + v57;
                                uint32_t v59 = ((uint32_t)((int32_t)v58 >> 13) ^ v58) * 0x4bf19f61;
                                uint32_t v60 = (uint32_t)((int32_t)v59 >> 16) ^ v59;
                                uint128_t v61 = __x86_float_bits64_integer_bits64_from_signed__xmm10(mxcsr=v4, xmm10=0, src=(uint64_t)(v60 - (uint32_t)(((uint64_t)v60 * 0xd1b71759) >> 0x2d) * 0x2710));
                                uint128_t v62 = __x86_float_bits64_divide__xmm10(mxcsr=v4, xmm10=v61, src=(uint64_t)g_aa9f48);
                                flags_t v63 = __x86_float_bits64_compare_unordered__flags(mxcsr=v4, xmm10=v62, src=(uint64_t)g_aa97d8);
                                if (__x86_cond_be(v63)) {
                                    flags_t v64 = __x86_float_bits64_compare_unordered__flags(mxcsr=v4, xmm10=v62, src=(uint64_t)g_aa9778);
                                    if (__x86_cond_be(v64)) {
                                        v56 = (uint128_t)g_aa96c8;
                                    } else {
                                        v56 = (uint128_t)g_aa96c8;
                                        v52 = __x86_float_bits64_multiply__xmm1(mxcsr=v4, xmm1=v52, src=(uint64_t)v56);
                                    }
                                } else {
                                    v52 = __x86_float_bits64_multiply__xmm1(mxcsr=v4, xmm1=v52, src=(uint64_t)g_aa9500);
                                    v56 = (uint128_t)g_aa96c8;
                                }
                            }
                            if ((int64_t)v10->field_8 <= (int64_t)v31 || (v66 = v10->field_28, v67 = v10->field_30, v66 == 0)) {
                                v65 = (uint128_t)g_aa9708;
                            } else {
                                uint64_t v68 = v43 * v31 + v23;
                                if (v67 <= v68) {
                                    runtime_panicIndex(v68, v11, v67) /* arguments inferred */;
                                    __no_fallthrough(); /* inferred after call */
                                }
                                v43 = *(uint8_t*)(v66 + v68);
                                uint128_t v69 = __x86_float_bits64_integer_bits32_from_signed__xmm14(mxcsr=v4, xmm14=0, src=(uint32_t)v43);
                                v65 = __x86_float_bits64_divide__xmm14(mxcsr=v4, xmm14=v69, src=(uint64_t)g_aa9e08);
                            }
                            uint128_t v70 = __x86_float_bits64_multiply__xmm1(mxcsr=v4, xmm1=v52, src=(uint64_t)v8);
                            uint128_t v71 = __x86_float_bits64_multiply__xmm14(mxcsr=v4, xmm14=v65, src=(uint64_t)g_aa96f8);
                            uint128_t v72 = __x86_float_bits64_add__xmm14(mxcsr=v4, xmm14=v71, src=(uint64_t)v56);
                            v73 = __x86_float_bits64_multiply__xmm14(mxcsr=v4, xmm14=v72, src=(uint64_t)v70);
                            flags_t v74 = __x86_float_bits64_compare_unordered__flags(mxcsr=v4, xmm1=(uint128_t)g_aa93b0, src=(uint64_t)v73);
                            if (__x86_cond_b(v74)) {
                                flags_t v75 = __x86_float_bits64_compare_unordered__flags(mxcsr=v4, xmm0=0, src=(uint64_t)v73);
                                if (__x86_cond_be(v75)) {
                                    flags_t v76 = __x86_float_bits64_compare_unordered__flags(mxcsr=v4, xmm14=v73, src=(uint64_t)v21);
                                    if (!__x86_cond_be(v76)) v73 = (uint128_t)g_aa9838;
                                } else {
                                    v73 = 0;
                                }
                                uint64_t v77 = v1 - 0x20;
                                *(uint64_t*)v77 = v23;
                                uint128_t v78 = __x86_float_bits64_multiply__xmm14(mxcsr=v4, xmm14=v73, src=(uint64_t)g_aa9e08);
                                uint64_t v79 = __x86_float_bits64_integer_bits32_to_signed_truncate__rsi(mxcsr=v4, src=(uint64_t)v78);
                                main___canvas__blend(v10, v23, v31, (uint32_t)v11, v79, v27, v31, v34, v43) /* arguments inferred */;
                                v10 = (struct s_7849a0_1 *)*(uint64_t*)v18;
                                v9 = *(uint64_t*)v16;
                                v23 = *(uint64_t*)v77;
                                v11 = *(uint32_t*)v19;
                                v42 = *(uint64_t*)v24;
                                v27 = *(uint64_t*)v28;
                                v31 = *(uint64_t*)v36;
                                v34 = *(uint64_t*)v35;
                                v40 = (uint128_t)*(uint64_t*)v41;
                                v5 = (uint128_t)*(uint64_t*)v17;
                                v7 = (uint128_t)*(uint64_t*)v14;
                                v8 = (uint128_t)*(uint64_t*)v15;
                                v6 = (uint128_t)*(uint64_t*)v13;
                                v21 = (uint128_t)g_aa9838;
                                v38 = (uint128_t)g_aa9648;
                            } else {
                                v7 = (uint128_t)*(uint64_t*)v14;
                            }
                        }
                    }
                }
                v23 = v23 + 1;
            }
            v23 = v42;
        }
        v31 = v31 + 1;
    }
}
