// assumes: go_internal_amd64 at 2 calls with inferred arguments
void main___canvas__disc(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint64_t g_aa9838, g_aa9648;
    uint64_t v39;
    uint128_t v35, v37, v48;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint128_t v4 = xmm0;
    uint128_t v5 = xmm1;
    uint128_t v6 = xmm2;
    uint8_t v7 = rcx;
    uint32_t v8 = rbx;
    uint64_t v9 = rax;
    uint64_t v10 = mxcsr;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v9;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v5;
        *(uint64_t*)(v1 + 0x20) = v6;
        *(uint32_t*)(v1 + 0x28) = v8;
        *(uint8_t*)(v1 + 0x2c) = v7;
        runtime_morestack_noctxt(/* unknown arguments */);
        v9 = *(uint64_t*)(unknown_rsp_7827a4 + 8);
        v4 = (uint128_t)*(uint64_t*)(unknown_rsp_7827a4 + 0x10);
        v5 = (uint128_t)*(uint64_t*)(unknown_rsp_7827a4 + 0x18);
        v6 = (uint128_t)*(uint64_t*)(unknown_rsp_7827a4 + 0x20);
        v8 = *(uint32_t*)(unknown_rsp_7827a4 + 0x28);
        v7 = *(uint8_t*)(unknown_rsp_7827a4 + 0x2c);
        v1 = unknown_rsp_7827a4;
        v2 = unknown_r14_7827a4;
        v3 = unknown_rbp_7827a4;
        v10 = unknown_mxcsr_7827a4;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v11 = v1 + 0x10;
    *(uint64_t*)v11 = v4;
    uint64_t v12 = v1 + 0x18;
    *(uint64_t*)v12 = v5;
    uint64_t v13 = v1 + 0x20;
    *(uint64_t*)v13 = v6;
    uint64_t v14 = v1 + 0x2c;
    *(uint8_t*)v14 = v7;
    uint64_t v15 = v1 - 0x3c;
    *(uint32_t*)v15 = v8;
    uint64_t v16 = v1 + 8;
    *(uint64_t*)v16 = v9;
    uint128_t v17 = __x86_float_bits64_subtract__xmm0(mxcsr=v10, xmm0=v4, src=(uint64_t)v6);
    uint128_t v18 = (uint128_t)g_aa9838;
    uint128_t v19 = __x86_float_bits64_subtract__xmm0(mxcsr=v10, xmm0=v17, src=(uint64_t)v18);
    uint64_t v20 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v10, src=(uint64_t)v19);
    uint64_t v21 = v1 - 0x20;
    *(uint64_t*)v21 = v20;
    uint128_t v22 = __x86_float_bits64_add__xmm2(mxcsr=v10, xmm2=v6, src=(uint64_t)v4);
    uint128_t v23 = __x86_float_bits64_add__xmm2(mxcsr=v10, xmm2=v22, src=(uint64_t)v18);
    int64_t v24 = __x86_float_bits64_integer_bits64_to_signed_truncate__r8(mxcsr=v10, src=(uint64_t)v23);
    uint64_t v25 = v1 - 0x28;
    *(uint64_t*)v25 = v24;
    uint128_t v26 = __x86_float_bits64_subtract__xmm1(mxcsr=v10, xmm1=v5, src=(uint64_t)v6);
    uint128_t v27 = __x86_float_bits64_subtract__xmm1(mxcsr=v10, xmm1=v26, src=(uint64_t)v18);
    uint64_t v28 = __x86_float_bits64_integer_bits64_to_signed_truncate__r9(mxcsr=v10, src=(uint64_t)v27);
    uint128_t v29 = __x86_float_bits64_add__xmm0(mxcsr=v10, xmm0=v6, src=(uint64_t)v5);
    uint128_t v30 = __x86_float_bits64_add__xmm0(mxcsr=v10, xmm0=v29, src=(uint64_t)v18);
    uint64_t v31 = __x86_float_bits64_integer_bits64_to_signed_truncate__r10(mxcsr=v10, src=(uint64_t)v30);
    uint64_t v32 = v1 - 0x38;
    *(uint64_t*)v32 = v31;
    while ((int64_t)v28 <= (int64_t)v31) {
        if ((int64_t)v28 >= 0 && (int64_t)*(uint64_t*)(v9 + 8) > (int64_t)v28) {
            uint64_t v33 = v1 - 0x30;
            *(uint64_t*)v33 = v28;
            uint128_t v34 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v10, xmm0=0, src=v28);
            v35 = (uint128_t)g_aa9648;
            uint128_t v36 = __x86_float_bits64_add__xmm0(mxcsr=v10, xmm0=v34, src=(uint64_t)v35);
            v37 = __x86_float_bits64_subtract__xmm0(mxcsr=v10, xmm0=v36, src=(uint64_t)v5);
            uint64_t v38 = v1 - 0x10;
            *(uint64_t*)v38 = v37;
            v39 = v20;
            while ((int64_t)v20 <= v24) {
                if ((int64_t)v20 >= 0 && (int64_t)*(uint64_t*)v9 > (int64_t)v20) {
                    uint128_t v40 = __x86_float_bits64_integer_bits64_from_signed__xmm6(mxcsr=v10, xmm6=0, src=v20);
                    uint128_t v41 = __x86_float_bits64_add__xmm6(mxcsr=v10, xmm6=v40, src=(uint64_t)v35);
                    uint128_t v42 = __x86_float_bits64_subtract__xmm6(mxcsr=v10, xmm6=v41, src=(uint64_t)v4);
                    uint128_t v43 = __x86_float_bits64_multiply__xmm6(mxcsr=v10, xmm6=v42, src=(uint64_t)v42);
                    uint128_t v44 = __x86_float_bits64_multiply__xmm0(mxcsr=v10, xmm0=v37, src=(uint64_t)v37);
                    uint128_t v45 = __x86_float_bits64_add__xmm6(mxcsr=v10, xmm6=v43, src=(uint64_t)v44);
                    uint128_t v46 = __x86_float_bits64_square_root__xmm0(mxcsr=v10, xmm0=v44, src=(uint64_t)v45);
                    uint128_t v47 = __x86_float_bits64_subtract__xmm1(mxcsr=v10, xmm1=v6, src=(uint64_t)v46);
                    v48 = __x86_float_bits64_add__xmm1(mxcsr=v10, xmm1=v47, src=(uint64_t)v35);
                    flags_t v49 = __x86_float_bits64_compare_unordered__flags(mxcsr=v10, xmm0=0, src=(uint64_t)v48);
                    if (__x86_cond_b(v49)) {
                        flags_t v50 = __x86_float_bits64_compare_unordered__flags(mxcsr=v10, xmm1=v48, src=(uint64_t)v18);
                        if (!__x86_cond_be(v50)) v48 = (uint128_t)g_aa9838;
                        uint64_t v51 = v1 - 0x18;
                        *(uint64_t*)v51 = v20;
                        uint64_t v52 = v7;
                        uint128_t v53 = __x86_float_bits64_integer_bits32_from_signed__xmm0(mxcsr=v10, xmm0=0, src=(uint32_t)v52);
                        uint128_t v54 = __x86_float_bits64_multiply__xmm1(mxcsr=v10, xmm1=v48, src=(uint64_t)v53);
                        uint64_t v55 = __x86_float_bits64_integer_bits32_to_signed_truncate__rsi(mxcsr=v10, src=(uint64_t)v54);
                        main___canvas__blend(v9, v20, v28, v8, v55, v52, v28, v31) /* arguments inferred */;
                        v9 = *(uint64_t*)v16;
                        v7 = *(uint8_t*)v14;
                        v20 = *(uint64_t*)v51;
                        v8 = *(uint32_t*)v15;
                        v39 = *(uint64_t*)v21;
                        v24 = *(uint64_t*)v25;
                        v28 = *(uint64_t*)v33;
                        v31 = *(uint64_t*)v32;
                        v37 = (uint128_t)*(uint64_t*)v38;
                        v6 = (uint128_t)*(uint64_t*)v13;
                        v5 = (uint128_t)*(uint64_t*)v12;
                        v4 = (uint128_t)*(uint64_t*)v11;
                        v18 = (uint128_t)g_aa9838;
                        v35 = (uint128_t)g_aa9648;
                    }
                }
                v20 = v20 + 1;
            }
            v20 = v39;
        }
        v28 = v28 + 1;
    }
}
