struct s_508520_1 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint32_t field_20;
};
struct s_508520_2 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 114 calls with inferred arguments
uint64_t main_main() {
    extern uint8_t g_688102;
    extern uint32_t g_688a20;
    extern uint64_t g_6337b8, g_6337b0, g_6337c0, g_6325d8, g_6325c8, g_6333e0, g_6333e8, g_573740, g_62a070, g_62a078;
    uint8_t v211, v214, v215, v225;
    uint64_t v24, v25, v26, v27, v28, v30, v31, v32, v33, v34, v58, v62, v122, v123, v172;
    flags_t v212;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint128_t v4 = xmm15;
    uint64_t v5 = mxcsr;
    while (v1 - 0x3f8 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_509a75;
        v2 = unknown_r14_509a75;
        v3 = unknown_rbp_509a75;
        v4 = unknown_xmm15_509a75;
        v5 = unknown_mxcsr_509a75;
    }
    uint64_t v6 = v1 - 0x478;
    uint64_t v7 = v1 - 8;
    *(uint64_t*)v7 = v3;
    uint64_t v8 = v1 - 0x20;
    *(uint128_t*)v8 = v4;
    uint64_t v9 = v1 - 0x18;
    *(uint128_t*)v9 = v4;
    uint64_t v10 = v1 - 0x3e9;
    *(uint8_t*)v10 = 0;
    uint64_t v11 = tx2_internal_console_Enable(/* unknown arguments */);
    uint64_t v12 = v1 - 0x10;
    *(uint64_t*)v12 = v11;
    *(uint8_t*)v10 = 1;
    tx2_internal_console_StartDisclaimer(v11) /* arguments inferred */;
    uint64_t v13 = g_6337b8;
    if (v13 < 1) {
        runtime_panicSliceB(1) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v14 = ((uint32_t)(uint64_t)((int64_t)(0 - (g_6337c0 - 1)) >> 63) & 0x10) + g_6337b0;
    uint64_t v15 = v1 - 0x2c8;
    *(uint64_t*)v15 = v14;
    uint64_t v16 = v13 - 1;
    uint64_t v17 = v1 - 0x3b0;
    *(uint64_t*)v17 = v16;
    uint64_t v18 = 0;
    uint64_t v19 = 0;
    uint64_t v20 = 0;
    uint64_t v21 = 0;
    uint64_t v22 = 0;
    uint64_t v23 = 0;
    while (true) {
        v24 = v1 - 0x3d0;
        *(uint64_t*)v24 = v21;
        v25 = v1 - 0x2e8;
        *(uint64_t*)v25 = v22;
        v26 = v1 - 0x3d8;
        *(uint64_t*)v26 = v19;
        v27 = v1 - 0x2f8;
        *(uint64_t*)v27 = v20;
        v28 = v1 - 0x3ea;
        *(uint8_t*)v28 = v23;
        if ((int64_t)v18 >= (int64_t)v16) break;
        if (v18 >= v16) {
            runtime_panicIndex(v18, v19, v16, v21, v20, v22, v23) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v29 = (v18 << 4) + v14;
        v30 = *(uint64_t*)v29;
        v31 = *(uint64_t*)(v29 + 8);
        if (v31 == 2 && *(uint16_t*)v30 == 0x682d) {
            v32 = v1 - 0x278;
            *(uint128_t*)v32 = unknown_xmm15_508578;
            *(uint64_t*)v32 = (uint64_t)&g_5199c0;
            *(uint64_t*)(v1 - 0x270) = (uint64_t)&g_573968;
            v33 = fmt_Fprint(&g_574158, g_6325d8, v32, 1, 1, v22, v23, v18, v30) /* arguments inferred */;
            *(uint8_t*)v10 = 0;
            return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v12))(v33) /* arguments inferred */;
        }
        if (v31 == 6 && *(uint32_t*)v30 == 0x65682d2d && *(uint16_t*)(v30 + 4) == 0x706c) {
            v32 = v1 - 0x278;
            *(uint128_t*)v32 = unknown_xmm15_508578;
            *(uint64_t*)v32 = (uint64_t)&g_5199c0;
            *(uint64_t*)(v1 - 0x270) = (uint64_t)&g_573968;
            v33 = fmt_Fprint(&g_574158, g_6325d8, v32, 1, 1, v22, v23, v18, v30) /* arguments inferred */;
            *(uint8_t*)v10 = 0;
            return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v12))(v33) /* arguments inferred */;
        }
        if (v31 != 7) {
        L_508685:
            if (v31 != 0xa) goto L_5086d5;
            if (*(uint64_t*)v30 != 0x7473696765722d2d) goto L_5086d5;
            if (*(uint16_t*)(v30 + 8) != 0x7972) goto L_5086d5;
            v34 = v18 + 1;
            if ((int64_t)v34 >= (int64_t)v16) {
                v34 = v18;
            } else {
                if (v34 >= v16) {
                    runtime_panicIndex(v34, v19, v16, v21, v20, v22, v23, v18, v30) /* arguments inferred */;
                    __no_fallthrough(); /* inferred after call */
                }
                uint64_t v35 = v14 + (v34 << 4);
                v20 = *(uint64_t*)v35;
                v19 = *(uint64_t*)(v35 + 8);
            }
        } else if (*(uint32_t*)v30 != 0x75712d2d) {
            goto L_508685;
        } else if (*(uint16_t*)(v30 + 4) != 0x6569) {
            goto L_508685;
        } else if (*(uint8_t*)(v30 + 6) != 0x74) {
            goto L_508685;
        } else {
            v23 = 1;
            v34 = v18;
        }
    L_5085cf:
        v18 = v34 + 1;
    }
    uint64_t v37;
    uint64_t v36 = tx2_internal_config_ValidateExternalIP(&g_53e12e, 0xa, v20, v19, v20, v22, v23, &rbx=v37) /* arguments inferred */;
    bool v38 = v36 == 0;
    if (!v38) {
        uint64_t v39 = v1 - 0x210;
        *(uint128_t*)v39 = unknown_xmm15_508ae1;
        uint64_t v40 = v1 - 0x200;
        *(uint128_t*)v40 = unknown_xmm15_508ae1;
        *(uint64_t*)v39 = (uint64_t)&g_5199c0;
        *(uint64_t*)(v1 - 0x208) = (uint64_t)&g_573978;
        if (!v38) v36 = *(uint64_t*)(v36 + 8);
        *(uint64_t*)v40 = v36;
        *(uint64_t*)(v1 - 0x1f8) = v37;
        uint64_t v42;
        uint64_t v41;
        uint64_t v44;
        uint64_t v43;
        uint64_t v45;
        fmt_Fprintln(&g_574158, g_6325c8, v39, 2, 2, (uint64_t)&g_573978, &rbx=v42, &rcx=v41, &rdi=v44, &rsi=v43, &r8=v45) /* arguments inferred */;
        v36 = tx2_internal_console_Exit(2, /*?*/ v42, /*?*/ v41, /*?*/ v44, /*?*/ v43, /*?*/ v45) /* arguments inferred */;
    }
    uint64_t v48;
    uint64_t v47;
    uint64_t v46 = tx2_internal_config_LoadPorts(v36, &rbx=v48, &rcx=v47) /* arguments inferred */;
    bool v49 = v48 == 0;
    if (!v49) {
        uint64_t v50 = v1 - 0x268;
        *(uint128_t*)v50 = unknown_xmm15_508b60;
        if (!v49) v48 = *(uint64_t*)(v48 + 8);
        *(uint64_t*)v50 = v48;
        *(uint64_t*)(v1 - 0x260) = v47;
        uint64_t v52;
        uint64_t v51;
        uint64_t v54;
        uint64_t v53;
        uint64_t v55;
        uint64_t v56;
        fmt_Fprintf(&g_574158, g_6325c8, &g_5472a9, 0x1f, v50, 1, 1, &rbx=v52, &rcx=v51, &rdi=v54, &rsi=v53, &r8=v55, &r9=v56) /* arguments inferred */;
        v46 = tx2_internal_console_Exit(1, /*?*/ v52, /*?*/ v51, /*?*/ v54, /*?*/ v53, /*?*/ v55, /*?*/ v56) /* arguments inferred */;
    }
    uint64_t v57 = *(uint64_t*)v26;
    if (v57 == 0) {
        v58 = tx2_internal_config_RegistryAddr(v46, &rbx=v57) /* arguments inferred */;
    } else {
        v58 = *(uint64_t*)v27;
    }
    *(uint64_t*)v27 = v58;
    *(uint64_t*)v26 = v57;
    uint64_t v59 = *(uint64_t*)v24;
    if (v59 == 0) {
        uint64_t v61;
        uint64_t v60 = os_Getenv(&g_53ecc2, 0xc, &rbx=v61) /* arguments inferred */;
        v62 = strings_TrimSpace(v60, /*?*/ v61, &rbx=v59) /* arguments inferred */;
    } else {
        v62 = *(uint64_t*)v25;
    }
    uint64_t v63 = v1 - 0x1f0;
    *(uint128_t*)v63 = unknown_xmm15_508b60;
    uint64_t v64 = v1 - 0x1e0;
    *(uint128_t*)v64 = unknown_xmm15_508b60;
    uint64_t v65 = v1 - 0x1d0;
    *(uint128_t*)v65 = unknown_xmm15_508b60;
    uint64_t v66 = g_6333e8;
    *(uint64_t*)v63 = g_6333e0;
    *(uint64_t*)(v1 - 0x1e8) = v66;
    *(uint64_t*)v64 = (uint64_t)&g_53ca72;
    *(uint64_t*)(v1 - 0x1d8) = 3;
    bool v67 = v59 == 0;
    uint64_t v68 = v67 ? 4 : v59;
    *(uint64_t*)v24 = v68;
    uint64_t v69 = v67 ? (uint64_t)&g_53ce63 : v62;
    *(uint64_t*)v25 = v69;
    uint64_t v71;
    uint64_t v70 = runtime_concatstring2(0, v69, v68, &g_53cc23, 4, (uint64_t)&g_53ce63, v66, &rbx=v71) /* arguments inferred */;
    *(uint64_t*)v65 = v70;
    *(uint64_t*)(v1 - 0x1c8) = v71;
    uint64_t v72 = path_filepath_Join(v63, 3, 3) /* arguments inferred */;
    uint64_t v73 = tx2_internal_logg_New(v72) /* arguments inferred */;
    uint64_t v74 = v1 - 0x2d8;
    *(uint64_t*)v74 = v73;
    uint64_t v75 = v1 - 0x288;
    *(uint128_t*)v75 = unknown_xmm15_508cf0;
    *(uint64_t*)v75 = (uint64_t)main_main_func6 /* 0x50b0c0 */;
    *(uint64_t*)(v1 - 0x280) = v73;
    *(uint64_t*)v9 = v75;
    *(uint8_t*)v10 = 3;
    if (g_688102 != 0) {
        uint64_t v76 = tx2_internal_config_PortsPath(v73) /* arguments inferred */;
        uint64_t v78;
        uint64_t v79;
        uint64_t v77 = runtime_concatstring2(v1 - 0x390, &g_54149a, 0x11, v76, &rbx=v78, &rdi=v79) /* arguments inferred */;
        v73 = tx2_internal_logg___Logger__Info(*(uint64_t*)v74, v77, /*?*/ v78, /*?*/ v79) /* arguments inferred */;
    }
    uint64_t v82;
    uint8_t v81;
    uint64_t v84;
    uint64_t v83;
    uint64_t v85;
    uint8_t v86;
    uint64_t v87;
    uint64_t v88;
    uint64_t v80 = tx2_internal_config_Team(v73, &rbx=v82, &rcx=v81, &rdi=v84, &rsi=v83, &r8=v85, &r9=v86, &r10=v87, &r11=v88) /* arguments inferred */;
    uint128_t v89 = __result_xmm0();
    uint128_t v90 = __result_xmm1();
    uint128_t v91 = __result_xmm2();
    *(uint8_t*)(v1 - 0x80) = v80;
    *(uint64_t*)(v1 - 0x78) = v82;
    *(uint64_t*)(v1 - 0x70) = v89;
    *(uint8_t*)(v1 - 0x68) = v81;
    *(uint64_t*)(v1 - 0x60) = v90;
    *(uint64_t*)(v1 - 0x58) = v84;
    *(uint64_t*)(v1 - 0x50) = v91;
    *(uint64_t*)(v1 - 0x48) = v83;
    *(uint64_t*)(v1 - 0x40) = v85;
    *(uint8_t*)(v1 - 0x38) = v86;
    *(uint64_t*)(v1 - 0x30) = v87;
    *(uint64_t*)(v1 - 0x28) = v88;
    uint64_t v92 = v1 - 0xe0;
    uint64_t v93 = v1 - 0x488;
    *(uint64_t*)v93 = v7;
    sub_46248c(v80) /* arguments inferred */;
    uint64_t v94 = *(uint64_t*)v93;
    uint64_t v95 = v1 - 0xd8;
    uint64_t v96 = v1 - 0x3c8;
    *(uint64_t*)v96 = (int64_t)*(uint64_t*)v95 <= 0 ? 5 : *(uint64_t*)v95;
    uint128_t v97 = (uint128_t)*(uint64_t*)(v1 - 0xd0);
    flags_t v98 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm1=0, src=(uint64_t)v97);
    if (!__x86_cond_be(v98)) v97 = (uint128_t)g_573740;
    uint64_t v99 = v1 - 0x3b8;
    *(uint64_t*)v99 = v97;
    struct s_508520_1 *v100 = (struct s_508520_1 *)runtime_newobject(&g_535580) /* arguments inferred */;
    uint64_t v101 = v1 - 0x308;
    *(uint64_t*)v101 = (uint64_t)v100;
    v100->field_8 = *(uint64_t*)v96;
    v100->field_10 = *(uint64_t*)v99;
    v100->field_18 = 0xe;
    v100->field_20 = 1;
    uint64_t v102 = runtime_makemap_small(v100) /* arguments inferred */;
    if (g_688a20 != 0) {
        runtime_gcWriteBarrier(v102) /* arguments inferred */;
    } else {
        *(uint64_t*)(*(uint64_t*)v101 + 0x28) = v102;
    }
    uint64_t v103 = runtime_makemap_small(v102) /* arguments inferred */;
    if (g_688a20 != 0) {
        runtime_gcWriteBarrier(v103) /* arguments inferred */;
    } else {
        *(uint64_t*)(*(uint64_t*)v101 + 0x30) = v103;
    }
    uint64_t v104 = runtime_makemap_small(v103) /* arguments inferred */;
    if (g_688a20 != 0) {
        runtime_gcWriteBarrier(v104) /* arguments inferred */;
    } else {
        *(uint64_t*)(*(uint64_t*)v101 + 0x38) = v104;
    }
    uint64_t v105 = runtime_makemap_small(v104) /* arguments inferred */;
    if (g_688a20 != 0) {
        runtime_gcWriteBarrier(v105) /* arguments inferred */;
    } else {
        *(uint64_t*)(*(uint64_t*)v101 + 0x40) = v105;
    }
    uint64_t v106 = runtime_makemap_small(v105) /* arguments inferred */;
    if (g_688a20 != 0) {
        runtime_gcWriteBarrier(v106) /* arguments inferred */;
    } else {
        *(uint64_t*)(*(uint64_t*)v101 + 0x48) = v106;
    }
    uint64_t v109;
    uint64_t v108;
    uint64_t v107 = time_Now(v106, &rbx=v109, &rcx=v108) /* arguments inferred */;
    uint64_t v110 = v1 - 0x248;
    *(uint64_t*)v110 = v107;
    *(uint64_t*)(v1 - 0x240) = v109;
    *(uint64_t*)(v1 - 0x238) = v108;
    if (!!((*(uint64_t*)v110 >> 63) & 1)) v109 = ((*(uint64_t*)v110 << 1) >> 0x1f) + 0xdd7b17f80;
    uint64_t v111 = v1 - 0x3e0;
    *(uint64_t*)v111 = v109;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v74, &g_54c9d6, 0x8a) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v74, &g_54ba74, 0x47) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v74, &g_54b68f, 0x3f) /* arguments inferred */;
    uint64_t v112 = runtime_concatstring2(v1 - 0x330, &g_5427c6, 0x14, *(uint64_t*)v27, *(uint64_t*)v26) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v74, v112) /* arguments inferred */;
    uint64_t v113 = runtime_concatstring2(v1 - 0x350, &g_541d3c, 0x13, *(uint64_t*)v25, *(uint64_t*)v24) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v74, v113) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v74, &g_54c105, 0x54) /* arguments inferred */;
    uint64_t v114 = runtime_concatstring2(v1 - 0x370, &g_541d29, 0x13, g_6333e0, g_6333e8) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v74, v114) /* arguments inferred */;
    uint64_t v115 = tx2_internal_logg___Logger__Info(*(uint64_t*)v74, &g_54c9d6, 0x8a) /* arguments inferred */;
    uint64_t v116 = v1 - 0x3a0;
    *(uint64_t*)v116 = *(uint8_t*)v92;
    *(uint64_t*)v93 = v94;
    sub_46248c(v115) /* arguments inferred */;
    uint64_t v117 = *(uint64_t*)v93;
    uint64_t v118 = v1 - 0x130;
    flags_t v119 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm1=0, src=(uint64_t)*(uint64_t*)v118);
    if (__x86_cond_b(v119)) {
        uint64_t v120 = v1 - 0x268;
        *(uint128_t*)v120 = unknown_xmm15_50912a;
        uint64_t v121 = runtime_convT64(*(uint64_t*)v118) /* arguments inferred */;
        *(uint64_t*)v120 = (uint64_t)&g_518cc0;
        *(uint64_t*)(v1 - 0x260) = v121;
        v122 = fmt_Sprintf(&g_5414ab, 0x11, v120, 1, 1, &rbx=v123) /* arguments inferred */;
    } else {
        v122 = 0x54c00e;
        v123 = 0x51;
    }
    uint64_t v124 = v1 - 0x3e8;
    *(uint64_t*)v124 = v123;
    uint64_t v125 = v1 - 0x310;
    *(uint64_t*)v125 = v122;
    uint64_t v126 = *(uint8_t*)(v1 - 0x98);
    uint64_t v127 = *(uint64_t*)(v1 - 0x90);
    uint64_t v128 = *(uint64_t*)(v1 - 0x88);
    uint64_t v130;
    uint64_t v129 = main_expShareLine(*(uint8_t*)v92, *(uint64_t*)v95, *(uint8_t*)(v1 - 0xc8), *(uint64_t*)(v1 - 0xb8), *(uint64_t*)(v1 - 0xa8), *(uint64_t*)(v1 - 0xa0), v126, v127, v128, &rbx=v130) /* arguments inferred */;
    uint64_t v131 = v1 - 0x2a8;
    *(uint64_t*)v131 = v129;
    uint64_t v132 = v1 - 0x398;
    *(uint64_t*)v132 = v130;
    uint64_t v133 = v1 - 0x1c0;
    *(uint128_t*)v133 = unknown_xmm15_509220;
    uint64_t v134 = v1 - 0x1b0;
    *(uint128_t*)v134 = unknown_xmm15_509220;
    uint64_t v135 = v1 - 0x1a0;
    *(uint128_t*)v135 = unknown_xmm15_509220;
    uint64_t v136 = v1 - 0x190;
    *(uint128_t*)v136 = unknown_xmm15_509220;
    uint64_t v137 = runtime_convTstring((uint64_t)(*(uint64_t*)v116 != 0 ? 0x53cbdd : 0x53cbda), 3) /* arguments inferred */;
    *(uint64_t*)v133 = 0x5199c0;
    *(uint64_t*)(v1 - 0x1b8) = v137;
    uint64_t v138 = runtime_convT64(*(uint64_t*)v95) /* arguments inferred */;
    *(uint64_t*)v134 = 0x519300;
    *(uint64_t*)(v1 - 0x1a8) = v138;
    uint64_t v139 = runtime_convTstring(*(uint64_t*)v125, *(uint64_t*)v124) /* arguments inferred */;
    *(uint64_t*)v135 = 0x5199c0;
    *(uint64_t*)(v1 - 0x198) = v139;
    uint64_t v140 = runtime_convTstring(*(uint64_t*)v131, *(uint64_t*)v132) /* arguments inferred */;
    *(uint64_t*)v136 = 0x5199c0;
    *(uint64_t*)(v1 - 0x188) = v140;
    uint64_t v141 = fmt_Sprintf(0x54bfbe, 0x50, v133, 4, 4) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v74, v141) /* arguments inferred */;
    uint64_t v142 = runtime_newobject(0x52ec60) /* arguments inferred */;
    uint64_t v143 = v1 - 0x2a0;
    *(uint64_t*)v143 = v142;
    uint64_t v144 = runtime_newobject(0x524040) /* arguments inferred */;
    uint64_t v145 = v1 - 0x290;
    *(uint64_t*)v145 = v144;
    *(uint128_t*)v144 = unknown_xmm15_50936b;
    uint64_t v146 = runtime_makechan(0x518a80, 0) /* arguments inferred */;
    uint64_t v147 = v1 - 0x2f0;
    *(uint64_t*)v147 = v146;
    uint64_t v148 = runtime_newobject(0x527980) /* arguments inferred */;
    uint64_t v149 = v1 - 0x298;
    *(uint64_t*)v149 = v148;
    uint64_t *v150 = (uint64_t *)runtime_newobject(0x52da60) /* arguments inferred */;
    uint64_t v151 = v1 - 0x2b0;
    *(uint64_t*)v151 = (uint64_t)v150;
    *v150 = 0x50afa0;
    if (g_688a20 != 0) {
        uint64_t v152 = runtime_gcWriteBarrierCX(v150) /* arguments inferred */;
        uint64_t v153 = runtime_gcWriteBarrierCX(v152) /* arguments inferred */;
        runtime_gcWriteBarrierDX(v153) /* arguments inferred */;
    } else {
        v150[1] = *(uint64_t*)v149;
        v150[2] = *(uint64_t*)v74;
        v150[3] = *(uint64_t*)v147;
    }
    uint64_t v154 = v1 - 0x180;
    *(uint128_t*)v154 = unknown_xmm15_5093ad;
    uint64_t v155 = v1 - 0x170;
    *(uint128_t*)v155 = unknown_xmm15_5093ad;
    uint64_t v156 = v1 - 0x160;
    *(uint128_t*)v156 = unknown_xmm15_5093ad;
    uint64_t v157 = v1 - 0x150;
    *(uint128_t*)v157 = unknown_xmm15_5093ad;
    *(uint8_t*)v154 = 7;
    *(uint64_t*)(v1 - 0x178) = *(uint64_t*)v25;
    *(uint64_t*)v155 = *(uint64_t*)v24;
    uint64_t *v158 = (uint64_t *)runtime_newobject(0x532be0) /* arguments inferred */;
    *v158 = 0x509f20;
    if (g_688a20 != 0) {
        uint64_t v159 = runtime_gcWriteBarrierDX(v158) /* arguments inferred */;
        uint64_t v160 = runtime_gcWriteBarrierR8(v159) /* arguments inferred */;
        v158 = (uint64_t *)runtime_gcWriteBarrierR9(v160) /* arguments inferred */;
    } else {
        v158[1] = *(uint64_t*)v143;
        v158[2] = *(uint64_t*)v145;
        v158[3] = *(uint64_t*)v101;
    }
    *(uint32_t*)(v158 + 4 /* 0x20 bytes */) = *(uint64_t*)v111 - 0x7791f700;
    if (g_688a20 != 0) {
        v158 = (uint64_t *)runtime_gcWriteBarrierR9(v158) /* arguments inferred */;
    } else {
        v158[5] = *(uint64_t*)v74;
    }
    *(uint64_t*)(v1 - 0x2b8) = (uint64_t)v158;
    uint64_t *v161 = v158 + 6 /* 0x30 bytes */;
    if (g_688a20 != 0) {
        uint64_t v162 = runtime_typedmemmove(0x535400, v161, v92, v161) /* arguments inferred */;
        runtime_gcWriteBarrierSI(v162) /* arguments inferred */;
    } else {
        *(uint64_t*)v93 = v117;
        uint64_t v163 = sub_46248c(v158) /* arguments inferred */;
        *(uint64_t*)(v163 + 0x90) = *(uint64_t*)v151;
    }
    uint64_t *v164 = (uint64_t *)runtime_newobject(0x524840) /* arguments inferred */;
    *v164 = 0x509de0;
    if (g_688a20 != 0) {
        runtime_gcWriteBarrierBX(v164, *(uint64_t*)v74, 0x509de0, v164 + 1 /* 8 bytes */) /* arguments inferred */;
    } else {
        v164[1] = *(uint64_t*)v74;
    }
    *(uint128_t*)v6 = *(uint128_t*)v154;
    *(uint128_t*)(v1 - 0x468) = *(uint128_t*)v155;
    *(uint128_t*)(v1 - 0x458) = *(uint128_t*)v156;
    *(uint128_t*)(v1 - 0x448) = *(uint128_t*)v157;
    uint64_t v167;
    uint64_t v166;
    uint64_t v165 = tx2_internal_cluster_DialRetry(0x574528, &rbx=v167, &rcx=v166) /* arguments inferred */;
    uint64_t v168 = v1 - 0x2e0;
    *(uint64_t*)v168 = v165;
    if (v167 != 0) {
        uint64_t v169 = v1 - 0x2d0;
        *(uint64_t*)v169 = v166;
        uint64_t v170 = v1 - 0x3c0;
        *(uint64_t*)v170 = v167;
        tx2_internal_logg___Logger__Error(*(uint64_t*)v74, 0x543aea, 0x15) /* arguments inferred */;
        uint64_t v171 = v1 - 0x268;
        *(uint128_t*)v171 = unknown_xmm15_509689;
        v172 = *(uint64_t*)v170;
        if (v172 != 0) v172 = *(uint64_t*)(v172 + 8);
        *(uint64_t*)v171 = v172;
        *(uint64_t*)(v1 - 0x260) = *(uint64_t*)v169;
        uint64_t v174;
        uint64_t v173;
        uint64_t v176;
        uint64_t v175;
        uint64_t v177;
        uint64_t v178;
        fmt_Fprintf(0x574158, g_6325c8, 0x547f7b, 0x22, v171, 1, 1, &rbx=v174, &rcx=v173, &rdi=v176, &rsi=v175, &r8=v177, &r9=v178) /* arguments inferred */;
        tx2_internal_console_Exit(1, /*?*/ v174, /*?*/ v173, /*?*/ v176, /*?*/ v175, /*?*/ v177, /*?*/ v178) /* arguments inferred */;
        v165 = *(uint64_t*)v168;
    }
    sync_atomic___Value__Store(*(uint64_t*)v145, 0x532e20, v165) /* arguments inferred */;
    uint64_t v179 = v1 - 0x258;
    *(uint128_t*)v179 = unknown_xmm15_509720;
    *(uint64_t*)v179 = 0x509d80;
    *(uint64_t*)(v1 - 0x250) = *(uint64_t*)v168;
    *(uint64_t*)v8 = v179;
    *(uint8_t*)v10 = 7;
    uint64_t v180 = tx2_internal_cluster___Node__ID(*(uint64_t*)v168) /* arguments inferred */;
    uint64_t v181 = v1 - 0x268;
    *(uint128_t*)v181 = unknown_xmm15_509765;
    uint64_t v182 = runtime_convT32(v180) /* arguments inferred */;
    *(uint64_t*)v181 = 0x519ac0;
    *(uint64_t*)(v1 - 0x260) = v182;
    uint64_t v183 = fmt_Sprintf(0x54bda1, 0x4b, v181, 1, 1) /* arguments inferred */;
    uint64_t v184;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v74, v183, &rbx=v184) /* arguments inferred */;
    uint64_t *v185 = (uint64_t *)runtime_newobject(0x52d9a0, /*?*/ v184) /* arguments inferred */;
    *v185 = 0x509ae0;
    if (g_688a20 != 0) {
        uint64_t v186 = runtime_gcWriteBarrierCX(v185) /* arguments inferred */;
        uint64_t v187 = runtime_gcWriteBarrierDX(v186) /* arguments inferred */;
        v185 = (uint64_t *)runtime_gcWriteBarrierBX(v187, *(uint64_t*)v143) /* arguments inferred */;
    } else {
        v185[1] = *(uint64_t*)v147;
        v185[2] = *(uint64_t*)v74;
        v185[3] = *(uint64_t*)v143;
    }
    runtime_newproc(v185) /* arguments inferred */;
    uint64_t v188 = runtime_makechan(0x518a40, 1) /* arguments inferred */;
    uint64_t v189 = v1 - 0x300;
    *(uint64_t*)v189 = v188;
    uint64_t v190 = v1 - 0x230;
    *(uint128_t*)v190 = unknown_xmm15_509851;
    uint64_t v191 = v1 - 0x220;
    *(uint128_t*)v191 = unknown_xmm15_509851;
    uint64_t v192 = g_62a078;
    *(uint64_t*)v190 = g_62a070;
    *(uint64_t*)(v1 - 0x228) = v192;
    *(uint64_t*)v191 = 0x574550;
    *(uint64_t*)(v1 - 0x218) = 0x573820;
    uint64_t v194;
    uint64_t v193;
    uint64_t v195;
    os_signal_Notify(v188, v190, 2, 2, &rbx=v194, &rcx=v193, &rdi=v195) /* arguments inferred */;
    uint64_t *v196 = (uint64_t *)runtime_newobject(0x529080, /*?*/ v194, /*?*/ v193, /*?*/ v195) /* arguments inferred */;
    *v196 = 0x509a80;
    if (g_688a20 != 0) {
        uint64_t v197 = runtime_gcWriteBarrierCX(v196) /* arguments inferred */;
        v196 = (uint64_t *)runtime_gcWriteBarrierCX(v197) /* arguments inferred */;
    } else {
        v196[1] = *(uint64_t*)v189;
        v196[2] = *(uint64_t*)v151;
    }
    runtime_newproc(v196) /* arguments inferred */;
    runtime_chanrecv1(*(uint64_t*)v147, 0) /* arguments inferred */;
    struct s_508520_2 *v198 = (struct s_508520_2 *)*(uint64_t*)v143;
    uint64_t v199 = v198->field_0;
    *(uint64_t*)v116 = v198->field_8;
    uint64_t v200 = v1 - 0x210;
    *(uint128_t*)v200 = unknown_xmm15_509934;
    uint64_t v201 = v1 - 0x200;
    *(uint128_t*)v201 = unknown_xmm15_509934;
    uint64_t v202 = runtime_convT64(v199) /* arguments inferred */;
    *(uint64_t*)v200 = 0x5193c0;
    *(uint64_t*)(v1 - 0x208) = v202;
    uint64_t v203 = runtime_convT64(*(uint64_t*)v116) /* arguments inferred */;
    *(uint64_t*)v201 = 0x5193c0;
    *(uint64_t*)(v1 - 0x1f8) = v203;
    uint64_t v204 = fmt_Sprintf(0x54b74d, 0x40, v200, 2, 2) /* arguments inferred */;
    uint64_t v205 = tx2_internal_logg___Logger__Info(*(uint64_t*)v74, v204) /* arguments inferred */;
    *(uint8_t*)v10 = 3;
    uint64_t v206 = ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v8))(v205) /* arguments inferred */;
    *(uint8_t*)v10 = 1;
    ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v9))(v206) /* arguments inferred */;
    *(uint8_t*)v10 = 0;
    uint64_t v207 = *(uint64_t*)(*(uint64_t*)v12);
    return ((uint64_t (*)())v207)(v207) /* arguments inferred */;
L_5086d5:
    uint64_t v208 = v1 - 0x398;
    *(uint64_t*)v208 = v18;
    uint64_t v209 = v1 - 0x3a8;
    *(uint64_t*)v209 = v31;
    uint64_t v210 = v1 - 0x2c0;
    *(uint64_t*)v210 = v30;
    if ((int64_t)v31 >= 0xb) {
        v211 = runtime_memequal(v30, &g_53e4d9, 0xb, v21, v20, v22, v23, v18, v30) /* arguments inferred */;
        v16 = *(uint64_t*)v17;
        v14 = *(uint64_t*)v15;
        v19 = *(uint64_t*)v26;
        v20 = *(uint64_t*)v27;
        v21 = *(uint64_t*)v24;
        v22 = *(uint64_t*)v25;
        v23 = *(uint8_t*)v28;
        v18 = *(uint64_t*)v208;
        v30 = *(uint64_t*)v210;
        v31 = *(uint64_t*)v209;
    } else {
        v211 = 0;
    }
    if (v211 == 0) {
        if (v31 != 6) {
            v212 = __flags_x86_subtract_subtract64(v31, 7);
            goto L_508864;
        }
        if (*(uint32_t*)v30 != 0x616e2d2d) {
            v212 = __flags_x86_subtract_subtract64(v31, 7);
            goto L_508864;
        }
        if (*(uint16_t*)(v30 + 4) != 0x656d) {
            v212 = __flags_x86_subtract_subtract64(v31, 7);
            goto L_508864;
        }
        v34 = v18 + 1;
        if ((int64_t)v34 >= (int64_t)v16) {
            v34 = v18;
        } else {
            if (v34 >= v16) {
                runtime_panicIndex(v34, v19, v16, v21, v20, v22, v23, v18, v30) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint64_t v213 = v14 + (v34 << 4);
            v22 = *(uint64_t*)v213;
            v21 = *(uint64_t*)(v213 + 8);
        }
    } else {
        if ((int64_t)v31 >= 0xb) {
            v214 = runtime_memequal(v30, &g_53e4d9, 0xb, v21, v20, v22, v23, v18, v30) /* arguments inferred */;
            v16 = *(uint64_t*)v17;
            v14 = *(uint64_t*)v15;
            v21 = *(uint64_t*)v24;
            v22 = *(uint64_t*)v25;
            v23 = *(uint8_t*)v28;
            v18 = *(uint64_t*)v208;
            v30 = *(uint64_t*)v210;
            v31 = *(uint64_t*)v209;
        } else {
            v214 = 0;
        }
        if (v214 != 0) {
            if (v31 < 0xb) {
                runtime_panicSliceB(0xb) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            v31 = v31 - 0xb;
            v30 = v30 + ((uint32_t)(uint64_t)((int64_t)(0 - v31) >> 63) & 0xb);
        }
        v19 = v31;
        v20 = v30;
        v34 = v18;
    }
    goto L_5085cf;
L_508864:
    if (__x86_cond_ge(v212)) {
        v215 = runtime_memequal(v30, &g_53d6b2, 7, v21, v20, v22, v23, v18, v30) /* arguments inferred */;
        v16 = *(uint64_t*)v17;
        v14 = *(uint64_t*)v15;
        v19 = *(uint64_t*)v26;
        v20 = *(uint64_t*)v27;
        v21 = *(uint64_t*)v24;
        v22 = *(uint64_t*)v25;
        v23 = *(uint8_t*)v28;
        v18 = *(uint64_t*)v208;
        v30 = *(uint64_t*)v210;
        v31 = *(uint64_t*)v209;
    } else {
        v215 = 0;
    }
    if (v215 == 0) {
        uint64_t v216 = v1 - 0x210;
        *(uint128_t*)v216 = unknown_xmm15_508578;
        uint64_t v217 = v1 - 0x200;
        *(uint128_t*)v217 = unknown_xmm15_508578;
        uint64_t v218 = runtime_convTstring(v30, v31, v16, v21, v20, v22, v23, v18, v30) /* arguments inferred */;
        *(uint64_t*)v216 = (uint64_t)&g_5199c0;
        *(uint64_t*)(v1 - 0x208) = v218;
        *(uint64_t*)v217 = (uint64_t)&g_5199c0;
        *(uint64_t*)(v1 - 0x1f8) = (uint64_t)&g_573968;
        uint64_t v220;
        uint64_t v219;
        uint64_t v222;
        uint64_t v221;
        uint64_t v223;
        uint64_t v224;
        fmt_Fprintf(&g_574158, g_6325c8, &g_5430d6, 0x14, v216, 2, 2, &rbx=v220, &rcx=v219, &rdi=v222, &rsi=v221, &r8=v223, &r9=v224) /* arguments inferred */;
        tx2_internal_console_Exit(2, /*?*/ v220, /*?*/ v219, /*?*/ v222, /*?*/ v221, /*?*/ v223, /*?*/ v224) /* arguments inferred */;
        v16 = *(uint64_t*)v17;
        v14 = *(uint64_t*)v15;
        v34 = *(uint64_t*)v208;
        v19 = *(uint64_t*)v26;
        v20 = *(uint64_t*)v27;
        v21 = *(uint64_t*)v24;
        v22 = *(uint64_t*)v25;
        v23 = *(uint8_t*)v28;
    } else {
        if ((int64_t)v31 >= 7) {
            v225 = runtime_memequal(v30, &g_53d6b2, 7, v21, v20, v22, v23, v18, v30) /* arguments inferred */;
            v16 = *(uint64_t*)v17;
            v14 = *(uint64_t*)v15;
            v19 = *(uint64_t*)v26;
            v20 = *(uint64_t*)v27;
            v23 = *(uint8_t*)v28;
            v18 = *(uint64_t*)v208;
            v30 = *(uint64_t*)v210;
            v31 = *(uint64_t*)v209;
        } else {
            v225 = 0;
        }
        if (v225 != 0) {
            if (v31 < 7) {
                runtime_panicSliceB(7, v19, v31) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            v31 = v31 - 7;
            v30 = v30 + ((uint32_t)(uint64_t)((int64_t)(0 - v31) >> 63) & 7);
        }
        v21 = v31;
        v22 = v30;
        v34 = v18;
    }
    goto L_5085cf;
}
