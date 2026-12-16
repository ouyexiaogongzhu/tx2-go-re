// assumes: go_internal_amd64 at 4 calls with inferred arguments
void main_paintMaskGrad(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8, uint64_t r9, uint64_t r10, uint64_t r11) {
    extern uint64_t g_aa9e08, g_aa93b0;
    uint32_t v29;
    uint64_t v31, v32, v34, v35;
    uint128_t v33, v43;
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
    uint64_t v11 = rax;
    uint64_t v12 = r11;
    uint64_t v13 = r8;
    uint64_t v14 = mxcsr;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 0x10) = v11;
        *(uint64_t*)(v1 + 0x18) = v4;
        *(uint64_t*)(v1 + 0x20) = v5;
        *(uint64_t*)(v1 + 0x28) = v10;
        *(uint64_t*)(v1 + 0x30) = v9;
        *(uint64_t*)(v1 + 0x38) = v13;
        *(uint64_t*)(v1 + 0x40) = v6;
        *(uint64_t*)(v1 + 0x48) = v7;
        *(uint32_t*)(v1 + 0x50) = v12;
        *(uint64_t*)(v1 + 0x58) = v8;
        runtime_morestack_noctxt(/* unknown arguments */);
        v11 = *(uint64_t*)(unknown_rsp_7a1519 + 0x10);
        v4 = *(uint64_t*)(unknown_rsp_7a1519 + 0x18);
        v5 = *(uint64_t*)(unknown_rsp_7a1519 + 0x20);
        v10 = *(uint64_t*)(unknown_rsp_7a1519 + 0x28);
        v9 = *(uint64_t*)(unknown_rsp_7a1519 + 0x30);
        v13 = *(uint64_t*)(unknown_rsp_7a1519 + 0x38);
        v6 = *(uint64_t*)(unknown_rsp_7a1519 + 0x40);
        v7 = *(uint64_t*)(unknown_rsp_7a1519 + 0x48);
        v12 = *(uint32_t*)(unknown_rsp_7a1519 + 0x50);
        v8 = (uint128_t)*(uint64_t*)(unknown_rsp_7a1519 + 0x58);
        v1 = unknown_rsp_7a1519;
        v2 = unknown_r14_7a1519;
        v3 = unknown_rbp_7a1519;
        v14 = unknown_mxcsr_7a1519;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v15 = v1 + 0x18;
    *(uint64_t*)v15 = v4;
    uint64_t v16 = v1 + 0x20;
    *(uint64_t*)v16 = v5;
    uint64_t v17 = v1 + 0x40;
    *(uint64_t*)v17 = v6;
    uint64_t v18 = v1 + 0x48;
    *(uint64_t*)v18 = v7;
    uint64_t v19 = v1 + 0x58;
    *(uint64_t*)v19 = v8;
    uint64_t v20 = v1 + 0x30;
    *(uint64_t*)v20 = v9;
    uint64_t v21 = v1 + 0x28;
    *(uint64_t*)v21 = v10;
    uint64_t v22 = v1 - 0x10;
    *(uint64_t*)v22 = v11;
    uint64_t v23 = v1 - 0x2c;
    *(uint32_t*)v23 = v12;
    uint64_t v24 = v7 - 1;
    uint128_t v25 = __x86_float_bits64_integer_bits64_from_signed__xmm1(mxcsr=v14, xmm1=0, src=((int64_t)v24 < 1 ? 1 : v24));
    *(uint64_t*)(v1 - 0x28) = v25;
    uint64_t v26 = 0;
    uint64_t v27 = 1;
    while ((int64_t)v7 > (int64_t)v26) {
        uint64_t v28 = v1 - 0x20;
        *(uint64_t*)v28 = v26;
        v29 = main_mixColor((uint32_t)v12, *(uint32_t*)(v1 + 8), v5, v10, v9, v27, v6, v7, v12) /* arguments inferred */;
        uint64_t v30 = v1 - 0x30;
        *(uint32_t*)v30 = v29;
        v31 = *(uint64_t*)v17;
        v32 = *(uint64_t*)v28;
        v33 = (uint128_t)*(uint64_t*)v19;
        v34 = *(uint64_t*)v21;
        v9 = *(uint64_t*)v20;
        v35 = 0;
        while ((int64_t)v31 > (int64_t)v35) {
            uint64_t v36 = v32 * v31 + v35;
            if (v9 <= v36) {
                runtime_panicIndex(v36, v35, v9, v9, v34, v32) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint8_t v37 = *(uint8_t*)(v34 + v36);
            if (v37 != 0) {
                uint128_t v38 = __x86_float_bits64_integer_bits32_from_signed__xmm2(mxcsr=v14, xmm2=0, src=(uint32_t)v37);
                uint128_t v39 = (uint128_t)g_aa9e08;
                uint128_t v40 = __x86_float_bits64_divide__xmm2(mxcsr=v14, xmm2=v38, src=(uint64_t)v39);
                uint128_t v41 = __x86_float_bits64_multiply__xmm2(mxcsr=v14, xmm2=v40, src=(uint64_t)v33);
                flags_t v42 = __x86_float_bits64_compare_unordered__flags(mxcsr=v14, xmm4=(uint128_t)g_aa93b0, src=(uint64_t)v41);
                if (!__x86_cond_ae(v42)) {
                    v43 = __x86_float_bits64_multiply__xmm2(mxcsr=v14, xmm2=v41, src=(uint64_t)v39);
                    flags_t v44 = __x86_float_bits64_compare_unordered__flags(mxcsr=v14, xmm0=0, src=(uint64_t)v43);
                    if (__x86_cond_be(v44)) {
                        flags_t v45 = __x86_float_bits64_compare_unordered__flags(mxcsr=v14, xmm2=v43, src=(uint64_t)v39);
                        if (!__x86_cond_be(v45)) v43 = (uint128_t)g_aa9e08;
                    } else {
                        v43 = 0;
                    }
                    uint64_t v46 = v1 - 0x18;
                    *(uint64_t*)v46 = v35;
                    uint64_t v47 = v35 + *(uint64_t*)v15;
                    uint64_t v48 = __x86_float_bits64_integer_bits32_to_signed_truncate__rsi(mxcsr=v14, src=(uint64_t)v43);
                    main___canvas__blend(*(uint64_t*)v22, v47, v32 + *(uint64_t*)v16, v29, v48, v32, v47, *(uint64_t*)v16) /* arguments inferred */;
                    v29 = *(uint32_t*)v30;
                    v31 = *(uint64_t*)v17;
                    v35 = *(uint64_t*)v46;
                    v34 = *(uint64_t*)v21;
                    v9 = *(uint64_t*)v20;
                    v32 = *(uint64_t*)v28;
                    v33 = (uint128_t)*(uint64_t*)v19;
                }
            }
            v35 = v35 + 1;
            v27 = v32;
        }
        v26 = v32 + 1;
        v5 = *(uint64_t*)v16;
        v10 = *(uint64_t*)v21;
        v6 = *(uint64_t*)v17;
        v7 = *(uint64_t*)v18;
        v12 = *(uint32_t*)v23;
    }
}
