struct s_8c2120_1 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
};
struct s_8c2120_2 {
    uint8_t pad_0[0x20];
    uint64_t field_20;
    uint64_t field_28;
};
// assumes: go_internal_amd64 at 103 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main_cmdServe(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint8_t g_de82ff;
    extern uint32_t g_de8f20;
    extern uint64_t g_d8ff60, g_d399c8, g_d91770, g_d91778, g_d8ff70, g_d91768, g_d91760, g_de8998, g_d91550, g_d91558, g_d90fa0;
    uint8_t v52, v199, v212, v219, v221, v225, v230;
    uint32_t v53;
    uint64_t v7, v34, v35, v36, v37, v38, v39, v40, v41, v42, v43, v46, v47, v67, v74, v75, v90, v124, v150, v153, v155, v156, v171, v172, v176, v179, v180, v201, v220, v222, v226;
    flags_t v154, v214;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    uint64_t v6 = rcx;
    while (true) {
        v7 = v1 - 0x260;
        if (v7 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_8c3ae4 + 8);
        v5 = *(uint64_t*)(unknown_rsp_8c3ae4 + 0x10);
        v6 = *(uint64_t*)(unknown_rsp_8c3ae4 + 0x18);
        v1 = unknown_rsp_8c3ae4;
        v2 = unknown_r14_8c3ae4;
        v3 = unknown_rbp_8c3ae4;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 8) = v4;
    uint64_t v8 = v1 - 0x10;
    *(uint64_t*)v8 = 0;
    uint64_t v9 = v1 + 0x10;
    *(uint64_t*)v9 = v5;
    uint64_t v10 = v1 + 0x18;
    *(uint64_t*)v10 = v6;
    uint64_t v11 = v1 - 0x1d0;
    *(uint64_t*)v11 = v4;
    uint64_t v12 = v1 - 0x2a1;
    *(uint8_t*)v12 = 0;
    uint64_t v14;
    uint64_t v13 = tx2_internal_config_LoadAccountXML(v4, v5, v6, &rbx=v14) /* arguments inferred */;
    bool v15 = v13 == 0;
    if (!v15) {
        uint64_t v16 = v1 - 0xb8;
        *(uint128_t*)v16 = unknown_xmm15_8c2180;
        if (!v15) v13 = *(uint64_t*)(v13 + 8);
        *(uint64_t*)v16 = v13;
        *(uint64_t*)(v1 - 0xb0) = v14;
        fmt_Fprintf(&g_a7e520, g_d8ff60, &g_965d3a, 0x22, v16, 1, 1) /* arguments inferred */;
    }
    uint64_t v17 = v1 - 0xb8;
    *(uint128_t*)v17 = unknown_xmm15_8c2180;
    uint64_t v18 = runtime_convT64(g_d399c8) /* arguments inferred */;
    *(uint64_t*)v17 = (uint64_t)&g_8e8a80;
    uint64_t v19 = v1 - 0xb0;
    *(uint64_t*)v19 = v18;
    uint64_t v21;
    uint64_t v20 = fmt_Sprintf(&g_94ca1a, 0xa, v17, 1, 1, &rbx=v21) /* arguments inferred */;
    uint64_t v22 = g_d91770;
    uint64_t v23 = g_d91778;
    uint64_t v24 = g_de82ff;
    uint64_t v25 = v1 - 0x280;
    *(uint64_t*)v25 = 0;
    uint64_t v26 = *(uint64_t*)v9;
    uint64_t v27 = *(uint64_t*)v10;
    uint64_t v28 = *(uint64_t*)v11;
    uint64_t v29 = 0;
    uint64_t v30 = 0;
    uint8_t v31 = 0;
    uint8_t v32 = 0;
    uint8_t v33 = 0;
    while (true) {
        v34 = v1 - 0x208;
        *(uint64_t*)v34 = v30;
        v35 = v1 - 0x278;
        *(uint64_t*)v35 = v29;
        v36 = v1 - 0x230;
        *(uint64_t*)v36 = v22;
        v37 = v1 - 0x298;
        *(uint64_t*)v37 = v23;
        v38 = v1 - 0x210;
        *(uint64_t*)v38 = v20;
        v39 = v1 - 0x288;
        *(uint64_t*)v39 = v21;
        v40 = v1 - 0x2a5;
        *(uint8_t*)v40 = v33;
        v41 = v1 - 0x2a6;
        *(uint8_t*)v41 = v24;
        v42 = v1 - 0x2a2;
        *(uint8_t*)v42 = v32;
        v43 = v1 - 0x2a4;
        *(uint8_t*)v43 = v31;
        uint64_t v44 = *(uint64_t*)v25;
        if ((int64_t)v26 <= (int64_t)v44) break;
        if (v26 <= v44) {
            runtime_panicIndex(v44) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v45 = v28 + (v44 << 4);
        v20 = *(uint64_t*)v45;
        v46 = *(uint64_t*)(v45 + 8);
        v47 = v1 - 0x48;
        *(uint128_t*)v47 = unknown_xmm15_8c2222;
        uint64_t v48 = v1 - 0x40;
        *(uint128_t*)v48 = unknown_xmm15_8c2222;
        uint64_t v49 = v1 - 0x30;
        *(uint128_t*)v49 = unknown_xmm15_8c2222;
        uint64_t v50 = v1 - 0x20;
        *(uint128_t*)v50 = unknown_xmm15_8c2222;
        *(uint64_t*)v47 = (uint64_t)main_cmdServe_func1 /* 0x8c3b60 */;
        *(uint64_t*)v48 = v25;
        *(uint64_t*)(v1 - 0x38) = v28;
        *(uint64_t*)v49 = v26;
        *(uint64_t*)(v1 - 0x28) = v27;
        *(uint64_t*)v50 = v20;
        *(uint64_t*)(v1 - 0x18) = v46;
        if (v46 != 8) goto L_8c23e8;
        if (*(uint64_t*)v20 != 0x6e657473696c2d2d) goto L_8c23e8;
        uint64_t v51 = *(uint64_t*)v47;
        v20 = ((uint64_t (*)())v51)(v51, &rbx=v21) /* arguments inferred */;
        v26 = *(uint64_t*)v9;
        v28 = *(uint64_t*)v11;
        v52 = *(uint8_t*)v43;
        v23 = *(uint64_t*)v37;
        v22 = *(uint64_t*)v36;
        v29 = *(uint64_t*)v35;
        v24 = *(uint8_t*)v41;
        v30 = *(uint64_t*)v34;
        v33 = *(uint8_t*)v40;
        v53 = 1;
    L_8c226e:
        *(uint64_t*)v25 = *(uint64_t*)v25 + 1;
        v27 = *(uint64_t*)v10;
        uint64_t v54 = v1 - 0x250;
        *(uint8_t*)v54 = v52;
        v32 = v53;
        v31 = *(uint8_t*)v54;
    }
    uint64_t v56;
    uint64_t v55 = tx2_internal_config_ValidateListenIP(&g_94b5c4, 8, v20, &rbx=v56) /* arguments inferred */;
    bool v57 = v55 == 0;
    if (!v57) {
        uint64_t v58 = v1 - 0x68;
        *(uint128_t*)v58 = unknown_xmm15_8c2c27;
        uint64_t v59 = v1 - 0x58;
        *(uint128_t*)v59 = unknown_xmm15_8c2c27;
        *(uint64_t*)v58 = (uint64_t)&g_8e9340;
        *(uint64_t*)(v1 - 0x60) = (uint64_t)&g_a7d050;
        if (!v57) v55 = *(uint64_t*)(v55 + 8);
        *(uint64_t*)v59 = v55;
        *(uint64_t*)(v1 - 0x50) = v56;
        uint64_t v60;
        uint64_t v61;
        uint64_t v62;
        uint64_t v63;
        uint64_t v64;
        fmt_Fprintln(&g_a7e520, g_d8ff60, v58, 2, 2, (uint64_t)&g_a7d050, &rbx=v60, &rcx=v61, &rdi=v62, &rsi=v63, &r8=v64) /* arguments inferred */;
        tx2_internal_console_Exit(2, /*?*/ v60, /*?*/ v61, /*?*/ v62, /*?*/ v63, /*?*/ v64) /* arguments inferred */;
    }
    if (*(uint8_t*)v43 == 0) {
        uint64_t v65;
        uint64_t v66;
        strings_TrimSpace(*(uint64_t*)v36, *(uint64_t*)v37, &rbx=v65, &rcx=v66) /* arguments inferred */;
        v67 = (v66 & 0xffffffffffffff00) | (v65 == 0);
    } else {
        v67 = 0;
    }
    if ((uint8_t)v67 != 0) {
        uint64_t v69;
        uint64_t v70;
        uint64_t v68 = os_Getenv(&g_95f816, 0x1a, v67, &rbx=v69, &rcx=v70) /* arguments inferred */;
        uint64_t v72;
        uint64_t v71 = strings_TrimSpace(v68, /*?*/ v69, /*?*/ v70, &rbx=v72) /* arguments inferred */;
        bool v73 = v72 != 0;
        v74 = v73 ? v72 : *(uint64_t*)v37;
        v75 = v73 ? v71 : *(uint64_t*)v36;
    } else {
        v74 = *(uint64_t*)v37;
        v75 = *(uint64_t*)v36;
    }
    *(uint64_t*)v37 = v74;
    *(uint64_t*)v36 = v75;
    uint64_t v77;
    uint8_t v78;
    uint64_t v79;
    uint64_t v80;
    uint64_t v76 = main_resolveServeAuth(v75, v74, *(uint64_t*)v38, *(uint64_t*)v39, *(uint8_t*)v42, &rbx=v77, &rcx=v78, &rdi=v79, &rsi=v80) /* arguments inferred */;
    *(uint64_t*)v38 = v76;
    *(uint64_t*)v39 = v77;
    uint64_t v81 = v1 - 0x2a3;
    *(uint8_t*)v81 = v78;
    bool v82 = v79 == 0;
    if (!v82) {
        uint64_t v83 = v1 - 0x68;
        *(uint128_t*)v83 = unknown_xmm15_8c2d36;
        uint64_t v84 = v1 - 0x58;
        *(uint128_t*)v84 = unknown_xmm15_8c2d36;
        *(uint64_t*)v83 = (uint64_t)&g_8e9340;
        *(uint64_t*)(v1 - 0x60) = (uint64_t)&g_a7d050;
        if (!v82) v79 = *(uint64_t*)(v79 + 8);
        *(uint64_t*)v84 = v79;
        *(uint64_t*)(v1 - 0x50) = v80;
        uint64_t v85;
        uint64_t v86;
        uint64_t v87;
        uint64_t v88;
        uint64_t v89;
        fmt_Fprintln(&g_a7e520, g_d8ff60, v83, 2, 2, (uint64_t)&g_a7d050, &rbx=v85, &rcx=v86, &rdi=v87, &rsi=v88, &r8=v89) /* arguments inferred */;
        tx2_internal_console_Exit(2, /*?*/ v85, /*?*/ v86, /*?*/ v87, /*?*/ v88, /*?*/ v89) /* arguments inferred */;
        v76 = *(uint64_t*)v38;
        v78 = *(uint8_t*)v81;
    }
    if (v78 != 0) {
        v90 = g_d91760;
        if (g_d91768 == 0) v90 = tx2_internal_config_AccountXMLPath(v76) /* arguments inferred */;
        uint64_t v91 = v1 - 0x68;
        *(uint128_t*)v91 = unknown_xmm15_8c2d36;
        uint64_t v92 = v1 - 0x58;
        *(uint128_t*)v92 = unknown_xmm15_8c2d36;
        uint64_t v93 = runtime_convTstring(v90) /* arguments inferred */;
        *(uint64_t*)v91 = (uint64_t)&g_8e9340;
        *(uint64_t*)(v1 - 0x60) = v93;
        uint64_t v94 = runtime_convTstring(*(uint64_t*)v38, *(uint64_t*)v39, (uint64_t)&g_8e9340) /* arguments inferred */;
        *(uint64_t*)v92 = (uint64_t)&g_8e9340;
        *(uint64_t*)(v1 - 0x50) = v94;
        v76 = fmt_Fprintf(&g_a7e520, g_d8ff60, &g_97211b, 0x8e, v91, 2, 2) /* arguments inferred */;
    }
    uint64_t v95 = main_openDB(v76) /* arguments inferred */;
    uint64_t v96 = v1 - 0x240;
    *(uint64_t*)v96 = v95;
    uint64_t v97 = v1 - 0xe8;
    *(uint128_t*)v97 = unknown_xmm15_8c2e98;
    *(uint64_t*)v97 = (uint64_t)main_cmdServe_func2 /* 0x8c3b00 */;
    *(uint64_t*)(v1 - 0xe0) = v95;
    *(uint64_t*)v8 = v97;
    *(uint8_t*)v12 = 1;
    uint64_t v98 = runtime_makemap_small(v95) /* arguments inferred */;
    uint64_t v99 = v1 - 0x1d8;
    *(uint64_t*)v99 = v98;
    uint64_t v100 = runtime_makemap_small(v98) /* arguments inferred */;
    uint64_t v101 = v1 - 0x1e0;
    *(uint64_t*)v101 = v100;
    uint64_t v102 = runtime_newobject(&g_92efc0) /* arguments inferred */;
    if (g_de8f20 != 0) {
        v102 = runtime_gcWriteBarrierCX(v102) /* arguments inferred */;
    } else {
        *(uint64_t*)v102 = *(uint64_t*)v96;
    }
    *(uint64_t*)(v102 + 0x10) = *(uint64_t*)v37;
    if (g_de8f20 != 0) {
        v102 = runtime_gcWriteBarrierDX(v102) /* arguments inferred */;
    } else {
        *(uint64_t*)(v102 + 8) = *(uint64_t*)v36;
    }
    uint64_t v103 = v1 - 0x238;
    *(uint64_t*)v103 = v102;
    uint8_t v104 = *(uint8_t*)v81;
    *(uint8_t*)(v102 + 0x18) = v104;
    if (g_de8f20 != 0) {
        uint64_t v105 = runtime_gcWriteBarrierSI(v102, v104) /* arguments inferred */;
        v102 = runtime_gcWriteBarrierSI(v105) /* arguments inferred */;
    } else {
        *(uint64_t*)(v102 + 0x28) = *(uint64_t*)v99;
        *(uint64_t*)(v102 + 0x30) = *(uint64_t*)v101;
    }
    uint64_t v106;
    uint64_t v107;
    tx2_internal_config_LoadPorts(v102, &rbx=v106, &rcx=v107) /* arguments inferred */;
    bool v108 = v106 == 0;
    if (!v108) {
        uint64_t v109 = v1 - 0x68;
        *(uint128_t*)v109 = unknown_xmm15_8c2fb6;
        uint64_t v110 = v1 - 0x58;
        *(uint128_t*)v110 = unknown_xmm15_8c2fb6;
        if (!v108) v106 = *(uint64_t*)(v106 + 8);
        *(uint64_t*)v109 = v106;
        *(uint64_t*)(v1 - 0x60) = v107;
        uint64_t v111 = runtime_convT64(g_de8998) /* arguments inferred */;
        *(uint64_t*)v110 = (uint64_t)&g_8e8a80;
        *(uint64_t*)(v1 - 0x50) = v111;
        fmt_Fprintf(&g_a7e520, g_d8ff60, &g_96e404, 0x3c, v109, 2, 2) /* arguments inferred */;
    }
    uint64_t v112 = main_newAdminAPI(*(uint64_t*)v103, *(uint64_t*)v34, *(uint64_t*)v35, *(uint8_t*)v41) /* arguments inferred */;
    uint64_t v113 = v1 - 0x1f8;
    *(uint64_t*)v113 = v112;
    uint64_t v114 = main_buildMux(*(uint64_t*)v103, v112) /* arguments inferred */;
    uint64_t v115 = v1 - 0x220;
    *(uint64_t*)v115 = v114;
    uint64_t v117;
    uint64_t v118;
    uint64_t v119;
    uint64_t v116 = net_Listen(0x9495e4, 3, *(uint64_t*)v38, *(uint64_t*)v39, &rbx=v117, &rcx=v118, &rdi=v119) /* arguments inferred */;
    *(uint64_t*)v11 = v116;
    uint64_t v120 = v1 - 0x218;
    *(uint64_t*)v120 = v117;
    if (v118 != 0) {
        uint64_t v121 = v1 - 0x268;
        *(uint64_t*)v121 = v118;
        uint64_t v122 = v1 - 0x200;
        *(uint64_t*)v122 = v119;
        *(uint128_t*)(v1 - 0x68) = unknown_xmm15_8c30a0;
        *(uint128_t*)(v1 - 0x58) = unknown_xmm15_8c30a0;
        uint64_t v123 = runtime_convTstring(*(uint64_t*)v38, *(uint64_t*)v39) /* arguments inferred */;
        *(uint64_t*)(v1 - 0x68) = 0x8e9340;
        *(uint64_t*)(v1 - 0x60) = v123;
        v124 = *(uint64_t*)v121;
        if (v124 != 0) v124 = *(uint64_t*)(v124 + 8);
        *(uint64_t*)(v1 - 0x58) = v124;
        *(uint64_t*)(v1 - 0x50) = *(uint64_t*)v122;
        uint64_t v125;
        uint64_t v126;
        uint64_t v127;
        uint64_t v128;
        uint64_t v129;
        uint64_t v130;
        fmt_Fprintf(0xa7e520, g_d8ff60, 0x9713f8, 0x62, v1 - 0x68, 2, 2, &rbx=v125, &rcx=v126, &rdi=v127, &rsi=v128, &r8=v129, &r9=v130) /* arguments inferred */;
        v116 = tx2_internal_console_Exit(1, /*?*/ v125, /*?*/ v126, /*?*/ v127, /*?*/ v128, /*?*/ v129, /*?*/ v130) /* arguments inferred */;
    }
    uint64_t v132;
    uint64_t v131 = os_hostname(v116, &rbx=v132) /* arguments inferred */;
    uint64_t v133 = v1 - 0x228;
    *(uint64_t*)v133 = v131;
    uint64_t v134 = v1 - 0x290;
    *(uint64_t*)v134 = v132;
    uint64_t v135 = v1 - 0xf8;
    *(uint128_t*)v135 = unknown_xmm15_8c3167;
    *(uint64_t*)v135 = 0x8e9340;
    *(uint64_t*)(v1 - 0xf0) = 0xa7d060;
    fmt_Fprintln(0xa7e520, g_d8ff70, v135, 1, 1) /* arguments inferred */;
    uint64_t v136 = ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v11 + 0x20))(*(uint64_t*)v120) /* arguments inferred */;
    uint64_t v137 = ((uint64_t (*)())*(uint64_t*)(v136 + 0x20))(/* unknown arguments */);
    uint64_t v138 = v1 - 0x108;
    *(uint128_t*)v138 = unknown_xmm15_8c31e6;
    uint64_t v139 = runtime_convTstring(v137) /* arguments inferred */;
    *(uint64_t*)v138 = 0x8e9340;
    *(uint64_t*)(v1 - 0x100) = v139;
    fmt_Fprintf(0xa7e520, g_d8ff70, 0x953013, 0x10, v138, 1, 1) /* arguments inferred */;
    uint64_t v140 = ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v11 + 0x20))(*(uint64_t*)v120) /* arguments inferred */;
    uint64_t v142;
    uint64_t v141 = ((uint64_t (*)())*(uint64_t*)(v140 + 0x20))(/* unknown arguments */&rbx=v142);
    *(uint64_t*)(v1 - 0x1f0) = v141;
    *(uint64_t*)v7 = v142;
    uint64_t v143;
    net_SplitHostPort(v141, &rsi=v143) /* arguments inferred */;
    uint64_t v144 = v1 - 0x88;
    *(uint128_t*)v144 = unknown_xmm15_8c326f;
    uint64_t v145 = v1 - 0x78;
    *(uint128_t*)v145 = unknown_xmm15_8c326f;
    uint64_t v146 = runtime_convTstring(/* unknown arguments */);
    *(uint64_t*)v144 = 0x8e9340;
    *(uint64_t*)(v1 - 0x80) = v146;
    *(uint64_t*)v145 = 0x8e9340;
    *(uint64_t*)(v1 - 0x70) = 0xa7d070;
    fmt_Fprintf(0xa7e520, g_d8ff70, 0x96d05b, 0x36, v144, 2, 2) /* arguments inferred */;
    uint8_t v147 = *(uint8_t*)v81;
    if (v147 != 0) {
        uint64_t v148 = v1 - 0x118;
        *(uint128_t*)v148 = unknown_xmm15_8c3300;
        uint64_t v149 = runtime_convTstring(*(uint64_t*)v38, *(uint64_t*)v39, v147) /* arguments inferred */;
        *(uint64_t*)v148 = 0x8e9340;
        *(uint64_t*)(v1 - 0x110) = v149;
        v150 = fmt_Fprintf(0xa7e520, g_d8ff70, 0x96ea4b, 0x3f, v148, 1, 1) /* arguments inferred */;
    } else {
        if ((int64_t)*(uint64_t*)v37 > 2) {
            uint64_t v152;
            uint64_t v151 = strings_Repeat(0x94908b, 1, *(uint64_t*)v37 - 2, &rbx=v152) /* arguments inferred */;
            v153 = runtime_concatstring2(0, *(uint64_t*)v36, 2, v151, /*?*/ v152) /* arguments inferred */;
            v154 = __flags_x86_logic_and8(*(uint8_t*)v43, *(uint8_t*)v43);
        } else {
            v154 = __flags_x86_logic_and8(*(uint8_t*)v43, *(uint8_t*)v43);
            v153 = 0x9490c5;
        }
        if (__x86_cond_e(v154)) {
            if (g_d91778 == 0) {
                v155 = 0x40;
                v156 = 0x96edca;
            } else {
                v155 = 0xc;
                v156 = 0x94ed02;
            }
        } else {
            v155 = 0x2f;
            v156 = 0x96aff1;
        }
        uint64_t v157 = v1 - 0x2a0;
        *(uint64_t*)v157 = v155;
        uint64_t v158 = v1 - 0x248;
        *(uint64_t*)v158 = v156;
        uint64_t v159 = v1 - 0xa8;
        *(uint128_t*)v159 = unknown_xmm15_8c3300;
        uint64_t v160 = v1 - 0x98;
        *(uint128_t*)v160 = unknown_xmm15_8c3300;
        uint64_t v161 = runtime_convTstring(v153) /* arguments inferred */;
        *(uint64_t*)v159 = 0x8e9340;
        *(uint64_t*)(v1 - 0xa0) = v161;
        uint64_t v162 = runtime_convTstring(*(uint64_t*)v158, *(uint64_t*)v157, 0x8e9340) /* arguments inferred */;
        *(uint64_t*)v160 = 0x8e9340;
        *(uint64_t*)(v1 - 0x90) = v162;
        v150 = fmt_Fprintf(0xa7e520, g_d8ff70, 0x964a68, 0x20, v159, 2, 2) /* arguments inferred */;
    }
    uint64_t v163 = g_d91760;
    if (g_d91768 == 0) v163 = tx2_internal_config_AccountXMLPath(v150) /* arguments inferred */;
    uint64_t v164 = v1 - 0x128;
    *(uint128_t*)v164 = unknown_xmm15_8c3430;
    uint64_t v165 = runtime_convTstring(v163) /* arguments inferred */;
    *(uint64_t*)v164 = 0x8e9340;
    *(uint64_t*)(v1 - 0x120) = v165;
    fmt_Fprintf(0xa7e520, g_d8ff70, 0x9558a9, 0x12, v164, 1, 1) /* arguments inferred */;
    uint64_t v166 = v1 - 0x138;
    *(uint128_t*)v166 = unknown_xmm15_8c350d;
    uint64_t v167 = runtime_convTstring(g_d91550, g_d91558) /* arguments inferred */;
    *(uint64_t*)v166 = 0x8e9340;
    *(uint64_t*)(v1 - 0x130) = v167;
    fmt_Fprintf(0xa7e520, g_d8ff70, 0x9544c9, 0x11, v166, 1, 1) /* arguments inferred */;
    uint64_t v168 = v1 - 0x148;
    *(uint128_t*)v168 = unknown_xmm15_8c3570;
    uint64_t v169 = runtime_convTstring(*(uint64_t*)v133, *(uint64_t*)v134) /* arguments inferred */;
    *(uint64_t*)v168 = 0x8e9340;
    *(uint64_t*)(v1 - 0x140) = v169;
    fmt_Fprintf(0xa7e520, g_d8ff70, 0x9544da, 0x11, v168, 1, 1) /* arguments inferred */;
    uint8_t *v170 = *(uint8_t **)v113;
    if (v170[0x18] == 0) {
        if (*(uint8_t*)v40 == 0) {
            if (g_de82ff == 0) {
                v171 = 0x2c;
                v172 = 0x969e30;
            } else {
                v171 = 0xb;
                v172 = 0x94df90;
            }
        } else {
            v171 = 0x2c;
            v172 = 0x969e5c;
        }
        uint64_t v173 = v1 - 0x168;
        *(uint128_t*)v173 = unknown_xmm15_8c35d2;
        uint64_t v174 = runtime_convTstring(v172, v171, v170) /* arguments inferred */;
        *(uint64_t*)v173 = 0x8e9340;
        *(uint64_t*)(v1 - 0x160) = v174;
        uint64_t v175 = fmt_Fprintf(0xa7e520, g_d8ff70, 0x96f6f8, 0x46, v173, 1, 1) /* arguments inferred */;
        v176 = g_d91760;
        if (g_d91768 == 0) v176 = tx2_internal_config_AccountXMLPath(v175) /* arguments inferred */;
        uint64_t v177 = v1 - 0x178;
        *(uint128_t*)v177 = unknown_xmm15_8c3720;
        uint64_t v178 = runtime_convTstring(v176) /* arguments inferred */;
        *(uint64_t*)v177 = 0x8e9340;
        *(uint64_t*)(v1 - 0x170) = v178;
        fmt_Fprintf(0xa7e520, g_d8ff70, 0x96e47c, 0x3d, v177, 1, 1) /* arguments inferred */;
    } else {
        if (*(uint8_t*)v40 == 0) {
            if (g_de82ff == 0) {
                v179 = 0x2c;
                v180 = 0x969e30;
            } else {
                v179 = 0xb;
                v180 = 0x94df90;
            }
        } else {
            v179 = 0x2c;
            v180 = 0x969e5c;
        }
        uint64_t v181 = v1 - 0x158;
        *(uint128_t*)v181 = unknown_xmm15_8c35d2;
        uint64_t v182 = runtime_convTstring(v180, v179, v170) /* arguments inferred */;
        *(uint64_t*)v181 = 0x8e9340;
        *(uint64_t*)(v1 - 0x150) = v182;
        fmt_Fprintf(0xa7e520, g_d8ff70, 0x96f73e, 0x46, v181, 1, 1) /* arguments inferred */;
    }
    uint64_t v183 = v1 - 0x188;
    *(uint128_t*)v183 = unknown_xmm15_8c3680;
    struct s_8c2120_1 *v184 = (struct s_8c2120_1 *)*(uint64_t*)v113;
    uint64_t v185 = runtime_convTstring(v184->field_8, v184->field_10, v184) /* arguments inferred */;
    *(uint64_t*)v183 = 0x8e9340;
    *(uint64_t*)(v1 - 0x180) = v185;
    fmt_Fprintf(0xa7e520, g_d8ff70, 0x9710f8, 0x5f, v183, 1, 1) /* arguments inferred */;
    uint64_t v186 = v1 - 0x198;
    *(uint128_t*)v186 = unknown_xmm15_8c3800;
    struct s_8c2120_2 *v187 = (struct s_8c2120_2 *)*(uint64_t*)v113;
    uint64_t v188 = runtime_convTstring(v187->field_20, v187->field_28, v187) /* arguments inferred */;
    *(uint64_t*)v186 = 0x8e9340;
    *(uint64_t*)(v1 - 0x190) = v188;
    fmt_Fprintf(0xa7e520, g_d8ff70, 0x95583d, 0x12, v186, 1, 1) /* arguments inferred */;
    uint64_t v189 = v1 - 0x1a8;
    *(uint128_t*)v189 = unknown_xmm15_8c3867;
    *(uint64_t*)v189 = 0x8e9340;
    *(uint64_t*)(v1 - 0x1a0) = 0xa7d080;
    fmt_Fprintln(0xa7e520, g_d8ff70, v189, 1, 1) /* arguments inferred */;
    uint64_t v190 = v1 - 0x1b8;
    *(uint128_t*)v190 = unknown_xmm15_8c38b1;
    *(uint64_t*)v190 = 0x8e9340;
    *(uint64_t*)(v1 - 0x1b0) = 0xa7d090;
    fmt_Fprintln(0xa7e520, g_d8ff70, v190, 1, 1) /* arguments inferred */;
    uint64_t v191 = v1 - 0x1c8;
    *(uint128_t*)v191 = unknown_xmm15_8c3900;
    *(uint64_t*)v191 = 0x8e9340;
    *(uint64_t*)(v1 - 0x1c0) = 0xa7d0a0;
    uint64_t v192;
    uint64_t v193;
    uint64_t v194;
    uint64_t v195;
    fmt_Fprintln(0xa7e520, g_d8ff70, v191, 1, 1, &rbx=v192, &rcx=v193, &rdi=v194, &rsi=v195) /* arguments inferred */;
    uint64_t *v196 = (uint64_t *)runtime_newobject(0x93ff40, /*?*/ v192, /*?*/ v193, /*?*/ v194, /*?*/ v195) /* arguments inferred */;
    v196[2] = 0xa7e260;
    if (g_de8f20 != 0) {
        v196 = (uint64_t *)runtime_gcWriteBarrierDX(v196) /* arguments inferred */;
    } else {
        v196[3] = *(uint64_t*)v115;
    }
    v196[6] = 0x12a05f200;
    uint64_t v198;
    uint64_t v197 = net_http___Server__Serve(v196, *(uint64_t*)v11, *(uint64_t*)v120, &rbx=v198) /* arguments inferred */;
    if (v197 == 0) {
        v199 = 0;
    } else if (g_d90fa0 == v197) {
        uint64_t v200 = v1 - 0x270;
        *(uint64_t*)v200 = v197;
        *(uint64_t*)v11 = v198;
        v199 = runtime_ifaceeq(v197) /* arguments inferred */ ^ 1;
        v198 = *(uint64_t*)v11;
        v197 = *(uint64_t*)v200;
    } else {
        v199 = 1;
    }
    if (v199 == 0) {
        *(uint8_t*)v12 = 0;
        v201 = *(uint64_t*)(*(uint64_t*)v8);
        ((uint64_t (*)())v201)(v201) /* arguments inferred */;
        return;
    }
    *(uint128_t*)v17 = unknown_xmm15_8c39ac;
    if (v197 != 0) v197 = *(uint64_t*)(v197 + 8);
    *(uint64_t*)v17 = v197;
    *(uint64_t*)v19 = v198;
    uint64_t v202;
    uint64_t v203;
    uint64_t v204;
    uint64_t v205;
    uint64_t v206;
    uint64_t v207;
    fmt_Fprintf(0xa7e520, g_d8ff60, 0x96212f, 0x1c, v17, 1, 1, &rbx=v202, &rcx=v203, &rdi=v204, &rsi=v205, &r8=v206, &r9=v207) /* arguments inferred */;
    tx2_internal_console_Exit(1, /*?*/ v202, /*?*/ v203, /*?*/ v204, /*?*/ v205, /*?*/ v206, /*?*/ v207) /* arguments inferred */;
    *(uint8_t*)v12 = 0;
    v201 = *(uint64_t*)(*(uint64_t*)v8);
    ((uint64_t (*)())v201)(v201) /* arguments inferred */;
    return;
L_8c23e8:
    uint64_t v208 = v1 - 0x258;
    *(uint64_t*)v208 = v46;
    uint64_t v209 = v1 - 0x1e8;
    *(uint64_t*)v209 = v20;
    if ((int64_t)v46 >= 9) {
        uint8_t v210 = runtime_memequal(v20, &g_94c071, 9, v26, v24, v27, v28, v20, v46) /* arguments inferred */;
        v22 = *(uint64_t*)v36;
        v23 = *(uint64_t*)v37;
        v24 = *(uint8_t*)v41;
        v26 = *(uint64_t*)v9;
        v27 = *(uint64_t*)v10;
        v28 = *(uint64_t*)v11;
        v20 = *(uint64_t*)v209;
        v46 = *(uint64_t*)v208;
        v30 = *(uint64_t*)v34;
        v33 = *(uint8_t*)v40;
        *(uint8_t*)(v1 - 0x2a7) = v210;
    } else {
        *(uint8_t*)(v1 - 0x2a7) = 0;
    }
    if (*(uint8_t*)(v1 - 0x2a7) == 0) {
        if (v46 != 0xa) goto L_8c25cf;
        if (*(uint64_t*)v20 != 0x6f77737361702d2d) goto L_8c25cf;
        if (*(uint16_t*)(v20 + 8) != 0x6472) goto L_8c25cf;
        uint64_t v211 = *(uint64_t*)v47;
        v22 = ((uint64_t (*)())v211)(v211, &rbx=v23) /* arguments inferred */;
        v26 = *(uint64_t*)v9;
        v28 = *(uint64_t*)v11;
        v21 = *(uint64_t*)v39;
        v20 = *(uint64_t*)v38;
        v53 = *(uint8_t*)v42;
        v29 = *(uint64_t*)v35;
        v24 = *(uint8_t*)v41;
        v30 = *(uint64_t*)v34;
        v33 = *(uint8_t*)v40;
        v52 = 1;
    } else {
        if ((int64_t)v46 >= 9) {
            v212 = runtime_memequal(v20, &g_94c071, 9, v26, v24, v27, v28, v20, v46) /* arguments inferred */;
            v22 = *(uint64_t*)v36;
            v23 = *(uint64_t*)v37;
            v24 = *(uint8_t*)v41;
            v26 = *(uint64_t*)v9;
            v28 = *(uint64_t*)v11;
            v20 = *(uint64_t*)v209;
            v46 = *(uint64_t*)v208;
            v30 = *(uint64_t*)v34;
            v33 = *(uint8_t*)v40;
        } else {
            v212 = 0;
        }
        if (v212 != 0) {
            if (v46 < 9) {
                runtime_panicSliceB(9) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            v46 = v46 - 9;
            v20 = v20 + ((uint32_t)(uint64_t)((int64_t)(0 - v46) >> 63) & 9);
        }
        v52 = *(uint8_t*)v43;
        v29 = *(uint64_t*)v35;
        v21 = v46;
        v53 = 1;
    }
    goto L_8c226e;
L_8c25cf:
    if ((int64_t)v46 >= 0xb) {
        uint8_t v213 = runtime_memequal(v20, &g_94d44e, 0xb, v26, v24, v27, v28, v20, v46) /* arguments inferred */;
        v22 = *(uint64_t*)v36;
        v23 = *(uint64_t*)v37;
        v24 = *(uint8_t*)v41;
        v26 = *(uint64_t*)v9;
        v27 = *(uint64_t*)v10;
        v28 = *(uint64_t*)v11;
        v20 = *(uint64_t*)v209;
        v46 = *(uint64_t*)v208;
        v30 = *(uint64_t*)v34;
        v33 = *(uint8_t*)v40;
        *(uint8_t*)(v1 - 0x2a8) = v213;
    } else {
        *(uint8_t*)(v1 - 0x2a8) = 0;
    }
    if (*(uint8_t*)(v1 - 0x2a8) == 0) {
        if (v46 != 7) {
            v214 = __flags_x86_subtract_subtract64(v46, 8);
            goto L_8c27d9;
        }
        if (*(uint32_t*)v20 != 0x72772d2d) {
            v214 = __flags_x86_subtract_subtract64(v46, 8);
            goto L_8c27d9;
        }
        if (*(uint16_t*)(v20 + 4) != 0x7469) {
            v214 = __flags_x86_subtract_subtract64(v46, 8);
            goto L_8c27d9;
        }
        if (*(uint8_t*)(v20 + 6) != 0x65) {
            v214 = __flags_x86_subtract_subtract64(v46, 8);
            goto L_8c27d9;
        }
        uint64_t v215 = *(uint64_t*)v47;
        uint64_t v216 = ((uint64_t (*)())v215)(v215) /* arguments inferred */;
        uint32_t v217 = main_onOff(v216) /* arguments inferred */;
        v26 = *(uint64_t*)v9;
        v28 = *(uint64_t*)v11;
        v21 = *(uint64_t*)v39;
        v20 = *(uint64_t*)v38;
        v23 = *(uint64_t*)v37;
        v53 = *(uint8_t*)v42;
        v22 = *(uint64_t*)v36;
        v29 = *(uint64_t*)v35;
        v24 = v217;
        v30 = *(uint64_t*)v34;
        v52 = *(uint8_t*)v43;
        v33 = 1;
    } else {
        if ((int64_t)v46 >= 0xb) {
            uint32_t v218 = runtime_memequal(v20, &g_94d44e, 0xb, v26, v24, v27, v28, v20, v46) /* arguments inferred */;
            v24 = *(uint8_t*)v41;
            v26 = *(uint64_t*)v9;
            v28 = *(uint64_t*)v11;
            v20 = *(uint64_t*)v209;
            v46 = *(uint64_t*)v208;
            v30 = *(uint64_t*)v34;
            v33 = *(uint8_t*)v40;
            v219 = v218;
        } else {
            v219 = 0;
        }
        if (v219 != 0) {
            if (v46 < 0xb) {
                runtime_panicSliceB(0xb) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            v46 = v46 - 0xb;
            v20 = v20 + ((uint32_t)(uint64_t)((int64_t)(0 - v46) >> 63) & 0xb);
        }
        v53 = *(uint8_t*)v42;
        v29 = *(uint64_t*)v35;
        v21 = *(uint64_t*)v39;
        v52 = 1;
        v22 = v20;
        v23 = v46;
        v20 = *(uint64_t*)v38;
    }
    goto L_8c226e;
L_8c27d9:
    v220 = (__x86_cond_l(v214)) ? 0 : (uint32_t)((v30 & 0xffffffffffffff00) | (*(uint64_t*)v20 == 0x3d65746972772d2d));
    if ((uint8_t)v220 != 0) {
        v221 = ((int64_t)v46 < 8) ? 0 : (v220 & 0xffffffffffffff00) | (*(uint64_t*)v20 == 0x3d65746972772d2d);
        if (v221 == 0) {
            v222 = v46;
        } else {
            if (v46 < 8) {
                runtime_panicSliceB(8) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            v46 = v46 - 8;
            v222 = (uint32_t)(uint64_t)((int64_t)(0 - v46) >> 63) & 8;
            v20 = v20 + v222;
        }
        uint32_t v223 = main_onOff(v20, v46, v22, v26, 0x3d65746972772d2d, v27, v28, v20, v222) /* arguments inferred */;
        v26 = *(uint64_t*)v9;
        v28 = *(uint64_t*)v11;
        v21 = *(uint64_t*)v39;
        v20 = *(uint64_t*)v38;
        v23 = *(uint64_t*)v37;
        v53 = *(uint8_t*)v42;
        v22 = *(uint64_t*)v36;
        v29 = *(uint64_t*)v35;
        v24 = v223;
        v30 = *(uint64_t*)v34;
        v52 = *(uint8_t*)v43;
        v33 = 1;
    } else {
        if (v46 != 4 || *(uint32_t*)v20 != 0x6d672d2d) {
            if ((int64_t)v46 >= 5) {
                uint32_t v224 = runtime_memequal(v20, &g_949d1c, 5, v26, v24, v27, v28, v20, v46) /* arguments inferred */;
                v22 = *(uint64_t*)v36;
                v23 = *(uint64_t*)v37;
                v24 = *(uint8_t*)v41;
                v26 = *(uint64_t*)v9;
                v27 = *(uint64_t*)v10;
                v28 = *(uint64_t*)v11;
                v20 = *(uint64_t*)v209;
                v46 = *(uint64_t*)v208;
                v33 = *(uint8_t*)v40;
                v225 = v224;
            } else {
                v225 = 0;
            }
            if (v225 == 0) {
                if (v46 == 6 && *(uint32_t*)v20 == 0x65682d2d && *(uint16_t*)(v20 + 4) == 0x706c) {
                    v226 = v1 - 0xc8;
                    *(uint128_t*)v226 = unknown_xmm15_8c2222;
                    *(uint64_t*)v226 = (uint64_t)&g_8e9340;
                    *(uint64_t*)(v1 - 0xc0) = (uint64_t)&g_a7d030;
                    fmt_Fprint(&g_a7e520, g_d8ff70, v226, 1, 1, v27, v28, v20, v46) /* arguments inferred */;
                    return;
                }
                if (v46 == 2 && *(uint16_t*)v20 == 0x682d) {
                    v226 = v1 - 0xc8;
                    *(uint128_t*)v226 = unknown_xmm15_8c2222;
                    *(uint64_t*)v226 = (uint64_t)&g_8e9340;
                    *(uint64_t*)(v1 - 0xc0) = (uint64_t)&g_a7d030;
                    fmt_Fprint(&g_a7e520, g_d8ff70, v226, 1, 1, v27, v28, v20, v46) /* arguments inferred */;
                    return;
                }
                *(uint128_t*)v17 = unknown_xmm15_8c2222;
                uint64_t v227 = runtime_convTstring(v20, v46, v22, v26, v24, v27, v28, v20, v46) /* arguments inferred */;
                *(uint64_t*)v17 = (uint64_t)&g_8e9340;
                *(uint64_t*)v19 = v227;
                fmt_Fprintf(&g_a7e520, g_d8ff60, &g_955861, 0x12, v17, 1, 1) /* arguments inferred */;
                uint64_t v228 = v1 - 0xd8;
                *(uint128_t*)v228 = unknown_xmm15_8c2a4e;
                *(uint64_t*)v228 = (uint64_t)&g_8e9340;
                *(uint64_t*)(v1 - 0xd0) = (uint64_t)&g_a7d030;
                fmt_Fprint(&g_a7e520, g_d8ff70, v228, 1, 1) /* arguments inferred */;
                tx2_internal_console_Exit(2) /* arguments inferred */;
                v26 = *(uint64_t*)v9;
                v28 = *(uint64_t*)v11;
                v21 = *(uint64_t*)v39;
                v20 = *(uint64_t*)v38;
                v52 = *(uint8_t*)v43;
                v23 = *(uint64_t*)v37;
                v53 = *(uint8_t*)v42;
                v22 = *(uint64_t*)v36;
                v29 = *(uint64_t*)v35;
                v24 = *(uint8_t*)v41;
                v30 = *(uint64_t*)v34;
                v33 = *(uint8_t*)v40;
            } else {
                if ((int64_t)v46 >= 5) {
                    uint32_t v229 = runtime_memequal(v20, &g_949d1c, 5, v26, v24, v27, v28, v20, v46) /* arguments inferred */;
                    v22 = *(uint64_t*)v36;
                    v23 = *(uint64_t*)v37;
                    v24 = *(uint8_t*)v41;
                    v26 = *(uint64_t*)v9;
                    v28 = *(uint64_t*)v11;
                    v20 = *(uint64_t*)v209;
                    v46 = *(uint64_t*)v208;
                    v33 = *(uint8_t*)v40;
                    v230 = v229;
                } else {
                    v230 = 0;
                }
                if (v230 != 0) {
                    if (v46 < 5) {
                        runtime_panicSliceB(5) /* arguments inferred */;
                        __no_fallthrough(); /* inferred after call */
                    }
                    v46 = v46 - 5;
                    v20 = v20 + ((uint32_t)(uint64_t)((int64_t)(0 - v46) >> 63) & 5);
                }
                v52 = *(uint8_t*)v43;
                v53 = *(uint8_t*)v42;
                v21 = *(uint64_t*)v39;
                v30 = v20;
                v20 = *(uint64_t*)v38;
                v29 = v46;
            }
        } else {
            uint64_t v231 = *(uint64_t*)v47;
            v30 = ((uint64_t (*)())v231)(v231, &rbx=v29) /* arguments inferred */;
            v26 = *(uint64_t*)v9;
            v28 = *(uint64_t*)v11;
            v21 = *(uint64_t*)v39;
            v20 = *(uint64_t*)v38;
            v23 = *(uint64_t*)v37;
            v22 = *(uint64_t*)v36;
            v24 = *(uint8_t*)v41;
            v33 = *(uint8_t*)v40;
            v52 = *(uint8_t*)v43;
            v53 = *(uint8_t*)v42;
        }
    }
    goto L_8c226e;
}
