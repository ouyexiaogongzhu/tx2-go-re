// assumes: go_internal_amd64 at 2 calls with inferred arguments
void main___canvas__inkBlot(uint64_t rax, uint64_t rbx) {
    extern uint64_t g_aa9580, g_aa9838, g_aa9c70;
    uint128_t v20;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint128_t v4 = xmm2;
    uint128_t v5 = xmm3;
    uint128_t v6 = xmm4;
    uint64_t v7 = rbx;
    uint128_t v8 = xmm1;
    uint128_t v9 = xmm0;
    uint64_t v10 = rax;
    uint64_t v11 = mxcsr;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v10;
        *(uint64_t*)(v1 + 0x10) = v9;
        *(uint64_t*)(v1 + 0x18) = v8;
        *(uint64_t*)(v1 + 0x20) = v4;
        *(uint64_t*)(v1 + 0x28) = v5;
        *(uint32_t*)(v1 + 0x30) = v7;
        *(uint64_t*)(v1 + 0x38) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v10 = *(uint64_t*)(unknown_rsp_786424 + 8);
        v9 = (uint128_t)*(uint64_t*)(unknown_rsp_786424 + 0x10);
        v8 = (uint128_t)*(uint64_t*)(unknown_rsp_786424 + 0x18);
        v4 = (uint128_t)*(uint64_t*)(unknown_rsp_786424 + 0x20);
        v5 = (uint128_t)*(uint64_t*)(unknown_rsp_786424 + 0x28);
        v7 = *(uint32_t*)(unknown_rsp_786424 + 0x30);
        v6 = (uint128_t)*(uint64_t*)(unknown_rsp_786424 + 0x38);
        v1 = unknown_rsp_786424;
        v2 = unknown_r14_786424;
        v3 = unknown_rbp_786424;
        v11 = unknown_mxcsr_786424;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 0x20) = v4;
    *(uint64_t*)(v1 + 0x28) = v5;
    uint64_t v12 = v1 + 0x38;
    *(uint64_t*)v12 = v6;
    uint64_t v13 = v1 - 0x2c;
    *(uint32_t*)v13 = v7;
    *(uint64_t*)(v1 - 0x18) = v8;
    *(uint64_t*)(v1 - 0x20) = v9;
    uint64_t v14 = v1 - 0x10;
    *(uint64_t*)v14 = v10;
    uint64_t v15 = 0;
    while ((int64_t)v15 < 3) {
        uint64_t v16 = v1 - 0x28;
        *(uint64_t*)v16 = v15;
        uint128_t v17 = __x86_float_bits64_integer_bits64_from_signed__xmm5(mxcsr=v11, xmm5=0, src=v15);
        uint128_t v18 = __x86_float_bits64_multiply__xmm5(mxcsr=v11, xmm5=v17, src=(uint64_t)g_aa9580);
        uint128_t v19 = __x86_float_bits64_subtract__xmm7(mxcsr=v11, xmm7=(uint128_t)g_aa9838, src=(uint64_t)v18);
        v20 = __x86_float_bits64_divide__xmm4(mxcsr=v11, xmm4=v6, src=(uint64_t)v19);
        flags_t v21 = __x86_float_bits64_compare_unordered__flags(mxcsr=v11, xmm8=0, src=(uint64_t)v20);
        if (__x86_cond_be(v21)) {
            flags_t v22 = __x86_float_bits64_compare_unordered__flags(mxcsr=v11, xmm4=v20, src=(uint64_t)g_aa9838);
            if (!__x86_cond_be(v22)) v20 = (uint128_t)g_aa9838;
        } else {
            v20 = 0;
        }
        uint128_t v23 = __x86_float_bits64_multiply__xmm4(mxcsr=v11, xmm4=v20, src=(uint64_t)g_aa9c70);
        uint64_t v24 = __x86_float_bits64_integer_bits32_to_signed_truncate__rcx(mxcsr=v11, src=(uint64_t)v23);
        main___canvas__ellipse(v10, v7, v24) /* arguments inferred */;
        v15 = *(uint64_t*)v16 + 1;
        v10 = *(uint64_t*)v14;
        v7 = *(uint32_t*)v13;
        v6 = (uint128_t)*(uint64_t*)v12;
    }
}
