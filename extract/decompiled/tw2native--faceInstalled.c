struct s_79f1e0_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_79f1e0_2 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
struct s_79f1e0_3 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 27 calls with inferred arguments; 1 store overwritten before any read not shown
uint64_t main_faceInstalled(uint64_t rax, uint64_t rbx) {
    extern uint8_t g_193afa6;
    extern uint64_t g_18e3dd0, g_18e3e78, g_18e3e88, g_18e3df8, g_18e3d90, g_18e4428, g_18dae58, g_18dae50;
    uint64_t v49;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    while (v1 - 0xb0 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_79f744 + 8);
        v5 = *(uint64_t*)(unknown_rsp_79f744 + 0x10);
        v1 = unknown_rsp_79f744;
        v2 = unknown_r14_79f744;
        v3 = unknown_rbp_79f744;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v6 = v1 + 8;
    *(uint64_t*)v6 = v4;
    uint64_t v7 = v1 - 0x10;
    *(uint64_t*)v7 = 0;
    uint64_t v8 = v1 - 0xf1;
    *(uint8_t*)v8 = 0;
    uint64_t v9 = v1 - 0xf2;
    *(uint8_t*)v9 = 0;
    if (v5 == 0) {
        *(uint8_t*)v9 = 0;
        return 0;
    }
    uint64_t v10 = v1 + 0x10;
    *(uint64_t*)v10 = v5;
    *(uint64_t*)v6 = v4;
    uint64_t v11 = runtime_newobject(&g_7c4960, v5) /* arguments inferred */;
    uint64_t v12 = syscall___LazyProc__Call(g_18e3dd0, v11, 1, 1) /* arguments inferred */;
    if (v12 == 0) {
        *(uint8_t*)v9 = 0;
        return 0;
    }
    uint64_t v13 = v1 - 0xe0;
    *(uint64_t*)v13 = v12;
    uint64_t v14 = v1 - 0x48;
    uint64_t v15 = g_18e3e78;
    *(uint128_t*)v14 = unknown_xmm15_79f264;
    uint64_t v16 = v1 - 0x38;
    *(uint64_t*)v14 = (uint64_t)main_faceInstalled_func1 /* 0x79f760 */;
    *(uint64_t*)(v1 - 0x40) = v15;
    *(uint64_t*)v16 = v12;
    *(uint64_t*)v7 = v14;
    *(uint8_t*)v8 = 1;
    uint64_t v17 = main_createFontEx(0x18, 0, 0, *(uint64_t*)v6, *(uint64_t*)v10, (uint64_t)main_faceInstalled_func1 /* 0x79f760 */) /* arguments inferred */;
    if (v17 == 0) {
        *(uint8_t*)v9 = 0;
        *(uint8_t*)v8 = 0;
        uint64_t v18 = *(uint64_t*)(*(uint64_t*)v7);
        ((uint64_t (*)())v18)(v18) /* arguments inferred */;
        return *(uint8_t*)v9;
    }
    uint64_t v19 = v1 - 0xd0;
    *(uint64_t*)v19 = v17;
    struct s_79f1e0_1 *v20 = (struct s_79f1e0_1 *)runtime_newobject(&g_7c5260) /* arguments inferred */;
    v20->field_0 = *(uint64_t*)v13;
    v20->field_8 = *(uint64_t*)v19;
    uint64_t v21 = syscall___LazyProc__Call(g_18e3e88, v20, 2, 2, v20) /* arguments inferred */;
    uint64_t v22 = v1 - 0xf0;
    *(uint64_t*)v22 = v21;
    uint64_t v23 = runtime_makeslice(&g_7c3500, 0x80, 0x80) /* arguments inferred */;
    uint64_t v24 = v1 - 0x68;
    *(uint64_t*)v24 = v23;
    uint64_t v25 = v1 - 0x60;
    *(uint64_t*)v25 = v23;
    struct s_79f1e0_2 *v26 = (struct s_79f1e0_2 *)runtime_newobject(&g_7c57a0) /* arguments inferred */;
    v26->field_0 = *(uint64_t*)v13;
    v26->field_8 = 0x80;
    v26->field_10 = *(uint64_t*)v25;
    uint64_t v27 = syscall___LazyProc__Call(g_18e3df8, v26, 3, 3) /* arguments inferred */;
    uint64_t v28 = v1 - 0xe8;
    *(uint64_t*)v28 = v27;
    struct s_79f1e0_3 *v29 = (struct s_79f1e0_3 *)runtime_newobject(&g_7c5260) /* arguments inferred */;
    v29->field_0 = *(uint64_t*)v13;
    v29->field_8 = *(uint64_t*)v22;
    syscall___LazyProc__Call(g_18e3e88, v29, 2, 2) /* arguments inferred */;
    uint64_t v30 = runtime_newobject(&g_7c4960) /* arguments inferred */;
    *(uint64_t*)v30 = *(uint64_t*)v19;
    uint64_t v32;
    uint64_t v31 = syscall___LazyProc__Call(g_18e3d90, v30, 1, 1, &rdi=v32) /* arguments inferred */;
    uint64_t v33 = *(uint64_t*)v28;
    if (v33 <= 1) {
        uint64_t v34 = v1 - 0x58;
        *(uint128_t*)v34 = unknown_xmm15_79f402;
        uint64_t v35 = runtime_convTstring(*(uint64_t*)v6, *(uint64_t*)v10, v33, /*?*/ v32) /* arguments inferred */;
        *(uint64_t*)v34 = (uint64_t)&g_7c3440;
        *(uint64_t*)(v1 - 0x50) = v35;
        if (g_193afa6 != 0) {
            uint64_t v36 = runtime_concatstring3(v1 - 0x98, &g_7fc0a2, 6, &g_813056, 0x21, &g_aaa5a0, 1) /* arguments inferred */;
            fmt_Fprintf(&g_aab880, g_18e4428, v36) /* arguments inferred */;
        }
        *(uint8_t*)v9 = 0;
        *(uint8_t*)v8 = 0;
        uint64_t v37 = *(uint64_t*)(*(uint64_t*)v7);
        ((uint64_t (*)())v37)(v37) /* arguments inferred */;
        return *(uint8_t*)v9;
    }
    if (v33 - 1 > 0x80) {
        runtime_panicSliceAcapU(v31) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v39;
    uint64_t v38 = syscall_UTF16ToString(*(uint64_t*)v24, v33 - 1, 0x80, &rbx=v39) /* arguments inferred */;
    uint64_t v40 = v1 - 0x78;
    *(uint64_t*)v40 = v38;
    uint64_t v41 = v1 - 0xd8;
    *(uint64_t*)v41 = v39;
    uint64_t v42 = v1 - 0x30;
    *(uint128_t*)v42 = unknown_xmm15_79f440;
    uint64_t v43 = v1 - 0x20;
    *(uint128_t*)v43 = unknown_xmm15_79f440;
    uint64_t v44 = runtime_convTstring(*(uint64_t*)v6, *(uint64_t*)v10) /* arguments inferred */;
    *(uint64_t*)v42 = (uint64_t)&g_7c3440;
    *(uint64_t*)(v1 - 0x28) = v44;
    uint64_t v45 = runtime_convTstring(*(uint64_t*)v40, *(uint64_t*)v41) /* arguments inferred */;
    *(uint64_t*)v43 = (uint64_t)&g_7c3440;
    *(uint64_t*)(v1 - 0x18) = v45;
    if (g_193afa6 != 0) {
        uint64_t v46 = runtime_concatstring3(v1 - 0xb8, &g_7fc0a2, 6, &g_81371a, 0x22, &g_aaa5a0, 1) /* arguments inferred */;
        fmt_Fprintf(&g_aab880, g_18e4428, v46) /* arguments inferred */;
    }
    uint64_t v47 = g_18dae58;
    uint64_t v48 = g_18dae50;
    if (v47 == 0) {
        *(uint8_t*)v9 = 1;
        *(uint8_t*)v8 = 0;
        v49 = *(uint64_t*)(*(uint64_t*)v7);
        ((uint64_t (*)())v49)(v49) /* arguments inferred */;
        return *(uint8_t*)v9;
    }
    uint64_t v50 = v1 - 0xc0;
    *(uint64_t*)v50 = v47;
    uint64_t v51 = 0;
    while (true) {
        uint64_t v52 = v1 - 0xc8;
        *(uint64_t*)v52 = v51;
        uint64_t v53 = v1 - 0x70;
        *(uint64_t*)v53 = v48;
        if ((uint8_t)strings_EqualFold(*(uint64_t*)v40, *(uint64_t*)v41, *(uint64_t*)v48, *(uint64_t*)(v48 + 8), v47, v48) /* arguments inferred */ != 0) break;
        v51 = *(uint64_t*)v52 + 1;
        if ((int64_t)*(uint64_t*)v50 <= (int64_t)v51) {
            *(uint8_t*)v9 = 1;
            *(uint8_t*)v8 = 0;
            v49 = *(uint64_t*)(*(uint64_t*)v7);
            ((uint64_t (*)())v49)(v49) /* arguments inferred */;
            return *(uint8_t*)v9;
        }
        v48 = *(uint64_t*)v53 + 0x10;
        v47 = v51;
    }
    *(uint8_t*)v9 = 0;
    *(uint8_t*)v8 = 0;
    uint64_t v54 = *(uint64_t*)(*(uint64_t*)v7);
    ((uint64_t (*)())v54)(v54) /* arguments inferred */;
    return *(uint8_t*)v9;
}
