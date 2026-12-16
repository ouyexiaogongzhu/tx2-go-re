struct s_aeb640_1 {
    uint8_t pad_0[0x10];
    uint64_t field_10;
    uint64_t field_18;
};
struct s_aeb640_2 {
    uint64_t field_0;
    uint8_t pad_8[0x10];
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint8_t pad_30[8];
    uint64_t field_38;
};
// assumes: go_internal_amd64 at 182 calls with inferred arguments; 2 stores overwritten before any read not shown
uint64_t main_main() {
    extern uint8_t g_17256c1;
    extern uint32_t g_1726780;
    extern uint64_t g_16cea38, g_16cea30, g_16cea40, g_16cc6e8, g_16cc6d8, g_1725df8, g_1725bf8, g_16b3e08, g_16b3e00, g_16ce1c0, g_16ce1c8, g_16b3de0, g_16b3de8, g_16ce0d0, g_16ce0d8, g_16ce1d0, g_16ce1d8, g_1725d88, g_16b3c50, g_16b3c58;
    uint8_t v264, v308, v359, v372, v373, v384;
    uint64_t v33, v34, v35, v36, v37, v38, v39, v40, v41, v43, v44, v45, v49, v50, v104, v111, v161, v210, v224, v225, v244, v273, v362, v363, v369, v370, v374;
    flags_t v364;
    uint64_t *v145;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint128_t v4 = xmm15;
    while (v1 - 0x488 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_aedf60;
        v2 = unknown_r14_aedf60;
        v3 = unknown_rbp_aedf60;
        v4 = unknown_xmm15_aedf60;
    }
    uint64_t v5 = v1 - 0x508;
    uint64_t v6 = v1 - 8;
    *(uint64_t*)v6 = v3;
    uint64_t v7 = v1 - 0x38;
    *(uint128_t*)v7 = v4;
    uint64_t v8 = v1 - 0x28;
    *(uint128_t*)v8 = v4;
    uint64_t v9 = v1 - 0x18;
    *(uint128_t*)v9 = v4;
    uint64_t v10 = v1 - 0x475;
    *(uint8_t*)v10 = 0;
    uint64_t v11 = tx2_internal_console_Enable(/* unknown arguments */);
    uint64_t v12 = v1 - 0x10;
    *(uint64_t*)v12 = v11;
    *(uint8_t*)v10 = 1;
    tx2_internal_console_StartDisclaimer(v11) /* arguments inferred */;
    uint64_t v13 = g_16cea38;
    uint64_t v14 = g_16cea30;
    uint64_t v15 = g_16cea40;
    if (v13 < 1) {
        runtime_panicSliceB(1) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v16 = v1 - 0x448;
    *(uint64_t*)v16 = 0;
    uint64_t v17 = v15 - 1;
    uint64_t v18 = v1 - 0x418;
    *(uint64_t*)v18 = v17;
    uint64_t v19 = ((uint32_t)(uint64_t)((int64_t)(0 - v17) >> 63) & 0x10) + v14;
    uint64_t v20 = v1 - 0x2f8;
    *(uint64_t*)v20 = v19;
    uint64_t v21 = v13 - 1;
    uint64_t v22 = v1 - 0x420;
    *(uint64_t*)v22 = v21;
    uint64_t v23 = 0;
    uint32_t v24 = 1;
    uint64_t v25 = 0;
    uint64_t v26 = 0;
    uint64_t v27 = 0;
    uint64_t v28 = 0;
    uint8_t v29 = 0;
    uint64_t v30 = 1;
    uint64_t v31 = 0;
    uint64_t v32 = 0;
    while (true) {
        v33 = v1 - 0x2f0;
        *(uint64_t*)v33 = v32;
        v34 = v1 - 0x410;
        *(uint64_t*)v34 = v23;
        v35 = v1 - 0x458;
        *(uint64_t*)v35 = v26;
        v36 = v1 - 0x460;
        *(uint64_t*)v36 = v27;
        v37 = v1 - 0x47a;
        *(uint8_t*)v37 = v28;
        v38 = v1 - 0x474;
        *(uint32_t*)v38 = v24;
        v39 = v1 - 0x479;
        *(uint8_t*)v39 = v30;
        v40 = v1 - 0x478;
        *(uint8_t*)v40 = v29;
        v41 = *(uint64_t*)v16;
        if ((int64_t)v41 >= (int64_t)v21) break;
        if (v41 >= v21) {
            runtime_panicIndex(v41, v26, v21, v28, v27, v19, v17, v41, v30) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v42 = v19 + (v41 << 4);
        v43 = *(uint64_t*)v42;
        v44 = *(uint64_t*)(v42 + 8);
        v45 = v1 - 0x130;
        *(uint128_t*)v45 = unknown_xmm15_aeb6a1;
        uint64_t v46 = v1 - 0x128;
        *(uint128_t*)v46 = unknown_xmm15_aeb6a1;
        uint64_t v47 = v1 - 0x118;
        *(uint128_t*)v47 = unknown_xmm15_aeb6a1;
        uint64_t v48 = v1 - 0x108;
        *(uint128_t*)v48 = unknown_xmm15_aeb6a1;
        *(uint64_t*)v45 = (uint64_t)main_main_func1 /* 0xaefce0 */;
        *(uint64_t*)v46 = v16;
        *(uint64_t*)(v1 - 0x120) = v19;
        *(uint64_t*)v47 = v21;
        *(uint64_t*)(v1 - 0x110) = v17;
        *(uint64_t*)v48 = v43;
        *(uint64_t*)(v1 - 0x100) = v44;
        if (v44 == 2 && *(uint16_t*)v43 == 0x682d) {
            v49 = v1 - 0x240;
            *(uint128_t*)v49 = unknown_xmm15_aeb6a1;
            *(uint64_t*)v49 = (uint64_t)&g_b27800;
            *(uint64_t*)(v1 - 0x238) = (uint64_t)&g_da2330;
            v50 = fmt_Fprint(&g_da39a0, g_16cc6e8, v49, 1, 1, v19, v17, v44, v43) /* arguments inferred */;
            *(uint8_t*)v10 = 0;
            return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v12))(v50) /* arguments inferred */;
        }
        if (v44 == 6 && *(uint32_t*)v43 == 0x65682d2d && *(uint16_t*)(v43 + 4) == 0x706c) {
            v49 = v1 - 0x240;
            *(uint128_t*)v49 = unknown_xmm15_aeb6a1;
            *(uint64_t*)v49 = (uint64_t)&g_b27800;
            *(uint64_t*)(v1 - 0x238) = (uint64_t)&g_da2330;
            v50 = fmt_Fprint(&g_da39a0, g_16cc6e8, v49, 1, 1, v19, v17, v44, v43) /* arguments inferred */;
            *(uint8_t*)v10 = 0;
            return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v12))(v50) /* arguments inferred */;
        }
        if (v44 != 7) {
        L_aeb88b:
            if (v44 != 9) goto L_aeb8cf;
            if (*(uint64_t*)v43 != 0x7474682d6f6e2d2d) goto L_aeb8cf;
            if (*(uint8_t*)(v43 + 8) != 0x70) goto L_aeb8cf;
            v30 = *(uint8_t*)v39;
            v29 = 1;
        } else if (*(uint32_t*)v43 != 0x75712d2d) {
            goto L_aeb88b;
        } else if (*(uint16_t*)(v43 + 4) != 0x6569) {
            goto L_aeb88b;
        } else if (*(uint8_t*)(v43 + 6) != 0x74) {
            goto L_aeb88b;
        } else {
            v29 = *(uint8_t*)v40;
            v30 = *(uint8_t*)v39;
            v28 = 1;
        }
    L_aeb727:
        *(uint64_t*)v16 = *(uint64_t*)v16 + 1;
        v23 = *(uint64_t*)v34;
    }
    if (v25 == 0) {
        uint64_t v55;
        uint64_t v52;
        uint64_t v57;
        uint64_t v56;
        uint64_t v53;
        uint64_t v54;
        uint64_t v58;
        uint64_t v59;
        uint64_t v51 = os_Getenv(&g_bba0f3, 0xc, v21, v28, v27, v19, v17, v41, v30, &rbx=v55, &rcx=v52, &rdi=v57, &rsi=v56, &r8=v53, &r9=v54, &r10=v58, &r11=v59) /* arguments inferred */;
        v31 = strings_TrimSpace(v51, /*?*/ v55, /*?*/ v52, /*?*/ v57, /*?*/ v56, /*?*/ v53, /*?*/ v54, /*?*/ v58, /*?*/ v59, &rbx=v25) /* arguments inferred */;
    }
    uint64_t v60 = v1 - 0x468;
    *(uint64_t*)v60 = v25;
    uint64_t v61 = v1 - 0x348;
    *(uint64_t*)v61 = v31;
    uint64_t v63;
    uint64_t v62 = tx2_internal_config_ValidateExternalIP(&g_bb7fd6, 0xa, v31, &rbx=v63) /* arguments inferred */;
    bool v64 = v62 == 0;
    if (!v64) {
        uint64_t v65 = v1 - 0x1e8;
        *(uint128_t*)v65 = unknown_xmm15_aec672;
        uint64_t v66 = v1 - 0x1d8;
        *(uint128_t*)v66 = unknown_xmm15_aec672;
        *(uint64_t*)v65 = (uint64_t)&g_b27800;
        *(uint64_t*)(v1 - 0x1e0) = (uint64_t)&g_da2340;
        if (!v64) v62 = *(uint64_t*)(v62 + 8);
        *(uint64_t*)v66 = v62;
        *(uint64_t*)(v1 - 0x1d0) = v63;
        uint64_t v69;
        uint64_t v67;
        uint64_t v71;
        uint64_t v70;
        uint64_t v68;
        fmt_Fprintln(&g_da39a0, g_16cc6d8, v65, 2, 2, (uint64_t)&g_da2340, &rbx=v69, &rcx=v67, &rdi=v71, &rsi=v70, &r8=v68) /* arguments inferred */;
        tx2_internal_console_Exit(2, /*?*/ v69, /*?*/ v67, /*?*/ v71, /*?*/ v70, /*?*/ v68) /* arguments inferred */;
    }
    uint64_t v73;
    uint64_t v72 = tx2_internal_config_ValidateExternalIP(&g_bbbf94, 0xe, *(uint64_t*)v33, *(uint64_t*)v34, &rbx=v73) /* arguments inferred */;
    bool v74 = v72 == 0;
    if (!v74) {
        uint64_t v75 = v1 - 0x1e8;
        *(uint128_t*)v75 = unknown_xmm15_aec70b;
        uint64_t v76 = v1 - 0x1d8;
        *(uint128_t*)v76 = unknown_xmm15_aec70b;
        *(uint64_t*)v75 = (uint64_t)&g_b27800;
        *(uint64_t*)(v1 - 0x1e0) = (uint64_t)&g_da2340;
        if (!v74) v72 = *(uint64_t*)(v72 + 8);
        *(uint64_t*)v76 = v72;
        *(uint64_t*)(v1 - 0x1d0) = v73;
        uint64_t v79;
        uint64_t v77;
        uint64_t v81;
        uint64_t v80;
        uint64_t v78;
        fmt_Fprintln(&g_da39a0, g_16cc6d8, v75, 2, 2, (uint64_t)&g_da2340, &rbx=v79, &rcx=v77, &rdi=v81, &rsi=v80, &r8=v78) /* arguments inferred */;
        v72 = tx2_internal_console_Exit(2, /*?*/ v79, /*?*/ v77, /*?*/ v81, /*?*/ v80, /*?*/ v78) /* arguments inferred */;
    }
    uint64_t v84;
    uint64_t v83;
    uint64_t v82 = tx2_internal_config_LoadPorts(v72, &rbx=v84, &rcx=v83) /* arguments inferred */;
    bool v85 = v84 == 0;
    if (!v85) {
        uint64_t v86 = v1 - 0x230;
        *(uint128_t*)v86 = unknown_xmm15_aec788;
        if (!v85) v84 = *(uint64_t*)(v84 + 8);
        *(uint64_t*)v86 = v84;
        *(uint64_t*)(v1 - 0x228) = v83;
        uint64_t v90;
        uint64_t v87;
        uint64_t v92;
        uint64_t v91;
        uint64_t v88;
        uint64_t v89;
        fmt_Fprintf(&g_da39a0, g_16cc6d8, &g_bd67d2, 0x1f, v86, 1, 1, &rbx=v90, &rcx=v87, &rdi=v92, &rsi=v91, &r8=v88, &r9=v89) /* arguments inferred */;
        v82 = tx2_internal_console_Exit(1, /*?*/ v90, /*?*/ v87, /*?*/ v92, /*?*/ v91, /*?*/ v88, /*?*/ v89) /* arguments inferred */;
    }
    uint64_t v94;
    uint64_t v93 = tx2_internal_config_LoadAccountXML(v82, &rbx=v94) /* arguments inferred */;
    bool v95 = v93 == 0;
    if (!v95) {
        uint64_t v96 = v1 - 0x230;
        *(uint128_t*)v96 = unknown_xmm15_aec7ef;
        if (!v95) v93 = *(uint64_t*)(v93 + 8);
        *(uint64_t*)v96 = v93;
        *(uint64_t*)(v1 - 0x228) = v94;
        uint64_t v100;
        uint64_t v97;
        uint64_t v102;
        uint64_t v101;
        uint64_t v98;
        uint64_t v99;
        fmt_Fprintf(&g_da39a0, g_16cc6d8, &g_bdccf3, 0x25, v96, 1, 1, &rbx=v100, &rcx=v97, &rdi=v102, &rsi=v101, &r8=v98, &r9=v99) /* arguments inferred */;
        v93 = tx2_internal_console_Exit(1, /*?*/ v100, /*?*/ v97, /*?*/ v102, /*?*/ v101, /*?*/ v98, /*?*/ v99) /* arguments inferred */;
    }
    uint64_t v103 = *(uint64_t*)v60;
    if (v103 == 0) {
        v104 = tx2_internal_config_RegistryAddr(v93, &rbx=v103) /* arguments inferred */;
    } else {
        v104 = *(uint64_t*)v61;
    }
    *(uint64_t*)v60 = v103;
    *(uint64_t*)v61 = v104;
    uint64_t v105 = *(uint64_t*)v35;
    if (v105 != 0) g_1725df8 = v105;
    uint64_t v108;
    uint64_t v107;
    uint64_t v106 = os_Getenv(&g_bbc536, 0xe, v105, &rbx=v108, &rcx=v107) /* arguments inferred */;
    uint64_t v110;
    uint64_t v109 = strings_TrimSpace(v106, /*?*/ v108, /*?*/ v107, &rbx=v110) /* arguments inferred */;
    if (v110 == 0) {
        v111 = *(uint8_t*)v39;
    } else {
        if (v110 != 1 || *(uint8_t*)v109 != 0x30) {
            uint64_t v112 = v1 - 0x470;
            *(uint64_t*)v112 = v110;
            uint64_t v113 = v1 - 0x370;
            *(uint64_t*)v113 = v109;
            if ((uint8_t)strings_EqualFold(v109) /* arguments inferred */ == 0) {
                v111 = (uint32_t)strings_EqualFold(*(uint64_t*)v113, *(uint64_t*)v112, &g_bb383c, 3) /* arguments inferred */ ^ 1;
            } else {
                v111 = 0;
            }
        } else {
            v111 = 0;
        }
    }
    uint64_t v114 = *(uint64_t*)v36;
    if (v114 == 0) v114 = g_1725bf8;
    *(uint8_t*)v39 = v111;
    g_16b3e08 = 9;
    *(uint64_t*)v36 = v114 == 0 ? 0x7dc9 : v114;
    if (g_1726780 != 0) {
        runtime_gcWriteBarrierDX(v111) /* arguments inferred */;
    } else {
        g_16b3e00 = (uint64_t)&g_bb7205;
    }
    uint64_t v115 = v1 - 0x198;
    *(uint128_t*)v115 = unknown_xmm15_aec8a6;
    uint64_t v116 = v1 - 0x188;
    *(uint128_t*)v116 = unknown_xmm15_aec8a6;
    uint64_t v117 = v1 - 0x178;
    *(uint128_t*)v117 = unknown_xmm15_aec8a6;
    uint64_t v118 = g_16ce1c8;
    *(uint64_t*)v115 = g_16ce1c0;
    *(uint64_t*)(v1 - 0x190) = v118;
    *(uint64_t*)v116 = 0xbb3800;
    *(uint64_t*)(v1 - 0x180) = 3;
    *(uint64_t*)v117 = 0xbb6c58;
    *(uint64_t*)(v1 - 0x170) = 8;
    uint64_t v119 = path_filepath_Join(v115, 3, 3) /* arguments inferred */;
    uint64_t v120 = tx2_internal_logg_New(v119) /* arguments inferred */;
    uint64_t v121 = v1 - 0x328;
    *(uint64_t*)v121 = v120;
    uint64_t v122 = v1 - 0x250;
    *(uint128_t*)v122 = unknown_xmm15_aeca14;
    *(uint64_t*)v122 = 0xaefc80;
    *(uint64_t*)(v1 - 0x248) = v120;
    *(uint64_t*)v9 = v122;
    *(uint8_t*)v10 = 3;
    if (g_17256c1 != 0) {
        uint64_t v123 = tx2_internal_config_PortsPath(v120) /* arguments inferred */;
        uint64_t v125;
        uint64_t v126;
        uint64_t v124 = runtime_concatstring2(v1 - 0x390, 0xbc1a43, 0x11, v123, &rbx=v125, &rdi=v126) /* arguments inferred */;
        tx2_internal_logg___Logger__Info(*(uint64_t*)v121, v124, /*?*/ v125, /*?*/ v126) /* arguments inferred */;
        v120 = *(uint64_t*)v121;
    }
    tx2_internal_logg___Logger__Info(v120, 0xc09a60, 0x8a) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v121, 0xbf0bfd, 0x47) /* arguments inferred */;
    uint64_t v127 = v1 - 0x230;
    *(uint128_t*)v127 = unknown_xmm15_aecac6;
    uint64_t v128 = runtime_convT64(g_1725df8) /* arguments inferred */;
    *(uint64_t*)v127 = 0xb26f40;
    uint64_t v129 = v1 - 0x228;
    *(uint64_t*)v129 = v128;
    uint64_t v130 = fmt_Sprintf(0xbd3263, 0x1d, v127, 1, 1) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v121, v130) /* arguments inferred */;
    uint64_t v131 = runtime_concatstring2(v1 - 0x3b0, 0xbd4279, 0x1e, *(uint64_t*)v61, *(uint64_t*)v60) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v121, v131) /* arguments inferred */;
    *(uint128_t*)v127 = unknown_xmm15_aecb67;
    uint64_t v132 = runtime_convT32(*(uint32_t*)v38) /* arguments inferred */;
    *(uint64_t*)v127 = 0xb279c0;
    *(uint64_t*)v129 = v132;
    uint64_t v133 = fmt_Sprintf(0xbd2136, 0x1c, v127, 1, 1) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v121, v133) /* arguments inferred */;
    if (*(uint8_t*)v39 == 0) {
        tx2_internal_logg___Logger__Info(*(uint64_t*)v121, 0xc0ecb6, 0xa0) /* arguments inferred */;
    } else {
        uint64_t v134 = *(uint64_t*)v36;
        g_1725bf8 = v134;
        *(uint128_t*)v127 = unknown_xmm15_aecbcb;
        uint64_t v135 = runtime_convT64(v134) /* arguments inferred */;
        *(uint64_t*)v127 = 0xb26f40;
        *(uint64_t*)v129 = v135;
        uint64_t v136 = fmt_Sprintf(0xbfcd1c, 0x60, v127, 1, 1) /* arguments inferred */;
        tx2_internal_logg___Logger__Info(*(uint64_t*)v121, v136) /* arguments inferred */;
        tx2_internal_logg___Logger__Info(*(uint64_t*)v121, 0xc11a1a, 0xae) /* arguments inferred */;
    }
    uint64_t v137 = runtime_concatstring2(v1 - 0x3d0, 0xbd2152, 0x1c, 0xbb7205, 9) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v121, v137) /* arguments inferred */;
    uint64_t v138 = runtime_concatstring2(v1 - 0x3f0, 0xbca8c6, 0x17, g_16ce1c0, g_16ce1c8) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v121, v138) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v121, 0xc09a60, 0x8a) /* arguments inferred */;
    uint64_t v139 = tx2_internal_cluster_NewRegistry(0xda5058, *(uint64_t*)v121) /* arguments inferred */;
    uint64_t v140 = v1 - 0x340;
    *(uint64_t*)v140 = v139;
    uint8_t v141;
    os_LookupEnv(0xbc222e, 0x12, &rcx=v141) /* arguments inferred */;
    if (v141 != 0) {
        uint64_t v142 = tx2_internal_config_EnvIntMin(0xbc222e, 0x12, 0x2ee0, 0x3e8) /* arguments inferred */;
        *(uint64_t*)(*(uint64_t*)v140 + 0x10) = v142;
    }
    uint8_t v143;
    os_LookupEnv(0xbbc686, 0xe, &rcx=v143) /* arguments inferred */;
    if (v143 != 0) {
        uint64_t v144 = tx2_internal_config_EnvIntMin(0xbbc686, 0xe, 2, 1) /* arguments inferred */;
        v145 = *(uint64_t **)v140;
        v145[3] = v144;
    } else {
        v145 = *(uint64_t **)v140;
    }
    uint64_t v146 = v1 - 0x1c8;
    *(uint128_t*)v146 = unknown_xmm15_aecd77;
    uint64_t v147 = v1 - 0x1b8;
    *(uint128_t*)v147 = unknown_xmm15_aecd77;
    uint64_t v148 = v1 - 0x1a8;
    *(uint128_t*)v148 = unknown_xmm15_aecd77;
    uint64_t v149 = runtime_convT64(v145[2]) /* arguments inferred */;
    *(uint64_t*)v146 = 0xb26f40;
    *(uint64_t*)(v1 - 0x1c0) = v149;
    uint64_t v150 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v140 + 0x18)) /* arguments inferred */;
    *(uint64_t*)v147 = 0xb26f40;
    *(uint64_t*)(v1 - 0x1b0) = v150;
    struct s_aeb640_1 *v151 = (struct s_aeb640_1 *)*(uint64_t*)v140;
    uint64_t v152 = v151->field_10 * v151->field_18;
    int64_t v153 = (uint64_t)(((__int128)(int64_t)0x4189374bc6a7ef9e * (__int128)(int64_t)(v152)) >> 64);
    uint64_t v154 = (uint64_t)((int64_t)v152 >> 63);
    uint64_t v155 = runtime_convT64((uint64_t)(v153 >> 8) - v154, v154, 0xb26f40) /* arguments inferred */;
    *(uint64_t*)v148 = 0xb26f40;
    *(uint64_t*)(v1 - 0x1a0) = v155;
    uint64_t v156 = fmt_Sprintf(0xc1039f, 0xa6, v146, 3, 3) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v121, v156) /* arguments inferred */;
    uint64_t v158;
    uint64_t v157 = tx2_internal_cluster___Registry__Listen(*(uint64_t*)v140, *(uint64_t*)v61, *(uint64_t*)v60, &rbx=v158) /* arguments inferred */;
    if (v157 != 0) {
        uint64_t v159 = v1 - 0x428;
        *(uint64_t*)v159 = v157;
        uint64_t v160 = v1 - 0x300;
        *(uint64_t*)v160 = v158;
        tx2_internal_logg___Logger__Error(*(uint64_t*)v121, 0xbcd9b8, 0x18, v157) /* arguments inferred */;
        *(uint128_t*)v127 = unknown_xmm15_aecef3;
        v161 = *(uint64_t*)v159;
        if (v161 != 0) v161 = *(uint64_t*)(v161 + 8);
        *(uint64_t*)v127 = v161;
        *(uint64_t*)v129 = *(uint64_t*)v160;
        uint64_t v165;
        uint64_t v162;
        uint64_t v167;
        uint64_t v166;
        uint64_t v163;
        uint64_t v164;
        fmt_Fprintf(0xda39a0, g_16cc6d8, 0xbd9d14, 0x22, v127, 1, 1, &rbx=v165, &rcx=v162, &rdi=v167, &rsi=v166, &r8=v163, &r9=v164) /* arguments inferred */;
        tx2_internal_console_Exit(1, /*?*/ v165, /*?*/ v162, /*?*/ v167, /*?*/ v166, /*?*/ v163, /*?*/ v164) /* arguments inferred */;
    }
    uint64_t v168 = v1 - 0x260;
    *(uint128_t*)v168 = unknown_xmm15_aeceb3;
    *(uint64_t*)v168 = 0xaefc20;
    *(uint64_t*)(v1 - 0x258) = *(uint64_t*)v140;
    uint64_t v169 = v1 - 0x20;
    *(uint64_t*)v169 = v168;
    *(uint8_t*)v10 = 7;
    uint64_t v170 = runtime_newobject(0xb5c8c0) /* arguments inferred */;
    uint64_t v171 = v1 - 0x298;
    *(uint64_t*)v171 = v170;
    uint64_t *v172 = (uint64_t *)runtime_newobject(0xb8d640) /* arguments inferred */;
    *v172 = 0xaef3e0;
    if (g_1726780 != 0) {
        uint64_t v173 = runtime_gcWriteBarrierCX(v172) /* arguments inferred */;
        v172 = (uint64_t *)runtime_gcWriteBarrierCX(v173) /* arguments inferred */;
    } else {
        v172[1] = *(uint64_t*)v171;
        v172[2] = *(uint64_t*)v140;
    }
    *(uint32_t*)(v172 + 3 /* 0x18 bytes */) = *(uint32_t*)v38;
    if (g_1726780 != 0) {
        v172 = (uint64_t *)runtime_gcWriteBarrierBX(v172, *(uint64_t*)v121) /* arguments inferred */;
    } else {
        v172[4] = *(uint64_t*)v121;
    }
    uint64_t v174 = v1 - 0x2b0;
    *(uint64_t*)v174 = (uint64_t)v172;
    uint8_t v175 = *(uint8_t*)v39;
    *(uint8_t*)(v172 + 5 /* 0x28 bytes */) = v175;
    v172[6] = *(uint64_t*)v36;
    v172[8] = 9;
    v172[7] = 0xbb7205;
    uint64_t v176 = runtime_newobject(0xb53080, 0xbb7205, v175) /* arguments inferred */;
    *(uint64_t*)v176 = 0xaef320;
    if (g_1726780 != 0) {
        v176 = runtime_gcWriteBarrierCX(v176) /* arguments inferred */;
    } else {
        *(uint64_t*)(v176 + 8) = *(uint64_t*)v174;
    }
    uint64_t v177 = tx2_internal_cluster___Registry__OnChange(*(uint64_t*)v140, v176) /* arguments inferred */;
    if (*(uint8_t*)v39 != 0) {
        uint64_t v178 = runtime_makemap_small(v177) /* arguments inferred */;
        uint64_t v179 = v1 - 0x2b8;
        *(uint64_t*)v179 = v178;
        uint64_t v180 = runtime_makemap_small(v178) /* arguments inferred */;
        uint64_t v181 = v1 - 0x2c0;
        *(uint64_t*)v181 = v180;
        uint64_t v182 = runtime_makemap_small(v180) /* arguments inferred */;
        uint64_t v183 = v1 - 0x2c8;
        *(uint64_t*)v183 = v182;
        uint64_t v185;
        uint64_t v184 = runtime_makechan(0xb25d00, 0, &rbx=v185) /* arguments inferred */;
        uint64_t v186 = v1 - 0x2d0;
        *(uint64_t*)v186 = v184;
        struct s_aeb640_2 *v187 = (struct s_aeb640_2 *)runtime_newobject(0xb9b5c0, /*?*/ v185) /* arguments inferred */;
        uint64_t v188 = v1 - 0x330;
        *(uint64_t*)v188 = (uint64_t)v187;
        if (g_1726780 != 0) {
            uint64_t v189 = runtime_gcWriteBarrierCX(v187) /* arguments inferred */;
            uint64_t v190 = runtime_gcWriteBarrierSI(v189) /* arguments inferred */;
            uint64_t v191 = runtime_gcWriteBarrierDX(v190) /* arguments inferred */;
            uint64_t v192 = runtime_gcWriteBarrierDX(v191) /* arguments inferred */;
            runtime_gcWriteBarrierDX(v192) /* arguments inferred */;
        } else {
            v187->field_0 = *(uint64_t*)v121;
            v187->field_18 = *(uint64_t*)v179;
            v187->field_20 = *(uint64_t*)v181;
            v187->field_28 = *(uint64_t*)v183;
            v187->field_38 = *(uint64_t*)v186;
        }
        uint64_t v193 = v1 - 0x1e8;
        *(uint128_t*)v193 = unknown_xmm15_aed12a;
        uint64_t v194 = v1 - 0x1d8;
        *(uint128_t*)v194 = unknown_xmm15_aed12a;
        uint64_t v195 = runtime_convTstring(g_16b3de0, g_16b3de8) /* arguments inferred */;
        *(uint64_t*)v193 = 0xb27800;
        uint64_t v196 = v1 - 0x1e0;
        *(uint64_t*)v196 = v195;
        uint64_t v197 = runtime_convT64(*(uint64_t*)v36) /* arguments inferred */;
        *(uint64_t*)v194 = 0xb26f40;
        uint64_t v198 = v1 - 0x1d0;
        *(uint64_t*)v198 = v197;
        uint64_t v200;
        uint64_t v202;
        uint64_t v201;
        uint64_t v199 = fmt_Sprintf(0xbb420d, 5, v193, 2, 2, &rbx=v200, &rdi=v202, &rsi=v201) /* arguments inferred */;
        uint64_t v203 = v1 - 0x320;
        *(uint64_t*)v203 = v199;
        uint64_t v204 = v1 - 0x450;
        *(uint64_t*)v204 = v200;
        uint64_t v206;
        uint64_t v205 = tx2_internal_proxy___Manager__Listen(*(uint64_t*)v188, v199, /*?*/ v200, /*?*/ v202, /*?*/ v201, &rbx=v206) /* arguments inferred */;
        if (v205 != 0) {
            uint64_t v207 = v1 - 0x308;
            *(uint64_t*)v207 = v206;
            uint64_t v208 = v1 - 0x430;
            *(uint64_t*)v208 = v205;
            tx2_internal_logg___Logger__Error(*(uint64_t*)v121, 0xbee6eb, 0x42, v205) /* arguments inferred */;
            *(uint128_t*)v193 = unknown_xmm15_aed2b8;
            *(uint128_t*)v194 = unknown_xmm15_aed2b8;
            uint64_t v209 = runtime_convTstring(*(uint64_t*)v203, *(uint64_t*)v204) /* arguments inferred */;
            *(uint64_t*)v193 = 0xb27800;
            *(uint64_t*)v196 = v209;
            v210 = *(uint64_t*)v208;
            if (v210 != 0) v210 = *(uint64_t*)(v210 + 8);
            *(uint64_t*)v194 = v210;
            *(uint64_t*)v198 = *(uint64_t*)v207;
            uint64_t v214;
            uint64_t v211;
            uint64_t v216;
            uint64_t v215;
            uint64_t v212;
            uint64_t v213;
            fmt_Fprintf(0xda39a0, g_16cc6d8, 0xbd757e, 0x20, v193, 2, 2, &rbx=v214, &rcx=v211, &rdi=v216, &rsi=v215, &r8=v212, &r9=v213) /* arguments inferred */;
            tx2_internal_console_Exit(1, /*?*/ v214, /*?*/ v211, /*?*/ v216, /*?*/ v215, /*?*/ v212, /*?*/ v213) /* arguments inferred */;
        }
        uint64_t v217 = v1 - 0x270;
        *(uint128_t*)v217 = unknown_xmm15_aed280;
        *(uint64_t*)v217 = 0xaef2c0;
        *(uint64_t*)(v1 - 0x268) = *(uint64_t*)v188;
        *(uint64_t*)v8 = v217;
        *(uint8_t*)v10 = 0xf;
        uint64_t v218 = tx2_internal_proxy___Manager__Addr(*(uint64_t*)v188) /* arguments inferred */;
        *(uint128_t*)v127 = unknown_xmm15_aed3a5;
        uint64_t v219 = runtime_convTstring(v218) /* arguments inferred */;
        *(uint64_t*)v127 = 0xb27800;
        *(uint64_t*)v129 = v219;
        uint64_t v221;
        uint64_t v223;
        uint64_t v222;
        uint64_t v220 = fmt_Sprintf(0xbf6c03, 0x52, v127, 1, 1, &rbx=v221, &rdi=v223, &rsi=v222) /* arguments inferred */;
        tx2_internal_logg___Logger__Info(*(uint64_t*)v121, v220, /*?*/ v221, /*?*/ v223, /*?*/ v222) /* arguments inferred */;
        v224 = *(uint64_t*)v188;
        v225 = 0xf;
    } else {
        v224 = 0;
        v225 = 7;
    }
    uint64_t v226 = v1 - 0x476;
    *(uint8_t*)v226 = v225;
    uint64_t v227 = v1 - 0x330;
    *(uint64_t*)v227 = v224;
    uint64_t v229;
    uint64_t v228 = os_Getenv(0xbbb4dd, 0xd, v225, &rbx=v229) /* arguments inferred */;
    uint64_t v231;
    uint64_t v230 = strings_TrimSpace(v228, /*?*/ v229, &rbx=v231) /* arguments inferred */;
    uint64_t v232 = v1 - 0x168;
    *(uint128_t*)v232 = unknown_xmm15_aed432;
    uint64_t v233 = v1 - 0x160;
    *(uint128_t*)v233 = unknown_xmm15_aed432;
    uint64_t v234 = v1 - 0x150;
    *(uint128_t*)v234 = unknown_xmm15_aed432;
    uint64_t v235 = v1 - 0x140;
    *(uint128_t*)v235 = unknown_xmm15_aed432;
    uint64_t v236 = g_16ce0d8;
    *(uint64_t*)v232 = g_16ce0d0;
    *(uint64_t*)v233 = v236;
    uint64_t v237 = g_16ce1d8;
    *(uint64_t*)(v1 - 0x158) = g_16ce1d0;
    *(uint64_t*)v234 = v237;
    *(uint64_t*)v235 = v230;
    *(uint64_t*)(v1 - 0x138) = v231;
    *(uint64_t*)v5 = *(uint64_t*)v232;
    *(uint128_t*)(v1 - 0x500) = *(uint128_t*)v233;
    *(uint128_t*)(v1 - 0x4f0) = *(uint128_t*)v234;
    *(uint128_t*)(v1 - 0x4e0) = *(uint128_t*)v235;
    uint64_t v240;
    uint64_t v239;
    uint64_t v238 = tx2_internal_store_New(0xda50a8, *(uint64_t*)v121, *(uint64_t*)v232, &rbx=v240, &rcx=v239) /* arguments inferred */;
    uint64_t v241 = v1 - 0x368;
    *(uint64_t*)v241 = v238;
    if (v240 != 0) {
        uint64_t v242 = v1 - 0x310;
        *(uint64_t*)v242 = v239;
        uint64_t v243 = v1 - 0x438;
        *(uint64_t*)v243 = v240;
        tx2_internal_logg___Logger__Error(*(uint64_t*)v121, 0xbcd6d0, 0x18) /* arguments inferred */;
        *(uint128_t*)v127 = unknown_xmm15_aed529;
        v244 = *(uint64_t*)v243;
        if (v244 != 0) v244 = *(uint64_t*)(v244 + 8);
        *(uint64_t*)v127 = v244;
        *(uint64_t*)v129 = *(uint64_t*)v242;
        uint64_t v248;
        uint64_t v245;
        uint64_t v250;
        uint64_t v249;
        uint64_t v246;
        uint64_t v247;
        fmt_Fprintf(0xda39a0, g_16cc6d8, 0xbd67f1, 0x1f, v127, 1, 1, &rbx=v248, &rcx=v245, &rdi=v250, &rsi=v249, &r8=v246, &r9=v247) /* arguments inferred */;
        tx2_internal_console_Exit(1, /*?*/ v248, /*?*/ v245, /*?*/ v250, /*?*/ v249, /*?*/ v246, /*?*/ v247) /* arguments inferred */;
        v238 = *(uint64_t*)v241;
    }
    uint64_t v251 = v1 - 0x280;
    *(uint128_t*)v251 = unknown_xmm15_aed4e9;
    *(uint64_t*)v251 = 0xaef260;
    *(uint64_t*)(v1 - 0x278) = v238;
    uint64_t v252 = v1 - 0x30;
    *(uint64_t*)v252 = v251;
    uint8_t v253 = *(uint8_t*)v226 | 0x10;
    uint64_t v254 = v1 - 0x477;
    *(uint8_t*)v254 = v253;
    *(uint8_t*)v10 = v253;
    uint64_t v255 = runtime_newobject(0xb50f80) /* arguments inferred */;
    uint64_t v256 = v1 - 0x2a8;
    *(uint64_t*)v256 = v255;
    *(uint128_t*)v255 = unknown_xmm15_aed600;
    uint64_t *v257 = (uint64_t *)runtime_newobject(0xb8ae20) /* arguments inferred */;
    *v257 = 0xaee200;
    if (g_1726780 != 0) {
        uint64_t v258 = runtime_gcWriteBarrierCX(v257) /* arguments inferred */;
        v257 = (uint64_t *)runtime_gcWriteBarrierDX(v258) /* arguments inferred */;
    } else {
        v257[1] = *(uint64_t*)v256;
        v257[2] = *(uint64_t*)v140;
    }
    uint64_t v259 = v1 - 0x2d8;
    *(uint64_t*)v259 = (uint64_t)v257;
    *(uint32_t*)(v257 + 3 /* 0x18 bytes */) = *(uint32_t*)v38;
    if (g_1726780 != 0) {
        uint64_t v260 = runtime_gcWriteBarrierSI(v257) /* arguments inferred */;
        uint64_t v261 = runtime_gcWriteBarrierR8(v260) /* arguments inferred */;
        runtime_gcWriteBarrierBX(v261, *(uint64_t*)v241) /* arguments inferred */;
    } else {
        v257[4] = *(uint64_t*)v121;
        v257[5] = *(uint64_t*)v227;
        v257[6] = *(uint64_t*)v241;
    }
    uint64_t v262 = tx2_internal_server_New(/* unknown arguments */);
    uint8_t v263 = *(uint8_t*)v40;
    v264 = (v263 == 0) ? ((uint64_t)v263 & 0xffffffffffffff00) | ((int64_t)g_1725d88 > 0) : 0;
    uint64_t v265 = v1 - 0x360;
    *(uint64_t*)v265 = v262;
    uint64_t v266 = v1 - 0x518;
    *(uint64_t*)v266 = v6;
    uint64_t v267 = sub_465522(v262) /* arguments inferred */;
    *(uint8_t*)(v1 - 0x90) = 1;
    *(uint8_t*)(v1 - 0xa8) = v264;
    *(uint8_t*)(v1 - 0xa7) = *(uint8_t*)v37;
    *(uint64_t*)(v1 - 0x68) = *(uint64_t*)v259;
    *(uint64_t*)v266 = *(uint64_t*)v266;
    uint64_t v268 = sub_465870(v267) /* arguments inferred */;
    uint64_t v270;
    uint64_t v269 = tx2_internal_server___Server__Start(v268, &rbx=v270) /* arguments inferred */;
    if (v269 != 0) {
        uint64_t v271 = v1 - 0x440;
        *(uint64_t*)v271 = v269;
        uint64_t v272 = v1 - 0x318;
        *(uint64_t*)v272 = v270;
        tx2_internal_logg___Logger__Error(*(uint64_t*)v121, 0xbc8aaa, 0x15, v269) /* arguments inferred */;
        *(uint128_t*)v127 = unknown_xmm15_aed7b8;
        v273 = *(uint64_t*)v271;
        if (v273 != 0) v273 = *(uint64_t*)(v273 + 8);
        *(uint64_t*)v127 = v273;
        *(uint64_t*)v129 = *(uint64_t*)v272;
        uint64_t v277;
        uint64_t v274;
        uint64_t v279;
        uint64_t v278;
        uint64_t v275;
        uint64_t v276;
        fmt_Fprintf(0xda39a0, g_16cc6d8, 0xbd67b3, 0x1f, v127, 1, 1, &rbx=v277, &rcx=v274, &rdi=v279, &rsi=v278, &r8=v275, &r9=v276) /* arguments inferred */;
        tx2_internal_console_Exit(1, /*?*/ v277, /*?*/ v274, /*?*/ v279, /*?*/ v278, /*?*/ v275, /*?*/ v276) /* arguments inferred */;
    }
    tx2_internal_server___Server__StartActCodes(*(uint64_t*)v265) /* arguments inferred */;
    uint64_t v280 = runtime_makechan(0xb25d00, 0) /* arguments inferred */;
    uint64_t v281 = v1 - 0x338;
    *(uint64_t*)v281 = v280;
    uint64_t v282 = runtime_newobject(0xb5c960) /* arguments inferred */;
    uint64_t v283 = v1 - 0x2a0;
    *(uint64_t*)v283 = v282;
    uint64_t *v284 = (uint64_t *)runtime_newobject(0xb76020) /* arguments inferred */;
    uint64_t v285 = v1 - 0x2e0;
    *(uint64_t*)v285 = (uint64_t)v284;
    *v284 = 0xaee0e0;
    if (g_1726780 != 0) {
        uint64_t v286 = runtime_gcWriteBarrierCX(v284) /* arguments inferred */;
        uint64_t v287 = runtime_gcWriteBarrierCX(v286) /* arguments inferred */;
        runtime_gcWriteBarrierDX(v287) /* arguments inferred */;
    } else {
        v284[1] = *(uint64_t*)v283;
        v284[2] = *(uint64_t*)v121;
        v284[3] = *(uint64_t*)v281;
    }
    uint64_t v288 = v1 - 0xf8;
    *(uint128_t*)v288 = unknown_xmm15_aed86d;
    uint64_t v289 = v1 - 0xe8;
    *(uint128_t*)v289 = unknown_xmm15_aed86d;
    uint64_t v290 = v1 - 0xd8;
    *(uint128_t*)v290 = unknown_xmm15_aed86d;
    uint64_t v291 = v1 - 0xc8;
    *(uint128_t*)v291 = unknown_xmm15_aed86d;
    *(uint8_t*)v288 = 1;
    *(uint64_t*)(v1 - 0xf0) = 0xbb3f13;
    *(uint64_t*)v289 = 4;
    *(uint64_t*)(v1 - 0xe0) = 0xbb7205;
    *(uint64_t*)v290 = 9;
    uint64_t *v292 = (uint64_t *)runtime_newobject(0xb86280) /* arguments inferred */;
    *v292 = 0xaee040;
    if (g_1726780 != 0) {
        uint64_t v293 = runtime_gcWriteBarrierDX(v292) /* arguments inferred */;
        uint64_t v294 = runtime_gcWriteBarrierDX(v293) /* arguments inferred */;
        uint64_t v295 = runtime_gcWriteBarrierDX(v294) /* arguments inferred */;
        uint64_t v296 = runtime_gcWriteBarrierDX(v295) /* arguments inferred */;
        runtime_gcWriteBarrierDX(v296) /* arguments inferred */;
    } else {
        v292[1] = *(uint64_t*)v285;
        v292[2] = *(uint64_t*)v227;
        v292[3] = *(uint64_t*)v140;
        v292[4] = *(uint64_t*)v256;
        v292[5] = *(uint64_t*)v121;
    }
    *(uint128_t*)v5 = *(uint128_t*)v288;
    *(uint128_t*)(v1 - 0x4f8) = *(uint128_t*)v289;
    *(uint128_t*)(v1 - 0x4e8) = *(uint128_t*)v290;
    *(uint128_t*)(v1 - 0x4d8) = *(uint128_t*)v291;
    uint64_t v298;
    uint64_t v297 = tx2_internal_cluster_DialRetry(0xda5058, &rbx=v298) /* arguments inferred */;
    if (v298 == 0) {
        uint64_t v299 = v1 - 0x350;
        *(uint64_t*)v299 = v297;
        uint64_t v300 = v1 - 0x290;
        *(uint128_t*)v300 = unknown_xmm15_aeda60;
        *(uint64_t*)v300 = 0xaedfe0;
        *(uint64_t*)(v1 - 0x288) = v297;
        *(uint64_t*)v7 = v300;
        uint8_t v301 = *(uint8_t*)v226 | 0x30;
        *(uint8_t*)v226 = v301;
        *(uint8_t*)v10 = v301;
        sync_atomic___Value__Store(*(uint64_t*)v256, 0xb8eba0, v297) /* arguments inferred */;
        uint64_t v302 = tx2_internal_cluster___Node__ID(*(uint64_t*)v299) /* arguments inferred */;
        *(uint128_t*)v127 = unknown_xmm15_aedb06;
        uint64_t v303 = runtime_convT32(v302) /* arguments inferred */;
        *(uint64_t*)v127 = 0xb279c0;
        *(uint64_t*)v129 = v303;
        uint64_t v305;
        uint64_t v307;
        uint64_t v306;
        uint64_t v304 = fmt_Sprintf(0xbd771e, 0x20, v127, 1, 1, &rbx=v305, &rdi=v307, &rsi=v306) /* arguments inferred */;
        tx2_internal_logg___Logger__Info(*(uint64_t*)v121, v304, /*?*/ v305, /*?*/ v307, /*?*/ v306) /* arguments inferred */;
        v308 = *(uint8_t*)v226;
    } else {
        tx2_internal_logg___Logger__Error(*(uint64_t*)v121, 0xbf77f5, 0x53) /* arguments inferred */;
        v308 = *(uint8_t*)v254;
    }
    *(uint8_t*)v226 = v308;
    uint64_t v309 = runtime_makechan(0xb25cc0, 1) /* arguments inferred */;
    uint64_t v310 = v1 - 0x358;
    *(uint64_t*)v310 = v309;
    uint64_t v311 = v1 - 0x208;
    *(uint128_t*)v311 = unknown_xmm15_aedb80;
    uint64_t v312 = v1 - 0x1f8;
    *(uint128_t*)v312 = unknown_xmm15_aedb80;
    uint64_t v313 = g_16b3c58;
    *(uint64_t*)v311 = g_16b3c50;
    *(uint64_t*)(v1 - 0x200) = v313;
    *(uint64_t*)v312 = 0xda54b8;
    *(uint64_t*)(v1 - 0x1f0) = 0xda1a68;
    uint64_t v315;
    uint64_t v314;
    uint64_t v316;
    os_signal_Notify(v309, v311, 2, 2, &rbx=v315, &rcx=v314, &rdi=v316) /* arguments inferred */;
    uint64_t *v317 = (uint64_t *)runtime_newobject(0xb60e00, /*?*/ v315, /*?*/ v314, /*?*/ v316) /* arguments inferred */;
    *v317 = 0xaedf80;
    if (g_1726780 != 0) {
        uint64_t v318 = runtime_gcWriteBarrierCX(v317) /* arguments inferred */;
        v317 = (uint64_t *)runtime_gcWriteBarrierCX(v318) /* arguments inferred */;
    } else {
        v317[1] = *(uint64_t*)v310;
        v317[2] = *(uint64_t*)v285;
    }
    runtime_newproc(v317) /* arguments inferred */;
    runtime_chanrecv1(*(uint64_t*)v281, 0) /* arguments inferred */;
    tx2_internal_server___Server__Stop(*(uint64_t*)v265) /* arguments inferred */;
    uint64_t v319 = runtime_makeslice(0xb27a40, 0, 0x10) /* arguments inferred */;
    uint64_t v320 = v1 - 0x220;
    *(uint128_t*)v320 = unknown_xmm15_aedc7a;
    uint64_t v321 = v1 - 0x210;
    *(uint64_t*)v320 = v319;
    uint64_t v322 = v1 - 0x218;
    *(uint64_t*)v321 = 0x10;
    *(uint64_t*)v322 = 1;
    *(uint8_t*)v319 = 0x30;
    uint64_t v323 = *(uint64_t*)v322;
    uint64_t v324 = *(uint64_t*)v320;
    uint64_t v325 = v323 + 2;
    if (*(uint64_t*)v321 < v325) {
        uint64_t v326;
        v324 = runtime_growslice(0xb27a40, v324, v323, *(uint64_t*)v321, v325, &rbx=v323, &rcx=v326) /* arguments inferred */;
        *(uint64_t*)v321 = v326;
        *(uint64_t*)v320 = v324;
    }
    *(uint64_t*)v322 = v323 + 2;
    uint8_t *v327 = (uint8_t *)(v324 + v323);
    *v327 = 0;
    v327[1] = 0xc;
    uint64_t v328 = *(uint64_t*)v322;
    uint64_t v329 = v328 + 0xc;
    uint64_t v330 = *(uint64_t*)v321;
    uint64_t v331 = *(uint64_t*)v320;
    if (v330 < v329) {
        uint64_t v332 = v1 - 0x3f8;
        *(uint64_t*)v332 = v328;
        uint64_t v333 = v1 - 0x400;
        *(uint64_t*)v333 = v329;
        v331 = runtime_growslice(0xb27a40, v331, v328, v330, v329, &rcx=v330) /* arguments inferred */;
        v329 = *(uint64_t*)v333;
        v328 = *(uint64_t*)v332;
    }
    uint64_t v334 = v331 + v328;
    *(uint64_t*)v334 = 0x80e9b385e591bde7;
    *(uint32_t*)(v334 + 8) = 0xba87e580;
    *(uint64_t*)v322 = v329;
    *(uint64_t*)v321 = v330;
    *(uint64_t*)v320 = v331;
    tx2_internal_cluster___Registry__BroadcastAll(*(uint64_t*)v140, v331, v329) /* arguments inferred */;
    uint64_t v335 = tx2_internal_logg___Logger__Info(*(uint64_t*)v121, 0xbbe8db, 0xf) /* arguments inferred */;
    uint8_t v336 = *(uint8_t*)v226;
    uint32_t v337 = v336;
    if ((v336 & 0x20) != 0) {
        uint8_t v338 = v336 & 0xdf;
        *(uint8_t*)v226 = v338;
        *(uint8_t*)v10 = v338;
        uint64_t *v339 = *(uint64_t **)v7;
        v335 = ((uint64_t (*)())*v339)(v339) /* arguments inferred */;
        v337 = *(uint8_t*)v226;
    }
    if ((v337 & 0x10) != 0) {
        uint8_t v340 = v337 & 0xef;
        *(uint8_t*)v226 = v340;
        *(uint8_t*)v10 = v340;
        uint64_t *v341 = *(uint64_t **)v252;
        v335 = ((uint64_t (*)())*v341)(v341) /* arguments inferred */;
        v337 = *(uint8_t*)v226;
    }
    if ((v337 & 8) != 0) {
        uint8_t v342 = v337 & 0xf7;
        *(uint8_t*)v226 = v342;
        *(uint8_t*)v10 = v342;
        uint64_t *v343 = *(uint64_t **)v8;
        v335 = ((uint64_t (*)())*v343)(v343) /* arguments inferred */;
        v337 = *(uint8_t*)v226;
    }
    if ((v337 & 4) != 0) {
        uint8_t v344 = v337 & 0xfb;
        *(uint8_t*)v226 = v344;
        *(uint8_t*)v10 = v344;
        uint64_t *v345 = *(uint64_t **)v169;
        v335 = ((uint64_t (*)())*v345)(v345) /* arguments inferred */;
        v337 = *(uint8_t*)v226;
    }
    if ((v337 & 2) != 0) {
        uint8_t v346 = v337 & 0xfd;
        *(uint8_t*)v226 = v346;
        *(uint8_t*)v10 = v346;
        uint64_t *v347 = *(uint64_t **)v9;
        v335 = ((uint64_t (*)())*v347)(v347) /* arguments inferred */;
        v337 = *(uint8_t*)v226;
    }
    if ((v337 & 1) == 0) return v335;
    *(uint8_t*)v10 = v337 & 0xfe;
    uint64_t v348 = *(uint64_t*)(*(uint64_t*)v12);
    return ((uint64_t (*)())v348)(v348) /* arguments inferred */;
L_aeb8cf:
    uint64_t v349 = v1 - 0x348;
    *(uint64_t*)v349 = v31;
    bool v350 = v44 != 0xa;
    if (!v350) {
        if (*(uint64_t*)v43 == 0x6f72702d6f6e2d2d) {
            if (*(uint16_t*)(v43 + 8) != 0x7978) goto L_aeb927;
            v29 = *(uint8_t*)v40;
            v30 = 0;
            goto L_aeb727;
        }
    L_aeb927:
        if (!v350) {
            if (*(uint64_t*)v43 != 0x7473696765722d2d) goto L_aeb9ec;
            if (*(uint16_t*)(v43 + 8) != 0x7972) goto L_aeb9ec;
            uint64_t v351 = *(uint64_t*)v45;
            v31 = ((uint64_t (*)())v351)(v351, v26, v21, v28, v27, v19, v17, v44, v43, &rbx=v25) /* arguments inferred */;
            v21 = *(uint64_t*)v22;
            v19 = *(uint64_t*)v20;
            v17 = *(uint64_t*)v18;
            v28 = *(uint8_t*)v37;
            v29 = *(uint8_t*)v40;
            v30 = *(uint8_t*)v39;
            v26 = *(uint64_t*)v35;
            v27 = *(uint64_t*)v36;
            v24 = *(uint32_t*)v38;
            v32 = *(uint64_t*)v33;
            goto L_aeb727;
        }
    }
L_aeb9ec:
    uint64_t v352 = v1 - 0x408;
    *(uint64_t*)v352 = v44;
    uint64_t v353 = v1 - 0x2e8;
    *(uint64_t*)v353 = v43;
    uint64_t v354 = v1 - 0x468;
    *(uint64_t*)v354 = v25;
    if ((int64_t)v44 >= 0xb) {
        uint8_t v355 = runtime_memequal(v43, &g_bb8c0f, 0xb, v28, v27, v19, v17, v44, v43) /* arguments inferred */;
        v21 = *(uint64_t*)v22;
        v25 = *(uint64_t*)v354;
        v26 = *(uint64_t*)v35;
        v27 = *(uint64_t*)v36;
        v28 = *(uint8_t*)v37;
        v19 = *(uint64_t*)v20;
        v17 = *(uint64_t*)v18;
        v44 = *(uint64_t*)v352;
        v43 = *(uint64_t*)v353;
        v32 = *(uint64_t*)v33;
        *(uint8_t*)(v1 - 0x47b) = v355;
        v24 = *(uint32_t*)v38;
    } else {
        *(uint8_t*)(v1 - 0x47b) = 0;
    }
    if (*(uint8_t*)(v1 - 0x47b) == 0) {
        if (v44 != 0xc) goto L_aebc43;
        if (*(uint64_t*)v43 != 0x2d6e69676f6c2d2d) goto L_aebc43;
        if (*(uint32_t*)(v43 + 8) != 0x74726f70) goto L_aebc43;
        uint64_t v356 = *(uint64_t*)v45;
        uint64_t v357 = ((uint64_t (*)())v356)(v356, v26, v21, v28, v27, v19, v17, v44, v43) /* arguments inferred */;
        v26 = strconv_Atoi(v357) /* arguments inferred */;
        v21 = *(uint64_t*)v22;
        v19 = *(uint64_t*)v20;
        v17 = *(uint64_t*)v18;
        v28 = *(uint8_t*)v37;
        v29 = *(uint8_t*)v40;
        v30 = *(uint8_t*)v39;
        v25 = *(uint64_t*)v354;
        v31 = *(uint64_t*)v349;
        v27 = *(uint64_t*)v36;
        v24 = *(uint32_t*)v38;
        v32 = *(uint64_t*)v33;
    } else {
        if ((int64_t)v44 >= 0xb) {
            uint32_t v358 = runtime_memequal(v43, &g_bb8c0f, 0xb, v28, v27, v19, v17, v44, v43) /* arguments inferred */;
            v21 = *(uint64_t*)v22;
            v26 = *(uint64_t*)v35;
            v27 = *(uint64_t*)v36;
            v28 = *(uint8_t*)v37;
            v19 = *(uint64_t*)v20;
            v17 = *(uint64_t*)v18;
            v44 = *(uint64_t*)v352;
            v43 = *(uint64_t*)v353;
            v32 = *(uint64_t*)v33;
            v359 = v358;
            v24 = *(uint32_t*)v38;
        } else {
            v359 = 0;
        }
        if (v359 != 0) {
            if (v44 < 0xb) {
                runtime_panicSliceB(0xb, v26, v44, v28, v27, v19, v17, v44, v43) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            v44 = v44 - 0xb;
            v43 = v43 + ((uint32_t)(uint64_t)((int64_t)(0 - v44) >> 63) & 0xb);
        }
        v29 = *(uint8_t*)v40;
        v30 = *(uint8_t*)v39;
        v25 = v44;
        v31 = v43;
    }
    goto L_aeb727;
L_aebc43:
    if ((int64_t)v44 >= 0xd) {
        uint8_t v360 = runtime_memequal(v43, &g_bbb099, 0xd, v28, v27, v19, v17, v44, v43) /* arguments inferred */;
        v21 = *(uint64_t*)v22;
        v25 = *(uint64_t*)v354;
        v26 = *(uint64_t*)v35;
        v27 = *(uint64_t*)v36;
        v28 = *(uint8_t*)v37;
        v19 = *(uint64_t*)v20;
        v17 = *(uint64_t*)v18;
        v44 = *(uint64_t*)v352;
        v43 = *(uint64_t*)v353;
        v32 = *(uint64_t*)v33;
        *(uint8_t*)(v1 - 0x47c) = v360;
        v24 = *(uint32_t*)v38;
    } else {
        *(uint8_t*)(v1 - 0x47c) = 0;
    }
    if (*(uint8_t*)(v1 - 0x47c) != 0) {
        if ((int64_t)v44 >= 0xd) {
            uint32_t v361 = runtime_memequal(v43, &g_bbb099, 0xd, v28, v27, v19, v17, v44, v43) /* arguments inferred */;
            v21 = *(uint64_t*)v22;
            v27 = *(uint64_t*)v36;
            v28 = *(uint8_t*)v37;
            v19 = *(uint64_t*)v20;
            v17 = *(uint64_t*)v18;
            v44 = *(uint64_t*)v352;
            v43 = *(uint64_t*)v353;
            v362 = v361;
        } else {
            v362 = 0;
        }
        if ((uint8_t)v362 == 0) {
            v363 = v44;
        } else {
            if (v44 < 0xd) {
                runtime_panicSliceB(0xd, v362, v44, v28, v27, v19, v17, v44, v43) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            v363 = v44 - 0xd;
            v44 = (uint32_t)(uint64_t)((int64_t)(0 - v363) >> 63) & 0xd;
            v43 = v43 + v44;
        }
        v26 = strconv_Atoi(v43, v363, v21, v28, v27, v19, v17, v44, v43) /* arguments inferred */;
        v21 = *(uint64_t*)v22;
        v19 = *(uint64_t*)v20;
        v17 = *(uint64_t*)v18;
        v28 = *(uint8_t*)v37;
        v29 = *(uint8_t*)v40;
        v30 = *(uint8_t*)v39;
        v25 = *(uint64_t*)v354;
        v31 = *(uint64_t*)v349;
        v27 = *(uint64_t*)v36;
        v24 = *(uint32_t*)v38;
        v32 = *(uint64_t*)v33;
    } else if (v44 != 0xc) {
        v364 = __flags_x86_subtract_subtract64(v44, 0xd);
        goto L_aebdc6;
    } else if (*(uint64_t*)v43 != 0x2d79786f72702d2d) {
        v364 = __flags_x86_subtract_subtract64(v44, 0xd);
        goto L_aebdc6;
    } else if (*(uint32_t*)(v43 + 8) == 0x74726f70) {
        uint64_t v365 = *(uint64_t*)v45;
        uint64_t v366 = ((uint64_t (*)())v365)(v365, v26, v21, v28, v27, v19, v17, v44, v43) /* arguments inferred */;
        v27 = strconv_Atoi(v366) /* arguments inferred */;
        v21 = *(uint64_t*)v22;
        v19 = *(uint64_t*)v20;
        v17 = *(uint64_t*)v18;
        v28 = *(uint8_t*)v37;
        v29 = *(uint8_t*)v40;
        v30 = *(uint8_t*)v39;
        v25 = *(uint64_t*)v354;
        v31 = *(uint64_t*)v349;
        v26 = *(uint64_t*)v35;
        v24 = *(uint32_t*)v38;
        v32 = *(uint64_t*)v33;
    } else {
        v364 = __flags_x86_subtract_subtract64(v44, 0xd);
        goto L_aebdc6;
    }
    goto L_aeb727;
L_aebdc6:
    if (__x86_cond_ge(v364)) {
        uint8_t v367 = runtime_memequal(v43, &g_bbb0a6, 0xd, v28, v27, v19, v17, v44, v43) /* arguments inferred */;
        v21 = *(uint64_t*)v22;
        v25 = *(uint64_t*)v354;
        v26 = *(uint64_t*)v35;
        v27 = *(uint64_t*)v36;
        v28 = *(uint8_t*)v37;
        v19 = *(uint64_t*)v20;
        v17 = *(uint64_t*)v18;
        v44 = *(uint64_t*)v352;
        v43 = *(uint64_t*)v353;
        v32 = *(uint64_t*)v33;
        *(uint8_t*)(v1 - 0x47d) = v367;
        v24 = *(uint32_t*)v38;
    } else {
        *(uint8_t*)(v1 - 0x47d) = 0;
    }
    if (*(uint8_t*)(v1 - 0x47d) != 0) {
        if ((int64_t)v44 >= 0xd) {
            uint32_t v368 = runtime_memequal(v43, &g_bbb0a6, 0xd, v28, v27, v19, v17, v44, v43) /* arguments inferred */;
            v21 = *(uint64_t*)v22;
            v26 = *(uint64_t*)v35;
            v28 = *(uint8_t*)v37;
            v19 = *(uint64_t*)v20;
            v17 = *(uint64_t*)v18;
            v44 = *(uint64_t*)v352;
            v43 = *(uint64_t*)v353;
            v369 = v368;
        } else {
            v369 = 0;
        }
        if ((uint8_t)v369 == 0) {
            v370 = v44;
        } else {
            if (v44 < 0xd) {
                runtime_panicSliceB(0xd, v26, v44, v28, v369, v19, v17, v44, v43) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            v44 = v44 - 0xd;
            v370 = (uint32_t)(uint64_t)((int64_t)(0 - v44) >> 63) & 0xd;
            v43 = v43 + v370;
        }
        v27 = strconv_Atoi(v43, v44, v21, v28, v44, v19, v17, v370, v43) /* arguments inferred */;
        v21 = *(uint64_t*)v22;
        v19 = *(uint64_t*)v20;
        v17 = *(uint64_t*)v18;
        v28 = *(uint8_t*)v37;
        v29 = *(uint8_t*)v40;
        v30 = *(uint8_t*)v39;
        v25 = *(uint64_t*)v354;
        v31 = *(uint64_t*)v349;
        v26 = *(uint64_t*)v35;
        v24 = *(uint32_t*)v38;
        v32 = *(uint64_t*)v33;
    } else if (v44 != 7) {
    L_aebf31:
        bool v371 = (int64_t)v44 < 8;
        v372 = (v371) ? 0 : (uint32_t)((v32 & 0xffffffffffffff00) | (*(uint64_t*)v43 == 0x3d65636170732d2d));
        if (v372 != 0) {
            v373 = (v371) ? 0 : (0x3d65636170732d2d & 0xffffffffffffff00) | (*(uint64_t*)v43 == 0x3d65636170732d2d);
            if (v373 == 0) {
                v374 = v44;
            } else {
                if (v44 < 8) {
                    runtime_panicSliceB(8, v26, v44, v28, v27, v19, v17, v44, v43) /* arguments inferred */;
                    __no_fallthrough(); /* inferred after call */
                }
                v374 = v44 - 8;
                v44 = (uint32_t)(uint64_t)((int64_t)(0 - v374) >> 63) & 8;
                v43 = v43 + v44;
            }
            v24 = strconv_Atoi(v43, v374, v21, v28, v27, v19, v17, v44, v43) /* arguments inferred */;
            v21 = *(uint64_t*)v22;
            v19 = *(uint64_t*)v20;
            v17 = *(uint64_t*)v18;
            v28 = *(uint8_t*)v37;
            v29 = *(uint8_t*)v40;
            v30 = *(uint8_t*)v39;
            v25 = *(uint64_t*)v354;
            v31 = *(uint64_t*)v349;
            v26 = *(uint64_t*)v35;
            v27 = *(uint64_t*)v36;
            v32 = *(uint64_t*)v33;
        } else if (v44 != 0xe) {
            goto L_aec035;
        } else if (*(uint64_t*)v43 != 0x7472657664612d2d) {
            goto L_aec035;
        } else if (*(uint32_t*)(v43 + 8) != 0x2d657369) {
            goto L_aec035;
        } else if (*(uint16_t*)(v43 + 0xc) != 0x7069) {
            goto L_aec035;
        } else {
            uint64_t v375 = *(uint64_t*)v45;
            uint64_t v376;
            v32 = ((uint64_t (*)())v375)(v375, v26, v21, v28, v27, v19, v17, v44, v43, &rbx=v376) /* arguments inferred */;
            v21 = *(uint64_t*)v22;
            v19 = *(uint64_t*)v20;
            v17 = *(uint64_t*)v18;
            v28 = *(uint8_t*)v37;
            v29 = *(uint8_t*)v40;
            v30 = *(uint8_t*)v39;
            v25 = *(uint64_t*)v354;
            v31 = *(uint64_t*)v349;
            v27 = *(uint64_t*)v36;
            *(uint64_t*)v34 = v376;
            v26 = *(uint64_t*)v35;
            v24 = *(uint32_t*)v38;
        }
    } else if (*(uint32_t*)v43 != 0x70732d2d) {
        goto L_aebf31;
    } else if (*(uint16_t*)(v43 + 4) != 0x6361) {
        goto L_aebf31;
    } else if (*(uint8_t*)(v43 + 6) != 0x65) {
        goto L_aebf31;
    } else {
        uint64_t v377 = *(uint64_t*)v45;
        uint64_t v378 = ((uint64_t (*)())v377)(v377, v26, v21, v28, v27, v19, v17, v44, v43) /* arguments inferred */;
        v24 = strconv_Atoi(v378) /* arguments inferred */;
        v21 = *(uint64_t*)v22;
        v19 = *(uint64_t*)v20;
        v17 = *(uint64_t*)v18;
        v28 = *(uint8_t*)v37;
        v29 = *(uint8_t*)v40;
        v30 = *(uint8_t*)v39;
        v25 = *(uint64_t*)v354;
        v31 = *(uint64_t*)v349;
        v26 = *(uint64_t*)v35;
        v27 = *(uint64_t*)v36;
        v32 = *(uint64_t*)v33;
    }
    goto L_aeb727;
L_aec035:
    if ((int64_t)v44 >= 0xf) {
        uint8_t v379 = runtime_memequal(v43, &g_bbd26a, 0xf, v28, v27, v19, v17, v44, v43) /* arguments inferred */;
        v21 = *(uint64_t*)v22;
        v25 = *(uint64_t*)v354;
        v26 = *(uint64_t*)v35;
        v27 = *(uint64_t*)v36;
        v28 = *(uint8_t*)v37;
        v19 = *(uint64_t*)v20;
        v17 = *(uint64_t*)v18;
        v44 = *(uint64_t*)v352;
        v43 = *(uint64_t*)v353;
        *(uint8_t*)(v1 - 0x47e) = v379;
        v24 = *(uint32_t*)v38;
    } else {
        *(uint8_t*)(v1 - 0x47e) = 0;
    }
    if (*(uint8_t*)(v1 - 0x47e) == 0) {
        uint64_t v380 = v1 - 0x1e8;
        *(uint128_t*)v380 = unknown_xmm15_aeb6a1;
        uint64_t v381 = v1 - 0x1d8;
        *(uint128_t*)v381 = unknown_xmm15_aeb6a1;
        uint64_t v382 = runtime_convTstring(v43, v44, v21, v28, v27, v19, v17, v44, v43) /* arguments inferred */;
        *(uint64_t*)v380 = (uint64_t)&g_b27800;
        *(uint64_t*)(v1 - 0x1e0) = v382;
        *(uint64_t*)v381 = (uint64_t)&g_b27800;
        *(uint64_t*)(v1 - 0x1d0) = (uint64_t)&g_da2330;
        fmt_Fprintf(&g_da39a0, g_16cc6d8, &g_bc6b65, 0x14, v380, 2, 2) /* arguments inferred */;
        tx2_internal_console_Exit(2) /* arguments inferred */;
        v21 = *(uint64_t*)v22;
        v19 = *(uint64_t*)v20;
        v17 = *(uint64_t*)v18;
        v28 = *(uint8_t*)v37;
        v29 = *(uint8_t*)v40;
        v30 = *(uint8_t*)v39;
        v25 = *(uint64_t*)v354;
        v31 = *(uint64_t*)v349;
        v26 = *(uint64_t*)v35;
        v27 = *(uint64_t*)v36;
        v24 = *(uint32_t*)v38;
        v32 = *(uint64_t*)v33;
    } else {
        if ((int64_t)v44 >= 0xf) {
            uint32_t v383 = runtime_memequal(v43, &g_bbd26a, 0xf, v28, v27, v19, v17, v44, v43) /* arguments inferred */;
            v21 = *(uint64_t*)v22;
            v25 = *(uint64_t*)v354;
            v26 = *(uint64_t*)v35;
            v27 = *(uint64_t*)v36;
            v28 = *(uint8_t*)v37;
            v19 = *(uint64_t*)v20;
            v17 = *(uint64_t*)v18;
            v44 = *(uint64_t*)v352;
            v43 = *(uint64_t*)v353;
            v384 = v383;
            v24 = *(uint32_t*)v38;
        } else {
            v384 = 0;
        }
        if (v384 != 0) {
            if (v44 < 0xf) {
                runtime_panicSliceB(0xf, v26, v44, v28, v27, v19, v17, v44, v43) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            v44 = v44 - 0xf;
            v43 = v43 + ((uint32_t)(uint64_t)((int64_t)(0 - v44) >> 63) & 0xf);
        }
        v29 = *(uint8_t*)v40;
        v31 = *(uint64_t*)v349;
        *(uint64_t*)v34 = v44;
        v30 = *(uint8_t*)v39;
        v32 = v43;
    }
    goto L_aeb727;
}
