// assumes: go_internal_amd64 at 3 calls with inferred arguments
uint64_t tx2_internal_worldclock_effectiveRate() {
    extern uint8_t g_19d6c09;
    extern uint32_t g_19d77f8;
    extern uint64_t g_19d77f0;
    flags_t v18;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint128_t v4 = xmm0;
    uint64_t v5 = mxcsr;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = (uint128_t)*(uint64_t*)(unknown_rsp_820e84 + 8);
        v1 = unknown_rsp_820e84;
        v2 = unknown_r14_820e84;
        v3 = unknown_rbp_820e84;
        v5 = unknown_mxcsr_820e84;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v6 = v1 + 8;
    *(uint64_t*)v6 = v4;
    uint32_t v7 = g_19d77f8;
    bool v8 = v7 == 0;
    uint64_t v9 = v8 ? 0 : (uint64_t)v7;
    g_19d77f8 = v8 ? 1 : v7;
    if (!v8) {
        v9 = sync___Mutex__lockSlow(&g_19d77f8) /* arguments inferred */;
        v4 = (uint128_t)*(uint64_t*)v6;
    }
    uint64_t v10 = g_19d77f0;
    uint128_t v11 = (uint128_t)v10;
    uint8_t v12 = g_19d6c09;
    flags_t v13 = __flags_x86_logic_and8(v12, v12);
    uint32_t v14 = g_19d77f8;
    g_19d77f8 = v14 - 1;
    uint32_t v15 = v14 - 1;
    if (v15 != 0) {
        uint64_t v16 = v1 - 0x10;
        *(uint64_t*)v16 = v10;
        uint64_t v17 = v1 - 0x11;
        *(uint8_t*)v17 = v12;
        v9 = sync___Mutex__unlockSlow(&g_19d77f8, v15, 0x19d77f8) /* arguments inferred */;
        v4 = (uint128_t)*(uint64_t*)v6;
        v11 = (uint128_t)*(uint64_t*)v16;
        v18 = __flags_x86_logic_and8(*(uint8_t*)v17, *(uint8_t*)v17);
    } else {
        v18 = v13;
    }
    if (!__x86_cond_e(v18)) {
        flags_t v19 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm1=v11, src=(uint64_t)0);
        if (!__x86_cond_be(v19)) return v9;
    }
    flags_t v20 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm0=v4, src=(uint64_t)0);
    if (__x86_cond_be(v20)) return v9;
    return v9;
}
