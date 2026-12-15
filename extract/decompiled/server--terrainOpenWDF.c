struct s_b505e0_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_b505e0_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_b505e0_3 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_b505e0_4 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 29 calls with inferred arguments
uint64_t tx2_internal_server_terrainOpenWDF(uint64_t rax) {
    extern uint32_t g_19d77b0, g_19d7cc0;
    extern uint64_t g_197e548, g_197e348, g_197e550;
    uint64_t v6, v26, v31, v32, v33, v61, v72;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint32_t v4 = rax;
    uint128_t v5 = xmm15;
    while (true) {
        v6 = v1 - 0x118;
        if (v6 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint32_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint32_t*)(unknown_rsp_b50c66 + 8);
        v1 = unknown_rsp_b50c66;
        v2 = unknown_r14_b50c66;
        v3 = unknown_rbp_b50c66;
        v5 = unknown_xmm15_b50c66;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v7 = v1 - 0x10;
    *(uint64_t*)v7 = 0;
    uint32_t v8 = v4;
    uint64_t v9 = v1 + 8;
    *(uint32_t*)v9 = v8;
    uint64_t v10 = v1 - 0x169;
    *(uint8_t*)v10 = 0;
    uint64_t v11 = v1 - 0x140;
    *(uint64_t*)v11 = 0;
    uint64_t v12 = v8;
    uint32_t v13 = g_19d77b0;
    bool v14 = v13 == 0;
    g_19d77b0 = v14 ? 1 : v13;
    if (!v14) {
        sync___Mutex__lockSlow(&g_19d77b0) /* arguments inferred */;
        v12 = *(uint32_t*)v9;
        v5 = unknown_xmm15_b50650;
    }
    uint64_t v15 = v1 - 0x110;
    *(uint128_t*)v15 = v5;
    *(uint64_t*)v15 = (uint64_t)tx2_internal_server_terrainOpenWDF_func1 /* 0xb50c80 */;
    *(uint64_t*)(v1 - 0x108) = (uint64_t)&g_19d77b0;
    *(uint64_t*)v7 = v15;
    *(uint8_t*)v10 = 1;
    uint8_t v17;
    uint64_t v16 = runtime_mapaccess2_fast32(&g_c5bd00, g_197e548, v12, &rbx=v17) /* arguments inferred */;
    if (v17 != 0) {
        *(uint64_t*)v11 = *(uint64_t*)v16;
        *(uint8_t*)v10 = 0;
        uint64_t v18 = *(uint64_t*)(*(uint64_t*)v7);
        ((uint64_t (*)())v18)(v18) /* arguments inferred */;
        return *(uint64_t*)v11;
    }
    uint64_t v19 = 1;
    while (true) {
        uint64_t v20 = v1 - 0x158;
        *(uint64_t*)v20 = v19;
        uint64_t v21 = v1 - 0x58;
        *(uint128_t*)v21 = unknown_xmm15_b506a6;
        uint64_t v22 = v1 - 0x50;
        *(uint128_t*)v22 = unknown_xmm15_b506a6;
        uint64_t v23 = v1 - 0x40;
        *(uint128_t*)v23 = unknown_xmm15_b506a6;
        uint64_t v24 = v1 - 0x30;
        *(uint128_t*)v24 = unknown_xmm15_b506a6;
        uint64_t v25 = v1 - 0x20;
        *(uint128_t*)v25 = unknown_xmm15_b506a6;
        uint8_t v27;
        v26 = runtime_mapaccess2_fast64(&g_c590c0, g_197e348, v19, &rbx=v27) /* arguments inferred */;
        *(uint64_t*)v21 = *(uint64_t*)v26;
        *(uint128_t*)v22 = *(uint128_t*)(v26 + 8);
        *(uint128_t*)v23 = *(uint128_t*)(v26 + 0x18);
        *(uint128_t*)v24 = *(uint128_t*)(v26 + 0x28);
        *(uint128_t*)v25 = *(uint128_t*)(v26 + 0x38);
        uint64_t v28 = v1 - 0xa0;
        *(uint64_t*)v28 = *(uint64_t*)v21;
        uint64_t v29 = v1 - 0x98;
        *(uint128_t*)v29 = *(uint128_t*)v22;
        *(uint128_t*)(v1 - 0x88) = *(uint128_t*)v23;
        *(uint128_t*)(v1 - 0x78) = *(uint128_t*)v24;
        uint64_t v30 = v1 - 0x68;
        *(uint128_t*)v30 = *(uint128_t*)v25;
        if (v27 == 0) {
            v31 = *(uint32_t*)v9;
            v32 = 0;
            v33 = 0;
            break;
        }
        v31 = *(uint32_t*)v9;
        if (*(uint32_t*)v9 == (uint32_t)*(uint64_t*)v30 || *(uint32_t*)v9 == (uint32_t)*(uint64_t*)(v1 - 0x60)) {
            v32 = *(uint64_t*)v28;
            v33 = *(uint64_t*)v29;
            break;
        }
        v19 = *(uint64_t*)v20 + 1;
    }
    if (v33 == 0) {
        struct s_b505e0_1 *v34 = (struct s_b505e0_1 *)runtime_mapassign_fast32(&g_c5c420, g_197e550, v31) /* arguments inferred */;
        v34->field_8 = 0x3c;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrier(&g_d19875) /* arguments inferred */;
        } else {
            v34->field_0 = (uint64_t)&g_d19875;
        }
        *(uint64_t*)v11 = 0;
        *(uint8_t*)v10 = 0;
        uint64_t v35 = *(uint64_t*)(*(uint64_t*)v7);
        ((uint64_t (*)())v35)(v35) /* arguments inferred */;
        return *(uint64_t*)v11;
    }
    uint64_t v36 = v1 - 0x168;
    *(uint64_t*)v36 = v33;
    uint64_t v37 = v1 - 0x138;
    *(uint64_t*)v37 = v32;
    uint64_t v39;
    uint64_t v38 = tx2_internal_server_terrainResDir(v26, &rbx=v39) /* arguments inferred */;
    if (v39 == 0) {
        struct s_b505e0_2 *v40 = (struct s_b505e0_2 *)runtime_mapassign_fast32(&g_c5c420, g_197e550, *(uint32_t*)v9) /* arguments inferred */;
        v40->field_8 = 0x54;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrier(&g_d2e720) /* arguments inferred */;
        } else {
            v40->field_0 = (uint64_t)&g_d2e720;
        }
        *(uint64_t*)v11 = 0;
        *(uint8_t*)v10 = 0;
        uint64_t v41 = *(uint64_t*)(*(uint64_t*)v7);
        ((uint64_t (*)())v41)(v41) /* arguments inferred */;
        return *(uint64_t*)v11;
    }
    uint64_t v42 = v1 - 0xe0;
    *(uint128_t*)v42 = unknown_xmm15_b50883;
    uint64_t v43 = v1 - 0xd0;
    *(uint128_t*)v43 = unknown_xmm15_b50883;
    uint64_t v44 = v1 - 0xc0;
    *(uint128_t*)v44 = unknown_xmm15_b50883;
    uint64_t v45 = v1 - 0xb0;
    *(uint128_t*)v45 = unknown_xmm15_b50883;
    *(uint64_t*)v42 = v38;
    *(uint64_t*)(v1 - 0xd8) = v39;
    *(uint64_t*)v43 = (uint64_t)&g_cd5b70;
    *(uint64_t*)(v1 - 0xc8) = 9;
    *(uint64_t*)v44 = (uint64_t)&g_cd0884;
    *(uint64_t*)(v1 - 0xb8) = 2;
    uint64_t v47;
    uint64_t v46 = runtime_concatstring2(0, *(uint64_t*)v37, *(uint64_t*)v36, &g_cd115e, 4, &rbx=v47) /* arguments inferred */;
    *(uint64_t*)v45 = v46;
    *(uint64_t*)(v1 - 0xa8) = v47;
    uint64_t v50;
    uint64_t v49;
    uint64_t v48 = path_filepath_Join(v42, 4, 4, &rbx=v50, &rcx=v49) /* arguments inferred */;
    uint64_t v51 = v1 - 0x128;
    *(uint64_t*)v51 = v48;
    uint64_t v52 = v1 - 0x160;
    *(uint64_t*)v52 = v50;
    uint64_t v55;
    uint64_t v54;
    uint64_t v53 = tx2_internal_server_openTerrainWDF(v48, /*?*/ v50, /*?*/ v49, &rbx=v55, &rcx=v54) /* arguments inferred */;
    if (v55 != 0) {
        uint64_t v56 = v1 - 0x150;
        *(uint64_t*)v56 = v55;
        uint64_t v57 = v1 - 0x120;
        *(uint64_t*)v57 = v54;
        uint64_t v58 = v1 - 0x100;
        *(uint128_t*)v58 = unknown_xmm15_b509b9;
        uint64_t v59 = v1 - 0xf0;
        *(uint128_t*)v59 = unknown_xmm15_b509b9;
        uint64_t v60 = runtime_convTstring(*(uint64_t*)v51, *(uint64_t*)v52) /* arguments inferred */;
        *(uint64_t*)v58 = (uint64_t)&g_c42c20;
        *(uint64_t*)(v1 - 0xf8) = v60;
        v61 = *(uint64_t*)v56;
        if (v61 != 0) v61 = *(uint64_t*)(v61 + 8);
        *(uint64_t*)v59 = v61;
        *(uint64_t*)(v1 - 0xe8) = *(uint64_t*)v57;
        uint64_t v63;
        uint64_t v64;
        uint64_t v62 = fmt_Sprintf(&g_cdfe4f, 0x11, v58, 2, 2, &rbx=v63, &rdi=v64) /* arguments inferred */;
        *(uint64_t*)v6 = v62;
        uint64_t v65 = v1 - 0x148;
        *(uint64_t*)v65 = v63;
        struct s_b505e0_3 *v66 = (struct s_b505e0_3 *)runtime_mapassign_fast32(&g_c5c420, g_197e550, *(uint32_t*)v9, /*?*/ v64) /* arguments inferred */;
        v66->field_8 = *(uint64_t*)v65;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrier(*(uint64_t*)v6) /* arguments inferred */;
        } else {
            v66->field_0 = *(uint64_t*)v6;
        }
        *(uint64_t*)v11 = 0;
        *(uint8_t*)v10 = 0;
        uint64_t v67 = *(uint64_t*)(*(uint64_t*)v7);
        ((uint64_t (*)())v67)(v67) /* arguments inferred */;
        return *(uint64_t*)v11;
    }
    uint64_t v68 = v1 - 0x130;
    *(uint64_t*)v68 = v53;
    uint64_t v69 = runtime_mapassign_fast32(&g_c5bd00, g_197e548, *(uint32_t*)v9) /* arguments inferred */;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierCX(v69) /* arguments inferred */;
    } else {
        *(uint64_t*)v69 = *(uint64_t*)v68;
    }
    uint64_t v70 = path_filepath_Base(*(uint64_t*)v51, *(uint64_t*)v52) /* arguments inferred */;
    uint64_t *v71 = *(uint64_t **)(*(uint64_t*)v68 + 0x18);
    v72 = (v71 == 0) ? 0 : *v71;
    uint64_t v73 = v1 - 0x148;
    *(uint64_t*)v73 = v72;
    uint64_t v74 = v1 - 0x100;
    *(uint128_t*)v74 = unknown_xmm15_b50b28;
    uint64_t v75 = v1 - 0xf0;
    *(uint128_t*)v75 = unknown_xmm15_b50b28;
    uint64_t v76 = runtime_convTstring(v70) /* arguments inferred */;
    *(uint64_t*)v74 = (uint64_t)&g_c42c20;
    *(uint64_t*)(v1 - 0xf8) = v76;
    uint64_t v77 = runtime_convT64(*(uint64_t*)v73) /* arguments inferred */;
    *(uint64_t*)v75 = (uint64_t)&g_c42360;
    *(uint64_t*)(v1 - 0xe8) = v77;
    uint64_t v79;
    uint64_t v80;
    uint64_t v78 = fmt_Sprintf(&g_ce5b09, 0x14, v74, 2, 2, &rbx=v79, &rdi=v80) /* arguments inferred */;
    *(uint64_t*)v6 = v78;
    *(uint64_t*)v73 = v79;
    struct s_b505e0_4 *v81 = (struct s_b505e0_4 *)runtime_mapassign_fast32(&g_c5c420, g_197e550, *(uint32_t*)v9, /*?*/ v80) /* arguments inferred */;
    v81->field_8 = *(uint64_t*)v73;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrier(*(uint64_t*)v6) /* arguments inferred */;
    } else {
        v81->field_0 = *(uint64_t*)v6;
    }
    *(uint64_t*)v11 = *(uint64_t*)v68;
    *(uint8_t*)v10 = 0;
    uint64_t v82 = *(uint64_t*)(*(uint64_t*)v7);
    ((uint64_t (*)())v82)(v82) /* arguments inferred */;
    return *(uint64_t*)v11;
}
