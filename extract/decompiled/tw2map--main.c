// assumes: go_internal_amd64 at 188 calls with inferred arguments
uint64_t main_main() {
    extern uint8_t g_17286c2;
    extern uint32_t g_1729780;
    extern uint64_t g_16d1a28, g_16d1a20, g_16d1a30, g_16cf6c8, g_16cf6b8, g_16d1c48, g_16d11a0, g_16d11a8, g_16d1be8, g_16d1be0, g_16d10b0, g_16d10b8, g_16d11b0, g_16d11b8, g_16b6c10, g_16b6c18;
    extern uint32_t *g_16d1c40;
    bool v55;
    uint8_t v57, v61, v328, v330, v337, v340, v354;
    uint64_t v34, v35, v36, v37, v38, v39, v40, v41, v44, v45, v46, v50, v51, v53, v54, v79, v82, v125, v130, v147, v150, v207, v229, v255, v293, v331, v332, v344, v349;
    flags_t v334, v346;
    uint32_t *v146;
    uint64_t *v290;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint128_t v4 = xmm15;
    while (v1 - 0x510 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_af15ae;
        v2 = unknown_r14_af15ae;
        v3 = unknown_rbp_af15ae;
        v4 = unknown_xmm15_af15ae;
    }
    uint64_t v5 = v1 - 0x590;
    uint64_t v6 = v1 - 8;
    *(uint64_t*)v6 = v3;
    uint64_t v7 = v1 - 0x28;
    *(uint128_t*)v7 = v4;
    uint64_t v8 = v1 - 0x18;
    *(uint128_t*)v8 = v4;
    uint64_t v9 = v1 - 0x501;
    *(uint8_t*)v9 = 0;
    uint64_t v10 = tx2_internal_console_Enable(/* unknown arguments */);
    uint64_t v11 = v1 - 0x10;
    *(uint64_t*)v11 = v10;
    *(uint8_t*)v9 = 1;
    tx2_internal_console_StartDisclaimer(v10) /* arguments inferred */;
    uint64_t v12 = g_16d1a28;
    uint64_t v13 = g_16d1a20;
    uint64_t v14 = g_16d1a30;
    if (v12 < 1) {
        runtime_panicSliceB(1) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v15 = v1 - 0x4c8;
    *(uint64_t*)v15 = 0;
    uint64_t v16 = v14 - 1;
    uint64_t v17 = v1 - 0x4a0;
    *(uint64_t*)v17 = v16;
    uint64_t v18 = ((uint32_t)(uint64_t)((int64_t)(0 - v16) >> 63) & 0x10) + v13;
    uint64_t v19 = v1 - 0x2f8;
    *(uint64_t*)v19 = v18;
    uint64_t v20 = v12 - 1;
    uint64_t v21 = v1 - 0x4a8;
    *(uint64_t*)v21 = v20;
    uint64_t v22 = v1 - 0x4d8;
    *(uint64_t*)v22 = 0;
    uint64_t v23 = v1 - 0x502;
    *(uint8_t*)v23 = 0;
    uint64_t v24 = 0;
    uint64_t v25 = 0;
    uint64_t v26 = 0;
    uint64_t v27 = 0;
    uint64_t v28 = 0;
    uint64_t v29 = 0;
    uint64_t v30 = 0;
    uint64_t v31 = 0;
    uint64_t v32 = 0;
    uint64_t v33 = 0;
    while (true) {
        v34 = v1 - 0x4e8;
        *(uint64_t*)v34 = v32;
        v35 = v1 - 0x340;
        *(uint64_t*)v35 = v33;
        v36 = v1 - 0x320;
        *(uint64_t*)v36 = v24;
        v37 = v1 - 0x4d0;
        *(uint64_t*)v37 = v31;
        v38 = v1 - 0x498;
        *(uint64_t*)v38 = v27;
        v39 = v1 - 0x2f0;
        *(uint64_t*)v39 = v28;
        v40 = v1 - 0x300;
        *(uint64_t*)v40 = v30;
        v41 = v1 - 0x4b0;
        *(uint64_t*)v41 = v29;
        uint64_t v42 = *(uint64_t*)v15;
        if ((int64_t)v42 >= (int64_t)v20) break;
        if (v42 >= v20) {
            runtime_panicIndex(v42) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v43 = v18 + (v42 << 4);
        v44 = *(uint64_t*)v43;
        v45 = *(uint64_t*)(v43 + 8);
        v46 = v1 - 0x180;
        *(uint128_t*)v46 = unknown_xmm15_aeeb38;
        uint64_t v47 = v1 - 0x178;
        *(uint128_t*)v47 = unknown_xmm15_aeeb38;
        uint64_t v48 = v1 - 0x168;
        *(uint128_t*)v48 = unknown_xmm15_aeeb38;
        uint64_t v49 = v1 - 0x158;
        *(uint128_t*)v49 = unknown_xmm15_aeeb38;
        *(uint64_t*)v46 = (uint64_t)main_main_func1 /* 0xaf3da0 */;
        *(uint64_t*)v47 = v15;
        *(uint64_t*)(v1 - 0x170) = v18;
        *(uint64_t*)v48 = v20;
        *(uint64_t*)(v1 - 0x160) = v16;
        *(uint64_t*)v49 = v44;
        *(uint64_t*)(v1 - 0x150) = v45;
        if (v45 == 2 && *(uint16_t*)v44 == 0x682d) {
            v50 = v1 - 0x268;
            *(uint128_t*)v50 = unknown_xmm15_aeeb38;
            *(uint64_t*)v50 = (uint64_t)&g_b2b340;
            *(uint64_t*)(v1 - 0x260) = (uint64_t)&g_da5b50;
            v51 = fmt_Fprint(&g_da71c0, g_16cf6c8, v50, 1, 1, v18, v16, v45, v44) /* arguments inferred */;
            *(uint8_t*)v9 = 0;
            return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v11))(v51) /* arguments inferred */;
        }
        bool v52 = v45 != 6;
        if (!v52 && *(uint32_t*)v44 == 0x65682d2d && *(uint16_t*)(v44 + 4) == 0x706c) {
            v50 = v1 - 0x268;
            *(uint128_t*)v50 = unknown_xmm15_aeeb38;
            *(uint64_t*)v50 = (uint64_t)&g_b2b340;
            *(uint64_t*)(v1 - 0x260) = (uint64_t)&g_da5b50;
            v51 = fmt_Fprint(&g_da71c0, g_16cf6c8, v50, 1, 1, v18, v16, v45, v44) /* arguments inferred */;
            *(uint8_t*)v9 = 0;
            return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v11))(v51) /* arguments inferred */;
        }
        v53 = v1 - 0x4e0;
        *(uint64_t*)v53 = v25;
        v54 = v1 - 0x330;
        *(uint64_t*)v54 = v26;
        v55 = v45 != 7;
        if (v55) {
        L_aeee0d:
            bool v56 = (int64_t)v45 < 8;
            if (v56) {
                v57 = 0;
            } else {
                v57 = (uint32_t)((v32 & 0xffffffffffffff00) | (*(uint64_t*)v44 == 0x3d65636170732d2d));
                v32 = *(uint64_t*)v34;
            }
            if (v57 == 0) {
                if (v52) goto L_aeef6f;
                if (*(uint32_t*)v44 != 0x6f702d2d) goto L_aeef6f;
                if (*(uint16_t*)(v44 + 4) != 0x7472) goto L_aeef6f;
                uint64_t v58 = *(uint64_t*)v46;
                uint64_t v59 = ((uint64_t (*)())v58)(v58) /* arguments inferred */;
                uint64_t v60 = strconv_Atoi(v59) /* arguments inferred */;
                v20 = *(uint64_t*)v21;
                v18 = *(uint64_t*)v19;
                v26 = *(uint64_t*)v54;
                v29 = *(uint64_t*)v41;
                v27 = *(uint64_t*)v38;
                v30 = *(uint64_t*)v40;
                v28 = *(uint64_t*)v39;
                v31 = *(uint64_t*)v37;
                v24 = *(uint64_t*)v36;
                v32 = *(uint64_t*)v34;
                v33 = *(uint64_t*)v35;
                *(uint64_t*)v22 = v60;
                v25 = *(uint64_t*)v53;
            } else {
                v61 = (v56) ? 0 : (v32 & 0xffffffffffffff00) | (*(uint64_t*)v44 == 0x3d65636170732d2d);
                if (v61 != 0) {
                    if (v45 < 8) {
                        runtime_panicSliceB(8) /* arguments inferred */;
                        __no_fallthrough(); /* inferred after call */
                    }
                    v45 = v45 - 8;
                    v44 = v44 + ((uint32_t)(uint64_t)((int64_t)(0 - v45) >> 63) & 8);
                }
                v30 = *(uint64_t*)v40;
                v31 = *(uint64_t*)v37;
                v24 = *(uint64_t*)v36;
                v32 = v45;
                v33 = v44;
            }
        } else if (*(uint32_t*)v44 != 0x75712d2d) {
            goto L_aeed75;
        } else if (*(uint16_t*)(v44 + 4) != 0x6569) {
            goto L_aeed75;
        } else if (*(uint8_t*)(v44 + 6) != 0x74) {
            goto L_aeed75;
        } else {
            v31 = *(uint64_t*)v37;
            v24 = *(uint64_t*)v36;
            *(uint8_t*)v23 = 1;
            v30 = *(uint64_t*)v40;
        }
    L_aeebc8:
        *(uint64_t*)v15 = *(uint64_t*)v15 + 1;
        v16 = *(uint64_t*)v17;
        uint64_t v62 = v1 - 0x488;
        *(uint64_t*)v62 = v25;
        v25 = *(uint64_t*)v62;
    }
    if (v25 == 0) {
        uint64_t v65;
        uint64_t v64;
        uint64_t v63 = os_Getenv(&g_bbc7ea, 0xc, v20, &rbx=v65, &rcx=v64) /* arguments inferred */;
        v26 = strings_TrimSpace(v63, /*?*/ v65, /*?*/ v64) /* arguments inferred */;
        v29 = *(uint64_t*)v41;
    }
    uint64_t v66 = v1 - 0x108;
    uint64_t v67 = v1 - 0x128;
    uint64_t v68 = v1 - 0x5a0;
    *(uint64_t*)v68 = v6;
    uint64_t v70;
    uint64_t v71;
    uint64_t v69 = sub_46552b(/* unknown arguments */&rbx=v70, &rsi=v71);
    uint64_t v72 = *(uint64_t*)v68;
    *(uint64_t*)v66 = (uint64_t)&g_bba6b7;
    *(uint64_t*)(v1 - 0x100) = 0xa;
    bool v73 = v69 == 0;
    uint64_t v74 = v73 ? (uint64_t)&g_bbf96e : v26;
    uint64_t v75 = v1 - 0x330;
    *(uint64_t*)v75 = v74;
    *(uint64_t*)(v1 - 0xf8) = v74;
    uint64_t v76 = v73 ? 0xf : v69;
    uint64_t v77 = v1 - 0x4e0;
    *(uint64_t*)v77 = v76;
    *(uint64_t*)(v1 - 0xf0) = v76;
    *(uint64_t*)(v1 - 0xe8) = (uint64_t)&g_bb98c1;
    *(uint64_t*)(v1 - 0xe0) = 9;
    *(uint64_t*)(v1 - 0xd8) = *(uint64_t*)v40;
    *(uint64_t*)(v1 - 0xd0) = v29;
    *(uint64_t*)(v1 - 0xc8) = (uint64_t)&g_bbb2ef;
    *(uint64_t*)(v1 - 0xc0) = 0xb;
    *(uint64_t*)(v1 - 0xb8) = v71;
    *(uint64_t*)(v1 - 0xb0) = v70;
    uint64_t v78 = 0;
    while (true) {
        v79 = v1 - 0x478;
        *(uint64_t*)v79 = v78;
        uint64_t v80 = v1 - 0x2b8;
        *(uint64_t*)v80 = v66;
        uint64_t v81 = v1 - 0x248;
        runtime_typedmemmove(&g_b2e3a0, v81, v66, v78) /* arguments inferred */;
        uint64_t v83;
        v82 = tx2_internal_config_ValidateExternalIP(*(uint64_t*)v81, *(uint64_t*)(v1 - 0x240), *(uint64_t*)(v1 - 0x238), *(uint64_t*)(v1 - 0x230), &rbx=v83) /* arguments inferred */;
        bool v84 = v82 == 0;
        if (!v84) {
            uint64_t v85 = v1 - 0x208;
            *(uint128_t*)v85 = unknown_xmm15_aefca5;
            uint64_t v86 = v1 - 0x1f8;
            *(uint128_t*)v86 = unknown_xmm15_aefca5;
            *(uint64_t*)v85 = (uint64_t)&g_b2b340;
            *(uint64_t*)(v1 - 0x200) = (uint64_t)&g_da5b60;
            if (!v84) v82 = *(uint64_t*)(v82 + 8);
            *(uint64_t*)v86 = v82;
            *(uint64_t*)(v1 - 0x1f0) = v83;
            uint64_t v89;
            uint64_t v87;
            uint64_t v91;
            uint64_t v90;
            uint64_t v88;
            fmt_Fprintln(&g_da71c0, g_16cf6b8, v85, 2, 2, (uint64_t)&g_da5b60, &rbx=v89, &rcx=v87, &rdi=v91, &rsi=v90, &r8=v88) /* arguments inferred */;
            v82 = tx2_internal_console_Exit(2, /*?*/ v89, /*?*/ v87, /*?*/ v91, /*?*/ v90, /*?*/ v88) /* arguments inferred */;
        }
        v78 = *(uint64_t*)v79 + 1;
        if ((int64_t)v78 >= 3) break;
        v66 = *(uint64_t*)v80 + 0x20;
    }
    uint64_t v94;
    uint64_t v93;
    uint64_t v92 = tx2_internal_config_LoadPorts(v82, &rbx=v94, &rcx=v93) /* arguments inferred */;
    bool v95 = v94 == 0;
    if (!v95) {
        uint64_t v96 = v1 - 0x258;
        *(uint128_t*)v96 = unknown_xmm15_aefd3a;
        if (!v95) v94 = *(uint64_t*)(v94 + 8);
        *(uint64_t*)v96 = v94;
        *(uint64_t*)(v1 - 0x250) = v93;
        uint64_t v100;
        uint64_t v97;
        uint64_t v102;
        uint64_t v101;
        uint64_t v98;
        uint64_t v99;
        fmt_Fprintf(&g_da71c0, g_16cf6b8, &g_bd8ea0, 0x1f, v96, 1, 1, &rbx=v100, &rcx=v97, &rdi=v102, &rsi=v101, &r8=v98, &r9=v99) /* arguments inferred */;
        v92 = tx2_internal_console_Exit(1, /*?*/ v100, /*?*/ v97, /*?*/ v102, /*?*/ v101, /*?*/ v98, /*?*/ v99) /* arguments inferred */;
    }
    uint64_t v105;
    uint64_t v104;
    uint64_t v103 = tx2_internal_config_LoadAoiRadius(v92, &rbx=v105, &rcx=v104) /* arguments inferred */;
    bool v106 = v105 == 0;
    if (!v106) {
        uint64_t v107 = v1 - 0x258;
        *(uint128_t*)v107 = unknown_xmm15_aefda0;
        if (!v106) v105 = *(uint64_t*)(v105 + 8);
        *(uint64_t*)v107 = v105;
        *(uint64_t*)(v1 - 0x250) = v104;
        uint64_t v111;
        uint64_t v108;
        uint64_t v113;
        uint64_t v112;
        uint64_t v109;
        uint64_t v110;
        fmt_Fprintf(0xda71c0, g_16cf6b8, 0xbd8ebf, 0x1f, v107, 1, 1, &rbx=v111, &rcx=v108, &rdi=v113, &rsi=v112, &r8=v109, &r9=v110) /* arguments inferred */;
        v103 = tx2_internal_console_Exit(1, /*?*/ v111, /*?*/ v108, /*?*/ v113, /*?*/ v112, /*?*/ v109, /*?*/ v110) /* arguments inferred */;
    }
    uint64_t v115;
    uint64_t v114 = tx2_internal_config_LoadAccountXML(v103, &rbx=v115) /* arguments inferred */;
    bool v116 = v114 == 0;
    if (!v116) {
        uint64_t v117 = v1 - 0x258;
        *(uint128_t*)v117 = unknown_xmm15_aefe05;
        if (!v116) v114 = *(uint64_t*)(v114 + 8);
        *(uint64_t*)v117 = v114;
        *(uint64_t*)(v1 - 0x250) = v115;
        uint64_t v121;
        uint64_t v118;
        uint64_t v123;
        uint64_t v122;
        uint64_t v119;
        uint64_t v120;
        fmt_Fprintf(0xda71c0, g_16cf6b8, 0xbdf3a4, 0x25, v117, 1, 1, &rbx=v121, &rcx=v118, &rdi=v123, &rsi=v122, &r8=v119, &r9=v120) /* arguments inferred */;
        v114 = tx2_internal_console_Exit(1, /*?*/ v121, /*?*/ v118, /*?*/ v123, /*?*/ v122, /*?*/ v119, /*?*/ v120) /* arguments inferred */;
    }
    uint64_t v124 = *(uint64_t*)v77;
    if (v124 == 0) {
        v125 = tx2_internal_config_RegistryAddr(v114, &rbx=v124) /* arguments inferred */;
    } else {
        v125 = *(uint64_t*)v75;
    }
    *(uint64_t*)v77 = v124;
    *(uint64_t*)v75 = v125;
    uint64_t v126 = *(uint64_t*)v37;
    if (v126 == 0) {
        uint64_t v129;
        uint64_t v128;
        uint64_t v127 = os_Getenv(0xbbc81a, 0xc, v126, &rbx=v129, &rcx=v128) /* arguments inferred */;
        v130 = strings_TrimSpace(v127, /*?*/ v129, /*?*/ v128, &rbx=v126) /* arguments inferred */;
    } else {
        v130 = *(uint64_t*)v36;
    }
    *(uint64_t*)v37 = v126;
    *(uint64_t*)v36 = v130;
    uint64_t v133;
    uint64_t v132;
    uint64_t v135;
    uint64_t v134;
    uint64_t v131 = main_parseSpaces(*(uint64_t*)v35, *(uint64_t*)v34, &rbx=v133, &rcx=v132, &rdi=v135, &rsi=v134) /* arguments inferred */;
    uint64_t v136 = v1 - 0x2c0;
    *(uint64_t*)v136 = v131;
    uint64_t v137 = v1 - 0x4f8;
    *(uint64_t*)v137 = v133;
    uint64_t v138 = v1 - 0x4f0;
    *(uint64_t*)v138 = v132;
    bool v139 = *(uint64_t*)v37 == 0;
    uint64_t v140 = v139 ? 0xbb5eea : *(uint64_t*)v36;
    *(uint64_t*)v36 = v140;
    *(uint64_t*)v37 = v139 ? 3 : *(uint64_t*)v37;
    bool v141 = v135 == 0;
    if (!v141) {
        uint64_t v142 = v1 - 0x258;
        *(uint128_t*)v142 = unknown_xmm15_aefef0;
        if (!v141) v135 = *(uint64_t*)(v135 + 8);
        *(uint64_t*)v142 = v135;
        *(uint64_t*)(v1 - 0x250) = v134;
        main_fatal(0xbb598b, 2, v142, 1, 1, v140, 3) /* arguments inferred */;
        v131 = *(uint64_t*)v136;
        v133 = *(uint64_t*)v137;
        v140 = *(uint64_t*)v36;
    }
    if (v133 == 0) {
        main_fatal(0xbff36a, 0x5e, 0, 0, 0, v140, 3) /* arguments inferred */;
        v131 = *(uint64_t*)v136;
        v133 = *(uint64_t*)v137;
    }
    uint64_t v143 = *(uint64_t*)v22;
    if (v143 == 0) {
        if (v133 == 0) {
            runtime_panicIndex(0) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint32_t v144 = *(uint32_t*)v131;
        int64_t v145 = g_16d1c48;
        v146 = g_16d1c40;
        if (v145 == 0) {
            v143 = 0;
        } else {
            v147 = 0;
            while (true) {
                v143 = *(uint64_t*)(v146 + 6 /* 0x18 bytes */);
                if (*v146 == v144) break;
                uint64_t v148 = v147 + 1;
                if (v145 <= (int64_t)v148) {
                    v143 = 0;
                    break;
                }
                v146 = v146 + 8 /* 0x20 bytes */;
                v147 = v148;
            }
        }
    }
    *(uint64_t*)v22 = v143;
    uint64_t v149 = *(uint64_t*)v38;
    if (v149 != 0) {
        v150 = *(uint64_t*)v39;
    } else {
        if (v143 == 0) {
            *(uint128_t*)(v1 - 0x258) = unknown_xmm15_aefef0;
            if (v133 == 0) {
                runtime_panicIndex(0) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint64_t v151 = runtime_convT32(*(uint32_t*)v131) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x258) = 0xb2b500;
            *(uint64_t*)(v1 - 0x250) = v151;
            main_fatal(0xc017e4, 0x64, v1 - 0x258, 1, 1) /* arguments inferred */;
        }
        uint64_t v152 = v1 - 0x208;
        *(uint128_t*)v152 = unknown_xmm15_aefef0;
        uint64_t v153 = v1 - 0x1f8;
        *(uint128_t*)v153 = unknown_xmm15_aefef0;
        uint64_t v154 = runtime_convTstring(0xbb98e5, 9) /* arguments inferred */;
        *(uint64_t*)v152 = 0xb2b340;
        *(uint64_t*)(v1 - 0x200) = v154;
        uint64_t v155 = runtime_convT64(*(uint64_t*)v22) /* arguments inferred */;
        *(uint64_t*)v153 = 0xb2aa80;
        *(uint64_t*)(v1 - 0x1f0) = v155;
        v150 = fmt_Sprintf(0xbb68f2, 5, v152, 2, 2, &rbx=v149) /* arguments inferred */;
        v143 = *(uint64_t*)v22;
    }
    if (v143 == 0) {
        *(uint64_t*)v38 = v149;
        *(uint64_t*)v39 = v150;
        uint64_t v156 = strings_LastIndex(v150) /* arguments inferred */;
        if ((int64_t)v156 <= 0) {
            v143 = *(uint64_t*)v22;
        } else {
            if (*(uint64_t*)v38 < v156 + 1) {
                runtime_panicSliceB(v156 + 1) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint64_t v157 = *(uint64_t*)v38 - v156 - 1;
            v143 = strconv_Atoi(((uint64_t)((int64_t)(0 - v157) >> 63) & (v156 + 1)) + *(uint64_t*)v39, v157, v157) /* arguments inferred */;
        }
        if (v143 == 0) {
            uint64_t v158 = v1 - 0x480;
            *(uint64_t*)v158 = v143;
            *(uint128_t*)(v1 - 0x258) = unknown_xmm15_af019a;
            uint64_t v159 = runtime_convTstring(*(uint64_t*)v39, *(uint64_t*)v38) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x258) = 0xb2b340;
            *(uint64_t*)(v1 - 0x250) = v159;
            main_fatal(0xbeded6, 0x3b, v1 - 0x258, 1, 1) /* arguments inferred */;
            v143 = *(uint64_t*)v158;
        }
    }
    *(uint64_t*)v22 = v143;
    uint64_t v160 = v1 - 0x208;
    *(uint128_t*)v160 = unknown_xmm15_aefef0;
    uint64_t v161 = v1 - 0x1f8;
    *(uint128_t*)v161 = unknown_xmm15_aefef0;
    *(uint64_t*)v160 = 0xb2b340;
    uint64_t v162 = v1 - 0x200;
    *(uint64_t*)v162 = 0xda5b70;
    uint64_t v163 = runtime_convT64(v143) /* arguments inferred */;
    *(uint64_t*)v161 = 0xb2aa80;
    uint64_t v164 = v1 - 0x1f0;
    *(uint64_t*)v164 = v163;
    uint64_t v166;
    uint64_t v165 = fmt_Sprintf(0xbb68f2, 5, v160, 2, 2, &rbx=v166) /* arguments inferred */;
    if (*(uint64_t*)v137 == 0) {
        runtime_panicIndex(0) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    *(uint64_t*)v39 = v165;
    *(uint64_t*)v38 = v166;
    uint32_t *v167 = *(uint32_t **)v136;
    uint64_t v168 = strconv_FormatInt(*v167, 0xa, v167) /* arguments inferred */;
    uint64_t v169 = v1 - 0x1e8;
    *(uint128_t*)v169 = unknown_xmm15_af0308;
    uint64_t v170 = v1 - 0x1d8;
    *(uint128_t*)v170 = unknown_xmm15_af0308;
    uint64_t v171 = v1 - 0x1c8;
    *(uint128_t*)v171 = unknown_xmm15_af0308;
    uint64_t v172 = g_16d11a8;
    *(uint64_t*)v169 = g_16d11a0;
    *(uint64_t*)(v1 - 0x1e0) = v172;
    *(uint64_t*)v170 = 0xbb5ee1;
    *(uint64_t*)(v1 - 0x1d0) = 3;
    uint64_t v174;
    uint64_t v173 = runtime_concatstring3(0, 0xbb6680, 4, v168, &rbx=v174) /* arguments inferred */;
    *(uint64_t*)v171 = v173;
    *(uint64_t*)(v1 - 0x1c0) = v174;
    uint64_t v175 = path_filepath_Join(v169, 3, 3) /* arguments inferred */;
    uint64_t v176 = tx2_internal_logg_New(v175) /* arguments inferred */;
    uint64_t v177 = v1 - 0x318;
    *(uint64_t*)v177 = v176;
    uint64_t v178 = v1 - 0x278;
    *(uint128_t*)v178 = unknown_xmm15_af03b5;
    *(uint64_t*)v178 = 0xaf3d40;
    *(uint64_t*)(v1 - 0x270) = v176;
    *(uint64_t*)v8 = v178;
    *(uint8_t*)v9 = 3;
    if (g_17286c2 != 0) {
        uint64_t v179 = tx2_internal_config_PortsPath(v176) /* arguments inferred */;
        uint64_t v181;
        uint64_t v182;
        uint64_t v180 = runtime_concatstring2(v1 - 0x370, 0xbc40a3, 0x11, v179, &rbx=v181, &rdi=v182) /* arguments inferred */;
        tx2_internal_logg___Logger__Info(*(uint64_t*)v177, v180, /*?*/ v181, /*?*/ v182) /* arguments inferred */;
        v176 = *(uint64_t*)v177;
    }
    tx2_internal_logg___Logger__Info(v176, 0xc0cd8a, 0x8a) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v177, 0xbee4ec, 0x3c) /* arguments inferred */;
    *(uint128_t*)v160 = unknown_xmm15_af0467;
    *(uint128_t*)v161 = unknown_xmm15_af0467;
    uint64_t v183 = runtime_convTslice(*(uint64_t*)v136, *(uint64_t*)v137, *(uint64_t*)v138) /* arguments inferred */;
    *(uint64_t*)v160 = 0xb28760;
    *(uint64_t*)v162 = v183;
    uint64_t v184 = runtime_convTstring(*(uint64_t*)v36, *(uint64_t*)v37) /* arguments inferred */;
    *(uint64_t*)v161 = 0xb2b340;
    *(uint64_t*)v164 = v184;
    uint64_t v185 = fmt_Sprintf(0xbd48d4, 0x1c, v160, 2, 2) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v177, v185) /* arguments inferred */;
    *(uint128_t*)(v1 - 0x258) = unknown_xmm15_af050d;
    uint64_t v186 = runtime_convT64(*(uint64_t*)v22) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x258) = 0xb2aa80;
    *(uint64_t*)(v1 - 0x250) = v186;
    uint64_t v187 = fmt_Sprintf(0xbce9e6, 0x18, v1 - 0x258, 1, 1) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v177, v187) /* arguments inferred */;
    uint64_t v188 = runtime_concatstring2(v1 - 0x390, 0xbc7680, 0x14, *(uint64_t*)v39, *(uint64_t*)v38) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v177, v188) /* arguments inferred */;
    uint64_t v189 = runtime_concatstring2(v1 - 0x3b0, 0xbc7694, 0x14, *(uint64_t*)v75, *(uint64_t*)v77) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v177, v189) /* arguments inferred */;
    uint64_t v190 = runtime_concatstring2(v1 - 0x3d0, 0xbc59ff, 0x13, g_16d11a0, g_16d11a8) /* arguments inferred */;
    uint64_t v191 = tx2_internal_logg___Logger__Info(*(uint64_t*)v177, v190) /* arguments inferred */;
    uint64_t v192 = tx2_internal_config_AoiRadiusSummary(v191) /* arguments inferred */;
    uint64_t v193 = runtime_concatstring2(v1 - 0x3f0, 0xbccdf8, 0x16, v192) /* arguments inferred */;
    uint64_t v194 = tx2_internal_logg___Logger__Info(*(uint64_t*)v177, v193) /* arguments inferred */;
    uint64_t v195 = tx2_internal_config_AoiMaxPlayersSummary(v194) /* arguments inferred */;
    uint64_t v196 = runtime_concatstring2(v1 - 0x410, 0xbcce0e, 0x16, v195) /* arguments inferred */;
    uint64_t v197 = tx2_internal_logg___Logger__Info(*(uint64_t*)v177, v196) /* arguments inferred */;
    uint64_t v198 = tx2_internal_config_NpcAoiSummary(v197) /* arguments inferred */;
    uint64_t v199 = runtime_concatstring2(v1 - 0x430, 0xbc74b7, 0x13, v198) /* arguments inferred */;
    uint64_t v200 = tx2_internal_logg___Logger__Info(*(uint64_t*)v177, v199) /* arguments inferred */;
    uint64_t v201 = tx2_internal_config_PetSummary(v200) /* arguments inferred */;
    uint64_t v203;
    uint64_t v204;
    uint64_t v202 = runtime_concatstring2(v1 - 0x450, 0xbd577c, 0x1c, v201, &rbx=v203, &rdi=v204) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v177, v202, /*?*/ v203, /*?*/ v204) /* arguments inferred */;
    uint64_t v205 = g_16d1be0;
    if (g_16d1be8 != 0) {
        uint64_t v206 = v1 - 0x500;
        *(uint64_t*)v206 = g_16d1be8;
        v207 = 0;
        while (true) {
            *(uint64_t*)v79 = v207;
            uint64_t v208 = v1 - 0x2e0;
            *(uint64_t*)v208 = v205;
            uint64_t v210;
            uint64_t v212;
            uint64_t v211;
            uint64_t v209 = runtime_concatstring2(v1 - 0x470, 0xbcce24, 0x16, *(uint64_t*)v205, *(uint64_t*)(v205 + 8), &rbx=v210, &rdi=v212, &rsi=v211) /* arguments inferred */;
            tx2_internal_logg___Logger__Info(*(uint64_t*)v177, v209, /*?*/ v210, /*?*/ v212, /*?*/ v211) /* arguments inferred */;
            v207 = *(uint64_t*)v79 + 1;
            if ((int64_t)*(uint64_t*)v206 <= (int64_t)v207) break;
            v205 = *(uint64_t*)v208 + 0x10;
        }
    }
    tx2_internal_logg___Logger__Info(*(uint64_t*)v177, 0xc0cd8a, 0x8a) /* arguments inferred */;
    uint64_t v214;
    uint64_t v213 = os_Getenv(0xbbdb96, 0xd, &rbx=v214) /* arguments inferred */;
    uint64_t v216;
    uint64_t v215 = strings_TrimSpace(v213, /*?*/ v214, &rbx=v216) /* arguments inferred */;
    uint64_t v217 = v1 - 0x1b8;
    *(uint128_t*)v217 = unknown_xmm15_af0765;
    uint64_t v218 = v1 - 0x1b0;
    *(uint128_t*)v218 = unknown_xmm15_af0765;
    uint64_t v219 = v1 - 0x1a0;
    *(uint128_t*)v219 = unknown_xmm15_af0765;
    uint64_t v220 = v1 - 0x190;
    *(uint128_t*)v220 = unknown_xmm15_af0765;
    uint64_t v221 = g_16d10b8;
    *(uint64_t*)v217 = g_16d10b0;
    *(uint64_t*)v218 = v221;
    uint64_t v222 = g_16d11b8;
    *(uint64_t*)(v1 - 0x1a8) = g_16d11b0;
    *(uint64_t*)v219 = v222;
    *(uint64_t*)v220 = v215;
    *(uint64_t*)(v1 - 0x188) = v216;
    *(uint64_t*)v5 = *(uint64_t*)v217;
    *(uint128_t*)(v1 - 0x588) = *(uint128_t*)v218;
    *(uint128_t*)(v1 - 0x578) = *(uint128_t*)v219;
    *(uint128_t*)(v1 - 0x568) = *(uint128_t*)v220;
    uint64_t v225;
    uint64_t v224;
    uint64_t v223 = tx2_internal_store_New(0xda88c8, *(uint64_t*)v177, &rbx=v225, &rcx=v224) /* arguments inferred */;
    if (v225 != 0) {
        uint64_t v226 = v1 - 0x308;
        *(uint64_t*)v226 = v224;
        uint64_t v227 = v1 - 0x4b8;
        *(uint64_t*)v227 = v225;
        uint64_t v228 = v1 - 0x350;
        *(uint64_t*)v228 = v223;
        tx2_internal_logg___Logger__Error(*(uint64_t*)v177, 0xbcfe3e, 0x18) /* arguments inferred */;
        *(uint128_t*)(v1 - 0x258) = unknown_xmm15_af0860;
        v229 = *(uint64_t*)v227;
        if (v229 != 0) v229 = *(uint64_t*)(v229 + 8);
        *(uint64_t*)(v1 - 0x258) = v229;
        *(uint64_t*)(v1 - 0x250) = *(uint64_t*)v226;
        uint64_t v233;
        uint64_t v230;
        uint64_t v235;
        uint64_t v234;
        uint64_t v231;
        uint64_t v232;
        fmt_Fprintf(0xda71c0, g_16cf6b8, 0xbdf37f, 0x25, v1 - 0x258, 1, 1, &rbx=v233, &rcx=v230, &rdi=v235, &rsi=v234, &r8=v231, &r9=v232) /* arguments inferred */;
        tx2_internal_console_Exit(1, /*?*/ v233, /*?*/ v230, /*?*/ v235, /*?*/ v234, /*?*/ v231, /*?*/ v232) /* arguments inferred */;
        v223 = *(uint64_t*)v228;
    }
    uint64_t v236 = v1 - 0x288;
    *(uint128_t*)v236 = unknown_xmm15_af0820;
    *(uint64_t*)v236 = 0xaf3ce0;
    *(uint64_t*)(v1 - 0x280) = v223;
    uint64_t v237 = v1 - 0x20;
    *(uint64_t*)v237 = v236;
    *(uint8_t*)v9 = 7;
    uint64_t v238 = tx2_internal_server_New(*(uint64_t*)v177, v223, v236) /* arguments inferred */;
    uint64_t v239 = v1 - 0x348;
    *(uint64_t*)v239 = v238;
    uint64_t v240 = runtime_newobject(0xb91a20) /* arguments inferred */;
    uint64_t v241 = v1 - 0x2a0;
    *(uint64_t*)v241 = v240;
    uint64_t v242 = runtime_newobject(0xb548a0) /* arguments inferred */;
    uint64_t v243 = v1 - 0x2a8;
    *(uint64_t*)v243 = v242;
    *(uint128_t*)v242 = unknown_xmm15_af094a;
    *(uint64_t*)v68 = v72;
    sub_465870(v242) /* arguments inferred */;
    uint64_t v244 = *(uint64_t*)v68;
    *(uint64_t*)(v1 - 0x78) = *(uint64_t*)v22;
    *(uint64_t*)(v1 - 0x70) = *(uint64_t*)v136;
    *(uint64_t*)(v1 - 0x68) = *(uint64_t*)v137;
    *(uint64_t*)(v1 - 0x60) = *(uint64_t*)v138;
    *(uint8_t*)(v1 - 0x97) = *(uint8_t*)v23;
    uint64_t v245 = runtime_newobject(0xb56920) /* arguments inferred */;
    *(uint64_t*)v245 = 0xaf3a20;
    if (g_1729780 != 0) {
        v245 = runtime_gcWriteBarrierCX(v245) /* arguments inferred */;
    } else {
        *(uint64_t*)(v245 + 8) = *(uint64_t*)v243;
    }
    *(uint64_t*)(v1 - 0x50) = v245;
    uint64_t v246 = runtime_newobject(0xb56920) /* arguments inferred */;
    *(uint64_t*)v246 = 0xaf38e0;
    if (g_1729780 != 0) {
        v246 = runtime_gcWriteBarrierCX(v246) /* arguments inferred */;
    } else {
        *(uint64_t*)(v246 + 8) = *(uint64_t*)v243;
    }
    *(uint64_t*)(v1 - 0x48) = v246;
    uint64_t v247 = runtime_newobject(0xb56920) /* arguments inferred */;
    *(uint64_t*)v247 = 0xaf3740;
    if (g_1729780 != 0) {
        v247 = runtime_gcWriteBarrierCX(v247) /* arguments inferred */;
    } else {
        *(uint64_t*)(v247 + 8) = *(uint64_t*)v243;
    }
    *(uint64_t*)(v1 - 0x40) = v247;
    uint64_t v248 = runtime_newobject(0xb64220) /* arguments inferred */;
    *(uint64_t*)v248 = 0xaf34a0;
    if (g_1729780 != 0) {
        uint64_t v249 = runtime_gcWriteBarrierCX(v248) /* arguments inferred */;
        v248 = runtime_gcWriteBarrierDX(v249) /* arguments inferred */;
    } else {
        *(uint64_t*)(v248 + 8) = *(uint64_t*)v243;
        *(uint64_t*)(v248 + 0x10) = *(uint64_t*)v177;
    }
    *(uint64_t*)(v1 - 0x38) = v248;
    uint64_t v250 = runtime_newobject(0xb56920) /* arguments inferred */;
    *(uint64_t*)v250 = 0xaf3260;
    if (g_1729780 != 0) {
        v250 = runtime_gcWriteBarrierCX(v250) /* arguments inferred */;
    } else {
        *(uint64_t*)(v250 + 8) = *(uint64_t*)v243;
    }
    *(uint64_t*)(v1 - 0x30) = v250;
    *(uint64_t*)v68 = v244;
    sub_465870(v250) /* arguments inferred */;
    uint64_t v252;
    uint64_t v251 = tx2_internal_server___Server__Start(*(uint64_t*)v239, &rbx=v252) /* arguments inferred */;
    if (v251 != 0) {
        uint64_t v253 = v1 - 0x310;
        *(uint64_t*)v253 = v252;
        uint64_t v254 = v1 - 0x4c0;
        *(uint64_t*)v254 = v251;
        tx2_internal_logg___Logger__Error(*(uint64_t*)v177, 0xbcfee6, 0x18, v251) /* arguments inferred */;
        *(uint128_t*)(v1 - 0x258) = unknown_xmm15_af0bb8;
        v255 = *(uint64_t*)v254;
        if (v255 != 0) v255 = *(uint64_t*)(v255 + 8);
        *(uint64_t*)(v1 - 0x258) = v255;
        *(uint64_t*)(v1 - 0x250) = *(uint64_t*)v253;
        uint64_t v259;
        uint64_t v256;
        uint64_t v261;
        uint64_t v260;
        uint64_t v257;
        uint64_t v258;
        fmt_Fprintf(0xda71c0, g_16cf6b8, 0xbdc3a0, 0x22, v1 - 0x258, 1, 1, &rbx=v259, &rcx=v256, &rdi=v261, &rsi=v260, &r8=v257, &r9=v258) /* arguments inferred */;
        tx2_internal_console_Exit(1, /*?*/ v259, /*?*/ v256, /*?*/ v261, /*?*/ v260, /*?*/ v257, /*?*/ v258) /* arguments inferred */;
    }
    uint64_t *v262 = (uint64_t *)runtime_newobject(0xb64220) /* arguments inferred */;
    uint64_t v263 = v1 - 0x2c8;
    *(uint64_t*)v263 = (uint64_t)v262;
    *v262 = 0xaf2fe0;
    if (g_1729780 != 0) {
        uint64_t v264 = runtime_gcWriteBarrierCX(v262) /* arguments inferred */;
        runtime_gcWriteBarrierDX(v264) /* arguments inferred */;
    } else {
        v262[1] = *(uint64_t*)v243;
        v262[2] = *(uint64_t*)v177;
    }
    uint64_t v265 = runtime_makechan(0xb29840, 0) /* arguments inferred */;
    uint64_t v266 = v1 - 0x328;
    *(uint64_t*)v266 = v265;
    uint64_t v267 = runtime_newobject(0xb5fce0) /* arguments inferred */;
    uint64_t v268 = v1 - 0x2b0;
    *(uint64_t*)v268 = v267;
    uint64_t *v269 = (uint64_t *)runtime_newobject(0xb79140) /* arguments inferred */;
    uint64_t v270 = v1 - 0x2d0;
    *(uint64_t*)v270 = (uint64_t)v269;
    *v269 = 0xaf2ec0;
    if (g_1729780 != 0) {
        uint64_t v271 = runtime_gcWriteBarrierCX(v269) /* arguments inferred */;
        uint64_t v272 = runtime_gcWriteBarrierCX(v271) /* arguments inferred */;
        runtime_gcWriteBarrierDX(v272) /* arguments inferred */;
    } else {
        v269[1] = *(uint64_t*)v268;
        v269[2] = *(uint64_t*)v177;
        v269[3] = *(uint64_t*)v266;
    }
    *(uint128_t*)(v1 - 0x258) = unknown_xmm15_af0cc8;
    uint64_t v273 = runtime_convT32(*(uint32_t*)(*(uint64_t*)v136)) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x258) = 0xb2b500;
    *(uint64_t*)(v1 - 0x250) = v273;
    uint64_t v275;
    uint64_t v274 = fmt_Sprintf(0xbb76f5, 6, v1 - 0x258, 1, 1, &rbx=v275) /* arguments inferred */;
    uint64_t v276 = v1 - 0x148;
    *(uint128_t*)v276 = unknown_xmm15_af0d90;
    uint64_t v277 = v1 - 0x138;
    *(uint128_t*)v277 = unknown_xmm15_af0d90;
    *(uint128_t*)v67 = unknown_xmm15_af0d90;
    uint64_t v278 = v1 - 0x118;
    *(uint128_t*)v278 = unknown_xmm15_af0d90;
    *(uint8_t*)v276 = 2;
    *(uint64_t*)(v1 - 0x140) = v274;
    *(uint64_t*)v277 = v275;
    *(uint64_t*)(v1 - 0x130) = *(uint64_t*)v39;
    *(uint64_t*)v67 = *(uint64_t*)v38;
    *(uint64_t*)(v1 - 0x120) = *(uint64_t*)v136;
    *(uint64_t*)v278 = *(uint64_t*)v137;
    *(uint64_t*)(v1 - 0x110) = *(uint64_t*)v138;
    uint64_t *v279 = (uint64_t *)runtime_newobject(0xb8ddc0, *(uint64_t*)v136, *(uint64_t*)v39, *(uint64_t*)v138, *(uint64_t*)v137) /* arguments inferred */;
    *v279 = 0xaf1b60;
    if (g_1729780 != 0) {
        v279 = (uint64_t *)runtime_gcWriteBarrierCX(v279) /* arguments inferred */;
    } else {
        v279[1] = *(uint64_t*)v270;
    }
    *(uint64_t*)(v1 - 0x2d8) = (uint64_t)v279;
    v279[3] = *(uint64_t*)v137;
    uint64_t v280 = *(uint64_t*)v138;
    v279[4] = v280;
    if (g_1729780 != 0) {
        uint64_t v281 = runtime_gcWriteBarrierSI(v279, v280) /* arguments inferred */;
        uint64_t v282 = runtime_gcWriteBarrierR8(v281) /* arguments inferred */;
        uint64_t v283 = runtime_gcWriteBarrierR9(v282) /* arguments inferred */;
        uint64_t v284 = runtime_gcWriteBarrierCX(v283) /* arguments inferred */;
        runtime_gcWriteBarrierCX(v284) /* arguments inferred */;
    } else {
        v279[2] = *(uint64_t*)v136;
        v279[5] = *(uint64_t*)v239;
        v279[6] = *(uint64_t*)v177;
        v279[7] = *(uint64_t*)v263;
        v279[8] = *(uint64_t*)v243;
    }
    uint64_t *v285 = (uint64_t *)runtime_newobject(0xb64180) /* arguments inferred */;
    *v285 = 0xaf1900;
    if (g_1729780 != 0) {
        uint64_t v286 = runtime_gcWriteBarrierBX(v285, *(uint64_t*)v177, 0xaf1900, v285 + 1 /* 8 bytes */) /* arguments inferred */;
        runtime_gcWriteBarrierDX(v286) /* arguments inferred */;
    } else {
        v285[1] = *(uint64_t*)v177;
        v285[2] = *(uint64_t*)v241;
    }
    *(uint128_t*)v5 = *(uint128_t*)v276;
    *(uint128_t*)(v1 - 0x580) = *(uint128_t*)v277;
    *(uint128_t*)(v1 - 0x570) = *(uint128_t*)v67;
    *(uint128_t*)(v1 - 0x560) = *(uint128_t*)v278;
    uint64_t v289;
    uint64_t v288;
    uint64_t v287 = tx2_internal_cluster_DialRetry(0xda8878, &rbx=v289, &rcx=v288) /* arguments inferred */;
    if (g_1729780 != 0) {
        v290 = *(uint64_t **)v241;
        runtime_gcWriteBarrier(v287) /* arguments inferred */;
    } else {
        v290 = *(uint64_t **)v241;
        *v290 = v287;
    }
    if (v289 != 0) {
        uint64_t v291 = v1 - 0x308;
        *(uint64_t*)v291 = v288;
        uint64_t v292 = v1 - 0x4b8;
        *(uint64_t*)v292 = v289;
        tx2_internal_logg___Logger__Error(*(uint64_t*)v177, 0xbcb180, 0x15) /* arguments inferred */;
        *(uint128_t*)(v1 - 0x258) = unknown_xmm15_af1047;
        v293 = *(uint64_t*)v292;
        if (v293 != 0) v293 = *(uint64_t*)(v293 + 8);
        *(uint64_t*)(v1 - 0x258) = v293;
        *(uint64_t*)(v1 - 0x250) = *(uint64_t*)v291;
        uint64_t v297;
        uint64_t v294;
        uint64_t v299;
        uint64_t v298;
        uint64_t v295;
        uint64_t v296;
        fmt_Fprintf(0xda71c0, g_16cf6b8, 0xbdc3c2, 0x22, v1 - 0x258, 1, 1, &rbx=v297, &rcx=v294, &rdi=v299, &rsi=v298, &r8=v295, &r9=v296) /* arguments inferred */;
        tx2_internal_console_Exit(1, /*?*/ v297, /*?*/ v294, /*?*/ v299, /*?*/ v298, /*?*/ v295, /*?*/ v296) /* arguments inferred */;
        v290 = *(uint64_t **)v241;
    }
    uint64_t v300 = v1 - 0x298;
    uint64_t v301 = *v290;
    *(uint128_t*)v300 = unknown_xmm15_af0fe9;
    *(uint64_t*)v300 = 0xaf18a0;
    *(uint64_t*)(v1 - 0x290) = v301;
    *(uint64_t*)v7 = v300;
    *(uint8_t*)v9 = 0xf;
    sync_atomic___Value__Store(*(uint64_t*)v243, 0xb91a20, *v290, 0xaf18a0, v300) /* arguments inferred */;
    uint64_t v302 = tx2_internal_cluster___Node__ID(*(uint64_t*)(*(uint64_t*)v241)) /* arguments inferred */;
    *(uint128_t*)v160 = unknown_xmm15_af112a;
    *(uint128_t*)v161 = unknown_xmm15_af112a;
    uint64_t v303 = runtime_convT32(v302) /* arguments inferred */;
    *(uint64_t*)v160 = 0xb2b500;
    *(uint64_t*)v162 = v303;
    uint64_t v304 = runtime_convTstring(*(uint64_t*)v39, *(uint64_t*)v38) /* arguments inferred */;
    *(uint64_t*)v161 = 0xb2b340;
    *(uint64_t*)v164 = v304;
    uint64_t v305 = fmt_Sprintf(0xbf0832, 0x41, v160, 2, 2) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v177, v305) /* arguments inferred */;
    main_askWorldClock(*(uint64_t*)(*(uint64_t*)v241), *(uint64_t*)v177) /* arguments inferred */;
    uint64_t v306;
    main_askTeamRoster(*(uint64_t*)(*(uint64_t*)v241), *(uint64_t*)v177, &rbx=v306) /* arguments inferred */;
    uint64_t *v307 = (uint64_t *)runtime_newobject(0xb89220, /*?*/ v306) /* arguments inferred */;
    *v307 = 0xaf1620;
    if (g_1729780 != 0) {
        uint64_t v308 = runtime_gcWriteBarrierCX(v307) /* arguments inferred */;
        uint64_t v309 = runtime_gcWriteBarrierDX(v308) /* arguments inferred */;
        v307 = (uint64_t *)runtime_gcWriteBarrierBX(v309, *(uint64_t*)v241) /* arguments inferred */;
    } else {
        v307[1] = *(uint64_t*)v266;
        v307[2] = *(uint64_t*)v239;
        v307[3] = *(uint64_t*)v241;
    }
    v307[5] = *(uint64_t*)v37;
    if (g_1729780 != 0) {
        v307 = (uint64_t *)runtime_gcWriteBarrierBX(v307, *(uint64_t*)v36) /* arguments inferred */;
    } else {
        v307[4] = *(uint64_t*)v36;
    }
    v307[7] = *(uint64_t*)v137;
    v307[8] = *(uint64_t*)v138;
    if (g_1729780 != 0) {
        v307 = (uint64_t *)runtime_gcWriteBarrierBX(v307, *(uint64_t*)v136) /* arguments inferred */;
    } else {
        v307[6] = *(uint64_t*)v136;
    }
    runtime_newproc(v307) /* arguments inferred */;
    uint64_t v310 = runtime_makechan(0xb29800, 1) /* arguments inferred */;
    uint64_t v311 = v1 - 0x338;
    *(uint64_t*)v311 = v310;
    uint64_t v312 = v1 - 0x228;
    *(uint128_t*)v312 = unknown_xmm15_af12f1;
    uint64_t v313 = v1 - 0x218;
    *(uint128_t*)v313 = unknown_xmm15_af12f1;
    uint64_t v314 = g_16b6c18;
    *(uint64_t*)v312 = g_16b6c10;
    *(uint64_t*)(v1 - 0x220) = v314;
    *(uint64_t*)v313 = 0xda8cd8;
    *(uint64_t*)(v1 - 0x210) = 0xda5288;
    uint64_t v316;
    uint64_t v315;
    uint64_t v317;
    os_signal_Notify(v310, v312, 2, 2, &rbx=v316, &rcx=v315, &rdi=v317) /* arguments inferred */;
    uint64_t *v318 = (uint64_t *)runtime_newobject(0xb642c0, /*?*/ v316, /*?*/ v315, /*?*/ v317) /* arguments inferred */;
    *v318 = 0xaf15c0;
    if (g_1729780 != 0) {
        uint64_t v319 = runtime_gcWriteBarrierCX(v318) /* arguments inferred */;
        v318 = (uint64_t *)runtime_gcWriteBarrierCX(v319) /* arguments inferred */;
    } else {
        v318[1] = *(uint64_t*)v311;
        v318[2] = *(uint64_t*)v270;
    }
    runtime_newproc(v318) /* arguments inferred */;
    runtime_chanrecv1(*(uint64_t*)v266, 0) /* arguments inferred */;
    tx2_internal_server___Server__Stop(*(uint64_t*)v239) /* arguments inferred */;
    uint64_t v320 = tx2_internal_logg___Logger__Info(*(uint64_t*)v177, 0xbcaf49, 0x15) /* arguments inferred */;
    *(uint8_t*)v9 = 7;
    uint64_t v321 = ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v7))(v320) /* arguments inferred */;
    *(uint8_t*)v9 = 3;
    ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v237))(v321) /* arguments inferred */;
    *(uint8_t*)v9 = 1;
    uint64_t v322 = *(uint64_t*)(*(uint64_t*)v8);
    ((uint64_t (*)())v322)(v322) /* arguments inferred */;
    *(uint8_t*)v9 = 0;
    uint64_t v323 = *(uint64_t*)(*(uint64_t*)v11);
    return ((uint64_t (*)())v323)(v323) /* arguments inferred */;
L_aeed75:
    if (v55) goto L_aeee0d;
    if (*(uint32_t*)v44 != 0x70732d2d) goto L_aeee0d;
    if (*(uint16_t*)(v44 + 4) != 0x6361) goto L_aeee0d;
    if (*(uint8_t*)(v44 + 6) != 0x65) goto L_aeee0d;
    uint64_t v324 = *(uint64_t*)v46;
    v33 = ((uint64_t (*)())v324)(v324, &rbx=v32) /* arguments inferred */;
    v20 = *(uint64_t*)v21;
    v18 = *(uint64_t*)v19;
    v26 = *(uint64_t*)v54;
    v29 = *(uint64_t*)v41;
    v30 = *(uint64_t*)v40;
    v28 = *(uint64_t*)v39;
    v31 = *(uint64_t*)v37;
    v24 = *(uint64_t*)v36;
    v25 = *(uint64_t*)v53;
    v27 = *(uint64_t*)v38;
    goto L_aeebc8;
L_aeef6f:
    uint64_t v325 = v1 - 0x490;
    *(uint64_t*)v325 = v45;
    uint64_t v326 = v1 - 0x2e8;
    *(uint64_t*)v326 = v44;
    if ((int64_t)v45 >= 7) {
        uint32_t v327 = runtime_memequal(v44, &g_bb8255, 7) /* arguments inferred */;
        v20 = *(uint64_t*)v21;
        v26 = *(uint64_t*)v54;
        v27 = *(uint64_t*)v38;
        v28 = *(uint64_t*)v39;
        v29 = *(uint64_t*)v41;
        v18 = *(uint64_t*)v19;
        v16 = *(uint64_t*)v17;
        v45 = *(uint64_t*)v325;
        v44 = *(uint64_t*)v326;
        v32 = *(uint64_t*)v34;
        v33 = *(uint64_t*)v35;
        v328 = v327;
        v25 = *(uint64_t*)v53;
    } else {
        v328 = 0;
    }
    if (v328 != 0) {
        if ((int64_t)v45 >= 7) {
            uint32_t v329 = runtime_memequal(v44, &g_bb8255, 7) /* arguments inferred */;
            v20 = *(uint64_t*)v21;
            v45 = *(uint64_t*)v325;
            v44 = *(uint64_t*)v326;
            v330 = v329;
        } else {
            v330 = 0;
        }
        if (v330 == 0) {
            v331 = v45;
            v332 = v44;
        } else {
            if (v45 < 7) {
                runtime_panicSliceB(7) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            v331 = v45 - 7;
            v332 = v44 + ((uint32_t)(uint64_t)((int64_t)(0 - v331) >> 63) & 7);
        }
        uint64_t v333 = strconv_Atoi(v332, v331, v20) /* arguments inferred */;
        v20 = *(uint64_t*)v21;
        v18 = *(uint64_t*)v19;
        v26 = *(uint64_t*)v54;
        v29 = *(uint64_t*)v41;
        v27 = *(uint64_t*)v38;
        v30 = *(uint64_t*)v40;
        v28 = *(uint64_t*)v39;
        v31 = *(uint64_t*)v37;
        v24 = *(uint64_t*)v36;
        v32 = *(uint64_t*)v34;
        v33 = *(uint64_t*)v35;
        *(uint64_t*)v22 = v333;
        v25 = *(uint64_t*)v53;
    } else if (v45 != 6) {
        v334 = __flags_x86_subtract_subtract64(v45, 7);
        goto L_aef0b4;
    } else if (*(uint32_t*)v44 != 0x616e2d2d) {
        v334 = __flags_x86_subtract_subtract64(v45, 7);
        goto L_aef0b4;
    } else if (*(uint16_t*)(v44 + 4) == 0x656d) {
        uint64_t v335 = *(uint64_t*)v46;
        v24 = ((uint64_t (*)())v335)(v335, &rbx=v31) /* arguments inferred */;
        v20 = *(uint64_t*)v21;
        v18 = *(uint64_t*)v19;
        v26 = *(uint64_t*)v54;
        v29 = *(uint64_t*)v41;
        v30 = *(uint64_t*)v40;
        v28 = *(uint64_t*)v39;
        v32 = *(uint64_t*)v34;
        v33 = *(uint64_t*)v35;
        v25 = *(uint64_t*)v53;
        v27 = *(uint64_t*)v38;
    } else {
        v334 = __flags_x86_subtract_subtract64(v45, 7);
        goto L_aef0b4;
    }
    goto L_aeebc8;
L_aef0b4:
    if (__x86_cond_ge(v334)) {
        uint32_t v336 = runtime_memequal(v44, &g_bb824e, 7) /* arguments inferred */;
        v20 = *(uint64_t*)v21;
        v26 = *(uint64_t*)v54;
        v27 = *(uint64_t*)v38;
        v28 = *(uint64_t*)v39;
        v29 = *(uint64_t*)v41;
        v18 = *(uint64_t*)v19;
        v16 = *(uint64_t*)v17;
        v45 = *(uint64_t*)v325;
        v44 = *(uint64_t*)v326;
        v32 = *(uint64_t*)v34;
        v33 = *(uint64_t*)v35;
        v337 = v336;
        v25 = *(uint64_t*)v53;
    } else {
        v337 = 0;
    }
    if (v337 == 0) {
        if (v45 != 0xb) goto L_aef2af;
        if (*(uint64_t*)v44 != 0x7472657664612d2d) goto L_aef2af;
        if (*(uint16_t*)(v44 + 8) != 0x7369) goto L_aef2af;
        if (*(uint8_t*)(v44 + 0xa) != 0x65) goto L_aef2af;
        uint64_t v338 = *(uint64_t*)v46;
        v28 = ((uint64_t (*)())v338)(v338, &rbx=v27) /* arguments inferred */;
        v20 = *(uint64_t*)v21;
        v18 = *(uint64_t*)v19;
        v26 = *(uint64_t*)v54;
        v29 = *(uint64_t*)v41;
        v30 = *(uint64_t*)v40;
        v31 = *(uint64_t*)v37;
        v24 = *(uint64_t*)v36;
        v32 = *(uint64_t*)v34;
        v33 = *(uint64_t*)v35;
        v25 = *(uint64_t*)v53;
    } else {
        if ((int64_t)v45 >= 7) {
            uint32_t v339 = runtime_memequal(v44, &g_bb824e, 7) /* arguments inferred */;
            v20 = *(uint64_t*)v21;
            v26 = *(uint64_t*)v54;
            v27 = *(uint64_t*)v38;
            v28 = *(uint64_t*)v39;
            v29 = *(uint64_t*)v41;
            v18 = *(uint64_t*)v19;
            v45 = *(uint64_t*)v325;
            v44 = *(uint64_t*)v326;
            v32 = *(uint64_t*)v34;
            v33 = *(uint64_t*)v35;
            v340 = v339;
            v25 = *(uint64_t*)v53;
        } else {
            v340 = 0;
        }
        if (v340 != 0) {
            if (v45 < 7) {
                runtime_panicSliceB(7) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            v45 = v45 - 7;
            v44 = v44 + ((uint32_t)(uint64_t)((int64_t)(0 - v45) >> 63) & 7);
        }
        v30 = *(uint64_t*)v40;
        v31 = v45;
        v24 = v44;
    }
    goto L_aeebc8;
L_aef2af:
    if ((int64_t)v45 >= 0xc) {
        uint8_t v341 = runtime_memequal(v44, &g_bbc202, 0xc) /* arguments inferred */;
        v20 = *(uint64_t*)v21;
        v26 = *(uint64_t*)v54;
        v27 = *(uint64_t*)v38;
        v28 = *(uint64_t*)v39;
        v29 = *(uint64_t*)v41;
        v18 = *(uint64_t*)v19;
        v16 = *(uint64_t*)v17;
        v45 = *(uint64_t*)v325;
        v44 = *(uint64_t*)v326;
        v32 = *(uint64_t*)v34;
        v33 = *(uint64_t*)v35;
        *(uint8_t*)(v1 - 0x503) = v341;
        v25 = *(uint64_t*)v53;
    } else {
        *(uint8_t*)(v1 - 0x503) = 0;
    }
    if (*(uint8_t*)(v1 - 0x503) == 0) {
        if (v45 != 9) goto L_aef4cf;
        if (*(uint64_t*)v44 != 0x692d646e69622d2d) goto L_aef4cf;
        if (*(uint8_t*)(v44 + 8) != 0x70) goto L_aef4cf;
        uint64_t v342 = *(uint64_t*)v46;
        v30 = ((uint64_t (*)())v342)(v342, &rbx=v29) /* arguments inferred */;
        v20 = *(uint64_t*)v21;
        v18 = *(uint64_t*)v19;
        v26 = *(uint64_t*)v54;
        v27 = *(uint64_t*)v38;
        v28 = *(uint64_t*)v39;
        v31 = *(uint64_t*)v37;
        v24 = *(uint64_t*)v36;
        v32 = *(uint64_t*)v34;
        v33 = *(uint64_t*)v35;
        v25 = *(uint64_t*)v53;
    } else {
        if ((int64_t)v45 >= 0xc) {
            uint32_t v343 = runtime_memequal(v44, &g_bbc202, 0xc) /* arguments inferred */;
            v20 = *(uint64_t*)v21;
            v26 = *(uint64_t*)v54;
            v29 = *(uint64_t*)v41;
            v18 = *(uint64_t*)v19;
            v45 = *(uint64_t*)v325;
            v44 = *(uint64_t*)v326;
            v32 = *(uint64_t*)v34;
            v33 = *(uint64_t*)v35;
            v344 = v343;
            v25 = *(uint64_t*)v53;
        } else {
            v344 = 0;
        }
        if ((uint8_t)v344 != 0) {
            if (v45 < 0xc) {
                runtime_panicSliceB(0xc, v344, v45) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            v45 = v45 - 0xc;
            v44 = v44 + ((uint32_t)(uint64_t)((int64_t)(0 - v45) >> 63) & 0xc);
        }
        v30 = *(uint64_t*)v40;
        v31 = *(uint64_t*)v37;
        v24 = *(uint64_t*)v36;
        v27 = v45;
        v28 = v44;
    }
    goto L_aeebc8;
L_aef4cf:
    if ((int64_t)v45 >= 0xa) {
        uint8_t v345 = runtime_memequal(v44, &g_bba6ad, 0xa) /* arguments inferred */;
        v20 = *(uint64_t*)v21;
        v26 = *(uint64_t*)v54;
        v27 = *(uint64_t*)v38;
        v28 = *(uint64_t*)v39;
        v29 = *(uint64_t*)v41;
        v18 = *(uint64_t*)v19;
        v16 = *(uint64_t*)v17;
        v45 = *(uint64_t*)v325;
        v44 = *(uint64_t*)v326;
        v32 = *(uint64_t*)v34;
        v33 = *(uint64_t*)v35;
        *(uint8_t*)(v1 - 0x504) = v345;
        v25 = *(uint64_t*)v53;
    } else {
        *(uint8_t*)(v1 - 0x504) = 0;
    }
    if (*(uint8_t*)(v1 - 0x504) == 0) {
        if (v45 != 0xa) {
            v346 = __flags_x86_subtract_subtract64(v45, 0xb);
            goto L_aef704;
        }
        if (*(uint64_t*)v44 != 0x7473696765722d2d) {
            v346 = __flags_x86_subtract_subtract64(v45, 0xb);
            goto L_aef704;
        }
        if (*(uint16_t*)(v44 + 8) != 0x7972) {
            v346 = __flags_x86_subtract_subtract64(v45, 0xb);
            goto L_aef704;
        }
        uint64_t v347 = *(uint64_t*)v46;
        v26 = ((uint64_t (*)())v347)(v347, &rbx=v25) /* arguments inferred */;
        v20 = *(uint64_t*)v21;
        v18 = *(uint64_t*)v19;
        v29 = *(uint64_t*)v41;
        v30 = *(uint64_t*)v40;
        v28 = *(uint64_t*)v39;
        v31 = *(uint64_t*)v37;
        v24 = *(uint64_t*)v36;
        v32 = *(uint64_t*)v34;
        v33 = *(uint64_t*)v35;
        v27 = *(uint64_t*)v38;
    } else {
        if ((int64_t)v45 >= 0xa) {
            uint32_t v348 = runtime_memequal(v44, &g_bba6ad, 0xa) /* arguments inferred */;
            v20 = *(uint64_t*)v21;
            v26 = *(uint64_t*)v54;
            v27 = *(uint64_t*)v38;
            v28 = *(uint64_t*)v39;
            v18 = *(uint64_t*)v19;
            v16 = *(uint64_t*)v17;
            v45 = *(uint64_t*)v325;
            v44 = *(uint64_t*)v326;
            v32 = *(uint64_t*)v34;
            v33 = *(uint64_t*)v35;
            v349 = v348;
            v25 = *(uint64_t*)v53;
        } else {
            v349 = 0;
        }
        if ((uint8_t)v349 != 0) {
            if (v45 < 0xa) {
                runtime_panicSliceB(0xa, v27, v45, v349, v28, v18, v16, v45, v44) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            v45 = v45 - 0xa;
            v44 = v44 + ((uint32_t)(uint64_t)((int64_t)(0 - v45) >> 63) & 0xa);
        }
        v31 = *(uint64_t*)v37;
        v24 = *(uint64_t*)v36;
        v29 = v45;
        v30 = v44;
    }
    goto L_aeebc8;
L_aef704:
    if (__x86_cond_ge(v346)) {
        uint8_t v350 = runtime_memequal(v44, &g_bbb2fa, 0xb) /* arguments inferred */;
        v20 = *(uint64_t*)v21;
        v27 = *(uint64_t*)v38;
        v28 = *(uint64_t*)v39;
        v29 = *(uint64_t*)v41;
        v18 = *(uint64_t*)v19;
        v16 = *(uint64_t*)v17;
        v45 = *(uint64_t*)v325;
        v44 = *(uint64_t*)v326;
        v32 = *(uint64_t*)v34;
        v33 = *(uint64_t*)v35;
        *(uint8_t*)(v1 - 0x505) = v350;
    } else {
        *(uint8_t*)(v1 - 0x505) = 0;
    }
    if (*(uint8_t*)(v1 - 0x505) == 0) {
        uint64_t v351 = v1 - 0x208;
        *(uint128_t*)v351 = unknown_xmm15_aeeb38;
        uint64_t v352 = v1 - 0x1f8;
        *(uint128_t*)v352 = unknown_xmm15_aeeb38;
        uint64_t v353 = runtime_convTstring(v44, v45, v20, v29, v28, v18, v16, v45, v44) /* arguments inferred */;
        *(uint64_t*)v351 = (uint64_t)&g_b2b340;
        *(uint64_t*)(v1 - 0x200) = v353;
        *(uint64_t*)v352 = (uint64_t)&g_b2b340;
        *(uint64_t*)(v1 - 0x1f0) = (uint64_t)&g_da5b50;
        fmt_Fprintf(&g_da71c0, g_16cf6b8, &g_bc923c, 0x14, v351, 2, 2) /* arguments inferred */;
        tx2_internal_console_Exit(2) /* arguments inferred */;
        v20 = *(uint64_t*)v21;
        v18 = *(uint64_t*)v19;
        v25 = *(uint64_t*)v53;
        v26 = *(uint64_t*)v54;
        v29 = *(uint64_t*)v41;
        v27 = *(uint64_t*)v38;
        v30 = *(uint64_t*)v40;
        v28 = *(uint64_t*)v39;
        v31 = *(uint64_t*)v37;
        v24 = *(uint64_t*)v36;
        v32 = *(uint64_t*)v34;
        v33 = *(uint64_t*)v35;
    } else {
        if ((int64_t)v45 >= 0xb) {
            v354 = runtime_memequal(v44, &g_bbb2fa, 0xb, v29, v28, v18, v16, v45, v44) /* arguments inferred */;
            v20 = *(uint64_t*)v21;
            v27 = *(uint64_t*)v38;
            v28 = *(uint64_t*)v39;
            v29 = *(uint64_t*)v41;
            v18 = *(uint64_t*)v19;
            v16 = *(uint64_t*)v17;
            v45 = *(uint64_t*)v325;
            v44 = *(uint64_t*)v326;
            v32 = *(uint64_t*)v34;
            v33 = *(uint64_t*)v35;
        } else {
            v354 = 0;
        }
        if (v354 != 0) {
            if (v45 < 0xb) {
                runtime_panicSliceB(0xb, v27, v45, v29, v28, v18, v16, v45, v44) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            v45 = v45 - 0xb;
            v44 = v44 + ((uint32_t)(uint64_t)((int64_t)(0 - v45) >> 63) & 0xb);
        }
        v30 = *(uint64_t*)v40;
        v31 = *(uint64_t*)v37;
        v24 = *(uint64_t*)v36;
        v25 = v45;
        v26 = v44;
    }
    goto L_aeebc8;
}
