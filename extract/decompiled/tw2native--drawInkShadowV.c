struct s_7a1fe0_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
};
struct s_7a1fe0_2 {
    uint64_t field_0;
    uint64_t field_8;
    uint8_t pad_10[0x30];
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
};
struct s_7a1fe0_3 {
    uint64_t field_0;
    uint64_t field_8;
    uint8_t pad_10[0x30];
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
};
// assumes: go_internal_amd64 at 7 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main_drawInkShadowV(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8, uint64_t r9, uint64_t r10, uint64_t r11) {
    uint32_t v28;
    uint64_t v14, v29;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rcx;
    uint64_t v6 = r8;
    uint128_t v7 = xmm0;
    uint64_t v8 = rax;
    uint64_t v9 = rsi;
    uint64_t v10 = rdi;
    uint64_t v11 = r11;
    uint64_t v12 = r10;
    uint64_t v13 = r9;
    while (true) {
        v14 = v1 - 0x48;
        if (v14 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 0x30) = v8;
        *(uint64_t*)(v1 + 0x38) = v4;
        *(uint64_t*)(v1 + 0x40) = v5;
        *(uint64_t*)(v1 + 0x48) = v10;
        *(uint64_t*)(v1 + 0x50) = v9;
        *(uint64_t*)(v1 + 0x58) = v6;
        *(uint64_t*)(v1 + 0x60) = v13;
        *(uint64_t*)(v1 + 0x68) = v12;
        *(uint8_t*)(v1 + 0x70) = v11;
        *(uint64_t*)(v1 + 0x78) = v7;
        runtime_morestack_noctxt(/* unknown arguments */);
        v8 = *(uint64_t*)(unknown_rsp_7a2367 + 0x30);
        v4 = *(uint64_t*)(unknown_rsp_7a2367 + 0x38);
        v5 = *(uint64_t*)(unknown_rsp_7a2367 + 0x40);
        v10 = *(uint64_t*)(unknown_rsp_7a2367 + 0x48);
        v9 = *(uint64_t*)(unknown_rsp_7a2367 + 0x50);
        v6 = *(uint64_t*)(unknown_rsp_7a2367 + 0x58);
        v13 = *(uint64_t*)(unknown_rsp_7a2367 + 0x60);
        v12 = *(uint64_t*)(unknown_rsp_7a2367 + 0x68);
        v11 = *(uint8_t*)(unknown_rsp_7a2367 + 0x70);
        v7 = (uint128_t)*(uint64_t*)(unknown_rsp_7a2367 + 0x78);
        v1 = unknown_rsp_7a2367;
        v2 = unknown_r14_7a2367;
        v3 = unknown_rbp_7a2367;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v15 = v1 + 0x38;
    *(uint64_t*)v15 = v4;
    *(uint64_t*)(v1 + 0x40) = v5;
    uint64_t v16 = v1 - 0x20;
    *(uint64_t*)v16 = v6;
    *(uint64_t*)(v1 + 0x78) = v7;
    uint64_t v17 = v1 - 0x10;
    *(uint64_t*)v17 = v8;
    uint64_t v18 = v1 + 0x50;
    *(uint64_t*)v18 = v9;
    uint64_t v19 = v1 + 0x48;
    *(uint64_t*)v19 = v10;
    uint64_t v20 = v1 - 0x71;
    *(uint8_t*)v20 = v11;
    uint64_t v21 = v1 + 0x68;
    *(uint64_t*)v21 = v12;
    uint64_t v22 = v1 + 0x60;
    *(uint64_t*)v22 = v13;
    uint64_t v23 = 0;
    uint64_t v24 = 0;
    while ((int64_t)v9 > (int64_t)v23) {
        uint64_t v25 = v1 - 0x58;
        *(uint64_t*)v25 = v24;
        uint64_t v26 = v1 - 0x60;
        *(uint64_t*)v26 = v5;
        uint8_t v27 = *(uint8_t*)(v10 + v23);
        v28 = v27;
        if (v27 >= 0x80) {
            uint32_t v30 = runtime_decoderune(v10, v9, v23, v10, v9, v6, v13, v12, v11, &rbx=v29) /* arguments inferred */;
            v28 = v30;
        } else {
            v29 = v23 + 1;
        }
        uint64_t v31 = v1 - 0x28;
        *(uint64_t*)v31 = v29;
        uint64_t v32 = runtime_intstring(0, (int32_t)v28) /* arguments inferred */;
        struct s_7a1fe0_1 *v33 = (struct s_7a1fe0_1 *)main_inkGlyphOf(v32) /* arguments inferred */;
        if (v33 != 0) {
            uint64_t v34 = v1 - 0x18;
            *(uint64_t*)v34 = (uint64_t)v33;
            uint64_t v35;
            uint64_t v36;
            uint64_t v38;
            uint64_t v37 = main_inkTrim(v33->field_10, v33->field_18, v33->field_20, v33->field_0, v33->field_8, &rbx=v35, &rcx=v36, &rdi=v38) /* arguments inferred */;
            uint64_t v39 = v1 - 0x70;
            *(uint64_t*)v39 = v38;
            if (v36 != 0 || v38 != 0) {
                uint64_t v40 = v1 - 0x68;
                *(uint64_t*)v40 = v35;
                uint64_t v41 = v36 - v37;
                uint64_t v42 = v1 - 0x30;
                *(uint64_t*)v42 = v41;
                uint64_t v43 = *(uint64_t*)v15 - (uint64_t)((int64_t)((v41 >> 0x3f) + v41) >> 1) - v37;
                *(uint64_t*)v14 = v43;
                uint64_t v44 = *(uint64_t*)v26 - v35;
                uint64_t v45 = v1 - 0x50;
                *(uint64_t*)v45 = v44;
                uint64_t v46 = v1 + 0x10;
                uint64_t v47 = v1 + 0x18;
                struct s_7a1fe0_2 *v48 = (struct s_7a1fe0_2 *)*(uint64_t*)v34;
                uint64_t v49 = v1 - 0x38;
                uint64_t v50 = v48->field_40;
                *(uint64_t*)v49 = v48->field_48;
                uint64_t v51 = v1 - 0x40;
                *(uint64_t*)v51 = v48->field_50;
                uint64_t v52 = v1 + 0x20;
                uint64_t v53 = v48->field_8;
                uint64_t v54 = *(uint32_t*)v52;
                main_paintMaskSolid(*(uint64_t*)v17, v43 + *(uint64_t*)v46 + 3, v44 + *(uint64_t*)v47 + 4, v50, *(uint64_t*)v49, *(uint64_t*)v51, v48->field_0, v53, v54) /* arguments inferred */;
                struct s_7a1fe0_3 *v55 = (struct s_7a1fe0_3 *)*(uint64_t*)v34;
                uint64_t v56 = v55->field_50;
                uint64_t v57 = v55->field_8;
                uint64_t v58 = *(uint32_t*)v52;
                main_paintMaskSolid(*(uint64_t*)v17, *(uint64_t*)v46 + *(uint64_t*)v14, *(uint64_t*)v47 + *(uint64_t*)v45, v55->field_40, v55->field_48, v56, v55->field_0, v57, v58) /* arguments inferred */;
                v24 = (int64_t)*(uint64_t*)v25 < (int64_t)*(uint64_t*)v42 ? *(uint64_t*)v42 : *(uint64_t*)v25;
                v5 = *(uint64_t*)v39 - *(uint64_t*)v40 + *(uint64_t*)(v1 + 0x28) + *(uint64_t*)v26;
            } else {
                v5 = *(uint64_t*)v26;
                v24 = *(uint64_t*)v25;
            }
        } else {
            v5 = *(uint64_t*)v26;
            v24 = *(uint64_t*)v25;
        }
        v9 = *(uint64_t*)v18;
        v10 = *(uint64_t*)v19;
        v6 = *(uint64_t*)v16;
        v13 = *(uint64_t*)v22;
        v12 = *(uint64_t*)v21;
        v11 = *(uint8_t*)v20;
        v23 = *(uint64_t*)v31;
    }
}
