// assumes: go_internal_amd64 at 14 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main___app__charSlotEmpty(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    extern uint32_t g_193bc50;
    extern uint64_t g_18e5210, g_18e5218;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rdi;
    uint64_t v6 = rcx;
    uint64_t v7 = rbx;
    while (v1 - 0x50 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v7;
        *(uint64_t*)(v1 + 0x18) = v6;
        *(uint64_t*)(v1 + 0x20) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_7a7c69 + 8);
        v7 = *(uint64_t*)(unknown_rsp_7a7c69 + 0x10);
        v6 = *(uint64_t*)(unknown_rsp_7a7c69 + 0x18);
        v5 = *(uint64_t*)(unknown_rsp_7a7c69 + 0x20);
        v1 = unknown_rsp_7a7c69;
        v2 = unknown_r14_7a7c69;
        v3 = unknown_rbp_7a7c69;
    }
    uint64_t v8 = v1 - 8;
    *(uint64_t*)v8 = v3;
    uint64_t v9 = v1 + 8;
    *(uint64_t*)v9 = v4;
    uint64_t v10 = v1 - 0x90;
    *(uint64_t*)v10 = v5;
    uint64_t v11 = v1 + 0x18;
    *(uint64_t*)v11 = v6;
    uint64_t v12 = v1 + 0x10;
    *(uint64_t*)v12 = v7;
    uint64_t v13 = v7 + 0x94;
    main___canvas__inkWash(*(uint64_t*)(v4 + 0x30), v7, v6, v13, v6 + 0x32, 0xe4ded0, v13) /* arguments inferred */;
    uint64_t v14 = main___canvas__inkFrame(*(uint64_t*)(*(uint64_t*)v9 + 0x30), *(uint64_t*)v12 - 2, *(uint64_t*)v11 - 2, 0x98, 0x36, 0x1d2127, *(uint64_t*)v12, *(uint64_t*)v11) /* arguments inferred */;
    uint64_t v15 = main_inkFonts(v14) /* arguments inferred */;
    uint64_t v16 = v1 - 0x58;
    uint64_t v17 = v1 - 0xe0;
    uint64_t v18 = g_18e5210;
    uint64_t v19 = g_18e5218;
    *(uint64_t*)v17 = v8;
    uint64_t v20 = sub_462e5a(v15) /* arguments inferred */;
    uint64_t v21 = *(uint64_t*)v17;
    *(uint64_t*)(v1 - 0x48) = *(uint64_t*)v12 + 0x4a;
    *(uint64_t*)(v1 - 0x40) = *(uint64_t*)v11 + 0xa;
    *(uint64_t*)(v1 - 0x28) = v18;
    *(uint64_t*)(v1 - 0x20) = v19;
    uint64_t *v22 = *(uint64_t **)v9;
    uint64_t v23 = v22[0x16];
    uint64_t v24 = v23 + 1;
    uint64_t v25 = v22[0x15];
    uint64_t v26 = v22[0x17];
    if (v26 < v24) {
        uint64_t v27;
        v20 = runtime_growslice(&g_7ef1e0, v25, v23, v26, v24, &rbx=v23, &rcx=v27) /* arguments inferred */;
        v22 = *(uint64_t **)v9;
        v22[0x17] = v27;
        if (g_193bc50 != 0) {
            runtime_gcWriteBarrier(v20) /* arguments inferred */;
        } else {
            v22[0x15] = v20;
        }
        v25 = v20;
    }
    v22[0x16] = v23 + 1;
    uint64_t v28 = v25 + ((v23 + v23 * 4) << 4);
    if (g_193bc50 != 0) {
        runtime_typedmemmove(&g_7ef1e0, v28, v16, v28) /* arguments inferred */;
    } else {
        *(uint64_t*)v17 = v21;
        sub_462e5a(v20, v25) /* arguments inferred */;
    }
    uint64_t v30;
    uint64_t v29 = strconv_FormatInt(*(uint64_t*)v10, 0xa, &rbx=v30) /* arguments inferred */;
    uint64_t v31 = v1 - 0x88;
    *(uint128_t*)v31 = unknown_xmm15_7a7b20;
    uint64_t v32 = v1 - 0x78;
    *(uint128_t*)v32 = unknown_xmm15_7a7b20;
    uint64_t v33 = v1 - 0x68;
    *(uint64_t*)v33 = 0x94;
    *(uint64_t*)(v1 - 0x60) = 0x32;
    uint64_t v35;
    uint64_t v34 = runtime_concatstring2(0, &g_7fd5c6, 8, v29, /*?*/ v30, &rbx=v35) /* arguments inferred */;
    *(uint64_t*)v31 = v34;
    *(uint64_t*)(v1 - 0x80) = v35;
    *(uint64_t*)v32 = *(uint64_t*)v12;
    *(uint64_t*)(v1 - 0x70) = *(uint64_t*)v11;
    uint64_t *v36 = *(uint64_t **)v9;
    uint64_t v37 = v36[0x13];
    uint64_t v38 = v36[0x12];
    uint64_t v39 = v36[0x14];
    uint64_t v40 = v37 + 1;
    if (v39 < v40) {
        uint64_t v41;
        v38 = runtime_growslice(&g_7e7a40, v38, v37, v39, v40, &rbx=v37, &rcx=v41) /* arguments inferred */;
        v36 = *(uint64_t **)v9;
        v36[0x14] = v41;
        if (g_193bc50 != 0) {
            runtime_gcWriteBarrier(v38) /* arguments inferred */;
        } else {
            v36[0x12] = v38;
        }
    }
    v36[0x13] = v37 + 1;
    uint64_t v42 = v38 + ((v37 + v37 * 2) << 4);
    if (g_193bc50 != 0) {
        runtime_typedmemmove(&g_7e7a40, v42, v31) /* arguments inferred */;
    } else {
        *(uint128_t*)v42 = *(uint128_t*)v31;
        *(uint128_t*)(v42 + 0x10) = *(uint128_t*)v32;
        *(uint128_t*)(v42 + 0x20) = *(uint128_t*)v33;
    }
}
