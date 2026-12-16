// assumes: go_internal_amd64 at 5 calls with inferred arguments
uint64_t main_aliveCount(uint64_t *rax, uint64_t rbx, uint64_t rcx) {
    uint64_t v21;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t *v5 = rax;
    uint64_t v6 = rcx;
    while (v1 - 0x18 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = (uint64_t)v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t **)(unknown_rsp_525516 + 8);
        v4 = *(uint64_t*)(unknown_rsp_525516 + 0x10);
        v6 = *(uint64_t*)(unknown_rsp_525516 + 0x18);
        v1 = unknown_rsp_525516;
        v2 = unknown_r14_525516;
        v3 = unknown_rbp_525516;
    }
    uint64_t v7 = v1 - 8;
    *(uint64_t*)v7 = v3;
    uint64_t v8 = v1 + 0x10;
    *(uint64_t*)v8 = v4;
    uint64_t v9 = v5[5];
    uint64_t v10 = v5[4];
    if (v9 == 0) return 0;
    uint64_t v11 = v1 + 8;
    *(uint64_t*)v11 = (uint64_t)v5;
    uint64_t v12 = v1 + 0x18;
    *(uint64_t*)v12 = v6;
    *(uint64_t*)v8 = v4;
    uint64_t v13 = v1 - 0x68;
    *(uint64_t*)v13 = v9;
    uint64_t v14 = 0;
    uint64_t v15 = 0;
    while (true) {
        uint64_t v16 = v1 - 0x70;
        *(uint64_t*)v16 = v14;
        uint64_t v17 = v1 - 0x60;
        *(uint64_t*)v17 = v10;
        uint64_t v18 = v1 - 0x78;
        *(uint64_t*)v18 = v15;
        uint64_t v19 = v1 - 0x58;
        uint64_t v20 = v1 - 0xa8;
        *(uint64_t*)v20 = v7;
        v5 = (uint64_t *)sub_46239a(v5) /* arguments inferred */;
        v7 = *(uint64_t*)v20;
        if (v6 == 0) {
            v21 = 0;
        } else if (v6 == *(uint64_t*)(v1 - 0x50)) {
            v21 = (uint32_t)runtime_memequal(*(uint64_t*)v19) /* arguments inferred */ ^ 1;
            v6 = *(uint64_t*)v12;
            v9 = *(uint64_t*)v13;
            v10 = *(uint64_t*)v17;
            v15 = *(uint64_t*)v18;
            v14 = *(uint64_t*)v16;
            v5 = *(uint64_t **)v11;
        } else {
            v21 = 1;
        }
        if ((uint8_t)v21 == 0) {
            uint64_t v22;
            uint64_t v25;
            uint64_t v27;
            uint64_t v26;
            uint64_t v24;
            uint64_t v28;
            uint64_t v29;
            uint64_t v23 = main_readPID(*v5, v5[1], *(uint64_t*)v19, *(uint64_t*)(v1 - 0x50), v21, v10, v15, v14, &rbx=v22, &rcx=v25, &rdi=v27, &rsi=v26, &r8=v24, &r9=v28, &r10=v29) /* arguments inferred */;
            v15 = ((uint8_t)v22 == 0 || (uint8_t)main_processAlive(v23, /*?*/ v22, /*?*/ v25, /*?*/ v27, /*?*/ v26, /*?*/ v24, /*?*/ v28, /*?*/ v29) /* arguments inferred */ == 0) ? *(uint64_t*)v18 : *(uint64_t*)v18 + 1;
            v5 = *(uint64_t **)v11;
            v6 = *(uint64_t*)v12;
            v9 = *(uint64_t*)v13;
            v10 = *(uint64_t*)v17;
            v14 = *(uint64_t*)v16;
        }
        v14 = v14 + 1;
        if ((int64_t)v9 <= (int64_t)v14) return v15;
        v10 = v10 + 0x50;
    }
}
