struct s_c086a0_1 {
    uint8_t pad_0[0x10];
    uint64_t field_10;
    uint64_t field_18;
    uint8_t pad_20[0x29];
    uint8_t field_49;
    uint8_t pad_4a[6];
    uint64_t field_50;
    uint64_t field_58;
};
// assumes: go_internal_amd64 at 9 calls with inferred arguments; the return value is not shown: every call in the image (2 sites) overwrites the result registers before reading them
void main_announceLogPath(struct s_c086a0_1 *rax) {
    extern uint64_t g_197dbd8;
    uint64_t v6, v7, v8, v9, v10, v11;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    struct s_c086a0_1 *v4 = rax;
    uint128_t v5 = xmm15;
    while (true) {
        v6 = v1 - 0x20;
        if (v6 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = (uint64_t)v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = (struct s_c086a0_1 *)*(uint64_t*)(unknown_rsp_c08860 + 8);
        v1 = unknown_rsp_c08860;
        v2 = unknown_r14_c08860;
        v3 = unknown_rbp_c08860;
        v5 = unknown_xmm15_c08860;
    }
    *(uint64_t*)(v1 - 8) = v3;
    if (v4 == 0) {
        v7 = 0;
        v8 = 0;
        v9 = 0;
        v10 = 0;
        v11 = 0;
    } else {
        v7 = v4->field_10;
        v8 = v4->field_18;
        v9 = v4->field_49;
        v10 = v4->field_58;
        v11 = v4->field_50;
    }
    if (v8 == 0) {
        tx2_internal_logg___Logger__Info(v4, &g_d1a58c, 0x3e) /* arguments inferred */;
        return;
    }
    uint64_t v12 = v1 + 8;
    *(uint64_t*)v12 = (uint64_t)v4;
    if ((uint8_t)v9 != 0) {
        uint64_t v13 = runtime_concatstring2(v1 - 0x68, &g_cedf44, 0x18, v7, v8, v8, v9, v10, v11) /* arguments inferred */;
        tx2_internal_logg___Logger__Info(*(uint64_t*)v12, v13) /* arguments inferred */;
        return;
    }
    uint64_t v14 = v1 - 0x78;
    *(uint64_t*)v14 = v11;
    uint64_t v15 = v1 - 0x48;
    *(uint64_t*)v15 = v10;
    uint64_t v16 = v1 - 0x28;
    *(uint128_t*)v16 = v5;
    uint64_t v17 = v1 - 0x18;
    *(uint128_t*)v17 = v5;
    uint64_t v18 = runtime_convTstring(v7, v8) /* arguments inferred */;
    *(uint64_t*)v16 = (uint64_t)&g_c42c20;
    *(uint64_t*)v6 = v18;
    uint64_t v19 = *(uint64_t*)v14;
    if (v19 != 0) v19 = *(uint64_t*)(v19 + 8);
    *(uint64_t*)v17 = v19;
    *(uint64_t*)(v1 - 0x10) = *(uint64_t*)v15;
    uint64_t v21;
    uint64_t v20 = fmt_Sprintf(&g_d349de, 0x5b, v16, 2, 2, &rbx=v21) /* arguments inferred */;
    uint64_t v22 = v1 - 0x40;
    *(uint64_t*)v22 = v20;
    uint64_t v23 = v1 - 0x70;
    *(uint64_t*)v23 = v21;
    tx2_internal_logg___Logger__Error(*(uint64_t*)v12, v20) /* arguments inferred */;
    uint64_t v24 = v1 - 0x38;
    *(uint128_t*)v24 = unknown_xmm15_c087e7;
    uint64_t v25 = runtime_convTstring(*(uint64_t*)v22, *(uint64_t*)v23) /* arguments inferred */;
    *(uint64_t*)v24 = (uint64_t)&g_c42c20;
    *(uint64_t*)(v1 - 0x30) = v25;
    fmt_Fprintln(&g_1011dc0, g_197dbd8, v24, 1, 1) /* arguments inferred */;
}
