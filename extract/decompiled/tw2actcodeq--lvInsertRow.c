struct s_62fd60_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
struct s_62fd60_2 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 10 calls with inferred arguments; the return value is not shown: every call in the image (4 sites) overwrites the result registers before reading them
void main_lvInsertRow(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi) {
    extern uint32_t g_bf69a0;
    extern uint64_t g_b9f1b0;
    uint64_t v28;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rcx;
    uint64_t v5 = rdi;
    uint64_t v6 = rbx;
    uint64_t v7 = rax;
    uint64_t v8 = rsi;
    while (v1 - 0x28 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v7;
        *(uint64_t*)(v1 + 0x10) = v6;
        *(uint64_t*)(v1 + 0x18) = v4;
        *(uint64_t*)(v1 + 0x20) = v5;
        *(uint64_t*)(v1 + 0x28) = v8;
        runtime_morestack_noctxt(/* unknown arguments */);
        v7 = *(uint64_t*)(unknown_rsp_62ff79 + 8);
        v6 = *(uint64_t*)(unknown_rsp_62ff79 + 0x10);
        v4 = *(uint64_t*)(unknown_rsp_62ff79 + 0x18);
        v5 = *(uint64_t*)(unknown_rsp_62ff79 + 0x20);
        v8 = *(uint64_t*)(unknown_rsp_62ff79 + 0x28);
        v1 = unknown_rsp_62ff79;
        v2 = unknown_r14_62ff79;
        v3 = unknown_rbp_62ff79;
    }
    uint64_t v9 = v1 - 8;
    *(uint64_t*)v9 = v3;
    uint64_t v10 = v1 + 0x18;
    *(uint64_t*)v10 = v4;
    if (v5 == 0) return;
    uint64_t v11 = v1 + 0x20;
    *(uint64_t*)v11 = v5;
    uint64_t v12 = v1 + 0x10;
    *(uint64_t*)v12 = v6;
    *(uint64_t*)v10 = v4;
    uint64_t v13 = v1 + 8;
    *(uint64_t*)v13 = v7;
    uint64_t v15;
    uint64_t v14;
    uint64_t v16 = syscall_UTF16FromString(*(uint64_t*)v4, *(uint64_t*)(v4 + 8), v4, v5, v8, &rbx=v15, &rdi=v14) /* arguments inferred */;
    if (v14 == 0) {
        if (v15 == 0) {
            runtime_panicIndex(0) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
    } else {
        v16 = 0;
    }
    uint64_t v17 = v1 - 0x78;
    *(uint64_t*)v17 = v16;
    uint64_t v18 = runtime_newobject(&g_68c1a0) /* arguments inferred */;
    uint64_t *v19 = *(uint64_t **)v10;
    uint64_t v20 = v1 - 0x60;
    uint64_t v21 = v19[1];
    *(uint64_t*)v20 = 1;
    uint64_t v22 = v1 - 0x58;
    uint64_t v23 = v1 - 0xb8;
    *(uint64_t*)v23 = v9;
    uint64_t v24 = sub_46379a(v18) /* arguments inferred */;
    uint64_t v25 = *(uint64_t*)v23;
    uint64_t v26 = *(uint64_t*)v12;
    *(uint32_t*)(v1 - 0x5c) = v26;
    *(uint64_t*)(v1 - 0x48) = *(uint64_t*)v17;
    *(uint32_t*)(v1 - 0x40) = v21 + 1;
    if (g_bf69a0 != 0) {
        uint64_t v27 = v1 - 0x68;
        *(uint64_t*)v27 = v24;
        runtime_typedmemmove(&g_68c1a0, v24, v20) /* arguments inferred */;
        v28 = *(uint64_t*)v27;
    } else {
        *(uint64_t*)v24 = *(uint64_t*)v20;
        *(uint64_t*)v23 = v25;
        v28 = sub_46379a(v24, v26, v19, v24 + 8, v22) /* arguments inferred */;
    }
    uint64_t v29 = v1 - 0x70;
    *(uint64_t*)v29 = v28;
    struct s_62fd60_1 *v30 = (struct s_62fd60_1 *)runtime_newobject(&g_64faa0) /* arguments inferred */;
    v30->field_0 = *(uint64_t*)v13;
    v30->field_8 = 0x104d;
    v30->field_10 = 0;
    v30->field_18 = *(uint64_t*)v29;
    syscall___LazyProc__Call(g_b9f1b0, v30, 4, 4) /* arguments inferred */;
    uint64_t v31 = 1;
    while ((int64_t)*(uint64_t*)v11 > (int64_t)v31) {
        uint64_t v32 = v1 - 0x80;
        *(uint64_t*)v32 = v31;
        struct s_62fd60_2 *v33 = (struct s_62fd60_2 *)(*(uint64_t*)v10 + (v31 << 4));
        main_lvSetText(*(uint64_t*)v13, *(uint64_t*)v12, v31, v33->field_0, v33->field_8) /* arguments inferred */;
        v31 = *(uint64_t*)v32 + 1;
    }
}
