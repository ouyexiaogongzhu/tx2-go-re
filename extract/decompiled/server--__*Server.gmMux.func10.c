struct s_a0e880_1 {
    uint8_t pad_0[0x40];
    uint64_t field_40;
    uint64_t field_48;
};
struct s_a0e880_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_a0e880_3 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
// assumes: go_internal_amd64 at 25 calls with inferred arguments
uint64_t tx2_internal_server___Server__gmMux_func10(uint64_t rax, uint64_t rbx, uint64_t rcx) {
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
    while (v1 - 0x160 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v7;
        runtime_morestack(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_a0ed50 + 8);
        v5 = *(uint64_t*)(unknown_rsp_a0ed50 + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_a0ed50 + 0x18);
        v1 = unknown_rsp_a0ed50;
        v2 = unknown_r14_a0ed50;
        v3 = unknown_rbp_a0ed50;
        v6 = unknown_rdx_a0ed50;
        v8 = unknown_xmm15_a0ed50;
    }
    uint64_t v9 = v1 - 0x1e0;
    uint64_t v10 = v1 - 8;
    *(uint64_t*)v10 = v3;
    *(uint64_t*)(v1 + 8) = v4;
    uint64_t v11 = v1 + 0x10;
    *(uint64_t*)v11 = v5;
    uint64_t v12 = v1 - 0x118;
    *(uint64_t*)v12 = v4;
    uint64_t v13 = *(uint64_t*)(v6 + 0x10);
    uint64_t v14 = v1 - 0x140;
    *(uint64_t*)v14 = *(uint64_t*)(v6 + 8);
    uint32_t *v15 = *(uint32_t **)v7;
    if (*(uint64_t*)(v7 + 8) != 4 || *v15 != 0x54534f50) {
        uint64_t v16 = v1 - 0x70;
        *(uint128_t*)v16 = v8;
        *(uint64_t*)(v1 - 0x1f0) = v10;
        sub_46562b(v4, v5, v7, v1 - 0x88, v13, v15) /* arguments inferred */;
        *(uint64_t*)(v1 - 0x68) = (uint64_t)&g_cdc200;
        *(uint64_t*)(v1 - 0x60) = 0xe;
        uint64_t v17 = runtime_convT(&g_cac620, v16, (uint64_t)&g_cdc200) /* arguments inferred */;
        uint64_t v18 = *(uint64_t*)(*(uint64_t*)v14);
        return ((uint64_t (*)())v18)(*(uint64_t*)v12, *(uint64_t*)v11, 0x195, &g_cac620, v17, v18) /* arguments inferred */;
    }
    uint64_t v19 = v1 + 0x18;
    *(uint64_t*)v19 = v7;
    uint64_t v20 = v1 - 0x138;
    *(uint64_t*)v20 = v13;
    uint64_t v21 = runtime_newobject(&g_c7dea0, v5, v7) /* arguments inferred */;
    uint64_t v22 = v1 - 0x110;
    *(uint64_t*)v22 = v21;
    *(uint64_t*)v21 = 0;
    struct s_a0e880_1 *v23 = (struct s_a0e880_1 *)*(uint64_t*)v19;
    uint64_t v24 = v1 - 0x130;
    *(uint64_t*)v24 = v23->field_48;
    uint64_t v25 = v1 - 0x150;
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
    uint64_t v27 = v1 - 0x120;
    *(uint64_t*)v27 = (uint64_t)v26;
    v26[4] = 0x10000;
    uint64_t v29;
    uint64_t v28 = runtime_convI2I(&g_c65060, &g_1013338, &rbx=v29) /* arguments inferred */;
    uint64_t v30 = v1 - 0x128;
    *(uint64_t*)v30 = v28;
    uint64_t v31 = runtime_newobject(&g_caeaa0, /*?*/ v29) /* arguments inferred */;
    *(uint64_t*)v31 = *(uint64_t*)v30;
    if (g_19d7cc0 != 0) {
        v31 = runtime_gcWriteBarrierDX(v31) /* arguments inferred */;
    } else {
        *(uint64_t*)(v31 + 8) = *(uint64_t*)v27;
    }
    uint64_t v32 = encoding_json___Decoder__Decode(v31, &g_c36540, *(uint64_t*)v22) /* arguments inferred */;
    if (v32 == 0) {
        uint64_t v33 = v1 - 0x108;
        *(uint128_t*)v33 = unknown_xmm15_a0eac7;
        uint64_t v34 = v1 - 0xf8;
        *(uint128_t*)v34 = unknown_xmm15_a0eac7;
        uint64_t v35 = v1 - 0xe8;
        *(uint128_t*)v35 = unknown_xmm15_a0eac7;
        struct s_a0e880_2 *v36 = (struct s_a0e880_2 *)*(uint64_t*)v22;
        uint64_t v37 = runtime_convTstring(v36->field_0, v36->field_8, v36) /* arguments inferred */;
        *(uint64_t*)v33 = (uint64_t)&g_c42c20;
        *(uint64_t*)(v1 - 0x100) = v37;
        uint64_t v38 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v22 + 0x10)) /* arguments inferred */;
        *(uint64_t*)v34 = (uint64_t)&g_c42360;
        *(uint64_t*)(v1 - 0xf0) = v38;
        uint64_t v39 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v22 + 0x18)) /* arguments inferred */;
        *(uint64_t*)v35 = (uint64_t)&g_c42360;
        *(uint64_t*)(v1 - 0xe0) = v39;
        uint64_t v40 = fmt_Sprintf(&g_d0021c, 0x23, v33, 3, 3) /* arguments inferred */;
        tx2_internal_server___Server__gmNoteWrite(*(uint64_t*)v20, v40) /* arguments inferred */;
        struct s_a0e880_3 *v41 = (struct s_a0e880_3 *)*(uint64_t*)v22;
        uint64_t v42 = tx2_internal_server___Server__gmGive(*(uint64_t*)v20, v41->field_0, v41->field_8, v41->field_10, v41->field_18) /* arguments inferred */;
        uint64_t v43 = v1 - 0xd8;
        *(uint64_t*)v43 = *(uint64_t*)v9;
        uint64_t v44 = v1 - 0x1f0;
        *(uint64_t*)v44 = v10;
        uint64_t v45 = sub_46598c(v42) /* arguments inferred */;
        uint64_t v46 = *(uint8_t*)v43;
        uint64_t v47 = v1 - 0x148;
        *(uint64_t*)v47 = v46;
        uint64_t v48 = v1 - 0x70;
        *(uint64_t*)v48 = *(uint64_t*)v43;
        *(uint64_t*)v44 = *(uint64_t*)v44;
        sub_46598c(v45) /* arguments inferred */;
        uint64_t v49 = runtime_convT(&g_cac620, v48, v46) /* arguments inferred */;
        uint64_t v50 = *(uint64_t*)(*(uint64_t*)v14);
        return ((uint64_t (*)())v50)(*(uint64_t*)v12, *(uint64_t*)v11, (uint64_t)(*(uint64_t*)v47 != 0 ? 0xc8 : 0x190), &g_cac620, v49, v49, v50) /* arguments inferred */;
    }
    uint64_t v51 = g_1015d98;
    uint64_t v52 = v1 - 0x70;
    *(uint64_t*)v52 = v51;
    *(uint64_t*)(v1 - 0x1f0) = v10;
    sub_46598c(v32) /* arguments inferred */;
    uint64_t v53 = runtime_convT(&g_cac620, v52, v51) /* arguments inferred */;
    uint64_t v54 = *(uint64_t*)(*(uint64_t*)v14);
    return ((uint64_t (*)())v54)(*(uint64_t*)v12, *(uint64_t*)v11, 0x190, &g_cac620, v53, v54) /* arguments inferred */;
}
