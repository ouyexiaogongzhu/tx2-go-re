// assumes: go_internal_amd64 at 20 calls with inferred arguments
uint64_t tx2_internal_server___Server__gmFindOnline(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    uint64_t v7;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    uint64_t v6 = rcx;
    while (true) {
        v7 = v1 - 0x40;
        if (v7 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_9ff60c + 8);
        v4 = *(uint64_t*)(unknown_rsp_9ff60c + 0x10);
        v6 = *(uint64_t*)(unknown_rsp_9ff60c + 0x18);
        v1 = unknown_rsp_9ff60c;
        v2 = unknown_r14_9ff60c;
        v3 = unknown_rbp_9ff60c;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 0x10) = v4;
    uint64_t v8 = v1 + 8;
    *(uint64_t*)v8 = v5;
    uint64_t v9;
    uint64_t v10 = strings_TrimSpace(v4, v6, v6, &rbx=v9) /* arguments inferred */;
    if (v9 == 0) {
        fmt_Errorf(&g_d16598, 0x38, 0, 0, 0) /* arguments inferred */;
        return 0;
    }
    *(uint64_t*)v7 = v10;
    uint64_t v11 = v1 - 0x78;
    *(uint64_t*)v11 = v9;
    uint8_t v12;
    uint64_t v13 = tx2_internal_server_gmParseDBID(v10, /*?*/ v9, &rbx=v12) /* arguments inferred */;
    if (v12 != 0) {
        uint64_t v14 = v1 - 0x90;
        *(uint64_t*)v14 = v13;
        uint64_t v15 = *(uint64_t*)v8 + 0x28;
        uint64_t v16 = v1 - 0x50;
        *(uint64_t*)v16 = v15;
        tx2_internal_server___tracedMutex__Lock(v15) /* arguments inferred */;
        uint64_t v17 = tx2_internal_server___Server__entryByCharDBIDLocked(*(uint64_t*)v8, *(uint64_t*)v14) /* arguments inferred */;
        uint64_t v18 = v1 - 0x68;
        *(uint64_t*)v18 = v17;
        tx2_internal_server___tracedMutex__Unlock(*(uint64_t*)v16) /* arguments inferred */;
        if (*(uint64_t*)v18 != 0) return *(uint64_t*)v18;
        uint64_t v19 = v1 - 0x38;
        *(uint128_t*)v19 = unknown_xmm15_9ff324;
        uint64_t v20 = runtime_convT64(*(uint64_t*)v14) /* arguments inferred */;
        *(uint64_t*)v19 = (uint64_t)&g_c42420;
        *(uint64_t*)(v1 - 0x30) = v20;
        fmt_Errorf(&g_d4cd39, 0x86, v19, 1, 1) /* arguments inferred */;
        return 0;
    }
    uint64_t v21;
    uint64_t v22 = tx2_internal_server___Server__worldValues(*(uint64_t*)v8, &rbx=v21) /* arguments inferred */;
    uint64_t v23 = v1 - 0x48;
    *(uint64_t*)v23 = v22;
    uint64_t v24 = v1 - 0x80;
    *(uint64_t*)v24 = v21;
    uint64_t v25 = 0;
    uint64_t v26 = 0;
    uint64_t v27 = 0;
    while ((int64_t)v21 > (int64_t)v25) {
        uint64_t v28 = v1 - 0x88;
        *(uint64_t*)v28 = v25;
        uint64_t v29 = v1 - 0x70;
        *(uint64_t*)v29 = v27;
        uint64_t v30 = v1 - 0x98;
        *(uint64_t*)v30 = v26;
        uint64_t v31 = *(uint64_t*)(v22 + v25 * 8);
        uint64_t v32 = v1 - 0x58;
        *(uint64_t*)v32 = v31;
        if ((uint8_t)tx2_internal_server_gmNameMatch(v31, *(uint64_t*)v7, *(uint64_t*)v11) /* arguments inferred */ == 0) {
            v26 = *(uint64_t*)v30;
            v27 = *(uint64_t*)v29;
        } else {
            v26 = *(uint64_t*)v30 + 1;
            v27 = *(uint64_t*)v32;
        }
        v25 = *(uint64_t*)v28 + 1;
        v21 = *(uint64_t*)v24;
        v22 = *(uint64_t*)v23;
    }
    if (v26 == 0) {
        uint64_t v33;
        uint64_t v34 = tx2_internal_server___Server__gmOnlineNames(*(uint64_t*)v8, &rbx=v33) /* arguments inferred */;
        if (v33 != 0) {
            uint64_t v35;
            uint64_t v36 = strings_Join(v34, &rbx=v35) /* arguments inferred */;
            uint64_t v37 = v1 - 0x60;
            *(uint64_t*)v37 = v36;
            *(uint64_t*)v24 = v35;
            uint64_t v38 = v1 - 0x28;
            *(uint128_t*)v38 = unknown_xmm15_9ff550;
            uint64_t v39 = v1 - 0x18;
            *(uint128_t*)v39 = unknown_xmm15_9ff550;
            uint64_t v40 = runtime_convTstring(*(uint64_t*)v7, *(uint64_t*)v11) /* arguments inferred */;
            *(uint64_t*)v38 = (uint64_t)&g_c42c20;
            *(uint64_t*)(v1 - 0x20) = v40;
            uint64_t v41 = runtime_convTstring(*(uint64_t*)v37, *(uint64_t*)v24) /* arguments inferred */;
            *(uint64_t*)v39 = (uint64_t)&g_c42c20;
            *(uint64_t*)(v1 - 0x10) = v41;
            fmt_Errorf(&g_d03e75, 0x26, v38, 2, 2) /* arguments inferred */;
            return 0;
        }
        fmt_Errorf(&g_d197fd, 0x3c, 0, 0, 0) /* arguments inferred */;
        return 0;
    }
    if ((int64_t)v26 <= 1) return v27;
    uint64_t v42 = v1 - 0x28;
    *(uint128_t*)v42 = unknown_xmm15_9ff2d1;
    uint64_t v43 = v1 - 0x18;
    *(uint128_t*)v43 = unknown_xmm15_9ff2d1;
    uint64_t v44 = runtime_convT64(v26) /* arguments inferred */;
    *(uint64_t*)v42 = (uint64_t)&g_c42360;
    *(uint64_t*)(v1 - 0x20) = v44;
    uint64_t v45 = runtime_convTstring(*(uint64_t*)v7, *(uint64_t*)v11, (uint64_t)&g_c42360) /* arguments inferred */;
    *(uint64_t*)v43 = (uint64_t)&g_c42c20;
    *(uint64_t*)(v1 - 0x10) = v45;
    fmt_Errorf(&g_d12b5c, 0x34, v42, 2, 2) /* arguments inferred */;
    return 0;
}
