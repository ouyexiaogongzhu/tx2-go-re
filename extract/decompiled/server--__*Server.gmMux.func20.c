struct s_a0b6c0_1 {
    uint8_t pad_0[0x40];
    uint64_t field_40;
    uint64_t field_48;
};
// assumes: go_internal_amd64 at 28 calls with inferred arguments
uint64_t tx2_internal_server___Server__gmMux_func20(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint32_t g_19d7cc0;
    extern uint64_t g_197e348, g_1015e68, g_1015d98;
    uint64_t v9, v53, v54;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    uint64_t v6 = rdx;
    uint64_t v7 = rcx;
    uint128_t v8 = xmm15;
    while (true) {
        v9 = v1 - 0x228;
        if (v9 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v7;
        runtime_morestack(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_a0bccd + 8);
        v5 = *(uint64_t*)(unknown_rsp_a0bccd + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_a0bccd + 0x18);
        v1 = unknown_rsp_a0bccd;
        v2 = unknown_r14_a0bccd;
        v3 = unknown_rbp_a0bccd;
        v6 = unknown_rdx_a0bccd;
        v8 = unknown_xmm15_a0bccd;
    }
    uint64_t v10 = v1 - 8;
    *(uint64_t*)v10 = v3;
    *(uint64_t*)(v1 + 8) = v4;
    uint64_t v11 = v1 - 0x1f0;
    *(uint64_t*)v11 = v4;
    uint64_t v12 = v1 + 0x10;
    *(uint64_t*)v12 = v5;
    uint64_t v13 = *(uint64_t*)(v6 + 0x10);
    uint64_t v14 = v1 - 0x218;
    *(uint64_t*)v14 = *(uint64_t*)(v6 + 8);
    uint32_t *v15 = *(uint32_t **)v7;
    if (*(uint64_t*)(v7 + 8) != 4 || *v15 != 0x54534f50) {
        uint64_t v16 = v1 - 0x70;
        *(uint128_t*)v16 = v8;
        *(uint64_t*)(v1 - 0x2b8) = v10;
        sub_46562b(v4, v5, v7, v1 - 0x88, v13, v15) /* arguments inferred */;
        *(uint64_t*)(v1 - 0x68) = (uint64_t)&g_cdc200;
        *(uint64_t*)(v1 - 0x60) = 0xe;
        uint64_t v17 = runtime_convT(&g_cac620, v16, (uint64_t)&g_cdc200) /* arguments inferred */;
        uint64_t v18 = *(uint64_t*)(*(uint64_t*)v14);
        return ((uint64_t (*)())v18)(*(uint64_t*)v11, *(uint64_t*)v12, 0x195, &g_cac620, v17, v18) /* arguments inferred */;
    }
    uint64_t v19 = v1 + 0x18;
    *(uint64_t*)v19 = v7;
    uint64_t v20 = v1 - 0x210;
    *(uint64_t*)v20 = v13;
    uint64_t v21 = runtime_newobject(&g_c660e0, v5, v7) /* arguments inferred */;
    uint64_t v22 = v1 - 0x1e8;
    *(uint64_t*)v22 = v21;
    struct s_a0b6c0_1 *v23 = (struct s_a0b6c0_1 *)*(uint64_t*)v19;
    uint64_t v24 = v1 - 0x208;
    *(uint64_t*)v24 = v23->field_48;
    uint64_t v25 = v1 - 0x230;
    *(uint64_t*)v25 = v23->field_40;
    uint64_t *v26 = (uint64_t *)runtime_newobject(&g_c970e0) /* arguments inferred */;
    *v26 = *(uint64_t*)v11;
    if (g_19d7cc0 != 0) {
        v26 = (uint64_t *)runtime_gcWriteBarrierDX(v26) /* arguments inferred */;
    } else {
        v26[1] = *(uint64_t*)v12;
    }
    v26[2] = *(uint64_t*)v25;
    if (g_19d7cc0 != 0) {
        v26 = (uint64_t *)runtime_gcWriteBarrierSI(v26) /* arguments inferred */;
    } else {
        v26[3] = *(uint64_t*)v24;
    }
    uint64_t v27 = v1 - 0x1f8;
    *(uint64_t*)v27 = (uint64_t)v26;
    v26[4] = 0x10000;
    uint64_t v29;
    uint64_t v28 = runtime_convI2I(&g_c65060, &g_1013338, &rbx=v29) /* arguments inferred */;
    uint64_t v30 = v1 - 0x200;
    *(uint64_t*)v30 = v28;
    uint64_t v31 = runtime_newobject(&g_caeaa0, /*?*/ v29) /* arguments inferred */;
    *(uint64_t*)v31 = *(uint64_t*)v30;
    if (g_19d7cc0 != 0) {
        v31 = runtime_gcWriteBarrierDX(v31) /* arguments inferred */;
    } else {
        *(uint64_t*)(v31 + 8) = *(uint64_t*)v27;
    }
    uint64_t v32 = encoding_json___Decoder__Decode(v31, &g_c36780, *(uint64_t*)v22) /* arguments inferred */;
    if (v32 != 0) {
        uint64_t v33 = g_1015d98;
        uint64_t v34 = v1 - 0x70;
        *(uint64_t*)v34 = v33;
        *(uint64_t*)(v1 - 0x2b8) = v10;
        sub_46598c(v32) /* arguments inferred */;
        uint64_t v35 = runtime_convT(&g_cac620, v34, v33) /* arguments inferred */;
        uint64_t v36 = *(uint64_t*)(*(uint64_t*)v14);
        return ((uint64_t (*)())v36)(*(uint64_t*)v11, *(uint64_t*)v12, 0x190, &g_cac620, v35, v36) /* arguments inferred */;
    }
    uint32_t v37 = *(uint32_t*)(*(uint64_t*)v22);
    if (v37 == 0) {
        uint64_t v38 = g_1015e68;
        uint64_t v39 = v1 - 0x70;
        *(uint64_t*)v39 = v38;
        *(uint64_t*)(v1 - 0x2b8) = v10;
        sub_46598c(v32) /* arguments inferred */;
        uint64_t v40 = runtime_convT(&g_cac620, v39, v38) /* arguments inferred */;
        uint64_t v41 = *(uint64_t*)(*(uint64_t*)v14);
        return ((uint64_t (*)())v41)(*(uint64_t*)v11, *(uint64_t*)v12, 0x190, &g_cac620, v40, v41) /* arguments inferred */;
    }
    uint64_t v42 = v1 - 0x234;
    *(uint32_t*)v42 = v37;
    uint64_t v43 = 1;
    while (true) {
        *(uint64_t*)v9 = v43;
        uint64_t v44 = v1 - 0x178;
        *(uint128_t*)v44 = unknown_xmm15_a0b8f4;
        uint64_t v45 = v1 - 0x170;
        *(uint128_t*)v45 = unknown_xmm15_a0b8f4;
        uint64_t v46 = v1 - 0x160;
        *(uint128_t*)v46 = unknown_xmm15_a0b8f4;
        uint64_t v47 = v1 - 0x150;
        *(uint128_t*)v47 = unknown_xmm15_a0b8f4;
        uint64_t v48 = v1 - 0x140;
        *(uint128_t*)v48 = unknown_xmm15_a0b8f4;
        uint8_t v50;
        uint64_t v49 = runtime_mapaccess2_fast64(&g_c590c0, g_197e348, v43, &rbx=v50) /* arguments inferred */;
        *(uint64_t*)v44 = *(uint64_t*)v49;
        *(uint128_t*)v45 = *(uint128_t*)(v49 + 8);
        *(uint128_t*)v46 = *(uint128_t*)(v49 + 0x18);
        *(uint128_t*)v47 = *(uint128_t*)(v49 + 0x28);
        *(uint128_t*)v48 = *(uint128_t*)(v49 + 0x38);
        *(uint64_t*)(v1 - 0x1c0) = *(uint64_t*)v44;
        *(uint128_t*)(v1 - 0x1b8) = *(uint128_t*)v45;
        uint64_t v51 = v1 - 0x1a8;
        *(uint128_t*)v51 = *(uint128_t*)v46;
        *(uint128_t*)(v1 - 0x198) = *(uint128_t*)v47;
        uint64_t v52 = v1 - 0x188;
        *(uint128_t*)v52 = *(uint128_t*)v48;
        if (v50 == 0) {
            v53 = 9;
            v54 = (uint64_t)&g_cd5fcc;
            break;
        }
        if ((uint32_t)*(uint64_t*)v52 == *(uint32_t*)v42) {
            v54 = *(uint64_t*)(v1 - 0x1b0);
            v53 = *(uint64_t*)v51;
            break;
        }
        v43 = *(uint64_t*)v9 + 1;
    }
    uint64_t v55 = v1 - 0x1e0;
    *(uint128_t*)v55 = unknown_xmm15_a0ba85;
    uint64_t v56 = v1 - 0x1d0;
    *(uint128_t*)v56 = unknown_xmm15_a0ba85;
    uint64_t v57 = runtime_convTstring(v54, v53, v54) /* arguments inferred */;
    *(uint64_t*)v55 = (uint64_t)&g_c42c20;
    *(uint64_t*)(v1 - 0x1d8) = v57;
    uint64_t v58 = runtime_convT32(*(uint32_t*)(*(uint64_t*)v22)) /* arguments inferred */;
    *(uint64_t*)v56 = (uint64_t)&g_c42e20;
    *(uint64_t*)(v1 - 0x1c8) = v58;
    uint64_t v59 = fmt_Sprintf(&g_d075b9, 0x29, v55, 2, 2) /* arguments inferred */;
    tx2_internal_server___Server__gmNoteWrite(*(uint64_t*)v20, v59) /* arguments inferred */;
    uint32_t *v60 = *(uint32_t **)v22;
    uint64_t v61 = tx2_internal_server___Server__gmSnapSpawnedY(*(uint64_t*)v20, *v60, v60) /* arguments inferred */;
    uint64_t v62 = v1 - 0x2b8;
    *(uint64_t*)v62 = v10;
    uint64_t v63 = sub_46598c(v61) /* arguments inferred */;
    uint64_t v64 = *(uint8_t*)(v1 - 0x130);
    uint64_t v65 = v1 - 0x220;
    *(uint64_t*)v65 = v64;
    *(uint64_t*)v62 = *(uint64_t*)v62;
    sub_46598c(v63) /* arguments inferred */;
    uint64_t v66 = runtime_convT(&g_cac500, v1 - 0xd0, v64) /* arguments inferred */;
    uint64_t v67 = *(uint64_t*)(*(uint64_t*)v14);
    return ((uint64_t (*)())v67)(*(uint64_t*)v11, *(uint64_t*)v12, (uint64_t)(*(uint64_t*)v65 != 0 ? 0xc8 : 0x190), &g_cac500, v66, v66, v67) /* arguments inferred */;
}
