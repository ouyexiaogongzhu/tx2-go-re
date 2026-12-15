struct s_93e020_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
};
// assumes: go_internal_amd64 at 11 calls with inferred arguments
uint64_t tx2_internal_server___Server__actCodeManager(struct s_93e020_1 *rax) {
    extern uint32_t g_19d7670, g_19d7cc0;
    extern uint64_t g_197f6c0, g_197f6c8, g_13e2a38, g_13e2a40, g_13e2a48;
    uint64_t v6;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    struct s_93e020_1 *v4 = rax;
    uint128_t v5 = xmm15;
    while (true) {
        v6 = v1 - 0x38;
        if (v6 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = (uint64_t)v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = (struct s_93e020_1 *)*(uint64_t*)(unknown_rsp_93e332 + 8);
        v1 = unknown_rsp_93e332;
        v2 = unknown_r14_93e332;
        v3 = unknown_rbp_93e332;
        v5 = unknown_xmm15_93e332;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v7 = v1 - 0x10;
    *(uint64_t*)v7 = 0;
    uint64_t v8 = v1 + 8;
    *(uint64_t*)v8 = (uint64_t)v4;
    uint64_t v9 = v1 - 0x71;
    *(uint8_t*)v9 = 0;
    uint64_t v10 = v1 - 0x68;
    *(uint64_t*)v10 = 0;
    uint32_t v11 = g_19d7670;
    bool v12 = v11 == 0;
    g_19d7670 = v12 ? 1 : v11;
    if (!v12) {
        sync___Mutex__lockSlow(&g_19d7670) /* arguments inferred */;
        v4 = (struct s_93e020_1 *)*(uint64_t*)v8;
        v5 = unknown_xmm15_93e093;
    }
    uint64_t v13 = v1 - 0x50;
    *(uint128_t*)v13 = v5;
    *(uint64_t*)v13 = (uint64_t)tx2_internal_server___Server__actCodeManager_func1 /* 0x93e360 */;
    *(uint64_t*)(v1 - 0x48) = (uint64_t)&g_19d7670;
    *(uint64_t*)v7 = v13;
    *(uint8_t*)v9 = 1;
    uint64_t v14 = v4->field_10;
    if (v14 != 0) {
        *(uint64_t*)v10 = v14;
        *(uint8_t*)v9 = 0;
        uint64_t v15 = *(uint64_t*)(*(uint64_t*)v7);
        ((uint64_t (*)())v15)(v15) /* arguments inferred */;
        return *(uint64_t*)v10;
    }
    uint64_t *v16 = v4->field_8;
    if (v16 == 0 || v16[2] == 0) {
        *(uint64_t*)v10 = 0;
        *(uint8_t*)v9 = 0;
        uint64_t v17 = *(uint64_t*)(*(uint64_t*)v7);
        ((uint64_t (*)())v17)(v17) /* arguments inferred */;
        return *(uint64_t*)v10;
    }
    uint64_t v18 = v4->field_20;
    uint64_t v19 = v4->field_18;
    if (v18 == 0) {
        uint64_t v20 = v1 - 0x40;
        *(uint128_t*)v20 = v5;
        uint64_t v21 = v1 - 0x30;
        *(uint128_t*)v21 = v5;
        uint64_t v22 = v1 - 0x20;
        *(uint128_t*)v22 = v5;
        uint64_t v23 = g_197f6c8;
        *(uint64_t*)v20 = g_197f6c0;
        *(uint64_t*)v6 = v23;
        *(uint64_t*)v21 = (uint64_t)&g_cd0d2d;
        *(uint64_t*)(v1 - 0x28) = 3;
        *(uint64_t*)v22 = (uint64_t)&g_cd7940;
        *(uint64_t*)(v1 - 0x18) = 0xb;
        v19 = path_filepath_Join(v20, 3, 3, &rbx=v18) /* arguments inferred */;
        v4 = (struct s_93e020_1 *)*(uint64_t*)v8;
    }
    uint64_t v24 = *(uint64_t*)(v4->field_8 + 0x10);
    uint64_t v25 = v4->field_0;
    if (v25 == 0) {
        uint64_t v26 = v1 - 0x60;
        *(uint64_t*)v26 = v24;
        *(uint64_t*)(v1 - 0x70) = v18;
        uint64_t v27 = v1 - 0x58;
        *(uint64_t*)v27 = v19;
        v25 = runtime_newobject(&g_cb18c0) /* arguments inferred */;
        v19 = *(uint64_t*)v27;
        v24 = *(uint64_t*)v26;
    }
    uint64_t v29;
    uint64_t v28 = tx2_internal_actcode_New(v24, &g_10134a0, v25, g_13e2a38, g_13e2a40, g_13e2a48, v19, &rbx=v29) /* arguments inferred */;
    if (v29 != 0) {
        uint64_t v30 = *(uint64_t*)(*(uint64_t*)v8);
        if (v30 != 0) tx2_internal_logg___Logger__Error(v30, &g_d35d50, 0x5d) /* arguments inferred */;
        *(uint64_t*)v10 = 0;
        *(uint8_t*)v9 = 0;
        uint64_t v31 = *(uint64_t*)(*(uint64_t*)v7);
        ((uint64_t (*)())v31)(v31) /* arguments inferred */;
        return *(uint64_t*)v10;
    }
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrier(v28) /* arguments inferred */;
    } else {
        *(uint64_t*)(*(uint64_t*)v8 + 0x10) = v28;
    }
    *(uint64_t*)v10 = v28;
    *(uint8_t*)v9 = 0;
    uint64_t v32 = *(uint64_t*)(*(uint64_t*)v7);
    ((uint64_t (*)())v32)(v32) /* arguments inferred */;
    return *(uint64_t*)v10;
}
