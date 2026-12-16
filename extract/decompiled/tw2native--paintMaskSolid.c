// assumes: go_internal_amd64 at 3 calls with inferred arguments
void main_paintMaskSolid(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8, uint64_t r9, uint64_t r10, uint64_t r11) {
    extern uint64_t g_aa9e08, g_aa93b0;
    uint64_t v26;
    uint128_t v34;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rcx;
    uint64_t v6 = r9;
    uint64_t v7 = r10;
    uint128_t v8 = xmm0;
    uint64_t v9 = rsi;
    uint64_t v10 = rdi;
    uint64_t v11 = r11;
    uint64_t v12 = rax;
    uint64_t v13 = r8;
    uint64_t v14 = mxcsr;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v12;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v5;
        *(uint64_t*)(v1 + 0x20) = v10;
        *(uint64_t*)(v1 + 0x28) = v9;
        *(uint64_t*)(v1 + 0x30) = v13;
        *(uint64_t*)(v1 + 0x38) = v6;
        *(uint64_t*)(v1 + 0x40) = v7;
        *(uint32_t*)(v1 + 0x48) = v11;
        *(uint64_t*)(v1 + 0x50) = v8;
        runtime_morestack_noctxt(/* unknown arguments */);
        v12 = *(uint64_t*)(unknown_rsp_7a1284 + 8);
        v4 = *(uint64_t*)(unknown_rsp_7a1284 + 0x10);
        v5 = *(uint64_t*)(unknown_rsp_7a1284 + 0x18);
        v10 = *(uint64_t*)(unknown_rsp_7a1284 + 0x20);
        v9 = *(uint64_t*)(unknown_rsp_7a1284 + 0x28);
        v13 = *(uint64_t*)(unknown_rsp_7a1284 + 0x30);
        v6 = *(uint64_t*)(unknown_rsp_7a1284 + 0x38);
        v7 = *(uint64_t*)(unknown_rsp_7a1284 + 0x40);
        v11 = *(uint32_t*)(unknown_rsp_7a1284 + 0x48);
        v8 = (uint128_t)*(uint64_t*)(unknown_rsp_7a1284 + 0x50);
        v1 = unknown_rsp_7a1284;
        v2 = unknown_r14_7a1284;
        v3 = unknown_rbp_7a1284;
        v14 = unknown_mxcsr_7a1284;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v15 = v1 + 0x10;
    *(uint64_t*)v15 = v4;
    uint64_t v16 = v1 + 0x18;
    *(uint64_t*)v16 = v5;
    uint64_t v17 = v1 + 0x38;
    *(uint64_t*)v17 = v6;
    uint64_t v18 = v1 + 0x40;
    *(uint64_t*)v18 = v7;
    uint64_t v19 = v1 + 0x50;
    *(uint64_t*)v19 = v8;
    uint64_t v20 = v1 + 0x28;
    *(uint64_t*)v20 = v9;
    uint64_t v21 = v1 + 0x20;
    *(uint64_t*)v21 = v10;
    uint64_t v22 = v1 - 0x24;
    *(uint32_t*)v22 = v11;
    uint64_t v23 = v1 - 0x10;
    *(uint64_t*)v23 = v12;
    uint64_t v24 = 0;
    while ((int64_t)v7 > (int64_t)v24) {
        uint64_t v25 = v1 - 0x20;
        *(uint64_t*)v25 = v24;
        v26 = 0;
        while ((int64_t)v6 > (int64_t)v26) {
            uint64_t v27 = v24 * v6 + v26;
            if (v9 <= v27) {
                runtime_panicIndex(v27, v4, v9, v10, v9, v26, v6, v7, v11) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint8_t v28 = *(uint8_t*)(v10 + v27);
            if (v28 != 0) {
                uint128_t v29 = __x86_float_bits64_integer_bits32_from_signed__xmm1(mxcsr=v14, xmm1=0, src=(uint32_t)v28);
                uint128_t v30 = (uint128_t)g_aa9e08;
                uint128_t v31 = __x86_float_bits64_divide__xmm1(mxcsr=v14, xmm1=v29, src=(uint64_t)v30);
                uint128_t v32 = __x86_float_bits64_multiply__xmm1(mxcsr=v14, xmm1=v31, src=(uint64_t)v8);
                flags_t v33 = __x86_float_bits64_compare_unordered__flags(mxcsr=v14, xmm3=(uint128_t)g_aa93b0, src=(uint64_t)v32);
                if (!__x86_cond_ae(v33)) {
                    v34 = __x86_float_bits64_multiply__xmm1(mxcsr=v14, xmm1=v32, src=(uint64_t)v30);
                    flags_t v35 = __x86_float_bits64_compare_unordered__flags(mxcsr=v14, xmm4=0, src=(uint64_t)v34);
                    if (__x86_cond_be(v35)) {
                        flags_t v36 = __x86_float_bits64_compare_unordered__flags(mxcsr=v14, xmm1=v34, src=(uint64_t)v30);
                        if (!__x86_cond_be(v36)) v34 = (uint128_t)g_aa9e08;
                    } else {
                        v34 = 0;
                    }
                    uint64_t v37 = v1 - 0x18;
                    *(uint64_t*)v37 = v26;
                    uint64_t v38 = v24 + v5;
                    uint64_t v39 = __x86_float_bits64_integer_bits32_to_signed_truncate__rsi(mxcsr=v14, src=(uint64_t)v34);
                    main___canvas__blend(v12, v26 + v4, v38, (uint32_t)v11, v39, v26, v38, v7, v11) /* arguments inferred */;
                    v12 = *(uint64_t*)v23;
                    v5 = *(uint64_t*)v16;
                    v4 = *(uint64_t*)v15;
                    v9 = *(uint64_t*)v20;
                    v10 = *(uint64_t*)v21;
                    v26 = *(uint64_t*)v37;
                    v6 = *(uint64_t*)v17;
                    v7 = *(uint64_t*)v18;
                    v11 = *(uint32_t*)v22;
                    v24 = *(uint64_t*)v25;
                    v8 = (uint128_t)*(uint64_t*)v19;
                }
            }
            v26 = v26 + 1;
        }
        v24 = v24 + 1;
    }
}
