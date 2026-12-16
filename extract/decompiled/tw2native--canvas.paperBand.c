struct s_783f00_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint8_t pad_20[8];
    uint64_t field_28;
    uint64_t field_30;
};
// assumes: go_internal_amd64 at 5 calls with inferred arguments; saves of rbp not shown
void main___canvas__paperBand(struct s_783f00_1 *rax, uint64_t rbx, uint64_t rcx, uint32_t rdi, uint32_t rsi) {
    uint32_t local_c, local_10, local_14, local_18;
    extern uint64_t g_aa9e08, g_aa9708, g_aa94b8, g_aa9808;
    uint64_t v1, v29, v42, v47, v51;
    v1 = ((int64_t)rbx >= 0) ? rbx : 0;
    *(uint32_t*)(rsp + 0x24) = rsi;
    uint64_t v2 = (int64_t)rcx > (int64_t)rax->field_8 ? rax->field_8 : rcx;
    uint64_t v3 = v2 - v1 - 1;
    uint128_t v4 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=mxcsr, xmm0=0, src=((int64_t)v3 < 1 ? 1 : v3));
    uint64_t v5 = rdi >> 8;
    local_c = rdi >> 8;
    uint8_t v6 = rdi >> 0x10;
    local_10 = rdi >> 0x10;
    uint64_t v7 = rsi;
    uint8_t v8 = rsi >> 8;
    local_14 = rsi >> 8;
    uint8_t v9 = rsi >> 0x10;
    local_18 = rsi >> 0x10;
    uint64_t v10 = v1;
    while ((int64_t)v10 < (int64_t)v2) {
        uint128_t v11 = __x86_float_bits64_integer_bits64_from_signed__xmm1(mxcsr=mxcsr, xmm1=0, src=v10 - v1);
        uint128_t v12 = __x86_float_bits64_divide__xmm1(mxcsr=mxcsr, xmm1=v11, src=(uint64_t)v4);
        uint128_t v13 = __x86_float_bits64_integer_bits32_from_signed__xmm2(mxcsr=mxcsr, xmm2=0, src=(uint32_t)(uint8_t)rdi);
        uint128_t v14 = __x86_float_bits64_integer_bits32_from_signed__xmm3(mxcsr=mxcsr, xmm3=0, src=(uint32_t)(uint8_t)v7);
        uint128_t v15 = __x86_float_bits64_subtract__xmm3(mxcsr=mxcsr, xmm3=v14, src=(uint64_t)v13);
        uint128_t v16 = __x86_float_bits64_multiply__xmm3(mxcsr=mxcsr, xmm3=v15, src=(uint64_t)v12);
        uint128_t v17 = __x86_float_bits64_add__xmm2(mxcsr=mxcsr, xmm2=v13, src=(uint64_t)v16);
        uint128_t v18 = __x86_float_bits64_integer_bits32_from_signed__xmm3(mxcsr=mxcsr, xmm3=0, src=(uint32_t)v8);
        uint128_t v19 = __x86_float_bits64_integer_bits32_from_signed__xmm4(mxcsr=mxcsr, xmm4=0, src=(uint32_t)(uint8_t)v5);
        uint128_t v20 = __x86_float_bits64_subtract__xmm3(mxcsr=mxcsr, xmm3=v18, src=(uint64_t)v19);
        uint128_t v21 = __x86_float_bits64_multiply__xmm3(mxcsr=mxcsr, xmm3=v20, src=(uint64_t)v12);
        uint128_t v22 = __x86_float_bits64_add__xmm4(mxcsr=mxcsr, xmm4=v19, src=(uint64_t)v21);
        uint128_t v23 = __x86_float_bits64_integer_bits32_from_signed__xmm3(mxcsr=mxcsr, xmm3=0, src=(uint32_t)v6);
        uint128_t v24 = __x86_float_bits64_integer_bits32_from_signed__xmm5(mxcsr=mxcsr, xmm5=0, src=(uint32_t)v9);
        uint128_t v25 = __x86_float_bits64_subtract__xmm5(mxcsr=mxcsr, xmm5=v24, src=(uint64_t)v23);
        uint128_t v26 = __x86_float_bits64_multiply__xmm5(mxcsr=mxcsr, xmm5=v25, src=(uint64_t)v12);
        uint128_t v27 = __x86_float_bits64_add__xmm3(mxcsr=mxcsr, xmm3=v23, src=(uint64_t)v26);
        uint64_t v28 = rax->field_0 * v10;
        v29 = 0;
        while ((int64_t)rax->field_0 > (int64_t)v29) {
            uint64_t v30 = rax->field_28;
            uint64_t v31 = v29 + v28;
            if (rax->field_30 <= v31) {
                runtime_panicIndex(v31, v28 << 2, rax->field_30, v5, v31, v30, rdi, rax->field_30, v7) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint128_t v32 = __x86_float_bits64_integer_bits32_from_signed__xmm1(mxcsr=mxcsr, xmm1=0, src=(uint32_t)*(uint8_t*)(v30 + v31));
            uint128_t v33 = (uint128_t)g_aa9e08;
            uint128_t v34 = __x86_float_bits64_divide__xmm1(mxcsr=mxcsr, xmm1=v32, src=(uint64_t)v33);
            uint128_t v35 = __x86_float_bits64_subtract__xmm1(mxcsr=mxcsr, xmm1=v34, src=(uint64_t)g_aa9708);
            uint128_t v36 = __x86_float_bits64_multiply__xmm1(mxcsr=mxcsr, xmm1=v35, src=(uint64_t)g_aa94b8);
            uint128_t v37 = __x86_float_bits64_add__xmm1(mxcsr=mxcsr, xmm1=v36, src=(uint64_t)g_aa9808);
            uint64_t v38 = (v28 << 2) + v29 * 4;
            uint128_t v39 = __x86_float_bits64_multiply__xmm1(mxcsr=mxcsr, xmm1=v37, src=(uint64_t)v17);
            flags_t v40 = __x86_float_bits64_compare_unordered__flags(mxcsr=mxcsr, xmm10=0, src=(uint64_t)v39);
            if (__x86_cond_b(v40)) {
                flags_t v41 = __x86_float_bits64_compare_unordered__flags(mxcsr=mxcsr, xmm1=v39, src=(uint64_t)v33);
                if (__x86_cond_b(v41)) {
                    v42 = __x86_float_bits64_integer_bits32_to_signed_truncate__r8(mxcsr=mxcsr, src=(uint64_t)v39);
                } else {
                    v42 = 0xffffffff;
                }
            } else {
                v42 = 0;
            }
            uint64_t v43 = rax->field_10;
            if (rax->field_18 <= v38) {
                runtime_panicIndex(v38, v28 << 2, rax->field_18, v43, v38, v42, rdi, rax->field_18, v7) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            *(uint8_t*)(v43 + v38) = v42;
            uint128_t v44 = __x86_float_bits64_multiply__xmm9(mxcsr=mxcsr, xmm9=v37, src=(uint64_t)v22);
            flags_t v45 = __x86_float_bits64_compare_unordered__flags(mxcsr=mxcsr, xmm10=0, src=(uint64_t)v44);
            if (__x86_cond_b(v45)) {
                flags_t v46 = __x86_float_bits64_compare_unordered__flags(mxcsr=mxcsr, xmm9=v44, src=(uint64_t)v33);
                if (__x86_cond_b(v46)) {
                    v47 = __x86_float_bits64_integer_bits32_to_signed_truncate__rdi(mxcsr=mxcsr, src=(uint64_t)v44);
                } else {
                    v47 = 0xffffffff;
                }
            } else {
                v47 = 0;
            }
            if (rax->field_18 <= v38 + 1) {
                runtime_panicIndex(v38 + 1, v28 << 2, rax->field_18, v47, v38, rax->field_18, rdi, rax->field_10, v38 + 1) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            *(uint8_t*)(v38 + rax->field_10 + 1) = v47;
            uint128_t v48 = __x86_float_bits64_multiply__xmm1(mxcsr=mxcsr, xmm1=v37, src=(uint64_t)v27);
            flags_t v49 = __x86_float_bits64_compare_unordered__flags(mxcsr=mxcsr, xmm10=0, src=(uint64_t)v48);
            if (__x86_cond_b(v49)) {
                flags_t v50 = __x86_float_bits64_compare_unordered__flags(mxcsr=mxcsr, xmm1=v48, src=(uint64_t)v33);
                if (__x86_cond_b(v50)) {
                    v51 = __x86_float_bits64_integer_bits32_to_signed_truncate__rdi(mxcsr=mxcsr, src=(uint64_t)v48);
                } else {
                    v51 = 0xffffffff;
                }
            } else {
                v51 = 0;
            }
            if (rax->field_18 <= v38 + 2) {
                runtime_panicIndex(v38 + 2, v28 << 2, rax->field_18, v51, v38, rax->field_18, rdi, rax->field_10, v38 + 2) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            *(uint8_t*)(v38 + rax->field_10 + 2) = v51;
            if (rax->field_18 <= v38 + 3) {
                runtime_panicIndex(v38 + 3, v28 << 2, rax->field_18, rax->field_18, v38, rax->field_10, rdi, v38 + 3, v38 + 2) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            *(uint8_t*)(v38 + rax->field_10 + 3) = 0xff;
            v29 = v29 + 1;
            v8 = local_14;
            v5 = local_c;
            v6 = local_10;
            v9 = local_18;
            v7 = *(uint32_t*)(rsp + 0x24);
        }
        v10 = v10 + 1;
    }
}
