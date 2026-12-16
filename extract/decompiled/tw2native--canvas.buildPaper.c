// assumes: go_internal_amd64 at 4 calls with inferred arguments
uint64_t main___canvas__buildPaper(uint64_t rax) {
    extern uint32_t g_193bc50;
    extern uint64_t g_aa9f48, g_aa9648, g_aa94f0, g_aa9708, g_aa94b8, g_aa9838, g_aa9e08;
    uint64_t v14;
    uint128_t v33;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = mxcsr;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_7820b7 + 8);
        v1 = unknown_rsp_7820b7;
        v2 = unknown_r14_7820b7;
        v3 = unknown_rbp_7820b7;
        v5 = unknown_mxcsr_7820b7;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v6 = v1 + 8;
    *(uint64_t*)v6 = v4;
    uint64_t v7 = *(uint64_t*)v4 * *(uint64_t*)(v4 + 8);
    uint64_t v8 = v1 - 0x10;
    *(uint64_t*)v8 = v7;
    uint64_t v9 = runtime_makeslice(&g_7c35c0, v7, v7) /* arguments inferred */;
    uint64_t v10 = *(uint64_t*)v8;
    uint64_t *v11 = *(uint64_t **)v6;
    v11[6] = v11[7] = v10;
    if (g_193bc50 != 0) {
        runtime_gcWriteBarrier(v9) /* arguments inferred */;
    } else {
        v11[5] = v9;
    }
    uint64_t v12 = 0;
    while ((int64_t)v11[1] > (int64_t)v12) {
        uint64_t v13 = *v11 * v12;
        v14 = 0;
        while ((int64_t)*v11 > (int64_t)v14) {
            int64_t v15 = (uint64_t)(((__int128)(int64_t)0x4924924924924925 * (__int128)(int64_t)(v14)) >> 64);
            uint32_t v16 = (uint64_t)(v15 >> 1) * 0x165667b1 + v12 * 0x777ec18d;
            uint32_t v17 = (v16 ^ (uint32_t)((int32_t)v16 >> 13)) * 0x4bf19f61;
            uint32_t v18 = v17 ^ (uint32_t)((int32_t)v17 >> 16);
            uint128_t v19 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v5, xmm0=0, src=(uint64_t)(v18 - (uint32_t)(((uint64_t)v18 * 0xd1b71759) >> 0x2d) * 0x2710));
            uint128_t v20 = (uint128_t)g_aa9f48;
            uint128_t v21 = __x86_float_bits64_divide__xmm0(mxcsr=v5, xmm0=v19, src=(uint64_t)v20);
            uint128_t v22 = (uint128_t)g_aa9648;
            uint128_t v23 = __x86_float_bits64_subtract__xmm0(mxcsr=v5, xmm0=v21, src=(uint64_t)v22);
            uint128_t v24 = __x86_float_bits64_multiply__xmm0(mxcsr=v5, xmm0=v23, src=(uint64_t)g_aa94f0);
            uint128_t v25 = __x86_float_bits64_add__xmm0(mxcsr=v5, xmm0=v24, src=(uint64_t)g_aa9708);
            uint32_t v26 = v14 * 0x43033713 + v12 * 0xc72897eb - 0x12478ec;
            uint32_t v27 = ((uint32_t)((int32_t)v26 >> 13) ^ v26) * 0x4bf19f61;
            uint32_t v28 = v27 ^ (uint32_t)((int32_t)v27 >> 16);
            uint128_t v29 = __x86_float_bits64_integer_bits64_from_signed__xmm5(mxcsr=v5, xmm5=0, src=(uint64_t)(v28 - (uint32_t)(((uint64_t)v28 * 0xd1b71759) >> 0x2d) * 0x2710));
            uint128_t v30 = __x86_float_bits64_divide__xmm5(mxcsr=v5, xmm5=v29, src=(uint64_t)v20);
            uint128_t v31 = __x86_float_bits64_subtract__xmm5(mxcsr=v5, xmm5=v30, src=(uint64_t)v22);
            uint128_t v32 = __x86_float_bits64_multiply__xmm5(mxcsr=v5, xmm5=v31, src=(uint64_t)g_aa94b8);
            v33 = __x86_float_bits64_add__xmm0(mxcsr=v5, xmm0=v25, src=(uint64_t)v32);
            flags_t v34 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm5=0, src=(uint64_t)v33);
            if (!__x86_cond_be(v34)) v33 = 0;
            flags_t v35 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm0=v33, src=(uint64_t)g_aa9838);
            if (!__x86_cond_be(v35)) v33 = (uint128_t)g_aa9838;
            uint64_t v36 = v11[5];
            uint64_t v37 = v14 + v13;
            if (v11[6] <= v37) {
                runtime_panicIndex(v37, v12, v11[6], v13, v11, 0x5fedb8714, v36) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint128_t v38 = __x86_float_bits64_multiply__xmm0(mxcsr=v5, xmm0=v33, src=(uint64_t)g_aa9e08);
            *(uint8_t*)(v36 + v37) = __x86_float_bits64_integer_bits32_to_signed_truncate__r10(mxcsr=v5, src=(uint64_t)v38);
            v14 = v14 + 1;
        }
        v12 = v12 + 1;
    }
    return v12;
}
