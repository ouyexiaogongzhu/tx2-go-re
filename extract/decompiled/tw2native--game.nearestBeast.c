struct s_79e960_1 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
    uint8_t pad_18[8];
    uint64_t field_20;
    uint8_t pad_28[0x40];
    uint8_t field_68;
};
// assumes: go_internal_amd64 at 5 calls with inferred arguments
uint64_t main___game__nearestBeast(uint64_t rax) {
    extern uint64_t g_aaa058;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = mxcsr;
    while (v1 - 0x20 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_79eaaf + 8);
        v1 = unknown_rsp_79eaaf;
        v2 = unknown_r14_79eaaf;
        v3 = unknown_rbp_79eaaf;
        v5 = unknown_mxcsr_79eaaf;
    }
    uint64_t v6 = v1 - 0xa0;
    uint64_t v7 = v1 - 8;
    *(uint64_t*)v7 = v3;
    uint64_t v8 = v1 + 8;
    *(uint64_t*)v8 = v4;
    uint64_t v9 = v1 - 0x68;
    uint64_t v10 = v1 - 0x88;
    uint64_t v11 = *(uint64_t*)(v4 + 0xe0);
    *(uint64_t*)(v1 - 0xb0) = v7;
    sub_462aeb(v4, v11) /* arguments inferred */;
    runtime_mapiterinit(&g_7cdc00) /* arguments inferred */;
    uint128_t v12 = (uint128_t)g_aaa058;
    uint64_t v13 = 0;
    while (*(uint64_t*)v9 != 0) {
        struct s_79e960_1 *v14 = (struct s_79e960_1 *)*(uint64_t*)(*(uint64_t*)(v1 - 0x60));
        if (v14->field_8 == 0x5a || v14->field_8 == 0x2b) {
            if (v14->field_68 != 0) {
                uint64_t v15 = v1 - 0x78;
                *(uint64_t*)v15 = (uint64_t)v14;
                *(uint64_t*)v10 = v12;
                uint64_t v16 = v1 - 0x70;
                *(uint64_t*)v16 = v13;
                uint128_t v17 = __x86_float_bits64_subtract__xmm0(mxcsr=v5, xmm0=(uint128_t)v14->field_10, src=*(uint64_t*)(*(uint64_t*)v8 + 0xa0));
                uint128_t v18 = __x86_float_bits64_subtract__xmm1(mxcsr=v5, xmm1=(uint128_t)v14->field_20, src=*(uint64_t*)(*(uint64_t*)v8 + 0xb0));
                *(uint64_t*)v6 = v17;
                *(uint64_t*)(v1 - 0x98) = v18;
                math_archHypot(*(uint64_t*)v8) /* arguments inferred */;
                v12 = (uint128_t)*(uint64_t*)(v1 - 0x90);
                uint128_t v19 = (uint128_t)*(uint64_t*)v10;
                flags_t v20 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm1=v19, src=(uint64_t)v12);
                if (__x86_cond_be(v20)) {
                    v13 = *(uint64_t*)v16;
                    v12 = v19;
                } else {
                    v13 = *(uint64_t*)v15;
                }
            }
        }
        uint64_t v21 = v1 - 0x80;
        *(uint64_t*)v21 = v12;
        uint64_t v22 = v1 - 0x78;
        *(uint64_t*)v22 = v13;
        runtime_mapiternext(v9) /* arguments inferred */;
        v12 = (uint128_t)*(uint64_t*)v21;
        v13 = *(uint64_t*)v22;
    }
    return v13;
}
