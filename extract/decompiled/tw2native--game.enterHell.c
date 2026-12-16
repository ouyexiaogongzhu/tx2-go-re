struct s_79d940_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
// assumes: go_internal_amd64 at 7 calls with inferred arguments
uint64_t main___game__enterHell(uint64_t rax) {
    extern uint32_t g_193bc50;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = mxcsr;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_79dad4 + 8);
        v1 = unknown_rsp_79dad4;
        v2 = unknown_r14_79dad4;
        v3 = unknown_rbp_79dad4;
        v5 = unknown_mxcsr_79dad4;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v6 = v1 + 8;
    *(uint64_t*)v6 = v4;
    main___game__nearestStone(v4) /* arguments inferred */;
    uint128_t v7 = __result_xmm0();
    uint128_t v8 = __result_xmm1();
    uint128_t v9 = __result_xmm2();
    uint64_t v10 = v1 - 0x10;
    *(uint64_t*)v10 = v7;
    uint64_t v11 = v1 - 0x18;
    *(uint64_t*)v11 = v8;
    uint64_t v12 = v1 - 0x20;
    *(uint64_t*)v12 = v9;
    struct s_79d940_1 *v13 = (struct s_79d940_1 *)runtime_newobject(&g_7ddac0) /* arguments inferred */;
    v13->field_0 = *(uint64_t*)v10;
    v13->field_8 = 0;
    v13->field_10 = *(uint64_t*)v11;
    uint64_t v14 = *(uint64_t*)v6;
    if (g_193bc50 != 0) {
        runtime_gcWriteBarrier(v13) /* arguments inferred */;
    } else {
        *(uint64_t*)(v14 + 0xf8) = (uint64_t)v13;
    }
    *(uint32_t*)(v14 + 0xf0) = 0;
    *(uint8_t*)(v14 + 0x27a) = 0;
    uint64_t v15 = *(uint64_t*)v12;
    uint64_t v16 = (uint32_t)(v15 >> 0x34) & 0x7ff;
    if (v16 < 0x3ff) {
        uint64_t v17 = v15 & 0x8000000000000000;
        v15 = v16 == 0x3fe ? v17 | 0x3ff0000000000000 : v17;
    } else if (v16 < 0x433) {
        v14 = v16 - 0x3ff;
        uint64_t v18 = 0 - (uint64_t)(v14 < 0x40);
        uint64_t v19 = (uint8_t)v14;
        v15 = ((v18 & (0xfffffffffffffull >> (v19 & 0x3f))) ^ 0xffffffffffffffff) & (v15 + ((0x8000000000000ull >> (v19 & 0x3f)) & v18));
    }
    uint64_t v20 = __x86_float_bits64_integer_bits64_to_signed_truncate__rax(mxcsr=v5, src=(uint64_t)v15);
    uint64_t v21 = strconv_FormatInt(v20, 0xa, v14) /* arguments inferred */;
    uint64_t v22 = runtime_concatstring3(0, &g_815a11, 0x2a, v21) /* arguments inferred */;
    return main___game__logf(*(uint64_t*)v6, v22) /* arguments inferred */;
}
