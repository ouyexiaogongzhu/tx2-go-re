struct s_a0cba0_1 {
    uint8_t pad_0[0x40];
    uint64_t field_40;
    uint64_t field_48;
};
struct s_a0cba0_2 {
    uint32_t field_0;
    uint8_t field_4;
};
// assumes: go_internal_amd64 at 23 calls with inferred arguments
uint64_t tx2_internal_server___Server__gmMux_func16(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint32_t g_19d7cc0;
    extern uint64_t g_1015d98;
    uint64_t v9;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    uint64_t v6 = rdx;
    uint64_t v7 = rcx;
    uint128_t v8 = xmm15;
    while (true) {
        v9 = v1 - 0x1a0;
        if (v9 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v7;
        runtime_morestack(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_a0d00d + 8);
        v5 = *(uint64_t*)(unknown_rsp_a0d00d + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_a0d00d + 0x18);
        v1 = unknown_rsp_a0d00d;
        v2 = unknown_r14_a0d00d;
        v3 = unknown_rbp_a0d00d;
        v6 = unknown_rdx_a0d00d;
        v8 = unknown_xmm15_a0d00d;
    }
    uint64_t v10 = v1 - 0x220;
    uint64_t v11 = v1 - 8;
    *(uint64_t*)v11 = v3;
    *(uint64_t*)(v1 + 8) = v4;
    uint64_t v12 = v1 + 0x10;
    *(uint64_t*)v12 = v5;
    uint64_t v13 = v1 - 0x170;
    *(uint64_t*)v13 = v4;
    uint64_t v14 = *(uint64_t*)(v6 + 0x10);
    uint64_t v15 = v1 - 0x198;
    *(uint64_t*)v15 = *(uint64_t*)(v6 + 8);
    uint32_t *v16 = *(uint32_t **)v7;
    if (*(uint64_t*)(v7 + 8) != 4 || *v16 != 0x54534f50) {
        uint64_t v17 = v1 - 0x70;
        *(uint128_t*)v17 = v8;
        *(uint64_t*)(v1 - 0x230) = v11;
        sub_46562b(v4, v5, v7, v1 - 0x88, v14, v16) /* arguments inferred */;
        *(uint64_t*)(v1 - 0x68) = (uint64_t)&g_cdc200;
        *(uint64_t*)(v1 - 0x60) = 0xe;
        uint64_t v18 = runtime_convT(&g_cac620, v17, (uint64_t)&g_cdc200) /* arguments inferred */;
        uint64_t v19 = *(uint64_t*)(*(uint64_t*)v15);
        return ((uint64_t (*)())v19)(*(uint64_t*)v13, *(uint64_t*)v12, 0x195, &g_cac620, v18, v19) /* arguments inferred */;
    }
    uint64_t v20 = v1 + 0x18;
    *(uint64_t*)v20 = v7;
    uint64_t v21 = v1 - 0x190;
    *(uint64_t*)v21 = v14;
    uint64_t v22 = runtime_newobject(&g_c6f740, v5, v7) /* arguments inferred */;
    uint64_t v23 = v1 - 0x168;
    *(uint64_t*)v23 = v22;
    struct s_a0cba0_1 *v24 = (struct s_a0cba0_1 *)*(uint64_t*)v20;
    uint64_t v25 = v1 - 0x188;
    *(uint64_t*)v25 = v24->field_48;
    uint64_t v26 = v1 - 0x1a8;
    *(uint64_t*)v26 = v24->field_40;
    uint64_t *v27 = (uint64_t *)runtime_newobject(&g_c970e0) /* arguments inferred */;
    *v27 = *(uint64_t*)v13;
    if (g_19d7cc0 != 0) {
        v27 = (uint64_t *)runtime_gcWriteBarrierDX(v27) /* arguments inferred */;
    } else {
        v27[1] = *(uint64_t*)v12;
    }
    v27[2] = *(uint64_t*)v26;
    if (g_19d7cc0 != 0) {
        v27 = (uint64_t *)runtime_gcWriteBarrierSI(v27) /* arguments inferred */;
    } else {
        v27[3] = *(uint64_t*)v25;
    }
    uint64_t v28 = v1 - 0x178;
    *(uint64_t*)v28 = (uint64_t)v27;
    v27[4] = 0x10000;
    uint64_t v30;
    uint64_t v29 = runtime_convI2I(&g_c65060, &g_1013338, &rbx=v30) /* arguments inferred */;
    uint64_t v31 = v1 - 0x180;
    *(uint64_t*)v31 = v29;
    uint64_t v32 = runtime_newobject(&g_caeaa0, /*?*/ v30) /* arguments inferred */;
    *(uint64_t*)v32 = *(uint64_t*)v31;
    if (g_19d7cc0 != 0) {
        v32 = runtime_gcWriteBarrierDX(v32) /* arguments inferred */;
    } else {
        *(uint64_t*)(v32 + 8) = *(uint64_t*)v28;
    }
    uint64_t v33 = encoding_json___Decoder__Decode(v32, &g_c36280, *(uint64_t*)v23) /* arguments inferred */;
    if (v33 == 0) {
        uint64_t v34 = v1 - 0x160;
        *(uint128_t*)v34 = unknown_xmm15_a0cdd4;
        uint64_t v35 = v1 - 0x150;
        *(uint128_t*)v35 = unknown_xmm15_a0cdd4;
        uint64_t v36 = runtime_convT32(*(uint32_t*)(*(uint64_t*)v23)) /* arguments inferred */;
        *(uint64_t*)v34 = (uint64_t)&g_c423e0;
        *(uint64_t*)(v1 - 0x158) = v36;
        uint64_t v37 = *(uint8_t*)(*(uint64_t*)v23 + 4);
        *(uint64_t*)v35 = (uint64_t)&g_c40d60;
        *(uint64_t*)(v1 - 0x148) = v37 * 8 + 0x1401900;
        uint64_t v38 = fmt_Sprintf(&g_d02d9b, 0x25, v34, 2, 2) /* arguments inferred */;
        tx2_internal_server___Server__gmNoteWrite(*(uint64_t*)v21, v38) /* arguments inferred */;
        struct s_a0cba0_2 *v39 = (struct s_a0cba0_2 *)*(uint64_t*)v23;
        uint64_t v40 = tx2_internal_server___Server__gmSetSpawnedPersist(*(uint64_t*)v21, v39->field_0, v39->field_4) /* arguments inferred */;
        uint64_t v41 = v1 - 0x140;
        *(uint64_t*)v41 = *(uint64_t*)v10;
        uint64_t v42 = v1 - 0x230;
        *(uint64_t*)v42 = v11;
        uint64_t v43 = sub_46598c(v40) /* arguments inferred */;
        uint64_t v44 = *(uint8_t*)v41;
        *(uint64_t*)v9 = v44;
        uint64_t v45 = v1 - 0xd8;
        *(uint64_t*)v45 = *(uint64_t*)v41;
        *(uint64_t*)v42 = *(uint64_t*)v42;
        sub_46598c(v43) /* arguments inferred */;
        uint64_t v46 = runtime_convT(&g_cb5c00, v45, v44) /* arguments inferred */;
        uint64_t v47 = *(uint64_t*)(*(uint64_t*)v15);
        return ((uint64_t (*)())v47)(*(uint64_t*)v13, *(uint64_t*)v12, (uint64_t)(*(uint64_t*)v9 != 0 ? 0xc8 : 0x190), &g_cb5c00, v46, v47) /* arguments inferred */;
    }
    uint64_t v48 = g_1015d98;
    uint64_t v49 = v1 - 0x70;
    *(uint64_t*)v49 = v48;
    *(uint64_t*)(v1 - 0x230) = v11;
    sub_46598c(v33) /* arguments inferred */;
    uint64_t v50 = runtime_convT(&g_cac620, v49, v48) /* arguments inferred */;
    uint64_t v51 = *(uint64_t*)(*(uint64_t*)v15);
    return ((uint64_t (*)())v51)(*(uint64_t*)v13, *(uint64_t*)v12, 0x190, &g_cac620, v50, v51) /* arguments inferred */;
}
