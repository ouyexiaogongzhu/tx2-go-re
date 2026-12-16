struct s_7841c0_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint8_t pad_10[0x18];
    uint64_t field_28;
    uint64_t field_30;
};
// assumes: go_internal_amd64 at 3 calls with inferred arguments
void main___canvas__inkWash(struct s_7841c0_1 *rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8) {
    extern uint64_t g_aa9e08, g_aa9708, g_aa9760, g_aa9688, g_aa93b0, g_aa9838;
    uint64_t v23, v26, v27, v28;
    uint128_t v24, v25, v33;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rcx;
    uint128_t v6 = xmm0;
    uint64_t v7 = r8;
    struct s_7841c0_1 *v8 = rax;
    uint64_t v9 = rsi;
    uint64_t v10 = rdi;
    uint64_t v11 = mxcsr;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = (uint64_t)v8;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v5;
        *(uint64_t*)(v1 + 0x20) = v10;
        *(uint64_t*)(v1 + 0x28) = v9;
        *(uint32_t*)(v1 + 0x30) = v7;
        *(uint64_t*)(v1 + 0x38) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v8 = (struct s_7841c0_1 *)*(uint64_t*)(unknown_rsp_7843a0 + 8);
        v4 = *(uint64_t*)(unknown_rsp_7843a0 + 0x10);
        v5 = *(uint64_t*)(unknown_rsp_7843a0 + 0x18);
        v10 = *(uint64_t*)(unknown_rsp_7843a0 + 0x20);
        v9 = *(uint64_t*)(unknown_rsp_7843a0 + 0x28);
        v7 = *(uint32_t*)(unknown_rsp_7843a0 + 0x30);
        v6 = (uint128_t)*(uint64_t*)(unknown_rsp_7843a0 + 0x38);
        v1 = unknown_rsp_7843a0;
        v2 = unknown_r14_7843a0;
        v3 = unknown_rbp_7843a0;
        v11 = unknown_mxcsr_7843a0;
    }
    *(uint64_t*)(v1 - 8) = v3;
    if ((int64_t)v4 < 0) v4 = 0;
    if ((int64_t)v5 < 0) v5 = 0;
    uint64_t v12 = v1 + 0x38;
    *(uint64_t*)v12 = v6;
    uint64_t v13 = v1 - 0x34;
    *(uint32_t*)v13 = v7;
    uint64_t v14 = v1 + 8;
    *(uint64_t*)v14 = (uint64_t)v8;
    uint64_t v15 = v1 - 0x28;
    *(uint64_t*)v15 = v4;
    uint64_t v16 = v8->field_8;
    uint64_t v17 = (int64_t)v9 > (int64_t)v16 ? v16 : v9;
    uint64_t v18 = v1 - 0x10;
    *(uint64_t*)v18 = v17;
    uint64_t v19 = v8->field_0;
    uint64_t v20 = (int64_t)v10 > (int64_t)v19 ? v19 : v10;
    uint64_t v21 = v1 - 0x18;
    *(uint64_t*)v21 = v20;
    while ((int64_t)v5 < (int64_t)v17) {
        uint64_t v22 = v1 - 0x30;
        *(uint64_t*)v22 = v5;
        v23 = v4;
        while ((int64_t)v23 < (int64_t)v20) {
            if ((int64_t)v23 < 0 || (int64_t)v5 < 0 || (int64_t)v23 >= (int64_t)(v26 = v8->field_0) || (int64_t)v8->field_8 <= (int64_t)v5 || (v27 = v8->field_28, v28 = v8->field_30, v27 == 0)) {
                v24 = (uint128_t)g_aa9e08;
                v25 = (uint128_t)g_aa9708;
            } else {
                uint64_t v29 = v26 * v5 + v23;
                if (v28 <= v29) {
                    runtime_panicIndex(v29, v23, v28, v20, v17, v7, v29, v27, v28) /* arguments inferred */;
                    __no_fallthrough(); /* inferred after call */
                }
                uint128_t v30 = __x86_float_bits64_integer_bits32_from_signed__xmm1(mxcsr=v11, xmm1=0, src=(uint32_t)*(uint8_t*)(v27 + v29));
                v24 = (uint128_t)g_aa9e08;
                v25 = __x86_float_bits64_divide__xmm1(mxcsr=v11, xmm1=v30, src=(uint64_t)v24);
            }
            uint128_t v31 = __x86_float_bits64_multiply__xmm1(mxcsr=v11, xmm1=v25, src=(uint64_t)g_aa9760);
            uint128_t v32 = __x86_float_bits64_add__xmm1(mxcsr=v11, xmm1=v31, src=(uint64_t)g_aa9688);
            v33 = __x86_float_bits64_multiply__xmm1(mxcsr=v11, xmm1=v32, src=(uint64_t)v6);
            flags_t v34 = __x86_float_bits64_compare_unordered__flags(mxcsr=v11, xmm5=(uint128_t)g_aa93b0, src=(uint64_t)v33);
            if (!__x86_cond_ae(v34)) {
                flags_t v35 = __x86_float_bits64_compare_unordered__flags(mxcsr=v11, xmm6=0, src=(uint64_t)v33);
                if (__x86_cond_be(v35)) {
                    flags_t v36 = __x86_float_bits64_compare_unordered__flags(mxcsr=v11, xmm1=v33, src=(uint64_t)g_aa9838);
                    if (!__x86_cond_be(v36)) v33 = (uint128_t)g_aa9838;
                } else {
                    v33 = 0;
                }
                uint64_t v37 = v1 - 0x20;
                *(uint64_t*)v37 = v23;
                uint128_t v38 = __x86_float_bits64_multiply__xmm1(mxcsr=v11, xmm1=v33, src=(uint64_t)v24);
                uint64_t v39 = __x86_float_bits64_integer_bits32_to_signed_truncate__rsi(mxcsr=v11, src=(uint64_t)v38);
                main___canvas__blend(v8, v23, v5, (uint32_t)v7, v39, v7) /* arguments inferred */;
                v8 = (struct s_7841c0_1 *)*(uint64_t*)v14;
                v5 = *(uint64_t*)v22;
                v4 = *(uint64_t*)v15;
                v23 = *(uint64_t*)v37;
                v17 = *(uint64_t*)v18;
                v20 = *(uint64_t*)v21;
                v7 = *(uint32_t*)v13;
                v6 = (uint128_t)*(uint64_t*)v12;
            }
            v23 = v23 + 1;
        }
        v5 = v5 + 1;
    }
}
