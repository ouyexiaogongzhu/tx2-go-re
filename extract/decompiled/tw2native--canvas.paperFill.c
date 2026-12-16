struct s_783c60_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint8_t pad_20[8];
    uint64_t field_28;
    uint64_t field_30;
};
// assumes: go_internal_amd64 at 5 calls with inferred arguments; saves of rbp not shown
void main___canvas__paperFill(struct s_783c60_1 *rax, uint32_t rbx, uint32_t rcx) {
    uint32_t local_c, local_10, local_14;
    extern uint64_t g_aa9e08, g_aa9708, g_aa94b8, g_aa9808;
    uint64_t v26, v39, v44, v48;
    *(uint32_t*)(rsp + 0x14) = rcx;
    uint64_t v1 = rbx >> 8;
    local_c = rbx >> 8;
    uint8_t v2 = rbx >> 0x10;
    local_10 = rbx >> 0x10;
    uint64_t v3 = rcx;
    uint8_t v4 = rcx >> 0x10;
    local_14 = rcx >> 0x10;
    uint64_t v5 = 0;
    while (true) {
        uint64_t v6 = rax->field_8;
        if ((int64_t)v5 >= (int64_t)v6) break;
        uint128_t v7 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=mxcsr, xmm0=0, src=v5);
        uint128_t v8 = __x86_float_bits64_integer_bits64_from_signed__xmm1(mxcsr=mxcsr, xmm1=0, src=((int64_t)(v6 - 1) < 1 ? 1 : v6 - 1));
        uint128_t v9 = __x86_float_bits64_divide__xmm0(mxcsr=mxcsr, xmm0=v7, src=(uint64_t)v8);
        uint128_t v10 = __x86_float_bits64_integer_bits32_from_signed__xmm1(mxcsr=mxcsr, xmm1=0, src=(uint32_t)(uint8_t)rbx);
        uint128_t v11 = __x86_float_bits64_integer_bits32_from_signed__xmm2(mxcsr=mxcsr, xmm2=0, src=(uint32_t)(uint8_t)v3);
        uint128_t v12 = __x86_float_bits64_subtract__xmm2(mxcsr=mxcsr, xmm2=v11, src=(uint64_t)v10);
        uint128_t v13 = __x86_float_bits64_multiply__xmm2(mxcsr=mxcsr, xmm2=v12, src=(uint64_t)v9);
        uint128_t v14 = __x86_float_bits64_add__xmm1(mxcsr=mxcsr, xmm1=v10, src=(uint64_t)v13);
        uint128_t v15 = __x86_float_bits64_integer_bits32_from_signed__xmm2(mxcsr=mxcsr, xmm2=0, src=(uint32_t)(uint8_t)(rcx >> 8));
        uint128_t v16 = __x86_float_bits64_integer_bits32_from_signed__xmm3(mxcsr=mxcsr, xmm3=0, src=(uint32_t)(uint8_t)v1);
        uint128_t v17 = __x86_float_bits64_subtract__xmm2(mxcsr=mxcsr, xmm2=v15, src=(uint64_t)v16);
        uint128_t v18 = __x86_float_bits64_multiply__xmm2(mxcsr=mxcsr, xmm2=v17, src=(uint64_t)v9);
        uint128_t v19 = __x86_float_bits64_add__xmm3(mxcsr=mxcsr, xmm3=v16, src=(uint64_t)v18);
        uint128_t v20 = __x86_float_bits64_integer_bits32_from_signed__xmm2(mxcsr=mxcsr, xmm2=0, src=(uint32_t)v2);
        uint128_t v21 = __x86_float_bits64_integer_bits32_from_signed__xmm4(mxcsr=mxcsr, xmm4=0, src=(uint32_t)v4);
        uint128_t v22 = __x86_float_bits64_subtract__xmm4(mxcsr=mxcsr, xmm4=v21, src=(uint64_t)v20);
        uint128_t v23 = __x86_float_bits64_multiply__xmm4(mxcsr=mxcsr, xmm4=v22, src=(uint64_t)v9);
        uint128_t v24 = __x86_float_bits64_add__xmm2(mxcsr=mxcsr, xmm2=v20, src=(uint64_t)v23);
        uint64_t v25 = rax->field_0 * v5;
        v26 = 0;
        while ((int64_t)rax->field_0 > (int64_t)v26) {
            uint64_t v27 = rax->field_28;
            uint64_t v28 = v26 + v25;
            if (rax->field_30 <= v28) {
                runtime_panicIndex(v28, v1, rax->field_30, v27, rbx, v3, v5, v25 << 2, 1) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint128_t v29 = __x86_float_bits64_integer_bits32_from_signed__xmm0(mxcsr=mxcsr, xmm0=0, src=(uint32_t)*(uint8_t*)(v27 + v28));
            uint128_t v30 = (uint128_t)g_aa9e08;
            uint128_t v31 = __x86_float_bits64_divide__xmm0(mxcsr=mxcsr, xmm0=v29, src=(uint64_t)v30);
            uint128_t v32 = __x86_float_bits64_subtract__xmm0(mxcsr=mxcsr, xmm0=v31, src=(uint64_t)g_aa9708);
            uint128_t v33 = __x86_float_bits64_multiply__xmm0(mxcsr=mxcsr, xmm0=v32, src=(uint64_t)g_aa94b8);
            uint128_t v34 = __x86_float_bits64_add__xmm0(mxcsr=mxcsr, xmm0=v33, src=(uint64_t)g_aa9808);
            uint64_t v35 = (v25 << 2) + v26 * 4;
            uint128_t v36 = __x86_float_bits64_multiply__xmm0(mxcsr=mxcsr, xmm0=v34, src=(uint64_t)v14);
            flags_t v37 = __x86_float_bits64_compare_unordered__flags(mxcsr=mxcsr, xmm9=0, src=(uint64_t)v36);
            if (__x86_cond_b(v37)) {
                flags_t v38 = __x86_float_bits64_compare_unordered__flags(mxcsr=mxcsr, xmm0=v36, src=(uint64_t)v30);
                if (__x86_cond_b(v38)) {
                    v39 = __x86_float_bits64_integer_bits32_to_signed_truncate__rdi(mxcsr=mxcsr, src=(uint64_t)v36);
                } else {
                    v39 = 0xffffffff;
                }
            } else {
                v39 = 0;
            }
            uint64_t v40 = rax->field_10;
            if (rax->field_18 <= v35) {
                runtime_panicIndex(v35, v40, rax->field_18, v39, rbx, v3, v5, v25 << 2, 1) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            *(uint8_t*)(v40 + v35) = v39;
            uint128_t v41 = __x86_float_bits64_multiply__xmm8(mxcsr=mxcsr, xmm8=v34, src=(uint64_t)v19);
            flags_t v42 = __x86_float_bits64_compare_unordered__flags(mxcsr=mxcsr, xmm9=0, src=(uint64_t)v41);
            if (__x86_cond_b(v42)) {
                flags_t v43 = __x86_float_bits64_compare_unordered__flags(mxcsr=mxcsr, xmm8=v41, src=(uint64_t)v30);
                if (__x86_cond_b(v43)) {
                    v44 = __x86_float_bits64_integer_bits32_to_signed_truncate__rbx(mxcsr=mxcsr, src=(uint64_t)v41);
                } else {
                    v44 = 0xffffffff;
                }
            } else {
                v44 = 0;
            }
            if (rax->field_18 <= v35 + 1) {
                runtime_panicIndex(v35 + 1, v44, rax->field_18, rax->field_18, rbx, v35 + 1, v5, v25 << 2, 1) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            *(uint8_t*)(v35 + rax->field_10 + 1) = v44;
            uint128_t v45 = __x86_float_bits64_multiply__xmm0(mxcsr=mxcsr, xmm0=v34, src=(uint64_t)v24);
            flags_t v46 = __x86_float_bits64_compare_unordered__flags(mxcsr=mxcsr, xmm9=0, src=(uint64_t)v45);
            if (__x86_cond_b(v46)) {
                flags_t v47 = __x86_float_bits64_compare_unordered__flags(mxcsr=mxcsr, xmm0=v45, src=(uint64_t)v30);
                if (__x86_cond_b(v47)) {
                    v48 = __x86_float_bits64_integer_bits32_to_signed_truncate__rbx(mxcsr=mxcsr, src=(uint64_t)v45);
                } else {
                    v48 = 0xffffffff;
                }
            } else {
                v48 = 0;
            }
            if (rax->field_18 <= v35 + 2) {
                runtime_panicIndex(v35 + 2, v48, rax->field_18, rax->field_18, rbx, rax->field_10, v5, v25 << 2, 1) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            *(uint8_t*)(v35 + rax->field_10 + 2) = v48;
            if (rax->field_18 <= v35 + 3) {
                runtime_panicIndex(v35 + 3, rax->field_18, rax->field_18, rax->field_10, rbx, v35 + 3, v5, v25 << 2, 1) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            *(uint8_t*)(v35 + rax->field_10 + 3) = 0xff;
            v26 = v26 + 1;
            v2 = local_10;
            v1 = local_c;
            v4 = local_14;
            v3 = *(uint32_t*)(rsp + 0x14);
        }
        v5 = v5 + 1;
    }
}
