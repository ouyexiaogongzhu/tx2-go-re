struct s_4fe560_1 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 85 calls with inferred arguments
uint64_t main_main() {
    extern uint8_t g_691c04;
    extern uint32_t g_692520;
    extern uint64_t g_63d2d8, g_63d2d0, g_63d2e0, g_63c098, g_63c088, g_63cf00, g_63cf08, g_633b70, g_633b78;
    uint8_t v148, v151, v152, v162;
    uint64_t v22, v23, v24, v25, v26, v28, v29, v30, v31, v32, v55, v59, v108;
    flags_t v149;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint128_t v4 = xmm15;
    while (v1 - 0x240 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_4ff545;
        v2 = unknown_r14_4ff545;
        v3 = unknown_rbp_4ff545;
        v4 = unknown_xmm15_4ff545;
    }
    uint64_t v5 = v1 - 0x2c0;
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v6 = v1 - 0x20;
    *(uint128_t*)v6 = v4;
    uint64_t v7 = v1 - 0x18;
    *(uint128_t*)v7 = v4;
    uint64_t v8 = v1 - 0x239;
    *(uint8_t*)v8 = 0;
    uint64_t v9 = tx2_internal_console_Enable(/* unknown arguments */);
    uint64_t v10 = v1 - 0x10;
    *(uint64_t*)v10 = v9;
    *(uint8_t*)v8 = 1;
    tx2_internal_console_StartDisclaimer(v9) /* arguments inferred */;
    uint64_t v11 = g_63d2d8;
    if (v11 < 1) {
        runtime_panicSliceB(1) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v12 = ((uint32_t)(uint64_t)((int64_t)(0 - (g_63d2e0 - 1)) >> 63) & 0x10) + g_63d2d0;
    uint64_t v13 = v1 - 0x140;
    *(uint64_t*)v13 = v12;
    uint64_t v14 = v11 - 1;
    uint64_t v15 = v1 - 0x220;
    *(uint64_t*)v15 = v14;
    uint64_t v16 = 0;
    uint64_t v17 = 0;
    uint64_t v18 = 0;
    uint64_t v19 = 0;
    uint64_t v20 = 0;
    uint64_t v21 = 0;
    while (true) {
        v22 = v1 - 0x230;
        *(uint64_t*)v22 = v19;
        v23 = v1 - 0x160;
        *(uint64_t*)v23 = v20;
        v24 = v1 - 0x238;
        *(uint64_t*)v24 = v17;
        v25 = v1 - 0x170;
        *(uint64_t*)v25 = v18;
        v26 = v1 - 0x23a;
        *(uint8_t*)v26 = v21;
        if ((int64_t)v16 >= (int64_t)v14) break;
        if (v16 >= v14) {
            runtime_panicIndex(v16, v17, v14, v19, v18, v20, v21) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v27 = (v16 << 4) + v12;
        v28 = *(uint64_t*)v27;
        v29 = *(uint64_t*)(v27 + 8);
        if (v29 == 2 && *(uint16_t*)v28 == 0x682d) {
            v30 = v1 - 0xf0;
            *(uint128_t*)v30 = unknown_xmm15_4fe5b8;
            *(uint64_t*)v30 = (uint64_t)&g_50e5c0;
            *(uint64_t*)(v1 - 0xe8) = (uint64_t)&g_565200;
            v31 = fmt_Fprint(&g_5659e8, g_63c098, v30, 1, 1, v20, v21, v16, v28) /* arguments inferred */;
            *(uint8_t*)v8 = 0;
            return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v10))(v31) /* arguments inferred */;
        }
        if (v29 == 6 && *(uint32_t*)v28 == 0x65682d2d && *(uint16_t*)(v28 + 4) == 0x706c) {
            v30 = v1 - 0xf0;
            *(uint128_t*)v30 = unknown_xmm15_4fe5b8;
            *(uint64_t*)v30 = (uint64_t)&g_50e5c0;
            *(uint64_t*)(v1 - 0xe8) = (uint64_t)&g_565200;
            v31 = fmt_Fprint(&g_5659e8, g_63c098, v30, 1, 1, v20, v21, v16, v28) /* arguments inferred */;
            *(uint8_t*)v8 = 0;
            return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v10))(v31) /* arguments inferred */;
        }
        if (v29 != 7) {
        L_4fe6c5:
            if (v29 != 0xa) goto L_4fe715;
            if (*(uint64_t*)v28 != 0x7473696765722d2d) goto L_4fe715;
            if (*(uint16_t*)(v28 + 8) != 0x7972) goto L_4fe715;
            v32 = v16 + 1;
            if ((int64_t)v32 >= (int64_t)v14) {
                v32 = v16;
            } else {
                if (v32 >= v14) {
                    runtime_panicIndex(v32, v17, v14, v19, v18, v20, v21, v16, v28) /* arguments inferred */;
                    __no_fallthrough(); /* inferred after call */
                }
                uint64_t v33 = v12 + (v32 << 4);
                v18 = *(uint64_t*)v33;
                v17 = *(uint64_t*)(v33 + 8);
            }
        } else if (*(uint32_t*)v28 != 0x75712d2d) {
            goto L_4fe6c5;
        } else if (*(uint16_t*)(v28 + 4) != 0x6569) {
            goto L_4fe6c5;
        } else if (*(uint8_t*)(v28 + 6) != 0x74) {
            goto L_4fe6c5;
        } else {
            v21 = 1;
            v32 = v16;
        }
    L_4fe60f:
        v16 = v32 + 1;
    }
    uint64_t v35;
    uint64_t v34 = tx2_internal_config_ValidateExternalIP(&g_532309, 0xa, v18, v17, v18, v20, v21, &rbx=v35) /* arguments inferred */;
    bool v36 = v34 == 0;
    if (!v36) {
        uint64_t v37 = v1 - 0xb0;
        *(uint128_t*)v37 = unknown_xmm15_4feb21;
        uint64_t v38 = v1 - 0xa0;
        *(uint128_t*)v38 = unknown_xmm15_4feb21;
        *(uint64_t*)v37 = (uint64_t)&g_50e5c0;
        *(uint64_t*)(v1 - 0xa8) = (uint64_t)&g_565210;
        if (!v36) v34 = *(uint64_t*)(v34 + 8);
        *(uint64_t*)v38 = v34;
        *(uint64_t*)(v1 - 0x98) = v35;
        uint64_t v40;
        uint64_t v39;
        uint64_t v42;
        uint64_t v41;
        fmt_Fprintln(&g_5659e8, g_63c088, v37, 2, 2, &rbx=v40, &rcx=v39, &rdi=v42, &rsi=v41) /* arguments inferred */;
        v34 = tx2_internal_console_Exit(2, /*?*/ v40, /*?*/ v39, /*?*/ v42, /*?*/ v41) /* arguments inferred */;
    }
    uint64_t v45;
    uint64_t v44;
    uint64_t v43 = tx2_internal_config_LoadPorts(v34, &rbx=v45, &rcx=v44) /* arguments inferred */;
    bool v46 = v45 == 0;
    if (!v46) {
        uint64_t v47 = v1 - 0xe0;
        *(uint128_t*)v47 = unknown_xmm15_4feba0;
        if (!v46) v45 = *(uint64_t*)(v45 + 8);
        *(uint64_t*)v47 = v45;
        *(uint64_t*)(v1 - 0xd8) = v44;
        uint64_t v49;
        uint64_t v48;
        uint64_t v51;
        uint64_t v50;
        uint64_t v52;
        uint64_t v53;
        fmt_Fprintf(&g_5659e8, g_63c088, &g_53b1d9, 0x1f, v47, 1, 1, &rbx=v49, &rcx=v48, &rdi=v51, &rsi=v50, &r8=v52, &r9=v53) /* arguments inferred */;
        v43 = tx2_internal_console_Exit(1, /*?*/ v49, /*?*/ v48, /*?*/ v51, /*?*/ v50, /*?*/ v52, /*?*/ v53) /* arguments inferred */;
    }
    uint64_t v54 = *(uint64_t*)v24;
    if (v54 == 0) {
        v55 = tx2_internal_config_RegistryAddr(v43, &rbx=v54) /* arguments inferred */;
    } else {
        v55 = *(uint64_t*)v25;
    }
    *(uint64_t*)v24 = v54;
    *(uint64_t*)v25 = v55;
    uint64_t v56 = *(uint64_t*)v22;
    if (v56 == 0) {
        uint64_t v58;
        uint64_t v57 = os_Getenv(&g_532e88, 0xc, &rbx=v58) /* arguments inferred */;
        v59 = strings_TrimSpace(v57, /*?*/ v58, &rbx=v56) /* arguments inferred */;
    } else {
        v59 = *(uint64_t*)v23;
    }
    uint64_t v60 = v1 - 0x90;
    *(uint128_t*)v60 = unknown_xmm15_4feba0;
    uint64_t v61 = v1 - 0x80;
    *(uint128_t*)v61 = unknown_xmm15_4feba0;
    uint64_t v62 = v1 - 0x70;
    *(uint128_t*)v62 = unknown_xmm15_4feba0;
    uint64_t v63 = g_63cf08;
    *(uint64_t*)v60 = g_63cf00;
    *(uint64_t*)(v1 - 0x88) = v63;
    *(uint64_t*)v61 = (uint64_t)&g_530c6f;
    *(uint64_t*)(v1 - 0x78) = 3;
    bool v64 = v56 == 0;
    uint64_t v65 = v64 ? 4 : v56;
    *(uint64_t*)v22 = v65;
    uint64_t v66 = v64 ? (uint64_t)&g_530f1e : v59;
    *(uint64_t*)v23 = v66;
    uint64_t v68;
    uint64_t v67 = runtime_concatstring2(0, v66, v65, &g_530e1a, 4, (uint64_t)&g_530f1e, v63, &rbx=v68) /* arguments inferred */;
    *(uint64_t*)v62 = v67;
    *(uint64_t*)(v1 - 0x68) = v68;
    uint64_t v69 = path_filepath_Join(v60, 3, 3) /* arguments inferred */;
    uint64_t v70 = tx2_internal_logg_New(v69) /* arguments inferred */;
    uint64_t v71 = v1 - 0x150;
    *(uint64_t*)v71 = v70;
    uint64_t v72 = v1 - 0x100;
    *(uint128_t*)v72 = unknown_xmm15_4fed30;
    *(uint64_t*)v72 = (uint64_t)main_main_func6 /* 0x4ffd00 */;
    *(uint64_t*)(v1 - 0xf8) = v70;
    *(uint64_t*)v7 = v72;
    *(uint8_t*)v8 = 3;
    if (g_691c04 != 0) {
        uint64_t v73 = tx2_internal_config_PortsPath(v70) /* arguments inferred */;
        uint64_t v75;
        uint64_t v76;
        uint64_t v74 = runtime_concatstring2(v1 - 0x1a0, &g_535481, 0x11, v73, &rbx=v75, &rdi=v76) /* arguments inferred */;
        tx2_internal_logg___Logger__Info(*(uint64_t*)v71, v74, /*?*/ v75, /*?*/ v76) /* arguments inferred */;
        v70 = *(uint64_t*)v71;
    }
    tx2_internal_logg___Logger__Info(v70, &g_540524, 0x8a) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v71, &g_53f479, 0x3c) /* arguments inferred */;
    uint64_t v77 = runtime_concatstring2(v1 - 0x1c0, &g_535cc9, 0x13, g_63cf00, g_63cf08) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v71, v77) /* arguments inferred */;
    uint64_t v78 = runtime_concatstring2(v1 - 0x1e0, &g_536766, 0x14, *(uint64_t*)v25, *(uint64_t*)v24) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v71, v78) /* arguments inferred */;
    uint64_t v79 = runtime_concatstring2(v1 - 0x200, &g_535cdc, 0x13, *(uint64_t*)v23, *(uint64_t*)v22) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v71, v79) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v71, &g_540524, 0x8a) /* arguments inferred */;
    uint64_t v80 = runtime_newobject(&g_523a20) /* arguments inferred */;
    uint64_t v81 = v1 - 0x180;
    *(uint64_t*)v81 = v80;
    uint64_t v82 = runtime_newobject(&g_518e80) /* arguments inferred */;
    uint64_t v83 = v1 - 0x118;
    *(uint64_t*)v83 = v82;
    *(uint128_t*)v82 = unknown_xmm15_4feed9;
    uint64_t v84 = runtime_makechan(&g_50d500, 0) /* arguments inferred */;
    uint64_t v85 = v1 - 0x168;
    *(uint64_t*)v85 = v84;
    uint64_t v86 = runtime_newobject(&g_51c900) /* arguments inferred */;
    uint64_t v87 = v1 - 0x120;
    *(uint64_t*)v87 = v86;
    uint64_t *v88 = (uint64_t *)runtime_newobject(&g_5228e0) /* arguments inferred */;
    uint64_t v89 = v1 - 0x128;
    *(uint64_t*)v89 = (uint64_t)v88;
    *v88 = (uint64_t)main_main_func1 /* 0x4ffbe0 */;
    if (g_692520 != 0) {
        uint64_t v90 = runtime_gcWriteBarrierCX(v88) /* arguments inferred */;
        uint64_t v91 = runtime_gcWriteBarrierCX(v90) /* arguments inferred */;
        runtime_gcWriteBarrierDX(v91) /* arguments inferred */;
    } else {
        v88[1] = *(uint64_t*)v87;
        v88[2] = *(uint64_t*)v71;
        v88[3] = *(uint64_t*)v85;
    }
    uint64_t v92 = v1 - 0x60;
    *(uint128_t*)v92 = unknown_xmm15_4fef20;
    uint64_t v93 = v1 - 0x50;
    *(uint128_t*)v93 = unknown_xmm15_4fef20;
    uint64_t v94 = v1 - 0x40;
    *(uint128_t*)v94 = unknown_xmm15_4fef20;
    uint64_t v95 = v1 - 0x30;
    *(uint128_t*)v95 = unknown_xmm15_4fef20;
    *(uint8_t*)v92 = 3;
    *(uint64_t*)(v1 - 0x58) = *(uint64_t*)v23;
    *(uint64_t*)v93 = *(uint64_t*)v22;
    uint64_t *v96 = (uint64_t *)runtime_newobject(&g_524aa0) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x130) = (uint64_t)v96;
    *v96 = (uint64_t)main_main_func2 /* 0x4ffa60 */;
    if (g_692520 != 0) {
        uint64_t v97 = runtime_gcWriteBarrierCX(v96) /* arguments inferred */;
        uint64_t v98 = runtime_gcWriteBarrierDX(v97) /* arguments inferred */;
        uint64_t v99 = runtime_gcWriteBarrierBX(v98, *(uint64_t*)v81) /* arguments inferred */;
        runtime_gcWriteBarrierSI(v99) /* arguments inferred */;
    } else {
        v96[1] = *(uint64_t*)v71;
        v96[2] = *(uint64_t*)v83;
        v96[3] = *(uint64_t*)v81;
        v96[4] = *(uint64_t*)v89;
    }
    uint64_t *v100 = (uint64_t *)runtime_newobject(&g_519680) /* arguments inferred */;
    *v100 = (uint64_t)main_main_func3 /* 0x4ff920 */;
    if (g_692520 != 0) {
        runtime_gcWriteBarrierBX(v100, *(uint64_t*)v71, (uint64_t)main_main_func3 /* 0x4ff920 */, v100 + 1 /* 8 bytes */) /* arguments inferred */;
    } else {
        v100[1] = *(uint64_t*)v71;
    }
    *(uint128_t*)v5 = *(uint128_t*)v92;
    *(uint128_t*)(v1 - 0x2b0) = *(uint128_t*)v93;
    *(uint128_t*)(v1 - 0x2a0) = *(uint128_t*)v94;
    *(uint128_t*)(v1 - 0x290) = *(uint128_t*)v95;
    uint64_t v103;
    uint64_t v102;
    uint64_t v101 = tx2_internal_cluster_Dial(&g_565ea0, &rbx=v103, &rcx=v102) /* arguments inferred */;
    uint64_t v104 = v1 - 0x158;
    *(uint64_t*)v104 = v101;
    if (v103 != 0) {
        uint64_t v105 = v1 - 0x148;
        *(uint64_t*)v105 = v102;
        uint64_t v106 = v1 - 0x228;
        *(uint64_t*)v106 = v103;
        tx2_internal_logg___Logger__Error(*(uint64_t*)v71, &g_537a4b, 0x15) /* arguments inferred */;
        uint64_t v107 = v1 - 0xe0;
        *(uint128_t*)v107 = unknown_xmm15_4ff160;
        v108 = *(uint64_t*)v106;
        if (v108 != 0) v108 = *(uint64_t*)(v108 + 8);
        *(uint64_t*)v107 = v108;
        *(uint64_t*)(v1 - 0xd8) = *(uint64_t*)v105;
        uint64_t v110;
        uint64_t v109;
        uint64_t v112;
        uint64_t v111;
        uint64_t v113;
        uint64_t v114;
        fmt_Fprintf(&g_5659e8, g_63c088, &g_53be89, 0x22, v107, 1, 1, &rbx=v110, &rcx=v109, &rdi=v112, &rsi=v111, &r8=v113, &r9=v114) /* arguments inferred */;
        tx2_internal_console_Exit(1, /*?*/ v110, /*?*/ v109, /*?*/ v112, /*?*/ v111, /*?*/ v113, /*?*/ v114) /* arguments inferred */;
        v101 = *(uint64_t*)v104;
    }
    sync_atomic___Value__Store(*(uint64_t*)v83, &g_527ac0, v101) /* arguments inferred */;
    uint64_t v115 = v1 - 0x110;
    *(uint128_t*)v115 = unknown_xmm15_4ff1f1;
    *(uint64_t*)v115 = (uint64_t)main_main_func7 /* 0x4ff8c0 */;
    *(uint64_t*)(v1 - 0x108) = *(uint64_t*)v104;
    *(uint64_t*)v6 = v115;
    *(uint8_t*)v8 = 7;
    uint64_t v116 = tx2_internal_cluster___Node__ID(*(uint64_t*)v104) /* arguments inferred */;
    uint64_t v117 = v1 - 0xe0;
    *(uint128_t*)v117 = unknown_xmm15_4ff236;
    uint64_t v118 = runtime_convT32(v116) /* arguments inferred */;
    *(uint64_t*)v117 = 0x50e6c0;
    *(uint64_t*)(v1 - 0xd8) = v118;
    uint64_t v119 = fmt_Sprintf(0x539b69, 0x1a, v117, 1, 1) /* arguments inferred */;
    uint64_t v120;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v71, v119, &rbx=v120) /* arguments inferred */;
    uint64_t *v121 = (uint64_t *)runtime_newobject(0x522820, /*?*/ v120) /* arguments inferred */;
    *v121 = 0x4ff5c0;
    if (g_692520 != 0) {
        uint64_t v122 = runtime_gcWriteBarrierCX(v121) /* arguments inferred */;
        uint64_t v123 = runtime_gcWriteBarrierDX(v122) /* arguments inferred */;
        v121 = (uint64_t *)runtime_gcWriteBarrierBX(v123, *(uint64_t*)v71) /* arguments inferred */;
    } else {
        v121[1] = *(uint64_t*)v85;
        v121[2] = *(uint64_t*)v81;
        v121[3] = *(uint64_t*)v71;
    }
    runtime_newproc(v121) /* arguments inferred */;
    uint64_t v124 = runtime_makechan(0x50d4c0, 1) /* arguments inferred */;
    uint64_t v125 = v1 - 0x178;
    *(uint64_t*)v125 = v124;
    uint64_t v126 = v1 - 0xd0;
    *(uint128_t*)v126 = unknown_xmm15_4ff327;
    uint64_t v127 = v1 - 0xc0;
    *(uint128_t*)v127 = unknown_xmm15_4ff327;
    uint64_t v128 = g_633b78;
    *(uint64_t*)v126 = g_633b70;
    *(uint64_t*)(v1 - 0xc8) = v128;
    *(uint64_t*)v127 = 0x565f40;
    *(uint64_t*)(v1 - 0xb8) = 0x5650b8;
    uint64_t v130;
    uint64_t v129;
    uint64_t v131;
    os_signal_Notify(v124, v126, 2, 2, &rbx=v130, &rcx=v129, &rdi=v131) /* arguments inferred */;
    uint64_t *v132 = (uint64_t *)runtime_newobject(0x51e140, /*?*/ v130, /*?*/ v129, /*?*/ v131) /* arguments inferred */;
    *v132 = 0x4ff560;
    if (g_692520 != 0) {
        uint64_t v133 = runtime_gcWriteBarrierCX(v132) /* arguments inferred */;
        v132 = (uint64_t *)runtime_gcWriteBarrierCX(v133) /* arguments inferred */;
    } else {
        v132[1] = *(uint64_t*)v125;
        v132[2] = *(uint64_t*)v89;
    }
    runtime_newproc(v132) /* arguments inferred */;
    runtime_chanrecv1(*(uint64_t*)v85, 0) /* arguments inferred */;
    struct s_4fe560_1 *v134 = (struct s_4fe560_1 *)*(uint64_t*)v81;
    uint64_t v135 = v1 - 0x210;
    uint64_t v136 = v134->field_0;
    *(uint64_t*)v135 = v134->field_8;
    uint64_t v137 = v1 - 0xb0;
    *(uint128_t*)v137 = unknown_xmm15_4ff405;
    uint64_t v138 = v1 - 0xa0;
    *(uint128_t*)v138 = unknown_xmm15_4ff405;
    uint64_t v139 = runtime_convT64(v136) /* arguments inferred */;
    *(uint64_t*)v137 = 0x50dfc0;
    *(uint64_t*)(v1 - 0xa8) = v139;
    uint64_t v140 = runtime_convT64(*(uint64_t*)v135) /* arguments inferred */;
    *(uint64_t*)v138 = 0x50dfc0;
    *(uint64_t*)(v1 - 0x98) = v140;
    uint64_t v141 = fmt_Sprintf(0x53f2d6, 0x3b, v137, 2, 2) /* arguments inferred */;
    uint64_t v142 = tx2_internal_logg___Logger__Info(*(uint64_t*)v71, v141) /* arguments inferred */;
    *(uint8_t*)v8 = 3;
    uint64_t v143 = ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v6))(v142) /* arguments inferred */;
    *(uint8_t*)v8 = 1;
    ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v7))(v143) /* arguments inferred */;
    *(uint8_t*)v8 = 0;
    uint64_t v144 = *(uint64_t*)(*(uint64_t*)v10);
    return ((uint64_t (*)())v144)(v144) /* arguments inferred */;
L_4fe715:
    uint64_t v145 = v1 - 0x208;
    *(uint64_t*)v145 = v16;
    uint64_t v146 = v1 - 0x138;
    *(uint64_t*)v146 = v28;
    uint64_t v147 = v1 - 0x218;
    *(uint64_t*)v147 = v29;
    if ((int64_t)v29 >= 0xb) {
        v148 = runtime_memequal(v28, &g_5326aa, 0xb, v19, v18, v20, v21, v16, v28) /* arguments inferred */;
        v14 = *(uint64_t*)v15;
        v12 = *(uint64_t*)v13;
        v17 = *(uint64_t*)v24;
        v18 = *(uint64_t*)v25;
        v19 = *(uint64_t*)v22;
        v20 = *(uint64_t*)v23;
        v21 = *(uint8_t*)v26;
        v16 = *(uint64_t*)v145;
        v28 = *(uint64_t*)v146;
        v29 = *(uint64_t*)v147;
    } else {
        v148 = 0;
    }
    if (v148 == 0) {
        if (v29 != 6) {
            v149 = __flags_x86_subtract_subtract64(v29, 7);
            goto L_4fe8a4;
        }
        if (*(uint32_t*)v28 != 0x616e2d2d) {
            v149 = __flags_x86_subtract_subtract64(v29, 7);
            goto L_4fe8a4;
        }
        if (*(uint16_t*)(v28 + 4) != 0x656d) {
            v149 = __flags_x86_subtract_subtract64(v29, 7);
            goto L_4fe8a4;
        }
        v32 = v16 + 1;
        if ((int64_t)v32 >= (int64_t)v14) {
            v32 = v16;
        } else {
            if (v32 >= v14) {
                runtime_panicIndex(v32, v17, v14, v19, v18, v20, v21, v16, v28) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint64_t v150 = v12 + (v32 << 4);
            v20 = *(uint64_t*)v150;
            v19 = *(uint64_t*)(v150 + 8);
        }
    } else {
        if ((int64_t)v29 >= 0xb) {
            v151 = runtime_memequal(v28, &g_5326aa, 0xb, v19, v18, v20, v21, v16, v28) /* arguments inferred */;
            v14 = *(uint64_t*)v15;
            v12 = *(uint64_t*)v13;
            v19 = *(uint64_t*)v22;
            v20 = *(uint64_t*)v23;
            v21 = *(uint8_t*)v26;
            v16 = *(uint64_t*)v145;
            v28 = *(uint64_t*)v146;
            v29 = *(uint64_t*)v147;
        } else {
            v151 = 0;
        }
        if (v151 != 0) {
            if (v29 < 0xb) {
                runtime_panicSliceB(0xb) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            v29 = v29 - 0xb;
            v28 = v28 + ((uint32_t)(uint64_t)((int64_t)(0 - v29) >> 63) & 0xb);
        }
        v17 = v29;
        v18 = v28;
        v32 = v16;
    }
    goto L_4fe60f;
L_4fe8a4:
    if (__x86_cond_ge(v149)) {
        v152 = runtime_memequal(v28, &g_53188e, 7, v19, v18, v20, v21, v16, v28) /* arguments inferred */;
        v14 = *(uint64_t*)v15;
        v12 = *(uint64_t*)v13;
        v17 = *(uint64_t*)v24;
        v18 = *(uint64_t*)v25;
        v19 = *(uint64_t*)v22;
        v20 = *(uint64_t*)v23;
        v21 = *(uint8_t*)v26;
        v16 = *(uint64_t*)v145;
        v28 = *(uint64_t*)v146;
        v29 = *(uint64_t*)v147;
    } else {
        v152 = 0;
    }
    if (v152 == 0) {
        uint64_t v153 = v1 - 0xb0;
        *(uint128_t*)v153 = unknown_xmm15_4fe5b8;
        uint64_t v154 = v1 - 0xa0;
        *(uint128_t*)v154 = unknown_xmm15_4fe5b8;
        uint64_t v155 = runtime_convTstring(v28, v29, v14, v19, v18, v20, v21, v16, v28) /* arguments inferred */;
        *(uint64_t*)v153 = (uint64_t)&g_50e5c0;
        *(uint64_t*)(v1 - 0xa8) = v155;
        *(uint64_t*)v154 = (uint64_t)&g_50e5c0;
        *(uint64_t*)(v1 - 0x98) = (uint64_t)&g_565200;
        uint64_t v157;
        uint64_t v156;
        uint64_t v159;
        uint64_t v158;
        uint64_t v160;
        uint64_t v161;
        fmt_Fprintf(&g_5659e8, g_63c088, &g_537076, 0x14, v153, 2, 2, &rbx=v157, &rcx=v156, &rdi=v159, &rsi=v158, &r8=v160, &r9=v161) /* arguments inferred */;
        tx2_internal_console_Exit(2, /*?*/ v157, /*?*/ v156, /*?*/ v159, /*?*/ v158, /*?*/ v160, /*?*/ v161) /* arguments inferred */;
        v14 = *(uint64_t*)v15;
        v12 = *(uint64_t*)v13;
        v32 = *(uint64_t*)v145;
        v17 = *(uint64_t*)v24;
        v18 = *(uint64_t*)v25;
        v19 = *(uint64_t*)v22;
        v20 = *(uint64_t*)v23;
        v21 = *(uint8_t*)v26;
    } else {
        if ((int64_t)v29 >= 7) {
            v162 = runtime_memequal(v28, &g_53188e, 7, v19, v18, v20, v21, v16, v28) /* arguments inferred */;
            v14 = *(uint64_t*)v15;
            v12 = *(uint64_t*)v13;
            v17 = *(uint64_t*)v24;
            v18 = *(uint64_t*)v25;
            v21 = *(uint8_t*)v26;
            v16 = *(uint64_t*)v145;
            v28 = *(uint64_t*)v146;
            v29 = *(uint64_t*)v147;
        } else {
            v162 = 0;
        }
        if (v162 != 0) {
            if (v29 < 7) {
                runtime_panicSliceB(7, v17, v29) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            v29 = v29 - 7;
            v28 = v28 + ((uint32_t)(uint64_t)((int64_t)(0 - v29) >> 63) & 7);
        }
        v19 = v29;
        v20 = v28;
        v32 = v16;
    }
    goto L_4fe60f;
}
