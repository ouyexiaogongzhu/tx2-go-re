struct s_779bc0_1 {
    uint8_t pad_0[0x10];
    uint64_t field_10;
    uint64_t field_18;
};
struct s_779bc0_2 {
    uint8_t pad_0[0x38];
    uint64_t field_38;
    uint64_t field_40;
};
struct s_779bc0_3 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_779bc0_4 {
    uint8_t pad_0[0x10];
    uint64_t field_10;
    uint8_t pad_18[0x20];
    uint64_t field_38;
    uint64_t field_40;
};
// assumes: go_internal_amd64 at 10 calls with inferred arguments
uint64_t main___app__blit(uint64_t *rax) {
    extern uint64_t g_18e3dc0, g_18e3ec0, g_18e3ef8;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t *v4 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = (uint64_t)v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t **)(unknown_rsp_779db8 + 8);
        v1 = unknown_rsp_779db8;
        v2 = unknown_r14_779db8;
        v3 = unknown_rbp_779db8;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = v1 + 8;
    *(uint64_t*)v5 = (uint64_t)v4;
    uint64_t v6 = (v4[7] * v4[8]) << 2;
    uint64_t v7 = v1 - 0x58;
    *(uint64_t*)v7 = v6;
    uint64_t v8 = v4[5];
    uint64_t v9 = v1 - 0x18;
    *(uint64_t*)v9 = v8;
    runtime_unsafeslice(&g_7c35c0, v8, v6) /* arguments inferred */;
    uint64_t *v10 = *(uint64_t **)v5;
    struct s_779bc0_1 *v11 = (struct s_779bc0_1 *)v10[6];
    uint64_t v12 = v11->field_18;
    uint64_t v13 = *(uint64_t*)v7;
    if (v11->field_10 != *(uint64_t*)v9) {
        runtime_memmove(*(uint64_t*)v9, v11->field_10, ((int64_t)v12 < (int64_t)v13 ? v12 : v13)) /* arguments inferred */;
        v10 = *(uint64_t **)v5;
    }
    main___app__paintLabels(v10, v10[3]) /* arguments inferred */;
    uint64_t v14 = runtime_newobject(&g_7ef060) /* arguments inferred */;
    uint64_t v15 = v1 - 0x10;
    *(uint64_t*)v15 = v14;
    uint64_t v16 = v1 - 0x50;
    *(uint64_t*)v16 = 0x28;
    uint64_t v17 = v1 - 0x48;
    *(uint64_t*)v17 = 0x20000100000000;
    *(uint64_t*)(v1 - 0x40) = 0;
    uint64_t v18 = v1 - 0x38;
    *(uint128_t*)v18 = unknown_xmm15_779c54;
    struct s_779bc0_2 *v19 = (struct s_779bc0_2 *)*(uint64_t*)v5;
    *(uint32_t*)(v1 - 0x4c) = v19->field_38;
    *(uint32_t*)v17 = 0 - v19->field_40;
    *(uint64_t*)v14 = *(uint64_t*)v16;
    *(uint128_t*)(v14 + 8) = *(uint128_t*)v17;
    *(uint128_t*)(v14 + 0x18) = *(uint128_t*)v18;
    syscall___LazyProc__Call(g_18e3dc0, 0, 0, 0) /* arguments inferred */;
    struct s_779bc0_3 *v20 = (struct s_779bc0_3 *)runtime_newobject(&g_7c5260) /* arguments inferred */;
    v20->field_0 = *(uint64_t*)(*(uint64_t*)v5 + 0x10);
    v20->field_8 = 4;
    syscall___LazyProc__Call(g_18e3ec0, v20, 2, 2) /* arguments inferred */;
    uint64_t v21 = v1 - 0x20;
    *(uint64_t*)v21 = *(uint64_t*)(*(uint64_t*)v5 + 0x28);
    uint64_t v22 = v1 - 0x28;
    *(uint64_t*)v22 = *(uint64_t*)v15;
    uint64_t *v23 = (uint64_t *)runtime_newobject(&g_7c3dc0) /* arguments inferred */;
    struct s_779bc0_4 *v24 = (struct s_779bc0_4 *)*(uint64_t*)v5;
    *v23 = v24->field_10;
    *(uint128_t*)(v23 + 1 /* 8 bytes */) = unknown_xmm15_779d2f;
    v23[3] = v24->field_38;
    v23[4] = v24->field_40;
    *(uint128_t*)(v23 + 5 /* 0x28 bytes */) = unknown_xmm15_779d2f;
    v23[7] = v24->field_38;
    v23[8] = v24->field_40;
    v23[9] = *(uint64_t*)v21;
    v23[0xa] = *(uint64_t*)v22;
    v23[0xb] = 0;
    v23[0xc] = 0xcc0020;
    return syscall___LazyProc__Call(g_18e3ef8, v23, 0xd, 0xd) /* arguments inferred */;
}
