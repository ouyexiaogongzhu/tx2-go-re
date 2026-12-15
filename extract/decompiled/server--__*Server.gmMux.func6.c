struct s_a0faa0_1 {
    uint8_t pad_0[0x40];
    uint64_t field_40;
    uint64_t field_48;
};
struct s_a0faa0_2 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
};
struct s_a0faa0_3 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
};
// assumes: go_internal_amd64 at 29 calls with inferred arguments
uint64_t tx2_internal_server___Server__gmMux_func6(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint32_t g_19d7cc0;
    extern uint64_t g_1015d98;
    uint64_t v39, v40, v44, v45, v49, v50;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    uint64_t v6 = rdx;
    uint64_t v7 = rcx;
    uint128_t v8 = xmm15;
    while (v1 - 0x1a8 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v7;
        runtime_morestack(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_a10076 + 8);
        v5 = *(uint64_t*)(unknown_rsp_a10076 + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_a10076 + 0x18);
        v1 = unknown_rsp_a10076;
        v2 = unknown_r14_a10076;
        v3 = unknown_rbp_a10076;
        v6 = unknown_rdx_a10076;
        v8 = unknown_xmm15_a10076;
    }
    uint64_t v9 = v1 - 0x228;
    uint64_t v10 = v1 - 8;
    *(uint64_t*)v10 = v3;
    *(uint64_t*)(v1 + 8) = v4;
    uint64_t v11 = v1 + 0x10;
    *(uint64_t*)v11 = v5;
    uint64_t v12 = v1 - 0x128;
    *(uint64_t*)v12 = v4;
    uint64_t v13 = *(uint64_t*)(v6 + 0x10);
    uint64_t v14 = v1 - 0x150;
    *(uint64_t*)v14 = *(uint64_t*)(v6 + 8);
    uint32_t *v15 = *(uint32_t **)v7;
    if (*(uint64_t*)(v7 + 8) != 4 || *v15 != 0x54534f50) {
        uint64_t v16 = v1 - 0x70;
        *(uint128_t*)v16 = v8;
        *(uint64_t*)(v1 - 0x238) = v10;
        sub_46562b(v4, v5, v7, v1 - 0x88, v13, v15) /* arguments inferred */;
        *(uint64_t*)(v1 - 0x68) = (uint64_t)&g_cdc200;
        *(uint64_t*)(v1 - 0x60) = 0xe;
        uint64_t v17 = runtime_convT(&g_cac620, v16, (uint64_t)&g_cdc200) /* arguments inferred */;
        uint64_t v18 = *(uint64_t*)(*(uint64_t*)v14);
        return ((uint64_t (*)())v18)(*(uint64_t*)v12, *(uint64_t*)v11, 0x195, &g_cac620, v17, v18) /* arguments inferred */;
    }
    uint64_t v19 = v1 + 0x18;
    *(uint64_t*)v19 = v7;
    uint64_t v20 = v1 - 0x148;
    *(uint64_t*)v20 = v13;
    uint64_t v21 = runtime_newobject(&g_c93220, v5, v7) /* arguments inferred */;
    uint64_t v22 = v1 - 0x120;
    *(uint64_t*)v22 = v21;
    struct s_a0faa0_1 *v23 = (struct s_a0faa0_1 *)*(uint64_t*)v19;
    uint64_t v24 = v1 - 0x140;
    *(uint64_t*)v24 = v23->field_48;
    uint64_t v25 = v1 - 0x178;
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
    uint64_t v27 = v1 - 0x130;
    *(uint64_t*)v27 = (uint64_t)v26;
    v26[4] = 0x10000;
    uint64_t v29;
    uint64_t v28 = runtime_convI2I(&g_c65060, &g_1013338, &rbx=v29) /* arguments inferred */;
    uint64_t v30 = v1 - 0x138;
    *(uint64_t*)v30 = v28;
    uint64_t v31 = runtime_newobject(&g_caeaa0, /*?*/ v29) /* arguments inferred */;
    *(uint64_t*)v31 = *(uint64_t*)v30;
    if (g_19d7cc0 != 0) {
        v31 = runtime_gcWriteBarrierDX(v31) /* arguments inferred */;
    } else {
        *(uint64_t*)(v31 + 8) = *(uint64_t*)v27;
    }
    uint64_t v32 = encoding_json___Decoder__Decode(v31, &g_c36580, *(uint64_t*)v22) /* arguments inferred */;
    if (v32 != 0) {
        uint64_t v33 = g_1015d98;
        uint64_t v34 = v1 - 0x70;
        *(uint64_t*)v34 = v33;
        *(uint64_t*)(v1 - 0x238) = v10;
        sub_46598c(v32) /* arguments inferred */;
        uint64_t v35 = runtime_convT(&g_cac620, v34, v33) /* arguments inferred */;
        uint64_t v36 = *(uint64_t*)(*(uint64_t*)v14);
        return ((uint64_t (*)())v36)(*(uint64_t*)v12, *(uint64_t*)v11, 0x190, &g_cac620, v35, v36) /* arguments inferred */;
    }
    struct s_a0faa0_2 *v37 = (struct s_a0faa0_2 *)*(uint64_t*)v22;
    uint64_t *v38 = v37->field_10;
    if (v38 != 0) {
        v39 = strconv_FormatInt(*v38, 0xa, v37, &rbx=v40) /* arguments inferred */;
        v37 = (struct s_a0faa0_2 *)*(uint64_t*)v22;
    } else {
        v39 = (uint64_t)&g_cd2dbf;
        v40 = 6;
    }
    uint64_t v41 = v1 - 0x158;
    *(uint64_t*)v41 = v39;
    uint64_t v42 = v1 - 0x180;
    *(uint64_t*)v42 = v40;
    uint64_t *v43 = v37->field_18;
    if (v43 != 0) {
        v44 = strconv_FormatInt(*v43, 0xa, v37, &rbx=v45) /* arguments inferred */;
        v37 = (struct s_a0faa0_2 *)*(uint64_t*)v22;
    } else {
        v45 = 6;
        v44 = (uint64_t)&g_cd2dbf;
    }
    uint64_t v46 = v1 - 0x188;
    *(uint64_t*)v46 = v45;
    uint64_t v47 = v1 - 0x160;
    *(uint64_t*)v47 = v44;
    uint64_t *v48 = v37->field_20;
    if (v48 != 0) {
        v49 = strconv_FormatInt(*v48, 0xa, v37, v48, v44, &rbx=v50) /* arguments inferred */;
        v37 = (struct s_a0faa0_2 *)*(uint64_t*)v22;
    } else {
        v49 = (uint64_t)&g_cd2dbf;
        v50 = 6;
    }
    uint64_t v51 = v1 - 0x190;
    *(uint64_t*)v51 = v50;
    uint64_t v52 = v1 - 0x168;
    *(uint64_t*)v52 = v49;
    uint64_t v53 = v1 - 0x118;
    *(uint128_t*)v53 = unknown_xmm15_a0fce0;
    uint64_t v54 = v1 - 0x108;
    *(uint128_t*)v54 = unknown_xmm15_a0fce0;
    uint64_t v55 = v1 - 0xf8;
    *(uint128_t*)v55 = unknown_xmm15_a0fce0;
    uint64_t v56 = v1 - 0xe8;
    *(uint128_t*)v56 = unknown_xmm15_a0fce0;
    uint64_t v57 = runtime_convTstring(v37->field_0, v37->field_8, v37) /* arguments inferred */;
    *(uint64_t*)v53 = (uint64_t)&g_c42c20;
    *(uint64_t*)(v1 - 0x110) = v57;
    uint64_t v58 = runtime_convTstring(*(uint64_t*)v41, *(uint64_t*)v42, (uint64_t)&g_c42c20) /* arguments inferred */;
    *(uint64_t*)v54 = (uint64_t)&g_c42c20;
    *(uint64_t*)(v1 - 0x100) = v58;
    uint64_t v59 = runtime_convTstring(*(uint64_t*)v47, *(uint64_t*)v46, (uint64_t)&g_c42c20) /* arguments inferred */;
    *(uint64_t*)v55 = (uint64_t)&g_c42c20;
    *(uint64_t*)(v1 - 0xf0) = v59;
    uint64_t v60 = runtime_convTstring(*(uint64_t*)v52, *(uint64_t*)v51, (uint64_t)&g_c42c20) /* arguments inferred */;
    *(uint64_t*)v56 = (uint64_t)&g_c42c20;
    *(uint64_t*)(v1 - 0xe0) = v60;
    uint64_t v61 = fmt_Sprintf(&g_d171d3, 0x39, v53, 4, 4) /* arguments inferred */;
    tx2_internal_server___Server__gmNoteWrite(*(uint64_t*)v20, v61) /* arguments inferred */;
    struct s_a0faa0_3 *v62 = (struct s_a0faa0_3 *)*(uint64_t*)v22;
    uint64_t v63 = tx2_internal_server___Server__gmSetCharacter(*(uint64_t*)v20, v62->field_0, v62->field_8, v62->field_10, v62->field_18, v62->field_20) /* arguments inferred */;
    uint64_t v64 = v1 - 0xd8;
    *(uint64_t*)v64 = *(uint64_t*)v9;
    uint64_t v65 = v1 - 0x238;
    *(uint64_t*)v65 = v10;
    uint64_t v66 = sub_46598c(v63) /* arguments inferred */;
    uint64_t v67 = *(uint8_t*)v64;
    uint64_t v68 = v1 - 0x170;
    *(uint64_t*)v68 = v67;
    uint64_t v69 = v1 - 0x70;
    *(uint64_t*)v69 = *(uint64_t*)v64;
    *(uint64_t*)v65 = *(uint64_t*)v65;
    sub_46598c(v66) /* arguments inferred */;
    uint64_t v70 = runtime_convT(&g_cac620, v69, v67) /* arguments inferred */;
    uint64_t v71 = *(uint64_t*)(*(uint64_t*)v14);
    return ((uint64_t (*)())v71)(*(uint64_t*)v12, *(uint64_t*)v11, (uint64_t)(*(uint64_t*)v68 != 0 ? 0xc8 : 0x190), &g_cac620, v70, v70, v71) /* arguments inferred */;
}
