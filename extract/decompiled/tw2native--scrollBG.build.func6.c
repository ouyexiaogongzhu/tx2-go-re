// assumes: go_internal_amd64 at 2 calls with inferred arguments
uint64_t main___scrollBG__build_func6() {
    extern uint64_t g_aa96c8;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdx;
    uint128_t v5 = xmm15;
    uint128_t v6 = xmm0;
    uint64_t v7 = mxcsr;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v6;
        runtime_morestack(/* unknown arguments */);
        v6 = (uint128_t)*(uint64_t*)(unknown_rsp_78ef8a + 8);
        v1 = unknown_rsp_78ef8a;
        v2 = unknown_r14_78ef8a;
        v3 = unknown_rbp_78ef8a;
        v4 = unknown_rdx_78ef8a;
        v5 = unknown_xmm15_78ef8a;
        v7 = unknown_mxcsr_78ef8a;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v8 = *(uint64_t*)(v4 + 0x10);
    uint64_t v9 = v1 - 0x28;
    uint128_t v10 = (uint128_t)*(uint64_t*)(v4 + 0x18);
    uint64_t v11 = *(uint64_t*)(v4 + 8);
    *(uint128_t*)v9 = v5;
    uint64_t v12 = v1 - 0x18;
    *(uint128_t*)v12 = v5;
    *(uint64_t*)v9 = v6;
    *(uint64_t*)(v1 - 0x20) = v8;
    uint128_t v13 = __x86_float_bits64_add__xmm0(mxcsr=v7, xmm0=v6, src=(uint64_t)v10);
    *(uint64_t*)v12 = v13;
    uint128_t v14 = __x86_float_bits64_add__xmm3(mxcsr=v7, xmm3=(uint128_t)g_aa96c8, src=(uint64_t)v8);
    *(uint64_t*)(v1 - 0x10) = v14;
    return main___canvas__inkStroke(v11, v9, 2, 2, 0xf0cf90) /* arguments inferred */;
}
