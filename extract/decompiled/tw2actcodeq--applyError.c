struct s_628ae0_1 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 8 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main_applyError() {
    extern uint32_t g_bf6484, g_bf6518;
    extern uint64_t g_bf6520, g_b9f110, g_b9ffb0, g_b9ffb8, g_bf6560;
    uint64_t v14, v15;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_628c11;
        v2 = unknown_r14_628c11;
        v3 = unknown_rbp_628c11;
    }
    *(uint64_t*)(v1 - 8) = v3;
    g_bf6484 = 0;
    struct s_628ae0_1 *v4 = (struct s_628ae0_1 *)runtime_newobject(&g_64f560) /* arguments inferred */;
    v4->field_0 = g_bf6520;
    v4->field_8 = 1;
    syscall___LazyProc__Call(g_b9f110, v4, 2, 2) /* arguments inferred */;
    uint32_t v5 = g_bf6518;
    bool v6 = v5 == 0;
    g_bf6518 = v6 ? 1 : v5;
    if (!v6) sync___Mutex__lockSlow(&g_bf6518) /* arguments inferred */;
    uint64_t v7 = g_b9ffb0;
    uint64_t v8 = v1 - 0x10;
    *(uint64_t*)v8 = v7;
    uint64_t v9 = g_b9ffb8;
    uint64_t v10 = v1 - 0x38;
    *(uint64_t*)v10 = v9;
    uint32_t v11 = g_bf6518;
    g_bf6518 = v11 - 1;
    uint32_t v12 = v11 - 1;
    if (v12 != 0) {
        sync___Mutex__unlockSlow(&g_bf6518, v12, v12) /* arguments inferred */;
        v7 = *(uint64_t*)v8;
        v9 = *(uint64_t*)v10;
    }
    uint64_t v13;
    strings_TrimSpace(v7, v9, &rbx=v13) /* arguments inferred */;
    if (v13 != 0) {
        v14 = *(uint64_t*)v10;
        v15 = *(uint64_t*)v8;
    } else {
        v15 = (uint64_t)&g_699188;
        v14 = 0xc;
    }
    uint64_t v16 = runtime_concatstring2(v1 - 0x30, &g_69805a, 9, v15, v14) /* arguments inferred */;
    if (g_bf6560 != 0) main_setText(g_bf6560, v16) /* arguments inferred */;
}
