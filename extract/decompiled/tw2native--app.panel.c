// assumes: go_internal_amd64 at 6 calls with inferred arguments; the return value is not shown: every call in the image (4 sites) overwrites the result registers before reading them
void main___app__panel(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    uint64_t v6 = rsi;
    uint64_t v7 = rdi;
    uint64_t v8 = rcx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v8;
        *(uint64_t*)(v1 + 0x20) = v7;
        *(uint64_t*)(v1 + 0x28) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_7a33e0 + 8);
        v5 = *(uint64_t*)(unknown_rsp_7a33e0 + 0x10);
        v8 = *(uint64_t*)(unknown_rsp_7a33e0 + 0x18);
        v7 = *(uint64_t*)(unknown_rsp_7a33e0 + 0x20);
        v6 = *(uint64_t*)(unknown_rsp_7a33e0 + 0x28);
        v1 = unknown_rsp_7a33e0;
        v2 = unknown_r14_7a33e0;
        v3 = unknown_rbp_7a33e0;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v9 = v1 + 8;
    *(uint64_t*)v9 = v4;
    uint64_t v10 = v1 + 0x10;
    *(uint64_t*)v10 = v5;
    uint64_t v11 = v1 + 0x28;
    *(uint64_t*)v11 = v6;
    uint64_t v12 = v1 + 0x20;
    *(uint64_t*)v12 = v7;
    uint64_t v13 = v1 + 0x18;
    *(uint64_t*)v13 = v8;
    uint64_t v14 = (uint64_t)((int64_t)((v6 >> 0x3f) + v6) >> 1);
    main___canvas__inkBlot(*(uint64_t*)(v4 + 0x30), 0x5c625d, v8, (uint64_t)((int64_t)((v7 >> 0x3f) + v7) >> 1) + 0xc, v14 + 0xc, v7, v6, v8 + v14) /* arguments inferred */;
    uint64_t v15 = *(uint64_t*)v12 + *(uint64_t*)v10;
    uint64_t v16 = v1 - 0x10;
    uint64_t v17 = *(uint64_t*)(*(uint64_t*)v9 + 0x30);
    *(uint64_t*)v16 = v15;
    uint64_t v18 = *(uint64_t*)v13 + *(uint64_t*)v11;
    uint64_t v19 = v1 - 0x18;
    *(uint64_t*)v19 = v18;
    main___canvas__inkWash(v17, *(uint64_t*)v10, *(uint64_t*)v13, v15, v18, 0xfcf8ef, v18) /* arguments inferred */;
    main___canvas__inkWash(*(uint64_t*)(*(uint64_t*)v9 + 0x30), *(uint64_t*)v10, *(uint64_t*)v13, *(uint64_t*)v16, *(uint64_t*)v19, 0xfcf8ef) /* arguments inferred */;
    main___canvas__inkFrame(*(uint64_t*)(*(uint64_t*)v9 + 0x30), *(uint64_t*)v10, *(uint64_t*)v13, *(uint64_t*)v12, *(uint64_t*)v11, 0x1d2127) /* arguments inferred */;
    main___canvas__inkFrame(*(uint64_t*)(*(uint64_t*)v9 + 0x30), *(uint64_t*)v10 + 7, *(uint64_t*)v13 + 7, *(uint64_t*)v12 - 0xe, *(uint64_t*)v11 - 0xe, 0x1d2127) /* arguments inferred */;
}
