struct s_a0bd00_1 {
    uint8_t pad_0[0x40];
    uint64_t field_40;
    uint64_t field_48;
};
struct s_a0bd00_2 {
    uint32_t field_0;
    uint8_t pad_4[0xc];
    uint64_t field_10;
};
struct s_a0bd00_3 {
    uint32_t field_0;
    uint8_t pad_4[0xc];
    uint64_t field_10;
};
struct s_a0bd00_4 {
    uint32_t field_0;
    uint8_t pad_4[4];
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
// assumes: go_internal_amd64 at 26 calls with inferred arguments
uint64_t tx2_internal_server___Server__gmMux_func19(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint32_t g_19d7cc0;
    extern uint64_t g_1015d98;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    uint64_t v6 = rdx;
    uint64_t v7 = rcx;
    uint128_t v8 = xmm15;
    while (v1 - 0x1d0 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v7;
        runtime_morestack(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_a0c1f6 + 8);
        v5 = *(uint64_t*)(unknown_rsp_a0c1f6 + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_a0c1f6 + 0x18);
        v1 = unknown_rsp_a0c1f6;
        v2 = unknown_r14_a0c1f6;
        v3 = unknown_rbp_a0c1f6;
        v6 = unknown_rdx_a0c1f6;
        v8 = unknown_xmm15_a0c1f6;
    }
    uint64_t v9 = v1 - 0x250;
    uint64_t v10 = v1 - 8;
    *(uint64_t*)v10 = v3;
    *(uint64_t*)(v1 + 8) = v4;
    uint64_t v11 = v1 + 0x10;
    *(uint64_t*)v11 = v5;
    uint64_t v12 = v1 - 0x180;
    *(uint64_t*)v12 = v4;
    uint64_t v13 = *(uint64_t*)(v6 + 0x10);
    uint64_t v14 = v1 - 0x1a8;
    *(uint64_t*)v14 = *(uint64_t*)(v6 + 8);
    uint32_t *v15 = *(uint32_t **)v7;
    if (*(uint64_t*)(v7 + 8) != 4 || *v15 != 0x54534f50) {
        uint64_t v16 = v1 - 0x70;
        *(uint128_t*)v16 = v8;
        *(uint64_t*)(v1 - 0x260) = v10;
        sub_46562b(v4, v5, v7, v1 - 0x88, v13, v15) /* arguments inferred */;
        *(uint64_t*)(v1 - 0x68) = (uint64_t)&g_cdc200;
        *(uint64_t*)(v1 - 0x60) = 0xe;
        uint64_t v17 = runtime_convT(&g_cac620, v16, (uint64_t)&g_cdc200) /* arguments inferred */;
        uint64_t v18 = *(uint64_t*)(*(uint64_t*)v14);
        return ((uint64_t (*)())v18)(*(uint64_t*)v12, *(uint64_t*)v11, 0x195, &g_cac620, v17, v18) /* arguments inferred */;
    }
    uint64_t v19 = v1 + 0x18;
    *(uint64_t*)v19 = v7;
    uint64_t v20 = v1 - 0x1a0;
    *(uint64_t*)v20 = v13;
    uint64_t v21 = runtime_newobject(&g_c6f7c0, v5, v7) /* arguments inferred */;
    uint64_t v22 = v1 - 0x178;
    *(uint64_t*)v22 = v21;
    *(uint64_t*)(v21 + 8) = 0;
    struct s_a0bd00_1 *v23 = (struct s_a0bd00_1 *)*(uint64_t*)v19;
    uint64_t v24 = v1 - 0x198;
    *(uint64_t*)v24 = v23->field_48;
    uint64_t v25 = v1 - 0x1c0;
    *(uint64_t*)v25 = v23->field_40;
    uint64_t *v26 = (uint64_t *)runtime_newobject(&g_c970e0) /* arguments inferred */;
    *v26 = *(uint64_t*)v12;
    if (g_19d7cc0 != 0) {
        v26 = (uint64_t *)runtime_gcWriteBarrierDX(v26) /* arguments inferred */;
    } else {
        v26[1] = *(uint64_t*)v11;
    }
    v26[2] = *(uint64_t*)v25;
    if (g_19d7cc0 != 0) {
        v26 = (uint64_t *)runtime_gcWriteBarrierSI(v26) /* arguments inferred */;
    } else {
        v26[3] = *(uint64_t*)v24;
    }
    uint64_t v27 = v1 - 0x188;
    *(uint64_t*)v27 = (uint64_t)v26;
    v26[4] = 0x100000;
    uint64_t v29;
    uint64_t v28 = runtime_convI2I(&g_c65060, &g_1013338, &rbx=v29) /* arguments inferred */;
    uint64_t v30 = v1 - 0x190;
    *(uint64_t*)v30 = v28;
    uint64_t v31 = runtime_newobject(&g_caeaa0, /*?*/ v29) /* arguments inferred */;
    *(uint64_t*)v31 = *(uint64_t*)v30;
    if (g_19d7cc0 != 0) {
        v31 = runtime_gcWriteBarrierDX(v31) /* arguments inferred */;
    } else {
        *(uint64_t*)(v31 + 8) = *(uint64_t*)v27;
    }
    uint64_t v32 = encoding_json___Decoder__Decode(v31, &g_c362c0, *(uint64_t*)v22) /* arguments inferred */;
    if (v32 != 0) {
        uint64_t v33 = g_1015d98;
        uint64_t v34 = v1 - 0x70;
        *(uint64_t*)v34 = v33;
        *(uint64_t*)(v1 - 0x260) = v10;
        sub_46598c(v32) /* arguments inferred */;
        uint64_t v35 = runtime_convT(&g_cac620, v34, v33) /* arguments inferred */;
        uint64_t v36 = *(uint64_t*)(*(uint64_t*)v14);
        return ((uint64_t (*)())v36)(*(uint64_t*)v12, *(uint64_t*)v11, 0x190, &g_cac620, v35, v36) /* arguments inferred */;
    }
    struct s_a0bd00_2 *v37 = (struct s_a0bd00_2 *)*(uint64_t*)v22;
    uint64_t v38 = v1 - 0x1b0;
    *(uint64_t*)v38 = v37->field_10;
    uint64_t v39 = v1 - 0x160;
    *(uint128_t*)v39 = unknown_xmm15_a0bf47;
    uint64_t v40 = v1 - 0x150;
    *(uint128_t*)v40 = unknown_xmm15_a0bf47;
    uint64_t v41 = runtime_convT32(v37->field_0) /* arguments inferred */;
    *(uint64_t*)v39 = (uint64_t)&g_c423e0;
    *(uint64_t*)(v1 - 0x158) = v41;
    uint64_t v42 = runtime_convT64(*(uint64_t*)v38) /* arguments inferred */;
    *(uint64_t*)v40 = (uint64_t)&g_c42360;
    *(uint64_t*)(v1 - 0x148) = v42;
    uint64_t v43 = fmt_Sprintf(&g_d02ec3, 0x25, v39, 2, 2) /* arguments inferred */;
    struct s_a0bd00_3 *v44 = (struct s_a0bd00_3 *)*(uint64_t*)v22;
    if (v44->field_10 == 0) {
        uint64_t v45 = v1 - 0x170;
        *(uint128_t*)v45 = unknown_xmm15_a0bfe0;
        uint64_t v46 = runtime_convT32(v44->field_0) /* arguments inferred */;
        *(uint64_t*)v45 = (uint64_t)&g_c423e0;
        *(uint64_t*)(v1 - 0x168) = v46;
        v43 = fmt_Sprintf(&g_cf190b, 0x19, v45, 1, 1) /* arguments inferred */;
    }
    tx2_internal_server___Server__gmNoteWrite(*(uint64_t*)v20, v43) /* arguments inferred */;
    struct s_a0bd00_4 *v47 = (struct s_a0bd00_4 *)*(uint64_t*)v22;
    uint64_t v48 = tx2_internal_server___Server__gmSetSpawnRoute(*(uint64_t*)v20, v47->field_0, v47->field_8, v47->field_10, v47->field_18) /* arguments inferred */;
    uint64_t v49 = v1 - 0x140;
    *(uint64_t*)v49 = *(uint64_t*)v9;
    uint64_t v50 = v1 - 0x260;
    *(uint64_t*)v50 = v10;
    uint64_t v51 = sub_46598c(v48) /* arguments inferred */;
    uint64_t v52 = v1 - 0x1b8;
    *(uint64_t*)v52 = *(uint8_t*)v49;
    uint64_t v53 = v1 - 0xd8;
    *(uint64_t*)v53 = *(uint64_t*)v49;
    *(uint64_t*)v50 = *(uint64_t*)v50;
    sub_46598c(v51) /* arguments inferred */;
    uint64_t v54 = runtime_convT(&g_cb5c00, v53) /* arguments inferred */;
    uint64_t v55 = *(uint64_t*)(*(uint64_t*)v14);
    return ((uint64_t (*)())v55)(*(uint64_t*)v12, *(uint64_t*)v11, (uint64_t)(*(uint64_t*)v52 != 0 ? 0xc8 : 0x190), &g_cb5c00, v54, v54, v55) /* arguments inferred */;
}
