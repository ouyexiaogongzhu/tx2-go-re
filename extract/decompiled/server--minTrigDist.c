// assumes: go_internal_amd64 at 2 calls with inferred arguments
uint64_t tx2_internal_server_minTrigDist(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint64_t g_100f8e0;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    uint128_t v6 = xmm0;
    uint128_t v7 = xmm1;
    uint64_t v8 = rcx;
    uint64_t v9 = mxcsr;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v6;
        *(uint64_t*)(v1 + 0x10) = v7;
        *(uint64_t*)(v1 + 0x18) = v4;
        *(uint64_t*)(v1 + 0x20) = v5;
        *(uint64_t*)(v1 + 0x28) = v8;
        runtime_morestack_noctxt(/* unknown arguments */);
        v6 = (uint128_t)*(uint64_t*)(unknown_rsp_a6d8fa + 8);
        v7 = (uint128_t)*(uint64_t*)(unknown_rsp_a6d8fa + 0x10);
        v4 = *(uint64_t*)(unknown_rsp_a6d8fa + 0x18);
        v5 = *(uint64_t*)(unknown_rsp_a6d8fa + 0x20);
        v8 = *(uint64_t*)(unknown_rsp_a6d8fa + 0x28);
        v1 = unknown_rsp_a6d8fa;
        v2 = unknown_r14_a6d8fa;
        v3 = unknown_rbp_a6d8fa;
        v9 = unknown_mxcsr_a6d8fa;
    }
    uint64_t v10 = v1 - 0x70;
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 0x18) = v4;
    if (v5 == 0) return 0;
    uint64_t v11 = v1 + 8;
    *(uint64_t*)v11 = v6;
    uint64_t v12 = v1 + 0x10;
    *(uint64_t*)v12 = v7;
    uint64_t v13 = v1 + 0x20;
    *(uint64_t*)v13 = v5;
    uint128_t v14 = (uint128_t)g_100f8e0;
    uint64_t v15 = 0;
    uint64_t v16 = 0;
    uint64_t v17 = 0;
    while (true) {
        uint64_t v18 = v1 - 0x40;
        *(uint64_t*)v18 = v17;
        uint64_t v19 = v1 - 0x48;
        *(uint64_t*)v19 = v15;
        uint64_t v20 = v1 - 0x38;
        *(uint64_t*)v20 = v4;
        uint64_t v21 = v1 - 0x50;
        *(uint64_t*)v21 = v14;
        uint64_t v22 = v1 - 0x58;
        *(uint64_t*)v22 = v16;
        uint64_t v23 = *(uint64_t*)v4;
        uint64_t v24 = v1 - 0x30;
        *(uint64_t*)v24 = v23;
        *(uint128_t*)(v1 - 0x28) = *(uint128_t*)(v4 + 8);
        uint64_t v25 = v1 - 0x18;
        *(uint128_t*)v25 = *(uint128_t*)(v4 + 0x18);
        uint128_t v26 = __x86_float_bits64_subtract__xmm0(mxcsr=v9, xmm0=v6, src=(uint64_t)*(uint64_t*)v24);
        *(uint64_t*)v10 = v26;
        uint128_t v27 = __x86_float_bits64_subtract__xmm1(mxcsr=v9, xmm1=v7, src=(uint64_t)*(uint64_t*)(v1 - 0x20));
        *(uint64_t*)(v1 - 0x68) = v27;
        math_archHypot(v4, v23, v15) /* arguments inferred */;
        v14 = (uint128_t)*(uint64_t*)(v1 - 0x60);
        uint128_t v28 = (uint128_t)*(uint64_t*)v21;
        flags_t v29 = __x86_float_bits64_compare_unordered__flags(mxcsr=v9, xmm1=v28, src=(uint64_t)v14);
        if (__x86_cond_be(v29)) {
            v16 = *(uint64_t*)v22;
            v17 = *(uint64_t*)v18;
            v14 = v28;
        } else {
            v17 = *(uint64_t*)v25;
            v16 = *(uint64_t*)(v1 - 0x10);
        }
        v15 = *(uint64_t*)v19 + 1;
        if ((int64_t)*(uint64_t*)v13 <= (int64_t)v15) return v17;
        v4 = *(uint64_t*)v20 + 0x28;
        v7 = (uint128_t)*(uint64_t*)v12;
        v6 = (uint128_t)*(uint64_t*)v11;
    }
}
