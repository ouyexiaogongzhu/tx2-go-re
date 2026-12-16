// assumes: go_internal_amd64 at 5 calls with inferred arguments
uint64_t main_orchidBloom(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint64_t g_aa9998, g_aa9a18, g_aaa1b0, g_aa9e08, g_aa9e30;
    uint128_t v25;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint128_t v4 = xmm2;
    uint128_t v5 = xmm3;
    uint64_t v6 = rcx;
    uint128_t v7 = xmm1;
    uint128_t v8 = xmm0;
    uint64_t v9 = rbx;
    uint64_t v10 = rax;
    uint64_t v11 = mxcsr;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v10;
        *(uint64_t*)(v1 + 0x10) = v8;
        *(uint64_t*)(v1 + 0x18) = v7;
        *(uint64_t*)(v1 + 0x20) = v4;
        *(uint32_t*)(v1 + 0x28) = v9;
        *(uint32_t*)(v1 + 0x2c) = v6;
        *(uint64_t*)(v1 + 0x30) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v10 = *(uint64_t*)(unknown_rsp_7a3b20 + 8);
        v8 = (uint128_t)*(uint64_t*)(unknown_rsp_7a3b20 + 0x10);
        v7 = (uint128_t)*(uint64_t*)(unknown_rsp_7a3b20 + 0x18);
        v4 = (uint128_t)*(uint64_t*)(unknown_rsp_7a3b20 + 0x20);
        v9 = *(uint32_t*)(unknown_rsp_7a3b20 + 0x28);
        v6 = *(uint32_t*)(unknown_rsp_7a3b20 + 0x2c);
        v5 = (uint128_t)*(uint64_t*)(unknown_rsp_7a3b20 + 0x30);
        v1 = unknown_rsp_7a3b20;
        v2 = unknown_r14_7a3b20;
        v3 = unknown_rbp_7a3b20;
        v11 = unknown_mxcsr_7a3b20;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 0x20) = v4;
    uint64_t v12 = v1 + 0x30;
    *(uint64_t*)v12 = v5;
    uint64_t v13 = v1 - 0x2c;
    *(uint32_t*)v13 = v6;
    *(uint64_t*)(v1 + 0x18) = v7;
    *(uint64_t*)(v1 + 0x10) = v8;
    uint64_t v14 = v1 - 0x30;
    *(uint32_t*)v14 = v9;
    uint64_t v15 = v1 - 0x10;
    *(uint64_t*)v15 = v10;
    uint64_t v16 = 0;
    while ((int64_t)v16 < 5) {
        uint64_t v17 = v1 - 0x20;
        *(uint64_t*)v17 = v16;
        uint128_t v18 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v11, xmm0=0, src=v16);
        uint128_t v19 = __x86_float_bits64_add__xmm0(mxcsr=v11, xmm0=v18, src=(uint64_t)v18);
        uint128_t v20 = __x86_float_bits64_multiply__xmm0(mxcsr=v11, xmm0=v19, src=(uint64_t)g_aa9998);
        uint128_t v21 = __x86_float_bits64_divide__xmm0(mxcsr=v11, xmm0=v20, src=(uint64_t)g_aa9a18);
        uint128_t v22 = __x86_float_bits64_add__xmm0(mxcsr=v11, xmm0=v21, src=(uint64_t)g_aaa1b0);
        *(uint64_t*)(v1 - 0x18) = v22;
        uint64_t v23 = math_cos(v10, v9, v6) /* arguments inferred */;
        uint128_t v24 = __result_xmm0();
        *(uint64_t*)(v1 - 0x28) = v24;
        math_sin(v23) /* arguments inferred */;
        v25 = __x86_float_bits64_multiply__xmm3(mxcsr=v11, xmm3=(uint128_t)g_aa9e08, src=(uint64_t)*(uint64_t*)v12);
        flags_t v26 = __x86_float_bits64_compare_unordered__flags(mxcsr=v11, xmm5=0, src=(uint64_t)v25);
        if (__x86_cond_be(v26)) {
            flags_t v27 = __x86_float_bits64_compare_unordered__flags(mxcsr=v11, xmm3=v25, src=(uint64_t)g_aa9e08);
            if (!__x86_cond_be(v27)) v25 = (uint128_t)g_aa9e08;
        } else {
            v25 = 0;
        }
        uint64_t v28 = __x86_float_bits64_integer_bits32_to_signed_truncate__rcx(mxcsr=v11, src=(uint64_t)v25);
        main___canvas__ellipse(*(uint64_t*)v15, *(uint32_t*)v14, v28) /* arguments inferred */;
        v16 = *(uint64_t*)v17 + 1;
        v10 = *(uint64_t*)v15;
        v6 = *(uint32_t*)v13;
        v9 = *(uint32_t*)v14;
        v5 = (uint128_t)*(uint64_t*)v12;
    }
    uint128_t v29 = __x86_float_bits64_multiply__xmm4(mxcsr=v11, xmm4=(uint128_t)g_aa9e30, src=(uint64_t)v5);
    flags_t v30 = __x86_float_bits64_compare_unordered__flags(mxcsr=v11, xmm3=0, src=(uint64_t)v29);
    if (!__x86_cond_be(v30)) {
        v29 = 0;
    } else {
        flags_t v31 = __x86_float_bits64_compare_unordered__flags(mxcsr=v11, xmm4=v29, src=(uint64_t)g_aa9e08);
        if (!__x86_cond_be(v31)) v29 = (uint128_t)g_aa9e08;
    }
    uint32_t v32 = __x86_float_bits64_integer_bits32_to_signed_truncate__rdx(mxcsr=v11, src=(uint64_t)v29);
    return main___canvas__disc(v10, (uint32_t)v6, v32) /* arguments inferred */;
}
