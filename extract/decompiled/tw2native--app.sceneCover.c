struct s_77f2c0_1 {
    uint8_t pad_0[0x38];
    uint64_t field_38;
    uint64_t field_40;
};
// assumes: go_internal_amd64 at 12 calls with inferred arguments
uint64_t main___app__sceneCover(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8, uint64_t r9, uint64_t r10) {
    extern uint32_t g_193b190, g_193bc50;
    extern uint64_t g_18e3d00, g_193b188, g_193b180;
    uint64_t v38;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rcx;
    uint64_t v6 = rsi;
    uint64_t v7 = rdi;
    uint128_t v8 = xmm15;
    uint64_t v9 = rbx;
    uint64_t v10 = r10;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v9;
        *(uint64_t*)(v1 + 0x18) = v5;
        *(uint64_t*)(v1 + 0x20) = v7;
        *(uint64_t*)(v1 + 0x28) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_77f540 + 8);
        v9 = *(uint64_t*)(unknown_rsp_77f540 + 0x10);
        v5 = *(uint64_t*)(unknown_rsp_77f540 + 0x18);
        v7 = *(uint64_t*)(unknown_rsp_77f540 + 0x20);
        v6 = *(uint64_t*)(unknown_rsp_77f540 + 0x28);
        v1 = unknown_rsp_77f540;
        v2 = unknown_r14_77f540;
        v3 = unknown_rbp_77f540;
        v8 = unknown_xmm15_77f540;
        v10 = unknown_r10_77f540;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v11 = v1 + 8;
    *(uint64_t*)v11 = v4;
    uint64_t v12 = v1 + 0x18;
    *(uint64_t*)v12 = v5;
    uint64_t v13 = v1 + 0x28;
    *(uint64_t*)v13 = v6;
    uint64_t v14 = v1 + 0x20;
    *(uint64_t*)v14 = v7;
    uint64_t v15 = v1 - 0x48;
    *(uint128_t*)v15 = v8;
    uint64_t v16 = v1 - 0x40;
    *(uint128_t*)v16 = v8;
    *(uint64_t*)v15 = v9;
    *(uint64_t*)v16 = *(uint64_t*)(v4 + 0x38);
    *(uint64_t*)(v1 - 0x38) = *(uint64_t*)(v4 + 0x40);
    uint32_t v17 = g_193b190;
    bool v18 = v17 == 0;
    g_193b190 = v18 ? 1 : v17;
    uint64_t v19 = (v10 & 0xffffffffffffff00) | v18;
    if (!v18) sync___Mutex__lockSlow(&g_193b190, v9, v5, v7, v6, 0x193b190, 1, v19) /* arguments inferred */;
    uint64_t v20 = v1 - 0x30;
    *(uint64_t*)v20 = *(uint64_t*)v15;
    uint64_t v21 = v1 - 0x28;
    *(uint128_t*)v21 = *(uint128_t*)v16;
    uint8_t v23;
    uint64_t v22 = runtime_mapaccess2(&g_7cc940, g_18e3d00, v20, &rbx=v23) /* arguments inferred */;
    uint64_t v24 = *(uint64_t*)v22;
    if (v23 != 0) {
        uint32_t v25 = g_193b190;
        g_193b190 = v25 - 1;
        uint32_t v26 = v25 - 1;
        if (v26 == 0) return v24;
        uint64_t v27 = v1 - 0x10;
        *(uint64_t*)v27 = v24;
        sync___Mutex__unlockSlow(&g_193b190, v26, v25) /* arguments inferred */;
        return *(uint64_t*)v27;
    }
    struct s_77f2c0_1 *v28 = (struct s_77f2c0_1 *)*(uint64_t*)v11;
    if (v28->field_38 != g_193b188 || v28->field_40 != g_193b180) {
        uint64_t v29 = runtime_makemap_small(v24) /* arguments inferred */;
        if (g_193bc50 != 0) {
            runtime_gcWriteBarrier(v29) /* arguments inferred */;
        } else {
            g_18e3d00 = v29;
        }
        v28 = (struct s_77f2c0_1 *)*(uint64_t*)v11;
        uint64_t v30 = v28->field_40;
        g_193b188 = v28->field_38;
        g_193b180 = v30;
    }
    uint32_t v31 = g_193b190;
    g_193b190 = v31 - 1;
    uint32_t v32 = v31 - 1;
    if (v32 != 0) {
        sync___Mutex__unlockSlow(&g_193b190, v32) /* arguments inferred */;
        v28 = (struct s_77f2c0_1 *)*(uint64_t*)v11;
    }
    uint64_t v33 = main_decodeCover(*(uint64_t*)v12, *(uint64_t*)v14, *(uint64_t*)v13, v28->field_38, v28->field_40) /* arguments inferred */;
    uint64_t v34 = v1 - 0x18;
    *(uint64_t*)v34 = v33;
    uint32_t v35 = g_193b190;
    bool v36 = v35 == 0;
    g_193b190 = v36 ? 1 : v35;
    if (!v36) sync___Mutex__lockSlow(&g_193b190) /* arguments inferred */;
    *(uint64_t*)v20 = *(uint64_t*)v15;
    *(uint128_t*)v21 = *(uint128_t*)v16;
    uint64_t v37 = runtime_mapassign(&g_7cc940, g_18e3d00, v20) /* arguments inferred */;
    if (g_193bc50 != 0) {
        v38 = *(uint64_t*)v34;
        runtime_gcWriteBarrier(v38) /* arguments inferred */;
    } else {
        v38 = *(uint64_t*)v34;
        *(uint64_t*)v37 = v38;
    }
    uint32_t v39 = g_193b190;
    g_193b190 = v39 - 1;
    uint32_t v40 = v39 - 1;
    if (v40 == 0) return v38;
    sync___Mutex__unlockSlow(&g_193b190, v40, v38) /* arguments inferred */;
    return *(uint64_t*)v34;
}
