struct s_b51f00_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_b51f00_2 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 9 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void tx2_internal_server_terrainWDFStats() {
    extern uint32_t g_19d77b0, g_19d7cc0;
    extern uint64_t g_197e550, g_197e548;
    uint64_t v14, v25, v26;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint128_t v4 = xmm15;
    while (v1 - 0x48 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_b52108;
        v2 = unknown_r14_b52108;
        v3 = unknown_rbp_b52108;
        v4 = unknown_xmm15_b52108;
    }
    uint64_t v5 = v1 - 8;
    *(uint64_t*)v5 = v3;
    uint64_t v6 = v1 - 0x10;
    *(uint64_t*)v6 = 0;
    uint64_t v7 = v1 - 0xa9;
    *(uint8_t*)v7 = 0;
    uint64_t v8 = v1 - 0xa0;
    *(uint64_t*)v8 = 0;
    uint64_t v9 = v1 - 0x98;
    *(uint64_t*)v9 = 0;
    uint64_t v10 = v1 - 0x90;
    *(uint64_t*)v10 = 0;
    uint32_t v11 = g_19d77b0;
    bool v12 = v11 == 0;
    g_19d77b0 = v12 ? 1 : v11;
    if (!v12) {
        sync___Mutex__lockSlow(&g_19d77b0) /* arguments inferred */;
        v4 = unknown_xmm15_b51f76;
    }
    uint64_t v13 = v1 - 0x80;
    *(uint128_t*)v13 = v4;
    *(uint64_t*)v13 = (uint64_t)tx2_internal_server_terrainWDFStats_func1 /* 0xb52120 */;
    *(uint64_t*)(v1 - 0x78) = (uint64_t)&g_19d77b0;
    *(uint64_t*)v6 = v13;
    *(uint8_t*)v7 = 1;
    v14 = (g_197e550 == 0) ? 0 : *(uint64_t*)(g_197e550);
    uint64_t v15 = runtime_makemap(&g_c5c420, v14, 0) /* arguments inferred */;
    *(uint64_t*)v10 = v15;
    uint64_t v16 = v1 - 0x70;
    uint64_t v17 = g_197e550;
    *(uint64_t*)(v1 - 0xd8) = v5;
    sub_46562b(v15, v17) /* arguments inferred */;
    runtime_mapiterinit(&g_c5c420) /* arguments inferred */;
    while (true) {
        uint32_t *v18 = *(uint32_t **)v16;
        if (v18 == 0) break;
        struct s_b51f00_1 *v19 = (struct s_b51f00_1 *)*(uint64_t*)(v1 - 0x68);
        uint64_t v20 = v19->field_0;
        uint64_t v21 = v1 - 0x88;
        *(uint64_t*)v21 = v20;
        uint64_t v22 = v1 - 0xa8;
        uint64_t v23 = *v18;
        *(uint64_t*)v22 = v19->field_8;
        struct s_b51f00_2 *v24 = (struct s_b51f00_2 *)runtime_mapassign_fast32(&g_c5c420, *(uint64_t*)v10, v23, v20, v18) /* arguments inferred */;
        v24->field_8 = *(uint64_t*)v22;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierCX(v24) /* arguments inferred */;
        } else {
            v24->field_0 = *(uint64_t*)v21;
        }
        runtime_mapiternext(v16) /* arguments inferred */;
    }
    v25 = (g_197e548 == 0) ? 0 : *(uint64_t*)(g_197e548);
    *(uint64_t*)v8 = v25;
    v26 = (g_197e550 == 0) ? 0 : *(uint64_t*)(g_197e550);
    uint64_t v27 = v26 - v25;
    *(uint64_t*)v9 = v27;
    if ((int64_t)v27 < 0) *(uint64_t*)v9 = 0;
    *(uint8_t*)v7 = 0;
    uint64_t v28 = *(uint64_t*)(*(uint64_t*)v6);
    ((uint64_t (*)())v28)(v28) /* arguments inferred */;
}
