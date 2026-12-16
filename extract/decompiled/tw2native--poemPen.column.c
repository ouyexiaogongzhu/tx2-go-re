// assumes: go_internal_amd64 at 4 calls with inferred arguments
void main___poemPen__column(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8, uint64_t r9) {
    uint64_t v20, v21;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = r9;
    uint64_t v5 = r8;
    uint64_t v6 = rbx;
    uint64_t v7 = rax;
    uint64_t v8 = rsi;
    uint64_t v9 = rdi;
    uint64_t v10 = rcx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v7;
        *(uint64_t*)(v1 + 0x10) = v6;
        *(uint64_t*)(v1 + 0x18) = v10;
        *(uint64_t*)(v1 + 0x20) = v9;
        *(uint64_t*)(v1 + 0x28) = v8;
        *(uint64_t*)(v1 + 0x30) = v5;
        *(uint64_t*)(v1 + 0x38) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v7 = *(uint64_t*)(unknown_rsp_7a52f2 + 8);
        v6 = *(uint64_t*)(unknown_rsp_7a52f2 + 0x10);
        v10 = *(uint64_t*)(unknown_rsp_7a52f2 + 0x18);
        v9 = *(uint64_t*)(unknown_rsp_7a52f2 + 0x20);
        v8 = *(uint64_t*)(unknown_rsp_7a52f2 + 0x28);
        v5 = *(uint64_t*)(unknown_rsp_7a52f2 + 0x30);
        v4 = *(uint64_t*)(unknown_rsp_7a52f2 + 0x38);
        v1 = unknown_rsp_7a52f2;
        v2 = unknown_r14_7a52f2;
        v3 = unknown_rbp_7a52f2;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v11 = v1 + 0x38;
    *(uint64_t*)v11 = v4;
    uint64_t v12 = v1 - 0x18;
    *(uint64_t*)v12 = v5;
    uint64_t v13 = v1 - 0x20;
    *(uint64_t*)v13 = v6;
    uint64_t v14 = v1 - 0x10;
    *(uint64_t*)v14 = v7;
    uint64_t v15 = v1 + 0x28;
    *(uint64_t*)v15 = v8;
    uint64_t v16 = v1 + 0x20;
    *(uint64_t*)v16 = v9;
    uint64_t v17 = 0;
    while ((int64_t)v8 > (int64_t)v17) {
        uint64_t v18 = v1 - 0x30;
        *(uint64_t*)v18 = v10;
        uint8_t v19 = *(uint8_t*)(v9 + v17);
        v20 = v19;
        if (v19 >= 0x80) {
            uint32_t v22 = runtime_decoderune(v9, v8, v17, v9, v8, v5, v4, v20, &rbx=v21) /* arguments inferred */;
            v20 = v22;
        } else {
            v21 = v17 + 1;
        }
        uint64_t v23 = v1 - 0x28;
        *(uint64_t*)v23 = v21;
        uint64_t v24 = runtime_intstring(0, (int32_t)v20) /* arguments inferred */;
        uint64_t v25 = main___poemPen__glyph(*(uint64_t*)v14, *(uint64_t*)v13, *(uint64_t*)v18, *(uint64_t*)v12, v24) /* arguments inferred */;
        if ((int64_t)v25 > 0) {
            v4 = *(uint64_t*)v11;
            v10 = v4 + v25 + *(uint64_t*)v18;
        } else {
            v4 = *(uint64_t*)v11;
            v10 = *(uint64_t*)v18;
        }
        v8 = *(uint64_t*)v15;
        v9 = *(uint64_t*)v16;
        v5 = *(uint64_t*)v12;
        v17 = *(uint64_t*)v23;
    }
}
