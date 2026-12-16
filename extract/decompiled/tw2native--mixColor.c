uint64_t main_mixColor(uint128_t xmm0) {
    extern uint64_t g_aa9838;
    uint128_t v3;
    flags_t v1 = __x86_float_bits64_compare_unordered__flags(mxcsr=mxcsr, xmm1=0, src=(uint64_t)xmm0);
    if (__x86_cond_be(v1)) {
        flags_t v2 = __x86_float_bits64_compare_unordered__flags(mxcsr=mxcsr, xmm0=xmm0, src=(uint64_t)g_aa9838);
        v3 = (__x86_cond_be(v2)) ? xmm0 : (uint128_t)g_aa9838;
    } else {
        v3 = 0;
    }
    uint128_t v4 = __x86_float_bits64_integer_bits64_from_signed__xmm1(mxcsr=mxcsr, xmm1=0, src=(uint64_t)(uint8_t)((uint32_t)rax >> 0x10));
    uint128_t v5 = __x86_float_bits64_integer_bits64_from_signed__xmm2(mxcsr=mxcsr, xmm2=0, src=(uint64_t)(uint8_t)((uint32_t)rax >> 8));
    uint128_t v6 = __x86_float_bits64_integer_bits64_from_signed__xmm3(mxcsr=mxcsr, xmm3=0, src=(uint64_t)(uint8_t)rax);
    uint128_t v7 = __x86_float_bits64_integer_bits64_from_signed__xmm4(mxcsr=mxcsr, xmm4=0, src=(uint64_t)(uint8_t)((uint32_t)rbx >> 0x10));
    uint128_t v8 = __x86_float_bits64_integer_bits64_from_signed__xmm5(mxcsr=mxcsr, xmm5=0, src=(uint64_t)(uint8_t)((uint32_t)rbx >> 8));
    uint128_t v9 = __x86_float_bits64_integer_bits64_from_signed__xmm6(mxcsr=mxcsr, xmm6=0, src=(uint64_t)(uint8_t)rbx);
    uint128_t v10 = __x86_float_bits64_subtract__xmm4(mxcsr=mxcsr, xmm4=v7, src=(uint64_t)v4);
    uint128_t v11 = __x86_float_bits64_multiply__xmm4(mxcsr=mxcsr, xmm4=v10, src=(uint64_t)v3);
    uint128_t v12 = __x86_float_bits64_add__xmm1(mxcsr=mxcsr, xmm1=v4, src=(uint64_t)v11);
    uint32_t v13 = __x86_float_bits64_integer_bits64_to_signed_truncate__rax(mxcsr=mxcsr, src=(uint64_t)v12);
    uint128_t v14 = __x86_float_bits64_subtract__xmm5(mxcsr=mxcsr, xmm5=v8, src=(uint64_t)v5);
    uint128_t v15 = __x86_float_bits64_multiply__xmm5(mxcsr=mxcsr, xmm5=v14, src=(uint64_t)v3);
    uint128_t v16 = __x86_float_bits64_add__xmm2(mxcsr=mxcsr, xmm2=v5, src=(uint64_t)v15);
    uint32_t v17 = __x86_float_bits64_integer_bits64_to_signed_truncate__rcx(mxcsr=mxcsr, src=(uint64_t)v16);
    uint128_t v18 = __x86_float_bits64_subtract__xmm6(mxcsr=mxcsr, xmm6=v9, src=(uint64_t)v6);
    uint128_t v19 = __x86_float_bits64_multiply__xmm6(mxcsr=mxcsr, xmm6=v18, src=(uint64_t)v3);
    uint128_t v20 = __x86_float_bits64_add__xmm3(mxcsr=mxcsr, xmm3=v6, src=(uint64_t)v19);
    return (v13 << 0x10) | (v17 << 8) | (uint32_t)__x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=mxcsr, src=(uint64_t)v20);
}
