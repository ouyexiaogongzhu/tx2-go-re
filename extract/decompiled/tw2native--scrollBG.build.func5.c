// assumes: go_internal_amd64 at 2 calls with inferred arguments
uint64_t main___scrollBG__build_func5() {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdx;
    uint128_t v5 = xmm0;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v5;
        runtime_morestack(/* unknown arguments */);
        v5 = (uint128_t)*(uint64_t*)(unknown_rsp_78f0b7 + 8);
        v1 = unknown_rsp_78f0b7;
        v2 = unknown_r14_78f0b7;
        v3 = unknown_rbp_78f0b7;
        v4 = unknown_rdx_78f0b7;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint32_t v6 = *(uint64_t*)(*(uint64_t*)(v4 + 0x18)) * 0x165667b1 - 0x5adc61e1;
    uint32_t v7 = ((uint32_t)((int32_t)v6 >> 13) ^ v6) * 0x4bf19f61;
    return main___canvas__inkBlot(*(uint64_t*)(v4 + 8), 0x6a543a, (uint32_t)(((uint64_t)(v7 ^ (uint32_t)((int32_t)v7 >> 16)) * 0xd1b71759) >> 0x2d) * 0x2710) /* arguments inferred */;
}
