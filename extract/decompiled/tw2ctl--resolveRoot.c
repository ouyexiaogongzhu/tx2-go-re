// assumes: go_internal_amd64 at 21 calls with inferred arguments
uint64_t main_resolveRoot(uint64_t rax, uint64_t rbx) {
    uint8_t v35;
    uint64_t v6, v7, v9;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    while (true) {
        v6 = v1 - 0x90;
        if (v6 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_521cec + 8);
        v5 = *(uint64_t*)(unknown_rsp_521cec + 0x10);
        v1 = unknown_rsp_521cec;
        v2 = unknown_r14_521cec;
        v3 = unknown_rbp_521cec;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 8) = v4;
    if (v5 != 0) {
        uint64_t v8;
        uint64_t v10;
        v7 = path_filepath_abs(v4, v5, &rbx=v8, &rcx=v9, &rdi=v10) /* arguments inferred */;
        bool v11 = v9 == 0;
        if (!v11) {
            *(uint64_t*)(v1 - 0xd0) = v8;
            uint64_t v12 = v1 - 0xb0;
            *(uint64_t*)v12 = v7;
            uint64_t v13 = v1 - 0xa8;
            *(uint128_t*)v13 = unknown_xmm15_521937;
            if (!v11) v9 = *(uint64_t*)(v9 + 8);
            *(uint64_t*)v13 = v9;
            *(uint64_t*)(v1 - 0xa0) = v10;
            main_fatal(&g_569597, 0x22, v13, 1, 1) /* arguments inferred */;
            v7 = *(uint64_t*)v12;
        }
        uint64_t v14 = path_filepath_Dir(v7) /* arguments inferred */;
        return path_filepath_Dir(v14) /* arguments inferred */;
    }
    uint64_t v16;
    uint64_t v17;
    uint64_t v18;
    uint64_t v15 = os_Executable(v4, v5, &rbx=v16, &rcx=v17, &rdi=v18) /* arguments inferred */;
    bool v19 = v17 == 0;
    if (!v19) {
        uint64_t v20 = v1 - 0xc8;
        *(uint64_t*)v20 = v15;
        *(uint64_t*)(v1 - 0xe8) = v16;
        uint64_t v21 = v1 - 0xa8;
        *(uint128_t*)v21 = unknown_xmm15_5219a9;
        if (!v19) v17 = *(uint64_t*)(v17 + 8);
        *(uint64_t*)v21 = v17;
        *(uint64_t*)(v1 - 0xa0) = v18;
        main_fatal(&g_5669e0, 0x19, v21, 1, 1) /* arguments inferred */;
        v15 = *(uint64_t*)v20;
    }
    uint64_t v23;
    uint64_t v22 = path_filepath_Dir(v15, &rbx=v23) /* arguments inferred */;
    uint64_t v24 = v1 - 0xb8;
    *(uint64_t*)v24 = v22;
    uint64_t v25 = v1 - 0xd8;
    *(uint64_t*)v25 = v23;
    uint64_t v26 = v1 - 0x48;
    *(uint128_t*)v26 = unknown_xmm15_521a00;
    uint64_t v27 = v1 - 0x38;
    *(uint128_t*)v27 = unknown_xmm15_521a00;
    uint64_t v28 = v1 - 0x28;
    *(uint128_t*)v28 = unknown_xmm15_521a00;
    uint64_t v29 = v1 - 0x18;
    *(uint128_t*)v29 = unknown_xmm15_521a00;
    *(uint64_t*)v26 = v22;
    *(uint64_t*)(v1 - 0x40) = v23;
    *(uint64_t*)v27 = (uint64_t)&g_55d7df;
    *(uint64_t*)(v1 - 0x30) = 2;
    *(uint64_t*)v28 = (uint64_t)&g_55de50;
    *(uint64_t*)(v1 - 0x20) = 4;
    *(uint64_t*)v29 = (uint64_t)&g_55fa6d;
    *(uint64_t*)(v1 - 0x10) = 0xb;
    uint64_t v31;
    uint64_t v32;
    uint64_t v30 = path_filepath_Join(v26, 4, 4, &rbx=v31, &rcx=v32) /* arguments inferred */;
    uint64_t v34;
    uint64_t v33 = os_Stat(v30, /*?*/ v31, /*?*/ v32, &rcx=v34) /* arguments inferred */;
    if (v34 == 0) {
        v35 = ((uint64_t (*)())*(uint64_t*)(v33 + 0x18))(/* unknown arguments */) ^ 1;
    } else {
        v35 = 0;
    }
    if (v35 != 0) {
        uint64_t v36 = v1 - 0x98;
        *(uint128_t*)v36 = unknown_xmm15_521aa9;
        uint64_t v37 = v1 - 0x88;
        *(uint128_t*)v37 = unknown_xmm15_521aa9;
        *(uint64_t*)v36 = *(uint64_t*)v24;
        *(uint64_t*)v6 = *(uint64_t*)v25;
        *(uint64_t*)v37 = (uint64_t)&g_55d7df;
        *(uint64_t*)(v1 - 0x80) = 2;
        uint64_t v39;
        uint64_t v40;
        uint64_t v38 = path_filepath_Join(v36, 2, 2, (uint64_t)&g_55d7df, *(uint64_t*)v25, &rbx=v39, &rcx=v40) /* arguments inferred */;
        uint64_t v42;
        uint64_t v41 = path_filepath_abs(v38, /*?*/ v39, /*?*/ v40, &rcx=v42) /* arguments inferred */;
        if (v42 == 0) return v41;
    }
    uint64_t v43 = v1 - 0x78;
    *(uint128_t*)v43 = unknown_xmm15_521aa9;
    uint64_t v44 = v1 - 0x68;
    *(uint128_t*)v44 = unknown_xmm15_521aa9;
    uint64_t v45 = v1 - 0x58;
    *(uint128_t*)v45 = unknown_xmm15_521aa9;
    *(uint64_t*)v43 = *(uint64_t*)v24;
    uint64_t v46 = v1 - 0x70;
    *(uint64_t*)v46 = *(uint64_t*)v25;
    *(uint64_t*)v44 = (uint64_t)&g_55de50;
    uint64_t v47 = v1 - 0x60;
    *(uint64_t*)v47 = 4;
    *(uint64_t*)v45 = (uint64_t)&g_55fa6d;
    uint64_t v48 = v1 - 0x50;
    *(uint64_t*)v48 = 0xb;
    uint64_t v50;
    uint64_t v51;
    uint64_t v52;
    uint64_t v53;
    uint64_t v54;
    uint64_t v49 = path_filepath_Join(v43, 3, 3, (uint64_t)&g_55de50, *(uint64_t*)v25, (uint64_t)&g_55fa6d, &rbx=v50, &rcx=v51, &rdi=v52, &rsi=v53, &r8=v54) /* arguments inferred */;
    uint64_t v56;
    uint64_t v55 = os_Stat(v49, /*?*/ v50, /*?*/ v51, /*?*/ v52, /*?*/ v53, /*?*/ v54, &rcx=v56) /* arguments inferred */;
    if (v56 == 0) {
        v55 = ((uint64_t (*)())*(uint64_t*)(v55 + 0x18))(/* unknown arguments */);
        if ((uint8_t)v55 == 0) return *(uint64_t*)v24;
    }
    uint64_t v58;
    uint64_t v59;
    uint64_t v57 = syscall_Getwd(v55, &rbx=v58, &rcx=v59) /* arguments inferred */;
    if (v59 == 0) {
        *(uint64_t*)(v1 - 0xe0) = v58;
        uint64_t v60 = v1 - 0xc0;
        *(uint64_t*)v60 = v57;
        *(uint128_t*)v43 = unknown_xmm15_521bca;
        *(uint128_t*)v44 = unknown_xmm15_521bca;
        *(uint128_t*)v45 = unknown_xmm15_521bca;
        *(uint64_t*)v43 = v57;
        *(uint64_t*)v46 = v58;
        *(uint64_t*)v44 = (uint64_t)&g_55de50;
        *(uint64_t*)v47 = 4;
        *(uint64_t*)v45 = (uint64_t)&g_55fa6d;
        *(uint64_t*)v48 = 0xb;
        uint64_t v62;
        uint64_t v63;
        uint64_t v61 = path_filepath_Join(v43, 3, 3, &rbx=v62, &rcx=v63) /* arguments inferred */;
        uint64_t v65;
        uint64_t v64 = os_Stat(v61, /*?*/ v62, /*?*/ v63, &rcx=v65) /* arguments inferred */;
        if (v65 == 0 && (uint8_t)((uint64_t (*)())*(uint64_t*)(v64 + 0x18))(/* unknown arguments */) == 0) return *(uint64_t*)v60;
    }
    main_fatal(&g_56dbde, 0x5e, 0, 0, 0) /* arguments inferred */;
    return 0;
}
