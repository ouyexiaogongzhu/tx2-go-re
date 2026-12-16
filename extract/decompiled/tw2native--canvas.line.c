// assumes: go_internal_amd64 at 2 calls with inferred arguments; the return value is not shown: every call in the image (4 sites) overwrites the result registers before reading them
void main___canvas__line(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8, uint64_t r9) {
    uint64_t v29;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdi;
    uint64_t v5 = rsi;
    uint64_t v6 = r8;
    uint64_t v7 = rax;
    uint64_t v8 = r9;
    uint64_t v9 = rbx;
    uint64_t v10 = rcx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v7;
        *(uint64_t*)(v1 + 0x10) = v9;
        *(uint64_t*)(v1 + 0x18) = v10;
        *(uint64_t*)(v1 + 0x20) = v4;
        *(uint64_t*)(v1 + 0x28) = v5;
        *(uint32_t*)(v1 + 0x30) = v6;
        *(uint8_t*)(v1 + 0x34) = v8;
        runtime_morestack_noctxt(/* unknown arguments */);
        v7 = *(uint64_t*)(unknown_rsp_783c12 + 8);
        v9 = *(uint64_t*)(unknown_rsp_783c12 + 0x10);
        v10 = *(uint64_t*)(unknown_rsp_783c12 + 0x18);
        v4 = *(uint64_t*)(unknown_rsp_783c12 + 0x20);
        v5 = *(uint64_t*)(unknown_rsp_783c12 + 0x28);
        v6 = *(uint32_t*)(unknown_rsp_783c12 + 0x30);
        v8 = *(uint8_t*)(unknown_rsp_783c12 + 0x34);
        v1 = unknown_rsp_783c12;
        v2 = unknown_r14_783c12;
        v3 = unknown_rbp_783c12;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v11 = v1 + 0x20;
    *(uint64_t*)v11 = v4;
    uint64_t v12 = v1 + 0x28;
    *(uint64_t*)v12 = v5;
    uint64_t v13 = v1 - 0x4c;
    *(uint32_t*)v13 = v6;
    uint64_t v14 = v1 - 0x10;
    *(uint64_t*)v14 = v7;
    uint64_t v15 = v1 - 0x4d;
    *(uint8_t*)v15 = v8;
    uint64_t v16 = v4 - v9;
    uint64_t v17 = (int64_t)v16 < 0 ? v9 - v4 : v16;
    uint64_t v18 = v1 - 0x40;
    *(uint64_t*)v18 = v17;
    uint64_t v19 = v5 - v10;
    uint64_t v20 = (int64_t)v19 < 0 ? v10 - v5 : v19;
    uint64_t v21 = v1 - 0x48;
    *(uint64_t*)v21 = v20;
    uint64_t v22 = v1 - 0x30;
    *(uint64_t*)v22 = (uint64_t)((int64_t)v4 < (int64_t)v9 ? 0xffffffffffffffff : 1);
    uint64_t v23 = v1 - 0x38;
    *(uint64_t*)v23 = (uint64_t)((int64_t)v5 < (int64_t)v10 ? 0xffffffffffffffff : 1);
    uint64_t v24 = v17 - v20;
    while (true) {
        uint64_t v25 = v1 - 0x28;
        *(uint64_t*)v25 = v24;
        uint64_t v26 = v1 - 0x18;
        *(uint64_t*)v26 = v10;
        uint64_t v27 = v1 - 0x20;
        *(uint64_t*)v27 = v9;
        main___canvas__blend(v7, v9, v10, (uint32_t)v6, (uint32_t)v8, v6, v8, v9, v5) /* arguments inferred */;
        uint64_t v28 = *(uint64_t*)v27;
        if (*(uint64_t*)v11 != v28) {
            v29 = *(uint64_t*)v26;
        } else {
            v29 = *(uint64_t*)v26;
            if (*(uint64_t*)v12 == v29) return;
        }
        uint64_t v30 = *(uint64_t*)v25;
        bool v31 = (int64_t)*(uint64_t*)v18 > (int64_t)(v30 << 1);
        v10 = v31 ? v29 + *(uint64_t*)v23 : v29;
        bool v32 = (int64_t)(0 - *(uint64_t*)v21) < (int64_t)(v30 << 1);
        v9 = v32 ? *(uint64_t*)v22 + v28 : v28;
        uint64_t v33 = v32 ? v30 - *(uint64_t*)v21 : v30;
        v5 = *(uint64_t*)v18 + v33;
        v24 = v31 ? v5 : v33;
        v7 = *(uint64_t*)v14;
        v8 = *(uint8_t*)v15;
        v6 = *(uint32_t*)v13;
    }
}
