// assumes: go_internal_amd64 at 26 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main_cmdGrant(uint64_t rax, uint64_t rbx) {
    extern uint64_t g_d8ff60, g_d8ff70;
    uint64_t v6, v61, v62, v63, v64;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    while (true) {
        v6 = v1 - 0x88;
        if (v6 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_8c1606 + 8);
        v4 = *(uint64_t*)(unknown_rsp_8c1606 + 0x10);
        v1 = unknown_rsp_8c1606;
        v2 = unknown_r14_8c1606;
        v3 = unknown_rbp_8c1606;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v7 = v1 - 0x10;
    *(uint64_t*)v7 = 0;
    uint64_t v8 = v1 + 0x10;
    *(uint64_t*)v8 = v4;
    uint64_t v9 = v1 + 8;
    *(uint64_t*)v9 = v5;
    uint64_t v10 = v1 - 0xc9;
    *(uint8_t*)v10 = 0;
    uint64_t v11;
    uint64_t v12 = tx2_internal_store_normalizeAccountName(v5, v4, &rbx=v11) /* arguments inferred */;
    uint64_t v13 = v1 - 0xb0;
    *(uint64_t*)v13 = v12;
    uint64_t v14 = v1 - 0xc8;
    *(uint64_t*)v14 = v11;
    if (v11 == 0) {
        uint64_t v15 = v1 - 0x80;
        *(uint128_t*)v15 = unknown_xmm15_8c11ce;
        *(uint64_t*)v15 = (uint64_t)&g_8e9340;
        *(uint64_t*)(v1 - 0x78) = (uint64_t)&g_a7cfe0;
        uint64_t v16;
        uint64_t v18;
        uint64_t v19;
        uint64_t v20;
        uint64_t v17;
        fmt_Fprintln(&g_a7e520, g_d8ff60, v15, 1, 1, (uint64_t)&g_a7cfe0, &rbx=v16, &rcx=v18, &rdi=v19, &rsi=v20, &r8=v17) /* arguments inferred */;
        v12 = tx2_internal_console_Exit(1, /*?*/ v16, /*?*/ v18, /*?*/ v19, /*?*/ v20, /*?*/ v17) /* arguments inferred */;
    }
    uint64_t v21 = main_openDB(v12) /* arguments inferred */;
    uint64_t v22 = v1 - 0xa8;
    *(uint64_t*)v22 = v21;
    uint64_t v23 = v1 - 0x90;
    *(uint128_t*)v23 = unknown_xmm15_8c1239;
    *(uint64_t*)v23 = (uint64_t)main_cmdGrant_func1 /* 0x8c1620 */;
    *(uint64_t*)v6 = v21;
    *(uint64_t*)v7 = v23;
    *(uint8_t*)v10 = 1;
    uint64_t v24;
    uint8_t v26;
    uint64_t v27;
    uint64_t v28;
    uint64_t v25 = tx2_internal_store___Db__AccountActCode(*(uint64_t*)(v21 + 0x10), *(uint64_t*)v13, *(uint64_t*)v14, &rbx=v24, &rcx=v26, &rdi=v27, &rsi=v28) /* arguments inferred */;
    bool v29 = v27 == 0;
    if (v29) {
        if (v26 != 0 && v24 != 0) {
            uint64_t v30 = v1 - 0xb8;
            *(uint64_t*)v30 = v24;
            uint64_t v31 = v1 - 0x98;
            *(uint64_t*)v31 = v25;
            uint64_t v32 = v1 - 0x30;
            *(uint128_t*)v32 = unknown_xmm15_8c1280;
            uint64_t v33 = v1 - 0x20;
            *(uint128_t*)v33 = unknown_xmm15_8c1280;
            uint64_t v34 = runtime_convTstring(*(uint64_t*)v13, *(uint64_t*)v14) /* arguments inferred */;
            *(uint64_t*)v32 = (uint64_t)&g_8e9340;
            *(uint64_t*)(v1 - 0x28) = v34;
            uint64_t v35 = runtime_convTstring(*(uint64_t*)v31, *(uint64_t*)v30, (uint64_t)&g_8e9340) /* arguments inferred */;
            *(uint64_t*)v33 = (uint64_t)&g_8e9340;
            *(uint64_t*)(v1 - 0x18) = v35;
            uint64_t v36 = fmt_Fprintf(&g_a7e520, g_d8ff70, &g_96f976, 0x48, v32, 2, 2) /* arguments inferred */;
            *(uint8_t*)v10 = 0;
            ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v7))(v36) /* arguments inferred */;
            return;
        }
    } else {
        uint64_t v37 = v1 - 0x80;
        *(uint128_t*)v37 = unknown_xmm15_8c1280;
        if (!v29) v27 = *(uint64_t*)(v27 + 8);
        *(uint64_t*)v37 = v27;
        *(uint64_t*)(v1 - 0x78) = v28;
        uint64_t v38;
        uint64_t v40;
        uint64_t v41;
        uint64_t v42;
        uint64_t v39;
        uint64_t v43;
        fmt_Fprintf(&g_a7e520, g_d8ff60, &g_95f574, 0x19, v37, 1, 1, &rbx=v38, &rcx=v40, &rdi=v41, &rsi=v42, &r8=v39, &r9=v43) /* arguments inferred */;
        v25 = tx2_internal_console_Exit(1, /*?*/ v38, /*?*/ v40, /*?*/ v41, /*?*/ v42, /*?*/ v39, /*?*/ v43) /* arguments inferred */;
    }
    uint64_t v44 = time_Now(v25) /* arguments inferred */;
    uint64_t v45 = time_Time_Format(v44) /* arguments inferred */;
    uint64_t v46;
    uint64_t v47 = runtime_concatstring2(0, &g_94a519, 6, v45, &rbx=v46) /* arguments inferred */;
    uint64_t v48 = v1 - 0xa0;
    *(uint64_t*)v48 = v47;
    uint64_t v49 = v1 - 0xc0;
    *(uint64_t*)v49 = v46;
    uint64_t v50;
    uint64_t v51 = tx2_internal_store___Db__SetAccountActCode(*(uint64_t*)(*(uint64_t*)v22 + 0x10), *(uint64_t*)v13, *(uint64_t*)v14, v47, /*?*/ v46, &rbx=v50) /* arguments inferred */;
    bool v52 = v51 == 0;
    if (!v52) {
        uint64_t v53 = v1 - 0x80;
        *(uint128_t*)v53 = unknown_xmm15_8c140b;
        if (!v52) v51 = *(uint64_t*)(v51 + 8);
        *(uint64_t*)v53 = v51;
        *(uint64_t*)(v1 - 0x78) = v50;
        uint64_t v54;
        uint64_t v56;
        uint64_t v57;
        uint64_t v58;
        uint64_t v55;
        uint64_t v59;
        fmt_Fprintf(&g_a7e520, g_d8ff60, &g_95ba70, 0x16, v53, 1, 1, &rbx=v54, &rcx=v56, &rdi=v57, &rsi=v58, &r8=v55, &r9=v59) /* arguments inferred */;
        tx2_internal_console_Exit(1, /*?*/ v54, /*?*/ v56, /*?*/ v57, /*?*/ v58, /*?*/ v55, /*?*/ v59) /* arguments inferred */;
    }
    uint64_t v60 = *(uint64_t*)v8;
    if (*(uint64_t*)v14 != v60) {
        v61 = v1 - 0x50;
        *(uint128_t*)v61 = unknown_xmm15_8c140b;
        v62 = v1 - 0x40;
        *(uint128_t*)v62 = unknown_xmm15_8c140b;
        v63 = runtime_convTstring(*(uint64_t*)v9, v60) /* arguments inferred */;
        *(uint64_t*)v61 = (uint64_t)&g_8e9340;
        *(uint64_t*)(v1 - 0x48) = v63;
        v64 = runtime_convTstring(*(uint64_t*)v13, *(uint64_t*)v14, (uint64_t)&g_8e9340) /* arguments inferred */;
        *(uint64_t*)v62 = (uint64_t)&g_8e9340;
        *(uint64_t*)(v1 - 0x38) = v64;
        fmt_Fprintf(&g_a7e520, g_d8ff70, &g_970109, 0x4c, v61, 2, 2) /* arguments inferred */;
    } else {
        if ((uint8_t)runtime_memequal(*(uint64_t*)v13, *(uint64_t*)v9, *(uint64_t*)v14) /* arguments inferred */ == 0) {
            v60 = *(uint64_t*)v8;
            v61 = v1 - 0x50;
            *(uint128_t*)v61 = unknown_xmm15_8c140b;
            v62 = v1 - 0x40;
            *(uint128_t*)v62 = unknown_xmm15_8c140b;
            v63 = runtime_convTstring(*(uint64_t*)v9, v60) /* arguments inferred */;
            *(uint64_t*)v61 = (uint64_t)&g_8e9340;
            *(uint64_t*)(v1 - 0x48) = v63;
            v64 = runtime_convTstring(*(uint64_t*)v13, *(uint64_t*)v14, (uint64_t)&g_8e9340) /* arguments inferred */;
            *(uint64_t*)v62 = (uint64_t)&g_8e9340;
            *(uint64_t*)(v1 - 0x38) = v64;
            fmt_Fprintf(&g_a7e520, g_d8ff70, &g_970109, 0x4c, v61, 2, 2) /* arguments inferred */;
        }
    }
    uint64_t v65 = v1 - 0x70;
    *(uint128_t*)v65 = unknown_xmm15_8c1492;
    uint64_t v66 = v1 - 0x60;
    *(uint128_t*)v66 = unknown_xmm15_8c1492;
    uint64_t v67 = runtime_convTstring(*(uint64_t*)v13, *(uint64_t*)v14) /* arguments inferred */;
    *(uint64_t*)v65 = (uint64_t)&g_8e9340;
    *(uint64_t*)(v1 - 0x68) = v67;
    uint64_t v68 = runtime_convTstring(*(uint64_t*)v48, *(uint64_t*)v49, (uint64_t)&g_8e9340) /* arguments inferred */;
    *(uint64_t*)v66 = (uint64_t)&g_8e9340;
    *(uint64_t*)(v1 - 0x58) = v68;
    uint64_t v69 = fmt_Fprintf(&g_a7e520, g_d8ff70, &g_970a0f, 0x53, v65, 2, 2) /* arguments inferred */;
    *(uint8_t*)v10 = 0;
    ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v7))(v69) /* arguments inferred */;
}
