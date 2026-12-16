// assumes: go_internal_amd64 at 2 calls with inferred arguments
/*double*/ uint64_t main_spTime(uint64_t rax) {
    extern uint64_t g_aa9838, g_aa9398;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = mxcsr;
    uint128_t v6 = xmm0;
    uint128_t v7 = xmm1;
    uint128_t v8 = xmm2;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v6;
        *(uint8_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v7;
        *(uint64_t*)(v1 + 0x20) = v8;
        runtime_morestack_noctxt(/* unknown arguments */);
        v6 = (uint128_t)*(uint64_t*)(unknown_rsp_799a35 + 8);
        v4 = *(uint8_t*)(unknown_rsp_799a35 + 0x10);
        v7 = (uint128_t)*(uint64_t*)(unknown_rsp_799a35 + 0x18);
        v8 = (uint128_t)*(uint64_t*)(unknown_rsp_799a35 + 0x20);
        v1 = unknown_rsp_799a35;
        v2 = unknown_r14_799a35;
        v3 = unknown_rbp_799a35;
        v5 = unknown_mxcsr_799a35;
    }
    *(uint64_t*)(v1 - 8) = v3;
    if ((uint8_t)v4 == 0) {
        flags_t v9 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm2=0, src=(uint64_t)v7);
        if (!__x86_cond_be(v9)) v7 = 0;
        flags_t v10 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm1=v7, src=(uint64_t)g_aa9838);
        if (!__x86_cond_be(v10)) v7 = (uint128_t)g_aa9838;
        uint128_t v11 = __x86_float_bits64_subtract__xmm0(mxcsr=v5, xmm0=v6, src=(uint64_t)g_aa9398);
        return /*double*/ (uint64_t)__x86_float_bits64_multiply__xmm0(mxcsr=v5, xmm0=v11, src=(uint64_t)v7);
    }
    flags_t v12 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm3=0, src=(uint64_t)v6);
    if (__x86_cond_ae(v12)) return /*xmm0*/ 0;
    uint64_t v13 = v1 + 8;
    *(uint64_t*)v13 = v6;
    math_mod(v4) /* arguments inferred */;
    uint128_t v14 = __result_xmm0();
    flags_t v15 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm2=0, src=(uint64_t)v14);
    if (__x86_cond_be(v15)) return /*double*/ (uint64_t)v14;
    v14 = __x86_float_bits64_add__xmm0(mxcsr=v5, xmm0=v14, src=(uint64_t)*(uint64_t*)v13);
    return /*double*/ (uint64_t)v14;
}
