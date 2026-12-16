struct s_8bc560_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bc560_2 {
    uint8_t pad_0[0x10];
    uint64_t field_10;
    uint64_t field_18;
};
struct s_8bc560_3 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bc560_4 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
struct s_8bc560_5 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
struct s_8bc560_6 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bc560_7 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
struct s_8bc560_8 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 85 calls with inferred arguments
uint64_t main___gmServer__mux_func18(uint64_t rax, uint64_t rbx, uint64_t *rcx) {
    extern uint32_t g_e0ff30;
    uint64_t v8, v52, v73, v77, v78, v109, v111, v112, v121, v123, v125, v126, v127, v140;
    int64_t v129;
    struct s_8bc560_4 *v110;
    struct s_8bc560_5 *v122;
    uint64_t *v61;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    uint64_t v6 = rdx;
    uint64_t *v7 = rcx;
    while (true) {
        v8 = v1 - 0x238;
        if (v8 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = (uint64_t)v7;
        runtime_morestack(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_8bd477 + 8);
        v4 = *(uint64_t*)(unknown_rsp_8bd477 + 0x10);
        v7 = *(uint64_t **)(unknown_rsp_8bd477 + 0x18);
        v1 = unknown_rsp_8bd477;
        v2 = unknown_r14_8bd477;
        v3 = unknown_rbp_8bd477;
        v6 = unknown_rdx_8bd477;
    }
    uint64_t v9 = v1 - 8;
    *(uint64_t*)v9 = v3;
    uint64_t v10 = v1 + 0x10;
    *(uint64_t*)v10 = v4;
    uint64_t v11 = v1 + 8;
    *(uint64_t*)v11 = v5;
    uint64_t *v12 = *(uint64_t **)(v6 + 0x10);
    uint64_t v13 = *(uint64_t*)(v6 + 0x18);
    uint64_t v14 = *(uint64_t*)(v6 + 8);
    uint64_t v15 = v1 - 0x218;
    *(uint64_t*)v15 = v14;
    uint32_t *v16 = *(uint32_t **)v7;
    if (v7[1] != 4 || *v16 != 0x54534f50) {
        uint64_t v18;
        uint64_t v19;
        uint64_t v20;
        uint64_t v17 = runtime_makemap_small(v5, v4, v7, v13, v12, v14, v16, &rsi=v18, &r8=v19, &r9=v20) /* arguments inferred */;
        uint64_t v21 = v1 - 0x1f8;
        *(uint64_t*)v21 = v17;
        uint64_t *v22 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, v17, 0x94c153, 2, /*?*/ v18, /*?*/ v19, /*?*/ v20) /* arguments inferred */;
        *v22 = 0x8ea1c0;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierDX(v22) /* arguments inferred */;
        } else {
            v22[1] = 0xd81120;
        }
        uint64_t *v23 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v21, 0x94c540, 3) /* arguments inferred */;
        *v23 = 0x8ec380;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierDX(v23) /* arguments inferred */;
        } else {
            v23[1] = 0xaaaca0;
        }
        return main___gmServer__writeJSON(*(uint64_t*)v15, *(uint64_t*)v11, *(uint64_t*)v10, 0x195, 0x8fd7e0, *(uint64_t*)v21) /* arguments inferred */;
    }
    uint64_t v24 = v1 - 0x210;
    *(uint64_t*)v24 = v13;
    uint64_t v25 = *v12;
    uint64_t v26;
    uint64_t v29;
    uint8_t v28;
    uint64_t v27 = ((uint64_t (*)())v25)(v7, v25, v7, v13, v12, v14, v16, &rbx=v26, &rcx=v29, &rdi=v28) /* arguments inferred */;
    if (v28 == 0) {
        uint64_t v30 = fmt_Errorf(0x95cd70, 0x15, 0, 0, 0) /* arguments inferred */;
        return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v24))(*(uint64_t*)v11, *(uint64_t*)v10, v30) /* arguments inferred */;
    }
    uint64_t v31 = v1 - 0x208;
    *(uint64_t*)v31 = v27;
    uint64_t v32 = v1 - 0x258;
    *(uint64_t*)v32 = v26;
    uint64_t v33 = v1 - 0x250;
    *(uint64_t*)v33 = v29;
    uint64_t v34 = runtime_newobject(&g_916920) /* arguments inferred */;
    uint64_t v35 = v1 - 0x1a0;
    *(uint64_t*)v35 = v34;
    uint64_t v36 = runtime_newobject(&g_8eba80) /* arguments inferred */;
    uint64_t v37 = v1 - 0x188;
    *(uint64_t*)v37 = v36;
    uint64_t v38 = runtime_newobject(&g_8eba80) /* arguments inferred */;
    uint64_t v39 = v1 - 0x1a8;
    *(uint64_t*)v39 = v38;
    *(uint64_t*)(*(uint64_t*)v37) = 0;
    *(uint64_t*)v38 = 0;
    uint64_t v40 = runtime_newobject(&g_8ec380) /* arguments inferred */;
    uint64_t v41 = v1 - 0x198;
    *(uint64_t*)v41 = v40;
    uint64_t v42 = runtime_newobject(&g_8ec380) /* arguments inferred */;
    struct s_8bc560_1 *v43 = (struct s_8bc560_1 *)*(uint64_t*)v41;
    v43->field_8 = 0;
    if (g_e0ff30 != 0) {
        v42 = runtime_gcWriteBarrierCX(v42) /* arguments inferred */;
    } else {
        v43->field_0 = 0;
    }
    uint64_t v44 = v1 - 0x190;
    *(uint64_t*)v44 = v42;
    *(uint64_t*)(v42 + 8) = 0;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v42) /* arguments inferred */;
    } else {
        *(uint64_t*)v42 = 0;
    }
    uint64_t v45 = runtime_newobject(&g_8e91c0) /* arguments inferred */;
    uint64_t v46 = v1 - 0x1b0;
    *(uint64_t*)v46 = v45;
    *(uint64_t*)v45 = (uint64_t)&g_e0f658;
    uint64_t v47 = runtime_newobject(&g_91f980) /* arguments inferred */;
    struct s_8bc560_2 *v48 = (struct s_8bc560_2 *)*(uint64_t*)v15;
    uint64_t v49 = v48->field_10;
    if (v48->field_18 != 0) {
        uint64_t v50 = v1 - 0x248;
        *(uint64_t*)v50 = v48->field_18;
        uint64_t v51 = v1 - 0x1b8;
        *(uint64_t*)v51 = v47;
        v52 = 0;
        while (true) {
            uint64_t v53 = v1 - 0x240;
            *(uint64_t*)v53 = v52;
            uint64_t v54 = v1 - 0x1e0;
            *(uint64_t*)v54 = v49;
            uint64_t v55 = *(uint64_t*)v49;
            uint64_t v56 = v1 - 0x160;
            *(uint64_t*)v56 = v55;
            uint64_t v57 = v1 - 0x158;
            *(uint128_t*)v57 = *(uint128_t*)(v49 + 8);
            uint64_t v58 = v1 - 0x148;
            *(uint128_t*)v58 = *(uint128_t*)(v49 + 0x18);
            uint64_t v59;
            uint64_t v60;
            sync___WaitGroup__Add(v47, 1, v55, &rbx=v59, &rcx=v60) /* arguments inferred */;
            v61 = (uint64_t *)runtime_newobject(&g_9390a0, /*?*/ v59, /*?*/ v60) /* arguments inferred */;
            *v61 = (uint64_t)main___gmServer__mux_func18_1 /* 0x8bd500 */;
            if (g_e0ff30 != 0) {
                uint64_t v62 = runtime_gcWriteBarrierDX(v61) /* arguments inferred */;
                v61 = (uint64_t *)runtime_gcWriteBarrierBX(v62, *(uint64_t*)v15) /* arguments inferred */;
            } else {
                v61[1] = *(uint64_t*)v51;
                v61[2] = *(uint64_t*)v15;
            }
            uint64_t v63 = v1 - 0x1e8;
            *(uint64_t*)v63 = (uint64_t)v61;
            v61[4] = *(uint64_t*)v32;
            v61[5] = *(uint64_t*)v33;
            if (g_e0ff30 != 0) {
                uint64_t v64 = runtime_gcWriteBarrierR9(v61) /* arguments inferred */;
                uint64_t v65 = runtime_gcWriteBarrierR9(v64) /* arguments inferred */;
                uint64_t v66 = runtime_gcWriteBarrierR9(v65) /* arguments inferred */;
                uint64_t v67 = runtime_gcWriteBarrierR8(v66) /* arguments inferred */;
                uint64_t v68 = runtime_gcWriteBarrierR8(v67) /* arguments inferred */;
                uint64_t v69 = runtime_gcWriteBarrierSI(v68) /* arguments inferred */;
                runtime_gcWriteBarrierSI(v69) /* arguments inferred */;
            } else {
                v61[3] = *(uint64_t*)v31;
                v61[6] = *(uint64_t*)v35;
                v61[7] = *(uint64_t*)v37;
                v61[8] = *(uint64_t*)v39;
                v61[9] = *(uint64_t*)v41;
                v61[0xa] = *(uint64_t*)v46;
                v61[0xb] = *(uint64_t*)v44;
            }
            uint64_t v70 = v1 - 0x138;
            *(uint64_t*)v70 = *(uint64_t*)v56;
            uint64_t v71 = v1 - 0x130;
            *(uint128_t*)v71 = *(uint128_t*)v57;
            uint64_t v72 = v1 - 0x120;
            *(uint128_t*)v72 = *(uint128_t*)v58;
            v73 = runtime_newobject(&g_9197e0) /* arguments inferred */;
            *(uint64_t*)v73 = (uint64_t)main___gmServer__mux_func18_2 /* 0x8bd4a0 */;
            if (g_e0ff30 != 0) {
                v73 = runtime_gcWriteBarrierDX(v73) /* arguments inferred */;
            } else {
                *(uint64_t*)(v73 + 8) = *(uint64_t*)v63;
            }
            if (g_e0ff30 != 0) {
                uint64_t v74 = v1 - 0x1f0;
                *(uint64_t*)v74 = v73;
                runtime_typedmemmove(&g_91d4c0, v73 + 0x10, v70) /* arguments inferred */;
                v73 = *(uint64_t*)v74;
            } else {
                *(uint64_t*)(v73 + 0x10) = *(uint64_t*)v70;
                *(uint128_t*)(v73 + 0x18) = *(uint128_t*)v71;
                *(uint128_t*)(v73 + 0x28) = *(uint128_t*)v72;
            }
            runtime_newproc(v73) /* arguments inferred */;
            v52 = *(uint64_t*)v53 + 1;
            if ((int64_t)*(uint64_t*)v50 <= (int64_t)v52) break;
            v49 = *(uint64_t*)v54 + 0x28;
            v47 = *(uint64_t*)v51;
        }
        v47 = *(uint64_t*)v51;
    }
    uint64_t v75 = sync___WaitGroup__Wait(v47) /* arguments inferred */;
    if (*(uint64_t*)(*(uint64_t*)v37) == 0) {
        struct s_8bc560_8 *v76 = (struct s_8bc560_8 *)*(uint64_t*)v44;
        if (v76->field_8 != 0) {
            v78 = runtime_concatstring3(0, &g_960d22, 0x18, &g_94c6f6, 3, v76->field_0, v76->field_8, &rbx=v77) /* arguments inferred */;
        } else {
            v77 = 0x18;
            v78 = (uint64_t)&g_960d22;
        }
        uint64_t v79 = v1 - 0x220;
        *(uint64_t*)v79 = v78;
        uint64_t v80 = v1 - 0x260;
        *(uint64_t*)v80 = v77;
        uint64_t v81 = runtime_makemap_small(v78) /* arguments inferred */;
        uint64_t v82 = v1 - 0x1c0;
        *(uint64_t*)v82 = v81;
        uint64_t *v83 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, v81, 0x94c153, 2) /* arguments inferred */;
        *v83 = 0x8ea1c0;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierCX(v83) /* arguments inferred */;
        } else {
            v83[1] = 0xd81120;
        }
        uint64_t v84 = runtime_convTstring(*(uint64_t*)v79, *(uint64_t*)v80) /* arguments inferred */;
        uint64_t v85 = v1 - 0x1c8;
        *(uint64_t*)v85 = v84;
        uint64_t *v86 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v82, 0x94c540, 3) /* arguments inferred */;
        *v86 = 0x8ec380;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierCX(v86) /* arguments inferred */;
        } else {
            v86[1] = *(uint64_t*)v85;
        }
        *(uint64_t*)v85 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v15 + 0x18)) /* arguments inferred */;
        uint64_t *v87 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v82, 0x94f665, 9) /* arguments inferred */;
        *v87 = 0x8eba80;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierDX(v87) /* arguments inferred */;
        } else {
            v87[1] = *(uint64_t*)v85;
        }
        return main___gmServer__writeJSON(*(uint64_t*)v15, *(uint64_t*)v11, *(uint64_t*)v10, 0x1f7, 0x8fd7e0, *(uint64_t*)v82) /* arguments inferred */;
    }
    uint64_t v88 = *(uint64_t*)v41;
    uint64_t v89 = v88 + 8;
    if (*(uint64_t*)v89 == 0) {
        *(uint64_t*)v89 = 9;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierDX(v75, &rdi=v88) /* arguments inferred */;
        } else {
            *(uint64_t*)v88 = (uint64_t)&g_94f88a;
        }
    }
    uint64_t *v90 = *(uint64_t **)v15;
    uint64_t v91 = v1 - 0x248;
    *(uint64_t*)v91 = v90[3];
    uint64_t v92 = v1 - 0xe0;
    *(uint128_t*)v92 = unknown_xmm15_8bc856;
    uint64_t v93 = v1 - 0xd0;
    *(uint128_t*)v93 = unknown_xmm15_8bc856;
    uint64_t v94 = v1 - 0xc0;
    *(uint128_t*)v94 = unknown_xmm15_8bc856;
    uint64_t v95 = v1 - 0xb0;
    *(uint128_t*)v95 = unknown_xmm15_8bc856;
    uint64_t v96 = runtime_convTstring(*(uint64_t*)v88, *(uint64_t*)(v88 + 8), v90) /* arguments inferred */;
    *(uint64_t*)v92 = (uint64_t)&g_8ec380;
    *(uint64_t*)(v1 - 0xd8) = v96;
    uint64_t v97 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v37)) /* arguments inferred */;
    *(uint64_t*)v93 = (uint64_t)&g_8eba80;
    *(uint64_t*)(v1 - 0xc8) = v97;
    uint64_t v98 = runtime_convT64(*(uint64_t*)v91) /* arguments inferred */;
    *(uint64_t*)v94 = (uint64_t)&g_8eba80;
    *(uint64_t*)(v1 - 0xb8) = v98;
    uint64_t v99 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v39)) /* arguments inferred */;
    *(uint64_t*)v95 = (uint64_t)&g_8eba80;
    *(uint64_t*)(v1 - 0xa8) = v99;
    uint64_t v100;
    uint64_t v101 = fmt_Sprintf(&g_970996, 0x3c, v92, 4, 4, &rbx=v100) /* arguments inferred */;
    struct s_8bc560_3 *v102 = (struct s_8bc560_3 *)*(uint64_t*)v41;
    v102->field_8 = v100;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrier(v101) /* arguments inferred */;
    } else {
        v102->field_0 = v101;
    }
    uint64_t v103 = *(uint64_t*)(*(uint64_t*)v15 + 0x18);
    uint64_t *v104 = *(uint64_t **)v37;
    if ((int64_t)*v104 < (int64_t)v103) {
        *(uint64_t*)v91 = v103;
        uint64_t v105 = v1 - 0x180;
        *(uint128_t*)v105 = unknown_xmm15_8bc988;
        uint64_t v106 = v1 - 0x170;
        *(uint128_t*)v106 = unknown_xmm15_8bc988;
        uint64_t v107 = runtime_convT64(*v104) /* arguments inferred */;
        *(uint64_t*)v105 = (uint64_t)&g_8eba80;
        *(uint64_t*)(v1 - 0x178) = v107;
        uint64_t v108 = runtime_convT64(*(uint64_t*)v91) /* arguments inferred */;
        *(uint64_t*)v106 = (uint64_t)&g_8eba80;
        *(uint64_t*)(v1 - 0x168) = v108;
        v101 = fmt_Sprintf(&g_973e29, 0x68, v105, 2, 2, &rbx=v109) /* arguments inferred */;
        v110 = (struct s_8bc560_4 *)*(uint64_t*)v46;
        v111 = v110->field_8;
        v112 = v110->field_0;
        uint64_t v113 = v110->field_10;
        uint64_t v114 = v111 + 1;
        if (v113 < v114) {
            *(uint64_t*)v91 = v109;
            uint64_t v115 = v1 - 0x200;
            *(uint64_t*)v115 = v101;
            uint64_t v116;
            v112 = runtime_growslice(&g_8ec380, v112, v111, v113, v114, v114, &rbx=v111, &rcx=v116) /* arguments inferred */;
            v110 = (struct s_8bc560_4 *)*(uint64_t*)v46;
            v110->field_10 = v116;
            if (g_e0ff30 != 0) {
                runtime_gcWriteBarrier(v112) /* arguments inferred */;
            } else {
                v110->field_0 = v112;
            }
            v101 = *(uint64_t*)v115;
            v109 = *(uint64_t*)v91;
        }
        v110->field_8 = v111 + 1;
        uint64_t v117 = v112 + (v111 << 4);
        *(uint64_t*)(v117 + 8) = v109;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrier(v101) /* arguments inferred */;
        } else {
            *(uint64_t*)v117 = v101;
        }
    }
    uint64_t v118 = *(uint64_t*)(*(uint64_t*)v46 + 8);
    if ((int64_t)v118 > 1) {
        *(uint128_t*)(v1 - 0x110) = unknown_xmm15_8bc988;
        uint64_t v119 = v1 - 0x100;
        *(uint128_t*)v119 = unknown_xmm15_8bc988;
        *(uint128_t*)(v1 - 0xf0) = unknown_xmm15_8bc988;
        if ((int64_t)v118 <= 8) {
            uint64_t v120 = v1 - 0xa0;
            *(uint128_t*)v120 = unknown_xmm15_8bc988;
            *(uint64_t*)(v1 - 0x2c8) = v9;
            sub_463639(v101, v118) /* arguments inferred */;
            *(uint64_t*)v119 = v120;
        }
        v121 = runtime_makemap(&g_8fd5a0) /* arguments inferred */;
        v122 = (struct s_8bc560_5 *)*(uint64_t*)v46;
        v123 = v122->field_0;
        uint64_t v124 = v122->field_8;
        v125 = v122->field_10;
        if (v124 == 0) {
            v126 = 0;
            v127 = v123;
        } else {
            uint64_t v128 = v1 - 0x228;
            *(uint64_t*)v128 = v121;
            *(uint64_t*)v91 = v124;
            v126 = 0;
            v129 = 0;
            v127 = v123;
            while (true) {
                uint64_t v130 = v1 - 0x268;
                *(uint64_t*)v130 = v125;
                uint64_t v131 = v1 - 0x270;
                *(uint64_t*)v131 = v126;
                uint64_t v132 = v1 - 0x230;
                *(uint64_t*)v132 = v127;
                uint64_t v133 = v1 - 0x240;
                *(uint64_t*)v133 = v129;
                uint64_t v134 = v1 - 0x1d8;
                *(uint64_t*)v134 = v123;
                uint64_t v135 = *(uint64_t*)v123;
                *(uint64_t*)v8 = v135;
                uint64_t v136 = *(uint64_t*)(v123 + 8);
                uint64_t v137 = v1 - 0x278;
                *(uint64_t*)v137 = v136;
                uint64_t v139;
                uint64_t v138 = runtime_mapaccess1_faststr(&g_8fd5a0, v121, v135, v136, v135, &rsi=v139) /* arguments inferred */;
                if (*(uint8_t*)v138 == 0) {
                    *(uint8_t*)runtime_mapassign_faststr(&g_8fd5a0, *(uint64_t*)v128, *(uint64_t*)v8, *(uint64_t*)v137, /*?*/ v139) /* arguments inferred */ = 1;
                    v140 = *(uint64_t*)v131;
                    v126 = v140 + 1;
                    v125 = *(uint64_t*)v130;
                    if (v125 < v126) {
                        uint64_t v141;
                        v127 = runtime_growslice(&g_8ec380, *(uint64_t*)v132, v140, v125, v126, &rbx=v141, &rcx=v125) /* arguments inferred */;
                        v126 = v141 + 1;
                        v140 = *(uint64_t*)v131;
                    } else {
                        v127 = *(uint64_t*)v132;
                    }
                    uint64_t v142 = v127 + (v140 << 4);
                    *(uint64_t*)(v142 + 8) = *(uint64_t*)v137;
                    if (g_e0ff30 != 0) {
                        v127 = runtime_gcWriteBarrierR8(v127, &rcx=v125, &rsi=v126) /* arguments inferred */;
                    } else {
                        *(uint64_t*)v142 = *(uint64_t*)v8;
                    }
                } else {
                    v125 = *(uint64_t*)v130;
                    v126 = *(uint64_t*)v131;
                    v127 = *(uint64_t*)v132;
                }
                v129 = *(uint64_t*)v133 + 1;
                if ((int64_t)*(uint64_t*)v91 <= v129) break;
                v123 = *(uint64_t*)v134 + 0x10;
                v121 = *(uint64_t*)v128;
            }
            v122 = (struct s_8bc560_5 *)*(uint64_t*)v46;
        }
        v122->field_8 = v126;
        v122->field_10 = v125;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierDX(/* unknown arguments */);
        } else {
            v122->field_0 = v127;
        }
    }
    uint64_t v143 = runtime_makemap_small(/* unknown arguments */);
    uint64_t v144 = v1 - 0x1d0;
    *(uint64_t*)v144 = v143;
    uint64_t *v145 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, v143, &g_94c153, 2) /* arguments inferred */;
    *v145 = (uint64_t)&g_8ea1c0;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierCX(v145) /* arguments inferred */;
    } else {
        v145[1] = (uint64_t)&g_d81128;
    }
    struct s_8bc560_6 *v146 = (struct s_8bc560_6 *)*(uint64_t*)v41;
    uint64_t v147 = runtime_convTstring(v146->field_0, v146->field_8, v146) /* arguments inferred */;
    uint64_t v148 = v1 - 0x1c8;
    *(uint64_t*)v148 = v147;
    uint64_t *v149 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v144, &g_94c540, 3) /* arguments inferred */;
    *v149 = (uint64_t)&g_8ec380;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v149) /* arguments inferred */;
    } else {
        v149[1] = *(uint64_t*)v148;
    }
    struct s_8bc560_7 *v150 = (struct s_8bc560_7 *)*(uint64_t*)v46;
    *(uint64_t*)v148 = runtime_convTslice(v150->field_0, v150->field_8, v150->field_10) /* arguments inferred */;
    uint64_t *v151 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v144, &g_94d2df, 5) /* arguments inferred */;
    *v151 = (uint64_t)&g_8e91c0;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierCX(v151) /* arguments inferred */;
    } else {
        v151[1] = *(uint64_t*)v148;
    }
    *(uint64_t*)v148 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v37)) /* arguments inferred */;
    uint64_t *v152 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v144, &g_94e123, 7) /* arguments inferred */;
    *v152 = (uint64_t)&g_8eba80;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v152) /* arguments inferred */;
    } else {
        v152[1] = *(uint64_t*)v148;
    }
    *(uint64_t*)v148 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v15 + 0x18)) /* arguments inferred */;
    uint64_t *v153 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v144, &g_94f665, 9) /* arguments inferred */;
    *v153 = (uint64_t)&g_8eba80;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v153) /* arguments inferred */;
    } else {
        v153[1] = *(uint64_t*)v148;
    }
    *(uint64_t*)v148 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v39)) /* arguments inferred */;
    uint64_t *v154 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v144, &g_94e409, 7) /* arguments inferred */;
    *v154 = (uint64_t)&g_8eba80;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v154) /* arguments inferred */;
    } else {
        v154[1] = *(uint64_t*)v148;
    }
    return main___gmServer__writeJSON(*(uint64_t*)v15, *(uint64_t*)v11, *(uint64_t*)v10, 0xc8, &g_8fd7e0, *(uint64_t*)v144) /* arguments inferred */;
}
