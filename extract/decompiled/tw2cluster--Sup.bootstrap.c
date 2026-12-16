struct s_51f0e0_1 {
    uint8_t pad_0[0x70];
    struct s_51f0e0_2 *field_70;
    uint8_t pad_78[0x20];
    uint64_t field_98;
};
struct s_51f0e0_2 {
    uint8_t pad_0[0x18];
    uint64_t field_18;
    uint64_t field_20;
};
struct s_51f0e0_3 {
    uint8_t pad_0[0x80];
    uint64_t field_80;
    uint64_t field_88;
};
struct s_51f0e0_4 {
    uint8_t pad_0[0x40];
    uint64_t field_40;
    uint8_t pad_48[0xd8];
    uint64_t field_120;
};
// assumes: go_internal_amd64 at 15 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main___Sup__bootstrap(uint64_t rax) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_51f2f4 + 8);
        v1 = unknown_rsp_51f2f4;
        v2 = unknown_r14_51f2f4;
        v3 = unknown_rbp_51f2f4;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = v1 + 8;
    *(uint64_t*)v5 = v4;
    tx2_internal_logg___Logger__Info(*(uint64_t*)(v4 + 0x78), &g_56ab55, 0x1e) /* arguments inferred */;
    struct s_51f0e0_1 *v6 = (struct s_51f0e0_1 *)*(uint64_t*)v5;
    struct s_51f0e0_2 *v7 = v6->field_70;
    main_snapshot(v6->field_98, v7->field_18, v7->field_20) /* arguments inferred */;
    struct s_51f0e0_3 *v8 = (struct s_51f0e0_3 *)*(uint64_t*)v5;
    uint64_t v9 = v8->field_80;
    uint64_t v10 = v1 - 0x20;
    *(uint64_t*)v10 = v9;
    uint64_t v11 = v8->field_88;
    uint64_t v12 = v1 - 0x30;
    *(uint64_t*)v12 = v11;
    uint64_t v13 = 0;
    uint64_t v14 = 0;
    while ((int64_t)v13 < (int64_t)v11) {
        uint64_t v15 = v1 - 0x38;
        *(uint64_t*)v15 = v13;
        uint64_t v16 = v1 - 0x40;
        *(uint64_t*)v16 = v14;
        uint64_t v17 = *(uint64_t*)(v9 + v13 * 8);
        uint64_t v18 = v1 - 0x28;
        *(uint64_t*)v18 = v17;
        if ((uint8_t)main___svcState__running(v17) /* arguments inferred */ == 0) {
            uint64_t v19 = main___Sup__depsReady(*(uint64_t*)v5, *(uint64_t*)v18) /* arguments inferred */;
            if ((uint8_t)v19 == 0) {
                uint64_t v20 = main___Svc__label(*(uint64_t*)(*(uint64_t*)v18)) /* arguments inferred */;
                uint64_t v21 = v1 - 0x18;
                *(uint128_t*)v21 = unknown_xmm15_51f21a;
                uint64_t v22 = runtime_convTstring(v20) /* arguments inferred */;
                *(uint64_t*)v21 = (uint64_t)&g_53b540;
                *(uint64_t*)(v1 - 0x10) = v22;
                uint64_t v23 = fmt_Sprintf(&g_56fb00, 0x44, v21, 1, 1) /* arguments inferred */;
                tx2_internal_logg___Logger__Info(*(uint64_t*)(*(uint64_t*)v5 + 0x78), v23) /* arguments inferred */;
                v14 = *(uint64_t*)v16;
            } else {
                uint64_t v24 = time_Now(v19) /* arguments inferred */;
                if ((uint8_t)main___Sup__spawn(*(uint64_t*)v5, *(uint64_t*)v18, v24) /* arguments inferred */ != 0) {
                    *(uint64_t*)(*(uint64_t*)v18 + 0x50) = 0;
                    struct s_51f0e0_4 *v25 = (struct s_51f0e0_4 *)*(uint64_t*)v5;
                    v25->field_120 = v25->field_120 - 1;
                    time_Sleep(v25->field_40 * 0xf4240) /* arguments inferred */;
                    v14 = *(uint64_t*)v16 + 1;
                } else {
                    v14 = *(uint64_t*)v16;
                }
            }
        } else {
            v14 = *(uint64_t*)v16;
        }
        v13 = *(uint64_t*)v15 + 1;
        v9 = *(uint64_t*)v10;
        v11 = *(uint64_t*)v12;
    }
    uint64_t v26 = v1 - 0x18;
    *(uint128_t*)v26 = unknown_xmm15_51f12d;
    uint64_t v27 = runtime_convT64(v14) /* arguments inferred */;
    *(uint64_t*)v26 = (uint64_t)&g_53ae00;
    *(uint64_t*)(v1 - 0x10) = v27;
    uint64_t v28 = fmt_Sprintf(&g_56f708, 0x3c, v26, 1, 1) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)(*(uint64_t*)v5 + 0x78), v28) /* arguments inferred */;
}
