// assumes: go_internal_amd64 at 4 calls with inferred arguments
uint64_t main_wrapDraw(uint64_t rax, uint64_t rbx) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint128_t v4 = xmm0;
    uint64_t v5 = rbx;
    uint64_t v6 = mxcsr;
    uint64_t v7 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v7;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v7 = *(uint64_t*)(unknown_rsp_791380 + 8);
        v4 = (uint128_t)*(uint64_t*)(unknown_rsp_791380 + 0x10);
        v5 = *(uint64_t*)(unknown_rsp_791380 + 0x18);
        v1 = unknown_rsp_791380;
        v2 = unknown_r14_791380;
        v3 = unknown_rbp_791380;
        v6 = unknown_mxcsr_791380;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 0x10) = v4;
    uint64_t v8 = v1 + 0x18;
    *(uint64_t*)v8 = v5;
    uint64_t v9 = *(uint64_t*)v5;
    uint128_t v10 = __x86_float_bits64_integer_bits64_from_signed__xmm1(mxcsr=v6, xmm1=0, src=v7);
    *(uint64_t*)(v1 - 0x10) = v10;
    ((uint64_t (*)())v9)(v7, v5, v9) /* arguments inferred */;
    uint64_t v11 = *(uint64_t*)(*(uint64_t*)v8);
    ((uint64_t (*)())v11)(v11) /* arguments inferred */;
    uint64_t v12 = *(uint64_t*)(*(uint64_t*)v8);
    return ((uint64_t (*)())v12)(v12) /* arguments inferred */;
}
