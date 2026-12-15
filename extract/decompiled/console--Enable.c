struct s_4e3920_1 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 10 calls with inferred arguments
uint64_t tx2_internal_console_Enable() {
    extern uint32_t g_19d7cc0;
    extern uint64_t g_1964438, g_197dbe8, g_197e298, g_197e2a0, g_197e2a8;
    uint64_t v6;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_4e3ab8;
        v2 = unknown_r14_4e3ab8;
        v3 = unknown_rbp_4e3ab8;
    }
    *(uint64_t*)(v1 - 8) = v3;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierCX(/* unknown arguments */);
    } else {
        g_1964438 = (uint64_t)&g_dc0b38;
    }
    uint64_t v4 = runtime_newobject(&g_c42e20) /* arguments inferred */;
    uint64_t v5 = v1 - 0x10;
    *(uint64_t*)v5 = v4;
    v6 = (g_197dbe8 == 0) ? 0xffffffffffffffff : *(uint64_t*)(*(uint64_t*)(g_197dbe8) + 0x10);
    uint64_t v7 = v1 - 0x20;
    *(uint64_t*)v7 = v6;
    struct s_4e3920_1 *v8 = (struct s_4e3920_1 *)runtime_newobject(&g_c463e0) /* arguments inferred */;
    v8->field_0 = *(uint64_t*)v7;
    v8->field_8 = *(uint64_t*)v5;
    if (syscall___LazyProc__Call(g_197e298, v8, 2, 2) /* arguments inferred */ == 0) return (uint64_t)&g_dc0b38;
    uint64_t v9 = syscall___LazyProc__Call(g_197e2a0, 0, 0, 0) /* arguments inferred */;
    if (v9 == 0 || v9 == 0xfde9) return (uint64_t)&g_dc0b38;
    uint64_t v10 = v1 - 0x18;
    *(uint64_t*)v10 = v9;
    uint64_t v11 = runtime_newobject(&g_c453c0) /* arguments inferred */;
    *(uint64_t*)v11 = 0xfde9;
    if (syscall___LazyProc__Call(g_197e2a8, v11, 1, 1) /* arguments inferred */ == 0) return (uint64_t)&g_dc0b38;
    uint64_t v12 = runtime_newobject(&g_c6f240) /* arguments inferred */;
    *(uint64_t*)v12 = (uint64_t)tx2_internal_console_Enable_func2 /* 0x4e3ae0 */;
    *(uint64_t*)(v12 + 8) = *(uint64_t*)v10;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrier(v12) /* arguments inferred */;
    } else {
        g_1964438 = v12;
    }
    return g_1964438;
}
