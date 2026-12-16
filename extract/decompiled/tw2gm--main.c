struct s_8c82a0_1 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 86 calls with inferred arguments
uint64_t main_main() {
    extern uint32_t g_e0ff30;
    extern uint64_t g_da9460, g_da9468, g_e0f958, g_db8888, g_db8880, g_db8890, g_db6920, g_db6910, g_db8210, g_db8218, g_da92d0, g_da92d8;
    bool v33;
    uint8_t v150, v167, v169, v184;
    uint64_t v4, v21, v22, v25, v26, v27, v31, v32, v110, v111, v180, v181, v185, v186;
    flags_t v109, v151;
    uint64_t *v82;
    uint64_t *v166;
    uint64_t *v194;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    while (true) {
        v4 = v1 - 0x210;
        if (v4 > *(uint64_t*)(v2 + 0x10)) break;
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_8c9400;
        v2 = unknown_r14_8c9400;
        v3 = unknown_rbp_8c9400;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = v1 - 0x10;
    *(uint64_t*)v5 = 0;
    uint64_t v6 = v1 - 0x251;
    *(uint8_t*)v6 = 0;
    uint64_t v7 = tx2_internal_console_Enable(/* unknown arguments */);
    *(uint64_t*)v5 = v7;
    *(uint8_t*)v6 = 1;
    tx2_internal_console_StartDisclaimer(v7) /* arguments inferred */;
    uint64_t v8 = g_da9460;
    uint64_t v9 = g_da9468;
    uint64_t v10 = g_e0f958;
    uint64_t v11 = g_db8888;
    uint64_t v12 = g_db8880;
    uint64_t v13 = g_db8890;
    if (v11 < 1) {
        runtime_panicSliceB(1, v11, v11, v13, v12) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v14 = v1 - 0x238;
    *(uint64_t*)v14 = 0;
    uint64_t v15 = v13 - 1;
    *(uint64_t*)v4 = v15;
    uint64_t v16 = ((uint32_t)(uint64_t)((int64_t)(0 - v15) >> 63) & 0x10) + v12;
    uint64_t v17 = v1 - 0x1a8;
    *(uint64_t*)v17 = v16;
    uint64_t v18 = v11 - 1;
    uint64_t v19 = v1 - 0x218;
    *(uint64_t*)v19 = v18;
    uint64_t v20 = 0;
    while (true) {
        v21 = v1 - 0x240;
        *(uint64_t*)v21 = v10;
        v22 = v1 - 0x252;
        *(uint8_t*)v22 = v20;
        uint64_t v23 = *(uint64_t*)v14;
        if ((int64_t)v23 >= (int64_t)v18) break;
        if (v23 >= v18) {
            runtime_panicIndex(v23, v20, v18) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v24 = v16 + (v23 << 4);
        v25 = *(uint64_t*)v24;
        v26 = *(uint64_t*)(v24 + 8);
        v27 = v1 - 0x48;
        *(uint128_t*)v27 = unknown_xmm15_8c82f2;
        uint64_t v28 = v1 - 0x40;
        *(uint128_t*)v28 = unknown_xmm15_8c82f2;
        uint64_t v29 = v1 - 0x30;
        *(uint128_t*)v29 = unknown_xmm15_8c82f2;
        uint64_t v30 = v1 - 0x20;
        *(uint128_t*)v30 = unknown_xmm15_8c82f2;
        *(uint64_t*)v27 = (uint64_t)main_main_func1 /* 0x8c94e0 */;
        *(uint64_t*)v28 = v14;
        *(uint64_t*)(v1 - 0x38) = v16;
        *(uint64_t*)v29 = v18;
        *(uint64_t*)(v1 - 0x28) = v15;
        *(uint64_t*)v30 = v25;
        *(uint64_t*)(v1 - 0x18) = v26;
        if (v26 == 2 && *(uint16_t*)v25 == 0x682d) {
            v31 = v1 - 0x130;
            *(uint128_t*)v31 = unknown_xmm15_8c82f2;
            *(uint64_t*)v31 = (uint64_t)&g_8ec380;
            *(uint64_t*)(v1 - 0x128) = (uint64_t)&g_aaad10;
            v32 = fmt_Fprint(&g_aac1e0, g_db6920, v31, 1, 1, v16, v15, v18, v26) /* arguments inferred */;
            *(uint8_t*)v6 = 0;
            return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v5))(v32) /* arguments inferred */;
        }
        v33 = v26 != 6;
        if (!v33 && *(uint32_t*)v25 == 0x65682d2d && *(uint16_t*)(v25 + 4) == 0x706c) {
            v31 = v1 - 0x130;
            *(uint128_t*)v31 = unknown_xmm15_8c82f2;
            *(uint64_t*)v31 = (uint64_t)&g_8ec380;
            *(uint64_t*)(v1 - 0x128) = (uint64_t)&g_aaad10;
            v32 = fmt_Fprint(&g_aac1e0, g_db6920, v31, 1, 1, v16, v15, v18, v26) /* arguments inferred */;
            *(uint8_t*)v6 = 0;
            return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v5))(v32) /* arguments inferred */;
        }
        if (v26 != 7) goto L_8c8488;
        if (*(uint32_t*)v25 != 0x75712d2d) goto L_8c8488;
        if (*(uint16_t*)(v25 + 4) != 0x6569) goto L_8c8488;
        if (*(uint8_t*)(v25 + 6) != 0x74) goto L_8c8488;
        v20 = 1;
    L_8c8366:
        *(uint64_t*)v14 = *(uint64_t*)v14 + 1;
    }
    uint64_t v35;
    uint64_t v34 = tx2_internal_config_ValidateExternalIP(&g_94d39b, 6, v8, &rbx=v35) /* arguments inferred */;
    bool v36 = v34 == 0;
    if (!v36) {
        uint64_t v37 = v1 - 0xf0;
        *(uint128_t*)v37 = unknown_xmm15_8c8b00;
        uint64_t v38 = v1 - 0xe0;
        *(uint128_t*)v38 = unknown_xmm15_8c8b00;
        *(uint64_t*)v37 = (uint64_t)&g_8ec380;
        *(uint64_t*)(v1 - 0xe8) = (uint64_t)&g_aaad30;
        if (!v36) v34 = *(uint64_t*)(v34 + 8);
        *(uint64_t*)v38 = v34;
        *(uint64_t*)(v1 - 0xd8) = v35;
        uint64_t v40;
        uint64_t v39;
        uint64_t v42;
        uint64_t v41;
        uint64_t v43;
        fmt_Fprintln(&g_aac1e0, g_db6910, v37, 2, 2, (uint64_t)&g_aaad30, &rbx=v40, &rcx=v39, &rdi=v42, &rsi=v41, &r8=v43) /* arguments inferred */;
        v34 = tx2_internal_console_Exit(2, /*?*/ v40, /*?*/ v39, /*?*/ v42, /*?*/ v41, /*?*/ v43) /* arguments inferred */;
    }
    uint64_t v45;
    uint64_t v44;
    tx2_internal_config_LoadPorts(v34, &rbx=v45, &rcx=v44) /* arguments inferred */;
    if (v45 != 0) {
        uint64_t v46 = v1 - 0x1b8;
        *(uint64_t*)v46 = v44;
        uint64_t v47 = v1 - 0x228;
        *(uint64_t*)v47 = v45;
        uint64_t v48 = v1 - 0x78;
        *(uint128_t*)v48 = unknown_xmm15_8c8b80;
        uint64_t v49 = v1 - 0x68;
        *(uint128_t*)v49 = unknown_xmm15_8c8b80;
        uint64_t v50 = v1 - 0x58;
        *(uint128_t*)v50 = unknown_xmm15_8c8b80;
        uint64_t v51 = g_db8218;
        *(uint64_t*)v48 = g_db8210;
        *(uint64_t*)(v1 - 0x70) = v51;
        *(uint64_t*)v49 = (uint64_t)&g_94c52b;
        *(uint64_t*)(v1 - 0x60) = 3;
        *(uint64_t*)v50 = (uint64_t)&g_94f7cd;
        *(uint64_t*)(v1 - 0x50) = 9;
        uint64_t v52 = path_filepath_Join(v48, 3, 3) /* arguments inferred */;
        uint64_t v53 = tx2_internal_logg_New(v52) /* arguments inferred */;
        uint64_t v55;
        uint64_t v54;
        uint64_t v57;
        uint64_t v56;
        tx2_internal_logg___Logger__Error(v53, &g_962164, 0x19, *(uint64_t*)v47, *(uint64_t*)v46, &rbx=v55, &rcx=v54, &rdi=v57, &rsi=v56) /* arguments inferred */;
        tx2_internal_console_Exit(1, /*?*/ v55, /*?*/ v54, /*?*/ v57, /*?*/ v56) /* arguments inferred */;
    }
    uint64_t v59;
    uint64_t v58 = os_Getenv(&g_951432, 0xc, &rbx=v59) /* arguments inferred */;
    uint64_t v61;
    uint64_t v60 = strings_TrimSpace(v58, /*?*/ v59, &rbx=v61) /* arguments inferred */;
    uint64_t v62 = v1 - 0x78;
    *(uint128_t*)v62 = unknown_xmm15_8c8c65;
    uint64_t v63 = v1 - 0x68;
    *(uint128_t*)v63 = unknown_xmm15_8c8c65;
    uint64_t v64 = v1 - 0x58;
    *(uint128_t*)v64 = unknown_xmm15_8c8c65;
    uint64_t v65 = g_db8218;
    *(uint64_t*)v62 = g_db8210;
    *(uint64_t*)(v1 - 0x70) = v65;
    *(uint64_t*)v63 = (uint64_t)&g_94c52b;
    *(uint64_t*)(v1 - 0x60) = 3;
    bool v66 = v61 == 0;
    uint64_t v67 = v66 ? 5 : v61;
    uint64_t v69;
    uint64_t v68 = runtime_concatstring2(0, (v66 ? (uint64_t)&g_94d2a8 : v60), v67, &g_94c763, 4, v67, &rbx=v69) /* arguments inferred */;
    *(uint64_t*)v64 = v68;
    *(uint64_t*)(v1 - 0x50) = v69;
    uint64_t v70 = path_filepath_Join(v62, 3, 3) /* arguments inferred */;
    uint64_t v71 = tx2_internal_logg_New(v70) /* arguments inferred */;
    uint64_t v72 = v1 - 0x1d8;
    *(uint64_t*)v72 = v71;
    uint64_t v75;
    uint64_t v74;
    uint64_t v73 = main_targetsFromPorts(v71, &rbx=v75, &rcx=v74) /* arguments inferred */;
    uint64_t v76 = v1 - 0x1f0;
    *(uint64_t*)v76 = v73;
    uint64_t v77 = v1 - 0x250;
    *(uint64_t*)v77 = v75;
    uint64_t v78 = v1 - 0x248;
    *(uint64_t*)v78 = v74;
    uint64_t v79 = runtime_newobject(&g_91d340) /* arguments inferred */;
    uint64_t v80 = v1 - 0x1c8;
    *(uint64_t*)v80 = v79;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierCX(v79) /* arguments inferred */;
    } else {
        *(uint64_t*)v79 = *(uint64_t*)v72;
    }
    uint64_t v81 = runtime_newobject(&g_9299e0) /* arguments inferred */;
    *(uint64_t*)(v81 + 0x28) = 0x77359400;
    if (g_e0ff30 != 0) {
        v82 = *(uint64_t **)v80;
        runtime_gcWriteBarrier(v81) /* arguments inferred */;
    } else {
        v82 = *(uint64_t **)v80;
        v82[1] = v81;
    }
    v82[3] = *(uint64_t*)v77;
    v82[4] = *(uint64_t*)v78;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierSI(v81) /* arguments inferred */;
    } else {
        v82[2] = *(uint64_t*)v76;
    }
    uint64_t v83 = v1 - 0xf0;
    *(uint128_t*)v83 = unknown_xmm15_8c8d86;
    uint64_t v84 = v1 - 0xe0;
    *(uint128_t*)v84 = unknown_xmm15_8c8d86;
    uint64_t v85 = runtime_convTstring(0x94f06b, 9) /* arguments inferred */;
    *(uint64_t*)v83 = 0x8ec380;
    *(uint64_t*)(v1 - 0xe8) = v85;
    uint64_t v86 = runtime_convT64(*(uint64_t*)v21) /* arguments inferred */;
    *(uint64_t*)v84 = 0x8eba80;
    *(uint64_t*)(v1 - 0xd8) = v86;
    uint64_t v88;
    uint64_t v89;
    uint64_t v87 = fmt_Sprintf(0x94ccae, 5, v83, 2, 2, &rbx=v88, &rsi=v89) /* arguments inferred */;
    uint64_t v90 = v1 - 0x1a0;
    *(uint64_t*)v90 = v87;
    uint64_t v91 = v1 - 0x208;
    *(uint64_t*)v91 = v88;
    uint64_t v94;
    uint64_t v93;
    uint64_t v95;
    uint64_t v92 = net_Listen(0x94c5b2, 3, v87, /*?*/ v88, /*?*/ v89, &rbx=v94, &rcx=v93, &rdi=v95) /* arguments inferred */;
    uint64_t v96 = v1 - 0x178;
    *(uint64_t*)v96 = v92;
    uint64_t v97 = v1 - 0x1d0;
    *(uint64_t*)v97 = v94;
    if (v93 != 0) {
        *(uint64_t*)(v1 - 0x1c0) = v95;
        *(uint64_t*)(v1 - 0x230) = v93;
        uint64_t v98 = v1 - 0x120;
        *(uint128_t*)v98 = unknown_xmm15_8c8e93;
        uint64_t v99 = runtime_convTstring(*(uint64_t*)v90, *(uint64_t*)v91) /* arguments inferred */;
        *(uint64_t*)v98 = 0x8ec380;
        *(uint64_t*)(v1 - 0x118) = v99;
        uint64_t v100 = fmt_Sprintf(0x960f85, 0x19, v98, 1, 1) /* arguments inferred */;
        uint64_t v101;
        tx2_internal_logg___Logger__Error(*(uint64_t*)v72, v100, &rbx=v101) /* arguments inferred */;
        tx2_internal_console_Exit(1, /*?*/ v101) /* arguments inferred */;
    }
    tx2_internal_logg___Logger__Info(*(uint64_t*)v72, 0x974505, 0x8a) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v72, 0x970453, 0x39) /* arguments inferred */;
    uint64_t v102 = v1 - 0x120;
    *(uint128_t*)v102 = unknown_xmm15_8c8f6b;
    uint64_t v103 = runtime_convTstring(*(uint64_t*)v90, *(uint64_t*)v91) /* arguments inferred */;
    *(uint64_t*)v102 = 0x8ec380;
    uint64_t v104 = v1 - 0x118;
    *(uint64_t*)v104 = v103;
    uint64_t v106;
    uint64_t v108;
    uint64_t v107;
    uint64_t v105 = fmt_Sprintf(0x965afa, 0x1e, v102, 1, 1, &rbx=v106, &rdi=v108, &rsi=v107) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v72, v105, /*?*/ v106, /*?*/ v108, /*?*/ v107) /* arguments inferred */;
    if (*(uint64_t*)v77 == 0) {
        v109 = __flags_x86_logic_and64(*(uint64_t*)v77, *(uint64_t*)v77);
    } else {
        v110 = *(uint64_t*)v76;
        v111 = 0;
        while (true) {
            uint64_t v112 = v1 - 0x1f8;
            *(uint64_t*)v112 = v111;
            uint64_t v113 = v1 - 0x190;
            *(uint64_t*)v113 = v110;
            uint64_t v114 = v1 - 0xd0;
            *(uint64_t*)v114 = *(uint64_t*)v110;
            uint64_t v115 = v1 - 0xc8;
            *(uint128_t*)v115 = *(uint128_t*)(v110 + 8);
            uint64_t v116 = v1 - 0xb8;
            *(uint128_t*)v116 = *(uint128_t*)(v110 + 0x18);
            uint64_t v117 = v1 - 0xa8;
            *(uint128_t*)v117 = unknown_xmm15_8c8fd4;
            uint64_t v118 = v1 - 0x98;
            *(uint128_t*)v118 = unknown_xmm15_8c8fd4;
            uint64_t v119 = v1 - 0x88;
            *(uint128_t*)v119 = unknown_xmm15_8c8fd4;
            uint64_t v120 = runtime_convT32(*(uint32_t*)v114) /* arguments inferred */;
            *(uint64_t*)v117 = 0x8ec4c0;
            *(uint64_t*)(v1 - 0xa0) = v120;
            uint64_t v121 = runtime_convTstring(*(uint64_t*)v115, *(uint64_t*)(v1 - 0xc0), 0x8ec4c0) /* arguments inferred */;
            *(uint64_t*)v118 = 0x8ec380;
            *(uint64_t*)(v1 - 0x90) = v121;
            uint64_t v122 = runtime_convTstring(*(uint64_t*)v116, *(uint64_t*)(v1 - 0xb0), 0x8ec380) /* arguments inferred */;
            *(uint64_t*)v119 = 0x8ec380;
            *(uint64_t*)(v1 - 0x80) = v122;
            uint64_t v124;
            uint64_t v126;
            uint64_t v125;
            uint64_t v123 = fmt_Sprintf(0x959b0d, 0x14, v117, 3, 3, &rbx=v124, &rdi=v126, &rsi=v125) /* arguments inferred */;
            tx2_internal_logg___Logger__Info(*(uint64_t*)v72, v123, /*?*/ v124, /*?*/ v126, /*?*/ v125) /* arguments inferred */;
            v111 = *(uint64_t*)v112 + 1;
            if ((int64_t)*(uint64_t*)v77 <= (int64_t)v111) break;
            v110 = *(uint64_t*)v113 + 0x28;
        }
        v109 = __flags_x86_logic_and64(*(uint64_t*)v77, *(uint64_t*)v77);
    }
    if (!__x86_cond_ne(v109)) tx2_internal_logg___Logger__Info(*(uint64_t*)v72, 0x9710b4, 0x3f) /* arguments inferred */;
    *(uint128_t*)v102 = unknown_xmm15_8c8fd4;
    *(uint64_t*)v102 = 0x8ec380;
    *(uint64_t*)v104 = 0xaaad40;
    uint64_t v127 = fmt_Sprintf(0x959af9, 0x14, v102, 1, 1) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v72, v127) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v72, 0x974505, 0x8a) /* arguments inferred */;
    uint64_t v128 = main___gmServer__mux(*(uint64_t*)v80) /* arguments inferred */;
    uint64_t v131;
    uint64_t v130;
    uint64_t v129 = main___gmServer__accessLog(*(uint64_t*)v80, 0xaabee0, v128, &rbx=v131, &rcx=v130) /* arguments inferred */;
    uint64_t v132 = v1 - 0x180;
    *(uint64_t*)v132 = v129;
    uint64_t v133 = v1 - 0x188;
    *(uint64_t*)v133 = v131;
    uint64_t v134 = runtime_newobject(0x943d60, /*?*/ v131, /*?*/ v130) /* arguments inferred */;
    *(uint64_t*)(v134 + 0x10) = *(uint64_t*)v132;
    if (g_e0ff30 != 0) {
        v134 = runtime_gcWriteBarrierCX(v134) /* arguments inferred */;
    } else {
        *(uint64_t*)(v134 + 0x18) = *(uint64_t*)v133;
    }
    uint64_t v135 = v1 - 0x1e8;
    *(uint64_t*)v135 = v134;
    *(uint64_t*)(v134 + 0x30) = 0x12a05f200;
    uint64_t *v136 = (uint64_t *)runtime_newobject(0x925e00) /* arguments inferred */;
    *v136 = 0x8c9420;
    if (g_e0ff30 != 0) {
        v136 = (uint64_t *)runtime_gcWriteBarrierCX(v136) /* arguments inferred */;
    } else {
        v136[1] = *(uint64_t*)v135;
    }
    v136[2] = *(uint64_t*)v96;
    if (g_e0ff30 != 0) {
        uint64_t v137 = runtime_gcWriteBarrierDX(v136) /* arguments inferred */;
        v136 = (uint64_t *)runtime_gcWriteBarrierDX(v137) /* arguments inferred */;
    } else {
        v136[3] = *(uint64_t*)v97;
        v136[4] = *(uint64_t*)v72;
    }
    runtime_newproc(v136) /* arguments inferred */;
    uint64_t v138 = runtime_makechan(0x8ea680, 2) /* arguments inferred */;
    uint64_t v139 = v1 - 0x1e0;
    *(uint64_t*)v139 = v138;
    uint64_t v140 = v1 - 0x110;
    *(uint128_t*)v140 = unknown_xmm15_8c91b1;
    uint64_t v141 = v1 - 0x100;
    *(uint128_t*)v141 = unknown_xmm15_8c91b1;
    uint64_t v142 = g_da92d8;
    *(uint64_t*)v140 = g_da92d0;
    *(uint64_t*)(v1 - 0x108) = v142;
    *(uint64_t*)v141 = 0xaade58;
    *(uint64_t*)(v1 - 0xf8) = 0xaaa508;
    os_signal_Notify(v138, v140, 2, 2) /* arguments inferred */;
    runtime_chanrecv1(*(uint64_t*)v139, 0) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v72, 0x969c78, 0x24) /* arguments inferred */;
    uint64_t v143 = net_http___Server__Close(*(uint64_t*)v135) /* arguments inferred */;
    *(uint8_t*)v6 = 0;
    return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v5))(v143) /* arguments inferred */;
L_8c8488:
    if (!v33) {
        if (*(uint32_t*)v25 != 0x69622d2d) goto L_8c84f1;
        if (*(uint16_t*)(v25 + 4) != 0x646e) goto L_8c84f1;
        uint64_t v144 = *(uint64_t*)v27;
        v8 = ((uint64_t (*)())v144)(v144, v20, &rbx=v9) /* arguments inferred */;
        v16 = *(uint64_t*)v17;
        v15 = *(uint64_t*)v4;
        v18 = *(uint64_t*)v19;
        v20 = *(uint8_t*)v22;
        v10 = *(uint64_t*)v21;
        goto L_8c8366;
    }
L_8c84f1:
    uint64_t v145 = v1 - 0x200;
    *(uint64_t*)v145 = v26;
    uint64_t v146 = v1 - 0x220;
    *(uint64_t*)v146 = v9;
    uint64_t v147 = v1 - 0x1b0;
    *(uint64_t*)v147 = v8;
    uint64_t v148 = v1 - 0x198;
    *(uint64_t*)v148 = v25;
    if ((int64_t)v26 >= 7) {
        uint32_t v149 = runtime_memequal(v25, &g_94dd3a, 7) /* arguments inferred */;
        v10 = *(uint64_t*)v21;
        v20 = *(uint8_t*)v22;
        v16 = *(uint64_t*)v17;
        v15 = *(uint64_t*)v4;
        v18 = *(uint64_t*)v19;
        v26 = *(uint64_t*)v145;
        v25 = *(uint64_t*)v148;
        v150 = v149;
    } else {
        v150 = 0;
    }
    if (v150 == 0) {
        if (v26 != 6) {
            v151 = __flags_x86_subtract_subtract64(v26, 7);
            goto L_8c8790;
        }
        if (*(uint32_t*)v25 != 0x6f702d2d) {
            v151 = __flags_x86_subtract_subtract64(v26, 7);
            goto L_8c8790;
        }
        if (*(uint16_t*)(v25 + 4) != 0x7472) {
            v151 = __flags_x86_subtract_subtract64(v26, 7);
            goto L_8c8790;
        }
        uint64_t v152 = runtime_newobject(&g_8eba80, v20) /* arguments inferred */;
        uint64_t v153 = v1 - 0x158;
        *(uint64_t*)v153 = v152;
        uint64_t v154 = runtime_newobject(&g_8ec380) /* arguments inferred */;
        uint64_t v155 = v1 - 0x168;
        *(uint64_t*)v155 = v154;
        uint64_t v157;
        uint64_t v156 = ((uint64_t (*)())*(uint64_t*)v27)(v154, &rbx=v157) /* arguments inferred */;
        uint64_t v158 = v1 - 0x140;
        *(uint128_t*)v158 = unknown_xmm15_8c8663;
        *(uint64_t*)v158 = (uint64_t)&g_8e2c00;
        *(uint64_t*)(v1 - 0x138) = *(uint64_t*)v153;
        struct s_8c82a0_1 *v159 = (struct s_8c82a0_1 *)*(uint64_t*)v155;
        v159->field_8 = v157;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrier(v156) /* arguments inferred */;
        } else {
            v159->field_0 = v156;
        }
        uint64_t v160;
        fmt_Fscanf(&g_aabcc0, v159, &g_94c02b, 2, v158, 1, 1, &rbx=v160) /* arguments inferred */;
        if (v160 != 0 || *(v166 = *(uint64_t **)v153) - 1 > 0xfffe) {
            uint64_t v161 = v1 - 0x120;
            *(uint128_t*)v161 = unknown_xmm15_8c86d3;
            *(uint64_t*)v161 = (uint64_t)&g_8ec380;
            *(uint64_t*)(v1 - 0x118) = (uint64_t)&g_aaad20;
            uint64_t v163;
            uint64_t v162;
            uint64_t v165;
            uint64_t v164;
            fmt_Fprintln(&g_aac1e0, g_db6910, v161, 1, 1, (uint64_t)&g_aaad20, &rbx=v163, &rcx=v162, &rdi=v165, &rsi=v164) /* arguments inferred */;
            tx2_internal_console_Exit(2, /*?*/ v163, /*?*/ v162, /*?*/ v165, /*?*/ v164) /* arguments inferred */;
            v166 = *(uint64_t **)v153;
        }
        v10 = *v166;
        v16 = *(uint64_t*)v17;
        v15 = *(uint64_t*)v4;
        v18 = *(uint64_t*)v19;
        v9 = *(uint64_t*)v146;
        v8 = *(uint64_t*)v147;
        v20 = *(uint8_t*)v22;
    } else {
        if ((int64_t)v26 >= 7) {
            v167 = runtime_memequal(v25, &g_94dd3a, 7) /* arguments inferred */;
            v10 = *(uint64_t*)v21;
            v20 = *(uint8_t*)v22;
            v16 = *(uint64_t*)v17;
            v15 = *(uint64_t*)v4;
            v18 = *(uint64_t*)v19;
            v26 = *(uint64_t*)v145;
            v25 = *(uint64_t*)v148;
        } else {
            v167 = 0;
        }
        if (v167 == 0) {
            v8 = v25;
            v9 = v26;
        } else {
            if (v26 < 7) {
                runtime_panicSliceB(7, v20, v26) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            v9 = v26 - 7;
            v8 = v25 + ((uint32_t)(uint64_t)((int64_t)(0 - v9) >> 63) & 7);
        }
    }
    goto L_8c8366;
L_8c8790:
    if (__x86_cond_ge(v151)) {
        uint32_t v168 = runtime_memequal(v25, &g_94dd41, 7) /* arguments inferred */;
        v20 = *(uint8_t*)v22;
        v26 = *(uint64_t*)v145;
        v25 = *(uint64_t*)v148;
        v169 = v168;
    } else {
        v169 = 0;
    }
    if (v169 == 0) {
        uint64_t v170 = v1 - 0xf0;
        *(uint128_t*)v170 = unknown_xmm15_8c82f2;
        uint64_t v171 = v1 - 0xe0;
        *(uint128_t*)v171 = unknown_xmm15_8c82f2;
        uint64_t v172 = runtime_convTstring(v25, v26) /* arguments inferred */;
        *(uint64_t*)v170 = (uint64_t)&g_8ec380;
        *(uint64_t*)(v1 - 0xe8) = v172;
        *(uint64_t*)v171 = (uint64_t)&g_8ec380;
        *(uint64_t*)(v1 - 0xd8) = (uint64_t)&g_aaad10;
        uint64_t v174;
        uint64_t v173;
        uint64_t v176;
        uint64_t v175;
        fmt_Fprintf(&g_aac1e0, g_db6910, &g_965ac0, 0x1d, v170, 2, 2, &rbx=v174, &rcx=v173, &rdi=v176, &rsi=v175) /* arguments inferred */;
        tx2_internal_console_Exit(2, /*?*/ v174, /*?*/ v173, /*?*/ v176, /*?*/ v175) /* arguments inferred */;
        v16 = *(uint64_t*)v17;
        v15 = *(uint64_t*)v4;
        v18 = *(uint64_t*)v19;
        v9 = *(uint64_t*)v146;
        v8 = *(uint64_t*)v147;
        v20 = *(uint8_t*)v22;
        v10 = *(uint64_t*)v21;
    } else {
        uint64_t v178;
        uint64_t v177 = runtime_newobject(&g_8eba80, v20, &rbx=v178) /* arguments inferred */;
        uint64_t v179 = v1 - 0x160;
        *(uint64_t*)v179 = v177;
        v180 = runtime_newobject(&g_8ec380, /*?*/ v178) /* arguments inferred */;
        v181 = *(uint64_t*)v145;
        if ((int64_t)v181 >= 7) {
            uint64_t v182 = v1 - 0x170;
            *(uint64_t*)v182 = v180;
            uint32_t v183 = runtime_memequal(*(uint64_t*)v148, &g_94dd41, 7) /* arguments inferred */;
            v181 = *(uint64_t*)v145;
            v184 = v183;
            v180 = *(uint64_t*)v182;
        } else {
            v184 = 0;
        }
        if (v184 == 0) {
            v185 = *(uint64_t*)v148;
            v186 = v181;
        } else {
            if (v181 < 7) {
                runtime_panicSliceB(7) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            v186 = v181 - 7;
            v185 = *(uint64_t*)v148 + ((uint32_t)(uint64_t)((int64_t)(0 - v186) >> 63) & 7);
        }
        uint64_t v187 = v1 - 0x150;
        *(uint128_t*)v187 = unknown_xmm15_8c8814;
        *(uint64_t*)v187 = (uint64_t)&g_8e2c00;
        *(uint64_t*)(v1 - 0x148) = *(uint64_t*)v179;
        *(uint64_t*)(v180 + 8) = v186;
        if (g_e0ff30 != 0) {
            v180 = runtime_gcWriteBarrierDX(v180) /* arguments inferred */;
        } else {
            *(uint64_t*)v180 = v185;
        }
        uint64_t v188;
        fmt_Fscanf(&g_aabcc0, v180, &g_94c02b, 2, v187, 1, 1, &rbx=v188) /* arguments inferred */;
        if (v188 != 0 || *(v194 = *(uint64_t **)v179) - 1 > 0xfffe) {
            uint64_t v189 = v1 - 0x120;
            *(uint128_t*)v189 = unknown_xmm15_8c8905;
            *(uint64_t*)v189 = (uint64_t)&g_8ec380;
            *(uint64_t*)(v1 - 0x118) = (uint64_t)&g_aaad20;
            uint64_t v191;
            uint64_t v190;
            uint64_t v193;
            uint64_t v192;
            fmt_Fprintln(&g_aac1e0, g_db6910, v189, 1, 1, (uint64_t)&g_aaad20, &rbx=v191, &rcx=v190, &rdi=v193, &rsi=v192) /* arguments inferred */;
            tx2_internal_console_Exit(2, /*?*/ v191, /*?*/ v190, /*?*/ v193, /*?*/ v192) /* arguments inferred */;
            v194 = *(uint64_t **)v179;
        }
        v10 = *v194;
        v16 = *(uint64_t*)v17;
        v15 = *(uint64_t*)v4;
        v18 = *(uint64_t*)v19;
        v9 = *(uint64_t*)v146;
        v8 = *(uint64_t*)v147;
        v20 = *(uint8_t*)v22;
    }
    goto L_8c8366;
}
