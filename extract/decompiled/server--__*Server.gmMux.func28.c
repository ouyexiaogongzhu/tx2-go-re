struct s_a05560_1 {
    uint8_t pad_0[0x40];
    uint64_t field_40;
    uint64_t field_48;
};
struct s_a05560_2 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 64 calls with inferred arguments
uint64_t tx2_internal_server___Server__gmMux_func28(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint32_t g_19d7cc0;
    uint64_t v8, v26;
    uint64_t *v21;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    uint64_t v6 = rdx;
    uint64_t v7 = rcx;
    while (true) {
        v8 = v1 - 0xb0;
        if (v8 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v7;
        runtime_morestack(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_a05f13 + 8);
        v5 = *(uint64_t*)(unknown_rsp_a05f13 + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_a05f13 + 0x18);
        v1 = unknown_rsp_a05f13;
        v2 = unknown_r14_a05f13;
        v3 = unknown_rbp_a05f13;
        v6 = unknown_rdx_a05f13;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 8) = v4;
    uint64_t v9 = v1 + 0x10;
    *(uint64_t*)v9 = v5;
    uint64_t v10 = v1 - 0x58;
    *(uint64_t*)v10 = v4;
    uint64_t v11 = *(uint64_t*)(v6 + 0x10);
    uint64_t v12 = v1 - 0xc0;
    *(uint64_t*)v12 = *(uint64_t*)(v6 + 8);
    uint32_t *v13 = *(uint32_t **)v7;
    if (*(uint64_t*)(v7 + 8) == 4 && *v13 == 0x54534f50) {
        uint64_t v14 = v1 + 0x18;
        *(uint64_t*)v14 = v7;
        uint64_t v15 = v1 - 0xa8;
        *(uint64_t*)v15 = v11;
        uint64_t v16 = runtime_newobject(&g_c662e0, v5, v7, v13, v11) /* arguments inferred */;
        uint64_t v17 = v1 - 0x50;
        *(uint64_t*)v17 = v16;
        *(uint64_t*)v16 = 0;
        struct s_a05560_1 *v18 = (struct s_a05560_1 *)*(uint64_t*)v14;
        uint64_t v19 = v1 - 0xa0;
        *(uint64_t*)v19 = v18->field_48;
        uint64_t v20 = v1 - 0xd8;
        *(uint64_t*)v20 = v18->field_40;
        v21 = (uint64_t *)runtime_newobject(&g_c970e0) /* arguments inferred */;
        *v21 = *(uint64_t*)v10;
        if (g_19d7cc0 != 0) {
            v21 = (uint64_t *)runtime_gcWriteBarrierDX(v21) /* arguments inferred */;
        } else {
            v21[1] = *(uint64_t*)v9;
        }
        v21[2] = *(uint64_t*)v20;
        if (g_19d7cc0 != 0) {
            v21 = (uint64_t *)runtime_gcWriteBarrierSI(v21) /* arguments inferred */;
        } else {
            v21[3] = *(uint64_t*)v19;
        }
        uint64_t v22 = v1 - 0x68;
        *(uint64_t*)v22 = (uint64_t)v21;
        v21[4] = 0x10000;
        uint64_t v24;
        uint64_t v23 = runtime_convI2I(&g_c65060, &g_1013338, &rbx=v24) /* arguments inferred */;
        uint64_t v25 = v1 - 0x70;
        *(uint64_t*)v25 = v23;
        v26 = runtime_newobject(&g_caeaa0, /*?*/ v24) /* arguments inferred */;
        *(uint64_t*)v26 = *(uint64_t*)v25;
        if (g_19d7cc0 != 0) {
            v26 = runtime_gcWriteBarrierDX(v26) /* arguments inferred */;
        } else {
            *(uint64_t*)(v26 + 8) = *(uint64_t*)v22;
        }
        uint64_t v27 = encoding_json___Decoder__Decode(v26, &g_c36980, *(uint64_t*)v17) /* arguments inferred */;
        if (v27 != 0) {
            uint64_t v28 = runtime_makemap_small(v27) /* arguments inferred */;
            uint64_t v29 = v1 - 0x78;
            *(uint64_t*)v29 = v28;
            uint64_t *v30 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, v28, &g_cd08cc, 2) /* arguments inferred */;
            *v30 = (uint64_t)&g_c40d60;
            if (g_19d7cc0 != 0) {
                runtime_gcWriteBarrierDX(v30) /* arguments inferred */;
            } else {
                v30[1] = (uint64_t)&g_1401900;
            }
            uint64_t *v31 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v29, &g_cd0d42, 3) /* arguments inferred */;
            *v31 = (uint64_t)&g_c42c20;
            if (g_19d7cc0 != 0) {
                runtime_gcWriteBarrierR8(v31) /* arguments inferred */;
            } else {
                v31[1] = (uint64_t)&g_10110f0;
            }
            uint64_t v32 = *(uint64_t*)(*(uint64_t*)v12);
            return ((uint64_t (*)())v32)(*(uint64_t*)v10, *(uint64_t*)v9, 0x190, &g_c5a920, *(uint64_t*)v29, v32) /* arguments inferred */;
        }
        struct s_a05560_2 *v33 = (struct s_a05560_2 *)*(uint64_t*)v17;
        uint64_t v35;
        uint64_t v37;
        uint64_t v38;
        uint64_t v36;
        uint64_t v39;
        uint64_t v34 = tx2_internal_server_NormalizeNotice(v33->field_0, v33->field_8, v33, &rbx=v35, &rcx=v37, &rdi=v38, &rsi=v36, &r8=v39) /* arguments inferred */;
        if (v36 != 0) {
            uint64_t v40 = v1 - 0xd0;
            *(uint64_t*)v40 = v36;
            uint64_t v41 = v1 - 0x90;
            *(uint64_t*)v41 = v39;
            uint64_t v42 = runtime_makemap_small(v34) /* arguments inferred */;
            uint64_t v43 = v1 - 0x80;
            *(uint64_t*)v43 = v42;
            uint64_t *v44 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, v42, &g_cd08cc, 2) /* arguments inferred */;
            *v44 = (uint64_t)&g_c40d60;
            if (g_19d7cc0 != 0) {
                runtime_gcWriteBarrierCX(v44) /* arguments inferred */;
            } else {
                v44[1] = (uint64_t)&g_1401900;
            }
            uint64_t v45 = ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v40 + 0x18))(*(uint64_t*)v41) /* arguments inferred */;
            uint64_t v46 = runtime_convTstring(v45) /* arguments inferred */;
            uint64_t v47 = v1 - 0x88;
            *(uint64_t*)v47 = v46;
            uint64_t *v48 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v43, &g_cd0d42, 3) /* arguments inferred */;
            *v48 = (uint64_t)&g_c42c20;
            if (g_19d7cc0 != 0) {
                runtime_gcWriteBarrierR8(v48) /* arguments inferred */;
            } else {
                v48[1] = *(uint64_t*)v47;
            }
            uint64_t v49 = *(uint64_t*)(*(uint64_t*)v12);
            return ((uint64_t (*)())v49)(*(uint64_t*)v10, *(uint64_t*)v9, 0x190, &g_c5a920, *(uint64_t*)v43, v49) /* arguments inferred */;
        }
        uint64_t v50 = v1 - 0xf8;
        *(uint64_t*)v50 = v38;
        uint64_t v51 = v1 - 0xb8;
        *(uint64_t*)v51 = v37;
        uint64_t v52 = v1 - 0xf0;
        *(uint64_t*)v52 = v35;
        *(uint64_t*)v8 = v34;
        uint64_t v53 = runtime_concatstring3(0, &g_cdddc1, 0xf, v34) /* arguments inferred */;
        tx2_internal_server___Server__gmNoteWrite(*(uint64_t*)v15, v53) /* arguments inferred */;
        uint64_t v55;
        uint64_t v54 = tx2_internal_server___Server__broadcastNotice(*(uint64_t*)v15, *(uint64_t*)v8, *(uint64_t*)v52, &rbx=v55) /* arguments inferred */;
        uint64_t v56 = v1 - 0xe0;
        *(uint64_t*)v56 = v54;
        uint64_t v57 = v1 - 0xe8;
        *(uint64_t*)v57 = v55;
        uint64_t v58;
        tx2_internal_textenc_EncodeGBK(*(uint64_t*)v8, *(uint64_t*)v52, &rbx=v58) /* arguments inferred */;
        uint64_t v59 = v1 - 0xc8;
        *(uint64_t*)v59 = v58;
        uint64_t v60 = v1 - 0x48;
        *(uint128_t*)v60 = unknown_xmm15_a05aa0;
        uint64_t v61 = v1 - 0x38;
        *(uint128_t*)v61 = unknown_xmm15_a05aa0;
        uint64_t v62 = v1 - 0x28;
        *(uint128_t*)v62 = unknown_xmm15_a05aa0;
        uint64_t v63 = v1 - 0x18;
        *(uint128_t*)v63 = unknown_xmm15_a05aa0;
        uint64_t v64 = runtime_convTstring(*(uint64_t*)v8, *(uint64_t*)v52) /* arguments inferred */;
        *(uint64_t*)v60 = (uint64_t)&g_c42c20;
        *(uint64_t*)(v1 - 0x40) = v64;
        uint64_t v65 = runtime_convT64(*(uint64_t*)v59) /* arguments inferred */;
        *(uint64_t*)v61 = (uint64_t)&g_c42360;
        *(uint64_t*)(v1 - 0x30) = v65;
        uint64_t v66 = runtime_convT64(*(uint64_t*)v56) /* arguments inferred */;
        *(uint64_t*)v62 = (uint64_t)&g_c42360;
        *(uint64_t*)(v1 - 0x20) = v66;
        uint64_t v67 = runtime_convT64(*(uint64_t*)v57) /* arguments inferred */;
        *(uint64_t*)v63 = (uint64_t)&g_c42360;
        *(uint64_t*)(v1 - 0x10) = v67;
        uint64_t v68 = fmt_Sprintf(&g_d46d4d, 0x78, v60, 4, 4) /* arguments inferred */;
        uint64_t v69 = tx2_internal_logg___Logger__Info(*(uint64_t*)(*(uint64_t*)v15), v68) /* arguments inferred */;
        uint64_t v70 = runtime_makemap_small(v69) /* arguments inferred */;
        uint64_t v71 = v1 - 0x98;
        *(uint64_t*)v71 = v70;
        uint64_t *v72 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, v70, &g_cd08cc, 2) /* arguments inferred */;
        *v72 = (uint64_t)&g_c40d60;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierCX(v72) /* arguments inferred */;
        } else {
            v72[1] = (uint64_t)&g_1401908;
        }
        uint64_t v73 = runtime_convTstring(*(uint64_t*)v8, *(uint64_t*)v52) /* arguments inferred */;
        uint64_t v74 = v1 - 0x88;
        *(uint64_t*)v74 = v73;
        uint64_t *v75 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v71, &g_cd1796, 4) /* arguments inferred */;
        *v75 = (uint64_t)&g_c42c20;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierDX(v75) /* arguments inferred */;
        } else {
            v75[1] = *(uint64_t*)v74;
        }
        *(uint64_t*)v74 = runtime_convT64(*(uint64_t*)v56) /* arguments inferred */;
        uint64_t *v76 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v71, &g_cd172a, 4) /* arguments inferred */;
        *v76 = (uint64_t)&g_c42360;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierDX(v76) /* arguments inferred */;
        } else {
            v76[1] = *(uint64_t*)v74;
        }
        *(uint64_t*)v74 = runtime_convT64(*(uint64_t*)v57) /* arguments inferred */;
        uint64_t *v77 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v71, &g_cd4025, 7) /* arguments inferred */;
        *v77 = (uint64_t)&g_c42360;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierDX(v77) /* arguments inferred */;
        } else {
            v77[1] = *(uint64_t*)v74;
        }
        tx2_internal_textenc_EncodeGBK(*(uint64_t*)v8, *(uint64_t*)v52) /* arguments inferred */;
        *(uint64_t*)v74 = runtime_convT64(/* unknown arguments */);
        uint64_t *v78 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v71, &g_cd1d79, 5) /* arguments inferred */;
        *v78 = (uint64_t)&g_c42360;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierDX(v78) /* arguments inferred */;
        } else {
            v78[1] = *(uint64_t*)v74;
        }
        uint64_t *v79 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v71, &g_cd4b26, 8) /* arguments inferred */;
        *v79 = (uint64_t)&g_c42360;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierR8(v79) /* arguments inferred */;
        } else {
            v79[1] = (uint64_t)&g_100ffb0;
        }
        if (*(uint64_t*)v50 != 0) {
            uint64_t *v80 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v71, &g_cd5b43, 9) /* arguments inferred */;
            *v80 = (uint64_t)&g_c40d60;
            if (g_19d7cc0 != 0) {
                runtime_gcWriteBarrierCX(v80) /* arguments inferred */;
            } else {
                v80[1] = (uint64_t)&g_1401908;
            }
            *(uint64_t*)v74 = runtime_convTstring(*(uint64_t*)v51, *(uint64_t*)v50) /* arguments inferred */;
            uint64_t *v81 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v71, &g_cd0d42, 3) /* arguments inferred */;
            *v81 = (uint64_t)&g_c42c20;
            if (g_19d7cc0 != 0) {
                runtime_gcWriteBarrierR8(v81) /* arguments inferred */;
            } else {
                v81[1] = *(uint64_t*)v74;
            }
        }
        uint64_t v82 = *(uint64_t*)(*(uint64_t*)v12);
        return ((uint64_t (*)())v82)(*(uint64_t*)v10, *(uint64_t*)v9, 0xc8, &g_c5a920, *(uint64_t*)v71, v82) /* arguments inferred */;
    }
    uint64_t v84;
    uint64_t v83 = runtime_makemap_small(v4, v5, v7, v13, v11, &rsi=v84) /* arguments inferred */;
    uint64_t v85 = v1 - 0x60;
    *(uint64_t*)v85 = v83;
    uint64_t *v86 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, v83, &g_cd08cc, 2, /*?*/ v84) /* arguments inferred */;
    *v86 = (uint64_t)&g_c40d60;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierDX(v86) /* arguments inferred */;
    } else {
        v86[1] = (uint64_t)&g_1401900;
    }
    uint64_t *v87 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v85, &g_cd0d42, 3) /* arguments inferred */;
    *v87 = (uint64_t)&g_c42c20;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierR8(v87) /* arguments inferred */;
    } else {
        v87[1] = (uint64_t)&g_1011150;
    }
    uint64_t v88 = *(uint64_t*)(*(uint64_t*)v12);
    return ((uint64_t (*)())v88)(*(uint64_t*)v10, *(uint64_t*)v9, 0x195, &g_c5a920, *(uint64_t*)v85, v88) /* arguments inferred */;
}
