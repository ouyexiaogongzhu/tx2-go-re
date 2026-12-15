struct s_a0c700_1 {
    uint8_t pad_0[0x40];
    uint64_t field_40;
    uint64_t field_48;
};
struct s_a0c700_2 {
    uint32_t field_0;
    uint8_t pad_4[4];
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 24 calls with inferred arguments
uint64_t tx2_internal_server___Server__gmMux_func17(uint64_t rax, uint64_t rbx, uint64_t rcx) {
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
        v9 = v1 - 0x1a8;
        if (v9 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v7;
        runtime_morestack(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_a0cb72 + 8);
        v5 = *(uint64_t*)(unknown_rsp_a0cb72 + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_a0cb72 + 0x18);
        v1 = unknown_rsp_a0cb72;
        v2 = unknown_r14_a0cb72;
        v3 = unknown_rbp_a0cb72;
        v6 = unknown_rdx_a0cb72;
        v8 = unknown_xmm15_a0cb72;
    }
    uint64_t v10 = v1 - 0x228;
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
        *(uint64_t*)(v1 - 0x238) = v11;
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
    uint64_t v22 = runtime_newobject(&g_c6f6c0, v5, v7) /* arguments inferred */;
    uint64_t v23 = v1 - 0x168;
    *(uint64_t*)v23 = v22;
    struct s_a0c700_1 *v24 = (struct s_a0c700_1 *)*(uint64_t*)v20;
    uint64_t v25 = v1 - 0x188;
    *(uint64_t*)v25 = v24->field_48;
    *(uint64_t*)v9 = v24->field_40;
    uint64_t *v26 = (uint64_t *)runtime_newobject(&g_c970e0) /* arguments inferred */;
    *v26 = *(uint64_t*)v13;
    if (g_19d7cc0 != 0) {
        v26 = (uint64_t *)runtime_gcWriteBarrierDX(v26) /* arguments inferred */;
    } else {
        v26[1] = *(uint64_t*)v12;
    }
    v26[2] = *(uint64_t*)v9;
    if (g_19d7cc0 != 0) {
        v26 = (uint64_t *)runtime_gcWriteBarrierSI(v26) /* arguments inferred */;
    } else {
        v26[3] = *(uint64_t*)v25;
    }
    uint64_t v27 = v1 - 0x178;
    *(uint64_t*)v27 = (uint64_t)v26;
    v26[4] = 0x10000;
    uint64_t v29;
    uint64_t v28 = runtime_convI2I(&g_c65060, &g_1013338, &rbx=v29) /* arguments inferred */;
    uint64_t v30 = v1 - 0x180;
    *(uint64_t*)v30 = v28;
    uint64_t v31 = runtime_newobject(&g_caeaa0, /*?*/ v29) /* arguments inferred */;
    *(uint64_t*)v31 = *(uint64_t*)v30;
    if (g_19d7cc0 != 0) {
        v31 = runtime_gcWriteBarrierDX(v31) /* arguments inferred */;
    } else {
        *(uint64_t*)(v31 + 8) = *(uint64_t*)v27;
    }
    uint64_t v32 = encoding_json___Decoder__Decode(v31, &g_c36240, *(uint64_t*)v23) /* arguments inferred */;
    if (v32 == 0) {
        uint64_t v33 = v1 - 0x160;
        *(uint128_t*)v33 = unknown_xmm15_a0c940;
        uint64_t v34 = v1 - 0x150;
        *(uint128_t*)v34 = unknown_xmm15_a0c940;
        uint64_t v35 = runtime_convT32(*(uint32_t*)(*(uint64_t*)v23)) /* arguments inferred */;
        *(uint64_t*)v33 = (uint64_t)&g_c423e0;
        *(uint64_t*)(v1 - 0x158) = v35;
        uint64_t v36 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v23 + 8)) /* arguments inferred */;
        *(uint64_t*)v34 = (uint64_t)&g_c415a0;
        *(uint64_t*)(v1 - 0x148) = v36;
        uint64_t v37 = fmt_Sprintf(&g_d04f4f, 0x27, v33, 2, 2) /* arguments inferred */;
        tx2_internal_server___Server__gmNoteWrite(*(uint64_t*)v21, v37) /* arguments inferred */;
        struct s_a0c700_2 *v38 = (struct s_a0c700_2 *)*(uint64_t*)v23;
        uint64_t v39 = tx2_internal_server___Server__gmSetSpawnedPatrol(*(uint64_t*)v21, v38->field_0, v38) /* arguments inferred */;
        uint64_t v40 = v1 - 0x140;
        *(uint64_t*)v40 = *(uint64_t*)v10;
        uint64_t v41 = v1 - 0x238;
        *(uint64_t*)v41 = v11;
        uint64_t v42 = sub_46598c(v39) /* arguments inferred */;
        uint64_t v43 = *(uint8_t*)v40;
        uint64_t v44 = v1 - 0x1a0;
        *(uint64_t*)v44 = v43;
        uint64_t v45 = v1 - 0xd8;
        *(uint64_t*)v45 = *(uint64_t*)v40;
        *(uint64_t*)v41 = *(uint64_t*)v41;
        sub_46598c(v42) /* arguments inferred */;
        uint64_t v46 = runtime_convT(&g_cb5c00, v45, v43) /* arguments inferred */;
        uint64_t v47 = *(uint64_t*)(*(uint64_t*)v15);
        return ((uint64_t (*)())v47)(*(uint64_t*)v13, *(uint64_t*)v12, (uint64_t)(*(uint64_t*)v44 != 0 ? 0xc8 : 0x190), &g_cb5c00, v46, v47) /* arguments inferred */;
    }
    uint64_t v48 = g_1015d98;
    uint64_t v49 = v1 - 0x70;
    *(uint64_t*)v49 = v48;
    *(uint64_t*)(v1 - 0x238) = v11;
    sub_46598c(v32) /* arguments inferred */;
    uint64_t v50 = runtime_convT(&g_cac620, v49, v48) /* arguments inferred */;
    uint64_t v51 = *(uint64_t*)(*(uint64_t*)v15);
    return ((uint64_t (*)())v51)(*(uint64_t*)v13, *(uint64_t*)v12, 0x190, &g_cac620, v50, v51) /* arguments inferred */;
}
