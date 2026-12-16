// assumes: go_internal_amd64 at 7 calls with inferred arguments
uint64_t main_createWindow(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8, uint64_t r9, uint64_t r10, uint64_t r11) {
    extern uint64_t g_b9f0e8;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint32_t v5 = rax;
    uint64_t v6 = r8;
    uint64_t v7 = r9;
    uint64_t v8 = r10;
    uint64_t v9 = r11;
    uint64_t v10 = rdi;
    uint64_t v11 = rsi;
    uint64_t v12 = rcx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint32_t*)(v1 + 0x20) = v5;
        *(uint64_t*)(v1 + 0x28) = v4;
        *(uint64_t*)(v1 + 0x30) = v12;
        *(uint64_t*)(v1 + 0x38) = v10;
        *(uint64_t*)(v1 + 0x40) = v11;
        *(uint32_t*)(v1 + 0x48) = v6;
        *(uint32_t*)(v1 + 0x4c) = v7;
        *(uint32_t*)(v1 + 0x50) = v8;
        *(uint32_t*)(v1 + 0x54) = v9;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint32_t*)(unknown_rsp_62f860 + 0x20);
        v4 = *(uint64_t*)(unknown_rsp_62f860 + 0x28);
        v12 = *(uint64_t*)(unknown_rsp_62f860 + 0x30);
        v10 = *(uint64_t*)(unknown_rsp_62f860 + 0x38);
        v11 = *(uint64_t*)(unknown_rsp_62f860 + 0x40);
        v6 = *(uint32_t*)(unknown_rsp_62f860 + 0x48);
        v7 = *(uint32_t*)(unknown_rsp_62f860 + 0x4c);
        v8 = *(uint32_t*)(unknown_rsp_62f860 + 0x50);
        v9 = *(uint32_t*)(unknown_rsp_62f860 + 0x54);
        v1 = unknown_rsp_62f860;
        v2 = unknown_r14_62f860;
        v3 = unknown_rbp_62f860;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 0x28) = v4;
    uint64_t v13 = v1 + 0x20;
    *(uint32_t*)v13 = v5;
    uint64_t v14 = v1 + 0x48;
    *(uint32_t*)v14 = v6;
    uint64_t v15 = v1 + 0x4c;
    *(uint32_t*)v15 = v7;
    uint64_t v16 = v1 + 0x50;
    *(uint32_t*)v16 = v8;
    uint64_t v17 = v1 + 0x54;
    *(uint32_t*)v17 = v9;
    uint64_t v18 = v1 + 0x38;
    *(uint64_t*)v18 = v10;
    uint64_t v19 = v1 + 0x40;
    *(uint64_t*)v19 = v11;
    uint64_t v20;
    uint64_t v23;
    uint64_t v22;
    uint64_t v21 = syscall_UTF16FromString(v4, v12, v12, v10, v11, v6, v7, v8, v9, &rbx=v20, &rcx=v23, &rdi=v22) /* arguments inferred */;
    if (v22 == 0) {
        if (v20 == 0) {
            runtime_panicIndex(0) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
    } else {
        v21 = 0;
    }
    uint64_t v24 = v1 - 0x20;
    *(uint64_t*)v24 = v21;
    uint64_t v25;
    uint64_t v27;
    uint64_t v26 = syscall_UTF16FromString(*(uint64_t*)v18, *(uint64_t*)v19, /*?*/ v23, /*?*/ v22, &rbx=v25, &rdi=v27) /* arguments inferred */;
    if (v27 != 0) {
        v26 = 0;
    } else if (v25 == 0) {
        runtime_panicIndex(0) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    *(uint64_t*)(v1 - 0x28) = v26;
    uint64_t v28 = v1 - 0x10;
    *(uint64_t*)v28 = *(uint64_t*)v24;
    uint64_t v29 = v1 - 0x18;
    *(uint64_t*)v29 = v26;
    uint64_t *v30 = (uint64_t *)runtime_newobject(&g_64e180) /* arguments inferred */;
    *v30 = *(uint32_t*)v13;
    v30[1] = *(uint64_t*)v28;
    v30[2] = *(uint64_t*)v29;
    v30[3] = *(uint32_t*)v14;
    v30[4] = (int32_t)*(uint32_t*)v15;
    v30[5] = (int32_t)*(uint32_t*)v16;
    v30[6] = (int32_t)*(uint32_t*)v17;
    v30[7] = (int32_t)*(uint32_t*)(v1 + 8);
    v30[8] = *(uint64_t*)(v1 + 0x10);
    v30[9] = *(uint64_t*)(v1 + 0x18);
    *(uint128_t*)(v30 + 0xa /* 0x50 bytes */) = unknown_xmm15_62f779;
    return syscall___LazyProc__Call(g_b9f0e8, v30, 0xc, 0xc) /* arguments inferred */;
}
