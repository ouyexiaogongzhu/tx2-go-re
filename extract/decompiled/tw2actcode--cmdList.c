struct s_8c0be0_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c0be0_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c0be0_3 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 24 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main_cmdList(uint64_t rax) {
    extern uint32_t g_de8f20;
    extern uint64_t g_d8ff60, g_d8ff70;
    uint64_t v5, v54, v55, v56, v57;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    while (true) {
        v5 = v1 - 0x1c8;
        if (v5 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint8_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint8_t*)(unknown_rsp_8c1105 + 8);
        v1 = unknown_rsp_8c1105;
        v2 = unknown_r14_8c1105;
        v3 = unknown_rbp_8c1105;
    }
    uint64_t v6 = v1 - 8;
    *(uint64_t*)v6 = v3;
    uint64_t v7 = v1 - 0x10;
    *(uint64_t*)v7 = 0;
    uint64_t v8 = v1 + 8;
    *(uint8_t*)v8 = v4;
    uint64_t v9 = v1 - 0x20c;
    *(uint8_t*)v9 = 0;
    uint64_t v10 = main_openDB(v4) /* arguments inferred */;
    uint64_t v11 = v1 - 0x1b8;
    *(uint128_t*)v11 = unknown_xmm15_8c0c24;
    *(uint64_t*)v11 = (uint64_t)main_cmdList_func1 /* 0x8c1120 */;
    *(uint64_t*)(v1 - 0x1b0) = v10;
    *(uint64_t*)v7 = v11;
    *(uint8_t*)v9 = 1;
    uint32_t v12 = *(uint8_t*)v8 ^ 1;
    uint64_t v13 = v1 - 0x209;
    *(uint8_t*)v13 = v12;
    uint64_t v15;
    uint64_t v16;
    uint64_t v17;
    uint64_t v14 = tx2_internal_store___Db__ListActCodes(*(uint64_t*)(v10 + 0x10), v12, 0, &rbx=v15, &rdi=v16, &rsi=v17) /* arguments inferred */;
    uint64_t v18 = v1 - 0x1d8;
    *(uint64_t*)v18 = v14;
    uint64_t v19 = v1 - 0x1f8;
    *(uint64_t*)v19 = v15;
    bool v20 = v16 == 0;
    if (!v20) {
        uint64_t v21 = v1 - 0x1a8;
        *(uint128_t*)v21 = unknown_xmm15_8c0c73;
        if (!v20) v16 = *(uint64_t*)(v16 + 8);
        *(uint64_t*)v21 = v16;
        *(uint64_t*)(v1 - 0x1a0) = v17;
        uint64_t v23;
        uint64_t v22;
        uint64_t v24;
        uint64_t v25;
        uint64_t v26;
        uint64_t v27;
        fmt_Fprintf(&g_a7e520, g_d8ff60, &g_95f58d, 0x19, v21, 1, 1, &rbx=v23, &rcx=v22, &rdi=v24, &rsi=v25, &r8=v26, &r9=v27) /* arguments inferred */;
        tx2_internal_console_Exit(1, /*?*/ v23, /*?*/ v22, /*?*/ v24, /*?*/ v25, /*?*/ v26, /*?*/ v27) /* arguments inferred */;
        v15 = *(uint64_t*)v19;
    }
    if (v15 == 0) {
        *(uint128_t*)v5 = unknown_xmm15_8c0c73;
        *(uint64_t*)v5 = (uint64_t)&g_8e9340;
        *(uint64_t*)(v1 - 0x1c0) = (uint64_t)&g_a7cfd0;
        uint64_t v28 = fmt_Fprintln(&g_a7e520, g_d8ff70, v5, 1, 1) /* arguments inferred */;
        *(uint8_t*)v9 = 0;
        ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v7))(v28) /* arguments inferred */;
        return;
    }
    uint64_t v29 = v1 - 0x20a;
    *(uint8_t*)v29 = *(uint8_t*)v13;
    uint64_t v30 = v1 - 0x178;
    *(uint128_t*)v30 = unknown_xmm15_8c0c73;
    uint64_t v31 = v1 - 0x168;
    *(uint128_t*)v31 = unknown_xmm15_8c0c73;
    uint64_t v32 = runtime_convT64(/* unknown arguments */);
    *(uint64_t*)v30 = (uint64_t)&g_8e8a80;
    *(uint64_t*)(v1 - 0x170) = v32;
    uint64_t v33 = v1 - 0x158;
    *(uint128_t*)v33 = unknown_xmm15_8c0d16;
    uint64_t v34 = v1 - 0x148;
    *(uint128_t*)v34 = unknown_xmm15_8c0d16;
    *(uint128_t*)(v1 - 0x138) = unknown_xmm15_8c0d16;
    uint64_t v35 = v1 - 0xa8;
    *(uint128_t*)v35 = unknown_xmm15_8c0d16;
    *(uint64_t*)(v1 - 0x258) = v6;
    uint64_t v36 = sub_463459(v32) /* arguments inferred */;
    *(uint64_t*)v34 = v35;
    *(uint32_t*)(v1 - 0x14c) = runtime_fastrand(v36) /* arguments inferred */;
    uint64_t v37 = v1 - 0x20b;
    *(uint8_t*)v37 = 1;
    struct s_8c0be0_1 *v38 = (struct s_8c0be0_1 *)runtime_mapassign(&g_8f8900, v33, v37) /* arguments inferred */;
    v38->field_8 = 0xf;
    if (g_de8f20 != 0) {
        runtime_gcWriteBarrierDX(v38) /* arguments inferred */;
    } else {
        v38->field_0 = (uint64_t)&g_951bb6;
    }
    *(uint8_t*)v37 = 0;
    struct s_8c0be0_2 *v39 = (struct s_8c0be0_2 *)runtime_mapassign(&g_8f8900, v33, v37) /* arguments inferred */;
    v39->field_8 = 0xf;
    if (g_de8f20 != 0) {
        runtime_gcWriteBarrierDX(v39) /* arguments inferred */;
    } else {
        v39->field_0 = (uint64_t)&g_951bc5;
    }
    struct s_8c0be0_3 *v40 = (struct s_8c0be0_3 *)runtime_mapaccess1(&g_8f8900, v33, v29) /* arguments inferred */;
    uint64_t v41 = runtime_convTstring(v40->field_0, v40->field_8) /* arguments inferred */;
    *(uint64_t*)v31 = (uint64_t)&g_8e9340;
    *(uint64_t*)(v1 - 0x160) = v41;
    fmt_Fprintf(&g_a7e520, g_d8ff70, &g_95e2e6, 0x19, v30, 2, 2) /* arguments inferred */;
    uint128_t *v42 = *(uint128_t **)v18;
    uint64_t v43 = 0;
    while (true) {
        uint64_t v44 = v1 - 0x1f0;
        *(uint64_t*)v44 = v43;
        uint64_t v45 = v1 - 0x1d0;
        *(uint64_t*)v45 = (uint64_t)v42;
        uint64_t v46 = v1 - 0xe8;
        *(uint128_t*)v46 = *v42;
        uint64_t v47 = v1 - 0xd8;
        *(uint128_t*)v47 = v42[1];
        uint64_t v48 = v1 - 0xc8;
        *(uint128_t*)v48 = v42[2];
        uint64_t v49 = v1 - 0xb8;
        *(uint128_t*)v49 = v42[3];
        *(uint128_t*)(v1 - 0x128) = *(uint128_t*)v46;
        *(uint128_t*)(v1 - 0x118) = *(uint128_t*)v47;
        *(uint128_t*)(v1 - 0x108) = *(uint128_t*)v48;
        *(uint128_t*)(v1 - 0xf8) = *(uint128_t*)v49;
        if ((int64_t)*(uint64_t*)(v1 - 0x100) > 0) {
            uint64_t v50 = v1 - 0x1e0;
            *(uint64_t*)v50 = *(uint64_t*)v49;
            uint64_t v51 = *(uint64_t*)(v1 - 0xb0);
            uint64_t v52 = v1 - 0x200;
            *(uint64_t*)v52 = v51;
            uint64_t v53;
            strings_TrimSpace(*(uint64_t*)v49, v51, v43, &rbx=v53) /* arguments inferred */;
            if (v53 != 0) {
                v54 = *(uint64_t*)v52;
                v55 = *(uint64_t*)v50;
            } else {
                v54 = 3;
                v55 = (uint64_t)&g_94961d;
            }
            v56 = runtime_concatstring2(0, &g_94d352, 0xa, v55, v54, &rbx=v57) /* arguments inferred */;
        } else {
            v57 = 6;
            v56 = (uint64_t)&g_94ac75;
        }
        uint64_t v58 = v1 - 0x208;
        *(uint64_t*)v58 = v57;
        uint64_t v59 = v1 - 0x1e8;
        *(uint64_t*)v59 = v56;
        uint64_t v60 = *(uint64_t*)(v1 - 0xe0);
        uint64_t v61 = main_prettyCode(*(uint64_t*)v46, v60, v60) /* arguments inferred */;
        uint64_t v62 = v1 - 0x198;
        *(uint128_t*)v62 = unknown_xmm15_8c1025;
        uint64_t v63 = v1 - 0x188;
        *(uint128_t*)v63 = unknown_xmm15_8c1025;
        uint64_t v64 = runtime_convTstring(v61) /* arguments inferred */;
        *(uint64_t*)v62 = (uint64_t)&g_8e9340;
        *(uint64_t*)(v1 - 0x190) = v64;
        uint64_t v65 = runtime_convTstring(*(uint64_t*)v59, *(uint64_t*)v58, (uint64_t)&g_8e9340) /* arguments inferred */;
        *(uint64_t*)v63 = (uint64_t)&g_8e9340;
        *(uint64_t*)(v1 - 0x180) = v65;
        fmt_Fprintf(&g_a7e520, g_d8ff70, &g_94c920, 0xa, v62, 2, 2) /* arguments inferred */;
        v43 = *(uint64_t*)v44 + 1;
        if ((int64_t)*(uint64_t*)v19 <= (int64_t)v43) {
            *(uint8_t*)v9 = 0;
            uint64_t v66 = *(uint64_t*)(*(uint64_t*)v7);
            ((uint64_t (*)())v66)(v66) /* arguments inferred */;
            return;
        }
        v42 = (uint128_t *)(*(uint64_t*)v45 + 0x40);
    }
}
