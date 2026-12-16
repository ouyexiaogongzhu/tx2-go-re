/*double*/ uint64_t main___spTL__at(uint128_t xmm0, uint128_t xmm1) {
    if (rax == 0) return /*xmm0*/ xmm1;
    uint64_t *v1 = *(uint64_t **)rax;
    uint64_t v2 = *(uint64_t*)(rax + 8);
    if (v2 == 0) return /*xmm0*/ xmm1;
    if (v2 == 1) return /*double*/ v1[1];
    flags_t v3 = __x86_float_bits64_compare_unordered__flags(mxcsr=mxcsr, xmm1=(uint128_t)*v1, src=(uint64_t)xmm0);
    if (__x86_cond_ae(v3)) return /*double*/ v1[1];
    uint64_t *v4 = v1 + (v2 + v2 * 2);
    uint64_t v5 = v4[-2];
    flags_t v6 = __x86_float_bits64_compare_unordered__flags(mxcsr=mxcsr, xmm0=xmm0, src=(uint64_t)v4[-3]);
    if (__x86_cond_ae(v6)) return /*double*/ v5;
    uint64_t v7 = 1;
    while ((int64_t)v7 < (int64_t)v2) {
        uint64_t *v8 = v1 + (v7 + v7 * 2);
        uint128_t v9 = (uint128_t)*v8;
        flags_t v10 = __x86_float_bits64_compare_unordered__flags(mxcsr=mxcsr, xmm2=v9, src=(uint64_t)xmm0);
        if (!__x86_cond_b(v10)) {
            uint128_t v11 = (uint128_t)v8[-3];
            uint128_t v12 = (uint128_t)v8[-2];
            uint128_t v13 = __x86_float_bits64_subtract__xmm0(mxcsr=mxcsr, xmm0=xmm0, src=(uint64_t)v11);
            uint128_t v14 = __x86_float_bits64_subtract__xmm2(mxcsr=mxcsr, xmm2=v9, src=(uint64_t)v11);
            uint128_t v15 = __x86_float_bits64_divide__xmm0(mxcsr=mxcsr, xmm0=v13, src=(uint64_t)v14);
            uint128_t v16 = __x86_float_bits64_subtract__xmm4(mxcsr=mxcsr, xmm4=(uint128_t)v8[1], src=(uint64_t)v12);
            uint128_t v17 = __x86_float_bits64_multiply__xmm0(mxcsr=mxcsr, xmm0=v15, src=(uint64_t)v16);
            return /*double*/ (uint64_t)__x86_float_bits64_add__xmm0(mxcsr=mxcsr, xmm0=v17, src=(uint64_t)v12);
        }
        v7 = v7 + 1;
    }
    return /*double*/ v5;
}
