// assumes: go_internal_amd64 at 3 calls with inferred arguments
uint64_t tx2_internal_server_nearestPortalOf(uint64_t rax, uint64_t rbx) {
    extern uint64_t g_1966978, g_1966970;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint128_t v4 = xmm0;
    uint64_t v5 = rax;
    uint64_t v6 = rbx;
    uint64_t v7 = mxcsr;
    uint128_t v8 = xmm1;
    while (v1 - 0x10 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v6;
        *(uint64_t*)(v1 + 0x18) = v4;
        *(uint64_t*)(v1 + 0x20) = v8;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_a6d480 + 8);
        v6 = *(uint64_t*)(unknown_rsp_a6d480 + 0x10);
        v4 = (uint128_t)*(uint64_t*)(unknown_rsp_a6d480 + 0x18);
        v8 = (uint128_t)*(uint64_t*)(unknown_rsp_a6d480 + 0x20);
        v1 = unknown_rsp_a6d480;
        v2 = unknown_r14_a6d480;
        v3 = unknown_rbp_a6d480;
        v7 = unknown_mxcsr_a6d480;
    }
    uint64_t v9 = v1 - 8;
    *(uint64_t*)v9 = v3;
    uint64_t v10 = v1 + 0x18;
    *(uint64_t*)v10 = v4;
    uint64_t v11 = g_1966978;
    uint64_t v12 = 0;
    uint64_t v13 = 0xffffffffffffffff;
    while ((int64_t)v12 < (int64_t)v11) {
        if (v12 >= g_1966978) {
            runtime_panicIndex(v12) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        *(uint64_t*)(v1 - 0x80) = *(uint64_t*)(g_1966970 + v12 * 0x78);
        uint64_t v14 = v1 - 0xa0;
        *(uint64_t*)v14 = v9;
        uint64_t v15;
        v5 = sub_46597e(v5, &rbx=v15) /* arguments inferred */;
        uint128_t v16 = __result_xmm1();
        uint128_t v17 = __result_xmm2();
        v9 = *(uint64_t*)v14;
        if (*(uint64_t*)(v1 - 0x70) != v5 || *(uint64_t*)(v1 - 0x50) != v15) {
        } else {
            uint128_t v18 = __x86_float_bits64_subtract__xmm0(mxcsr=v7, xmm0=(uint128_t)*(uint64_t*)(v1 - 0x68), src=(uint64_t)*(uint64_t*)v10);
            uint128_t v19 = __x86_float_bits64_subtract__xmm4(mxcsr=v7, xmm4=(uint128_t)*(uint64_t*)(v1 - 0x58), src=(uint64_t)v16);
            uint128_t v20 = __x86_float_bits64_multiply__xmm0(mxcsr=v7, xmm0=v18, src=(uint64_t)v18);
            uint128_t v21 = __x86_float_bits64_multiply__xmm4(mxcsr=v7, xmm4=v19, src=(uint64_t)v19);
            uint128_t v22 = __x86_float_bits64_add__xmm0(mxcsr=v7, xmm0=v20, src=(uint64_t)v21);
            flags_t v23 = __x86_float_bits64_compare_unordered__flags(mxcsr=v7, xmm2=v17, src=(uint64_t)v22);
            if (!__x86_cond_be(v23)) v13 = v12;
        }
        v12 = v12 + 1;
    }
    return v13;
}
