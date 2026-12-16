// assumes: go_internal_amd64 at 2 calls with inferred arguments
uint64_t main___poemPen__dot(uint64_t *rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    extern uint64_t g_aa9838, g_aa93e0, g_aa9688;
    uint128_t v18;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t *v4 = rax;
    uint64_t v5 = mxcsr;
    uint64_t v6 = rdi;
    uint64_t v7 = rbx;
    uint64_t v8 = rcx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = (uint64_t)v4;
        *(uint64_t*)(v1 + 0x10) = v7;
        *(uint64_t*)(v1 + 0x18) = v8;
        *(uint64_t*)(v1 + 0x20) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t **)(unknown_rsp_7a5189 + 8);
        v7 = *(uint64_t*)(unknown_rsp_7a5189 + 0x10);
        v8 = *(uint64_t*)(unknown_rsp_7a5189 + 0x18);
        v6 = *(uint64_t*)(unknown_rsp_7a5189 + 0x20);
        v1 = unknown_rsp_7a5189;
        v2 = unknown_r14_7a5189;
        v3 = unknown_rbp_7a5189;
        v5 = unknown_mxcsr_7a5189;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint128_t v9 = __x86_float_bits64_subtract__xmm4(mxcsr=v5, xmm4=(uint128_t)v4[5], src=*(uint64_t*)((uint64_t)v4 + 0x30));
    uint64_t *v10 = v4 + 9 /* 0x48 bytes */;
    uint64_t v11 = *v10;
    uint128_t v12 = __x86_float_bits64_integer_bits64_from_signed__xmm5(mxcsr=v5, xmm5=0, src=v11);
    uint128_t v13 = __x86_float_bits64_multiply__xmm5(mxcsr=v5, xmm5=v12, src=*(uint64_t*)((uint64_t)v4 + 0x38));
    uint128_t v14 = __x86_float_bits64_subtract__xmm4(mxcsr=v5, xmm4=v9, src=(uint64_t)v13);
    flags_t v15 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm5=0, src=(uint64_t)v14);
    if (__x86_cond_b(v15)) {
        uint128_t v16 = (uint128_t)v4[8];
        flags_t v17 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm4=v14, src=(uint64_t)v16);
        if (__x86_cond_b(v17)) {
            v18 = __x86_float_bits64_divide__xmm4(mxcsr=v5, xmm4=v14, src=(uint64_t)v16);
        } else {
            v18 = (uint128_t)g_aa9838;
        }
    } else {
        v18 = 0;
    }
    *v10 = v11 + 1;
    flags_t v19 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm4=v18, src=(uint64_t)g_aa93e0);
    if (!__x86_cond_be(v19)) {
        uint64_t v20 = v1 + 0x20;
        *(uint64_t*)v20 = v6;
        main___canvas__inkDab(*v4, *(uint32_t*)(v4 + 3 /* 0x18 bytes */), 0xb, v6) /* arguments inferred */;
        v6 = *(uint64_t*)v20;
    }
    uint128_t v21 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v5, xmm0=0, src=v6);
    uint128_t v22 = __x86_float_bits64_multiply__xmm1(mxcsr=v5, xmm1=(uint128_t)g_aa9688, src=(uint64_t)v21);
    return __x86_float_bits64_integer_bits64_to_signed_truncate__rax(mxcsr=v5, src=(uint64_t)v22);
}
