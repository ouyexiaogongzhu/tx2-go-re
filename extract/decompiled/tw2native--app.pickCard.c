// assumes: go_internal_amd64 at 7 calls with inferred arguments; the return value is not shown: every call in the image (2 sites) overwrites the result registers before reading them
void main___app__pickCard(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    uint64_t v6 = rsi;
    uint64_t v7 = rdi;
    uint64_t v8 = rcx;
    uint8_t v9 = r8;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v8;
        *(uint64_t*)(v1 + 0x20) = v7;
        *(uint64_t*)(v1 + 0x28) = v6;
        *(uint8_t*)(v1 + 0x30) = v9;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_78126d + 8);
        v5 = *(uint64_t*)(unknown_rsp_78126d + 0x10);
        v8 = *(uint64_t*)(unknown_rsp_78126d + 0x18);
        v7 = *(uint64_t*)(unknown_rsp_78126d + 0x20);
        v6 = *(uint64_t*)(unknown_rsp_78126d + 0x28);
        v9 = *(uint8_t*)(unknown_rsp_78126d + 0x30);
        v1 = unknown_rsp_78126d;
        v2 = unknown_r14_78126d;
        v3 = unknown_rbp_78126d;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v10 = v1 + 8;
    *(uint64_t*)v10 = v4;
    uint64_t v11 = v1 + 0x10;
    *(uint64_t*)v11 = v5;
    uint64_t v12 = v1 + 0x28;
    *(uint64_t*)v12 = v6;
    uint64_t v13 = v1 + 0x20;
    *(uint64_t*)v13 = v7;
    uint64_t v14 = v1 + 0x18;
    *(uint64_t*)v14 = v8;
    if (v9 == 0) {
        uint64_t v15 = v8 + v6;
        uint64_t v16 = v1 - 0x10;
        uint64_t v17 = *(uint64_t*)(v4 + 0x30);
        *(uint64_t*)v16 = v15;
        uint64_t v18 = v7 + v5;
        uint64_t v19 = v1 - 0x18;
        *(uint64_t*)v19 = v18;
        main___canvas__inkWash(v17, v5, v8, v18, v15, 0xefe9db, v15, v18) /* arguments inferred */;
        main___canvas__inkWash(*(uint64_t*)(*(uint64_t*)v10 + 0x30), *(uint64_t*)v11, *(uint64_t*)v14, *(uint64_t*)v19, *(uint64_t*)v16, 0x3a4038) /* arguments inferred */;
        main___canvas__inkFrame(*(uint64_t*)(*(uint64_t*)v10 + 0x30), *(uint64_t*)v11 - 2, *(uint64_t*)v14 - 2, *(uint64_t*)v13 + 4, *(uint64_t*)v12 + 4, 0x1d2127) /* arguments inferred */;
        return;
    }
    uint64_t v20 = v7 + v5;
    uint64_t v21 = v8 + v6;
    main___canvas__inkWashGradH(*(uint64_t*)(v4 + 0x30), v5, v8, v20, v21, 0xe0b03c, 0xc25c18, v20, v21) /* arguments inferred */;
    main___canvas__inkFrame(*(uint64_t*)(*(uint64_t*)v10 + 0x30), *(uint64_t*)v11 - 2, *(uint64_t*)v14 - 2, *(uint64_t*)v13 + 4, *(uint64_t*)v12 + 4, 0x3a2a12) /* arguments inferred */;
    main___canvas__inkFrameFit(*(uint64_t*)(*(uint64_t*)v10 + 0x30), *(uint64_t*)v11, *(uint64_t*)v14, *(uint64_t*)v13, *(uint64_t*)v12, 0xffe6a8, 0xe08a30) /* arguments inferred */;
}
