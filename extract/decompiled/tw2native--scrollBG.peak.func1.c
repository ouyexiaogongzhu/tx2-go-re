// assumes: go_internal_amd64 at 6 calls with inferred arguments
uint64_t main___scrollBG__peak_func1() {
    extern uint64_t g_aaa180, g_aa9838, g_aa9648;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint128_t v4 = xmm0;
    uint64_t v5 = rdx;
    uint64_t v6 = mxcsr;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack(/* unknown arguments */);
        v4 = (uint128_t)*(uint64_t*)(unknown_rsp_793d81 + 8);
        v1 = unknown_rsp_793d81;
        v2 = unknown_r14_793d81;
        v3 = unknown_rbp_793d81;
        v5 = unknown_rdx_793d81;
        v6 = unknown_mxcsr_793d81;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v7 = v1 + 8;
    *(uint64_t*)v7 = v4;
    uint64_t v8 = *(uint64_t*)(v5 + 0x18);
    uint64_t v9 = v1 - 0x28;
    *(uint64_t*)v9 = v8;
    uint64_t v10 = *(uint64_t*)(v5 + 0x30);
    uint64_t v11 = v1 - 0x40;
    *(uint64_t*)v11 = v10;
    uint64_t v12 = *(uint64_t*)(v5 + 0x48);
    uint64_t v13 = v1 - 0x38;
    *(uint64_t*)v13 = v12;
    uint64_t v14 = *(uint64_t*)(v5 + 0x10);
    uint64_t v15 = v1 - 0x10;
    *(uint64_t*)v15 = v14;
    uint64_t v16 = *(uint64_t*)(v5 + 0x28);
    uint64_t v17 = v1 - 0x20;
    *(uint64_t*)v17 = v16;
    uint64_t v18 = *(uint64_t*)(v5 + 0x40);
    uint64_t v19 = v1 - 0x18;
    *(uint64_t*)v19 = v18;
    uint64_t v20 = *(uint64_t*)(v5 + 8);
    uint64_t v21 = v1 - 0x50;
    *(uint64_t*)v21 = v20;
    uint64_t v22 = 0;
    uint128_t v23 = 0;
    while (true) {
        uint64_t v24 = v1 - 0x30;
        *(uint64_t*)v24 = v23;
        if ((int64_t)v22 >= (int64_t)v20) break;
        if (v22 >= v8) {
            runtime_panicIndex(v22, v10, v8, v14, v12, v16, v18) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint128_t v25 = __x86_float_bits64_subtract__xmm0(mxcsr=v6, xmm0=v4, src=(uint64_t)*(uint64_t*)(v14 + v22 * 8));
        if (v22 >= v10) {
            runtime_panicIndex(v22, v10, v10, v14, v12, v16, v18) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint128_t v26 = __x86_float_bits64_divide__xmm0(mxcsr=v6, xmm0=v25, src=*(uint64_t*)(v16 + v22 * 8));
        flags_t v27 = __x86_float_bits64_compare_unordered__flags(mxcsr=v6, xmm2=(uint128_t)g_aaa180, src=(uint64_t)v26);
        if (!__x86_cond_a(v27)) {
            flags_t v28 = __x86_float_bits64_compare_unordered__flags(mxcsr=v6, xmm0=v26, src=(uint64_t)g_aa9838);
            if (!__x86_cond_a(v28)) {
                uint64_t v29 = v1 - 0x48;
                *(uint64_t*)v29 = v22;
                math_cos(v22, v10, v8, v14, v12, v16, v18) /* arguments inferred */;
                uint128_t v30 = __result_xmm0();
                v22 = *(uint64_t*)v29;
                if (v22 >= *(uint64_t*)v13) {
                    runtime_panicIndex(v22) /* arguments inferred */;
                    __no_fallthrough(); /* inferred after call */
                }
                uint128_t v31 = __x86_float_bits64_multiply__xmm2(mxcsr=v6, xmm2=(uint128_t)*(uint64_t*)(*(uint64_t*)v19 + v22 * 8), src=(uint64_t)g_aa9648);
                uint128_t v32 = __x86_float_bits64_add__xmm0(mxcsr=v6, xmm0=v30, src=(uint64_t)g_aa9838);
                v23 = __x86_float_bits64_multiply__xmm0(mxcsr=v6, xmm0=v32, src=(uint64_t)v31);
                uint128_t v33 = (uint128_t)*(uint64_t*)v24;
                flags_t v34 = __x86_float_bits64_compare_unordered__flags(mxcsr=v6, xmm0=v23, src=(uint64_t)v33);
                if (!__x86_cond_a(v34)) v23 = v33;
                v8 = *(uint64_t*)v9;
                v20 = *(uint64_t*)v21;
                v10 = *(uint64_t*)v11;
                v12 = *(uint64_t*)v13;
                v14 = *(uint64_t*)v15;
                v16 = *(uint64_t*)v17;
                v18 = *(uint64_t*)v19;
                v4 = (uint128_t)*(uint64_t*)v7;
            }
        }
        v22 = v22 + 1;
    }
    uint128_t v35 = __x86_float_bits64_multiply__xmm0(mxcsr=v6, xmm0=v4, src=(uint64_t)v4);
    uint128_t v36 = __x86_float_bits64_subtract__xmm2(mxcsr=v6, xmm2=(uint128_t)g_aa9838, src=(uint64_t)v35);
    flags_t v37 = __x86_float_bits64_compare_unordered__flags(mxcsr=v6, xmm2=v36, src=(uint64_t)0);
    if (!__x86_cond_a(v37)) return v22;
    return math_pow(v22, v10, v8, v14, v12, v16, v18) /* arguments inferred */;
}
