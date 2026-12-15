// assumes: go_internal_amd64 at 3 calls with inferred arguments
uint64_t tx2_internal_server_terrainWDFYAt(uint64_t rax) {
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
        v6 = *(uint32_t*)(unknown_rsp_b51ed1 + 8);
        v5 = (uint128_t)*(uint64_t*)(unknown_rsp_b51ed1 + 0x10);
        v4 = (uint128_t)*(uint64_t*)(unknown_rsp_b51ed1 + 0x18);
        v1 = unknown_rsp_b51ed1;
        v2 = unknown_r14_b51ed1;
        v3 = unknown_rbp_b51ed1;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 - 0x10) = v4;
    *(uint64_t*)(v1 - 0x18) = v5;
    uint64_t v7 = tx2_internal_server_terrainOpenWDF(v6) /* arguments inferred */;
    return tx2_internal_server___terrainWDF__heightAt(v7) /* arguments inferred */;
}
