struct s_7780a0_1 {
    uint8_t pad_0[0x38];
    uint64_t field_38;
    uint64_t field_40;
};
struct s_7780a0_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_7780a0_3 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
// assumes: go_internal_amd64 at 26 calls with inferred arguments
uint64_t main___app__createWindow(uint64_t rax) {
    extern uint32_t g_193bc50;
    extern uint64_t g_18e3de8, g_18e3e28, g_18e3e68, g_18e3d78, g_18e3ee8, g_18e3f08, g_18e3dd0, g_18e3ed0;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    while (v1 - 0x38 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_778414 + 8);
        v1 = unknown_rsp_778414;
        v2 = unknown_r14_778414;
        v3 = unknown_rbp_778414;
    }
    uint64_t v5 = v1 - 8;
    *(uint64_t*)v5 = v3;
    uint64_t v6 = v1 + 8;
    *(uint64_t*)v6 = v4;
    uint64_t v7 = runtime_newobject(&g_7c4960) /* arguments inferred */;
    uint64_t v8 = syscall___LazyProc__Call(g_18e3de8, v7, 1, 1) /* arguments inferred */;
    uint64_t v9 = v1 - 0x88;
    *(uint64_t*)v9 = v8;
    uint64_t v10 = main_mustUTF16(&g_801b3d, 0xf) /* arguments inferred */;
    uint64_t v11 = v1 - 0x80;
    *(uint64_t*)v11 = v10;
    uint64_t v12 = runtime_newobject(&g_7efde0) /* arguments inferred */;
    uint64_t v13 = v1 - 0x60;
    *(uint64_t*)v13 = v12;
    uint64_t v14 = syscall_compileCallback(&g_7ce680, &g_9ea428, 1) /* arguments inferred */;
    uint64_t v15 = v1 - 0x98;
    *(uint64_t*)v15 = v14;
    uint64_t v16 = runtime_newobject(&g_7c5260) /* arguments inferred */;
    *(uint64_t*)(v16 + 8) = 0x7f00;
    uint64_t v17 = syscall___LazyProc__Call(g_18e3e28, v16, 2, 2) /* arguments inferred */;
    uint64_t v18 = v1 - 0x58;
    uint64_t v19 = v1 - 0xc8;
    *(uint64_t*)v19 = v5;
    uint64_t v20 = sub_462e5a(v17) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x50) = *(uint64_t*)v15;
    *(uint64_t*)(v1 - 0x40) = *(uint64_t*)v9;
    *(uint64_t*)(v1 - 0x30) = v20;
    *(uint64_t*)(v1 - 0x18) = *(uint64_t*)v11;
    if (g_193bc50 != 0) {
        runtime_typedmemmove(&g_7efde0, *(uint64_t*)v13, v18) /* arguments inferred */;
    } else {
        *(uint64_t*)v19 = *(uint64_t*)v19;
        sub_462e5a(v20) /* arguments inferred */;
    }
    uint64_t v21 = *(uint64_t*)v13;
    *(uint32_t*)v21 = 0x50;
    uint64_t v22 = v1 - 0x68;
    *(uint64_t*)v22 = v21;
    uint64_t v23 = runtime_newobject(&g_7c4960) /* arguments inferred */;
    *(uint64_t*)v23 = *(uint64_t*)v22;
    syscall___LazyProc__Call(g_18e3e68, v23, 1, 1) /* arguments inferred */;
    uint64_t v24 = main_mustUTF16(&g_810f8a, 0x1c) /* arguments inferred */;
    uint64_t v25 = v1 - 0x70;
    *(uint64_t*)v25 = *(uint64_t*)v11;
    uint64_t v26 = v1 - 0x78;
    *(uint64_t*)v26 = v24;
    uint64_t *v27 = (uint64_t *)runtime_newobject(&g_7c3b80) /* arguments inferred */;
    v27[1] = *(uint64_t*)v25;
    v27[2] = *(uint64_t*)v26;
    v27[3] = 0x2cf0000;
    v27[4] = v27[5] = 0x80000000;
    struct s_7780a0_1 *v28 = (struct s_7780a0_1 *)*(uint64_t*)v6;
    v27[6] = v28->field_38 + 0x10;
    v27[7] = v28->field_40 + 0x27;
    *(uint128_t*)(v27 + 8 /* 0x40 bytes */) = unknown_xmm15_778270;
    v27[0xa] = *(uint64_t*)v9;
    v27[0xb] = 0;
    uint64_t v29 = syscall___LazyProc__Call(g_18e3d78, v27, 0xc, 0xc) /* arguments inferred */;
    uint64_t v30 = v1 - 0x90;
    *(uint64_t*)v30 = v29;
    *(uint64_t*)(*(uint64_t*)v6 + 8) = v29;
    struct s_7780a0_2 *v31 = (struct s_7780a0_2 *)runtime_newobject(&g_7c5260) /* arguments inferred */;
    v31->field_0 = *(uint64_t*)v30;
    v31->field_8 = 5;
    syscall___LazyProc__Call(g_18e3ee8, v31, 2, 2) /* arguments inferred */;
    uint64_t v32 = runtime_newobject(&g_7c4960) /* arguments inferred */;
    *(uint64_t*)v32 = *(uint64_t*)v30;
    syscall___LazyProc__Call(g_18e3f08, v32, 1, 1) /* arguments inferred */;
    uint64_t v33 = runtime_newobject(&g_7c4960) /* arguments inferred */;
    *(uint64_t*)v33 = *(uint64_t*)v30;
    uint64_t v34 = syscall___LazyProc__Call(g_18e3dd0, v33, 1, 1) /* arguments inferred */;
    uint64_t *v35 = *(uint64_t **)v6;
    v35[2] = v34;
    main___app__createDIB(v35) /* arguments inferred */;
    main___app__createEdits(*(uint64_t*)v6) /* arguments inferred */;
    struct s_7780a0_3 *v36 = (struct s_7780a0_3 *)runtime_newobject(&g_7c5c20) /* arguments inferred */;
    v36->field_0 = *(uint64_t*)v30;
    v36->field_8 = 1;
    v36->field_10 = 0x10;
    v36->field_18 = 0;
    return syscall___LazyProc__Call(g_18e3ed0, v36, 4, 4) /* arguments inferred */;
}
