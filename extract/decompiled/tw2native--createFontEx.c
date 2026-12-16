// assumes: go_internal_amd64 at 4 calls with inferred arguments
uint64_t main_createFontEx(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi) {
    extern uint64_t g_18e3d60;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdi;
    uint64_t v5 = rax;
    uint8_t v6 = rbx;
    uint64_t v7 = rcx;
    uint64_t v8 = rsi;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v5;
        *(uint8_t*)(v1 + 0x10) = v6;
        *(uint8_t*)(v1 + 0x11) = v7;
        *(uint64_t*)(v1 + 0x18) = v4;
        *(uint64_t*)(v1 + 0x20) = v8;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_79f1ad + 8);
        v6 = *(uint8_t*)(unknown_rsp_79f1ad + 0x10);
        v7 = *(uint8_t*)(unknown_rsp_79f1ad + 0x11);
        v4 = *(uint64_t*)(unknown_rsp_79f1ad + 0x18);
        v8 = *(uint64_t*)(unknown_rsp_79f1ad + 0x20);
        v1 = unknown_rsp_79f1ad;
        v2 = unknown_r14_79f1ad;
        v3 = unknown_rbp_79f1ad;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 0x18) = v4;
    uint64_t v9 = v1 + 8;
    *(uint64_t*)v9 = v5;
    uint64_t v10 = v1 + 0x10;
    *(uint8_t*)v10 = v6;
    uint64_t v11 = v1 + 0x11;
    *(uint8_t*)v11 = v7;
    uint64_t v12 = main_mustUTF16(v4, v8, v7, v4, v8) /* arguments inferred */;
    uint64_t v13 = v1 - 0x10;
    *(uint64_t*)v13 = v12;
    uint64_t *v14 = (uint64_t *)runtime_newobject(&g_7c3ee0) /* arguments inferred */;
    *v14 = 0 - *(uint64_t*)v9;
    *(uint128_t*)(v14 + 1 /* 8 bytes */) = unknown_xmm15_79f101;
    v14[3] = 0;
    v14[4] = (uint64_t)(*(uint8_t*)v10 != 0 ? 0x2bc : 0x190);
    v14[5] = *(uint8_t*)v11;
    *(uint128_t*)(v14 + 6 /* 0x30 bytes */) = unknown_xmm15_79f101;
    v14[8] = 1;
    *(uint128_t*)(v14 + 9 /* 0x48 bytes */) = unknown_xmm15_79f101;
    v14[0xb] = 4;
    v14[0xc] = 0;
    v14[0xd] = *(uint64_t*)v13;
    return syscall___LazyProc__Call(g_18e3d60, v14, 0xe, 0xe) /* arguments inferred */;
}
