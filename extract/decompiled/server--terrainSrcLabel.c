// assumes: go_internal_amd64 at 7 calls with inferred arguments
uint64_t tx2_internal_server_terrainSrcLabel(uint8_t *rax, uint64_t rbx) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint8_t *v4 = rax;
    uint64_t v5 = rbx;
    uint128_t v6 = xmm15;
    uint128_t v7 = xmm0;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = (uint64_t)v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v7;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint8_t **)(unknown_rsp_b4fd0c + 8);
        v5 = *(uint64_t*)(unknown_rsp_b4fd0c + 0x10);
        v7 = (uint128_t)*(uint64_t*)(unknown_rsp_b4fd0c + 0x18);
        v1 = unknown_rsp_b4fd0c;
        v2 = unknown_r14_b4fd0c;
        v3 = unknown_rbp_b4fd0c;
        v6 = unknown_xmm15_b4fd0c;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 8) = (uint64_t)v4;
    if (v5 == 3) {
        if (*(uint16_t*)v4 != 0x706e || v4[2] != 0x63) {
            if (*(uint16_t*)v4 != 0x6477 || v4[2] != 0x66) return (uint64_t)&g_cd97db;
            return (uint64_t)&g_cfc015;
        }
        uint64_t v8 = v1 - 0x18;
        *(uint128_t*)v8 = v6;
        uint64_t v9 = runtime_convT64(v7, v5) /* arguments inferred */;
        *(uint64_t*)v8 = (uint64_t)&g_c415a0;
        *(uint64_t*)(v1 - 0x10) = v9;
        return fmt_Sprintf(&g_d1f76f, 0x44, v8, 1, 1) /* arguments inferred */;
    }
    if (v5 != 5) return (uint64_t)&g_cd97db;
    if (*(uint32_t*)v4 != 0x74726962 || v4[4] != 0x68) {
        if (*(uint32_t*)v4 != 0x6e6f7473 || v4[4] != 0x65) return (uint64_t)&g_cd97db;
        uint64_t v10 = v1 - 0x18;
        *(uint128_t*)v10 = v6;
        uint64_t v11 = runtime_convT64(v7, v5) /* arguments inferred */;
        *(uint64_t*)v10 = (uint64_t)&g_c415a0;
        *(uint64_t*)(v1 - 0x10) = v11;
        return fmt_Sprintf(&g_d20276, 0x45, v10, 1, 1) /* arguments inferred */;
    }
    uint64_t v12 = v1 - 0x18;
    *(uint128_t*)v12 = v6;
    uint64_t v13 = runtime_convT64(v7, v5) /* arguments inferred */;
    *(uint64_t*)v12 = (uint64_t)&g_c415a0;
    *(uint64_t*)(v1 - 0x10) = v13;
    return fmt_Sprintf(&g_d1bd72, 0x3f, v12, 1, 1) /* arguments inferred */;
}
