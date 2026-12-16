// assumes: go_internal_amd64 at 14 calls with inferred arguments
uint64_t main_findCtl() {
    uint8_t v42;
    uint64_t v4;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    while (true) {
        v4 = v1 - 0x88;
        if (v4 > *(uint64_t*)(v2 + 0x10)) break;
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_51cd78;
        v2 = unknown_r14_51cd78;
        v3 = unknown_rbp_51cd78;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5;
    uint64_t v7;
    uint64_t v6 = os_Executable(/* unknown arguments */&rcx=v5, &rdi=v7);
    if (v5 != 0) {
        uint64_t v8 = v1 - 0x98;
        *(uint128_t*)v8 = unknown_xmm15_51ca49;
        if (v5 != 0) v5 = *(uint64_t*)(v5 + 8);
        *(uint64_t*)v8 = v5;
        *(uint64_t*)(v1 - 0x90) = v7;
        fmt_Errorf(&g_5692d1, 0x19, v8, 1, 1) /* arguments inferred */;
        return 0;
    }
    uint64_t v10;
    uint64_t v9 = path_filepath_Dir(v6, &rbx=v10) /* arguments inferred */;
    uint64_t v11 = v1 - 0xb8;
    *(uint64_t*)v11 = v9;
    uint64_t v12 = v1 - 0xd8;
    *(uint64_t*)v12 = v10;
    uint64_t v13 = v1 - 0x68;
    *(uint128_t*)v13 = unknown_xmm15_51ca57;
    uint64_t v14 = v1 - 0x58;
    *(uint128_t*)v14 = unknown_xmm15_51ca57;
    *(uint64_t*)v13 = v9;
    uint64_t v15 = v1 - 0x60;
    *(uint64_t*)v15 = v10;
    *(uint64_t*)v14 = (uint64_t)&g_564603;
    uint64_t v16 = v1 - 0x50;
    *(uint64_t*)v16 = 0xa;
    uint64_t v19;
    uint64_t v17;
    uint64_t v18 = path_filepath_Join(v13, 2, 2, &rbx=v19, &rcx=v17) /* arguments inferred */;
    uint64_t v20 = v1 - 0xb0;
    *(uint64_t*)v20 = v18;
    *(uint64_t*)(v1 - 0xd0) = v19;
    uint64_t v21;
    uint64_t v22 = os_Stat(v18, /*?*/ v19, /*?*/ v17, &rcx=v21) /* arguments inferred */;
    if (v21 == 0 && (uint8_t)((uint64_t (*)())*(uint64_t*)(v22 + 0x18))(/* unknown arguments */) == 0) return *(uint64_t*)v20;
    uint64_t v23 = v1 - 0x48;
    *(uint128_t*)v23 = unknown_xmm15_51cac2;
    uint64_t v24 = v1 - 0x38;
    *(uint128_t*)v24 = unknown_xmm15_51cac2;
    uint64_t v25 = v1 - 0x28;
    *(uint128_t*)v25 = unknown_xmm15_51cac2;
    uint64_t v26 = v1 - 0x18;
    *(uint128_t*)v26 = unknown_xmm15_51cac2;
    *(uint64_t*)v23 = *(uint64_t*)v11;
    *(uint64_t*)(v1 - 0x40) = *(uint64_t*)v12;
    *(uint64_t*)v24 = (uint64_t)&g_562fa2;
    *(uint64_t*)(v1 - 0x30) = 2;
    *(uint64_t*)v25 = (uint64_t)&g_56319a;
    *(uint64_t*)(v1 - 0x20) = 3;
    *(uint64_t*)v26 = (uint64_t)&g_564603;
    *(uint64_t*)(v1 - 0x10) = 0xa;
    uint64_t v28;
    uint64_t v27 = path_filepath_Join(v23, 4, 4, (uint64_t)&g_564603, *(uint64_t*)v12, &rbx=v28) /* arguments inferred */;
    uint64_t v29 = v1 - 0xa0;
    *(uint64_t*)v29 = v27;
    uint64_t v30 = v1 - 0xc8;
    *(uint64_t*)v30 = v28;
    *(uint128_t*)v13 = unknown_xmm15_51cb80;
    *(uint128_t*)v14 = unknown_xmm15_51cb80;
    *(uint64_t*)v13 = *(uint64_t*)v11;
    *(uint64_t*)v15 = *(uint64_t*)v12;
    *(uint64_t*)v14 = (uint64_t)&g_5637f7;
    *(uint64_t*)v16 = 6;
    uint64_t v32;
    uint64_t v31 = path_filepath_Join(v13, 2, 2, (uint64_t)&g_5637f7, *(uint64_t*)v12, &rbx=v32) /* arguments inferred */;
    *(uint128_t*)v4 = unknown_xmm15_51cbe6;
    uint64_t v33 = v1 - 0x78;
    *(uint128_t*)v33 = unknown_xmm15_51cbe6;
    *(uint64_t*)v4 = *(uint64_t*)v29;
    *(uint64_t*)(v1 - 0x80) = *(uint64_t*)v30;
    *(uint64_t*)v33 = v31;
    *(uint64_t*)(v1 - 0x70) = v32;
    uint64_t v34 = 0;
    while (true) {
        *(uint64_t*)v30 = v34;
        uint64_t v35 = v1 - 0xa8;
        *(uint64_t*)v35 = v4;
        uint64_t v36 = *(uint64_t*)v4;
        uint64_t v37 = v1 - 0xc0;
        *(uint64_t*)v37 = v36;
        uint64_t v38 = *(uint64_t*)(v4 + 8);
        uint64_t v39 = v1 - 0xe0;
        *(uint64_t*)v39 = v38;
        uint64_t v40;
        uint64_t v41 = os_Stat(v36, v38, v34, &rcx=v40) /* arguments inferred */;
        if (v40 == 0) {
            v42 = ((uint64_t (*)())*(uint64_t*)(v41 + 0x18))(/* unknown arguments */) ^ 1;
        } else {
            v42 = 0;
        }
        if (v42 != 0) {
            uint64_t v43;
            uint64_t v44 = path_filepath_abs(*(uint64_t*)v37, *(uint64_t*)v39, &rcx=v43) /* arguments inferred */;
            if (v43 == 0) return v44;
        }
        v34 = *(uint64_t*)v30 + 1;
        if ((int64_t)v34 >= 2) {
            uint64_t v45 = v1 - 0x98;
            *(uint128_t*)v45 = unknown_xmm15_51ccc6;
            uint64_t v46 = runtime_convTstring(*(uint64_t*)v11, *(uint64_t*)v12, v34) /* arguments inferred */;
            *(uint64_t*)v45 = (uint64_t)&g_53b540;
            *(uint64_t*)(v1 - 0x90) = v46;
            fmt_Errorf(&g_570b33, 0x9f, v45, 1, 1) /* arguments inferred */;
            return 0;
        }
        v4 = *(uint64_t*)v35 + 0x10;
    }
}
