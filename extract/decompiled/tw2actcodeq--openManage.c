struct s_628f20_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_628f20_2 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 26 calls with inferred arguments
uint64_t main_openManage(uint64_t rax) {
    extern uint32_t g_bf648c, g_bf69a0;
    extern uint64_t g_b9f130, g_b9f170, g_b9f178, g_b9f1a8, g_bf65a8, g_b9f1e8, g_b9f1f8, g_b9f1c8;
    uint64_t v5;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    while (true) {
        v5 = v1 - 0x60;
        if (v5 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_6292e0 + 8);
        v1 = unknown_rsp_6292e0;
        v2 = unknown_r14_6292e0;
        v3 = unknown_rbp_6292e0;
    }
    uint64_t v6 = v1 - 0xe0;
    uint64_t v7 = v1 - 8;
    *(uint64_t*)v7 = v3;
    if (g_bf648c == 1) {
        struct s_628f20_2 *v8 = (struct s_628f20_2 *)runtime_newobject(&g_64f560) /* arguments inferred */;
        v8->field_0 = g_bf65a8;
        v8->field_8 = 9;
        syscall___LazyProc__Call(g_b9f1e8, v8, 2, 2) /* arguments inferred */;
        uint64_t v9 = runtime_newobject(&g_64ee40) /* arguments inferred */;
        *(uint64_t*)v9 = g_bf65a8;
        return syscall___LazyProc__Call(g_b9f1c8, v9, 1, 1) /* arguments inferred */;
    }
    uint64_t v10 = v1 - 0x78;
    *(uint64_t*)v10 = v4;
    uint64_t v11 = runtime_newobject(&g_64ee40) /* arguments inferred */;
    uint64_t v12;
    uint64_t v14;
    uint64_t v13 = syscall___LazyProc__Call(g_b9f130, v11, 1, 1, &rcx=v12, &rdi=v14) /* arguments inferred */;
    uint64_t v15 = v1 - 0x88;
    *(uint64_t*)v15 = v13;
    uint64_t v17;
    uint64_t v18;
    uint64_t v16 = syscall_UTF16FromString(&g_69b7be, 0x13, /*?*/ v12, /*?*/ v14, &rbx=v17, &rdi=v18) /* arguments inferred */;
    if (v18 == 0) {
        if (v17 == 0) {
            runtime_panicIndex(0) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
    } else {
        v16 = 0;
    }
    uint64_t v19 = v1 - 0x70;
    *(uint64_t*)v19 = v16;
    uint64_t v20 = runtime_newobject(&g_64f560) /* arguments inferred */;
    *(uint64_t*)(v20 + 8) = 0x7f00;
    uint64_t v21 = syscall___LazyProc__Call(g_b9f170, v20, 2, 2) /* arguments inferred */;
    uint64_t v22 = v1 - 0x80;
    *(uint64_t*)v22 = v21;
    uint64_t v23 = runtime_newobject(&g_64f560) /* arguments inferred */;
    *(uint64_t*)(v23 + 8) = 0x7f00;
    uint64_t v24 = syscall___LazyProc__Call(g_b9f178, v23, 2, 2) /* arguments inferred */;
    uint64_t v25 = v1 - 0x90;
    *(uint64_t*)v25 = v24;
    *(uint64_t*)v5 = runtime_newobject(&g_68a200) /* arguments inferred */;
    uint64_t v26 = syscall_compileCallback(&g_65b260, &g_6c6cb0, 1) /* arguments inferred */;
    uint64_t v27 = v1 - 0x58;
    uint64_t v28 = v1 - 0xf0;
    *(uint64_t*)v28 = v7;
    uint64_t v29 = sub_46379a(v26) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x50) = v29;
    *(uint64_t*)(v1 - 0x40) = *(uint64_t*)v15;
    *(uint64_t*)(v1 - 0x38) = *(uint64_t*)v25;
    *(uint64_t*)(v1 - 0x30) = *(uint64_t*)v22;
    *(uint64_t*)(v1 - 0x18) = *(uint64_t*)v19;
    *(uint64_t*)(v1 - 0x10) = *(uint64_t*)v25;
    if (g_bf69a0 != 0) {
        runtime_typedmemmove(&g_68a200, *(uint64_t*)v5, v27) /* arguments inferred */;
    } else {
        *(uint64_t*)v28 = *(uint64_t*)v28;
        sub_46379a(v29) /* arguments inferred */;
    }
    uint64_t v30 = v1 - 0x68;
    *(uint64_t*)v30 = *(uint64_t*)v5;
    uint64_t v31 = runtime_newobject(&g_64ee40) /* arguments inferred */;
    *(uint64_t*)v31 = *(uint64_t*)v30;
    syscall___LazyProc__Call(g_b9f1a8, v31, 1, 1) /* arguments inferred */;
    *(uint32_t*)v6 = 0x2bc;
    *(uint128_t*)(v1 - 0xd8) = unknown_xmm15_629147;
    uint64_t v32 = main_createWindow(0, &g_69b7be, 0x13, &g_6a3933, 0x24, 0x10cf0000, 0x80000000, 0x80000000, 0x384) /* arguments inferred */;
    g_bf65a8 = v32;
    if (v32 != 0) {
        struct s_628f20_1 *v33 = (struct s_628f20_1 *)runtime_newobject(&g_64f560) /* arguments inferred */;
        v33->field_0 = g_bf65a8;
        v33->field_8 = 5;
        syscall___LazyProc__Call(g_b9f1e8, v33, 2, 2) /* arguments inferred */;
        uint64_t v34 = runtime_newobject(&g_64ee40) /* arguments inferred */;
        *(uint64_t*)v34 = g_bf65a8;
        uint64_t v35 = syscall___LazyProc__Call(g_b9f1f8, v34, 1, 1) /* arguments inferred */;
        g_bf648c = 1;
        return v35;
    }
    return main_messageBox(*(uint64_t*)v10, &g_6a4951, 0x27, &g_6a390f, 0x24) /* arguments inferred */;
}
