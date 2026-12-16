// assumes: go_internal_amd64 at 2 calls with inferred arguments
void main___canvas__glow(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint64_t g_aa9838;
    uint64_t v34;
    uint128_t v32;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = mxcsr;
    uint128_t v5 = xmm2;
    uint128_t v6 = xmm0;
    uint128_t v7 = xmm1;
    uint8_t v8 = rcx;
    uint32_t v9 = rbx;
    uint64_t v10 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v10;
        *(uint64_t*)(v1 + 0x10) = v6;
        *(uint64_t*)(v1 + 0x18) = v7;
        *(uint64_t*)(v1 + 0x20) = v5;
        *(uint32_t*)(v1 + 0x28) = v9;
        *(uint8_t*)(v1 + 0x2c) = v8;
        runtime_morestack_noctxt(/* unknown arguments */);
        v10 = *(uint64_t*)(unknown_rsp_78258f + 8);
        v6 = (uint128_t)*(uint64_t*)(unknown_rsp_78258f + 0x10);
        v7 = (uint128_t)*(uint64_t*)(unknown_rsp_78258f + 0x18);
        v5 = (uint128_t)*(uint64_t*)(unknown_rsp_78258f + 0x20);
        v9 = *(uint32_t*)(unknown_rsp_78258f + 0x28);
        v8 = *(uint8_t*)(unknown_rsp_78258f + 0x2c);
        v1 = unknown_rsp_78258f;
        v2 = unknown_r14_78258f;
        v3 = unknown_rbp_78258f;
        v4 = unknown_mxcsr_78258f;
    }
    *(uint64_t*)(v1 - 8) = v3;
    flags_t v11 = __x86_float_bits64_compare_unordered__flags(mxcsr=v4, xmm3=0, src=(uint64_t)v5);
    if (__x86_cond_ae(v11)) return;
    uint64_t v12 = v1 + 0x10;
    *(uint64_t*)v12 = v6;
    uint64_t v13 = v1 + 0x18;
    *(uint64_t*)v13 = v7;
    uint64_t v14 = v1 + 0x2c;
    *(uint8_t*)v14 = v8;
    uint64_t v15 = v1 - 0x44;
    *(uint32_t*)v15 = v9;
    uint64_t v16 = v1 + 8;
    *(uint64_t*)v16 = v10;
    uint128_t v17 = __x86_float_bits64_subtract__xmm0(mxcsr=v4, xmm0=v6, src=(uint64_t)v5);
    uint64_t v18 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v4, src=(uint64_t)v17);
    uint64_t v19 = v1 - 0x28;
    *(uint64_t*)v19 = v18;
    uint128_t v20 = __x86_float_bits64_add__xmm2(mxcsr=v4, xmm2=v5, src=(uint64_t)v6);
    int64_t v21 = __x86_float_bits64_integer_bits64_to_signed_truncate__r8(mxcsr=v4, src=(uint64_t)v20);
    uint64_t v22 = v1 - 0x30;
    *(uint64_t*)v22 = v21;
    uint128_t v23 = __x86_float_bits64_subtract__xmm1(mxcsr=v4, xmm1=v7, src=(uint64_t)v5);
    uint64_t v24 = __x86_float_bits64_integer_bits64_to_signed_truncate__r9(mxcsr=v4, src=(uint64_t)v23);
    uint128_t v25 = __x86_float_bits64_add__xmm0(mxcsr=v4, xmm0=v5, src=(uint64_t)v7);
    uint64_t v26 = __x86_float_bits64_integer_bits64_to_signed_truncate__r10(mxcsr=v4, src=(uint64_t)v25);
    uint64_t v27 = v1 - 0x40;
    *(uint64_t*)v27 = v26;
    uint128_t v28 = __x86_float_bits64_multiply__xmm1(mxcsr=v4, xmm1=v5, src=(uint64_t)v5);
    uint64_t v29 = v1 - 0x18;
    *(uint64_t*)v29 = v28;
    while ((int64_t)v24 <= (int64_t)v26) {
        if ((int64_t)v24 >= 0 && (int64_t)*(uint64_t*)(v10 + 8) > (int64_t)v24) {
            uint64_t v30 = v1 - 0x38;
            *(uint64_t*)v30 = v24;
            uint128_t v31 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v4, xmm0=0, src=v24);
            v32 = __x86_float_bits64_subtract__xmm0(mxcsr=v4, xmm0=v31, src=(uint64_t)v7);
            uint64_t v33 = v1 - 0x10;
            *(uint64_t*)v33 = v32;
            v34 = v18;
            while ((int64_t)v18 <= v21) {
                if ((int64_t)v18 >= 0 && (int64_t)*(uint64_t*)v10 > (int64_t)v18) {
                    uint128_t v35 = __x86_float_bits64_integer_bits64_from_signed__xmm4(mxcsr=v4, xmm4=0, src=v18);
                    uint128_t v36 = __x86_float_bits64_subtract__xmm4(mxcsr=v4, xmm4=v35, src=(uint64_t)v6);
                    uint128_t v37 = __x86_float_bits64_multiply__xmm4(mxcsr=v4, xmm4=v36, src=(uint64_t)v36);
                    uint128_t v38 = __x86_float_bits64_multiply__xmm0(mxcsr=v4, xmm0=v32, src=(uint64_t)v32);
                    uint128_t v39 = __x86_float_bits64_add__xmm4(mxcsr=v4, xmm4=v37, src=(uint64_t)v38);
                    flags_t v40 = __x86_float_bits64_compare_unordered__flags(mxcsr=v4, xmm4=v39, src=(uint64_t)v28);
                    if (__x86_cond_be(v40)) {
                        uint64_t v41 = v1 - 0x20;
                        *(uint64_t*)v41 = v18;
                        uint128_t v42 = __x86_float_bits64_divide__xmm4(mxcsr=v4, xmm4=v39, src=(uint64_t)v28);
                        uint128_t v43 = __x86_float_bits64_subtract__xmm0(mxcsr=v4, xmm0=(uint128_t)g_aa9838, src=(uint64_t)v42);
                        uint64_t v44 = v8;
                        uint128_t v45 = __x86_float_bits64_integer_bits32_from_signed__xmm2(mxcsr=v4, xmm2=0, src=(uint32_t)v44);
                        uint128_t v46 = __x86_float_bits64_multiply__xmm2(mxcsr=v4, xmm2=v45, src=(uint64_t)v43);
                        uint64_t v47 = __x86_float_bits64_integer_bits32_to_signed_truncate__rsi(mxcsr=v4, src=(uint64_t)v46);
                        main___canvas__blend(v10, v18, v24, v9, v47, v44, v24, v26) /* arguments inferred */;
                        v10 = *(uint64_t*)v16;
                        v8 = *(uint8_t*)v14;
                        v18 = *(uint64_t*)v41;
                        v9 = *(uint32_t*)v15;
                        v34 = *(uint64_t*)v19;
                        v21 = *(uint64_t*)v22;
                        v24 = *(uint64_t*)v30;
                        v26 = *(uint64_t*)v27;
                        v32 = (uint128_t)*(uint64_t*)v33;
                        v28 = (uint128_t)*(uint64_t*)v29;
                        v7 = (uint128_t)*(uint64_t*)v13;
                        v6 = (uint128_t)*(uint64_t*)v12;
                    }
                }
                v18 = v18 + 1;
            }
            v18 = v34;
        }
        v24 = v24 + 1;
    }
}
