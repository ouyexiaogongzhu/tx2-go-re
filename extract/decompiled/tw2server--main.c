// assumes: go_internal_amd64 at 82 calls with inferred arguments
uint64_t main_main() {
    extern uint8_t g_19d6c02, g_19d6c01;
    extern uint64_t g_197ff60, g_197ff68, g_197dbd8, g_197f640, g_197f648, g_1980128, g_1980120, g_197f5d0, g_197f5d8, g_197f6d0, g_197f6d8, g_19d72c8, g_197dbe8;
    bool v32, v172;
    uint8_t v149, v178, v182;
    uint64_t v20, v21, v22, v23, v24, v25, v26, v27, v28, v31, v114, v116, v139, v161;
    uint8_t *v30;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint128_t v4 = xmm15;
    while (v1 - 0x280 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_c0a243;
        v2 = unknown_r14_c0a243;
        v3 = unknown_rbp_c0a243;
        v4 = unknown_xmm15_c0a243;
    }
    uint64_t v5 = v1 - 0x300;
    uint64_t v6 = v1 - 8;
    *(uint64_t*)v6 = v3;
    uint64_t v7 = v1 - 0x28;
    *(uint128_t*)v7 = v4;
    uint64_t v8 = v1 - 0x18;
    *(uint128_t*)v8 = v4;
    uint64_t v9 = v1 - 0x271;
    *(uint8_t*)v9 = 0;
    uint64_t v10 = tx2_internal_console_Enable(/* unknown arguments */);
    uint64_t v11 = v1 - 0x10;
    *(uint64_t*)v11 = v10;
    *(uint8_t*)v9 = 1;
    tx2_internal_console_StartDisclaimer(v10) /* arguments inferred */;
    uint64_t v12 = 1;
    uint64_t v13 = 0;
    uint64_t v14 = 0;
    uint64_t v15 = 0;
    uint64_t v16 = 0;
    uint64_t v17 = 0;
    uint64_t v18 = 0;
    uint64_t v19 = 0;
    while (true) {
        v20 = v1 - 0x258;
        *(uint64_t*)v20 = v13;
        v21 = v1 - 0x150;
        *(uint64_t*)v21 = v14;
        v22 = v1 - 0x274;
        *(uint8_t*)v22 = v19;
        v23 = v1 - 0x275;
        *(uint8_t*)v23 = v18;
        v24 = v1 - 0x272;
        *(uint8_t*)v24 = v17;
        v25 = v1 - 0x276;
        *(uint8_t*)v25 = v16;
        v26 = v1 - 0x273;
        *(uint8_t*)v26 = v15;
        v27 = g_197ff60;
        v28 = g_197ff68;
        if ((int64_t)v12 >= (int64_t)v28) break;
        if (v12 >= v28) {
            runtime_panicIndex(v12, v15, v28, v17, v16, v18, v19, v27, v28) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v29 = (v12 << 4) + v27;
        v30 = *(uint8_t **)v29;
        v31 = *(uint64_t*)(v29 + 8);
        v32 = v31 != 9;
        if (v32) goto L_c09399;
        if (*(uint64_t*)v30 != 0x75722d7972642d2d) goto L_c09399;
        if (v30[8] != 0x6e) goto L_c09399;
        v17 = 1;
    L_c092f4:
        v12 = v12 + 1;
    }
    uint64_t v34;
    uint64_t v33 = tx2_internal_config_ValidateListenIP(&g_cd230f, 6, v14, &rbx=v34) /* arguments inferred */;
    bool v35 = v33 == 0;
    if (!v35) {
        uint64_t v36 = v1 - 0xc8;
        *(uint128_t*)v36 = unknown_xmm15_c09817;
        uint64_t v37 = v1 - 0xb8;
        *(uint128_t*)v37 = unknown_xmm15_c09817;
        *(uint64_t*)v36 = (uint64_t)&g_c42c20;
        *(uint64_t*)(v1 - 0xc0) = (uint64_t)&g_1010600;
        if (!v35) v33 = *(uint64_t*)(v33 + 8);
        *(uint64_t*)v37 = v33;
        *(uint64_t*)(v1 - 0xb0) = v34;
        uint64_t v39;
        uint64_t v38;
        uint64_t v41;
        uint64_t v40;
        uint64_t v42;
        fmt_Fprintln(&g_1011dc0, g_197dbd8, v36, 2, 2, (uint64_t)&g_1010600, &rbx=v39, &rcx=v38, &rdi=v41, &rsi=v40, &r8=v42) /* arguments inferred */;
        v33 = tx2_internal_console_Exit(2, /*?*/ v39, /*?*/ v38, /*?*/ v41, /*?*/ v40, /*?*/ v42) /* arguments inferred */;
    }
    if (*(uint8_t*)v26 != 0) {
        uint64_t v43 = v1 - 0x118;
        *(uint128_t*)v43 = unknown_xmm15_c09817;
        *(uint64_t*)v43 = 0xc42c20;
        *(uint64_t*)(v1 - 0x110) = 0x10105f0;
        uint64_t v44 = fmt_Fprint(0x1011dc0, g_197dbe8, v43, 1, 1) /* arguments inferred */;
        *(uint8_t*)v9 = 0;
        return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v11))(v44) /* arguments inferred */;
    }
    if (*(uint8_t*)v25 != 0) {
        uint64_t v45 = v1 - 0xe8;
        *(uint128_t*)v45 = unknown_xmm15_c09817;
        uint64_t v46 = v1 - 0xd8;
        *(uint128_t*)v46 = unknown_xmm15_c09817;
        uint64_t v47 = g_197f648;
        *(uint64_t*)v45 = g_197f640;
        *(uint64_t*)(v1 - 0xe0) = v47;
        *(uint64_t*)v46 = 0xcdc04e;
        *(uint64_t*)(v1 - 0xd0) = 0xe;
        uint64_t v48 = path_filepath_Join(v45, 2, 2) /* arguments inferred */;
        uint64_t v49 = tx2_internal_logg_New(v48) /* arguments inferred */;
        uint64_t v50 = v1 - 0x168;
        *(uint64_t*)v50 = v49;
        uint64_t v51 = v1 - 0x128;
        *(uint128_t*)v51 = unknown_xmm15_c09cb0;
        *(uint64_t*)v51 = 0xc0a320;
        *(uint64_t*)(v1 - 0x120) = v49;
        *(uint64_t*)v8 = v51;
        *(uint8_t*)v9 = 3;
        main_announceLogPath(v49) /* arguments inferred */;
        uint64_t v52 = main_resetDB(*(uint64_t*)v50) /* arguments inferred */;
        *(uint8_t*)v9 = 1;
        uint64_t v53 = ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v8))(v52) /* arguments inferred */;
        *(uint8_t*)v9 = 0;
        return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v11))(v53) /* arguments inferred */;
    }
    if (*(uint8_t*)v24 != 0) {
        main_printEnvWarnings(0) /* arguments inferred */;
        uint64_t v55;
        uint8_t v54 = tx2_internal_selfcheck_Run(0x1011dc0, g_197dbe8, &rbx=v55) /* arguments inferred */;
        if (v54 == 0) tx2_internal_console_Exit(1, /*?*/ v55) /* arguments inferred */;
        *(uint8_t*)v9 = 0;
        uint64_t v56 = *(uint64_t*)(*(uint64_t*)v11);
        return ((uint64_t (*)())v56)(v56) /* arguments inferred */;
    }
    uint64_t v59;
    uint64_t v58;
    uint64_t v57 = tx2_internal_config_LoadPorts(v33, &rbx=v59, &rcx=v58) /* arguments inferred */;
    bool v60 = v59 == 0;
    if (!v60) {
        uint64_t v61 = v1 - 0x108;
        *(uint128_t*)v61 = unknown_xmm15_c098c8;
        if (!v60) v59 = *(uint64_t*)(v59 + 8);
        *(uint64_t*)v61 = v59;
        *(uint64_t*)(v1 - 0x100) = v58;
        uint64_t v63;
        uint64_t v62;
        uint64_t v65;
        uint64_t v64;
        uint64_t v66;
        uint64_t v67;
        fmt_Fprintf(&g_1011dc0, g_197dbd8, &g_cfaaf9, 0x1f, v61, 1, 1, &rbx=v63, &rcx=v62, &rdi=v65, &rsi=v64, &r8=v66, &r9=v67) /* arguments inferred */;
        v57 = tx2_internal_console_Exit(1, /*?*/ v63, /*?*/ v62, /*?*/ v65, /*?*/ v64, /*?*/ v66, /*?*/ v67) /* arguments inferred */;
    }
    uint64_t v70;
    uint64_t v69;
    uint64_t v68 = tx2_internal_config_LoadAoiRadius(v57, &rbx=v70, &rcx=v69) /* arguments inferred */;
    bool v71 = v70 == 0;
    if (!v71) {
        uint64_t v72 = v1 - 0x108;
        *(uint128_t*)v72 = unknown_xmm15_c0992f;
        if (!v71) v70 = *(uint64_t*)(v70 + 8);
        *(uint64_t*)v72 = v70;
        *(uint64_t*)(v1 - 0x100) = v69;
        uint64_t v74;
        uint64_t v73;
        uint64_t v76;
        uint64_t v75;
        uint64_t v77;
        uint64_t v78;
        fmt_Fprintf(&g_1011dc0, g_197dbd8, &g_cfab18, 0x1f, v72, 1, 1, &rbx=v74, &rcx=v73, &rdi=v76, &rsi=v75, &r8=v77, &r9=v78) /* arguments inferred */;
        v68 = tx2_internal_console_Exit(1, /*?*/ v74, /*?*/ v73, /*?*/ v76, /*?*/ v75, /*?*/ v77, /*?*/ v78) /* arguments inferred */;
    }
    uint64_t v80;
    uint64_t v79 = tx2_internal_config_LoadAccountXML(v68, &rbx=v80) /* arguments inferred */;
    bool v81 = v79 == 0;
    if (!v81) {
        uint64_t v82 = v1 - 0x108;
        *(uint128_t*)v82 = unknown_xmm15_c09992;
        if (!v81) v79 = *(uint64_t*)(v79 + 8);
        *(uint64_t*)v82 = v79;
        *(uint64_t*)(v1 - 0x100) = v80;
        uint64_t v84;
        uint64_t v83;
        uint64_t v86;
        uint64_t v85;
        uint64_t v87;
        uint64_t v88;
        fmt_Fprintf(&g_1011dc0, g_197dbd8, &g_d02bdf, 0x25, v82, 1, 1, &rbx=v84, &rcx=v83, &rdi=v86, &rsi=v85, &r8=v87, &r9=v88) /* arguments inferred */;
        tx2_internal_console_Exit(1, /*?*/ v84, /*?*/ v83, /*?*/ v86, /*?*/ v85, /*?*/ v87, /*?*/ v88) /* arguments inferred */;
    }
    uint64_t v89 = v1 - 0xe8;
    *(uint128_t*)v89 = unknown_xmm15_c09992;
    uint64_t v90 = v1 - 0xd8;
    *(uint128_t*)v90 = unknown_xmm15_c09992;
    uint64_t v91 = g_197f648;
    *(uint64_t*)v89 = g_197f640;
    *(uint64_t*)(v1 - 0xe0) = v91;
    *(uint64_t*)v90 = (uint64_t)&g_cdc04e;
    *(uint64_t*)(v1 - 0xd0) = 0xe;
    uint64_t v92 = path_filepath_Join(v89, 2, 2) /* arguments inferred */;
    uint64_t v93 = tx2_internal_logg_New(v92) /* arguments inferred */;
    uint64_t v94 = v1 - 0x170;
    *(uint64_t*)v94 = v93;
    uint64_t v95 = v1 - 0x138;
    *(uint128_t*)v95 = unknown_xmm15_c09a60;
    *(uint64_t*)v95 = (uint64_t)main_main_func2 /* 0xc0a2c0 */;
    *(uint64_t*)(v1 - 0x130) = v93;
    uint64_t v96 = v1 - 0x20;
    *(uint64_t*)v96 = v95;
    *(uint8_t*)v9 = 5;
    if (g_19d6c02 != 0) {
        uint64_t v97 = tx2_internal_config_PortsPath(v93) /* arguments inferred */;
        uint64_t v99;
        uint64_t v100;
        uint64_t v98 = runtime_concatstring2(v1 - 0x200, &g_ce19de, 0x11, v97, &rbx=v99, &rdi=v100) /* arguments inferred */;
        tx2_internal_logg___Logger__Info(*(uint64_t*)v94, v98, /*?*/ v99, /*?*/ v100) /* arguments inferred */;
        v93 = *(uint64_t*)v94;
    }
    if (g_19d6c01 != 0) {
        uint64_t v101 = tx2_internal_config_AoiRadiusSummary(v93) /* arguments inferred */;
        uint64_t v102 = runtime_concatstring2(v1 - 0x220, &g_cebe56, 0x16, v101) /* arguments inferred */;
        uint64_t v103 = tx2_internal_logg___Logger__Info(*(uint64_t*)v94, v102) /* arguments inferred */;
        uint64_t v104 = tx2_internal_config_AoiMaxPlayersSummary(v103) /* arguments inferred */;
        uint64_t v105 = runtime_concatstring2(v1 - 0x240, &g_cebe6c, 0x16, v104) /* arguments inferred */;
        uint64_t v106 = tx2_internal_logg___Logger__Info(*(uint64_t*)v94, v105) /* arguments inferred */;
        uint64_t v107 = tx2_internal_config_NpcAoiSummary(v106) /* arguments inferred */;
        uint64_t v108 = runtime_concatstring2(v1 - 0x1a0, &g_ce57d0, 0x13, v107) /* arguments inferred */;
        uint64_t v109 = tx2_internal_logg___Logger__Info(*(uint64_t*)v94, v108) /* arguments inferred */;
        uint64_t v110 = tx2_internal_config_PetSummary(v109) /* arguments inferred */;
        uint64_t v112;
        uint64_t v113;
        uint64_t v111 = runtime_concatstring2(v1 - 0x1c0, &g_cf6482, 0x1c, v110, &rbx=v112, &rdi=v113) /* arguments inferred */;
        tx2_internal_logg___Logger__Info(*(uint64_t*)v94, v111, /*?*/ v112, /*?*/ v113) /* arguments inferred */;
        v93 = g_1980128;
        v114 = g_1980120;
        if (v93 != 0) {
            uint64_t v115 = v1 - 0x270;
            *(uint64_t*)v115 = v93;
            v116 = 0;
            while (true) {
                uint64_t v117 = v1 - 0x248;
                *(uint64_t*)v117 = v116;
                uint64_t v118 = v1 - 0x140;
                *(uint64_t*)v118 = v114;
                uint64_t v120;
                uint64_t v122;
                uint64_t v121;
                uint64_t v119 = runtime_concatstring2(v1 - 0x1e0, &g_cebe82, 0x16, *(uint64_t*)v114, *(uint64_t*)(v114 + 8), &rbx=v120, &rdi=v122, &rsi=v121) /* arguments inferred */;
                v93 = tx2_internal_logg___Logger__Info(*(uint64_t*)v94, v119, /*?*/ v120, /*?*/ v122, /*?*/ v121) /* arguments inferred */;
                v116 = *(uint64_t*)v117 + 1;
                if ((int64_t)*(uint64_t*)v115 <= (int64_t)v116) break;
                v114 = *(uint64_t*)v118 + 0x10;
            }
        }
    }
    uint64_t v123 = tx2_internal_server_Banner(v93) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v94, v123) /* arguments inferred */;
    main_announceLogPath(*(uint64_t*)v94) /* arguments inferred */;
    main_printEnvWarnings(*(uint64_t*)v94) /* arguments inferred */;
    uint64_t v124 = g_197f5d8;
    uint64_t v125 = g_197f5d0;
    uint64_t v126 = g_197f6d0;
    uint64_t v127 = g_197f6d8;
    *(uint128_t*)v5 = unknown_xmm15_c09de0;
    uint64_t v128 = v1 - 0x2f8;
    *(uint128_t*)v128 = unknown_xmm15_c09de0;
    uint64_t v129 = v1 - 0x2e8;
    *(uint128_t*)v129 = unknown_xmm15_c09de0;
    *(uint128_t*)(v1 - 0x2d8) = unknown_xmm15_c09de0;
    *(uint64_t*)v5 = v125;
    *(uint64_t*)v128 = v124;
    *(uint64_t*)(v1 - 0x2f0) = v126;
    *(uint64_t*)v129 = v127;
    uint64_t v132;
    uint64_t v131;
    uint64_t v130 = tx2_internal_store_New(&g_10134a0, *(uint64_t*)v94, v124, &rbx=v132, &rcx=v131) /* arguments inferred */;
    if (v132 != 0) {
        uint64_t v133 = v1 - 0x260;
        *(uint64_t*)v133 = v132;
        uint64_t v134 = v1 - 0x158;
        *(uint64_t*)v134 = v131;
        uint64_t v135 = v1 - 0x180;
        *(uint64_t*)v135 = v130;
        tx2_internal_logg___Logger__Error(*(uint64_t*)v94, &g_cef864, 0x18) /* arguments inferred */;
        uint64_t v136 = v1 - 0xc8;
        *(uint128_t*)v136 = unknown_xmm15_c09e80;
        uint64_t v137 = v1 - 0xb8;
        *(uint128_t*)v137 = unknown_xmm15_c09e80;
        uint64_t v138 = runtime_convTstring(&g_cef864, 0x18) /* arguments inferred */;
        *(uint64_t*)v136 = (uint64_t)&g_c42c20;
        *(uint64_t*)(v1 - 0xc0) = v138;
        v139 = *(uint64_t*)v133;
        if (v139 != 0) v139 = *(uint64_t*)(v139 + 8);
        *(uint64_t*)v137 = v139;
        *(uint64_t*)(v1 - 0xb0) = *(uint64_t*)v134;
        uint64_t v141;
        uint64_t v140;
        uint64_t v143;
        uint64_t v142;
        uint64_t v144;
        uint64_t v145;
        fmt_Fprintf(&g_1011dc0, g_197dbd8, &g_d0a5ef, 0x2c, v136, 2, 2, &rbx=v141, &rcx=v140, &rdi=v143, &rsi=v142, &r8=v144, &r9=v145) /* arguments inferred */;
        tx2_internal_console_Exit(1, /*?*/ v141, /*?*/ v140, /*?*/ v143, /*?*/ v142, /*?*/ v144, /*?*/ v145) /* arguments inferred */;
        v130 = *(uint64_t*)v135;
    }
    uint64_t v146 = v1 - 0xf8;
    *(uint128_t*)v146 = unknown_xmm15_c09e3a;
    *(uint64_t*)v146 = (uint64_t)main_main_func3 /* 0xc0a260 */;
    *(uint64_t*)(v1 - 0xf0) = v130;
    *(uint64_t*)v7 = v146;
    *(uint8_t*)v9 = 0xd;
    uint64_t v147 = tx2_internal_server_New(*(uint64_t*)v94, v130, v146) /* arguments inferred */;
    uint8_t v148 = *(uint8_t*)v22;
    v149 = (v148 == 0) ? ((uint64_t)v148 & 0xffffffffffffff00) | ((int64_t)g_19d72c8 > 0) : 0;
    uint64_t v150 = v1 - 0x178;
    *(uint64_t*)v150 = v147;
    uint64_t v151 = v1 - 0x310;
    *(uint64_t*)v151 = v6;
    uint64_t v152 = sub_465622(v147) /* arguments inferred */;
    *(uint64_t*)(v1 - 0xa8) = *(uint64_t*)v21;
    *(uint64_t*)(v1 - 0xa0) = *(uint64_t*)v20;
    *(uint8_t*)(v1 - 0x98) = v149;
    *(uint8_t*)(v1 - 0x97) = *(uint8_t*)v23;
    *(uint64_t*)v151 = *(uint64_t*)v151;
    uint64_t v153 = sub_465970(v152) /* arguments inferred */;
    uint64_t v155;
    uint64_t v154 = tx2_internal_server___Server__Start(v153, &rbx=v155) /* arguments inferred */;
    if (v154 != 0) {
        uint64_t v156 = v1 - 0x160;
        *(uint64_t*)v156 = v155;
        uint64_t v157 = v1 - 0x268;
        *(uint64_t*)v157 = v154;
        tx2_internal_logg___Logger__Error(*(uint64_t*)v94, 0xcd9553, 0xc, v154) /* arguments inferred */;
        uint64_t v158 = v1 - 0xc8;
        *(uint128_t*)v158 = unknown_xmm15_c0a053;
        uint64_t v159 = v1 - 0xb8;
        *(uint128_t*)v159 = unknown_xmm15_c0a053;
        uint64_t v160 = runtime_convTstring(0xcd9553, 0xc) /* arguments inferred */;
        *(uint64_t*)v158 = 0xc42c20;
        *(uint64_t*)(v1 - 0xc0) = v160;
        v161 = *(uint64_t*)v157;
        if (v161 != 0) v161 = *(uint64_t*)(v161 + 8);
        *(uint64_t*)v159 = v161;
        *(uint64_t*)(v1 - 0xb0) = *(uint64_t*)v156;
        uint64_t v163;
        uint64_t v162;
        uint64_t v165;
        uint64_t v164;
        uint64_t v166;
        uint64_t v167;
        fmt_Fprintf(0x1011dc0, g_197dbd8, 0xd0a5ef, 0x2c, v158, 2, 2, &rbx=v163, &rcx=v162, &rdi=v165, &rsi=v164, &r8=v166, &r9=v167) /* arguments inferred */;
        tx2_internal_console_Exit(1, /*?*/ v163, /*?*/ v162, /*?*/ v165, /*?*/ v164, /*?*/ v166, /*?*/ v167) /* arguments inferred */;
    }
    tx2_internal_server___Server__StartActCodes(*(uint64_t*)v150) /* arguments inferred */;
    tx2_internal_server___Server__WaitForSignal(*(uint64_t*)v150) /* arguments inferred */;
    tx2_internal_server___Server__Stop(*(uint64_t*)v150) /* arguments inferred */;
    uint64_t v168 = tx2_internal_logg___Logger__Info(*(uint64_t*)v94, 0xcd5e91, 9) /* arguments inferred */;
    *(uint8_t*)v9 = 5;
    uint64_t v169 = ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v7))(v168) /* arguments inferred */;
    *(uint8_t*)v9 = 1;
    ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v96))(v169) /* arguments inferred */;
    *(uint8_t*)v9 = 0;
    uint64_t v170 = *(uint64_t*)(*(uint64_t*)v11);
    return ((uint64_t (*)())v170)(v170) /* arguments inferred */;
L_c09399:
    uint64_t v171 = v1 - 0x248;
    *(uint64_t*)v171 = v28;
    if (v31 == 0xa) {
        if (*(uint64_t*)v30 != 0x2d74657365722d2d) {
            v28 = *(uint64_t*)v171;
            goto L_c093ec;
        }
        if (*(uint16_t*)(v30 + 8) != 0x6264) {
            v28 = *(uint64_t*)v171;
            goto L_c093ec;
        }
        v16 = 1;
        goto L_c092f4;
    }
L_c093ec:
    if (v32) {
    L_c09422:
        if (v31 != 7) {
        L_c0944d:
            v172 = v31 != 6;
            if (v172) {
            L_c09466:
                if (v31 != 2) goto L_c09489;
                if (*(uint16_t*)v30 != 0x682d) goto L_c09489;
                v15 = 1;
            } else if (*(uint32_t*)v30 != 0x65682d2d) {
                goto L_c09466;
            } else if (*(uint16_t*)(v30 + 4) == 0x706c) {
                v15 = 1;
            } else {
                goto L_c09466;
            }
        } else if (*(uint32_t*)v30 != 0x75712d2d) {
            goto L_c0944d;
        } else if (*(uint16_t*)(v30 + 4) != 0x6569) {
            goto L_c0944d;
        } else if (v30[6] != 0x74) {
            goto L_c0944d;
        } else {
            v18 = 1;
        }
    } else if (*(uint64_t*)v30 != 0x7474682d6f6e2d2d) {
        v28 = *(uint64_t*)v171;
        goto L_c09422;
    } else if (v30[8] != 0x70) {
        v28 = *(uint64_t*)v171;
        goto L_c09422;
    } else {
        v19 = 1;
    }
    goto L_c092f4;
L_c09489:
    *(uint64_t*)v171 = v12;
    if (!v172) {
        if (*(uint32_t*)v30 != 0x69622d2d) goto L_c095af;
        if (*(uint16_t*)(v30 + 4) != 0x646e) goto L_c095af;
        uint64_t v173 = v12 + 1;
        if ((int64_t)v28 <= (int64_t)v173) {
            uint64_t v174 = v1 - 0x108;
            *(uint128_t*)v174 = unknown_xmm15_c092d8;
            *(uint64_t*)v174 = (uint64_t)&g_c42c20;
            *(uint64_t*)(v1 - 0x100) = (uint64_t)&g_10105e0;
            fmt_Fprintln(&g_1011dc0, g_197dbd8, v174, 1, 1, (uint64_t)&g_10105e0, v19, 0x75722d7972642d2d, v28) /* arguments inferred */;
            tx2_internal_console_Exit(2) /* arguments inferred */;
            v12 = *(uint64_t*)v171;
            v13 = *(uint64_t*)v20;
            v14 = *(uint64_t*)v21;
        } else {
            if (v28 <= v173) {
                runtime_panicIndex(v173, v15, v28, v17, v16, v18, v19, 0x75722d7972642d2d, v28) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            *(uint64_t*)v171 = v173;
            uint64_t v175 = v27 + (v173 << 4);
            v14 = strings_TrimSpace(*(uint64_t*)v175, *(uint64_t*)(v175 + 8), &rbx=v13) /* arguments inferred */;
            v12 = *(uint64_t*)v171;
        }
        v15 = *(uint8_t*)v26;
        v16 = *(uint8_t*)v25;
        v17 = *(uint8_t*)v24;
        v18 = *(uint8_t*)v23;
        v19 = *(uint8_t*)v22;
        goto L_c092f4;
    }
L_c095af:
    uint64_t v176 = v1 - 0x250;
    *(uint64_t*)v176 = v31;
    uint64_t v177 = v1 - 0x148;
    *(uint64_t*)v177 = (uint64_t)v30;
    if ((int64_t)v31 >= 7) {
        v178 = runtime_memequal(v30, &g_cd3765, 7, v17, v16, v18, v19, 0x75722d7972642d2d, v28) /* arguments inferred */;
        v15 = *(uint8_t*)v26;
        v16 = *(uint8_t*)v25;
        v17 = *(uint8_t*)v24;
        v18 = *(uint8_t*)v23;
        v19 = *(uint8_t*)v22;
        v30 = *(uint8_t **)v177;
        v31 = *(uint64_t*)v176;
    } else {
        v178 = 0;
    }
    if (v178 == 0) {
        uint64_t v179 = v1 - 0xc8;
        *(uint128_t*)v179 = unknown_xmm15_c092d8;
        uint64_t v180 = v1 - 0xb8;
        *(uint128_t*)v180 = unknown_xmm15_c092d8;
        uint64_t v181 = runtime_convTstring(v30, v31) /* arguments inferred */;
        *(uint64_t*)v179 = (uint64_t)&g_c42c20;
        *(uint64_t*)(v1 - 0xc0) = v181;
        *(uint64_t*)v180 = (uint64_t)&g_c42c20;
        *(uint64_t*)(v1 - 0xb0) = (uint64_t)&g_10105f0;
        fmt_Fprintf(&g_1011dc0, g_197dbd8, &g_ce7aad, 0x14, v179, 2, 2) /* arguments inferred */;
        tx2_internal_console_Exit(2) /* arguments inferred */;
        v12 = *(uint64_t*)v171;
        v13 = *(uint64_t*)v20;
        v14 = *(uint64_t*)v21;
        v15 = *(uint8_t*)v26;
        v16 = *(uint8_t*)v25;
        v17 = *(uint8_t*)v24;
        v18 = *(uint8_t*)v23;
        v19 = *(uint8_t*)v22;
    } else {
        if ((int64_t)v31 >= 7) {
            v182 = runtime_memequal(v30, &g_cd3765, 7, v17, v16, v18, v19, 0x75722d7972642d2d) /* arguments inferred */;
            v15 = *(uint8_t*)v26;
            v16 = *(uint8_t*)v25;
            v17 = *(uint8_t*)v24;
            v18 = *(uint8_t*)v23;
            v19 = *(uint8_t*)v22;
            v30 = *(uint8_t **)v177;
            v31 = *(uint64_t*)v176;
        } else {
            v182 = 0;
        }
        if (v182 != 0) {
            if (v31 < 7) {
                runtime_panicSliceB(7, v15, v31, v17, v16, v18, v19, 0x75722d7972642d2d) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            v31 = v31 - 7;
            v30 = v30 + (uint64_t)((uint32_t)(uint64_t)((int64_t)(0 - v31) >> 63) & 7);
        }
        v14 = strings_TrimSpace(v30, v31, v31, v17, v16, v18, v19, 0x75722d7972642d2d, &rbx=v13) /* arguments inferred */;
        v12 = *(uint64_t*)v171;
        v15 = *(uint8_t*)v26;
        v16 = *(uint8_t*)v25;
        v17 = *(uint8_t*)v24;
        v18 = *(uint8_t*)v23;
        v19 = *(uint8_t*)v22;
    }
    goto L_c092f4;
}
