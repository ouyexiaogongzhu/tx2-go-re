// assumes: go_internal_amd64 at 17 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void tx2_internal_worldclock_savePersisted(uint64_t rax) {
    extern uint32_t g_19d7cc0;
    extern uint64_t g_1964428;
    uint64_t v19;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_8211e3 + 8);
        v1 = unknown_rsp_8211e3;
        v2 = unknown_r14_8211e3;
        v3 = unknown_rbp_8211e3;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = v1 + 8;
    *(uint64_t*)v5 = v4;
    uint64_t v6 = tx2_internal_worldclock_ClockFile(v4) /* arguments inferred */;
    uint64_t v7 = path_filepath_Dir(v6) /* arguments inferred */;
    uint64_t v8 = os_MkdirAll(v7) /* arguments inferred */;
    uint64_t v9 = runtime_makemap_small(v8) /* arguments inferred */;
    uint64_t v10 = v1 - 0x20;
    *(uint64_t*)v10 = v9;
    uint64_t v11 = runtime_convT64(*(uint64_t*)v5) /* arguments inferred */;
    uint64_t v12 = v1 - 0x10;
    *(uint64_t*)v12 = v11;
    uint64_t *v13 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v10, &g_cd92a7, 0xc) /* arguments inferred */;
    *v13 = (uint64_t)&g_c42420;
    int64_t v14 = (uint64_t)(((__int128)(int64_t)0x4189374bc6a7ef9e * (__int128)(int64_t)(*(uint64_t*)v5)) >> 64);
    uint64_t v15 = (uint64_t)(v14 >> 8) - (uint64_t)((int64_t)*(uint64_t*)v5 >> 63);
    uint64_t v16 = v15 * 0x3e8;
    uint64_t v17 = *(uint64_t*)v5 - v16;
    if (g_19d7cc0 != 0) {
        v17 = runtime_gcWriteBarrierR8(v17, v16, v13, v13 + 1 /* 8 bytes */) /* arguments inferred */;
        v15 = unknown_rdx_821041;
    } else {
        v13[1] = *(uint64_t*)v12;
    }
    uint64_t v18 = v17 * 0xf4240;
    if (v18 < 0x3b9aca00) {
        v19 = v18;
    } else {
        int64_t v20 = (uint64_t)(((__int128)(int64_t)0x44b82fa09b5a52cc * (__int128)(int64_t)(v18)) >> 64);
        v19 = (uint64_t)((int64_t)v18 >> 63);
        uint64_t v21 = (uint64_t)(v20 >> 28) - v19;
        uint64_t v22 = v15 + v21;
        uint64_t v23 = v18 - v21 * 0x3b9aca00;
        bool v24 = (int64_t)v23 < 0;
        v15 = v24 ? v22 - 1 : v22;
        v18 = v24 ? v23 + 0x3b9aca00 : v23;
    }
    uint64_t v25 = time_Time_Format((int32_t)v18, v15 + 0xe7791f700, g_1964428, &g_ce3c6d, 0x13, v19, v18) /* arguments inferred */;
    *(uint64_t*)v12 = runtime_convTstring(v25) /* arguments inferred */;
    uint64_t *v26 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v10, &g_cdbee2, 0xe) /* arguments inferred */;
    *v26 = (uint64_t)&g_c42c20;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierSI(v26) /* arguments inferred */;
    } else {
        v26[1] = *(uint64_t*)v12;
    }
    uint64_t *v27 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v10, &g_cd165a, 4) /* arguments inferred */;
    *v27 = (uint64_t)&g_c42c20;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierDX(v27) /* arguments inferred */;
    } else {
        v27[1] = (uint64_t)&g_1011320;
    }
    uint64_t v30;
    uint64_t v29;
    uint64_t v31;
    uint64_t v28 = encoding_json_MarshalIndent(&g_c5a920, *(uint64_t*)v10, 0, 0, &g_100fd20, 1, &rbx=v30, &rcx=v29, &rdi=v31) /* arguments inferred */;
    if (v31 != 0) return;
    *(uint64_t*)(v1 - 0x28) = v29;
    *(uint64_t*)(v1 - 0x30) = v30;
    *(uint64_t*)(v1 - 0x18) = v28;
    uint64_t v32 = tx2_internal_worldclock_ClockFile(v28) /* arguments inferred */;
    os_WriteFile(v32) /* arguments inferred */;
}
