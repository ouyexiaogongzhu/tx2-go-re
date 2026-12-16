// assumes: go_internal_amd64 at 4 calls with inferred arguments
uint64_t main___scrollBG__build_func1() {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint128_t v4 = xmm0;
    uint64_t v5 = rdx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack(/* unknown arguments */);
        v4 = (uint128_t)*(uint64_t*)(unknown_rsp_78f38d + 8);
        v1 = unknown_rsp_78f38d;
        v2 = unknown_r14_78f38d;
        v3 = unknown_rbp_78f38d;
        v5 = unknown_rdx_78f38d;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 8) = v4;
    *(uint64_t*)(v1 - 0x20) = *(uint64_t*)(v5 + 0x18);
    *(uint64_t*)(v1 - 0x28) = *(uint64_t*)(v5 + 0x10);
    *(uint64_t*)(v1 - 0x18) = *(uint64_t*)(v5 + 0x20);
    uint64_t v6 = *(uint64_t*)(v5 + 8);
    uint64_t v7 = v1 - 0x10;
    *(uint64_t*)v7 = v6;
    main___canvas__glow(v6, 0x8a5a36, 0x22) /* arguments inferred */;
    main___canvas__glow(*(uint64_t*)v7, 0x7d4f30, 0x1c) /* arguments inferred */;
    return main___canvas__glow(*(uint64_t*)v7, 0x9c6a40, 0x1a) /* arguments inferred */;
}
