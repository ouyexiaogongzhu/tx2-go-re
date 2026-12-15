struct s_a03f40_1 {
    uint8_t pad_0[0x40];
    uint64_t field_40;
    uint64_t field_48;
};
struct s_a03f40_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_a03f40_3 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 69 calls with inferred arguments
uint64_t tx2_internal_server___Server__gmMux_func30(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint32_t g_19d7cc0;
    uint64_t v8, v26, v76;
    uint64_t *v21;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    uint64_t v6 = rdx;
    uint64_t v7 = rcx;
    while (true) {
        v8 = v1 - 0xa0;
        if (v8 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v7;
        runtime_morestack(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_a0497a + 8);
        v5 = *(uint64_t*)(unknown_rsp_a0497a + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_a0497a + 0x18);
        v1 = unknown_rsp_a0497a;
        v2 = unknown_r14_a0497a;
        v3 = unknown_rbp_a0497a;
        v6 = unknown_rdx_a0497a;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 8) = v4;
    uint64_t v9 = v1 + 0x10;
    *(uint64_t*)v9 = v5;
    uint64_t v10 = v1 - 0x90;
    *(uint64_t*)v10 = v4;
    uint64_t v11 = *(uint64_t*)(v6 + 0x10);
    uint64_t v12 = v1 - 0xb8;
    *(uint64_t*)v12 = *(uint64_t*)(v6 + 8);
    uint32_t *v13 = *(uint32_t **)v7;
    if (*(uint64_t*)(v7 + 8) == 4 && *v13 == 0x54534f50) {
        uint64_t v14 = v1 + 0x18;
        *(uint64_t*)v14 = v7;
        uint64_t v15 = v1 - 0xb0;
        *(uint64_t*)v15 = v11;
        uint64_t v16 = runtime_newobject(&g_c65ae0, v5, v7, v13, v11) /* arguments inferred */;
        uint64_t v17 = v1 - 0x40;
        *(uint64_t*)v17 = v16;
        *(uint64_t*)v16 = 0;
        struct s_a03f40_1 *v18 = (struct s_a03f40_1 *)*(uint64_t*)v14;
        uint64_t v19 = v1 - 0xa8;
        *(uint64_t*)v19 = v18->field_48;
        uint64_t v20 = v1 - 0xe0;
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
        uint64_t v22 = v1 - 0x50;
        *(uint64_t*)v22 = (uint64_t)v21;
        v21[4] = 0x10000;
        uint64_t v24;
        uint64_t v23 = runtime_convI2I(&g_c65060, &g_1013338, &rbx=v24) /* arguments inferred */;
        uint64_t v25 = v1 - 0x58;
        *(uint64_t*)v25 = v23;
        v26 = runtime_newobject(&g_caeaa0, /*?*/ v24) /* arguments inferred */;
        *(uint64_t*)v26 = *(uint64_t*)v25;
        if (g_19d7cc0 != 0) {
            v26 = runtime_gcWriteBarrierDX(v26) /* arguments inferred */;
        } else {
            *(uint64_t*)(v26 + 8) = *(uint64_t*)v22;
        }
        uint64_t v27 = encoding_json___Decoder__Decode(v26, &g_c36040, *(uint64_t*)v17) /* arguments inferred */;
        if (v27 != 0) {
            uint64_t v28 = runtime_makemap_small(v27) /* arguments inferred */;
            uint64_t v29 = v1 - 0x60;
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
        uint64_t v33 = v1 - 0x38;
        *(uint128_t*)v33 = unknown_xmm15_a041b4;
        struct s_a03f40_2 *v34 = (struct s_a03f40_2 *)*(uint64_t*)v17;
        uint64_t v35 = runtime_convTstring(v34->field_0, v34->field_8, v34) /* arguments inferred */;
        *(uint64_t*)v33 = (uint64_t)&g_c42c20;
        *(uint64_t*)(v1 - 0x30) = v35;
        uint64_t v36 = fmt_Sprintf(&g_cf4d79, 0x1b, v33, 1, 1) /* arguments inferred */;
        tx2_internal_server___Server__gmNoteWrite(*(uint64_t*)v15, v36) /* arguments inferred */;
        struct s_a03f40_3 *v37 = (struct s_a03f40_3 *)*(uint64_t*)v17;
        uint64_t v39;
        uint64_t v38 = tx2_internal_store_normalizeAccountName(v37->field_0, v37->field_8, v37, &rbx=v39) /* arguments inferred */;
        if (v39 == 0) {
            uint64_t v40 = runtime_makemap_small(v38) /* arguments inferred */;
            uint64_t v41 = v1 - 0x68;
            *(uint64_t*)v41 = v40;
            uint64_t *v42 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, v40, &g_cd08cc, 2) /* arguments inferred */;
            *v42 = (uint64_t)&g_c40d60;
            if (g_19d7cc0 != 0) {
                runtime_gcWriteBarrierDX(v42) /* arguments inferred */;
            } else {
                v42[1] = (uint64_t)&g_1401900;
            }
            uint64_t *v43 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v41, &g_cd0d42, 3) /* arguments inferred */;
            *v43 = (uint64_t)&g_c42c20;
            if (g_19d7cc0 != 0) {
                runtime_gcWriteBarrierR8(v43) /* arguments inferred */;
            } else {
                v43[1] = (uint64_t)&g_1011100;
            }
            uint64_t v44 = *(uint64_t*)(*(uint64_t*)v12);
            return ((uint64_t (*)())v44)(*(uint64_t*)v10, *(uint64_t*)v9, 0x190, &g_c5a920, *(uint64_t*)v41, v44) /* arguments inferred */;
        }
        uint64_t v45 = v1 - 0xe8;
        *(uint64_t*)v45 = v39;
        uint64_t v46 = v1 - 0xc8;
        *(uint64_t*)v46 = v38;
        uint64_t v47 = tx2_internal_server___Server__actCodeManager(*(uint64_t*)v15) /* arguments inferred */;
        if (v47 == 0) {
            uint64_t v48 = runtime_makemap_small(v47) /* arguments inferred */;
            uint64_t v49 = v1 - 0x88;
            *(uint64_t*)v49 = v48;
            uint64_t *v50 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, v48, &g_cd08cc, 2) /* arguments inferred */;
            *v50 = (uint64_t)&g_c40d60;
            if (g_19d7cc0 != 0) {
                runtime_gcWriteBarrierDX(v50) /* arguments inferred */;
            } else {
                v50[1] = (uint64_t)&g_1401900;
            }
            uint64_t *v51 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v49, &g_cd0d42, 3) /* arguments inferred */;
            *v51 = (uint64_t)&g_c42c20;
            if (g_19d7cc0 != 0) {
                runtime_gcWriteBarrierR8(v51) /* arguments inferred */;
            } else {
                v51[1] = (uint64_t)&g_1011110;
            }
            uint64_t v52 = *(uint64_t*)(*(uint64_t*)v12);
            return ((uint64_t (*)())v52)(*(uint64_t*)v10, *(uint64_t*)v9, 0x1f7, &g_c5a920, *(uint64_t*)v49, v52) /* arguments inferred */;
        }
        uint64_t v53 = v1 - 0xc0;
        *(uint64_t*)v53 = v47;
        uint64_t v54 = time_Now(v47) /* arguments inferred */;
        uint64_t v55 = time_Time_Format(v54) /* arguments inferred */;
        uint64_t v57;
        uint64_t v56 = runtime_concatstring2(0, &g_cd24cb, 6, v55, &rbx=v57) /* arguments inferred */;
        *(uint64_t*)v8 = v56;
        uint64_t v58 = v1 - 0xd8;
        *(uint64_t*)v58 = v57;
        uint64_t v60;
        uint64_t v59 = tx2_internal_actcode___Manager__Bind(*(uint64_t*)v53, *(uint64_t*)v46, *(uint64_t*)v45, v56, &rbx=v60) /* arguments inferred */;
        if (v59 != 0) {
            uint64_t v61 = v1 - 0xd0;
            *(uint64_t*)v61 = v59;
            uint64_t v62 = v1 - 0x98;
            *(uint64_t*)v62 = v60;
            uint64_t v63 = runtime_makemap_small(v59) /* arguments inferred */;
            uint64_t v64 = v1 - 0x70;
            *(uint64_t*)v64 = v63;
            uint64_t *v65 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, v63, &g_cd08cc, 2) /* arguments inferred */;
            *v65 = (uint64_t)&g_c40d60;
            if (g_19d7cc0 != 0) {
                runtime_gcWriteBarrierCX(v65) /* arguments inferred */;
            } else {
                v65[1] = (uint64_t)&g_1401900;
            }
            uint64_t v66 = ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v61 + 0x18))(*(uint64_t*)v62) /* arguments inferred */;
            uint64_t v67 = runtime_concatstring2(0, &g_cddc95, 0xf, v66) /* arguments inferred */;
            uint64_t v68 = runtime_convTstring(v67) /* arguments inferred */;
            uint64_t v69 = v1 - 0x78;
            *(uint64_t*)v69 = v68;
            uint64_t *v70 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v64, &g_cd0d42, 3) /* arguments inferred */;
            *v70 = (uint64_t)&g_c42c20;
            if (g_19d7cc0 != 0) {
                runtime_gcWriteBarrierR8(v70) /* arguments inferred */;
            } else {
                v70[1] = *(uint64_t*)v69;
            }
            uint64_t v71 = *(uint64_t*)(*(uint64_t*)v12);
            return ((uint64_t (*)())v71)(*(uint64_t*)v10, *(uint64_t*)v9, 0x1f4, &g_c5a920, *(uint64_t*)v64, v71) /* arguments inferred */;
        }
        uint64_t v72 = v1 - 0x28;
        *(uint128_t*)v72 = unknown_xmm15_a04492;
        uint64_t v73 = v1 - 0x18;
        *(uint128_t*)v73 = unknown_xmm15_a04492;
        uint64_t v74 = runtime_convTstring(*(uint64_t*)v46, *(uint64_t*)v45) /* arguments inferred */;
        *(uint64_t*)v72 = (uint64_t)&g_c42c20;
        *(uint64_t*)(v1 - 0x20) = v74;
        uint64_t v75 = runtime_convTstring(*(uint64_t*)v8, *(uint64_t*)v58, (uint64_t)&g_c42c20) /* arguments inferred */;
        *(uint64_t*)v73 = (uint64_t)&g_c42c20;
        *(uint64_t*)(v1 - 0x10) = v75;
        uint64_t v77;
        uint64_t v78;
        v76 = fmt_Sprintf(&g_d30f01, 0x57, v72, 2, 2, &rbx=v77, &rdi=v78) /* arguments inferred */;
        uint64_t v79 = *(uint64_t*)(*(uint64_t*)v15);
        if (v79 != 0) v76 = tx2_internal_logg___Logger__Info(v79, v76, /*?*/ v77, /*?*/ v78, /*?*/ v77) /* arguments inferred */;
        uint64_t v80 = runtime_makemap_small(v76) /* arguments inferred */;
        uint64_t v81 = v1 - 0x80;
        *(uint64_t*)v81 = v80;
        uint64_t *v82 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, v80, &g_cd08cc, 2) /* arguments inferred */;
        *v82 = (uint64_t)&g_c40d60;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierCX(v82) /* arguments inferred */;
        } else {
            v82[1] = (uint64_t)&g_1401908;
        }
        uint64_t v83 = runtime_convTstring(*(uint64_t*)v46, *(uint64_t*)v45) /* arguments inferred */;
        uint64_t v84 = v1 - 0x78;
        *(uint64_t*)v84 = v83;
        uint64_t *v85 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v81, &g_cd3be8, 7) /* arguments inferred */;
        *v85 = (uint64_t)&g_c42c20;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierDX(v85) /* arguments inferred */;
        } else {
            v85[1] = *(uint64_t*)v84;
        }
        *(uint64_t*)v84 = runtime_convTstring(*(uint64_t*)v8, *(uint64_t*)v58) /* arguments inferred */;
        uint64_t *v86 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v81, &g_cd1626, 4) /* arguments inferred */;
        *v86 = (uint64_t)&g_c42c20;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierDX(v86) /* arguments inferred */;
        } else {
            v86[1] = *(uint64_t*)v84;
        }
        uint64_t v87 = runtime_concatstring3(0, &g_d002cb, 0x23, *(uint64_t*)v8, *(uint64_t*)v58, &g_cfe126, 0x21) /* arguments inferred */;
        *(uint64_t*)v84 = runtime_convTstring(v87) /* arguments inferred */;
        uint64_t *v88 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v81, &g_cd0d42, 3) /* arguments inferred */;
        *v88 = (uint64_t)&g_c42c20;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierR8(v88) /* arguments inferred */;
        } else {
            v88[1] = *(uint64_t*)v84;
        }
        uint64_t v89 = *(uint64_t*)(*(uint64_t*)v12);
        return ((uint64_t (*)())v89)(*(uint64_t*)v10, *(uint64_t*)v9, 0xc8, &g_c5a920, *(uint64_t*)v81, v89) /* arguments inferred */;
    }
    uint64_t v91;
    uint64_t v90 = runtime_makemap_small(v4, v5, v7, v13, v11, &rsi=v91) /* arguments inferred */;
    uint64_t v92 = v1 - 0x48;
    *(uint64_t*)v92 = v90;
    uint64_t *v93 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, v90, &g_cd08cc, 2, /*?*/ v91) /* arguments inferred */;
    *v93 = (uint64_t)&g_c40d60;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierDX(v93) /* arguments inferred */;
    } else {
        v93[1] = (uint64_t)&g_1401900;
    }
    uint64_t *v94 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v92, &g_cd0d42, 3) /* arguments inferred */;
    *v94 = 0xc42c20;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierR8(v94) /* arguments inferred */;
    } else {
        v94[1] = 0x10110e0;
    }
    uint64_t v95 = *(uint64_t*)(*(uint64_t*)v12);
    return ((uint64_t (*)())v95)(*(uint64_t*)v10, *(uint64_t*)v9, 0x195, 0xc5a920, *(uint64_t*)v92, v95) /* arguments inferred */;
}
