struct s_7d4da0_1 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
};
struct s_7d4da0_2 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
};
// assumes: go_internal_amd64 at 18 calls with inferred arguments; the return value is not shown: every call in the image (2 sites) overwrites the result registers before reading them
void tx2_internal_actcode___Manager__RefreshNow(uint64_t *rax) {
    extern uint32_t g_19d7cc0;
    uint64_t v5;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t *v4 = rax;
    while (true) {
        v5 = v1 - 0x88;
        if (v5 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = (uint64_t)v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t **)(unknown_rsp_7d51c8 + 8);
        v1 = unknown_rsp_7d51c8;
        v2 = unknown_r14_7d51c8;
        v3 = unknown_rbp_7d51c8;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v6 = v1 + 8;
    *(uint64_t*)v6 = (uint64_t)v4;
    uint64_t v8;
    uint64_t v9;
    uint64_t v10;
    uint64_t v11;
    uint64_t v7 = tx2_internal_actcode___Gen__Next(v4[3], v4[4], v4[6], &rbx=v8, &rcx=v9, &rdi=v10, &rsi=v11) /* arguments inferred */;
    bool v12 = v10 == 0;
    if (!v12) {
        uint64_t v13 = v1 - 0x70;
        *(uint128_t*)v13 = unknown_xmm15_7d4de0;
        if (!v12) v10 = *(uint64_t*)(v10 + 8);
        *(uint64_t*)v13 = v10;
        *(uint64_t*)(v1 - 0x68) = v11;
        fmt_Errorf(&g_cf0538, 0x19, v13, 1, 1) /* arguments inferred */;
        return;
    }
    uint64_t v14 = v1 - 0xa8;
    *(uint64_t*)v14 = v9;
    uint64_t v15 = v1 - 0x80;
    *(uint64_t*)v15 = v7;
    uint64_t v16 = v1 - 0xb0;
    *(uint64_t*)v16 = v8;
    uint64_t v18;
    uint64_t v19;
    uint64_t v17 = time_Now(v7, /*?*/ v8, /*?*/ v9, &rbx=v18, &rcx=v19) /* arguments inferred */;
    uint64_t v20 = v1 - 0x98;
    *(uint64_t*)v20 = v17;
    uint64_t v21 = v1 - 0xa0;
    *(uint64_t*)v21 = v18;
    uint64_t v22 = v1 - 0x78;
    *(uint64_t*)v22 = v19;
    uint64_t v24;
    uint64_t v23 = time_Time_Format(v17, &rbx=v24) /* arguments inferred */;
    uint64_t v25 = v1 - 0x60;
    *(uint64_t*)v25 = *(uint64_t*)v20;
    *(uint64_t*)(v1 - 0x58) = *(uint64_t*)v21;
    *(uint64_t*)(v1 - 0x50) = *(uint64_t*)v22;
    uint64_t v26 = v1 - 0x90;
    *(uint64_t*)v26 = v23;
    uint64_t v27 = v1 - 0xc0;
    *(uint64_t*)v27 = v24;
    uint64_t v29;
    uint64_t v30;
    uint64_t v28 = tx2_internal_store___Db__ReplaceActCodes(*(uint64_t*)(*(uint64_t*)v6), *(uint64_t*)v15, *(uint64_t*)v16, *(uint64_t*)v14, v23, &rbx=v29, &rcx=v30) /* arguments inferred */;
    bool v31 = v29 == 0;
    if (!v31) {
        uint64_t v32 = v1 - 0x70;
        *(uint128_t*)v32 = unknown_xmm15_7d4f45;
        if (!v31) v29 = *(uint64_t*)(v29 + 8);
        *(uint64_t*)v32 = v29;
        *(uint64_t*)(v1 - 0x68) = v30;
        fmt_Errorf(&g_cf579a, 0x1c, v32, 1, 1) /* arguments inferred */;
        return;
    }
    uint64_t v33 = v1 - 0xb8;
    *(uint64_t*)v33 = v28;
    uint64_t v34 = *(uint64_t*)v6;
    uint64_t v35 = v34 + 0x4c;
    uint32_t v36 = *(uint32_t*)v35;
    bool v37 = v36 == 0;
    *(uint32_t*)v35 = v37 ? 1 : v36;
    if (!v37) {
        *(uint64_t*)v5 = v35;
        sync___Mutex__lockSlow(v35) /* arguments inferred */;
        v35 = *(uint64_t*)v5;
        v34 = *(uint64_t*)v6;
    }
    *(uint64_t*)(v34 + 0x68) = *(uint64_t*)v27;
    if (g_19d7cc0 != 0) {
        v35 = runtime_gcWriteBarrierSI(v35) /* arguments inferred */;
        v34 = unknown_rdx_7d501a;
    } else {
        *(uint64_t*)(v34 + 0x60) = *(uint64_t*)v26;
    }
    uint64_t v38 = v34 + 0x4c;
    uint32_t v39 = *(uint32_t*)v38;
    *(uint32_t*)v38 = v39 - 1;
    uint32_t v40 = v39 - 1;
    if (v40 != 0) sync___Mutex__unlockSlow(v35, v40) /* arguments inferred */;
    uint64_t v41 = tx2_internal_actcode___Manager__writeLogFile(/* unknown arguments */);
    if (v41 != 0) {
        struct s_7d4da0_1 *v42 = (struct s_7d4da0_1 *)*(uint64_t*)v6;
        ((uint64_t (*)())*(uint64_t*)(v42->field_8 + 0x18))(v42->field_10, &g_d32b8e, 0x59, v41) /* arguments inferred */;
    }
    uint64_t v43 = v1 - 0x48;
    *(uint128_t*)v43 = unknown_xmm15_7d5073;
    uint64_t v44 = v1 - 0x38;
    *(uint128_t*)v44 = unknown_xmm15_7d5073;
    uint64_t v45 = v1 - 0x28;
    *(uint128_t*)v45 = unknown_xmm15_7d5073;
    uint64_t v46 = v1 - 0x18;
    *(uint128_t*)v46 = unknown_xmm15_7d5073;
    uint64_t v47 = runtime_convT64(*(uint64_t*)v33) /* arguments inferred */;
    *(uint64_t*)v43 = (uint64_t)&g_c42360;
    *(uint64_t*)(v1 - 0x40) = v47;
    uint64_t v48 = runtime_convTstring(*(uint64_t*)v26, *(uint64_t*)v27, (uint64_t)&g_c42360) /* arguments inferred */;
    *(uint64_t*)v44 = (uint64_t)&g_c42c20;
    *(uint64_t*)(v1 - 0x30) = v48;
    uint64_t v49 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v6 + 0x30)) /* arguments inferred */;
    *(uint64_t*)v45 = (uint64_t)&g_c42360;
    *(uint64_t*)(v1 - 0x20) = v49;
    uint64_t v50 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v6 + 0x28)) /* arguments inferred */;
    *(uint64_t*)v46 = (uint64_t)&g_c42360;
    *(uint64_t*)(v1 - 0x10) = v50;
    uint64_t v51 = fmt_Sprintf(&g_d41266, 0x6e, v43, 4, 4) /* arguments inferred */;
    struct s_7d4da0_2 *v52 = (struct s_7d4da0_2 *)*(uint64_t*)v6;
    ((uint64_t (*)())*(uint64_t*)(v52->field_8 + 0x20))(v52->field_10, v51) /* arguments inferred */;
}
