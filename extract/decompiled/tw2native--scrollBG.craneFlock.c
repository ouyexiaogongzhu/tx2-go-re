// assumes: go_internal_amd64 at 9 calls with inferred arguments
uint64_t main___scrollBG__craneFlock(uint64_t rax, uint64_t rbx) {
    extern uint64_t g_aa9e48, g_aa9d80, g_aa9838, g_aa9590, g_aa9458, g_aa9c58, g_aa9bb0, g_aa9a98;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint128_t v4 = xmm0;
    uint128_t v5 = xmm1;
    uint128_t v6 = xmm2;
    uint64_t v7 = rbx;
    uint64_t v8 = mxcsr;
    uint64_t v9 = rax;
    while (v1 - 0xe8 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v9;
        *(uint64_t*)(v1 + 0x10) = v7;
        *(uint64_t*)(v1 + 0x18) = v4;
        *(uint64_t*)(v1 + 0x20) = v5;
        *(uint64_t*)(v1 + 0x28) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v9 = *(uint64_t*)(unknown_rsp_7912d8 + 8);
        v7 = *(uint64_t*)(unknown_rsp_7912d8 + 0x10);
        v4 = (uint128_t)*(uint64_t*)(unknown_rsp_7912d8 + 0x18);
        v5 = (uint128_t)*(uint64_t*)(unknown_rsp_7912d8 + 0x20);
        v6 = (uint128_t)*(uint64_t*)(unknown_rsp_7912d8 + 0x28);
        v1 = unknown_rsp_7912d8;
        v2 = unknown_r14_7912d8;
        v3 = unknown_rbp_7912d8;
        v8 = unknown_mxcsr_7912d8;
    }
    uint64_t v10 = v1 - 0x168;
    uint64_t v11 = v1 - 8;
    *(uint64_t*)v11 = v3;
    uint64_t v12 = v1 + 0x18;
    *(uint64_t*)v12 = v4;
    uint64_t v13 = v1 + 0x20;
    *(uint64_t*)v13 = v5;
    *(uint64_t*)(v1 + 0x28) = v6;
    uint64_t v14 = v1 - 0x10;
    *(uint64_t*)v14 = v7;
    *(uint64_t*)(v1 - 0x178) = v11;
    uint64_t v15 = sub_462ddc(v9, v7) /* arguments inferred */;
    uint128_t v16 = __x86_float_bits64_add__xmm0(mxcsr=v8, xmm0=(uint128_t)g_aa9e48, src=(uint64_t)*(uint64_t*)v12);
    uint64_t v17 = v1 - 0x128;
    *(uint64_t*)v17 = v16;
    uint64_t v18 = math_mod(v15) /* arguments inferred */;
    uint128_t v19 = __result_xmm0();
    uint128_t v20 = (uint128_t)g_aa9d80;
    uint128_t v21 = __x86_float_bits64_subtract__xmm0(mxcsr=v8, xmm0=v19, src=(uint64_t)v20);
    uint64_t v22 = v1 - 0x118;
    *(uint64_t*)v22 = v21;
    uint128_t v23 = __x86_float_bits64_add__xmm2(mxcsr=v8, xmm2=v20, src=(uint64_t)v21);
    uint128_t v24 = __x86_float_bits64_divide__xmm2(mxcsr=v8, xmm2=v23, src=(uint64_t)*(uint64_t*)v17);
    flags_t v25 = __x86_float_bits64_compare_unordered__flags(mxcsr=v8, xmm3=0, src=(uint64_t)v24);
    if (__x86_cond_be(v25)) {
        flags_t v26 = __x86_float_bits64_compare_unordered__flags(mxcsr=v8, xmm2=v24, src=(uint64_t)g_aa9838);
    }
    uint64_t v27 = math_pow(v18) /* arguments inferred */;
    uint64_t v28 = math_sin(v27) /* arguments inferred */;
    math_pow(v28) /* arguments inferred */;
    uint128_t v29 = __result_xmm0();
    uint128_t v30 = __x86_float_bits64_multiply__xmm2(mxcsr=v8, xmm2=(uint128_t)g_aa9590, src=(uint64_t)v29);
    uint128_t v31 = __x86_float_bits64_add__xmm3(mxcsr=v8, xmm3=(uint128_t)g_aa9458, src=(uint64_t)v30);
    uint128_t v32 = __x86_float_bits64_multiply__xmm3(mxcsr=v8, xmm3=v31, src=(uint64_t)*(uint64_t*)v13);
    *(uint64_t*)(v1 - 0x120) = v32;
    uint64_t v33 = 0;
    while ((int64_t)v33 < 7) {
        uint64_t v34 = v1 - 0x110;
        *(uint64_t*)v34 = v33;
        uint64_t v35 = v33 << 5;
        uint64_t v36 = v1 - 0xf8;
        *(uint64_t*)v36 = v35;
        *(uint64_t*)(v1 - 0x100) = *(uint64_t*)(v10 + v35 + 0x78);
        math_sin(v35) /* arguments inferred */;
        uint128_t v37 = __result_xmm0();
        *(uint64_t*)(v1 - 0x130) = v37;
        *(uint64_t*)(v1 - 0x108) = *(uint64_t*)(v10 + *(uint64_t*)v36 + 0x80);
        math_mod(*(uint64_t*)v36) /* arguments inferred */;
        main_crane(*(uint64_t*)v14) /* arguments inferred */;
        v33 = *(uint64_t*)v34 + 1;
    }
    uint128_t v38 = __x86_float_bits64_subtract__xmm0(mxcsr=v8, xmm0=(uint128_t)*(uint64_t*)v22, src=(uint64_t)g_aa9c58);
    uint128_t v39 = __x86_float_bits64_subtract__xmm0(mxcsr=v8, xmm0=v38, src=(uint64_t)g_aa9bb0);
    uint128_t v40 = __x86_float_bits64_subtract__xmm0(mxcsr=v8, xmm0=v39, src=(uint64_t)g_aa9a98);
    return __x86_float_bits64_integer_bits64_to_signed_truncate__rax(mxcsr=v8, src=(uint64_t)v40);
}
