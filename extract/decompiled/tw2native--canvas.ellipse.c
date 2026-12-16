// assumes: go_internal_amd64 at 3 calls with inferred arguments
void main___canvas__ellipse(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint64_t g_aa9838, g_aa9648;
    uint64_t v44;
    uint128_t v55;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = mxcsr;
    uint128_t v5 = xmm2;
    uint128_t v6 = xmm3;
    uint128_t v7 = xmm0;
    uint128_t v8 = xmm1;
    uint64_t v9 = rcx;
    uint64_t v10 = rbx;
    uint64_t v11 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v11;
        *(uint64_t*)(v1 + 0x10) = v7;
        *(uint64_t*)(v1 + 0x18) = v8;
        *(uint64_t*)(v1 + 0x20) = v5;
        *(uint64_t*)(v1 + 0x28) = v6;
        *(uint32_t*)(v1 + 0x30) = v10;
        *(uint8_t*)(v1 + 0x34) = v9;
        runtime_morestack_noctxt(/* unknown arguments */);
        v11 = *(uint64_t*)(unknown_rsp_782ac0 + 8);
        v7 = (uint128_t)*(uint64_t*)(unknown_rsp_782ac0 + 0x10);
        v8 = (uint128_t)*(uint64_t*)(unknown_rsp_782ac0 + 0x18);
        v5 = (uint128_t)*(uint64_t*)(unknown_rsp_782ac0 + 0x20);
        v6 = (uint128_t)*(uint64_t*)(unknown_rsp_782ac0 + 0x28);
        v10 = *(uint32_t*)(unknown_rsp_782ac0 + 0x30);
        v9 = *(uint8_t*)(unknown_rsp_782ac0 + 0x34);
        v1 = unknown_rsp_782ac0;
        v2 = unknown_r14_782ac0;
        v3 = unknown_rbp_782ac0;
        v4 = unknown_mxcsr_782ac0;
    }
    uint64_t v12 = v1 - 0x60;
    *(uint64_t*)(v1 - 8) = v3;
    flags_t v13 = __x86_float_bits64_compare_unordered__flags(mxcsr=v4, xmm4=0, src=(uint64_t)v5);
    if (__x86_cond_ae(v13)) return;
    flags_t v14 = __x86_float_bits64_compare_unordered__flags(mxcsr=v4, xmm4=0, src=(uint64_t)v6);
    if (__x86_cond_ae(v14)) return;
    uint64_t v15 = v1 + 0x10;
    *(uint64_t*)v15 = v7;
    uint64_t v16 = v1 + 0x18;
    *(uint64_t*)v16 = v8;
    uint64_t v17 = v1 + 0x34;
    *(uint8_t*)v17 = v9;
    uint64_t v18 = v1 + 0x20;
    *(uint64_t*)v18 = v5;
    uint64_t v19 = v1 - 0x3c;
    *(uint32_t*)v19 = v10;
    uint64_t v20 = v1 + 8;
    *(uint64_t*)v20 = v11;
    uint64_t v21 = v1 + 0x28;
    *(uint64_t*)v21 = v6;
    uint128_t v22 = __x86_float_bits64_subtract__xmm0(mxcsr=v4, xmm0=v7, src=(uint64_t)v5);
    uint128_t v23 = (uint128_t)g_aa9838;
    uint128_t v24 = __x86_float_bits64_subtract__xmm0(mxcsr=v4, xmm0=v22, src=(uint64_t)v23);
    uint64_t v25 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v4, src=(uint64_t)v24);
    uint64_t v26 = v1 - 0x20;
    *(uint64_t*)v26 = v25;
    uint128_t v27 = __x86_float_bits64_add__xmm2(mxcsr=v4, xmm2=v5, src=(uint64_t)v7);
    uint128_t v28 = __x86_float_bits64_add__xmm2(mxcsr=v4, xmm2=v27, src=(uint64_t)v23);
    uint64_t v29 = __x86_float_bits64_integer_bits64_to_signed_truncate__rsi(mxcsr=v4, src=(uint64_t)v28);
    uint64_t v30 = v1 - 0x28;
    *(uint64_t*)v30 = v29;
    uint128_t v31 = __x86_float_bits64_subtract__xmm1(mxcsr=v4, xmm1=v8, src=(uint64_t)v6);
    uint128_t v32 = __x86_float_bits64_subtract__xmm1(mxcsr=v4, xmm1=v31, src=(uint64_t)v23);
    uint64_t v33 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdi(mxcsr=v4, src=(uint64_t)v32);
    uint128_t v34 = __x86_float_bits64_add__xmm3(mxcsr=v4, xmm3=v6, src=(uint64_t)v8);
    uint128_t v35 = __x86_float_bits64_add__xmm3(mxcsr=v4, xmm3=v34, src=(uint64_t)v23);
    uint64_t v36 = __x86_float_bits64_integer_bits64_to_signed_truncate__r8(mxcsr=v4, src=(uint64_t)v35);
    uint64_t v37 = v1 - 0x38;
    *(uint64_t*)v37 = v36;
    while ((int64_t)v33 <= (int64_t)v36) {
        if ((int64_t)v33 >= 0 && (int64_t)*(uint64_t*)(v11 + 8) > (int64_t)v33) {
            uint64_t v38 = v1 - 0x30;
            *(uint64_t*)v38 = v33;
            uint128_t v39 = __x86_float_bits64_integer_bits64_from_signed__xmm3(mxcsr=v4, xmm3=0, src=v33);
            uint128_t v40 = __x86_float_bits64_add__xmm3(mxcsr=v4, xmm3=v39, src=(uint64_t)g_aa9648);
            uint128_t v41 = __x86_float_bits64_subtract__xmm3(mxcsr=v4, xmm3=v40, src=(uint64_t)v8);
            uint128_t v42 = __x86_float_bits64_divide__xmm3(mxcsr=v4, xmm3=v41, src=(uint64_t)v6);
            uint64_t v43 = v1 - 0x10;
            *(uint64_t*)v43 = v42;
            v44 = v25;
            while ((int64_t)v25 <= (int64_t)v29) {
                if ((int64_t)v25 >= 0 && (int64_t)*(uint64_t*)v11 > (int64_t)v25) {
                    uint64_t v45 = v1 - 0x18;
                    *(uint64_t*)v45 = v25;
                    *(uint64_t*)v12 = v5;
                    *(uint64_t*)(v1 - 0x58) = v6;
                    math_archMin(v11, v10, v9, v33, v29, v36, v44) /* arguments inferred */;
                    v25 = *(uint64_t*)v45;
                    uint128_t v46 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v4, xmm0=0, src=v25);
                    uint128_t v47 = __x86_float_bits64_add__xmm0(mxcsr=v4, xmm0=v46, src=(uint64_t)g_aa9648);
                    uint128_t v48 = __x86_float_bits64_subtract__xmm0(mxcsr=v4, xmm0=v47, src=(uint64_t)*(uint64_t*)v15);
                    v5 = (uint128_t)*(uint64_t*)v18;
                    uint128_t v49 = __x86_float_bits64_divide__xmm0(mxcsr=v4, xmm0=v48, src=(uint64_t)v5);
                    uint128_t v50 = __x86_float_bits64_multiply__xmm0(mxcsr=v4, xmm0=v49, src=(uint64_t)v49);
                    uint128_t v51 = __x86_float_bits64_multiply__xmm4(mxcsr=v4, xmm4=(uint128_t)*(uint64_t*)v43, src=(uint64_t)*(uint64_t*)v43);
                    uint128_t v52 = __x86_float_bits64_add__xmm0(mxcsr=v4, xmm0=v50, src=(uint64_t)v51);
                    uint128_t v53 = __x86_float_bits64_square_root__xmm0(mxcsr=v4, xmm0=v52, src=(uint64_t)v52);
                    uint128_t v54 = __x86_float_bits64_subtract__xmm4(mxcsr=v4, xmm4=(uint128_t)g_aa9838, src=(uint64_t)v53);
                    v55 = __x86_float_bits64_multiply__xmm4(mxcsr=v4, xmm4=v54, src=*(uint64_t*)(v12 + 0x10));
                    flags_t v56 = __x86_float_bits64_compare_unordered__flags(mxcsr=v4, xmm0=0, src=(uint64_t)v55);
                    if (__x86_cond_b(v56)) {
                        flags_t v57 = __x86_float_bits64_compare_unordered__flags(mxcsr=v4, xmm4=v55, src=(uint64_t)g_aa9838);
                        if (!__x86_cond_be(v57)) v55 = (uint128_t)g_aa9838;
                        uint64_t v58 = *(uint8_t*)v17;
                        uint128_t v59 = __x86_float_bits64_integer_bits32_from_signed__xmm0(mxcsr=v4, xmm0=0, src=(uint32_t)v58);
                        uint128_t v60 = __x86_float_bits64_multiply__xmm4(mxcsr=v4, xmm4=v55, src=(uint64_t)v59);
                        uint64_t v61 = __x86_float_bits64_integer_bits32_to_signed_truncate__rsi(mxcsr=v4, src=(uint64_t)v60);
                        main___canvas__blend(*(uint64_t*)v20, v25, *(uint64_t*)v38, *(uint32_t*)v19, v61, v58) /* arguments inferred */;
                        v11 = *(uint64_t*)v20;
                        v9 = *(uint8_t*)v17;
                        v25 = *(uint64_t*)v45;
                        v10 = *(uint32_t*)v19;
                        v29 = *(uint64_t*)v30;
                        v33 = *(uint64_t*)v38;
                        v36 = *(uint64_t*)v37;
                        v44 = *(uint64_t*)v26;
                        v5 = (uint128_t)*(uint64_t*)v18;
                        v6 = (uint128_t)*(uint64_t*)v21;
                        v8 = (uint128_t)*(uint64_t*)v16;
                    } else {
                        v11 = *(uint64_t*)v20;
                        v9 = *(uint8_t*)v17;
                        v10 = *(uint32_t*)v19;
                        v29 = *(uint64_t*)v30;
                        v33 = *(uint64_t*)v38;
                        v36 = *(uint64_t*)v37;
                        v44 = *(uint64_t*)v26;
                        v6 = (uint128_t)*(uint64_t*)v21;
                        v8 = (uint128_t)*(uint64_t*)v16;
                    }
                }
                v25 = v25 + 1;
            }
            v25 = v44;
        }
        v33 = v33 + 1;
    }
}
