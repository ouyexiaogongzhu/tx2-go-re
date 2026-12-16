// assumes: go_internal_amd64 at 11 calls with inferred arguments
uint64_t main_svcHealthTCP() {
    extern uint64_t g_6484e0, g_6baf78;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint128_t v4 = xmm15;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_520c14;
        v2 = unknown_r14_520c14;
        v3 = unknown_rbp_520c14;
        v4 = unknown_xmm15_520c14;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint8_t v5 = *(uint8_t*)(v1 + 0x40);
    if (v5 > 4) {
        if (v5 == 5) {
            uint64_t v6 = v1 - 0x18;
            *(uint128_t*)v6 = v4;
            uint64_t v7 = runtime_convT64(g_6baf78) /* arguments inferred */;
            *(uint64_t*)v6 = (uint64_t)&g_536b20;
            *(uint64_t*)(v1 - 0x10) = v7;
            uint64_t v8 = fmt_Sprintf(&g_55fcec, 0xc, v6, 1, 1) /* arguments inferred */;
            return tx2_internal_remotedb_Dialable(v8) /* arguments inferred */;
        }
        if (v5 != 0xa) return 0;
        uint64_t v9 = v1 - 0x18;
        uint64_t v10 = g_6484e0;
        *(uint128_t*)v9 = v4;
        uint64_t v11 = runtime_convT64(v10) /* arguments inferred */;
        *(uint64_t*)v9 = (uint64_t)&g_536b20;
        *(uint64_t*)(v1 - 0x10) = v11;
        uint64_t v12 = fmt_Sprintf(&g_55fcec, 0xc, v9, 1, 1) /* arguments inferred */;
        return tx2_internal_remotedb_Dialable(v12) /* arguments inferred */;
    }
    if (v5 == 1) {
        uint64_t v13 = tx2_internal_config_RegistryAddr(/* unknown arguments */);
        return tx2_internal_remotedb_Dialable(v13) /* arguments inferred */;
    }
    if (v5 != 4) return 0;
    uint64_t v14 = tx2_internal_config_DBAddr(/* unknown arguments */);
    return tx2_internal_remotedb_Dialable(v14) /* arguments inferred */;
}
