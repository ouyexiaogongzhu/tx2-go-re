// assumes: go_internal_amd64 at 4 calls with inferred arguments
uint64_t main_createFont(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    extern uint64_t g_18e3d60;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rcx;
    uint64_t v5 = rax;
    uint8_t v6 = rbx;
    uint64_t v7 = rdi;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v5;
        *(uint8_t*)(v1 + 0x10) = v6;
        *(uint64_t*)(v1 + 0x18) = v4;
        *(uint64_t*)(v1 + 0x20) = v7;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_7a9ce4 + 8);
        v6 = *(uint8_t*)(unknown_rsp_7a9ce4 + 0x10);
        v4 = *(uint64_t*)(unknown_rsp_7a9ce4 + 0x18);
        v7 = *(uint64_t*)(unknown_rsp_7a9ce4 + 0x20);
        v1 = unknown_rsp_7a9ce4;
        v2 = unknown_r14_7a9ce4;
        v3 = unknown_rbp_7a9ce4;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 0x18) = v4;
    uint64_t v8 = v1 + 8;
    *(uint64_t*)v8 = v5;
    uint64_t v9 = v1 + 0x10;
    *(uint8_t*)v9 = v6;
    uint64_t v10 = main_mustUTF16(v4, v7, v4, v7) /* arguments inferred */;
    uint64_t v11 = v1 - 0x10;
    *(uint64_t*)v11 = v10;
    uint64_t *v12 = (uint64_t *)runtime_newobject(&g_7c3ee0) /* arguments inferred */;
    *v12 = 0 - *(uint64_t*)v8;
    *(uint128_t*)(v12 + 1 /* 8 bytes */) = unknown_xmm15_7a9c40;
    v12[3] = 0;
    v12[4] = (uint64_t)(*(uint8_t*)v9 != 0 ? 0x2bc : 0x190);
    *(uint128_t*)(v12 + 5 /* 0x28 bytes */) = unknown_xmm15_7a9c40;
    v12[7] = 0;
    v12[8] = 0x86;
    *(uint128_t*)(v12 + 9 /* 0x48 bytes */) = unknown_xmm15_7a9c40;
    v12[0xb] = 4;
    v12[0xc] = 0;
    v12[0xd] = *(uint64_t*)v11;
    return syscall___LazyProc__Call(g_18e3d60, v12, 0xe, 0xe) /* arguments inferred */;
}
