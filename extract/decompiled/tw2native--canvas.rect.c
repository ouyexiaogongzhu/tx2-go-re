// assumes: go_internal_amd64 at 2 calls with inferred arguments
void main___canvas__rect(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8, uint64_t r9) {
    uint64_t v20;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rcx;
    uint64_t v6 = rdi;
    uint64_t v7 = rsi;
    uint64_t v8 = r9;
    uint64_t v9 = r8;
    uint64_t v10 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v10;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v5;
        *(uint64_t*)(v1 + 0x20) = v6;
        *(uint64_t*)(v1 + 0x28) = v7;
        *(uint32_t*)(v1 + 0x30) = v9;
        *(uint8_t*)(v1 + 0x34) = v8;
        runtime_morestack_noctxt(/* unknown arguments */);
        v10 = *(uint64_t*)(unknown_rsp_782395 + 8);
        v4 = *(uint64_t*)(unknown_rsp_782395 + 0x10);
        v5 = *(uint64_t*)(unknown_rsp_782395 + 0x18);
        v6 = *(uint64_t*)(unknown_rsp_782395 + 0x20);
        v7 = *(uint64_t*)(unknown_rsp_782395 + 0x28);
        v9 = *(uint32_t*)(unknown_rsp_782395 + 0x30);
        v8 = *(uint8_t*)(unknown_rsp_782395 + 0x34);
        v1 = unknown_rsp_782395;
        v2 = unknown_r14_782395;
        v3 = unknown_rbp_782395;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v11 = v1 + 0x10;
    *(uint64_t*)v11 = v4;
    uint64_t v12 = v1 + 0x18;
    *(uint64_t*)v12 = v5;
    uint64_t v13 = v1 + 0x20;
    *(uint64_t*)v13 = v6;
    uint64_t v14 = v1 + 0x28;
    *(uint64_t*)v14 = v7;
    uint64_t v15 = v1 - 0x25;
    *(uint8_t*)v15 = v8;
    uint64_t v16 = v1 - 0x24;
    *(uint32_t*)v16 = v9;
    uint64_t v17 = v1 - 0x10;
    *(uint64_t*)v17 = v10;
    uint64_t v18 = v5;
    while ((int64_t)v5 < (int64_t)(v7 + v18)) {
        uint64_t v19 = v1 - 0x20;
        *(uint64_t*)v19 = v5;
        v20 = v4;
        while (true) {
            uint64_t v21 = v6 + v4;
            if ((int64_t)v20 >= (int64_t)v21) break;
            uint64_t v22 = v1 - 0x18;
            *(uint64_t*)v22 = v20;
            main___canvas__blend(v10, v20, v5, (uint32_t)v9, (uint32_t)v8, v9, v8, v4, v21) /* arguments inferred */;
            v20 = *(uint64_t*)v22 + 1;
            v10 = *(uint64_t*)v17;
            v5 = *(uint64_t*)v19;
            v18 = *(uint64_t*)v12;
            v7 = *(uint64_t*)v14;
            v6 = *(uint64_t*)v13;
            v9 = *(uint32_t*)v16;
            v8 = *(uint8_t*)v15;
            v4 = *(uint64_t*)v11;
        }
        v5 = v5 + 1;
    }
}
