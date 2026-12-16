struct s_779de0_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_779de0_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_779de0_3 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_779de0_4 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_779de0_5 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 20 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main___app__paintLabels(uint64_t rax, uint64_t rbx) {
    extern uint64_t g_18e3ea0, g_18e3e88, g_18e3ec8;
    uint64_t v6, v24, v26, v36, v37, v39, v41;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    while (true) {
        v6 = v1 - 0x98;
        if (v6 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_77a200 + 8);
        v4 = *(uint64_t*)(unknown_rsp_77a200 + 0x10);
        v1 = unknown_rsp_77a200;
        v2 = unknown_r14_77a200;
        v3 = unknown_rbp_77a200;
    }
    uint64_t v7 = v1 - 0x118;
    uint64_t v8 = v1 - 8;
    *(uint64_t*)v8 = v3;
    uint64_t v9 = v1 + 0x10;
    *(uint64_t*)v9 = v4;
    uint64_t v10 = v1 + 8;
    *(uint64_t*)v10 = v5;
    struct s_779de0_1 *v11 = (struct s_779de0_1 *)runtime_newobject(&g_7c5260, v4) /* arguments inferred */;
    v11->field_0 = *(uint64_t*)v9;
    v11->field_8 = 1;
    syscall___LazyProc__Call(g_18e3ea0, v11, 2, 2) /* arguments inferred */;
    uint64_t *v12 = *(uint64_t **)v10;
    uint64_t v13 = v12[0x16];
    uint64_t v14 = v12[0x15];
    if (v13 == 0) return;
    uint64_t v15 = v1 - 0x68;
    *(uint64_t*)v15 = v13;
    uint64_t v16 = 0;
    while (true) {
        uint64_t v17 = v1 - 0x70;
        *(uint64_t*)v17 = v16;
        uint64_t v18 = v1 - 0x60;
        *(uint64_t*)v18 = v14;
        uint64_t v19 = v1 - 0x58;
        uint64_t v20 = v1 - 0x128;
        *(uint64_t*)v20 = v8;
        uint64_t v22;
        uint64_t v23;
        uint64_t v21 = sub_462e5a(v12, v16, v13, v19, v14, &rdi=v22, &rsi=v23) /* arguments inferred */;
        v24 = *(uint64_t*)v20;
        uint64_t v25 = v1 - 0x38;
        v26 = main___app__font(v21, *(uint64_t*)v25, *(uint64_t*)v25, /*?*/ v22, /*?*/ v23) /* arguments inferred */;
        uint64_t v27 = *(uint64_t*)(v1 - 0x20);
        uint64_t v28 = *(uint64_t*)(v1 - 0x28);
        if (v27 != 0) {
            v26 = main___app__fontFace(*(uint64_t*)v10, *(uint64_t*)v25, v28, v27, *(uint8_t*)(v1 - 0x2c)) /* arguments inferred */;
        } else if (*(uint8_t*)(v1 - 0x2a) != 0) {
            v26 = main___app__fontInk(*(uint64_t*)v10, *(uint64_t*)v25, *(uint8_t*)(v1 - 0x2c), v27) /* arguments inferred */;
        } else if (*(uint8_t*)(v1 - 0x2c) != 0) {
            v26 = main___app__fontBold(*(uint64_t*)v10, *(uint64_t*)v25, v28, v27) /* arguments inferred */;
        }
        uint64_t v29 = v1 - 0x90;
        *(uint64_t*)v29 = v26;
        struct s_779de0_2 *v30 = (struct s_779de0_2 *)runtime_newobject(&g_7c5260) /* arguments inferred */;
        v30->field_0 = *(uint64_t*)v9;
        v30->field_8 = *(uint64_t*)v29;
        *(uint64_t*)v6 = syscall___LazyProc__Call(g_18e3e88, v30, 2, 2) /* arguments inferred */;
        uint32_t v31 = *(uint32_t*)(v1 - 0x18);
        if (v31 != 0) {
            uint64_t v32 = v1 - 0xa4;
            *(uint32_t*)v32 = v31;
            uint64_t v33 = v1 - 0xa0;
            *(uint64_t*)v33 = *(uint64_t*)(v1 - 0x10);
            struct s_779de0_3 *v34 = (struct s_779de0_3 *)runtime_newobject(&g_7c5260) /* arguments inferred */;
            v34->field_0 = *(uint64_t*)v9;
            uint32_t v35 = ((uint32_t)(uint8_t)*(uint32_t*)v32 << 0x10) | ((uint32_t)(uint8_t)(*(uint32_t*)v32 >> 8) << 8);
            v34->field_8 = (uint8_t)(*(uint32_t*)v32 >> 0x10) | v35;
            syscall___LazyProc__Call(g_18e3ec8, v34, 2, 2, v35) /* arguments inferred */;
            v36 = (int64_t)*(uint64_t*)v33 < 1 ? 1 : *(uint64_t*)v33;
            *(uint64_t*)v33 = v36;
            v37 = 0 - v36;
            uint64_t v38 = v1 - 0x88;
            *(uint64_t*)v38 = v37;
            v39 = v37;
            while ((int64_t)v39 <= (int64_t)v36) {
                uint64_t v40 = v1 - 0x78;
                *(uint64_t*)v40 = v39;
                v41 = v37;
                while ((int64_t)v41 <= (int64_t)v36) {
                    if (v41 != 0 || v39 != 0) {
                        uint64_t v42 = v1 - 0x80;
                        *(uint64_t*)v42 = v41;
                        *(uint64_t*)v20 = v24;
                        uint64_t v44;
                        uint64_t v43 = sub_462e5a(v41, v36, v39, v7, v19, &rsi=v44) /* arguments inferred */;
                        v24 = *(uint64_t*)v20;
                        main___app__drawLabelAt(*(uint64_t*)v10, *(uint64_t*)v9, v43, v39, /*?*/ v44) /* arguments inferred */;
                        v41 = *(uint64_t*)v42;
                        v39 = *(uint64_t*)v40;
                        v36 = *(uint64_t*)v33;
                        v37 = *(uint64_t*)v38;
                    }
                    v41 = v41 + 1;
                }
                v39 = v39 + 1;
            }
        }
        uint64_t v45 = v1 - 0xa8;
        *(uint32_t*)v45 = *(uint32_t*)(v1 - 0x30);
        struct s_779de0_4 *v46 = (struct s_779de0_4 *)runtime_newobject(&g_7c5260) /* arguments inferred */;
        v46->field_0 = *(uint64_t*)v9;
        uint32_t v47 = ((uint32_t)(uint8_t)*(uint32_t*)v45 << 0x10) | ((uint32_t)(uint8_t)(*(uint32_t*)v45 >> 8) << 8);
        v46->field_8 = (uint8_t)(*(uint32_t*)v45 >> 0x10) | v47;
        uint64_t v48 = syscall___LazyProc__Call(g_18e3ec8, v46, 2, 2, v47) /* arguments inferred */;
        *(uint64_t*)v20 = v24;
        sub_462e5a(v48) /* arguments inferred */;
        v8 = *(uint64_t*)v20;
        main___app__drawLabelAt(*(uint64_t*)v10, *(uint64_t*)v9, 0, 0) /* arguments inferred */;
        struct s_779de0_5 *v49 = (struct s_779de0_5 *)runtime_newobject(&g_7c5260) /* arguments inferred */;
        v49->field_0 = *(uint64_t*)v9;
        v49->field_8 = *(uint64_t*)v6;
        syscall___LazyProc__Call(g_18e3e88, v49, 2, 2) /* arguments inferred */;
        v16 = *(uint64_t*)v17 + 1;
        if ((int64_t)*(uint64_t*)v15 <= (int64_t)v16) return;
        v14 = *(uint64_t*)v18 + 0x50;
        v12 = *(uint64_t **)v10;
        v13 = v16;
    }
}
