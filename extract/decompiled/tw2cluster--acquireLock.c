// assumes: go_internal_amd64 at 23 calls with inferred arguments
uint64_t main_acquireLock(uint64_t rax, uint64_t rbx) {
    extern uint32_t g_6c06f0;
    uint64_t v6, v30, v36, v39;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    while (true) {
        v6 = v1 - 8;
        if (v6 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_523167 + 8);
        v4 = *(uint64_t*)(unknown_rsp_523167 + 0x10);
        v1 = unknown_rsp_523167;
        v2 = unknown_r14_523167;
        v3 = unknown_rbp_523167;
    }
    *(uint64_t*)v6 = v3;
    uint64_t v7 = v1 + 0x10;
    *(uint64_t*)v7 = v4;
    uint64_t v8 = v1 + 8;
    *(uint64_t*)v8 = v5;
    uint64_t v9 = path_filepath_Dir(v5, v4) /* arguments inferred */;
    uint64_t v10;
    uint64_t v11 = os_MkdirAll(v9, &rbx=v10) /* arguments inferred */;
    if (v11 != 0) {
        uint64_t v12 = v1 - 0x38;
        *(uint128_t*)v12 = unknown_xmm15_522e80;
        if (v11 != 0) v11 = *(uint64_t*)(v11 + 8);
        *(uint64_t*)v12 = v11;
        *(uint64_t*)(v1 - 0x30) = v10;
        fmt_Errorf(&g_568c30, 0x18, v12, 1, 1) /* arguments inferred */;
        return 0;
    }
    int64_t v13 = 0;
    while (v13 < 2) {
        uint64_t v14 = v1 - 0x48;
        *(uint64_t*)v14 = v13;
        uint64_t v15;
        uint64_t v17;
        uint64_t v18;
        uint64_t v16 = os_OpenFile(*(uint64_t*)v8, *(uint64_t*)v7, 0xc1, 0x1a4, &rbx=v15, &rcx=v17, &rdi=v18) /* arguments inferred */;
        if (v15 == 0) {
            uint64_t v19 = v1 - 0x40;
            *(uint64_t*)v19 = v16;
            uint32_t v20 = syscall_getCurrentProcessId(v16) /* arguments inferred */;
            uint64_t v21 = v1 - 0x38;
            *(uint128_t*)v21 = unknown_xmm15_523038;
            uint64_t v22 = runtime_convT64(v20) /* arguments inferred */;
            *(uint64_t*)v21 = (uint64_t)&g_53ae00;
            *(uint64_t*)(v1 - 0x30) = v22;
            uint64_t v23;
            uint64_t v24;
            uint64_t v25;
            uint64_t v26;
            uint64_t v27;
            uint64_t v28;
            fmt_Fprintf(&g_59d468, *(uint64_t*)v19, &g_56306e, 3, v21, 1, 1, &rbx=v23, &rcx=v24, &rdi=v25, &rsi=v26, &r8=v27, &r9=v28) /* arguments inferred */;
            uint64_t *v29 = *(uint64_t **)v19;
            if (v29 != 0) os___file__close(*v29, /*?*/ v23, /*?*/ v24, /*?*/ v25, /*?*/ v26, /*?*/ v27, /*?*/ v28) /* arguments inferred */;
            v30 = runtime_newobject(&g_547d20) /* arguments inferred */;
            *(uint64_t*)v30 = (uint64_t)main_acquireLock_func1 /* 0x523180 */;
            *(uint64_t*)(v30 + 0x10) = *(uint64_t*)v7;
            if (g_6c06f0 != 0) {
                return runtime_gcWriteBarrierDX(v30) /* arguments inferred */;
            }
            *(uint64_t*)(v30 + 8) = *(uint64_t*)v8;
            return v30;
        }
        uint64_t v32;
        uint64_t v31 = os_ReadFile(*(uint64_t*)v8, *(uint64_t*)v7, /*?*/ v17, /*?*/ v18, &rdi=v32) /* arguments inferred */;
        if (v32 == 0) {
            uint64_t v33 = runtime_slicebytetostring(0, v31) /* arguments inferred */;
            uint64_t v34 = strings_TrimSpace(v33) /* arguments inferred */;
            uint64_t v35;
            v36 = strconv_Atoi(v34, &rbx=v35) /* arguments inferred */;
            if (v35 == 0 && (int64_t)v36 > 0) {
                uint64_t v37 = v1 - 0x50;
                *(uint64_t*)v37 = v36;
                uint32_t v38 = syscall_getCurrentProcessId(v36) /* arguments inferred */;
                v36 = *(uint64_t*)v37;
                if (v36 != v38) {
                    v39 = (uint32_t)main_procAlive(v36) /* arguments inferred */;
                    v36 = *(uint64_t*)v37;
                } else {
                    v39 = 0;
                }
            } else {
                v39 = 0;
            }
            if ((uint8_t)v39 != 0) {
                uint64_t v40 = v1 - 0x28;
                *(uint128_t*)v40 = unknown_xmm15_522f4a;
                uint64_t v41 = v1 - 0x18;
                *(uint128_t*)v41 = unknown_xmm15_522f4a;
                uint64_t v42 = runtime_convT64(v36) /* arguments inferred */;
                *(uint64_t*)v40 = (uint64_t)&g_53ae00;
                *(uint64_t*)(v1 - 0x20) = v42;
                uint64_t v43 = runtime_convTstring(*(uint64_t*)v8, *(uint64_t*)v7, (uint64_t)&g_53ae00) /* arguments inferred */;
                *(uint64_t*)v41 = (uint64_t)&g_53b540;
                *(uint64_t*)(v1 - 0x10) = v43;
                fmt_Errorf(&g_570d43, 0xc8, v40, 2, 2) /* arguments inferred */;
                return 0;
            }
            os_Remove(*(uint64_t*)v8, *(uint64_t*)v7, v39) /* arguments inferred */;
        }
        v13 = *(uint64_t*)v14 + 1;
    }
    uint64_t v44 = v1 - 0x38;
    *(uint128_t*)v44 = unknown_xmm15_522e80;
    uint64_t v45 = runtime_convTstring(*(uint64_t*)v8, *(uint64_t*)v7) /* arguments inferred */;
    *(uint64_t*)v44 = (uint64_t)&g_53b540;
    *(uint64_t*)(v1 - 0x30) = v45;
    fmt_Errorf(&g_56ba30, 0x21, v44, 1, 1) /* arguments inferred */;
    return 0;
}
