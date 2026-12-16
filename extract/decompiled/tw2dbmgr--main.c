struct s_77d000_1 {
    uint8_t pad_0[0x80];
    uint64_t field_80;
    uint8_t pad_88[0x10];
    uint64_t field_98;
};
// assumes: go_internal_amd64 at 110 calls with inferred arguments
uint64_t main_main() {
    extern uint8_t g_b518cd;
    extern uint32_t g_b52420;
    extern uint64_t g_afc748, g_afc740, g_afc750, g_afb2d8, g_afb2c8, g_afc320, g_afc328, g_afc230, g_afc238, g_afc330, g_afc338, g_aead00, g_aead08;
    uint8_t v197, v202, v205, v208, v214;
    uint64_t v26, v27, v28, v29, v30, v31, v32, v33, v35, v36, v56, v58, v72, v107, v121, v190, v191, v192, v215, v216;
    flags_t v206;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint128_t v4 = xmm15;
    while (v1 - 0x2b8 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_77e785;
        v2 = unknown_r14_77e785;
        v3 = unknown_rbp_77e785;
        v4 = unknown_xmm15_77e785;
    }
    uint64_t v5 = v1 - 0x338;
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v6 = v1 - 0x20;
    *(uint128_t*)v6 = v4;
    uint64_t v7 = v1 - 0x18;
    *(uint128_t*)v7 = v4;
    uint64_t v8 = v1 - 0x2a9;
    *(uint8_t*)v8 = 0;
    uint64_t v9 = tx2_internal_console_Enable(/* unknown arguments */);
    uint64_t v10 = v1 - 0x10;
    *(uint64_t*)v10 = v9;
    *(uint8_t*)v8 = 1;
    tx2_internal_console_StartDisclaimer(v9) /* arguments inferred */;
    uint64_t v11 = g_afc748;
    uint64_t v12 = g_afc740;
    uint64_t v13 = g_afc750;
    if (v11 < 1) {
        runtime_panicSliceB(1) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v14 = v1 - 0x290;
    *(uint64_t*)v14 = 0;
    uint64_t v15 = ((uint32_t)(uint64_t)((int64_t)(0 - (v13 - 1)) >> 63) & 0x10) + v12;
    uint64_t v16 = v1 - 0x160;
    *(uint64_t*)v16 = v15;
    uint64_t v17 = v11 - 1;
    uint64_t v18 = v1 - 0x278;
    *(uint64_t*)v18 = v17;
    uint64_t v19 = 0;
    uint64_t v20 = 0;
    uint64_t v21 = 0;
    uint64_t v22 = 0;
    uint64_t v23 = 0;
    uint64_t v24 = 0;
    uint64_t v25 = 0;
    while (true) {
        v26 = v1 - 0x198;
        *(uint64_t*)v26 = v24;
        v27 = v1 - 0x2a8;
        *(uint64_t*)v27 = v19;
        v28 = v1 - 0x2a0;
        *(uint64_t*)v28 = v23;
        v29 = v1 - 0x1a0;
        *(uint64_t*)v29 = v20;
        v30 = v1 - 0x298;
        *(uint64_t*)v30 = v21;
        v31 = v1 - 0x180;
        *(uint64_t*)v31 = v22;
        v32 = v1 - 0x2aa;
        *(uint8_t*)v32 = v25;
        v33 = *(uint64_t*)v14;
        if ((int64_t)v33 >= (int64_t)v17) break;
        if (v33 >= v17) {
            runtime_panicIndex(v33, v20, v17, v22, v21, v23, v24, v25, v33) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v34 = (v33 << 4) + v15;
        v35 = *(uint64_t*)v34;
        v36 = *(uint64_t*)(v34 + 8);
        if (v36 != 0xa) goto L_77d23d;
        if (*(uint64_t*)v35 != 0x7473696765722d2d) goto L_77d23d;
        if (*(uint16_t*)(v35 + 8) != 0x7972) goto L_77d23d;
        if ((int64_t)(v33 + 1) >= (int64_t)v17) {
            uint64_t v37 = v1 - 0x130;
            *(uint128_t*)v37 = unknown_xmm15_77d058;
            uint64_t v38 = runtime_convTstring(v35, v36, v17, v22, v21, v23, v24, v25, v36) /* arguments inferred */;
            *(uint64_t*)v37 = (uint64_t)&g_794a40;
            *(uint64_t*)(v1 - 0x128) = v38;
            main_fatal(&g_7d4192, 0x12, v37, 1, 1) /* arguments inferred */;
            v17 = *(uint64_t*)v18;
            v15 = *(uint64_t*)v16;
            v21 = *(uint64_t*)v30;
            v22 = *(uint64_t*)v31;
            v23 = *(uint64_t*)v28;
            v24 = *(uint64_t*)v26;
            v25 = *(uint8_t*)v32;
            v19 = 0;
            v20 = 0;
        } else {
            *(uint64_t*)v14 = v33 + 1;
            if (v33 + 1 >= v17) {
                runtime_panicIndex(v33 + 1, v20, v17, v22, v21, v23, v24, v25, v36) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint64_t v39 = v15 + ((v33 + 1) << 4);
            v20 = *(uint64_t*)v39;
            v19 = *(uint64_t*)(v39 + 8);
        }
    L_77d0be:
        *(uint64_t*)v14 = *(uint64_t*)v14 + 1;
    }
    uint64_t v41;
    uint64_t v40 = tx2_internal_config_ValidateExternalIP(&g_7cd5fd, 0xa, v20, v19, v21, v23, v24, v25, v33, &rbx=v41) /* arguments inferred */;
    bool v42 = v40 == 0;
    if (!v42) {
        uint64_t v43 = v1 - 0xd0;
        *(uint128_t*)v43 = unknown_xmm15_77da13;
        uint64_t v44 = v1 - 0xc0;
        *(uint128_t*)v44 = unknown_xmm15_77da13;
        *(uint64_t*)v43 = (uint64_t)&g_794a40;
        *(uint64_t*)(v1 - 0xc8) = (uint64_t)&g_8afb40;
        if (!v42) v40 = *(uint64_t*)(v40 + 8);
        *(uint64_t*)v44 = v40;
        *(uint64_t*)(v1 - 0xb8) = v41;
        uint64_t v46;
        uint64_t v45;
        uint64_t v48;
        uint64_t v47;
        uint64_t v49;
        fmt_Fprintln(&g_8b06c0, g_afb2c8, v43, 2, 2, (uint64_t)&g_8afb40, &rbx=v46, &rcx=v45, &rdi=v48, &rsi=v47, &r8=v49) /* arguments inferred */;
        v40 = tx2_internal_console_Exit(2, /*?*/ v46, /*?*/ v45, /*?*/ v48, /*?*/ v47, /*?*/ v49) /* arguments inferred */;
    }
    uint64_t v52;
    uint64_t v51;
    uint64_t v50 = tx2_internal_config_LoadPorts(v40, &rbx=v52, &rcx=v51) /* arguments inferred */;
    bool v53 = v52 == 0;
    if (!v53) {
        uint64_t v54 = v1 - 0x130;
        *(uint128_t*)v54 = unknown_xmm15_77da90;
        if (!v53) v52 = *(uint64_t*)(v52 + 8);
        *(uint64_t*)v54 = v52;
        *(uint64_t*)(v1 - 0x128) = v51;
        v50 = main_fatal(&g_7dead8, 0x1a, v54, 1, 1) /* arguments inferred */;
    }
    uint64_t v55 = *(uint64_t*)v27;
    if (v55 == 0) {
        v56 = tx2_internal_config_RegistryAddr(v50, &rbx=v55) /* arguments inferred */;
    } else {
        v56 = *(uint64_t*)v29;
    }
    *(uint64_t*)v27 = v55;
    *(uint64_t*)v29 = v56;
    uint64_t v57 = *(uint64_t*)v30;
    if (v57 == 0) {
        v58 = tx2_internal_config_DBAddr(v56, &rbx=v57) /* arguments inferred */;
    } else {
        v58 = *(uint64_t*)v31;
    }
    *(uint64_t*)v30 = v57;
    *(uint64_t*)v31 = v58;
    uint64_t v60;
    uint64_t v59 = tx2_internal_config_ValidateListenIP(&g_7cc408, 8, v58, &rbx=v60) /* arguments inferred */;
    bool v61 = v59 == 0;
    if (!v61) {
        uint64_t v62 = v1 - 0xd0;
        *(uint128_t*)v62 = unknown_xmm15_77db4c;
        uint64_t v63 = v1 - 0xc0;
        *(uint128_t*)v63 = unknown_xmm15_77db4c;
        *(uint64_t*)v62 = (uint64_t)&g_794a40;
        *(uint64_t*)(v1 - 0xc8) = (uint64_t)&g_8afb40;
        if (!v61) v59 = *(uint64_t*)(v59 + 8);
        *(uint64_t*)v63 = v59;
        *(uint64_t*)(v1 - 0xb8) = v60;
        uint64_t v65;
        uint64_t v64;
        uint64_t v67;
        uint64_t v66;
        uint64_t v68;
        fmt_Fprintln(&g_8b06c0, g_afb2c8, v62, 2, 2, (uint64_t)&g_8afb40, &rbx=v65, &rcx=v64, &rdi=v67, &rsi=v66, &r8=v68) /* arguments inferred */;
        tx2_internal_console_Exit(2, /*?*/ v65, /*?*/ v64, /*?*/ v67, /*?*/ v66, /*?*/ v68) /* arguments inferred */;
    }
    uint64_t v69 = *(uint64_t*)v28;
    if (v69 == 0) {
        uint64_t v71;
        uint64_t v70 = os_Getenv(&g_7cede8, 0xc, &rbx=v71) /* arguments inferred */;
        v72 = strings_TrimSpace(v70, /*?*/ v71, &rbx=v69) /* arguments inferred */;
    } else {
        v72 = *(uint64_t*)v26;
    }
    *(uint64_t*)v28 = v69;
    *(uint64_t*)v26 = v72;
    uint64_t v73 = v1 - 0x90;
    *(uint128_t*)v73 = unknown_xmm15_77db4c;
    uint64_t v74 = v1 - 0x80;
    *(uint128_t*)v74 = unknown_xmm15_77db4c;
    uint64_t v75 = v1 - 0x70;
    *(uint128_t*)v75 = unknown_xmm15_77db4c;
    uint64_t v76 = g_afc328;
    *(uint64_t*)v73 = g_afc320;
    *(uint64_t*)(v1 - 0x88) = v76;
    *(uint64_t*)v74 = (uint64_t)&g_7ca675;
    *(uint64_t*)(v1 - 0x78) = 3;
    *(uint64_t*)v75 = (uint64_t)&g_7cd1f9;
    *(uint64_t*)(v1 - 0x68) = 9;
    uint64_t v77 = path_filepath_Join(v73, 3, 3) /* arguments inferred */;
    uint64_t v78 = tx2_internal_logg_New(v77) /* arguments inferred */;
    uint64_t v79 = v1 - 0x188;
    *(uint64_t*)v79 = v78;
    uint64_t v80 = v1 - 0x110;
    *(uint128_t*)v80 = unknown_xmm15_77dc98;
    *(uint64_t*)v80 = (uint64_t)main_main_func5 /* 0x77f0e0 */;
    *(uint64_t*)(v1 - 0x108) = v78;
    *(uint64_t*)v7 = v80;
    *(uint8_t*)v8 = 3;
    tx2_internal_logg___Logger__Info(v78, &g_7e89dd, 0x8a) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v79, &g_7e7650, 0x45) /* arguments inferred */;
    uint64_t v81 = runtime_concatstring2(v1 - 0x1e0, &g_7d52bb, 0x13, g_afc230, g_afc238) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v79, v81) /* arguments inferred */;
    uint64_t v82 = runtime_concatstring2(v1 - 0x200, &g_7d4138, 0x12, *(uint64_t*)v31, *(uint64_t*)v30) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v79, v82) /* arguments inferred */;
    uint64_t v83 = runtime_concatstring2(v1 - 0x220, &g_7d68b3, 0x14, *(uint64_t*)v29, *(uint64_t*)v27) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v79, v83) /* arguments inferred */;
    uint64_t v85;
    uint64_t v87;
    uint64_t v86;
    uint64_t v84 = runtime_concatstring2(v1 - 0x240, &g_7d52a8, 0x13, g_afc320, g_afc328, &rbx=v85, &rdi=v87, &rsi=v86) /* arguments inferred */;
    uint64_t v88 = tx2_internal_logg___Logger__Info(*(uint64_t*)v79, v84, /*?*/ v85, /*?*/ v87, /*?*/ v86) /* arguments inferred */;
    bool v89 = *(uint64_t*)v28 == 0;
    *(uint64_t*)v26 = v89 ? (uint64_t)&g_7cafa3 : *(uint64_t*)v26;
    *(uint64_t*)v28 = v89 ? 5 : *(uint64_t*)v28;
    if (g_b518cd != 0) {
        uint64_t v90 = tx2_internal_config_PortsPath(v88) /* arguments inferred */;
        uint64_t v92;
        uint64_t v93;
        uint64_t v91 = runtime_concatstring2(v1 - 0x260, &g_7d52ce, 0x13, v90, &rbx=v92, &rdi=v93) /* arguments inferred */;
        tx2_internal_logg___Logger__Info(*(uint64_t*)v79, v91, /*?*/ v92, /*?*/ v93) /* arguments inferred */;
    }
    tx2_internal_logg___Logger__Info(*(uint64_t*)v79, &g_7e89dd, 0x8a) /* arguments inferred */;
    uint64_t v94 = g_afc230;
    uint64_t v95 = g_afc238;
    uint64_t v96 = g_afc330;
    uint64_t v97 = g_afc338;
    *(uint128_t*)v5 = unknown_xmm15_77de8c;
    uint64_t v98 = v1 - 0x330;
    *(uint128_t*)v98 = unknown_xmm15_77de8c;
    uint64_t v99 = v1 - 0x320;
    *(uint128_t*)v99 = unknown_xmm15_77de8c;
    *(uint128_t*)(v1 - 0x310) = unknown_xmm15_77de8c;
    *(uint64_t*)v5 = v94;
    *(uint64_t*)v98 = v95;
    uint64_t v100 = v1 - 0x328;
    *(uint64_t*)v100 = v96;
    *(uint64_t*)v99 = v97;
    uint64_t v103;
    uint64_t v102;
    uint64_t v101 = tx2_internal_store_New(0x8b0d98, *(uint64_t*)v79, &rbx=v103, &rcx=v102) /* arguments inferred */;
    if (v103 != 0) {
        uint64_t v104 = v1 - 0x170;
        *(uint64_t*)v104 = v102;
        uint64_t v105 = v1 - 0x280;
        *(uint64_t*)v105 = v103;
        uint64_t v106 = v1 - 0x1a8;
        *(uint64_t*)v106 = v101;
        tx2_internal_logg___Logger__Error(*(uint64_t*)v79, 0x7dcd7b, 0x18) /* arguments inferred */;
        *(uint128_t*)(v1 - 0x130) = unknown_xmm15_77df26;
        v107 = *(uint64_t*)v105;
        if (v107 != 0) v107 = *(uint64_t*)(v107 + 8);
        *(uint64_t*)(v1 - 0x130) = v107;
        *(uint64_t*)(v1 - 0x128) = *(uint64_t*)v104;
        uint64_t v109;
        uint64_t v108;
        uint64_t v111;
        uint64_t v110;
        uint64_t v112;
        uint64_t v113;
        fmt_Fprintf(0x8b06c0, g_afb2c8, 0x7e1738, 0x1f, v1 - 0x130, 1, 1, &rbx=v109, &rcx=v108, &rdi=v111, &rsi=v110, &r8=v112, &r9=v113) /* arguments inferred */;
        tx2_internal_console_Exit(1, /*?*/ v109, /*?*/ v108, /*?*/ v111, /*?*/ v110, /*?*/ v112, /*?*/ v113) /* arguments inferred */;
        v101 = *(uint64_t*)v106;
    }
    uint64_t v114 = v1 - 0x120;
    *(uint128_t*)v114 = unknown_xmm15_77dee6;
    *(uint64_t*)v114 = 0x77f080;
    *(uint64_t*)(v1 - 0x118) = v101;
    *(uint64_t*)v6 = v114;
    *(uint8_t*)v8 = 7;
    uint64_t v115 = tx2_internal_remotedb_NewServer(*(uint64_t*)(*(uint64_t*)(v101 + 0x10) + 0x30), 0x8b0d70, *(uint64_t*)v79) /* arguments inferred */;
    uint64_t v116 = v1 - 0x1b8;
    *(uint64_t*)v116 = v115;
    uint64_t v118;
    uint64_t v117 = tx2_internal_remotedb___Server__Listen(v115, *(uint64_t*)v31, *(uint64_t*)v30, &rbx=v118) /* arguments inferred */;
    if (v117 != 0) {
        uint64_t v119 = v1 - 0x178;
        *(uint64_t*)v119 = v118;
        uint64_t v120 = v1 - 0x288;
        *(uint64_t*)v120 = v117;
        tx2_internal_logg___Logger__Error(*(uint64_t*)v79, 0x7d2030, 0x10, v117) /* arguments inferred */;
        *(uint128_t*)(v1 - 0x130) = unknown_xmm15_77e058;
        v121 = *(uint64_t*)v120;
        if (v121 != 0) v121 = *(uint64_t*)(v121 + 8);
        *(uint64_t*)(v1 - 0x130) = v121;
        *(uint64_t*)(v1 - 0x128) = *(uint64_t*)v119;
        uint64_t v123;
        uint64_t v122;
        uint64_t v125;
        uint64_t v124;
        uint64_t v126;
        uint64_t v127;
        fmt_Fprintf(0x8b06c0, g_afb2c8, 0x7cc372, 7, v1 - 0x130, 1, 1, &rbx=v123, &rcx=v122, &rdi=v125, &rsi=v124, &r8=v126, &r9=v127) /* arguments inferred */;
        tx2_internal_console_Exit(1, /*?*/ v123, /*?*/ v122, /*?*/ v125, /*?*/ v124, /*?*/ v126, /*?*/ v127) /* arguments inferred */;
    }
    uint64_t v128 = tx2_internal_remotedb___Server__Addr(*(uint64_t*)v116) /* arguments inferred */;
    *(uint128_t*)(v1 - 0x130) = unknown_xmm15_77e0d7;
    uint64_t v129 = runtime_convTstring(v128) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x130) = 0x794a40;
    *(uint64_t*)(v1 - 0x128) = v129;
    uint64_t v130 = fmt_Sprintf(0x7e838b, 0x5e, v1 - 0x130, 1, 1) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v79, v130) /* arguments inferred */;
    struct s_77d000_1 *v131 = (struct s_77d000_1 *)*(uint64_t*)v116;
    if (v131->field_80 == 0) {
        tx2_internal_logg___Logger__Info(*(uint64_t*)v79, 0x7e8013, 0x54) /* arguments inferred */;
    } else {
        uint64_t v132 = v131->field_98;
        *(uint128_t*)(v1 - 0x130) = unknown_xmm15_77e133;
        uint64_t v133 = runtime_convT64(v132) /* arguments inferred */;
        *(uint64_t*)(v1 - 0x130) = 0x7942c0;
        *(uint64_t*)(v1 - 0x128) = v133;
        uint64_t v135;
        uint64_t v137;
        uint64_t v136;
        uint64_t v134 = fmt_Sprintf(0x7e8e6c, 0xd5, v1 - 0x130, 1, 1, &rbx=v135, &rdi=v137, &rsi=v136) /* arguments inferred */;
        tx2_internal_logg___Logger__Info(*(uint64_t*)v79, v134, /*?*/ v135, /*?*/ v137, /*?*/ v136) /* arguments inferred */;
    }
    uint64_t v138 = runtime_newobject(0x7a5ee0) /* arguments inferred */;
    uint64_t v139 = v1 - 0x138;
    *(uint64_t*)v139 = v138;
    *(uint128_t*)v138 = unknown_xmm15_77e1cc;
    uint64_t v140 = runtime_newobject(0x794340) /* arguments inferred */;
    uint64_t v141 = v1 - 0x140;
    *(uint64_t*)v141 = v140;
    uint64_t v143;
    uint64_t v142 = runtime_makechan(0x7936c0, 0, &rbx=v143) /* arguments inferred */;
    uint64_t v144 = v1 - 0x168;
    *(uint64_t*)v144 = v142;
    uint64_t *v145 = (uint64_t *)runtime_newobject(0x7ba5c0, /*?*/ v143) /* arguments inferred */;
    uint64_t v146 = v1 - 0x150;
    *(uint64_t*)v146 = (uint64_t)v145;
    *v145 = 0x77ef40;
    if (g_b52420 != 0) {
        uint64_t v147 = runtime_gcWriteBarrierCX(v145) /* arguments inferred */;
        uint64_t v148 = runtime_gcWriteBarrierCX(v147) /* arguments inferred */;
        uint64_t v149 = runtime_gcWriteBarrierDX(v148) /* arguments inferred */;
        uint64_t v150 = runtime_gcWriteBarrierBX(v149, *(uint64_t*)v139) /* arguments inferred */;
        runtime_gcWriteBarrierSI(v150) /* arguments inferred */;
    } else {
        v145[1] = *(uint64_t*)v141;
        v145[2] = *(uint64_t*)v79;
        v145[3] = *(uint64_t*)v116;
        v145[4] = *(uint64_t*)v139;
        v145[5] = *(uint64_t*)v144;
    }
    uint64_t v151 = v1 - 0x60;
    *(uint128_t*)v151 = unknown_xmm15_77e20e;
    uint64_t v152 = v1 - 0x50;
    *(uint128_t*)v152 = unknown_xmm15_77e20e;
    uint64_t v153 = v1 - 0x40;
    *(uint128_t*)v153 = unknown_xmm15_77e20e;
    uint64_t v154 = v1 - 0x30;
    *(uint128_t*)v154 = unknown_xmm15_77e20e;
    *(uint8_t*)v151 = 4;
    *(uint64_t*)(v1 - 0x58) = *(uint64_t*)v26;
    *(uint64_t*)v152 = *(uint64_t*)v28;
    *(uint64_t*)(v1 - 0x48) = *(uint64_t*)v31;
    *(uint64_t*)v153 = *(uint64_t*)v30;
    uint64_t v155 = runtime_newobject(0x7a6ee0, *(uint64_t*)v30, *(uint64_t*)v26) /* arguments inferred */;
    *(uint64_t*)v155 = 0x77ee00;
    if (g_b52420 != 0) {
        v155 = runtime_gcWriteBarrierDX(v155) /* arguments inferred */;
    } else {
        *(uint64_t*)(v155 + 8) = *(uint64_t*)v146;
    }
    *(uint128_t*)v5 = *(uint128_t*)v151;
    *(uint128_t*)v100 = *(uint128_t*)v152;
    *(uint128_t*)(v1 - 0x318) = *(uint128_t*)v153;
    *(uint128_t*)(v1 - 0x308) = *(uint128_t*)v154;
    uint64_t v158;
    uint64_t v157;
    uint64_t v159;
    uint64_t v160;
    uint64_t v161;
    uint64_t v162;
    uint64_t v156 = tx2_internal_cluster_DialRetry(0x8b0d70, *(uint64_t*)v79, *(uint64_t*)v29, *(uint64_t*)v27, 0, v155, 0, 0, 0x6fc23ac00, &rbx=v158, &rcx=v157, &r8=v159, &r9=v160, &r10=v161, &r11=v162) /* arguments inferred */;
    if (v158 == 0) {
        uint64_t v163 = v1 - 0x190;
        *(uint64_t*)v163 = v156;
        sync_atomic___Value__Store(*(uint64_t*)v139, 0x7bcd20, v156) /* arguments inferred */;
        uint64_t v164 = tx2_internal_cluster___Node__ID(*(uint64_t*)v163) /* arguments inferred */;
        *(uint128_t*)(v1 - 0x130) = unknown_xmm15_77e431;
        uint64_t v165 = runtime_convT32(v164) /* arguments inferred */;
        *(uint64_t*)(v1 - 0x130) = 0x794b80;
        *(uint64_t*)(v1 - 0x128) = v165;
        uint64_t v167;
        uint64_t v169;
        uint64_t v168;
        uint64_t v166 = fmt_Sprintf(0x7e4713, 0x2a, v1 - 0x130, 1, 1, &rbx=v167, &rdi=v169, &rsi=v168) /* arguments inferred */;
        tx2_internal_logg___Logger__Info(*(uint64_t*)v79, v166, /*?*/ v167, /*?*/ v169, /*?*/ v168) /* arguments inferred */;
    } else {
        tx2_internal_logg___Logger__Error(*(uint64_t*)v79, 0x7e7b70, 0x4c, /*?*/ v158, /*?*/ v157, /*?*/ v159, /*?*/ v160, /*?*/ v161, /*?*/ v162) /* arguments inferred */;
    }
    uint64_t v170 = runtime_makechan(0x7936c0, 0) /* arguments inferred */;
    uint64_t v171 = v1 - 0x1c0;
    *(uint64_t*)v171 = v170;
    uint64_t v172 = runtime_newobject(0x7942c0) /* arguments inferred */;
    uint64_t v173 = v1 - 0x148;
    *(uint64_t*)v173 = v172;
    uint64_t *v174 = (uint64_t *)runtime_newobject(0x7bc320) /* arguments inferred */;
    *v174 = 0x77e7a0;
    if (g_b52420 != 0) {
        uint64_t v175 = runtime_gcWriteBarrierCX(v174) /* arguments inferred */;
        v174 = (uint64_t *)runtime_gcWriteBarrierCX(v175) /* arguments inferred */;
    } else {
        v174[1] = *(uint64_t*)v116;
        v174[2] = *(uint64_t*)v139;
    }
    v174[4] = *(uint64_t*)v28;
    if (g_b52420 != 0) {
        uint64_t v176 = runtime_gcWriteBarrierCX(v174) /* arguments inferred */;
        uint64_t v177 = runtime_gcWriteBarrierCX(v176) /* arguments inferred */;
        uint64_t v178 = runtime_gcWriteBarrierCX(v177) /* arguments inferred */;
        v174 = (uint64_t *)runtime_gcWriteBarrierDX(v178) /* arguments inferred */;
    } else {
        v174[3] = *(uint64_t*)v26;
        v174[5] = *(uint64_t*)v173;
        v174[6] = *(uint64_t*)v79;
        v174[7] = *(uint64_t*)v171;
    }
    runtime_newproc(v174) /* arguments inferred */;
    uint64_t v179 = runtime_makechan(0x793680, 2) /* arguments inferred */;
    uint64_t v180 = v1 - 0x1b0;
    *(uint64_t*)v180 = v179;
    uint64_t v181 = v1 - 0xf0;
    *(uint128_t*)v181 = unknown_xmm15_77e5b6;
    uint64_t v182 = v1 - 0xe0;
    *(uint128_t*)v182 = unknown_xmm15_77e5b6;
    uint64_t v183 = g_aead08;
    *(uint64_t*)v181 = g_aead00;
    *(uint64_t*)(v1 - 0xe8) = v183;
    *(uint64_t*)v182 = 0x8b0eb0;
    *(uint64_t*)(v1 - 0xd8) = 0x8af8c0;
    os_signal_Notify(v179, v181, 2, 2) /* arguments inferred */;
    uint64_t v184 = v1 - 0xb0;
    *(uint128_t*)v184 = unknown_xmm15_77e621;
    uint64_t v185 = v1 - 0xa0;
    *(uint128_t*)v185 = unknown_xmm15_77e621;
    *(uint64_t*)v185 = *(uint64_t*)v180;
    *(uint64_t*)v184 = *(uint64_t*)v144;
    uint64_t v188;
    uint64_t v187;
    uint64_t v189;
    uint64_t v186 = runtime_selectgo(v184, v1 - 0x268, 0, 0, 2, 1, &rdi=v188, &rsi=v187, &r8=v189) /* arguments inferred */;
    if (v186 == 0) {
        runtime_closechan(*(uint64_t*)v171) /* arguments inferred */;
        v190 = tx2_internal_logg___Logger__Info(*(uint64_t*)v79, 0x7d5296, 0x12) /* arguments inferred */;
        *(uint8_t*)v8 = 3;
        v191 = ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v6))(v190) /* arguments inferred */;
        *(uint8_t*)v8 = 1;
        ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v7))(v191) /* arguments inferred */;
        *(uint8_t*)v8 = 0;
        v192 = *(uint64_t*)(*(uint64_t*)v10);
        return ((uint64_t (*)())v192)(v192) /* arguments inferred */;
    }
    if (v186 != 1) {
        runtime_panicSliceB(7) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v193 = *(uint64_t*)(*(uint64_t*)v146);
    ((uint64_t (*)())v193)(0x7dcddb, 0x18, v193, /*?*/ v188, /*?*/ v187, /*?*/ v189) /* arguments inferred */;
    runtime_closechan(*(uint64_t*)v171) /* arguments inferred */;
    v190 = tx2_internal_logg___Logger__Info(*(uint64_t*)v79, 0x7d5296, 0x12) /* arguments inferred */;
    *(uint8_t*)v8 = 3;
    v191 = ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v6))(v190) /* arguments inferred */;
    *(uint8_t*)v8 = 1;
    ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v7))(v191) /* arguments inferred */;
    *(uint8_t*)v8 = 0;
    v192 = *(uint64_t*)(*(uint64_t*)v10);
    return ((uint64_t (*)())v192)(v192) /* arguments inferred */;
L_77d23d:
    uint64_t v194 = v1 - 0x270;
    *(uint64_t*)v194 = v36;
    uint64_t v195 = v1 - 0x158;
    *(uint64_t*)v195 = v35;
    if ((int64_t)v36 >= 0xb) {
        uint32_t v196 = runtime_memequal(v35, &g_7cde44, 0xb, v22, v21, v23, v24, v25, v36) /* arguments inferred */;
        v17 = *(uint64_t*)v18;
        v15 = *(uint64_t*)v16;
        v20 = *(uint64_t*)v29;
        v21 = *(uint64_t*)v30;
        v22 = *(uint64_t*)v31;
        v23 = *(uint64_t*)v28;
        v24 = *(uint64_t*)v26;
        v25 = *(uint8_t*)v32;
        v36 = *(uint64_t*)v194;
        v35 = *(uint64_t*)v195;
        v197 = v196;
        v19 = *(uint64_t*)v27;
    } else {
        v197 = 0;
    }
    if (v197 == 0) {
        if (v36 != 8) goto L_77d48f;
        if (*(uint64_t*)v35 != 0x6e657473696c2d2d) goto L_77d48f;
        uint64_t v198 = *(uint64_t*)v14 + 1;
        if ((int64_t)v198 >= (int64_t)v17) {
            uint64_t v199 = v1 - 0x130;
            *(uint128_t*)v199 = unknown_xmm15_77d058;
            uint64_t v200 = runtime_convTstring(v35, v36, v17, v22, v21, v23, v24, v25, v36) /* arguments inferred */;
            *(uint64_t*)v199 = (uint64_t)&g_794a40;
            *(uint64_t*)(v1 - 0x128) = v200;
            main_fatal(&g_7d4192, 0x12, v199, 1, 1) /* arguments inferred */;
            v19 = *(uint64_t*)v27;
            v17 = *(uint64_t*)v18;
            v15 = *(uint64_t*)v16;
            v20 = *(uint64_t*)v29;
            v23 = *(uint64_t*)v28;
            v24 = *(uint64_t*)v26;
            v25 = *(uint8_t*)v32;
            v21 = 0;
            v22 = 0;
        } else {
            *(uint64_t*)v14 = v198;
            if (v198 >= v17) {
                runtime_panicIndex(v198, v20, v17, v22, v21, v23, v24, v25, v36) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint64_t v201 = v15 + (v198 << 4);
            v22 = *(uint64_t*)v201;
            v21 = *(uint64_t*)(v201 + 8);
        }
    } else {
        if ((int64_t)v36 >= 0xb) {
            v202 = runtime_memequal(v35, &g_7cde44, 0xb, v22, v21, v23, v24, v25, v36) /* arguments inferred */;
            v17 = *(uint64_t*)v18;
            v15 = *(uint64_t*)v16;
            v21 = *(uint64_t*)v30;
            v22 = *(uint64_t*)v31;
            v23 = *(uint64_t*)v28;
            v24 = *(uint64_t*)v26;
            v25 = *(uint8_t*)v32;
            v36 = *(uint64_t*)v194;
            v35 = *(uint64_t*)v195;
        } else {
            v202 = 0;
        }
        if (v202 != 0) {
            if (v36 < 0xb) {
                runtime_panicSliceB(0xb) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            v36 = v36 - 0xb;
            v35 = v35 + ((uint32_t)(uint64_t)((int64_t)(0 - v36) >> 63) & 0xb);
        }
        v19 = v36;
        v20 = v35;
    }
    goto L_77d0be;
L_77d48f:
    if ((int64_t)v36 >= 9) {
        uint8_t v203 = runtime_memequal(v35, &g_7ccd3a, 9, v22, v21, v23, v24, v25, v36) /* arguments inferred */;
        v17 = *(uint64_t*)v18;
        v15 = *(uint64_t*)v16;
        v20 = *(uint64_t*)v29;
        v21 = *(uint64_t*)v30;
        v22 = *(uint64_t*)v31;
        v23 = *(uint64_t*)v28;
        v24 = *(uint64_t*)v26;
        v25 = *(uint8_t*)v32;
        v36 = *(uint64_t*)v194;
        v35 = *(uint64_t*)v195;
        *(uint8_t*)(v1 - 0x2ab) = v203;
        v19 = *(uint64_t*)v27;
    } else {
        *(uint8_t*)(v1 - 0x2ab) = 0;
    }
    if (*(uint8_t*)(v1 - 0x2ab) == 0) {
        if (v36 != 6) {
        L_77d6f9:
            if ((int64_t)v36 >= 7) {
                uint32_t v204 = runtime_memequal(v35, &g_7cbc48, 7, v22, v21, v23, v24, v25, v36) /* arguments inferred */;
                v17 = *(uint64_t*)v18;
                v15 = *(uint64_t*)v16;
                v20 = *(uint64_t*)v29;
                v21 = *(uint64_t*)v30;
                v22 = *(uint64_t*)v31;
                v23 = *(uint64_t*)v28;
                v24 = *(uint64_t*)v26;
                v25 = *(uint8_t*)v32;
                v36 = *(uint64_t*)v194;
                v35 = *(uint64_t*)v195;
                v205 = v204;
                v19 = *(uint64_t*)v27;
            } else {
                v205 = 0;
            }
            if (v205 == 0) {
                if (v36 != 7) {
                    v206 = __flags_x86_subtract_subtract64(v36, 6);
                    goto L_77d884;
                }
                if (*(uint32_t*)v35 != 0x75712d2d) {
                    v206 = __flags_x86_subtract_subtract64(v36, 6);
                    goto L_77d884;
                }
                if (*(uint16_t*)(v35 + 4) != 0x6569) {
                    v206 = __flags_x86_subtract_subtract64(v36, 6);
                    goto L_77d884;
                }
                if (*(uint8_t*)(v35 + 6) != 0x74) {
                    v206 = __flags_x86_subtract_subtract64(v36, 6);
                    goto L_77d884;
                }
                v25 = 1;
            } else {
                if ((int64_t)v36 >= 7) {
                    uint32_t v207 = runtime_memequal(v35, &g_7cbc48, 7, v22, v21, v23, v24, v25, v36) /* arguments inferred */;
                    v17 = *(uint64_t*)v18;
                    v15 = *(uint64_t*)v16;
                    v20 = *(uint64_t*)v29;
                    v21 = *(uint64_t*)v30;
                    v22 = *(uint64_t*)v31;
                    v25 = *(uint8_t*)v32;
                    v36 = *(uint64_t*)v194;
                    v35 = *(uint64_t*)v195;
                    v208 = v207;
                    v19 = *(uint64_t*)v27;
                } else {
                    v208 = 0;
                }
                if (v208 != 0) {
                    if (v36 < 7) {
                        runtime_panicSliceB(7) /* arguments inferred */;
                        __no_fallthrough(); /* inferred after call */
                    }
                    v36 = v36 - 7;
                    v35 = v35 + ((uint32_t)(uint64_t)((int64_t)(0 - v36) >> 63) & 7);
                }
                v23 = v36;
                v24 = v35;
            }
        } else if (*(uint32_t*)v35 != 0x616e2d2d) {
            goto L_77d6f9;
        } else if (*(uint16_t*)(v35 + 4) != 0x656d) {
            goto L_77d6f9;
        } else {
            uint64_t v209 = *(uint64_t*)v14 + 1;
            if ((int64_t)v209 >= (int64_t)v17) {
                uint64_t v210 = v1 - 0x130;
                *(uint128_t*)v210 = unknown_xmm15_77d058;
                uint64_t v211 = runtime_convTstring(v35, v36, v17, v22, v21, v209, v24, v25, v36) /* arguments inferred */;
                *(uint64_t*)v210 = (uint64_t)&g_794a40;
                *(uint64_t*)(v1 - 0x128) = v211;
                main_fatal(&g_7d4192, 0x12, v210, 1, 1) /* arguments inferred */;
                v19 = *(uint64_t*)v27;
                v17 = *(uint64_t*)v18;
                v15 = *(uint64_t*)v16;
                v20 = *(uint64_t*)v29;
                v21 = *(uint64_t*)v30;
                v22 = *(uint64_t*)v31;
                v25 = *(uint8_t*)v32;
                v23 = 0;
                v24 = 0;
            } else {
                *(uint64_t*)v14 = v209;
                if (v209 >= v17) {
                    runtime_panicIndex(v209, v20, v17, v22, v21, v209, v24, v25, v36) /* arguments inferred */;
                    __no_fallthrough(); /* inferred after call */
                }
                uint64_t v212 = v15 + (v209 << 4);
                v24 = *(uint64_t*)v212;
                v23 = *(uint64_t*)(v212 + 8);
            }
        }
    } else {
        if ((int64_t)v36 >= 9) {
            uint32_t v213 = runtime_memequal(v35, &g_7ccd3a, 9, v22, v21, v23, v24, v25, v36) /* arguments inferred */;
            v17 = *(uint64_t*)v18;
            v15 = *(uint64_t*)v16;
            v20 = *(uint64_t*)v29;
            v23 = *(uint64_t*)v28;
            v24 = *(uint64_t*)v26;
            v25 = *(uint8_t*)v32;
            v36 = *(uint64_t*)v194;
            v35 = *(uint64_t*)v195;
            v214 = v213;
            v19 = *(uint64_t*)v27;
        } else {
            v214 = 0;
        }
        if (v214 != 0) {
            if (v36 < 9) {
                runtime_panicSliceB(9, v20, v36) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            v36 = v36 - 9;
            v35 = v35 + ((uint32_t)(uint64_t)((int64_t)(0 - v36) >> 63) & 9);
        }
        v21 = v36;
        v22 = v35;
    }
    goto L_77d0be;
L_77d884:
    if (!__x86_cond_ne(v206) && *(uint32_t*)v35 == 0x65682d2d && *(uint16_t*)(v35 + 4) == 0x706c) {
        v215 = v1 - 0x100;
        *(uint128_t*)v215 = unknown_xmm15_77d058;
        *(uint64_t*)v215 = (uint64_t)&g_794a40;
        *(uint64_t*)(v1 - 0xf8) = (uint64_t)&g_8afb30;
        v216 = fmt_Fprint(&g_8b06c0, g_afb2d8, v215, 1, 1, v23, v24, v25, v36) /* arguments inferred */;
        *(uint8_t*)v8 = 0;
        return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v10))(v216) /* arguments inferred */;
    }
    if (v36 == 2 && *(uint16_t*)v35 == 0x682d) {
        v215 = v1 - 0x100;
        *(uint128_t*)v215 = unknown_xmm15_77d058;
        *(uint64_t*)v215 = (uint64_t)&g_794a40;
        *(uint64_t*)(v1 - 0xf8) = (uint64_t)&g_8afb30;
        v216 = fmt_Fprint(&g_8b06c0, g_afb2d8, v215, 1, 1, v23, v24, v25, v36) /* arguments inferred */;
        *(uint8_t*)v8 = 0;
        return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v10))(v216) /* arguments inferred */;
    }
    uint64_t v217 = v1 - 0xd0;
    *(uint128_t*)v217 = unknown_xmm15_77d058;
    uint64_t v218 = v1 - 0xc0;
    *(uint128_t*)v218 = unknown_xmm15_77d058;
    uint64_t v219 = runtime_convTstring(v35, v36, v17, v22, v21, v23, v24, v25, v36) /* arguments inferred */;
    *(uint64_t*)v217 = (uint64_t)&g_794a40;
    *(uint64_t*)(v1 - 0xc8) = v219;
    *(uint64_t*)v218 = (uint64_t)&g_794a40;
    *(uint64_t*)(v1 - 0xb8) = (uint64_t)&g_8afb30;
    fmt_Fprintf(&g_8b06c0, g_afb2c8, &g_7d7dcb, 0x14, v217, 2, 2) /* arguments inferred */;
    tx2_internal_console_Exit(2) /* arguments inferred */;
    v17 = *(uint64_t*)v18;
    v15 = *(uint64_t*)v16;
    v19 = *(uint64_t*)v27;
    v20 = *(uint64_t*)v29;
    v21 = *(uint64_t*)v30;
    v22 = *(uint64_t*)v31;
    v23 = *(uint64_t*)v28;
    v24 = *(uint64_t*)v26;
    v25 = *(uint8_t*)v32;
    goto L_77d0be;
}
