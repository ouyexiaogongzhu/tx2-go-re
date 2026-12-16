// assumes: go_internal_amd64 at 4 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main___game__drawNpc(uint64_t rax, uint64_t rbx) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint128_t v4 = xmm1;
    uint128_t v5 = xmm0;
    uint64_t v6 = rbx;
    uint64_t v7 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v7;
        *(uint64_t*)(v1 + 0x10) = v6;
        *(uint64_t*)(v1 + 0x18) = v5;
        *(uint64_t*)(v1 + 0x20) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v7 = *(uint64_t*)(unknown_rsp_78a300 + 8);
        v6 = *(uint64_t*)(unknown_rsp_78a300 + 0x10);
        v5 = (uint128_t)*(uint64_t*)(unknown_rsp_78a300 + 0x18);
        v4 = (uint128_t)*(uint64_t*)(unknown_rsp_78a300 + 0x20);
        v1 = unknown_rsp_78a300;
        v2 = unknown_r14_78a300;
        v3 = unknown_rbp_78a300;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 0x20) = v4;
    *(uint64_t*)(v1 - 0x18) = v5;
    uint64_t v8 = v1 - 0x10;
    *(uint64_t*)v8 = v6;
    main___canvas__ellipse(v6, 0x3a403c, 0x28) /* arguments inferred */;
    main___canvas__ellipse(*(uint64_t*)v8, 0x8a8578, 0xffffffaf) /* arguments inferred */;
    main___canvas__disc(*(uint64_t*)v8, 0xb4ae9e, 0xffffffd2) /* arguments inferred */;
}
