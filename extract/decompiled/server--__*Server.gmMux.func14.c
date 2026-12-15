struct s_a0d4a0_1 {
    uint8_t pad_0[0x40];
    uint64_t field_40;
    uint64_t field_48;
};
struct s_a0d4a0_2 {
    uint8_t pad_0[0x50];
    uint8_t field_50;
    uint8_t pad_51[7];
    uint64_t field_58;
    uint64_t field_60;
};
struct s_a0d4a0_3 {
    uint8_t pad_0[0x30];
    uint64_t field_30;
    uint64_t field_38;
};
struct s_a0d4a0_4 {
    uint8_t pad_0[0x40];
    uint8_t field_40;
    uint8_t pad_41[7];
    uint64_t field_48;
};
struct s_a0d4a0_5 {
    uint32_t field_0;
    uint8_t pad_4[4];
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint8_t field_40;
    uint8_t pad_41[7];
    uint64_t field_48;
};
struct s_a0d4a0_6 {
    uint8_t pad_0[0x50];
    uint8_t field_50;
    uint8_t pad_51[7];
    uint64_t field_58;
    uint64_t field_60;
};
// assumes: go_internal_amd64 at 49 calls with inferred arguments
uint64_t tx2_internal_server___Server__gmMux_func14(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint32_t g_19d7cc0;
    extern uint64_t g_19818a8, g_100f488, g_100f1e0, g_1015d98;
    uint64_t v60, v61;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    uint64_t v6 = rdx;
    uint64_t v7 = rcx;
    uint128_t v8 = xmm15;
    uint64_t v9 = mxcsr;
    while (v1 - 0x310 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v7;
        runtime_morestack(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_a0de56 + 8);
        v5 = *(uint64_t*)(unknown_rsp_a0de56 + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_a0de56 + 0x18);
        v1 = unknown_rsp_a0de56;
        v2 = unknown_r14_a0de56;
        v3 = unknown_rbp_a0de56;
        v6 = unknown_rdx_a0de56;
        v8 = unknown_xmm15_a0de56;
        v9 = unknown_mxcsr_a0de56;
    }
    uint64_t v10 = v1 - 0x390;
    uint64_t v11 = v1 - 8;
    *(uint64_t*)v11 = v3;
    *(uint64_t*)(v1 + 8) = v4;
    uint64_t v12 = v1 + 0x10;
    *(uint64_t*)v12 = v5;
    uint64_t v13 = v1 - 0x268;
    *(uint64_t*)v13 = v4;
    uint64_t v14 = *(uint64_t*)(v6 + 0x10);
    uint64_t v15 = v1 - 0x298;
    *(uint64_t*)v15 = *(uint64_t*)(v6 + 8);
    uint32_t *v16 = *(uint32_t **)v7;
    if (*(uint64_t*)(v7 + 8) != 4 || *v16 != 0x54534f50) {
        uint64_t v17 = v1 - 0x110;
        *(uint128_t*)v17 = v8;
        *(uint64_t*)(v1 - 0x3a0) = v11;
        sub_46562b(v4, v5, v7, v1 - 0x128, v14, v16) /* arguments inferred */;
        *(uint64_t*)(v1 - 0x108) = (uint64_t)&g_cdc200;
        *(uint64_t*)(v1 - 0x100) = 0xe;
        uint64_t v18 = runtime_convT(&g_cac620, v17, (uint64_t)&g_cdc200) /* arguments inferred */;
        uint64_t v19 = *(uint64_t*)(*(uint64_t*)v15);
        return ((uint64_t (*)())v19)(*(uint64_t*)v13, *(uint64_t*)v12, 0x195, &g_cac620, v18, v19) /* arguments inferred */;
    }
    uint64_t v20 = v1 + 0x18;
    *(uint64_t*)v20 = v7;
    uint64_t v21 = v1 - 0x290;
    *(uint64_t*)v21 = v14;
    uint64_t v22 = runtime_newobject(&g_cb4880, v5, v7) /* arguments inferred */;
    uint64_t v23 = v1 - 0x260;
    *(uint64_t*)v23 = v22;
    struct s_a0d4a0_1 *v24 = (struct s_a0d4a0_1 *)*(uint64_t*)v20;
    uint64_t v25 = v1 - 0x288;
    *(uint64_t*)v25 = v24->field_48;
    uint64_t v26 = v1 - 0x2c0;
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
    uint64_t v28 = v1 - 0x270;
    *(uint64_t*)v28 = (uint64_t)v27;
    v27[4] = 0x10000;
    uint64_t v30;
    uint64_t v29 = runtime_convI2I(&g_c65060, &g_1013338, &rbx=v30) /* arguments inferred */;
    uint64_t v31 = v1 - 0x278;
    *(uint64_t*)v31 = v29;
    uint64_t v32 = runtime_newobject(&g_caeaa0, /*?*/ v30) /* arguments inferred */;
    *(uint64_t*)v32 = *(uint64_t*)v31;
    if (g_19d7cc0 != 0) {
        v32 = runtime_gcWriteBarrierDX(v32) /* arguments inferred */;
    } else {
        *(uint64_t*)(v32 + 8) = *(uint64_t*)v28;
    }
    uint64_t v33 = encoding_json___Decoder__Decode(v32, &g_c36800, *(uint64_t*)v23) /* arguments inferred */;
    if (v33 != 0) {
        uint64_t v34 = g_1015d98;
        uint64_t v35 = v1 - 0x110;
        *(uint64_t*)v35 = v34;
        *(uint64_t*)(v1 - 0x3a0) = v11;
        sub_46598c(v33) /* arguments inferred */;
        uint64_t v36 = runtime_convT(&g_cac620, v35, v34) /* arguments inferred */;
        uint64_t v37 = *(uint64_t*)(*(uint64_t*)v15);
        return ((uint64_t (*)())v37)(*(uint64_t*)v13, *(uint64_t*)v12, 0x190, &g_cac620, v36, v37) /* arguments inferred */;
    }
    struct s_a0d4a0_2 *v38 = (struct s_a0d4a0_2 *)*(uint64_t*)v23;
    uint64_t v39;
    tx2_internal_server_restWindowCheck(v38->field_50, v38->field_58, v38->field_60, &rcx=v39) /* arguments inferred */;
    if (v39 != 0) {
        uint64_t v40 = ((uint64_t (*)())*(uint64_t*)(v39 + 0x18))(/* unknown arguments */);
        uint64_t v41 = v1 - 0x110;
        *(uint128_t*)v41 = unknown_xmm15_a0dd24;
        *(uint64_t*)(v1 - 0x3a0) = v11;
        uint64_t v43;
        uint64_t v42 = sub_46562b(v40, &rbx=v43) /* arguments inferred */;
        *(uint64_t*)(v1 - 0x108) = v42;
        *(uint64_t*)(v1 - 0x100) = v43;
        uint64_t v44 = runtime_convT(&g_cac620, v41) /* arguments inferred */;
        uint64_t v45 = *(uint64_t*)(*(uint64_t*)v15);
        return ((uint64_t (*)())v45)(*(uint64_t*)v13, *(uint64_t*)v12, 0x190, &g_cac620, v44, v45) /* arguments inferred */;
    }
    uint64_t v46 = v1 - 0x258;
    *(uint128_t*)v46 = unknown_xmm15_a0d702;
    uint64_t v47 = runtime_convT64(g_19818a8) /* arguments inferred */;
    *(uint64_t*)v46 = (uint64_t)&g_c415a0;
    uint64_t v48 = v1 - 0x250;
    *(uint64_t*)v48 = v47;
    uint64_t v50;
    uint64_t v49 = fmt_Sprintf(&g_ceded1, 0x17, v46, 1, 1, &rbx=v50) /* arguments inferred */;
    uint64_t *v51 = *(uint64_t **)v23;
    uint64_t *v52 = v51 + 2 /* 0x10 bytes */;
    if (*v52 != 0) {
        *(uint128_t*)v46 = unknown_xmm15_a0d760;
        uint64_t v53 = runtime_convT64(*(uint64_t*)(*v52)) /* arguments inferred */;
        *(uint64_t*)v46 = (uint64_t)&g_c415a0;
        *(uint64_t*)v48 = v53;
        v49 = fmt_Sprintf(&g_cde243, 0x10, v46, 1, 1, &rbx=v50) /* arguments inferred */;
        v51 = *(uint64_t **)v23;
    }
    uint64_t v54 = v1 - 0x2c8;
    *(uint64_t*)v54 = v50;
    uint64_t v55 = v1 - 0x2a0;
    *(uint64_t*)v55 = v49;
    uint64_t *v56 = v51 + 4 /* 0x20 bytes */;
    if (*v56 != 0) {
        *(uint128_t*)v46 = unknown_xmm15_a0d760;
        uint128_t v57 = __x86_float_bits64_multiply__xmm0(mxcsr=v9, xmm0=(uint128_t)g_100f488, src=*(uint64_t*)(*v56));
        uint128_t v58 = __x86_float_bits64_divide__xmm0(mxcsr=v9, xmm0=v57, src=(uint64_t)g_100f1e0);
        uint64_t v59 = runtime_convT64(v58) /* arguments inferred */;
        *(uint64_t*)v46 = (uint64_t)&g_c415a0;
        *(uint64_t*)v48 = v59;
        v60 = fmt_Sprintf(&g_cd228b, 6, v46, 1, 1, &rbx=v61) /* arguments inferred */;
        v51 = *(uint64_t **)v23;
    } else {
        v61 = 6;
        v60 = (uint64_t)&g_cd32b7;
    }
    uint64_t v62 = v1 - 0x2d0;
    *(uint64_t*)v62 = v61;
    uint64_t v63 = v1 - 0x2a8;
    *(uint64_t*)v63 = v60;
    uint64_t v64 = v51[0xc];
    uint64_t v66;
    uint64_t v65 = tx2_internal_server_restWindowDesc(*(uint8_t*)(v51 + 0xa /* 0x50 bytes */), v51[0xb], v64, v64, v60, &rbx=v66) /* arguments inferred */;
    uint64_t v67 = v1 - 0x280;
    *(uint64_t*)v67 = v65;
    uint64_t v68 = v1 - 0x2b0;
    *(uint64_t*)v68 = v66;
    uint64_t v69 = v1 - 0xa8;
    uint64_t v70 = v1 - 0x3a0;
    *(uint64_t*)v70 = v11;
    sub_465614(v65) /* arguments inferred */;
    uint64_t v71 = *(uint64_t*)v70;
    uint64_t v72 = runtime_convT32(*(uint32_t*)(*(uint64_t*)v23)) /* arguments inferred */;
    *(uint64_t*)v69 = (uint64_t)&g_c42e20;
    *(uint64_t*)(v1 - 0xa0) = v72;
    uint64_t v73 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v23 + 8)) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x98) = (uint64_t)&g_c415a0;
    *(uint64_t*)(v1 - 0x90) = v73;
    uint64_t v74 = runtime_convTstring(*(uint64_t*)v55, *(uint64_t*)v54) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x88) = (uint64_t)&g_c42c20;
    *(uint64_t*)(v1 - 0x80) = v74;
    uint64_t v75 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v23 + 0x18)) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x78) = (uint64_t)&g_c415a0;
    *(uint64_t*)(v1 - 0x70) = v75;
    uint64_t v76 = runtime_convTstring(*(uint64_t*)v63, *(uint64_t*)v62) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x68) = (uint64_t)&g_c42c20;
    *(uint64_t*)(v1 - 0x60) = v76;
    uint64_t v77 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v23 + 0x28)) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x58) = (uint64_t)&g_c42360;
    *(uint64_t*)(v1 - 0x50) = v77;
    struct s_a0d4a0_3 *v78 = (struct s_a0d4a0_3 *)*(uint64_t*)v23;
    uint64_t v79 = runtime_convTstring(v78->field_30, v78->field_38) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x48) = (uint64_t)&g_c42c20;
    *(uint64_t*)(v1 - 0x40) = v79;
    struct s_a0d4a0_4 *v80 = (struct s_a0d4a0_4 *)*(uint64_t*)v23;
    uint64_t v81 = v80->field_40;
    *(uint64_t*)(v1 - 0x38) = (uint64_t)&g_c40d60;
    *(uint64_t*)(v1 - 0x30) = v81 * 8 + 0x1401900;
    uint64_t v82 = runtime_convT64(v80->field_48) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x28) = (uint64_t)&g_c415a0;
    *(uint64_t*)(v1 - 0x20) = v82;
    uint64_t v83 = runtime_convTstring(*(uint64_t*)v67, *(uint64_t*)v68) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x18) = (uint64_t)&g_c42c20;
    *(uint64_t*)(v1 - 0x10) = v83;
    uint64_t v84 = fmt_Sprintf(&g_d3fb75, 0x6c, v69, 0xa, 0xa) /* arguments inferred */;
    tx2_internal_server___Server__gmNoteWrite(*(uint64_t*)v21, v84) /* arguments inferred */;
    struct s_a0d4a0_5 *v85 = (struct s_a0d4a0_5 *)*(uint64_t*)v23;
    uint64_t v86 = v85->field_40;
    uint64_t v87 = v85->field_20;
    uint64_t v88 = tx2_internal_server___Server__gmSpawnMonsterAtYaw(*(uint64_t*)v21, v85->field_0, v85->field_10, v85->field_28, v85->field_30, v85->field_38, v86, v87) /* arguments inferred */;
    uint64_t v89 = v1 - 0x1e0;
    *(uint64_t*)v89 = *(uint64_t*)v10;
    uint64_t v90 = v1 - 0x1d8;
    *(uint64_t*)v70 = v71;
    uint64_t v91 = sub_46598c(v88) /* arguments inferred */;
    uint64_t v92 = *(uint64_t*)v70;
    if (*(uint8_t*)v89 != 0) {
        struct s_a0d4a0_6 *v93 = (struct s_a0d4a0_6 *)*(uint64_t*)v23;
        if (v93->field_50 != 0) {
            uint64_t v94 = tx2_internal_server___Server__gmSetSpawnedRest(*(uint64_t*)v21, *(uint32_t*)(v1 - 0x1c8), 1, v93->field_58, v93->field_60) /* arguments inferred */;
            uint64_t v95 = v1 - 0x248;
            *(uint64_t*)v95 = *(uint64_t*)v10;
            uint64_t v96 = v1 - 0x240;
            *(uint64_t*)v70 = v92;
            sub_46598c(v94) /* arguments inferred */;
            v92 = *(uint64_t*)v70;
            if (*(uint8_t*)v95 == 0) {
                uint64_t v97 = v1 - 0x1d0;
                uint64_t v98;
                v91 = runtime_concatstring3(0, *(uint64_t*)v90, *(uint64_t*)v97, &g_cfaf36, 0x1f, *(uint64_t*)v96, *(uint64_t*)(v1 - 0x238), &rbx=v98) /* arguments inferred */;
                *(uint64_t*)v90 = v91;
                *(uint64_t*)v97 = v98;
            } else {
                uint64_t v99 = v1 - 0x1f8;
                uint64_t v100 = v1 - 0x1f0;
                uint64_t v101 = v1 - 0x1e8;
                uint64_t v103;
                uint64_t v102 = tx2_internal_server_restWindowDesc(*(uint8_t*)v99, *(uint64_t*)v100, *(uint64_t*)v101, &rbx=v103) /* arguments inferred */;
                uint64_t v104 = v1 - 0x1d0;
                uint64_t v105;
                v91 = runtime_concatstring3(0, *(uint64_t*)v90, *(uint64_t*)v104, &g_cd1099, 3, v102, /*?*/ v103, &rbx=v105) /* arguments inferred */;
                *(uint64_t*)v90 = v91;
                *(uint64_t*)v104 = v105;
                *(uint8_t*)(v1 - 0x190) = *(uint8_t*)v99;
                *(uint64_t*)(v1 - 0x188) = *(uint64_t*)v100;
                *(uint64_t*)(v1 - 0x180) = *(uint64_t*)v101;
            }
        }
    }
    uint64_t v106 = *(uint8_t*)v89;
    uint64_t v107 = v1 - 0x2b8;
    *(uint64_t*)v107 = v106;
    uint64_t v108 = v1 - 0x178;
    *(uint64_t*)v108 = *(uint64_t*)v89;
    *(uint64_t*)v70 = v92;
    sub_46598c(v91) /* arguments inferred */;
    uint64_t v109 = runtime_convT(&g_cb5c00, v108, v106) /* arguments inferred */;
    uint64_t v110 = *(uint64_t*)(*(uint64_t*)v15);
    return ((uint64_t (*)())v110)(*(uint64_t*)v13, *(uint64_t*)v12, (uint64_t)(*(uint64_t*)v107 != 0 ? 0xc8 : 0x190), &g_cb5c00, v109, v110) /* arguments inferred */;
}
