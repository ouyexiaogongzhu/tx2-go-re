struct s_a049a0_1 {
    uint16_t field_0;
    uint8_t field_2;
};
struct s_a049a0_2 {
    uint8_t pad_0[0x38];
    uint64_t field_38;
    uint64_t field_40;
};
// assumes: go_internal_amd64 at 71 calls with inferred arguments
uint64_t tx2_internal_server___Server__gmMux_func29(uint64_t rax, uint64_t rbx, uint64_t *rcx) {
    extern uint8_t g_19d6bff;
    extern uint32_t g_19d7cc0;
    extern uint64_t g_1964f30, g_1964f38;
    uint8_t v72;
    uint64_t v8, v39, v40, v41, v43, v63, v71, v74, v76, v77;
    uint128_t *v42;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    uint64_t v6 = rdx;
    uint64_t *v7 = rcx;
    while (true) {
        v8 = v1 - 0xe0;
        if (v8 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = (uint64_t)v7;
        runtime_morestack(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_a0552e + 8);
        v4 = *(uint64_t*)(unknown_rsp_a0552e + 0x10);
        v7 = *(uint64_t **)(unknown_rsp_a0552e + 0x18);
        v1 = unknown_rsp_a0552e;
        v2 = unknown_r14_a0552e;
        v3 = unknown_rbp_a0552e;
        v6 = unknown_rdx_a0552e;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v9 = v1 + 0x10;
    *(uint64_t*)v9 = v4;
    uint64_t v10 = v1 + 8;
    *(uint64_t*)v10 = v5;
    uint64_t v11 = *(uint64_t*)(v6 + 0x10);
    *(uint64_t*)v8 = *(uint64_t*)(v6 + 8);
    struct s_a049a0_1 *v12 = (struct s_a049a0_1 *)*v7;
    if (v7[1] == 3 && v12->field_0 == 0x4547 && v12->field_2 == 0x54) {
        uint64_t v15;
        uint64_t v14;
        uint64_t v13 = tx2_internal_server___Server__actCodeManager(v11, v4, v7, v12, v11, &rdi=v15, &rsi=v14) /* arguments inferred */;
        if (v13 == 0) {
            uint64_t v16 = runtime_makemap_small(v13) /* arguments inferred */;
            uint64_t v17 = v1 - 0xb8;
            *(uint64_t*)v17 = v16;
            uint64_t *v18 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, v16, &g_cd08cc, 2) /* arguments inferred */;
            *v18 = (uint64_t)&g_c40d60;
            if (g_19d7cc0 != 0) {
                runtime_gcWriteBarrierDX(v18) /* arguments inferred */;
            } else {
                v18[1] = (uint64_t)&g_1401900;
            }
            uint64_t *v19 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v17, &g_cd0d42, 3) /* arguments inferred */;
            *v19 = 0xc42c20;
            if (g_19d7cc0 != 0) {
                runtime_gcWriteBarrierR8(v19) /* arguments inferred */;
            } else {
                v19[1] = 0x1011130;
            }
            uint64_t v20 = *(uint64_t*)(*(uint64_t*)v8);
            return ((uint64_t (*)())v20)(*(uint64_t*)v10, *(uint64_t*)v9, 0x1f7, 0xc5a920, *(uint64_t*)v17, v20) /* arguments inferred */;
        }
        uint64_t v21 = v1 - 0xe8;
        *(uint64_t*)v21 = v13;
        uint64_t v22;
        uint64_t v25;
        uint64_t v24;
        uint64_t v23 = tx2_internal_store___Db__ListActCodes(*(uint64_t*)v13, 0, 0, /*?*/ v15, /*?*/ v14, &rbx=v22, &rdi=v25, &rsi=v24) /* arguments inferred */;
        if (v25 != 0) {
            uint64_t v26 = v1 - 0x98;
            *(uint64_t*)v26 = v24;
            uint64_t v27 = v1 - 0xf8;
            *(uint64_t*)v27 = v25;
            uint64_t v28 = runtime_makemap_small(v23) /* arguments inferred */;
            uint64_t v29 = v1 - 0xa8;
            *(uint64_t*)v29 = v28;
            uint64_t *v30 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, v28, &g_cd08cc, 2) /* arguments inferred */;
            *v30 = (uint64_t)&g_c40d60;
            if (g_19d7cc0 != 0) {
                runtime_gcWriteBarrierCX(v30) /* arguments inferred */;
            } else {
                v30[1] = (uint64_t)&g_1401900;
            }
            uint64_t v31 = ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v27 + 0x18))(*(uint64_t*)v26) /* arguments inferred */;
            uint64_t v32 = runtime_concatstring2(0, &g_ce3920, 0x12, v31) /* arguments inferred */;
            uint64_t v33 = runtime_convTstring(v32) /* arguments inferred */;
            uint64_t v34 = v1 - 0xb0;
            *(uint64_t*)v34 = v33;
            uint64_t *v35 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v29, &g_cd0d42, 3) /* arguments inferred */;
            *v35 = (uint64_t)&g_c42c20;
            if (g_19d7cc0 != 0) {
                runtime_gcWriteBarrierR8(v35) /* arguments inferred */;
            } else {
                v35[1] = *(uint64_t*)v34;
            }
            uint64_t v36 = *(uint64_t*)(*(uint64_t*)v8);
            return ((uint64_t (*)())v36)(*(uint64_t*)v10, *(uint64_t*)v9, 0x1f4, &g_c5a920, *(uint64_t*)v29, v36) /* arguments inferred */;
        }
        uint64_t v37 = v1 - 0x90;
        *(uint64_t*)v37 = v23;
        uint64_t v38 = v1 - 0xf0;
        *(uint64_t*)v38 = v22;
        v39 = runtime_makeslice(&g_c5a920, 0, /*?*/ v22) /* arguments inferred */;
        v40 = *(uint64_t*)v38;
        if (v40 == 0) {
            v41 = 0;
        } else {
            v42 = *(uint128_t **)v37;
            v43 = 0;
            v41 = 0;
            while (true) {
                uint64_t v44 = v1 - 0x110;
                *(uint64_t*)v44 = v40;
                uint64_t v45 = v1 - 0xd8;
                *(uint64_t*)v45 = v39;
                uint64_t v46 = v1 - 0x118;
                *(uint64_t*)v46 = v41;
                uint64_t v47 = v1 - 0x100;
                *(uint64_t*)v47 = v43;
                uint64_t v48 = v1 - 0xc8;
                *(uint64_t*)v48 = (uint64_t)v42;
                uint64_t v49 = v1 - 0x48;
                *(uint128_t*)v49 = *v42;
                uint64_t v50 = v1 - 0x38;
                *(uint128_t*)v50 = v42[1];
                uint64_t v51 = v1 - 0x28;
                *(uint128_t*)v51 = v42[2];
                uint64_t v52 = v1 - 0x18;
                *(uint128_t*)v52 = v42[3];
                uint64_t v53 = runtime_makemap_small(v39, v43, v42) /* arguments inferred */;
                uint64_t v54 = v1 - 0xd0;
                *(uint64_t*)v54 = v53;
                uint64_t v55 = runtime_convTstring(*(uint64_t*)v49, *(uint64_t*)(v1 - 0x40), *(uint64_t*)v49) /* arguments inferred */;
                uint64_t v56 = v1 - 0xb0;
                *(uint64_t*)v56 = v55;
                uint64_t *v57 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v54, &g_cd14d2, 4) /* arguments inferred */;
                *v57 = (uint64_t)&g_c42c20;
                if (g_19d7cc0 != 0) {
                    runtime_gcWriteBarrierDX(v57) /* arguments inferred */;
                } else {
                    v57[1] = *(uint64_t*)v56;
                }
                *(uint128_t*)(v1 - 0x88) = *(uint128_t*)v49;
                *(uint128_t*)(v1 - 0x78) = *(uint128_t*)v50;
                *(uint128_t*)(v1 - 0x68) = *(uint128_t*)v51;
                *(uint128_t*)(v1 - 0x58) = *(uint128_t*)v52;
                uint64_t v58 = v1 - 0x108;
                *(uint64_t*)v58 = *(uint64_t*)(v1 - 0x60);
                uint64_t *v59 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v54, &g_cd17be, 4) /* arguments inferred */;
                *v59 = (uint64_t)&g_c40d60;
                uint64_t v60 = (uint64_t)((int64_t)*(uint64_t*)v58 > 0) * 8 + 0x1401900;
                if (g_19d7cc0 != 0) {
                    runtime_gcWriteBarrierSI(v59) /* arguments inferred */;
                } else {
                    v59[1] = v60;
                }
                *(uint64_t*)v56 = runtime_convTstring(*(uint64_t*)v52, *(uint64_t*)(v1 - 0x10)) /* arguments inferred */;
                uint64_t *v61 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v54, &g_cd2d2f, 6) /* arguments inferred */;
                *v61 = (uint64_t)&g_c42c20;
                if (g_19d7cc0 != 0) {
                    runtime_gcWriteBarrierDX(v61) /* arguments inferred */;
                } else {
                    v61[1] = *(uint64_t*)v56;
                }
                *(uint64_t*)v56 = runtime_convTstring(*(uint64_t*)v50, *(uint64_t*)(v1 - 0x30)) /* arguments inferred */;
                uint64_t *v62 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v54, &g_cd1d4c, 5) /* arguments inferred */;
                *v62 = (uint64_t)&g_c42c20;
                if (g_19d7cc0 != 0) {
                    runtime_gcWriteBarrierDX(v62) /* arguments inferred */;
                } else {
                    v62[1] = *(uint64_t*)v56;
                }
                v63 = *(uint64_t*)v46;
                v41 = v63 + 1;
                v40 = *(uint64_t*)v44;
                if (v40 < v41) {
                    uint64_t v64;
                    v39 = runtime_growslice(&g_c5a920, *(uint64_t*)v45, v63, v40, v41, &rbx=v64, &rcx=v40) /* arguments inferred */;
                    v41 = v64 + 1;
                    v63 = *(uint64_t*)v46;
                } else {
                    v39 = *(uint64_t*)v45;
                }
                uint64_t v65 = v39 + v63 * 8;
                if (g_19d7cc0 != 0) {
                    v39 = runtime_gcWriteBarrierR8(v39, v65, &rsi=v41) /* arguments inferred */;
                    v40 = unknown_rdx_a054f6;
                } else {
                    *(uint64_t*)v65 = *(uint64_t*)v54;
                }
                v43 = *(uint64_t*)v47 + 1;
                if ((int64_t)*(uint64_t*)v38 <= (int64_t)v43) break;
                v42 = (uint128_t *)(*(uint64_t*)v48 + 0x40);
            }
        }
        uint64_t v66 = v1 - 0xd8;
        *(uint64_t*)v66 = v39;
        uint64_t v67 = v1 - 0x110;
        *(uint64_t*)v67 = v40;
        uint64_t v68 = v1 - 0x118;
        *(uint64_t*)v68 = v41;
        uint64_t v69 = runtime_makemap_small(v39) /* arguments inferred */;
        uint64_t v70 = v1 - 0xc0;
        *(uint64_t*)v70 = v69;
        v71 = runtime_mapassign_faststr(&g_c5a920, v69, &g_cd08cc, 2) /* arguments inferred */;
        *(uint64_t*)v71 = (uint64_t)&g_c40d60;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrier((uint64_t)&g_1401908) /* arguments inferred */;
            v71 = (uint64_t)&g_1401908;
        } else {
            *(uint64_t*)(v71 + 8) = (uint64_t)&g_1401908;
        }
        v72 = ((uint8_t)tx2_internal_config_actCodeForceOff(v71) /* arguments inferred */ == 0) ? g_19d6bff : 0;
        uint64_t v73 = v1 - 0x119;
        *(uint8_t*)v73 = v72;
        v74 = runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v70, &g_cd3d15, 7) /* arguments inferred */;
        *(uint64_t*)v74 = (uint64_t)&g_c40d60;
        uint64_t v75 = (uint64_t)*(uint8_t*)v73 * 8 + 0x1401900;
        if (g_19d7cc0 != 0) {
            v74 = runtime_gcWriteBarrierDX(v74) /* arguments inferred */;
        } else {
            *(uint64_t*)(v74 + 8) = v75;
        }
        if ((uint8_t)tx2_internal_config_actCodeForceOff(v74) /* arguments inferred */ == 0) {
            v76 = g_1964f30;
            v77 = g_1964f38;
        } else {
            v77 = 0x17;
            v76 = (uint64_t)&g_cede30;
        }
        uint64_t v78 = runtime_convTstring(v76, v77, v76) /* arguments inferred */;
        uint64_t v79 = v1 - 0xb0;
        *(uint64_t*)v79 = v78;
        uint64_t *v80 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v70, &g_cd2bfd, 6) /* arguments inferred */;
        *v80 = (uint64_t)&g_c42c20;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierDX(v80) /* arguments inferred */;
        } else {
            v80[1] = *(uint64_t*)v79;
        }
        *(uint64_t*)v79 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v21 + 0x20)) /* arguments inferred */;
        uint64_t *v81 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v70, &g_cd1dc4, 5) /* arguments inferred */;
        *v81 = (uint64_t)&g_c42360;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierDX(v81) /* arguments inferred */;
        } else {
            v81[1] = *(uint64_t*)v79;
        }
        *(uint64_t*)v79 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v21 + 0x28)) /* arguments inferred */;
        uint64_t *v82 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v70, &g_cd15b6, 4) /* arguments inferred */;
        *v82 = (uint64_t)&g_c42360;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierDX(v82) /* arguments inferred */;
        } else {
            v82[1] = *(uint64_t*)v79;
        }
        *(uint64_t*)v79 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v21 + 0x30)) /* arguments inferred */;
        uint64_t *v83 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v70, &g_cd2999, 6) /* arguments inferred */;
        *v83 = (uint64_t)&g_c42360;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierDX(v83) /* arguments inferred */;
        } else {
            v83[1] = *(uint64_t*)v79;
        }
        uint64_t v84 = tx2_internal_actcode___Manager__CountFree(*(uint64_t*)v21) /* arguments inferred */;
        *(uint64_t*)v79 = runtime_convT64(v84) /* arguments inferred */;
        uint64_t *v85 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v70, &g_cd157e, 4) /* arguments inferred */;
        *v85 = (uint64_t)&g_c42360;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierDX(v85) /* arguments inferred */;
        } else {
            v85[1] = *(uint64_t*)v79;
        }
        *(uint64_t*)v79 = runtime_convTslice(*(uint64_t*)v66, *(uint64_t*)v68, *(uint64_t*)v67) /* arguments inferred */;
        uint64_t *v86 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v70, &g_cd1dab, 5) /* arguments inferred */;
        *v86 = (uint64_t)&g_c3d980;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierCX(v86) /* arguments inferred */;
        } else {
            v86[1] = *(uint64_t*)v79;
        }
        struct s_a049a0_2 *v87 = (struct s_a049a0_2 *)*(uint64_t*)v21;
        *(uint64_t*)v79 = runtime_convTstring(v87->field_38, v87->field_40, v87) /* arguments inferred */;
        uint64_t *v88 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v70, &g_cd3e3b, 7) /* arguments inferred */;
        *v88 = (uint64_t)&g_c42c20;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierDX(v88) /* arguments inferred */;
        } else {
            v88[1] = *(uint64_t*)v79;
        }
        uint64_t *v89 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v70, &g_cd0d42, 3) /* arguments inferred */;
        *v89 = (uint64_t)&g_c42c20;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierR8(v89) /* arguments inferred */;
        } else {
            v89[1] = (uint64_t)&g_1011140;
        }
        uint64_t v90 = *(uint64_t*)(*(uint64_t*)v8);
        return ((uint64_t (*)())v90)(*(uint64_t*)v10, *(uint64_t*)v9, 0xc8, &g_c5a920, *(uint64_t*)v70, v90) /* arguments inferred */;
    }
    uint64_t v92;
    uint64_t v91 = runtime_makemap_small(v5, v4, v7, v12, v11, &rsi=v92) /* arguments inferred */;
    uint64_t v93 = v1 - 0xa0;
    *(uint64_t*)v93 = v91;
    uint64_t *v94 = (uint64_t *)runtime_mapassign_faststr(0xc5a920, v91, 0xcd08cc, 2, /*?*/ v92) /* arguments inferred */;
    *v94 = 0xc40d60;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierDX(v94) /* arguments inferred */;
    } else {
        v94[1] = 0x1401900;
    }
    uint64_t *v95 = (uint64_t *)runtime_mapassign_faststr(0xc5a920, *(uint64_t*)v93, 0xcd0d42, 3) /* arguments inferred */;
    *v95 = 0xc42c20;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierR8(v95) /* arguments inferred */;
    } else {
        v95[1] = 0x1011120;
    }
    uint64_t v96 = *(uint64_t*)(*(uint64_t*)v8);
    return ((uint64_t (*)())v96)(*(uint64_t*)v10, *(uint64_t*)v9, 0x195, 0xc5a920, *(uint64_t*)v93, v96) /* arguments inferred */;
}
