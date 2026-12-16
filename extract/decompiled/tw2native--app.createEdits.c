struct s_7786c0_1 {
    uint8_t pad_0[0x58];
    uint64_t field_58;
    uint64_t field_60;
    uint64_t field_68;
};
struct s_7786c0_2 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
struct s_7786c0_3 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
// assumes: go_internal_amd64 at 18 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main___app__createEdits(uint64_t rax) {
    extern uint64_t g_18e3e90;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint128_t v5 = xmm15;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_7789a1 + 8);
        v1 = unknown_rsp_7789a1;
        v2 = unknown_r14_7789a1;
        v3 = unknown_rbp_7789a1;
        v5 = unknown_xmm15_7789a1;
    }
    uint64_t v6 = v1 - 0x80;
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v7 = v1 + 8;
    *(uint64_t*)v7 = v4;
    uint64_t v8 = *(uint64_t*)(v4 + 0x38);
    uint64_t v9 = v1 - 0x18;
    *(uint128_t*)v9 = v5;
    *(uint64_t*)v9 = (uint64_t)main___app__createEdits_func1 /* 0x7789c0 */;
    *(uint64_t*)(v1 - 0x10) = v4;
    uint64_t v10 = (uint64_t)((int64_t)((v8 >> 0x3f) + v8) >> 1) - 0x44;
    uint64_t v11 = v1 - 0x50;
    *(uint64_t*)v11 = v10;
    uint64_t v12 = *(uint64_t*)v9;
    uint64_t v13 = ((uint64_t (*)())v12)(0x80, v10, 0x197, 0xa0, 0x16, v12, v8) /* arguments inferred */;
    uint64_t *v14 = *(uint64_t **)v7;
    v14[0xb] = v13;
    uint64_t v15 = *(uint64_t*)v9;
    uint64_t v16 = ((uint64_t (*)())v15)(0xa0, *(uint64_t*)v11, 0x1b8, 0xa0, 0x16, v14, v15) /* arguments inferred */;
    uint64_t *v17 = *(uint64_t **)v7;
    v17[0xc] = v16;
    uint64_t v18 = *(uint64_t*)v9;
    uint64_t v19 = ((uint64_t (*)())v18)(0x80, *(uint64_t*)v11, 0x1d9, 0xa0, 0x16, v17, v18) /* arguments inferred */;
    uint64_t *v20 = *(uint64_t **)v7;
    v20[0xd] = v19;
    uint64_t v21 = *(uint64_t*)v9;
    uint64_t v22 = ((uint64_t (*)())v21)(0x80, 0x40, 0x58, 0xd4, 0x1e, v20, v21) /* arguments inferred */;
    *(uint64_t*)(*(uint64_t*)v7 + 0x70) = v22;
    uint64_t v23 = main_inkFonts(v22) /* arguments inferred */;
    uint64_t v25;
    uint64_t v26;
    uint64_t v24 = main_createFontEx(0xf, 1, 0, v23, &rcx=v25, &rdi=v26) /* arguments inferred */;
    if (v24 == 0) v24 = main___app__font(*(uint64_t*)v7, 0xf, /*?*/ v25, /*?*/ v26) /* arguments inferred */;
    uint64_t v27 = v1 - 0x58;
    *(uint64_t*)v27 = v24;
    uint64_t v28 = v1 - 0x30;
    *(uint128_t*)v28 = unknown_xmm15_7787eb;
    uint64_t v29 = v1 - 0x28;
    *(uint128_t*)v29 = unknown_xmm15_7787eb;
    struct s_7786c0_1 *v30 = (struct s_7786c0_1 *)*(uint64_t*)v7;
    *(uint64_t*)v28 = v30->field_58;
    *(uint64_t*)v29 = v30->field_60;
    *(uint64_t*)(v1 - 0x20) = v30->field_68;
    uint64_t v31 = 0;
    while ((int64_t)v31 < 3) {
        uint64_t v32 = v1 - 0x38;
        *(uint64_t*)v32 = v31;
        uint64_t v33 = v1 - 0x48;
        *(uint64_t*)v33 = *(uint64_t*)(v6 + v31 * 8 + 0x50);
        struct s_7786c0_3 *v34 = (struct s_7786c0_3 *)runtime_newobject(&g_7c5c20) /* arguments inferred */;
        v34->field_0 = *(uint64_t*)v33;
        v34->field_8 = 0x30;
        v34->field_10 = *(uint64_t*)v27;
        v34->field_18 = 1;
        syscall___LazyProc__Call(g_18e3e90, v34, 4, 4) /* arguments inferred */;
        v31 = *(uint64_t*)v32 + 1;
        v30 = (struct s_7786c0_1 *)*(uint64_t*)v7;
    }
    uint64_t v35 = main___app__font(v30, 0xf, v30) /* arguments inferred */;
    uint64_t v36 = v1 - 0x40;
    *(uint64_t*)v36 = v35;
    struct s_7786c0_2 *v37 = (struct s_7786c0_2 *)runtime_newobject(&g_7c5c20) /* arguments inferred */;
    v37->field_0 = *(uint64_t*)(*(uint64_t*)v7 + 0x70);
    v37->field_8 = 0x30;
    v37->field_10 = *(uint64_t*)v36;
    v37->field_18 = 1;
    uint64_t v38;
    uint64_t v39;
    syscall___LazyProc__Call(g_18e3e90, v37, 4, 4, &rcx=v38, &rdi=v39) /* arguments inferred */;
    uint64_t v40;
    os_Getenv(&g_7fee6d, 0xb, /*?*/ v38, /*?*/ v39, &rbx=v40) /* arguments inferred */;
    if (v40 != 0) {
        main_setText(*(uint64_t*)(*(uint64_t*)v7 + 0x58), &g_7fc624, 6) /* arguments inferred */;
        main_setText(*(uint64_t*)(*(uint64_t*)v7 + 0x60), &g_7fbdea, 6) /* arguments inferred */;
        main_setText(*(uint64_t*)(*(uint64_t*)v7 + 0x68), &g_7fbfc4, 6) /* arguments inferred */;
    }
    main___app__layoutEdits(*(uint64_t*)v7) /* arguments inferred */;
}
