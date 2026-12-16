struct s_5225c0_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_5225c0_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_5225c0_3 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_5225c0_4 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_5225c0_5 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_5225c0_6 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_5225c0_7 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 76 calls with inferred arguments
uint64_t main_LoadConf(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    extern uint32_t g_6bb370;
    extern uint64_t g_666418, g_666410;
    uint8_t v91;
    uint64_t v8, v55, v57, v58, v73, v75, v76, v82, v83, v84, v85, v86, v87, v88, v90, v92, v107, v126, v128, v129, v135, v162, v163, v164, v166, v167, v173;
    int64_t v108;
    int64_t v137;
    uint64_t *v40;
    uint64_t *v56;
    uint64_t *v74;
    uint64_t *v127;
    uint64_t *v165;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rcx;
    uint64_t v5 = rbx;
    uint64_t v6 = rax;
    uint64_t v7 = rdi;
    while (true) {
        v8 = v1 - 0x300;
        if (v8 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v6;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v4;
        *(uint64_t*)(v1 + 0x20) = v7;
        runtime_morestack_noctxt(/* unknown arguments */);
        v6 = *(uint64_t*)(unknown_rsp_523640 + 8);
        v5 = *(uint64_t*)(unknown_rsp_523640 + 0x10);
        v4 = *(uint64_t*)(unknown_rsp_523640 + 0x18);
        v7 = *(uint64_t*)(unknown_rsp_523640 + 0x20);
        v1 = unknown_rsp_523640;
        v2 = unknown_r14_523640;
        v3 = unknown_rbp_523640;
    }
    uint64_t v9 = v1 - 8;
    *(uint64_t*)v9 = v3;
    *(uint64_t*)(v1 + 0x18) = v4;
    uint64_t v10 = v1 + 0x10;
    *(uint64_t*)v10 = v5;
    uint64_t v11 = v1 + 8;
    *(uint64_t*)v11 = v6;
    uint64_t v13;
    uint64_t v12;
    uint64_t v15;
    uint64_t v16;
    uint64_t v14 = main_parseINI(v4, v7, v4, v7, &rbx=v13, &rcx=v12, &rdi=v15, &rsi=v16) /* arguments inferred */;
    if (v16 != 0) return 0;
    uint64_t v17 = v1 - 0x2d0;
    *(uint64_t*)v17 = v14;
    uint64_t v18 = v1 - 0x2b0;
    *(uint64_t*)v18 = v13;
    uint64_t v19 = v1 - 0x318;
    *(uint64_t*)v19 = v12;
    uint64_t v20 = runtime_newobject(&g_552000, /*?*/ v13, /*?*/ v12, /*?*/ v15) /* arguments inferred */;
    *(uint64_t*)(v20 + 8) = *(uint64_t*)v10;
    if (g_6bb370 != 0) {
        v20 = runtime_gcWriteBarrierCX(v20) /* arguments inferred */;
    } else {
        *(uint64_t*)v20 = *(uint64_t*)v11;
    }
    uint64_t v21 = v1 - 0x2a0;
    *(uint64_t*)v21 = v20;
    *(uint64_t*)(v20 + 0x40) = 0x1388;
    uint64_t v22 = runtime_makemap_small(v20) /* arguments inferred */;
    if (g_6bb370 != 0) {
        runtime_gcWriteBarrier(v22) /* arguments inferred */;
    } else {
        *(uint64_t*)(*(uint64_t*)v21 + 0x38) = v22;
    }
    uint8_t v23;
    uint64_t v24 = runtime_mapaccess2_faststr(&g_53dc80, *(uint64_t*)v17, &g_55eda7, 8, &rbx=v23) /* arguments inferred */;
    if (v23 != 0) {
        uint64_t v25;
        uint64_t v27;
        struct s_5225c0_1 *v26 = (struct s_5225c0_1 *)runtime_mapaccess1_faststr(&g_53dd40, *(uint64_t*)v24, &g_55dde4, 4, &rcx=v25, &rdi=v27) /* arguments inferred */;
        uint64_t v28;
        uint64_t v29 = strings_TrimSpace(v26->field_0, v26->field_8, /*?*/ v25, /*?*/ v27, &rbx=v28) /* arguments inferred */;
        uint64_t *v30 = *(uint64_t **)v21;
        v30[3] = v28;
        if (g_6bb370 != 0) {
            runtime_gcWriteBarrier(v29) /* arguments inferred */;
        } else {
            v30[2] = v29;
        }
    }
    uint8_t v31;
    uint64_t v32 = runtime_mapaccess2_faststr(&g_53dc80, *(uint64_t*)v17, &g_55e9a0, 7, &rbx=v31) /* arguments inferred */;
    uint64_t v33 = *(uint64_t*)v32;
    if (v31 != 0) {
        uint64_t v34 = v1 - 0x2b8;
        *(uint64_t*)v34 = v33;
        struct s_5225c0_2 *v35 = (struct s_5225c0_2 *)runtime_mapaccess1_faststr(&g_53dd40, v33, &g_55eda7, 8) /* arguments inferred */;
        uint64_t v36;
        uint64_t v37 = strings_TrimSpace(v35->field_0, v35->field_8, &rbx=v36) /* arguments inferred */;
        if (v36 != 0) {
            uint64_t *v38 = *(uint64_t **)v21;
            v38[3] = v36;
            if (g_6bb370 != 0) {
                runtime_gcWriteBarrier(v37) /* arguments inferred */;
            } else {
                v38[2] = v37;
            }
        }
        struct s_5225c0_3 *v39 = (struct s_5225c0_3 *)runtime_mapaccess1_faststr(&g_53dd40, *(uint64_t*)v34, &g_55fb8b, 0xb) /* arguments inferred */;
        v32 = main_atoi(v39->field_0, v39->field_8, *(uint64_t*)(*(uint64_t*)v21 + 0x40)) /* arguments inferred */;
        v40 = *(uint64_t **)v21;
        v40[8] = v32;
    } else {
        v40 = *(uint64_t **)v21;
    }
    if (v40[3] == 0) {
        uint64_t v41;
        uint64_t v42 = tx2_internal_config_RegistryAddr(v32, &rbx=v41) /* arguments inferred */;
        v40 = *(uint64_t **)v21;
        v40[3] = v41;
        if (g_6bb370 != 0) {
            runtime_gcWriteBarrier(v42) /* arguments inferred */;
        } else {
            v40[2] = v42;
        }
    }
    uint64_t v43 = v1 - 0x258;
    *(uint128_t*)v43 = unknown_xmm15_522735;
    uint64_t v44 = v1 - 0x248;
    *(uint64_t*)v44 = 0;
    *(uint64_t*)v43 = (uint64_t)main_LoadConf_func1 /* 0x5237a0 */;
    *(uint64_t*)(v1 - 0x250) = *(uint64_t*)v17;
    *(uint64_t*)v44 = (uint64_t)v40;
    uint64_t v45 = *(uint64_t*)v43;
    ((uint64_t (*)())v45)(&g_55e168, 5, &g_55e168, 5, *(uint64_t*)v17, v45) /* arguments inferred */;
    uint64_t v46 = *(uint64_t*)v43;
    ((uint64_t (*)())v46)(&g_55dea0, 4, &g_55dea0, 4, v46) /* arguments inferred */;
    uint64_t v47 = *(uint64_t*)v43;
    uint64_t v48;
    ((uint64_t (*)())v47)(&g_55de9c, 4, &g_55de9c, 4, v47, &rsi=v48) /* arguments inferred */;
    if (*(uint64_t*)runtime_mapaccess1_faststr(&g_53dc80, *(uint64_t*)v17, &g_55de9c, 4, /*?*/ v48) /* arguments inferred */ == 0) {
        uint64_t v49 = v1 - 0x240;
        *(uint128_t*)v49 = unknown_xmm15_5228f2;
        uint64_t v50 = v1 - 0x230;
        *(uint128_t*)v50 = unknown_xmm15_5228f2;
        *(uint64_t*)v49 = (uint64_t)&g_55db34;
        *(uint64_t*)(v1 - 0x238) = 3;
        *(uint64_t*)v50 = (uint64_t)&g_55fba1;
        *(uint64_t*)(v1 - 0x228) = 0xb;
        uint64_t v51 = path_filepath_Join(v49, 2, 2) /* arguments inferred */;
        uint64_t v52 = v1 - 0xb8;
        uint64_t v53 = v1 - 0x390;
        *(uint64_t*)v53 = v9;
        uint64_t v54;
        v55 = sub_462030(v51, &rbx=v54) /* arguments inferred */;
        v9 = *(uint64_t*)v53;
        *(uint64_t*)v52 = (uint64_t)&g_55de9c;
        *(uint64_t*)(v1 - 0xb0) = 4;
        *(uint64_t*)(v1 - 0xa8) = v55;
        *(uint64_t*)(v1 - 0xa0) = v54;
        *(uint8_t*)(v1 - 0x80) = 6;
        v56 = *(uint64_t **)v21;
        v57 = v56[5];
        v58 = v56[4];
        uint64_t v59 = v56[6];
        uint64_t v60 = v57 + 1;
        if (v59 < v60) {
            uint64_t v61;
            v58 = runtime_growslice(&g_552100, v58, v57, v59, v60, &rbx=v57, &rcx=v61) /* arguments inferred */;
            v56 = *(uint64_t **)v21;
            v56[6] = v61;
            if (g_6bb370 != 0) {
                runtime_gcWriteBarrier(v58) /* arguments inferred */;
            } else {
                v56[4] = v58;
            }
            v55 = v58;
        }
        v56[5] = v57 + 1;
        uint64_t v62 = v58 + ((v57 + v57 * 4) << 4);
        if (g_6bb370 != 0) {
            runtime_typedmemmove(&g_552100, v62, v52, v62) /* arguments inferred */;
        } else {
            *(uint64_t*)v53 = v9;
            sub_46239a(v55, v58) /* arguments inferred */;
            v9 = *(uint64_t*)v53;
        }
    }
    uint64_t v63 = *(uint64_t*)v43;
    uint64_t v64;
    ((uint64_t (*)())v63)(&g_55dfa0, 4, &g_55dfa0, 4, v63, &rsi=v64) /* arguments inferred */;
    uint64_t v66;
    uint64_t v65 = runtime_mapaccess1_faststr(&g_53dc80, *(uint64_t*)v17, &g_55dfa0, 4, /*?*/ v64, &r11=v66) /* arguments inferred */;
    if (*(uint64_t*)v65 == 0) {
        uint64_t v67 = v1 - 0x240;
        *(uint128_t*)v67 = unknown_xmm15_522ab3;
        uint64_t v68 = v1 - 0x230;
        *(uint128_t*)v68 = unknown_xmm15_522ab3;
        *(uint64_t*)v67 = (uint64_t)&g_55db34;
        *(uint64_t*)(v1 - 0x238) = 3;
        *(uint64_t*)v68 = (uint64_t)&g_55fbac;
        *(uint64_t*)(v1 - 0x228) = 0xb;
        uint64_t v69 = path_filepath_Join(v67, 2, 2, &r11=v66) /* arguments inferred */;
        uint64_t v70 = v1 - 0x108;
        uint64_t v71 = v1 - 0x390;
        *(uint64_t*)v71 = v9;
        uint64_t v72;
        v73 = sub_462030(v69, &rbx=v72) /* arguments inferred */;
        v9 = *(uint64_t*)v71;
        *(uint64_t*)v70 = (uint64_t)&g_55dfa0;
        *(uint64_t*)(v1 - 0x100) = 4;
        *(uint64_t*)(v1 - 0xf8) = v73;
        *(uint64_t*)(v1 - 0xf0) = v72;
        *(uint8_t*)(v1 - 0xd0) = 7;
        v74 = *(uint64_t **)v21;
        v75 = v74[5];
        v76 = v74[4];
        uint64_t v77 = v74[6];
        uint64_t v78 = v75 + 1;
        if (v77 < v78) {
            uint64_t v79;
            v76 = runtime_growslice(&g_552100, v76, v75, v77, v78, &rbx=v75, &rcx=v79, &r11=v66) /* arguments inferred */;
            v74 = *(uint64_t **)v21;
            v74[6] = v79;
            if (g_6bb370 != 0) {
                runtime_gcWriteBarrier(v76) /* arguments inferred */;
            } else {
                v74[4] = v76;
            }
            v73 = v76;
        }
        v74[5] = v75 + 1;
        uint64_t v80 = v76 + ((v75 + v75 * 4) << 4);
        if (g_6bb370 != 0) {
            runtime_typedmemmove(&g_552100, v80, v70, v80, &r11=v66) /* arguments inferred */;
        } else {
            *(uint64_t*)v71 = v9;
            sub_46239a(v73, v76) /* arguments inferred */;
            v9 = *(uint64_t*)v71;
        }
    }
    uint64_t v81 = *(uint64_t*)v19;
    if (v81 == 0) {
        v82 = 0;
        v83 = 0;
        v84 = 0;
    } else {
        v85 = *(uint64_t*)v18;
        v83 = 0;
        v86 = 0;
        v82 = 0;
        v84 = 0;
        while (true) {
            v87 = *(uint64_t*)v85;
            v88 = *(uint64_t*)(v85 + 8);
            bool v89 = (int64_t)v88 < 4;
            v90 = (v89) ? 0 : (v66 & 0xffffffffffffff00) | (*(uint32_t*)v87 == 0x3a70616d);
            if ((uint8_t)v90 == 0) {
                v91 = (v89) ? 0 : (v90 & 0xffffffffffffff00) | (*(uint32_t*)v87 == 0x2e70616d);
            } else {
                v91 = 1;
            }
            if (v91 != 0) {
                v92 = v84 + 1;
                if (v83 < v92) {
                    uint64_t v93 = v1 - 0x2e0;
                    *(uint64_t*)v93 = v86;
                    uint64_t v94 = v1 - 0x298;
                    *(uint64_t*)v94 = v85;
                    uint64_t v95 = v1 - 0x320;
                    *(uint64_t*)v95 = v88;
                    uint64_t v96 = v1 - 0x2c0;
                    *(uint64_t*)v96 = v87;
                    uint64_t v97 = v1 - 0x310;
                    *(uint64_t*)v97 = v84;
                    uint64_t v98;
                    v82 = runtime_growslice(&g_537260, &rbx=v98, &rcx=v83) /* arguments inferred */;
                    v92 = v98 + 1;
                    v85 = *(uint64_t*)v94;
                    v84 = *(uint64_t*)v97;
                    v81 = *(uint64_t*)v19;
                    v87 = *(uint64_t*)v96;
                    v88 = *(uint64_t*)v95;
                    v86 = *(uint64_t*)v93;
                }
                uint64_t v99 = v82 + (v84 << 4);
                *(uint64_t*)(v99 + 8) = v88;
                if (g_6bb370 != 0) {
                    v86 = runtime_gcWriteBarrierR9(v86, v85, &rbx=v85, &rcx=v83, &rsi=v82, &r8=v81, &r11=v84) /* arguments inferred */;
                } else {
                    *(uint64_t*)v99 = v87;
                    v84 = v92;
                }
            }
            v86 = v86 + 1;
            if ((int64_t)v81 <= (int64_t)v86) break;
            v85 = v85 + 0x10;
            v66 = v84;
        }
    }
    uint64_t v100 = v1 - 0x310;
    *(uint64_t*)v100 = v84;
    uint64_t v101 = v1 - 0x2a8;
    *(uint64_t*)v101 = v82;
    uint64_t v102 = v1 - 0x308;
    *(uint64_t*)v102 = v83;
    uint64_t v103 = runtime_convTslice(/* unknown arguments */);
    uint64_t v104 = v1 - 0x220;
    *(uint128_t*)v104 = unknown_xmm15_522c94;
    uint64_t v105 = v1 - 0x218;
    *(uint128_t*)v105 = unknown_xmm15_522c94;
    uint64_t v106 = v1 - 0x208;
    *(uint128_t*)v106 = unknown_xmm15_522c94;
    *(uint64_t*)v104 = (uint64_t)main_LoadConf_func2 /* 0x523660 */;
    *(uint64_t*)v105 = *(uint64_t*)v17;
    *(uint64_t*)(v1 - 0x210) = *(uint64_t*)v101;
    *(uint64_t*)v106 = *(uint64_t*)v100;
    *(uint64_t*)(v1 - 0x200) = *(uint64_t*)v102;
    sort_Slice(&g_535820, v103, v104, *(uint64_t*)v100, *(uint64_t*)v101, *(uint64_t*)v102) /* arguments inferred */;
    if (*(uint64_t*)v100 != 0) {
        v107 = *(uint64_t*)v101;
        v108 = 0;
        while (true) {
            uint64_t v109 = v1 - 0x2e0;
            *(uint64_t*)v109 = v108;
            uint64_t v110 = v1 - 0x298;
            *(uint64_t*)v110 = v107;
            uint64_t v111 = *(uint64_t*)v107;
            *(uint64_t*)(v1 - 0x2c8) = v111;
            uint64_t v112 = *(uint64_t*)(v107 + 8);
            *(uint64_t*)(v1 - 0x328) = v112;
            uint64_t v113 = runtime_mapaccess1_faststr(&g_53dc80, *(uint64_t*)v17, v111, v112) /* arguments inferred */;
            struct s_5225c0_4 *v114 = (struct s_5225c0_4 *)runtime_mapaccess1_faststr(&g_53dd40, *(uint64_t*)v113, &g_55e2b7, 5) /* arguments inferred */;
            uint64_t v115 = strings_TrimSpace(v114->field_0, v114->field_8) /* arguments inferred */;
            uint64_t v116 = runtime_concatstring2(0, &g_55def4, 4, v115) /* arguments inferred */;
            ((uint64_t (*)())*(uint64_t*)v43)(v116) /* arguments inferred */;
            v108 = *(uint64_t*)v109 + 1;
            if ((int64_t)*(uint64_t*)v100 <= v108) break;
            v107 = *(uint64_t*)v110 + 0x10;
        }
    }
    uint64_t v117 = *(uint64_t*)v43;
    ((uint64_t (*)())v117)(&g_55de48, 4, &g_55de48, 4, v117) /* arguments inferred */;
    uint64_t v118 = *(uint64_t*)v43;
    uint64_t v119;
    ((uint64_t (*)())v118)(&g_55d857, 2, &g_55d857, 2, v118, &rsi=v119) /* arguments inferred */;
    if (*(uint64_t*)runtime_mapaccess1_faststr(&g_53dc80, *(uint64_t*)v17, &g_55d857, 2, /*?*/ v119) /* arguments inferred */ == 0) {
        uint64_t v120 = v1 - 0x240;
        *(uint128_t*)v120 = unknown_xmm15_522d90;
        uint64_t v121 = v1 - 0x230;
        *(uint128_t*)v121 = unknown_xmm15_522d90;
        *(uint64_t*)v120 = (uint64_t)&g_55db34;
        *(uint64_t*)(v1 - 0x238) = 3;
        *(uint64_t*)v121 = (uint64_t)&g_55f1f3;
        *(uint64_t*)(v1 - 0x228) = 9;
        uint64_t v122 = path_filepath_Join(v120, 2, 2) /* arguments inferred */;
        uint64_t v123 = v1 - 0x158;
        uint64_t v124 = v1 - 0x390;
        *(uint64_t*)v124 = v9;
        uint64_t v125;
        v126 = sub_462030(v122, &rbx=v125) /* arguments inferred */;
        v9 = *(uint64_t*)v124;
        *(uint64_t*)v123 = (uint64_t)&g_55d857;
        *(uint64_t*)(v1 - 0x150) = 2;
        *(uint64_t*)(v1 - 0x148) = v126;
        *(uint64_t*)(v1 - 0x140) = v125;
        *(uint8_t*)(v1 - 0x120) = 5;
        v127 = *(uint64_t **)v21;
        v128 = v127[5];
        v129 = v127[4];
        uint64_t v130 = v127[6];
        uint64_t v131 = v128 + 1;
        if (v130 < v131) {
            uint64_t v132;
            v129 = runtime_growslice(&g_552100, v129, v128, v130, v131, &rbx=v128, &rcx=v132) /* arguments inferred */;
            v127 = *(uint64_t **)v21;
            v127[6] = v132;
            if (g_6bb370 != 0) {
                runtime_gcWriteBarrier(v129) /* arguments inferred */;
            } else {
                v127[4] = v129;
            }
            v126 = v129;
        }
        v127[5] = v128 + 1;
        uint64_t v133 = v129 + ((v128 + v128 * 4) << 4);
        if (g_6bb370 != 0) {
            runtime_typedmemmove(&g_552100, v133, v123, v133) /* arguments inferred */;
        } else {
            *(uint64_t*)v124 = v9;
            sub_46239a(v126, v129) /* arguments inferred */;
            v9 = *(uint64_t*)v124;
        }
    }
    uint64_t v134 = *(uint64_t*)v43;
    ((uint64_t (*)())v134)(&g_55e98b, 7, &g_55e98b, 7, v134) /* arguments inferred */;
    if (*(uint64_t*)v100 == 0) {
        v135 = g_666410;
        if (g_666418 != 0) {
            uint64_t v136 = v1 - 0x338;
            *(uint64_t*)v136 = g_666418;
            v137 = 0;
            while (true) {
                uint64_t v138 = v1 - 0x2e0;
                *(uint64_t*)v138 = v137;
                uint64_t v139 = v1 - 0x270;
                *(uint64_t*)v139 = v135;
                uint64_t v140 = *(uint64_t*)(v135 + 8);
                uint64_t v141 = v1 - 0x278;
                *(uint64_t*)v141 = v140;
                uint64_t v142 = v1 - 0x2e8;
                *(uint64_t*)v142 = *(uint64_t*)(v135 + 0x10);
                uint32_t v143 = *(uint32_t*)v135;
                uint64_t v144 = v1 - 0x33c;
                *(uint32_t*)v144 = v143;
                uint64_t v145 = v1 - 0x268;
                *(uint128_t*)v145 = unknown_xmm15_522f1c;
                uint64_t v146 = runtime_convT32(v143, v143, v140) /* arguments inferred */;
                *(uint64_t*)v145 = 0x537360;
                *(uint64_t*)(v1 - 0x260) = v146;
                uint64_t v147;
                uint64_t v148 = fmt_Sprintf(0x55e640, 6, v145, 1, 1, &rbx=v147) /* arguments inferred */;
                uint64_t v149 = v1 - 0x280;
                *(uint64_t*)v149 = v148;
                uint64_t v150 = v1 - 0x2f0;
                *(uint64_t*)v150 = v147;
                uint64_t v151 = v1 - 0x240;
                *(uint128_t*)v151 = unknown_xmm15_523180;
                uint64_t v152 = v1 - 0x230;
                *(uint128_t*)v152 = unknown_xmm15_523180;
                *(uint64_t*)v151 = 0x55db34;
                *(uint64_t*)(v1 - 0x238) = 3;
                *(uint64_t*)v152 = 0x55f667;
                *(uint64_t*)(v1 - 0x228) = 0xa;
                uint64_t v153;
                uint64_t v154 = path_filepath_Join(v151, 2, 2, &rbx=v153) /* arguments inferred */;
                uint64_t v155 = v1 - 0x288;
                *(uint64_t*)v155 = v154;
                uint64_t v156 = v1 - 0x2f8;
                *(uint64_t*)v156 = v153;
                uint64_t v157;
                uint64_t v158 = strconv_FormatUint(*(uint32_t*)v144, 0xa, &rbx=v157) /* arguments inferred */;
                uint64_t v159 = v1 - 0x290;
                *(uint64_t*)v159 = v158;
                *(uint64_t*)v8 = v157;
                uint64_t v160 = v1 - 0x1a8;
                uint64_t v161 = v1 - 0x390;
                *(uint64_t*)v161 = v9;
                sub_46239a(v158) /* arguments inferred */;
                v9 = *(uint64_t*)v161;
                *(uint64_t*)v160 = *(uint64_t*)v149;
                *(uint64_t*)(v1 - 0x1a0) = *(uint64_t*)v150;
                *(uint64_t*)(v1 - 0x198) = *(uint64_t*)v155;
                *(uint64_t*)(v1 - 0x190) = *(uint64_t*)v156;
                v162 = runtime_newobject(0x538580) /* arguments inferred */;
                *(uint64_t*)(v162 + 8) = 7;
                *(uint64_t*)v162 = 0x55e7e0;
                *(uint64_t*)(v162 + 0x18) = *(uint64_t*)v8;
                if (g_6bb370 != 0) {
                    v162 = runtime_gcWriteBarrierDX(v162) /* arguments inferred */;
                } else {
                    *(uint64_t*)(v162 + 0x10) = *(uint64_t*)v159;
                }
                *(uint64_t*)(v162 + 0x28) = 6;
                *(uint64_t*)(v162 + 0x20) = 0x55e3ac;
                v163 = *(uint64_t*)v142;
                *(uint64_t*)(v162 + 0x38) = v163;
                if (g_6bb370 != 0) {
                    v162 = runtime_gcWriteBarrierR8(v162, &r8=v164) /* arguments inferred */;
                    v163 = unknown_rdx_523327;
                } else {
                    v164 = *(uint64_t*)v141;
                    *(uint64_t*)(v162 + 0x30) = v164;
                }
                *(uint64_t*)(v1 - 0x188) = v162;
                *(uint64_t*)(v1 - 0x180) = 4;
                *(uint64_t*)(v1 - 0x178) = 4;
                *(uint32_t*)(v1 - 0x16c) = *(uint32_t*)v144;
                *(uint64_t*)(v1 - 0x168) = v164;
                *(uint64_t*)(v1 - 0x160) = v163;
                v165 = *(uint64_t **)v21;
                v166 = v165[5];
                v167 = v165[4];
                uint64_t v168 = v165[6];
                uint64_t v169 = v166 + 1;
                if (v168 < v169) {
                    uint64_t v170;
                    v167 = runtime_growslice(0x552100, v167, v166, v168, v169, &rbx=v166, &rcx=v170) /* arguments inferred */;
                    v165 = *(uint64_t **)v21;
                    v165[6] = v170;
                    if (g_6bb370 != 0) {
                        runtime_gcWriteBarrier(v167) /* arguments inferred */;
                    } else {
                        v165[4] = v167;
                    }
                    v162 = v167;
                }
                v165[5] = v166 + 1;
                uint64_t v171 = v167 + ((v166 + v166 * 4) << 4);
                if (g_6bb370 != 0) {
                    runtime_typedmemmove(0x552100, v171, v160, v171) /* arguments inferred */;
                } else {
                    *(uint64_t*)v161 = v9;
                    sub_46239a(v162, v167) /* arguments inferred */;
                    v9 = *(uint64_t*)v161;
                }
                v137 = *(uint64_t*)v138 + 1;
                if ((int64_t)*(uint64_t*)v136 <= v137) break;
                v135 = *(uint64_t*)v139 + 0x20;
            }
        }
    }
    uint64_t v172 = *(uint64_t*)(*(uint64_t*)v21 + 0x28);
    if (v172 != 0) {
        v173 = 0;
        while (true) {
            *(uint64_t*)(v1 - 0x390) = v9;
            uint64_t v174 = sub_46239a(v173) /* arguments inferred */;
            v9 = *(uint64_t*)(v1 - 0x390);
            if (*(uint8_t*)(v1 - 0x1c0) == 4) {
                uint64_t v175;
                uint64_t v176 = tx2_internal_config_DBAddr(v174, &rbx=v175) /* arguments inferred */;
                uint64_t *v177 = *(uint64_t **)v21;
                v177[0xa] = v175;
                if (g_6bb370 != 0) {
                    runtime_gcWriteBarrier(v176) /* arguments inferred */;
                    break;
                }
                v177[9] = v176;
                break;
            }
            v173 = v174 + 1;
            if ((int64_t)v172 <= (int64_t)v173) break;
        }
    }
    uint8_t v178;
    uint64_t v179 = runtime_mapaccess2_faststr(0x53dc80, *(uint64_t*)v17, 0x55db4f, 3, &rbx=v178) /* arguments inferred */;
    uint64_t v180 = *(uint64_t*)v179;
    if (v178 == 0) return *(uint64_t*)v21;
    uint64_t v181 = v1 - 0x68;
    *(uint64_t*)(v1 - 0x390) = v9;
    sub_46202b(v179) /* arguments inferred */;
    runtime_mapiterinit(0x53dd40, v180, v181) /* arguments inferred */;
    while (true) {
        struct s_5225c0_5 *v182 = (struct s_5225c0_5 *)*(uint64_t*)v181;
        if (v182 == 0) break;
        struct s_5225c0_6 *v183 = (struct s_5225c0_6 *)*(uint64_t*)(v1 - 0x60);
        uint64_t v184 = v183->field_0;
        uint64_t v185 = v1 - 0x2d8;
        *(uint64_t*)v185 = v184;
        uint64_t v186 = v1 - 0x330;
        uint64_t v187 = v182->field_0;
        uint64_t v188 = v182->field_8;
        *(uint64_t*)v186 = v183->field_8;
        uint64_t *v189 = *(uint64_t **)v21;
        struct s_5225c0_7 *v190 = (struct s_5225c0_7 *)runtime_mapassign_faststr(0x53dd40, v189[7], v187, v188, v189, v184) /* arguments inferred */;
        v190->field_8 = *(uint64_t*)v186;
        if (g_6bb370 != 0) {
            runtime_gcWriteBarrierCX(v190) /* arguments inferred */;
        } else {
            v190->field_0 = *(uint64_t*)v185;
        }
        runtime_mapiternext(v181) /* arguments inferred */;
    }
    return *(uint64_t*)v21;
}
