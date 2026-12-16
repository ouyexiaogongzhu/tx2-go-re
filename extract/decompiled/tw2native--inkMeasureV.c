struct s_7a1b00_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
};
// assumes: go_internal_amd64 at 5 calls with inferred arguments
uint64_t main_inkMeasureV(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8, uint64_t r9, uint64_t r10) {
    uint32_t v25;
    uint64_t v26;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = r10;
    uint64_t v5 = rbx;
    uint64_t v6 = rax;
    uint64_t v7 = r9;
    uint64_t v8 = r8;
    uint64_t v9 = rsi;
    uint64_t v10 = rdi;
    uint64_t v11 = rcx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v6;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v11;
        *(uint64_t*)(v1 + 0x20) = v10;
        *(uint64_t*)(v1 + 0x28) = v9;
        *(uint8_t*)(v1 + 0x30) = v8;
        *(uint8_t*)(v1 + 0x31) = v7;
        *(uint64_t*)(v1 + 0x38) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v6 = *(uint64_t*)(unknown_rsp_7a1cb0 + 8);
        v5 = *(uint64_t*)(unknown_rsp_7a1cb0 + 0x10);
        v11 = *(uint64_t*)(unknown_rsp_7a1cb0 + 0x18);
        v10 = *(uint64_t*)(unknown_rsp_7a1cb0 + 0x20);
        v9 = *(uint64_t*)(unknown_rsp_7a1cb0 + 0x28);
        v8 = *(uint8_t*)(unknown_rsp_7a1cb0 + 0x30);
        v7 = *(uint8_t*)(unknown_rsp_7a1cb0 + 0x31);
        v4 = *(uint64_t*)(unknown_rsp_7a1cb0 + 0x38);
        v1 = unknown_rsp_7a1cb0;
        v2 = unknown_r14_7a1cb0;
        v3 = unknown_rbp_7a1cb0;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v12 = v1 + 0x38;
    *(uint64_t*)v12 = v4;
    uint64_t v13 = v1 + 0x10;
    *(uint64_t*)v13 = v5;
    uint64_t v14 = v1 + 8;
    *(uint64_t*)v14 = v6;
    uint64_t v15 = v1 - 0x29;
    *(uint8_t*)v15 = v7;
    uint64_t v16 = v1 - 0x2a;
    *(uint8_t*)v16 = v8;
    uint64_t v17 = v1 + 0x28;
    *(uint64_t*)v17 = v9;
    uint64_t v18 = v1 + 0x20;
    *(uint64_t*)v18 = v10;
    *(uint64_t*)(v1 - 0x10) = v11;
    uint64_t v19 = 0;
    uint64_t v20 = 0;
    uint64_t v21 = 0;
    while ((int64_t)v5 > (int64_t)v19) {
        uint64_t v22 = v1 - 0x28;
        *(uint64_t*)v22 = v21;
        uint64_t v23 = v1 - 0x20;
        *(uint64_t*)v23 = v20;
        uint8_t v24 = *(uint8_t*)(v6 + v19);
        v25 = v24;
        if (v24 >= 0x80) {
            uint32_t v27 = runtime_decoderune(v6, v5, v19, v10, v9, v8, v7, v4, v20, &rbx=v26) /* arguments inferred */;
            v25 = v27;
        } else {
            v26 = v19 + 1;
        }
        uint64_t v28 = v1 - 0x18;
        *(uint64_t*)v28 = v26;
        uint64_t v29 = runtime_intstring(0, (int32_t)v25) /* arguments inferred */;
        struct s_7a1b00_1 *v30 = (struct s_7a1b00_1 *)main_inkGlyphOf(v29) /* arguments inferred */;
        if (v30 != 0) {
            uint64_t v31;
            uint64_t v34;
            uint64_t v33;
            uint64_t v32 = main_inkTrim(v30->field_10, v30->field_18, v30->field_20, v30->field_0, v30->field_8, &rbx=v31, &rcx=v34, &rdi=v33) /* arguments inferred */;
            if (v34 != 0 || v33 != 0) {
                uint64_t v35 = v34 - v32;
                v20 = (int64_t)*(uint64_t*)v23 < (int64_t)v35 ? v35 : *(uint64_t*)v23;
                v4 = *(uint64_t*)v12;
                v21 = v4 + (v33 - v31) + *(uint64_t*)v22;
            } else {
                v4 = *(uint64_t*)v12;
                v20 = *(uint64_t*)v23;
                v21 = *(uint64_t*)v22;
            }
        } else {
            v4 = *(uint64_t*)v12;
            v20 = *(uint64_t*)v23;
            v21 = *(uint64_t*)v22;
        }
        v6 = *(uint64_t*)v14;
        v5 = *(uint64_t*)v13;
        v9 = *(uint64_t*)v17;
        v10 = *(uint64_t*)v18;
        v8 = *(uint8_t*)v16;
        v7 = *(uint8_t*)v15;
        v19 = *(uint64_t*)v28;
    }
    return v20;
}
