struct s_628c20_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
struct s_628c20_2 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 8 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main_copySelected(uint64_t rax) {
    extern uint64_t g_bf6548, g_b9f1b0, g_ba0a60, g_ba0a68, g_bf6560;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_628d60 + 8);
        v1 = unknown_rsp_628d60;
        v2 = unknown_r14_628d60;
        v3 = unknown_rbp_628d60;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = v1 - 0x18;
    *(uint64_t*)v5 = v4;
    uint64_t v6 = v1 - 0x28;
    *(uint64_t*)v6 = g_bf6548;
    struct s_628c20_1 *v7 = (struct s_628c20_1 *)runtime_newobject(&g_64faa0) /* arguments inferred */;
    v7->field_0 = *(uint64_t*)v6;
    v7->field_8 = 0x100c;
    v7->field_10 = 0xffffffffffffffff;
    v7->field_18 = 2;
    uint64_t v8 = (int32_t)syscall___LazyProc__Call(g_b9f1b0, v7, 4, 4) /* arguments inferred */;
    if ((int64_t)v8 < 0 || (int64_t)g_ba0a68 <= (int64_t)v8) return;
    struct s_628c20_2 *v9 = (struct s_628c20_2 *)(g_ba0a60 + (v8 + v8 * 8) * 8);
    uint64_t v10 = v9->field_0;
    uint64_t v11 = v1 - 0x10;
    *(uint64_t*)v11 = v10;
    uint64_t v12 = v9->field_8;
    uint64_t v13 = v1 - 0x20;
    *(uint64_t*)v13 = v12;
    if ((uint8_t)main_setClipboard(*(uint64_t*)v5, v10, v12) /* arguments inferred */ != 0) {
        uint64_t v14 = main_prettyCode(*(uint64_t*)v11, *(uint64_t*)v13) /* arguments inferred */;
        uint64_t v15 = runtime_concatstring3(0, &g_699158, 0xc, v14) /* arguments inferred */;
        if (g_bf6560 == 0) return;
        main_setText(g_bf6560, v15) /* arguments inferred */;
        return;
    }
    if (g_bf6560 == 0) return;
    main_setText(g_bf6560, &g_6a98d6, 0x3f) /* arguments inferred */;
}
