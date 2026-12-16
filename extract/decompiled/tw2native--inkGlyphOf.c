// assumes: go_internal_amd64 at 17 calls with inferred arguments
uint64_t main_inkGlyphOf(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8, uint64_t r9) {
    extern uint32_t g_193b198, g_193bc50;
    extern uint64_t g_18e3d18;
    uint64_t v11, v61;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rcx;
    uint64_t v5 = r8;
    uint64_t v6 = rbx;
    uint64_t v7 = r9;
    uint64_t v8 = rax;
    uint64_t v9 = rsi;
    uint64_t v10 = rdi;
    while (true) {
        v11 = v1 - 0x38;
        if (v11 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v8;
        *(uint64_t*)(v1 + 0x10) = v6;
        *(uint64_t*)(v1 + 0x18) = v4;
        *(uint64_t*)(v1 + 0x20) = v10;
        *(uint64_t*)(v1 + 0x28) = v9;
        *(uint8_t*)(v1 + 0x30) = v5;
        *(uint8_t*)(v1 + 0x31) = v7;
        runtime_morestack_noctxt(/* unknown arguments */);
        v8 = *(uint64_t*)(unknown_rsp_79fed6 + 8);
        v6 = *(uint64_t*)(unknown_rsp_79fed6 + 0x10);
        v4 = *(uint64_t*)(unknown_rsp_79fed6 + 0x18);
        v10 = *(uint64_t*)(unknown_rsp_79fed6 + 0x20);
        v9 = *(uint64_t*)(unknown_rsp_79fed6 + 0x28);
        v5 = *(uint8_t*)(unknown_rsp_79fed6 + 0x30);
        v7 = *(uint8_t*)(unknown_rsp_79fed6 + 0x31);
        v1 = unknown_rsp_79fed6;
        v2 = unknown_r14_79fed6;
        v3 = unknown_rbp_79fed6;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v12 = v1 - 0x40;
    *(uint64_t*)v12 = v4;
    uint64_t v13 = v1 - 0x81;
    *(uint8_t*)v13 = v5;
    uint64_t v14 = v1 + 0x10;
    *(uint64_t*)v14 = v6;
    uint64_t v15 = v1 - 0x82;
    *(uint8_t*)v15 = v7;
    uint64_t v16 = v1 + 8;
    *(uint64_t*)v16 = v8;
    uint64_t v17 = v1 + 0x28;
    *(uint64_t*)v17 = v9;
    uint64_t v18 = v1 + 0x20;
    *(uint64_t*)v18 = v10;
    uint64_t v19;
    uint64_t v20 = main_inkKey(v8, v6, v4, v10, v9, v5, v7, &rbx=v19) /* arguments inferred */;
    uint64_t v21 = v1 - 0x30;
    *(uint64_t*)v21 = v20;
    uint64_t v22 = v1 - 0x68;
    *(uint64_t*)v22 = v19;
    uint32_t v23 = g_193b198;
    bool v24 = v23 == 0;
    g_193b198 = v24 ? 1 : v23;
    if (!v24) {
        sync___Mutex__lockSlow(&g_193b198) /* arguments inferred */;
        v20 = *(uint64_t*)v21;
    }
    uint8_t v25;
    uint64_t v26 = runtime_mapaccess2_faststr(&g_7cd300, g_18e3d18, v20, &rbx=v25) /* arguments inferred */;
    uint64_t v27 = *(uint64_t*)v26;
    if (v25 != 0) {
        uint32_t v28 = g_193b198;
        g_193b198 = v28 - 1;
        uint32_t v29 = v28 - 1;
        if (v29 == 0) return v27;
        uint64_t v30 = v1 - 0x20;
        *(uint64_t*)v30 = v27;
        sync___Mutex__unlockSlow(&g_193b198, v29, v28) /* arguments inferred */;
        return *(uint64_t*)v30;
    }
    uint32_t v31 = g_193b198;
    g_193b198 = v31 - 1;
    uint32_t v32 = v31 - 1;
    if (v32 != 0) sync___Mutex__unlockSlow(&g_193b198, v32) /* arguments inferred */;
    uint64_t v34;
    uint64_t v33;
    uint64_t v37;
    uint64_t v36;
    uint64_t v35 = main_textMask(*(uint64_t*)v16, *(uint64_t*)v14, *(uint64_t*)v12, *(uint64_t*)v18, *(uint64_t*)v17, *(uint8_t*)v13, *(uint8_t*)v15, &rbx=v34, &rcx=v33, &rdi=v37, &rsi=v36) /* arguments inferred */;
    if (v35 == 0) return 0;
    uint64_t v38 = v1 - 0x80;
    *(uint64_t*)v38 = v35;
    uint64_t v39 = v1 - 0x60;
    *(uint64_t*)v39 = v34;
    uint64_t v40 = v1 - 0x70;
    *(uint64_t*)v40 = v36;
    uint64_t v41 = v1 - 0x78;
    *(uint64_t*)v41 = v37;
    *(uint64_t*)v11 = v33;
    uint64_t v43;
    uint64_t v42;
    uint64_t v44 = main_dilateMask(/* unknown arguments */&rbx=v43, &rcx=v42);
    uint64_t v45 = v1 - 0x10;
    *(uint64_t*)v45 = v44;
    *(uint64_t*)v12 = v43;
    uint64_t v46 = v1 - 0x48;
    *(uint64_t*)v46 = v42;
    uint64_t v49;
    uint64_t v47;
    uint64_t v52;
    uint64_t v51;
    uint64_t v48;
    uint64_t v50 = main_dilateMask(*(uint64_t*)v11, *(uint64_t*)v41, *(uint64_t*)v40, *(uint64_t*)v38, *(uint64_t*)v39, 3, &rbx=v49, &rcx=v47, &rdi=v52, &rsi=v51, &r8=v48) /* arguments inferred */;
    uint64_t v53 = v1 - 0x18;
    *(uint64_t*)v53 = v50;
    uint64_t v54 = v1 - 0x50;
    *(uint64_t*)v54 = v49;
    uint64_t v55 = v1 - 0x58;
    *(uint64_t*)v55 = v47;
    uint64_t *v56 = (uint64_t *)runtime_newobject(&g_7e7b20, /*?*/ v49, /*?*/ v47, /*?*/ v52, /*?*/ v51, /*?*/ v48) /* arguments inferred */;
    *v56 = *(uint64_t*)v38;
    v56[1] = *(uint64_t*)v39;
    v56[3] = *(uint64_t*)v41;
    v56[4] = *(uint64_t*)v40;
    if (g_193bc50 != 0) {
        v56 = (uint64_t *)runtime_gcWriteBarrierDX(v56) /* arguments inferred */;
    } else {
        v56[2] = *(uint64_t*)v11;
    }
    v56[6] = *(uint64_t*)v12;
    v56[7] = *(uint64_t*)v46;
    if (g_193bc50 != 0) {
        v56 = (uint64_t *)runtime_gcWriteBarrierDX(v56) /* arguments inferred */;
    } else {
        v56[5] = *(uint64_t*)v45;
    }
    v56[9] = *(uint64_t*)v54;
    v56[0xa] = *(uint64_t*)v55;
    if (g_193bc50 != 0) {
        v56 = (uint64_t *)runtime_gcWriteBarrierDX(v56) /* arguments inferred */;
    } else {
        v56[8] = *(uint64_t*)v53;
    }
    uint64_t v57 = v1 - 0x28;
    *(uint64_t*)v57 = (uint64_t)v56;
    uint32_t v58 = g_193b198;
    bool v59 = v58 == 0;
    g_193b198 = v59 ? 1 : v58;
    if (!v59) sync___Mutex__lockSlow(&g_193b198) /* arguments inferred */;
    uint64_t v60 = runtime_mapassign_faststr(&g_7cd300, g_18e3d18, *(uint64_t*)v21, *(uint64_t*)v22) /* arguments inferred */;
    if (g_193bc50 != 0) {
        v61 = *(uint64_t*)v57;
        runtime_gcWriteBarrier(v61) /* arguments inferred */;
    } else {
        v61 = *(uint64_t*)v57;
        *(uint64_t*)v60 = v61;
    }
    uint32_t v62 = g_193b198;
    g_193b198 = v62 - 1;
    uint32_t v63 = v62 - 1;
    if (v63 == 0) return v61;
    sync___Mutex__unlockSlow(&g_193b198, v63, v61) /* arguments inferred */;
    return *(uint64_t*)v57;
}
