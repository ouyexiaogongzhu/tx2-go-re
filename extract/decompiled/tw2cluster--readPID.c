// assumes: go_internal_amd64 at 10 calls with inferred arguments
uint64_t main_readPID(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    extern uint32_t g_6c06f0;
    uint64_t v9;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rcx;
    uint128_t v6 = xmm15;
    uint64_t v7 = rbx;
    uint64_t v8 = rdi;
    while (true) {
        v9 = v1 - 0x18;
        if (v9 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v7;
        *(uint64_t*)(v1 + 0x18) = v5;
        *(uint64_t*)(v1 + 0x20) = v8;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_51d8a0 + 8);
        v7 = *(uint64_t*)(unknown_rsp_51d8a0 + 0x10);
        v5 = *(uint64_t*)(unknown_rsp_51d8a0 + 0x18);
        v8 = *(uint64_t*)(unknown_rsp_51d8a0 + 0x20);
        v1 = unknown_rsp_51d8a0;
        v2 = unknown_r14_51d8a0;
        v3 = unknown_rbp_51d8a0;
        v6 = unknown_xmm15_51d8a0;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 8) = v4;
    *(uint64_t*)(v1 + 0x18) = v5;
    uint64_t v10 = v1 - 0x38;
    *(uint128_t*)v10 = v6;
    uint64_t v11 = v1 - 0x28;
    *(uint128_t*)v11 = v6;
    *(uint128_t*)v9 = v6;
    *(uint64_t*)v10 = v4;
    *(uint64_t*)(v1 - 0x30) = v7;
    *(uint64_t*)v11 = (uint64_t)&g_5631d6;
    *(uint64_t*)(v1 - 0x20) = 3;
    uint64_t v13;
    uint64_t v12 = runtime_concatstring2(0, v5, v8, &g_563269, 4, &rbx=v13) /* arguments inferred */;
    *(uint64_t*)v9 = v12;
    *(uint64_t*)(v1 - 0x10) = v13;
    uint64_t v16;
    uint64_t v15;
    uint64_t v14 = path_filepath_Join(v10, 3, 3, &rbx=v16, &rcx=v15) /* arguments inferred */;
    uint64_t v18;
    uint64_t v17 = os_ReadFile(v14, /*?*/ v16, /*?*/ v15, &rdi=v18) /* arguments inferred */;
    if (v18 != 0) return 0;
    uint64_t v20;
    uint64_t v19 = runtime_slicebytetostring(0, v17, &rbx=v20) /* arguments inferred */;
    uint64_t v22;
    uint64_t v21 = strings_TrimSpace(v19, /*?*/ v20, &rbx=v22) /* arguments inferred */;
    if (v22 == 0) return 0;
    uint64_t v23 = v1 - 0x58;
    *(uint64_t*)v23 = v21;
    uint64_t v24 = v1 - 0x60;
    *(uint64_t*)v24 = v22;
    uint64_t v25 = runtime_newobject(&g_53ae00) /* arguments inferred */;
    uint64_t v26 = v1 - 0x50;
    *(uint64_t*)v26 = v25;
    uint64_t v27 = runtime_newobject(&g_53b540) /* arguments inferred */;
    uint64_t v28 = v1 - 0x48;
    *(uint128_t*)v28 = unknown_xmm15_51d7b5;
    *(uint64_t*)v28 = (uint64_t)&g_5362c0;
    *(uint64_t*)(v1 - 0x40) = *(uint64_t*)v26;
    *(uint64_t*)(v27 + 8) = *(uint64_t*)v24;
    if (g_6c06f0 != 0) {
        v27 = runtime_gcWriteBarrierDX(v27) /* arguments inferred */;
    } else {
        *(uint64_t*)v27 = *(uint64_t*)v23;
    }
    uint64_t v29;
    fmt_Fscanf(&g_59d2c8, v27, &g_562f92, 2, v28, 1, 1, &rbx=v29) /* arguments inferred */;
    if (v29 != 0) return 0;
    int64_t v30 = *(uint64_t*)(*(uint64_t*)v26);
    if (v30 <= 0) return 0;
    return v30;
}
