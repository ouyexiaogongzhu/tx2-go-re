struct s_7a23c0_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
};
// assumes: go_internal_amd64 at 6 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main_drawInkTitleV(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8, uint64_t r9, uint64_t r10, uint64_t r11) {
    uint32_t v28;
    uint64_t v13, v29;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rcx;
    uint64_t v6 = rax;
    uint64_t v7 = rsi;
    uint64_t v8 = rdi;
    uint64_t v9 = r11;
    uint64_t v10 = r10;
    uint64_t v11 = r9;
    uint64_t v12 = r8;
    while (true) {
        v13 = v1 - 0x38;
        if (v13 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 0x20) = v6;
        *(uint64_t*)(v1 + 0x28) = v4;
        *(uint64_t*)(v1 + 0x30) = v5;
        *(uint64_t*)(v1 + 0x38) = v8;
        *(uint64_t*)(v1 + 0x40) = v7;
        *(uint64_t*)(v1 + 0x48) = v12;
        *(uint64_t*)(v1 + 0x50) = v11;
        *(uint64_t*)(v1 + 0x58) = v10;
        *(uint8_t*)(v1 + 0x60) = v9;
        runtime_morestack_noctxt(/* unknown arguments */);
        v6 = *(uint64_t*)(unknown_rsp_7a26a0 + 0x20);
        v4 = *(uint64_t*)(unknown_rsp_7a26a0 + 0x28);
        v5 = *(uint64_t*)(unknown_rsp_7a26a0 + 0x30);
        v8 = *(uint64_t*)(unknown_rsp_7a26a0 + 0x38);
        v7 = *(uint64_t*)(unknown_rsp_7a26a0 + 0x40);
        v12 = *(uint64_t*)(unknown_rsp_7a26a0 + 0x48);
        v11 = *(uint64_t*)(unknown_rsp_7a26a0 + 0x50);
        v10 = *(uint64_t*)(unknown_rsp_7a26a0 + 0x58);
        v9 = *(uint8_t*)(unknown_rsp_7a26a0 + 0x60);
        v1 = unknown_rsp_7a26a0;
        v2 = unknown_r14_7a26a0;
        v3 = unknown_rbp_7a26a0;
    }
    uint64_t v14 = v1 - 0xb8;
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v15 = v1 + 0x28;
    *(uint64_t*)v15 = v4;
    *(uint64_t*)(v1 + 0x30) = v5;
    uint64_t v16 = v1 - 0x10;
    *(uint64_t*)v16 = v6;
    uint64_t v17 = v1 + 0x40;
    *(uint64_t*)v17 = v7;
    uint64_t v18 = v1 + 0x38;
    *(uint64_t*)v18 = v8;
    uint64_t v19 = v1 - 0x59;
    *(uint8_t*)v19 = v9;
    uint64_t v20 = v1 + 0x58;
    *(uint64_t*)v20 = v10;
    uint64_t v21 = v1 + 0x50;
    *(uint64_t*)v21 = v11;
    uint64_t v22 = v1 - 0x20;
    *(uint64_t*)v22 = v12;
    uint64_t v23 = 0;
    uint64_t v24 = 0;
    while ((int64_t)v7 > (int64_t)v23) {
        uint64_t v25 = v1 - 0x40;
        *(uint64_t*)v25 = v24;
        uint64_t v26 = v1 - 0x48;
        *(uint64_t*)v26 = v5;
        uint8_t v27 = *(uint8_t*)(v8 + v23);
        v28 = v27;
        if (v27 >= 0x80) {
            uint32_t v30 = runtime_decoderune(v8, v7, v23, v8, v7, v12, v11, v10, v9, &rbx=v29) /* arguments inferred */;
            v28 = v30;
        } else {
            v29 = v23 + 1;
        }
        uint64_t v31 = v1 - 0x28;
        *(uint64_t*)v31 = v29;
        uint64_t v32;
        uint64_t v33 = runtime_intstring(0, (int32_t)v28, &rbx=v32) /* arguments inferred */;
        uint64_t v34 = v1 - 0x18;
        *(uint64_t*)v34 = v33;
        *(uint64_t*)v13 = v32;
        uint64_t v35 = v1 + 8;
        struct s_7a23c0_1 *v36 = (struct s_7a23c0_1 *)main_inkGlyphOf(v33) /* arguments inferred */;
        if (v36 != 0) {
            uint64_t v37;
            uint64_t v38;
            uint64_t v40;
            uint64_t v39 = main_inkTrim(v36->field_10, v36->field_18, v36->field_20, v36->field_0, v36->field_8, &rbx=v37, &rcx=v38, &rdi=v40) /* arguments inferred */;
            uint64_t v41 = v1 - 0x58;
            *(uint64_t*)v41 = v40;
            if (v38 != 0 || v40 != 0) {
                uint64_t v42 = v1 - 0x50;
                *(uint64_t*)v42 = v37;
                *(uint8_t*)v14 = *(uint8_t*)v35;
                *(uint32_t*)(v1 - 0xb4) = *(uint32_t*)(v1 + 0xc);
                *(uint32_t*)(v1 - 0xb0) = *(uint32_t*)(v1 + 0x10);
                *(uint32_t*)(v1 - 0xac) = *(uint32_t*)(v1 + 0x14);
                uint64_t v43 = v38 - v39;
                uint64_t v44 = v1 - 0x30;
                *(uint64_t*)v44 = v43;
                uint64_t v45 = *(uint64_t*)v22;
                uint64_t v46 = *(uint64_t*)v21;
                uint64_t v47 = *(uint64_t*)v20;
                uint64_t v48 = *(uint8_t*)v19;
                main_drawInkTitle(*(uint64_t*)v16, *(uint64_t*)v15 - (uint64_t)((int64_t)((v43 >> 0x3f) + v43) >> 1) - v39, *(uint64_t*)v26 - v37, *(uint64_t*)v34, *(uint64_t*)v13, v45, v46, v47, v48) /* arguments inferred */;
                v24 = (int64_t)*(uint64_t*)v25 < (int64_t)*(uint64_t*)v44 ? *(uint64_t*)v44 : *(uint64_t*)v25;
                v5 = *(uint64_t*)v41 - *(uint64_t*)v42 + *(uint64_t*)(v1 + 0x18) + *(uint64_t*)v26;
            } else {
                v5 = *(uint64_t*)v26;
                v24 = *(uint64_t*)v25;
            }
        } else {
            v5 = *(uint64_t*)v26;
            v24 = *(uint64_t*)v25;
        }
        v7 = *(uint64_t*)v17;
        v8 = *(uint64_t*)v18;
        v12 = *(uint64_t*)v22;
        v11 = *(uint64_t*)v21;
        v10 = *(uint64_t*)v20;
        v9 = *(uint8_t*)v19;
        v23 = *(uint64_t*)v31;
    }
}
