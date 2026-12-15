// assumes: go_internal_amd64 at 4 calls with inferred arguments
/*double*/ uint64_t tx2_internal_worldclock_ElapsedGameSeconds(uint64_t rax) {
    extern uint64_t g_100f5e8, g_100f7d0;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint128_t v5 = xmm0;
    uint64_t v6 = mxcsr;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = (uint128_t)*(uint64_t*)(unknown_rsp_82196d + 8);
        v4 = *(uint64_t*)(unknown_rsp_82196d + 0x10);
        v1 = unknown_rsp_82196d;
        v2 = unknown_r14_82196d;
        v3 = unknown_rbp_82196d;
        v6 = unknown_mxcsr_82196d;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v7 = v1 - 0x10;
    *(uint64_t*)v7 = v4;
    tx2_internal_worldclock_effectiveRate(v4) /* arguments inferred */;
    uint128_t v8 = __result_xmm0();
    uint64_t v9 = v1 - 0x20;
    *(uint64_t*)v9 = v8;
    uint64_t v10 = tx2_internal_worldclock_nowMs(*(uint64_t*)v7) /* arguments inferred */;
    uint64_t v11 = v1 - 0x18;
    *(uint64_t*)v11 = v10;
    uint64_t v12 = tx2_internal_worldclock_StartMs(v10) /* arguments inferred */;
    uint128_t v13 = __x86_float_bits64_integer_bits64_from_signed__xmm1(mxcsr=v6, xmm1=0, src=*(uint64_t*)v11 - v12);
    uint128_t v14 = __x86_float_bits64_divide__xmm1(mxcsr=v6, xmm1=v13, src=(uint64_t)g_100f5e8);
    flags_t v15 = __x86_float_bits64_compare_unordered__flags(mxcsr=v6, xmm2=0, src=(uint64_t)v14);
    if (!__x86_cond_be(v15)) v14 = 0;
    uint128_t v16 = __x86_float_bits64_multiply__xmm0(mxcsr=v6, xmm0=(uint128_t)*(uint64_t*)v9, src=(uint64_t)v14);
    uint128_t v17 = (uint128_t)g_100f7d0;
    uint128_t v18 = __x86_float_bits64_divide__xmm0(mxcsr=v6, xmm0=v16, src=(uint64_t)v17);
    uint64_t v19 = __x86_float_bits64_integer_bits64_to_signed_truncate__rax(mxcsr=v6, src=(uint64_t)v18);
    uint128_t v20 = __x86_float_bits64_integer_bits64_from_signed__xmm3(mxcsr=v6, xmm3=0, src=v19);
    uint128_t v21 = __x86_float_bits64_multiply__xmm1(mxcsr=v6, xmm1=v17, src=(uint64_t)v20);
    return /*double*/ (uint64_t)__x86_float_bits64_subtract__xmm2(mxcsr=v6, xmm2=v16, src=(uint64_t)v21);
}
