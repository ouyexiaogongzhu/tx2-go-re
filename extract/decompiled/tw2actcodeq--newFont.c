// assumes: go_internal_amd64 at 5 calls with inferred arguments
uint64_t main_newFont(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint64_t g_b9f0d8;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint32_t v5 = rax;
    uint64_t v6 = rcx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint32_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint32_t*)(unknown_rsp_62f988 + 8);
        v4 = *(uint64_t*)(unknown_rsp_62f988 + 0x10);
        v6 = *(uint64_t*)(unknown_rsp_62f988 + 0x18);
        v1 = unknown_rsp_62f988;
        v2 = unknown_r14_62f988;
        v3 = unknown_rbp_62f988;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 0x10) = v4;
    uint64_t v7 = v1 + 8;
    *(uint32_t*)v7 = v5;
    uint64_t v8;
    uint64_t v10;
    uint64_t v9 = syscall_UTF16FromString(v4, v6, v6, &rbx=v8, &rdi=v10) /* arguments inferred */;
    if (v10 != 0) {
        v9 = 0;
    } else if (v8 == 0) {
        runtime_panicIndex(0) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    *(uint64_t*)(v1 - 0x18) = v9;
    uint64_t v11 = v1 - 0x10;
    *(uint64_t*)v11 = v9;
    uint64_t *v12 = (uint64_t *)runtime_newobject(&g_64e3c0) /* arguments inferred */;
    *v12 = (int32_t)*(uint32_t*)v7;
    *(uint128_t*)(v12 + 1 /* 8 bytes */) = unknown_xmm15_62f8ef;
    v12[3] = 0;
    v12[4] = 0x190;
    *(uint128_t*)(v12 + 5 /* 0x28 bytes */) = unknown_xmm15_62f8ef;
    v12[7] = 0;
    v12[8] = 1;
    *(uint128_t*)(v12 + 9 /* 0x48 bytes */) = unknown_xmm15_62f8ef;
    v12[0xb] = 5;
    v12[0xc] = 0;
    v12[0xd] = *(uint64_t*)v11;
    return syscall___LazyProc__Call(g_b9f0d8, v12, 0xe, 0xe) /* arguments inferred */;
}
