struct s_a0ed80_1 {
    uint8_t pad_0[0x40];
    uint64_t field_40;
    uint64_t field_48;
};
struct s_a0ed80_2 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
};
struct s_a0ed80_3 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
};
// assumes: go_internal_amd64 at 34 calls with inferred arguments
uint64_t tx2_internal_server___Server__gmMux_func9(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint32_t g_19d7cc0;
    extern uint64_t g_1015ed0, g_1015d98;
    uint64_t v43, v44, v48, v49, v53, v54;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    uint64_t v6 = rdx;
    uint64_t v7 = rcx;
    uint128_t v8 = xmm15;
    while (v1 - 0x1c0 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v7;
        runtime_morestack(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_a0f420 + 8);
        v5 = *(uint64_t*)(unknown_rsp_a0f420 + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_a0f420 + 0x18);
        v1 = unknown_rsp_a0f420;
        v2 = unknown_r14_a0f420;
        v3 = unknown_rbp_a0f420;
        v6 = unknown_rdx_a0f420;
        v8 = unknown_xmm15_a0f420;
    }
    uint64_t v9 = v1 - 0x240;
    uint64_t v10 = v1 - 8;
    *(uint64_t*)v10 = v3;
    *(uint64_t*)(v1 + 8) = v4;
    uint64_t v11 = v1 + 0x10;
    *(uint64_t*)v11 = v5;
    uint64_t v12 = v1 - 0x138;
    *(uint64_t*)v12 = v4;
    uint64_t v13 = *(uint64_t*)(v6 + 0x10);
    uint64_t v14 = v1 - 0x160;
    *(uint64_t*)v14 = *(uint64_t*)(v6 + 8);
    uint32_t *v15 = *(uint32_t **)v7;
    if (*(uint64_t*)(v7 + 8) != 4 || *v15 != 0x54534f50) {
        uint64_t v16 = v1 - 0x70;
        *(uint128_t*)v16 = v8;
        *(uint64_t*)(v1 - 0x250) = v10;
        sub_46562b(v4, v5, v7, v1 - 0x88, v13, v15) /* arguments inferred */;
        *(uint64_t*)(v1 - 0x68) = (uint64_t)&g_cdc200;
        *(uint64_t*)(v1 - 0x60) = 0xe;
        uint64_t v17 = runtime_convT(&g_cac620, v16, (uint64_t)&g_cdc200) /* arguments inferred */;
        uint64_t v18 = *(uint64_t*)(*(uint64_t*)v14);
        return ((uint64_t (*)())v18)(*(uint64_t*)v12, *(uint64_t*)v11, 0x195, &g_cac620, v17, v18) /* arguments inferred */;
    }
    uint64_t v19 = v1 + 0x18;
    *(uint64_t*)v19 = v7;
    uint64_t v20 = v1 - 0x158;
    *(uint64_t*)v20 = v13;
    uint64_t v21 = runtime_newobject(&g_c9d240, v5, v7) /* arguments inferred */;
    uint64_t v22 = v1 - 0x130;
    *(uint64_t*)v22 = v21;
    struct s_a0ed80_1 *v23 = (struct s_a0ed80_1 *)*(uint64_t*)v19;
    uint64_t v24 = v1 - 0x150;
    *(uint64_t*)v24 = v23->field_48;
    uint64_t v25 = v1 - 0x188;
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
    uint64_t v27 = v1 - 0x140;
    *(uint64_t*)v27 = (uint64_t)v26;
    v26[4] = 0x10000;
    uint64_t v29;
    uint64_t v28 = runtime_convI2I(&g_c65060, &g_1013338, &rbx=v29) /* arguments inferred */;
    uint64_t v30 = v1 - 0x148;
    *(uint64_t*)v30 = v28;
    uint64_t v31 = runtime_newobject(&g_caeaa0, /*?*/ v29) /* arguments inferred */;
    *(uint64_t*)v31 = *(uint64_t*)v30;
    if (g_19d7cc0 != 0) {
        v31 = runtime_gcWriteBarrierDX(v31) /* arguments inferred */;
    } else {
        *(uint64_t*)(v31 + 8) = *(uint64_t*)v27;
    }
    uint64_t v32 = encoding_json___Decoder__Decode(v31, &g_c365c0, *(uint64_t*)v22) /* arguments inferred */;
    if (v32 != 0) {
        uint64_t v33 = g_1015d98;
        uint64_t v34 = v1 - 0x70;
        *(uint64_t*)v34 = v33;
        *(uint64_t*)(v1 - 0x250) = v10;
        sub_46598c(v32) /* arguments inferred */;
        uint64_t v35 = runtime_convT(&g_cac620, v34, v33) /* arguments inferred */;
        uint64_t v36 = *(uint64_t*)(*(uint64_t*)v14);
        return ((uint64_t (*)())v36)(*(uint64_t*)v12, *(uint64_t*)v11, 0x190, &g_cac620, v35, v36) /* arguments inferred */;
    }
    struct s_a0ed80_2 *v37 = (struct s_a0ed80_2 *)*(uint64_t*)v22;
    if (v37->field_10 == 0) {
        uint64_t v38 = g_1015ed0;
        uint64_t v39 = v1 - 0x70;
        *(uint64_t*)v39 = v38;
        *(uint64_t*)(v1 - 0x250) = v10;
        sub_46598c(v32) /* arguments inferred */;
        uint64_t v40 = runtime_convT(&g_cac620, v39, v38) /* arguments inferred */;
        uint64_t v41 = *(uint64_t*)(*(uint64_t*)v14);
        return ((uint64_t (*)())v41)(*(uint64_t*)v12, *(uint64_t*)v11, 0x190, &g_cac620, v40, v41) /* arguments inferred */;
    }
    uint64_t *v42 = v37->field_18;
    if (v42 != 0) {
        v43 = strconv_FormatInt(*v42, 0xa, v37, &rbx=v44) /* arguments inferred */;
        v37 = (struct s_a0ed80_2 *)*(uint64_t*)v22;
    } else {
        v43 = (uint64_t)&g_cd2dbf;
        v44 = 6;
    }
    uint64_t v45 = v1 - 0x168;
    *(uint64_t*)v45 = v43;
    uint64_t v46 = v1 - 0x190;
    *(uint64_t*)v46 = v44;
    uint64_t *v47 = v37->field_20;
    if (v47 != 0) {
        v48 = strconv_FormatInt(*v47, 0xa, v37, &rbx=v49) /* arguments inferred */;
        v37 = (struct s_a0ed80_2 *)*(uint64_t*)v22;
        v43 = *(uint64_t*)v45;
    } else {
        v49 = 6;
        v48 = (uint64_t)&g_cd2dbf;
    }
    uint64_t v50 = v1 - 0x198;
    *(uint64_t*)v50 = v49;
    uint64_t v51 = v1 - 0x170;
    *(uint64_t*)v51 = v48;
    uint64_t *v52 = v37->field_28;
    if (v52 != 0) {
        v43 = strconv_FormatInt(*v52, 0xa, v37, &rbx=v53) /* arguments inferred */;
        v37 = (struct s_a0ed80_2 *)*(uint64_t*)v22;
        v54 = v43;
    } else {
        v54 = (uint64_t)&g_cd2dbf;
        v53 = 6;
    }
    uint64_t v55 = v1 - 0x178;
    *(uint64_t*)v55 = v54;
    uint64_t v56 = v1 - 0x1a0;
    *(uint64_t*)v56 = v53;
    uint64_t v57 = v1 - 0x128;
    uint64_t v58 = v1 - 0x250;
    *(uint64_t*)v58 = v10;
    sub_465630(v43) /* arguments inferred */;
    uint64_t v59 = *(uint64_t*)v58;
    uint64_t v60 = runtime_convTstring(v37->field_0, v37->field_8, v37) /* arguments inferred */;
    *(uint64_t*)v57 = (uint64_t)&g_c42c20;
    *(uint64_t*)(v1 - 0x120) = v60;
    uint64_t v61 = runtime_convT64(*(uint64_t*)(*(uint64_t*)(*(uint64_t*)v22 + 0x10))) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x118) = (uint64_t)&g_c42360;
    *(uint64_t*)(v1 - 0x110) = v61;
    uint64_t v62 = runtime_convTstring(*(uint64_t*)v45, *(uint64_t*)v46, (uint64_t)&g_c42360) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x108) = (uint64_t)&g_c42c20;
    *(uint64_t*)(v1 - 0x100) = v62;
    uint64_t v63 = runtime_convTstring(*(uint64_t*)v51, *(uint64_t*)v50, (uint64_t)&g_c42c20) /* arguments inferred */;
    *(uint64_t*)(v1 - 0xf8) = (uint64_t)&g_c42c20;
    *(uint64_t*)(v1 - 0xf0) = v63;
    uint64_t v64 = runtime_convTstring(*(uint64_t*)v55, *(uint64_t*)v56, (uint64_t)&g_c42c20) /* arguments inferred */;
    *(uint64_t*)(v1 - 0xe8) = (uint64_t)&g_c42c20;
    *(uint64_t*)(v1 - 0xe0) = v64;
    uint64_t v65 = fmt_Sprintf(&g_d2101b, 0x46, v57, 5, 5) /* arguments inferred */;
    tx2_internal_server___Server__gmNoteWrite(*(uint64_t*)v20, v65) /* arguments inferred */;
    struct s_a0ed80_3 *v66 = (struct s_a0ed80_3 *)*(uint64_t*)v22;
    uint64_t v67 = v66->field_28;
    uint64_t v68 = tx2_internal_server___Server__gmSetSkillState(*(uint64_t*)v20, v66->field_0, v66->field_8, *(uint64_t*)(v66->field_10), v66->field_18, v66->field_20, v67) /* arguments inferred */;
    uint64_t v69 = v1 - 0xd8;
    *(uint64_t*)v69 = *(uint64_t*)v9;
    *(uint64_t*)v58 = v59;
    uint64_t v70 = sub_46598c(v68) /* arguments inferred */;
    uint64_t v71 = *(uint8_t*)v69;
    uint64_t v72 = v1 - 0x180;
    *(uint64_t*)v72 = v71;
    uint64_t v73 = v1 - 0x70;
    *(uint64_t*)v73 = *(uint64_t*)v69;
    *(uint64_t*)v58 = *(uint64_t*)v58;
    sub_46598c(v70) /* arguments inferred */;
    uint64_t v74 = runtime_convT(&g_cac620, v73, v71) /* arguments inferred */;
    uint64_t v75 = *(uint64_t*)(*(uint64_t*)v14);
    return ((uint64_t (*)())v75)(*(uint64_t*)v12, *(uint64_t*)v11, (uint64_t)(*(uint64_t*)v72 != 0 ? 0xc8 : 0x190), &g_cac620, v74, v74, v75) /* arguments inferred */;
}
