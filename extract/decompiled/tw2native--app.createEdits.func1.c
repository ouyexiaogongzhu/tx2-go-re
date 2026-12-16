// assumes: go_internal_amd64 at 4 calls with inferred arguments
uint64_t main___app__createEdits_func1(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi) {
    extern uint64_t g_18e3d78;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rsi;
    uint64_t v6 = rdi;
    uint64_t v7 = rcx;
    uint64_t v8 = rbx;
    uint64_t v9 = rdx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v8;
        *(uint64_t*)(v1 + 0x18) = v7;
        *(uint64_t*)(v1 + 0x20) = v6;
        *(uint64_t*)(v1 + 0x28) = v5;
        runtime_morestack(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_778ab8 + 8);
        v8 = *(uint64_t*)(unknown_rsp_778ab8 + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_778ab8 + 0x18);
        v6 = *(uint64_t*)(unknown_rsp_778ab8 + 0x20);
        v5 = *(uint64_t*)(unknown_rsp_778ab8 + 0x28);
        v1 = unknown_rsp_778ab8;
        v2 = unknown_r14_778ab8;
        v3 = unknown_rbp_778ab8;
        v9 = unknown_rdx_778ab8;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v10 = v1 + 8;
    *(uint64_t*)v10 = v4;
    uint64_t v11 = v1 + 0x28;
    *(uint64_t*)v11 = v5;
    uint64_t v12 = v1 + 0x20;
    *(uint64_t*)v12 = v6;
    uint64_t v13 = v1 + 0x18;
    *(uint64_t*)v13 = v7;
    uint64_t v14 = v1 + 0x10;
    *(uint64_t*)v14 = v8;
    uint64_t v15 = v1 - 0x18;
    *(uint64_t*)v15 = *(uint64_t*)(v9 + 8);
    uint64_t v16 = main_mustUTF16(&g_7fb29d, 4, v7, v6, v5) /* arguments inferred */;
    uint64_t v17 = v1 - 0x10;
    *(uint64_t*)v17 = v16;
    uint64_t *v18 = (uint64_t *)runtime_newobject(&g_7c3b80) /* arguments inferred */;
    v18[1] = *(uint64_t*)v17;
    v18[2] = 0;
    v18[3] = *(uint64_t*)v10 | 0x44000000;
    v18[4] = *(uint64_t*)v14;
    v18[5] = *(uint64_t*)v13;
    v18[6] = *(uint64_t*)v12;
    v18[7] = *(uint64_t*)v11;
    v18[8] = *(uint64_t*)(*(uint64_t*)v15 + 8);
    *(uint128_t*)(v18 + 9 /* 0x48 bytes */) = unknown_xmm15_778a17;
    v18[0xb] = 0;
    return syscall___LazyProc__Call(g_18e3d78, v18, 0xc, 0xc) /* arguments inferred */;
}
