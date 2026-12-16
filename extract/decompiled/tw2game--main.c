struct s_515c00_1 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
};
// assumes: go_internal_amd64 at 98 calls with inferred arguments
uint64_t main_main() {
    extern uint8_t g_6a04c2;
    extern uint32_t g_6a0df0;
    extern uint64_t g_64bb28, g_64bb20, g_64bb30, g_64a908, g_64a8f8, g_64b750, g_64b758, g_6a0f30, g_5823d8, g_642370, g_642378;
    uint8_t v164, v167, v168, v178;
    uint64_t v23, v24, v25, v26, v27, v29, v30, v31, v32, v33, v57, v61, v125;
    flags_t v165;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint128_t v4 = xmm15;
    uint64_t v5 = mxcsr;
    while (v1 - 0x258 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_516d85;
        v2 = unknown_r14_516d85;
        v3 = unknown_rbp_516d85;
        v4 = unknown_xmm15_516d85;
        v5 = unknown_mxcsr_516d85;
    }
    uint64_t v6 = v1 - 0x2d8;
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v7 = v1 - 0x20;
    *(uint128_t*)v7 = v4;
    uint64_t v8 = v1 - 0x18;
    *(uint128_t*)v8 = v4;
    uint64_t v9 = v1 - 0x249;
    *(uint8_t*)v9 = 0;
    uint64_t v10 = tx2_internal_console_Enable(/* unknown arguments */);
    uint64_t v11 = v1 - 0x10;
    *(uint64_t*)v11 = v10;
    *(uint8_t*)v9 = 1;
    tx2_internal_console_StartDisclaimer(v10) /* arguments inferred */;
    uint64_t v12 = g_64bb28;
    if (v12 < 1) {
        runtime_panicSliceB(1) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v13 = ((uint32_t)(uint64_t)((int64_t)(0 - (g_64bb30 - 1)) >> 63) & 0x10) + g_64bb20;
    uint64_t v14 = v1 - 0x148;
    *(uint64_t*)v14 = v13;
    uint64_t v15 = v12 - 1;
    uint64_t v16 = v1 - 0x220;
    *(uint64_t*)v16 = v15;
    uint64_t v17 = 0;
    uint64_t v18 = 0;
    uint64_t v19 = 0;
    uint64_t v20 = 0;
    uint64_t v21 = 0;
    uint64_t v22 = 0;
    while (true) {
        v23 = v1 - 0x168;
        *(uint64_t*)v23 = v21;
        v24 = v1 - 0x230;
        *(uint64_t*)v24 = v20;
        v25 = v1 - 0x240;
        *(uint64_t*)v25 = v18;
        v26 = v1 - 0x178;
        *(uint64_t*)v26 = v19;
        v27 = v1 - 0x24a;
        *(uint8_t*)v27 = v22;
        if ((int64_t)v17 >= (int64_t)v15) break;
        if (v17 >= v15) {
            runtime_panicIndex(v17, v18, v15, v20, v19, v21, v22) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v28 = (v17 << 4) + v13;
        v29 = *(uint64_t*)v28;
        v30 = *(uint64_t*)(v28 + 8);
        if (v30 == 2 && *(uint16_t*)v29 == 0x682d) {
            v31 = v1 - 0x100;
            *(uint128_t*)v31 = unknown_xmm15_515c58;
            *(uint64_t*)v31 = (uint64_t)&g_525cc0;
            *(uint64_t*)(v1 - 0xf8) = (uint64_t)&g_5826e0;
            v32 = fmt_Fprint(&g_582ff8, g_64a908, v31, 1, 1, v21, v22, v17, v29) /* arguments inferred */;
            *(uint8_t*)v9 = 0;
            return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v11))(v32) /* arguments inferred */;
        }
        if (v30 == 6 && *(uint32_t*)v29 == 0x65682d2d && *(uint16_t*)(v29 + 4) == 0x706c) {
            v31 = v1 - 0x100;
            *(uint128_t*)v31 = unknown_xmm15_515c58;
            *(uint64_t*)v31 = (uint64_t)&g_525cc0;
            *(uint64_t*)(v1 - 0xf8) = (uint64_t)&g_5826e0;
            v32 = fmt_Fprint(&g_582ff8, g_64a908, v31, 1, 1, v21, v22, v17, v29) /* arguments inferred */;
            *(uint8_t*)v9 = 0;
            return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v11))(v32) /* arguments inferred */;
        }
        if (v30 != 7) {
        L_515d65:
            if (v30 != 0xa) goto L_515db5;
            if (*(uint64_t*)v29 != 0x7473696765722d2d) goto L_515db5;
            if (*(uint16_t*)(v29 + 8) != 0x7972) goto L_515db5;
            v33 = v17 + 1;
            if ((int64_t)v33 >= (int64_t)v15) {
                v33 = v17;
            } else {
                if (v33 >= v15) {
                    runtime_panicIndex(v33, v18, v15, v20, v19, v21, v22, v17, v29) /* arguments inferred */;
                    __no_fallthrough(); /* inferred after call */
                }
                uint64_t v34 = v13 + (v33 << 4);
                v19 = *(uint64_t*)v34;
                v18 = *(uint64_t*)(v34 + 8);
            }
        } else if (*(uint32_t*)v29 != 0x75712d2d) {
            goto L_515d65;
        } else if (*(uint16_t*)(v29 + 4) != 0x6569) {
            goto L_515d65;
        } else if (*(uint8_t*)(v29 + 6) != 0x74) {
            goto L_515d65;
        } else {
            v22 = 1;
            v33 = v17;
        }
    L_515caf:
        v17 = v33 + 1;
    }
    uint64_t v36;
    uint64_t v35 = tx2_internal_config_ValidateExternalIP(&g_54b901, 0xa, v19, v18, v19, v21, v22, &rbx=v36) /* arguments inferred */;
    bool v37 = v35 == 0;
    if (!v37) {
        uint64_t v38 = v1 - 0xb0;
        *(uint128_t*)v38 = unknown_xmm15_5161c1;
        uint64_t v39 = v1 - 0xa0;
        *(uint128_t*)v39 = unknown_xmm15_5161c1;
        *(uint64_t*)v38 = (uint64_t)&g_525cc0;
        *(uint64_t*)(v1 - 0xa8) = (uint64_t)&g_5826f0;
        if (!v37) v35 = *(uint64_t*)(v35 + 8);
        *(uint64_t*)v39 = v35;
        *(uint64_t*)(v1 - 0x98) = v36;
        uint64_t v41;
        uint64_t v40;
        uint64_t v43;
        uint64_t v42;
        uint64_t v44;
        fmt_Fprintln(&g_582ff8, g_64a8f8, v38, 2, 2, (uint64_t)&g_5826f0, &rbx=v41, &rcx=v40, &rdi=v43, &rsi=v42, &r8=v44) /* arguments inferred */;
        v35 = tx2_internal_console_Exit(2, /*?*/ v41, /*?*/ v40, /*?*/ v43, /*?*/ v42, /*?*/ v44) /* arguments inferred */;
    }
    uint64_t v47;
    uint64_t v46;
    uint64_t v45 = tx2_internal_config_LoadPorts(v35, &rbx=v47, &rcx=v46) /* arguments inferred */;
    bool v48 = v47 == 0;
    if (!v48) {
        uint64_t v49 = v1 - 0xf0;
        *(uint128_t*)v49 = unknown_xmm15_516240;
        if (!v48) v47 = *(uint64_t*)(v47 + 8);
        *(uint64_t*)v49 = v47;
        *(uint64_t*)(v1 - 0xe8) = v46;
        uint64_t v51;
        uint64_t v50;
        uint64_t v53;
        uint64_t v52;
        uint64_t v54;
        uint64_t v55;
        fmt_Fprintf(&g_582ff8, g_64a8f8, &g_554c47, 0x1f, v49, 1, 1, &rbx=v51, &rcx=v50, &rdi=v53, &rsi=v52, &r8=v54, &r9=v55) /* arguments inferred */;
        v45 = tx2_internal_console_Exit(1, /*?*/ v51, /*?*/ v50, /*?*/ v53, /*?*/ v52, /*?*/ v54, /*?*/ v55) /* arguments inferred */;
    }
    uint64_t v56 = *(uint64_t*)v25;
    if (v56 == 0) {
        v57 = tx2_internal_config_RegistryAddr(v45, &rbx=v56) /* arguments inferred */;
    } else {
        v57 = *(uint64_t*)v26;
    }
    *(uint64_t*)v25 = v56;
    *(uint64_t*)v26 = v57;
    uint64_t v58 = *(uint64_t*)v24;
    if (v58 == 0) {
        uint64_t v60;
        uint64_t v59 = os_Getenv(&g_54c496, 0xc, &rbx=v60) /* arguments inferred */;
        v61 = strings_TrimSpace(v59, /*?*/ v60, &rbx=v58) /* arguments inferred */;
    } else {
        v61 = *(uint64_t*)v23;
    }
    uint64_t v62 = v1 - 0x90;
    *(uint128_t*)v62 = unknown_xmm15_516240;
    uint64_t v63 = v1 - 0x80;
    *(uint128_t*)v63 = unknown_xmm15_516240;
    uint64_t v64 = v1 - 0x70;
    *(uint128_t*)v64 = unknown_xmm15_516240;
    uint64_t v65 = g_64b758;
    *(uint64_t*)v62 = g_64b750;
    *(uint64_t*)(v1 - 0x88) = v65;
    *(uint64_t*)v63 = (uint64_t)&g_54a22f;
    *(uint64_t*)(v1 - 0x78) = 3;
    bool v66 = v58 == 0;
    uint64_t v67 = v66 ? 4 : v58;
    *(uint64_t*)v24 = v67;
    uint64_t v68 = v66 ? (uint64_t)&g_54a560 : v61;
    *(uint64_t*)v23 = v68;
    uint64_t v70;
    uint64_t v69 = runtime_concatstring2(0, v68, v67, &g_54a408, 4, (uint64_t)&g_54a560, v65, &rbx=v70) /* arguments inferred */;
    *(uint64_t*)v64 = v69;
    *(uint64_t*)(v1 - 0x68) = v70;
    uint64_t v71 = path_filepath_Join(v62, 3, 3) /* arguments inferred */;
    uint64_t v72 = tx2_internal_logg_New(v71) /* arguments inferred */;
    uint64_t v73 = v1 - 0x158;
    *(uint64_t*)v73 = v72;
    uint64_t v74 = v1 - 0x110;
    *(uint128_t*)v74 = unknown_xmm15_5163d0;
    *(uint64_t*)v74 = (uint64_t)main_main_func6 /* 0x517800 */;
    *(uint64_t*)(v1 - 0x108) = v72;
    *(uint64_t*)v8 = v74;
    *(uint8_t*)v9 = 3;
    if (g_6a04c2 != 0) {
        uint64_t v75 = tx2_internal_config_PortsPath(v72) /* arguments inferred */;
        uint64_t v77;
        uint64_t v78;
        uint64_t v76 = runtime_concatstring2(v1 - 0x1a0, &g_54eb1a, 0x11, v75, &rbx=v77, &rdi=v78) /* arguments inferred */;
        v72 = tx2_internal_logg___Logger__Info(*(uint64_t*)v73, v76, /*?*/ v77, /*?*/ v78) /* arguments inferred */;
    }
    uint64_t v79 = tx2_internal_worldclock_StartMs(v72) /* arguments inferred */;
    uint64_t v80 = v1 - 0x248;
    *(uint64_t*)v80 = v79;
    uint128_t v81 = (uint128_t)g_6a0f30;
    flags_t v82 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm0=v81, src=(uint64_t)0);
    if (!__x86_cond_a(v82)) v81 = (uint128_t)g_5823d8;
    uint64_t v83 = v1 - 0x238;
    *(uint64_t*)v83 = v81;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v73, &g_55a84c, 0x8a) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v73, &g_55991c, 0x47) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v73, &g_559e17, 0x4e) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v73, &g_558f7b, 0x3a) /* arguments inferred */;
    uint64_t v84 = runtime_concatstring2(v1 - 0x1c0, &g_54fe80, 0x14, *(uint64_t*)v26, *(uint64_t*)v25) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v73, v84) /* arguments inferred */;
    uint64_t v85 = runtime_concatstring2(v1 - 0x1e0, &g_54f3d0, 0x13, *(uint64_t*)v23, *(uint64_t*)v24) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v73, v85) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v73, &g_559eb4, 0x50) /* arguments inferred */;
    uint64_t v86 = runtime_concatstring2(v1 - 0x200, &g_54f3aa, 0x13, g_64b750, g_64b758) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v73, v86) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v73, &g_55a84c, 0x8a) /* arguments inferred */;
    uint64_t v87 = tx2_internal_worldclock_LogLine(0) /* arguments inferred */;
    uint64_t v88 = v1 - 0xf0;
    *(uint128_t*)v88 = unknown_xmm15_5165e3;
    uint64_t v89 = runtime_convTstring(v87) /* arguments inferred */;
    *(uint64_t*)v88 = (uint64_t)&g_525cc0;
    uint64_t v90 = v1 - 0xe8;
    *(uint64_t*)v90 = v89;
    uint64_t v91 = fmt_Sprintf(&g_557369, 0x2a, v88, 1, 1) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v73, v91) /* arguments inferred */;
    uint64_t v93;
    uint64_t v92 = os_Getenv(&g_54c934, 0xd, &rbx=v93) /* arguments inferred */;
    uint64_t v95;
    uint64_t v94 = strings_TrimSpace(v92, /*?*/ v93, &rbx=v95) /* arguments inferred */;
    if (v95 == 0) {
        tx2_internal_logg___Logger__Info(*(uint64_t*)v73, &g_55a1a8, 0x58) /* arguments inferred */;
    } else {
        uint64_t v97;
        uint64_t v98;
        uint64_t v96 = runtime_concatstring3(0, &g_54f3bd, 0x13, v94, &rbx=v97, &rdi=v98) /* arguments inferred */;
        tx2_internal_logg___Logger__Info(*(uint64_t*)v73, v96, /*?*/ v97, /*?*/ v98) /* arguments inferred */;
    }
    uint64_t v99 = runtime_newobject(&g_5380a0) /* arguments inferred */;
    uint64_t v100 = v1 - 0x128;
    *(uint64_t*)v100 = v99;
    uint64_t v101 = runtime_newobject(&g_530da0) /* arguments inferred */;
    uint64_t v102 = v1 - 0x118;
    *(uint64_t*)v102 = v101;
    *(uint128_t*)v101 = unknown_xmm15_5166d6;
    uint64_t v103 = runtime_makechan(&g_524d80, 0) /* arguments inferred */;
    uint64_t v104 = v1 - 0x170;
    *(uint64_t*)v104 = v103;
    uint64_t v105 = runtime_newobject(&g_535260) /* arguments inferred */;
    uint64_t v106 = v1 - 0x120;
    *(uint64_t*)v106 = v105;
    uint64_t *v107 = (uint64_t *)runtime_newobject(&g_53b3a0) /* arguments inferred */;
    uint64_t v108 = v1 - 0x130;
    *(uint64_t*)v108 = (uint64_t)v107;
    *v107 = (uint64_t)main_main_func1 /* 0x5176e0 */;
    if (g_6a0df0 != 0) {
        uint64_t v109 = runtime_gcWriteBarrierCX(v107) /* arguments inferred */;
        uint64_t v110 = runtime_gcWriteBarrierCX(v109) /* arguments inferred */;
        runtime_gcWriteBarrierDX(v110) /* arguments inferred */;
    } else {
        v107[1] = *(uint64_t*)v106;
        v107[2] = *(uint64_t*)v73;
        v107[3] = *(uint64_t*)v104;
    }
    uint64_t v111 = v1 - 0x60;
    *(uint128_t*)v111 = unknown_xmm15_516718;
    uint64_t v112 = v1 - 0x50;
    *(uint128_t*)v112 = unknown_xmm15_516718;
    uint64_t v113 = v1 - 0x40;
    *(uint128_t*)v113 = unknown_xmm15_516718;
    uint64_t v114 = v1 - 0x30;
    *(uint128_t*)v114 = unknown_xmm15_516718;
    *(uint8_t*)v111 = 6;
    *(uint64_t*)(v1 - 0x58) = *(uint64_t*)v23;
    *(uint64_t*)v112 = *(uint64_t*)v24;
    uint64_t *v115 = (uint64_t *)runtime_newobject(&g_540260) /* arguments inferred */;
    *v115 = (uint64_t)main_main_func2 /* 0x517240 */;
    if (g_6a0df0 != 0) {
        uint64_t v116 = runtime_gcWriteBarrierCX(v115) /* arguments inferred */;
        uint64_t v117 = runtime_gcWriteBarrierDX(v116) /* arguments inferred */;
        v115 = (uint64_t *)runtime_gcWriteBarrierBX(v117, *(uint64_t*)v102) /* arguments inferred */;
    } else {
        v115[1] = *(uint64_t*)v100;
        v115[2] = *(uint64_t*)v73;
        v115[3] = *(uint64_t*)v102;
    }
    *(uint64_t*)(v1 - 0x138) = (uint64_t)v115;
    v115[4] = *(uint64_t*)v80;
    v115[5] = *(uint64_t*)v83;
    if (g_6a0df0 != 0) {
        runtime_gcWriteBarrierSI(v115) /* arguments inferred */;
    } else {
        v115[6] = *(uint64_t*)v108;
    }
    uint64_t *v118 = (uint64_t *)runtime_newobject(&g_531920) /* arguments inferred */;
    *v118 = (uint64_t)main_main_func3 /* 0x517100 */;
    if (g_6a0df0 != 0) {
        runtime_gcWriteBarrierBX(v118, *(uint64_t*)v73, (uint64_t)main_main_func3 /* 0x517100 */, v118 + 1 /* 8 bytes */) /* arguments inferred */;
    } else {
        v118[1] = *(uint64_t*)v73;
    }
    *(uint128_t*)v6 = *(uint128_t*)v111;
    *(uint128_t*)(v1 - 0x2c8) = *(uint128_t*)v112;
    *(uint128_t*)(v1 - 0x2b8) = *(uint128_t*)v113;
    *(uint128_t*)(v1 - 0x2a8) = *(uint128_t*)v114;
    uint64_t v121;
    uint64_t v120;
    uint64_t v119 = tx2_internal_cluster_DialRetry(0x5833e8, &rbx=v121, &rcx=v120) /* arguments inferred */;
    uint64_t v122 = v1 - 0x160;
    *(uint64_t*)v122 = v119;
    if (v121 != 0) {
        uint64_t v123 = v1 - 0x150;
        *(uint64_t*)v123 = v120;
        uint64_t v124 = v1 - 0x228;
        *(uint64_t*)v124 = v121;
        tx2_internal_logg___Logger__Error(*(uint64_t*)v73, 0x5511f4, 0x15) /* arguments inferred */;
        *(uint128_t*)v88 = unknown_xmm15_516989;
        v125 = *(uint64_t*)v124;
        if (v125 != 0) v125 = *(uint64_t*)(v125 + 8);
        *(uint64_t*)v88 = v125;
        *(uint64_t*)v90 = *(uint64_t*)v123;
        uint64_t v127;
        uint64_t v126;
        uint64_t v129;
        uint64_t v128;
        uint64_t v130;
        uint64_t v131;
        fmt_Fprintf(0x582ff8, g_64a8f8, 0x5559bc, 0x22, v88, 1, 1, &rbx=v127, &rcx=v126, &rdi=v129, &rsi=v128, &r8=v130, &r9=v131) /* arguments inferred */;
        tx2_internal_console_Exit(1, /*?*/ v127, /*?*/ v126, /*?*/ v129, /*?*/ v128, /*?*/ v130, /*?*/ v131) /* arguments inferred */;
        v119 = *(uint64_t*)v122;
    }
    sync_atomic___Value__Store(*(uint64_t*)v102, 0x540a20, v119) /* arguments inferred */;
    uint64_t v132 = v1 - 0xe0;
    *(uint128_t*)v132 = unknown_xmm15_516a20;
    *(uint64_t*)v132 = 0x5170a0;
    *(uint64_t*)(v1 - 0xd8) = *(uint64_t*)v122;
    *(uint64_t*)v7 = v132;
    *(uint8_t*)v9 = 7;
    uint64_t v133 = tx2_internal_cluster___Node__ID(*(uint64_t*)v122) /* arguments inferred */;
    *(uint128_t*)v88 = unknown_xmm15_516a65;
    uint64_t v134 = runtime_convT32(v133) /* arguments inferred */;
    *(uint64_t*)v88 = 0x525dc0;
    *(uint64_t*)v90 = v134;
    uint64_t v135 = fmt_Sprintf(0x559c00, 0x4b, v88, 1, 1) /* arguments inferred */;
    uint64_t v136;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v73, v135, &rbx=v136) /* arguments inferred */;
    uint64_t *v137 = (uint64_t *)runtime_newobject(0x53d480, /*?*/ v136) /* arguments inferred */;
    *v137 = 0x516e00;
    if (g_6a0df0 != 0) {
        uint64_t v138 = runtime_gcWriteBarrierCX(v137) /* arguments inferred */;
        uint64_t v139 = runtime_gcWriteBarrierDX(v138) /* arguments inferred */;
        v137 = (uint64_t *)runtime_gcWriteBarrierBX(v139, *(uint64_t*)v100) /* arguments inferred */;
    } else {
        v137[1] = *(uint64_t*)v104;
        v137[2] = *(uint64_t*)v73;
        v137[3] = *(uint64_t*)v100;
    }
    v137[4] = *(uint64_t*)v83;
    runtime_newproc(v137) /* arguments inferred */;
    uint64_t v140 = runtime_makechan(0x524d40, 1) /* arguments inferred */;
    uint64_t v141 = v1 - 0x180;
    *(uint64_t*)v141 = v140;
    uint64_t v142 = v1 - 0xd0;
    *(uint128_t*)v142 = unknown_xmm15_516b60;
    uint64_t v143 = v1 - 0xc0;
    *(uint128_t*)v143 = unknown_xmm15_516b60;
    uint64_t v144 = g_642378;
    *(uint64_t*)v142 = g_642370;
    *(uint64_t*)(v1 - 0xc8) = v144;
    *(uint64_t*)v143 = 0x583410;
    *(uint64_t*)(v1 - 0xb8) = 0x582520;
    uint64_t v146;
    uint64_t v145;
    uint64_t v147;
    os_signal_Notify(v140, v142, 2, 2, &rbx=v146, &rcx=v145, &rdi=v147) /* arguments inferred */;
    uint64_t *v148 = (uint64_t *)runtime_newobject(0x536aa0, /*?*/ v146, /*?*/ v145, /*?*/ v147) /* arguments inferred */;
    *v148 = 0x516da0;
    if (g_6a0df0 != 0) {
        uint64_t v149 = runtime_gcWriteBarrierCX(v148) /* arguments inferred */;
        v148 = (uint64_t *)runtime_gcWriteBarrierCX(v149) /* arguments inferred */;
    } else {
        v148[1] = *(uint64_t*)v141;
        v148[2] = *(uint64_t*)v108;
    }
    runtime_newproc(v148) /* arguments inferred */;
    runtime_chanrecv1(*(uint64_t*)v104, 0) /* arguments inferred */;
    struct s_515c00_1 *v150 = (struct s_515c00_1 *)*(uint64_t*)v100;
    uint64_t v151 = v1 - 0x210;
    uint64_t v152 = v150->field_8;
    *(uint64_t*)v151 = v150->field_10;
    uint64_t v153 = v1 - 0xb0;
    *(uint128_t*)v153 = unknown_xmm15_516c3a;
    uint64_t v154 = v1 - 0xa0;
    *(uint128_t*)v154 = unknown_xmm15_516c3a;
    uint64_t v155 = runtime_convT64(v152) /* arguments inferred */;
    *(uint64_t*)v153 = 0x5256c0;
    *(uint64_t*)(v1 - 0xa8) = v155;
    uint64_t v156 = runtime_convT64(*(uint64_t*)v151) /* arguments inferred */;
    *(uint64_t*)v154 = 0x5256c0;
    *(uint64_t*)(v1 - 0x98) = v156;
    uint64_t v157 = fmt_Sprintf(0x559dca, 0x4d, v153, 2, 2) /* arguments inferred */;
    uint64_t v158 = tx2_internal_logg___Logger__Info(*(uint64_t*)v73, v157) /* arguments inferred */;
    *(uint8_t*)v9 = 3;
    uint64_t v159 = ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v7))(v158) /* arguments inferred */;
    *(uint8_t*)v9 = 1;
    ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v8))(v159) /* arguments inferred */;
    *(uint8_t*)v9 = 0;
    uint64_t v160 = *(uint64_t*)(*(uint64_t*)v11);
    return ((uint64_t (*)())v160)(v160) /* arguments inferred */;
L_515db5:
    uint64_t v161 = v1 - 0x208;
    *(uint64_t*)v161 = v17;
    uint64_t v162 = v1 - 0x218;
    *(uint64_t*)v162 = v30;
    uint64_t v163 = v1 - 0x140;
    *(uint64_t*)v163 = v29;
    if ((int64_t)v30 >= 0xb) {
        v164 = runtime_memequal(v29, &g_54bca2, 0xb, v20, v19, v21, v22, v17, v29) /* arguments inferred */;
        v15 = *(uint64_t*)v16;
        v13 = *(uint64_t*)v14;
        v18 = *(uint64_t*)v25;
        v19 = *(uint64_t*)v26;
        v20 = *(uint64_t*)v24;
        v21 = *(uint64_t*)v23;
        v22 = *(uint8_t*)v27;
        v17 = *(uint64_t*)v161;
        v29 = *(uint64_t*)v163;
        v30 = *(uint64_t*)v162;
    } else {
        v164 = 0;
    }
    if (v164 == 0) {
        if (v30 != 6) {
            v165 = __flags_x86_subtract_subtract64(v30, 7);
            goto L_515f44;
        }
        if (*(uint32_t*)v29 != 0x616e2d2d) {
            v165 = __flags_x86_subtract_subtract64(v30, 7);
            goto L_515f44;
        }
        if (*(uint16_t*)(v29 + 4) != 0x656d) {
            v165 = __flags_x86_subtract_subtract64(v30, 7);
            goto L_515f44;
        }
        v33 = v17 + 1;
        if ((int64_t)v33 >= (int64_t)v15) {
            v33 = v17;
        } else {
            if (v33 >= v15) {
                runtime_panicIndex(v33, v18, v15, v20, v19, v21, v22, v17, v29) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint64_t v166 = v13 + (v33 << 4);
            v21 = *(uint64_t*)v166;
            v20 = *(uint64_t*)(v166 + 8);
        }
    } else {
        if ((int64_t)v30 >= 0xb) {
            v167 = runtime_memequal(v29, &g_54bca2, 0xb, v20, v19, v21, v22, v17, v29) /* arguments inferred */;
            v15 = *(uint64_t*)v16;
            v13 = *(uint64_t*)v14;
            v20 = *(uint64_t*)v24;
            v21 = *(uint64_t*)v23;
            v22 = *(uint8_t*)v27;
            v17 = *(uint64_t*)v161;
            v29 = *(uint64_t*)v163;
            v30 = *(uint64_t*)v162;
        } else {
            v167 = 0;
        }
        if (v167 != 0) {
            if (v30 < 0xb) {
                runtime_panicSliceB(0xb) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            v30 = v30 - 0xb;
            v29 = v29 + ((uint32_t)(uint64_t)((int64_t)(0 - v30) >> 63) & 0xb);
        }
        v18 = v30;
        v19 = v29;
        v33 = v17;
    }
    goto L_515caf;
L_515f44:
    if (__x86_cond_ge(v165)) {
        v168 = runtime_memequal(v29, &g_54ae75, 7, v20, v19, v21, v22, v17, v29) /* arguments inferred */;
        v15 = *(uint64_t*)v16;
        v13 = *(uint64_t*)v14;
        v18 = *(uint64_t*)v25;
        v19 = *(uint64_t*)v26;
        v20 = *(uint64_t*)v24;
        v21 = *(uint64_t*)v23;
        v22 = *(uint8_t*)v27;
        v17 = *(uint64_t*)v161;
        v29 = *(uint64_t*)v163;
        v30 = *(uint64_t*)v162;
    } else {
        v168 = 0;
    }
    if (v168 == 0) {
        uint64_t v169 = v1 - 0xb0;
        *(uint128_t*)v169 = unknown_xmm15_515c58;
        uint64_t v170 = v1 - 0xa0;
        *(uint128_t*)v170 = unknown_xmm15_515c58;
        uint64_t v171 = runtime_convTstring(v29, v30, v15, v20, v19, v21, v22, v17, v29) /* arguments inferred */;
        *(uint64_t*)v169 = (uint64_t)&g_525cc0;
        *(uint64_t*)(v1 - 0xa8) = v171;
        *(uint64_t*)v170 = (uint64_t)&g_525cc0;
        *(uint64_t*)(v1 - 0x98) = (uint64_t)&g_5826e0;
        uint64_t v173;
        uint64_t v172;
        uint64_t v175;
        uint64_t v174;
        uint64_t v176;
        uint64_t v177;
        fmt_Fprintf(&g_582ff8, g_64a8f8, &g_5507e0, 0x14, v169, 2, 2, &rbx=v173, &rcx=v172, &rdi=v175, &rsi=v174, &r8=v176, &r9=v177) /* arguments inferred */;
        tx2_internal_console_Exit(2, /*?*/ v173, /*?*/ v172, /*?*/ v175, /*?*/ v174, /*?*/ v176, /*?*/ v177) /* arguments inferred */;
        v15 = *(uint64_t*)v16;
        v13 = *(uint64_t*)v14;
        v33 = *(uint64_t*)v161;
        v18 = *(uint64_t*)v25;
        v19 = *(uint64_t*)v26;
        v20 = *(uint64_t*)v24;
        v21 = *(uint64_t*)v23;
        v22 = *(uint8_t*)v27;
    } else {
        if ((int64_t)v30 >= 7) {
            v178 = runtime_memequal(v29, &g_54ae75, 7, v20, v19, v21, v22, v17, v29) /* arguments inferred */;
            v15 = *(uint64_t*)v16;
            v13 = *(uint64_t*)v14;
            v18 = *(uint64_t*)v25;
            v19 = *(uint64_t*)v26;
            v22 = *(uint8_t*)v27;
            v17 = *(uint64_t*)v161;
            v29 = *(uint64_t*)v163;
            v30 = *(uint64_t*)v162;
        } else {
            v178 = 0;
        }
        if (v178 != 0) {
            if (v30 < 7) {
                runtime_panicSliceB(7, v18, v30) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            v30 = v30 - 7;
            v29 = v29 + ((uint32_t)(uint64_t)((int64_t)(0 - v30) >> 63) & 7);
        }
        v20 = v30;
        v21 = v29;
        v33 = v17;
    }
    goto L_515caf;
}
