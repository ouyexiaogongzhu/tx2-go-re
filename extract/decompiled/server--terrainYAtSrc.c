// assumes: go_internal_amd64 at 3 calls with inferred arguments
uint64_t tx2_internal_server_terrainYAtSrc(uint64_t rax) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint128_t v4 = xmm1;
    uint128_t v5 = xmm0;
    uint64_t v6 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint32_t*)(v1 + 8) = v6;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v6 = *(uint32_t*)(unknown_rsp_b4fb57 + 8);
        v5 = (uint128_t)*(uint64_t*)(unknown_rsp_b4fb57 + 0x10);
        v4 = (uint128_t)*(uint64_t*)(unknown_rsp_b4fb57 + 0x18);
        v1 = unknown_rsp_b4fb57;
        v2 = unknown_r14_b4fb57;
        v3 = unknown_rbp_b4fb57;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 - 0x10) = v4;
    *(uint64_t*)(v1 - 0x18) = v5;
    uint64_t v7 = v1 - 0x1c;
    *(uint32_t*)v7 = v6;
    if ((uint8_t)tx2_internal_server_terrainWDFYAt(v6) /* arguments inferred */ != 0) return (uint64_t)&g_cd0df3;
    uint8_t v9;
    uint64_t v8 = tx2_internal_server_terrainNearest(*(uint32_t*)v7, &rcx=v9) /* arguments inferred */;
    if (v9 == 0) return 0;
    return v8;
}
