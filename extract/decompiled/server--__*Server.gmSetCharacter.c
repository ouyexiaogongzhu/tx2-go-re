struct s_a00560_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_a00560_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_a00560_3 {
    uint8_t pad_0[0x50];
    uint64_t field_50;
    uint64_t field_58;
};
struct s_a00560_4 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_a00560_5 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_a00560_6 {
    uint8_t pad_0[0x50];
    uint64_t field_50;
    uint64_t field_58;
};
struct s_a00560_7 {
    uint8_t pad_0[0x50];
    uint64_t field_50;
    uint64_t field_58;
};
struct s_a00560_8 {
    uint8_t pad_0[0x50];
    uint64_t field_50;
    uint64_t field_58;
};
struct s_a00560_9 {
    uint8_t pad_0[0x2d0];
    uint64_t field_2d0;
    uint64_t field_2d8;
};
struct s_a00560_10 {
    uint8_t pad_0[0x2d0];
    uint64_t field_2d0;
    uint64_t field_2d8;
};
struct s_a00560_11 {
    uint8_t pad_0[0x50];
    uint64_t field_50;
    uint64_t field_58;
};
struct s_a00560_12 {
    uint8_t pad_0[0x50];
    uint64_t field_50;
    uint64_t field_58;
};
struct s_a00560_13 {
    uint8_t pad_0[0x50];
    uint64_t field_50;
    uint64_t field_58;
};
// assumes: go_internal_amd64 at 117 calls with inferred arguments; the return value is not shown: every call in the image (7 sites) overwrites the result registers before reading them
void tx2_internal_server___Server__gmSetCharacter(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8) {
    extern uint32_t g_19d7cc0;
    extern uint64_t g_197e270;
    extern uint64_t g_13f56c0[];
    uint64_t v11, v82, v84, v85, v86, v94, v95, v100, v101, v102, v116, v117, v123, v124, v134, v137, v146, v187, v188, v189, v192, v201, v202, v203, v207, v208, v216, v246, v247, v248;
    flags_t v83, v193;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    uint128_t v6 = xmm15;
    uint64_t v7 = rdi;
    uint64_t v8 = rcx;
    uint64_t v9 = r8;
    uint64_t v10 = rsi;
    while (true) {
        v11 = v1 - 0x1d8;
        if (v11 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 0x70) = v5;
        *(uint64_t*)(v1 + 0x78) = v4;
        *(uint64_t*)(v1 + 0x80) = v8;
        *(uint64_t*)(v1 + 0x88) = v7;
        *(uint64_t*)(v1 + 0x90) = v10;
        *(uint64_t*)(v1 + 0x98) = v9;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_a01e00 + 0x70);
        v4 = *(uint64_t*)(unknown_rsp_a01e00 + 0x78);
        v8 = *(uint64_t*)(unknown_rsp_a01e00 + 0x80);
        v7 = *(uint64_t*)(unknown_rsp_a01e00 + 0x88);
        v10 = *(uint64_t*)(unknown_rsp_a01e00 + 0x90);
        v9 = *(uint64_t*)(unknown_rsp_a01e00 + 0x98);
        v1 = unknown_rsp_a01e00;
        v2 = unknown_r14_a01e00;
        v3 = unknown_rbp_a01e00;
        v6 = unknown_xmm15_a01e00;
    }
    uint64_t v12 = v1 - 8;
    *(uint64_t*)v12 = v3;
    uint64_t v13 = v1 + 0x78;
    *(uint64_t*)v13 = v4;
    uint64_t v14 = v1 - 0x10;
    *(uint64_t*)v14 = 0;
    uint64_t v15 = v1 + 0x70;
    *(uint64_t*)v15 = v5;
    uint64_t v16 = v1 - 0x211;
    *(uint8_t*)v16 = 0;
    uint64_t v17 = v1 + 8;
    *(uint128_t*)v17 = v6;
    uint64_t v18 = v1 + 0x10;
    uint64_t v19 = v1 - 0x268;
    *(uint64_t*)v19 = v12;
    uint64_t v20;
    uint64_t v22;
    uint64_t v21 = sub_46562b(v5, v4, v8, v14, v10, v9, &rbx=v20, &rsi=v22) /* arguments inferred */;
    uint64_t v23 = *(uint64_t*)v19;
    if (v7 != 0 && *(uint64_t*)v7 - 1 > 0x63) {
        uint64_t v24 = v1 - 0xf0;
        *(uint128_t*)v24 = unknown_xmm15_a005cf;
        uint64_t v25 = v1 - 0xe0;
        *(uint128_t*)v25 = unknown_xmm15_a005cf;
        uint64_t v26 = runtime_convT64(*(uint64_t*)v7) /* arguments inferred */;
        *(uint64_t*)v24 = (uint64_t)&g_c42360;
        *(uint64_t*)(v1 - 0xe8) = v26;
        uint64_t v27 = runtime_convT64(0x64) /* arguments inferred */;
        *(uint64_t*)v25 = (uint64_t)&g_c42360;
        *(uint64_t*)(v1 - 0xd8) = v27;
        uint64_t v28;
        uint64_t v30;
        uint64_t v29 = fmt_Sprintf(&g_cff1e0, 0x22, v24, 2, 2, &rbx=v28, &rcx=v30) /* arguments inferred */;
        uint64_t v31 = v1 - 0x118;
        *(uint64_t*)v31 = v29;
        uint64_t v32 = v1 - 0x180;
        *(uint64_t*)v32 = v28;
        uint64_t v34;
        uint64_t v33 = tx2_internal_server___Server__gmOnlineNames(*(uint64_t*)v15, /*?*/ v28, /*?*/ v30, &rcx=v34) /* arguments inferred */;
        *(uint128_t*)v17 = unknown_xmm15_a00684;
        *(uint64_t*)v19 = v23;
        uint64_t v35;
        uint64_t v36 = sub_46562b(v33, &rbx=v35) /* arguments inferred */;
        *(uint64_t*)v18 = *(uint64_t*)v31;
        *(uint64_t*)(v1 + 0x18) = *(uint64_t*)v32;
        *(uint64_t*)(v1 + 0x58) = v36;
        *(uint64_t*)(v1 + 0x60) = v35;
        *(uint64_t*)(v1 + 0x68) = v34;
        return;
    }
    if (v22 != 0 && (int64_t)*(uint64_t*)v22 < 0) {
        uint64_t v37 = v1 - 0x100;
        *(uint128_t*)v37 = unknown_xmm15_a005cf;
        uint64_t v38 = runtime_convT64(*(uint64_t*)v22) /* arguments inferred */;
        *(uint64_t*)v37 = (uint64_t)&g_c42360;
        *(uint64_t*)(v1 - 0xf8) = v38;
        uint64_t v39;
        uint64_t v41;
        uint64_t v40 = fmt_Sprintf(&g_cfdfdc, 0x21, v37, 1, 1, &rbx=v39, &rcx=v41) /* arguments inferred */;
        uint64_t v42 = v1 - 0x118;
        *(uint64_t*)v42 = v40;
        uint64_t v43 = v1 - 0x180;
        *(uint64_t*)v43 = v39;
        uint64_t v45;
        uint64_t v44 = tx2_internal_server___Server__gmOnlineNames(*(uint64_t*)v15, /*?*/ v39, /*?*/ v41, &rcx=v45) /* arguments inferred */;
        *(uint128_t*)v17 = unknown_xmm15_a00775;
        *(uint64_t*)v19 = v23;
        uint64_t v46;
        uint64_t v47 = sub_46562b(v44, &rbx=v46) /* arguments inferred */;
        *(uint64_t*)v18 = *(uint64_t*)v42;
        *(uint64_t*)(v1 + 0x18) = *(uint64_t*)v43;
        *(uint64_t*)(v1 + 0x58) = v47;
        *(uint64_t*)(v1 + 0x60) = v46;
        *(uint64_t*)(v1 + 0x68) = v45;
        return;
    }
    uint64_t v48 = v1 - 0x120;
    *(uint64_t*)v48 = v7;
    uint64_t v49 = v1 + 0x90;
    *(uint64_t*)v49 = v22;
    uint64_t v50 = v1 + 0x98;
    *(uint64_t*)v50 = v9;
    uint64_t v51 = v1 + 0x80;
    *(uint64_t*)v51 = v8;
    *(uint64_t*)v13 = v20;
    if (v9 != 0 && *(uint64_t*)v9 > 9) {
        uint64_t v52 = v1 - 0x100;
        *(uint128_t*)v52 = unknown_xmm15_a005cf;
        uint64_t v53 = runtime_convT64(*(uint64_t*)v9) /* arguments inferred */;
        *(uint64_t*)v52 = (uint64_t)&g_c42360;
        *(uint64_t*)(v1 - 0xf8) = v53;
        uint64_t v54;
        uint64_t v56;
        uint64_t v55 = fmt_Sprintf(&g_d268e1, 0x4c, v52, 1, 1, &rbx=v54, &rcx=v56) /* arguments inferred */;
        uint64_t v57 = v1 - 0x118;
        *(uint64_t*)v57 = v55;
        uint64_t v58 = v1 - 0x180;
        *(uint64_t*)v58 = v54;
        uint64_t v60;
        uint64_t v59 = tx2_internal_server___Server__gmOnlineNames(*(uint64_t*)v15, /*?*/ v54, /*?*/ v56, &rcx=v60) /* arguments inferred */;
        *(uint128_t*)v17 = unknown_xmm15_a00897;
        *(uint64_t*)v19 = v23;
        uint64_t v61;
        uint64_t v62 = sub_46562b(v59, &rbx=v61) /* arguments inferred */;
        *(uint64_t*)v18 = *(uint64_t*)v57;
        *(uint64_t*)(v1 + 0x18) = *(uint64_t*)v58;
        *(uint64_t*)(v1 + 0x58) = v62;
        *(uint64_t*)(v1 + 0x60) = v61;
        *(uint64_t*)(v1 + 0x68) = v60;
        return;
    }
    uint64_t v63 = v1 - 0x128;
    *(uint64_t*)v63 = v21 + 0x28;
    tx2_internal_server___tracedMutex__Lock(v21 + 0x28) /* arguments inferred */;
    uint64_t v64 = v1 - 0x110;
    *(uint128_t*)v64 = unknown_xmm15_a0092c;
    *(uint64_t*)v64 = (uint64_t)tx2_internal_server___Server__gmSetCharacter_func1 /* 0xa01e40 */;
    *(uint64_t*)(v1 - 0x108) = *(uint64_t*)v63;
    *(uint64_t*)v14 = v64;
    *(uint8_t*)v16 = 1;
    uint64_t v65;
    uint64_t v67;
    uint64_t *v66 = (uint64_t *)tx2_internal_server___Server__gmFindOnline(*(uint64_t*)v15, *(uint64_t*)v13, *(uint64_t*)v51, &rbx=v65, &rcx=v67) /* arguments inferred */;
    if (v65 != 0) {
        uint64_t v68;
        uint64_t v69 = ((uint64_t (*)())*(uint64_t*)(v65 + 0x18))(/*?*/ v67, /*?*/ v65, &rbx=v68) /* arguments inferred */;
        *(uint64_t*)(v1 - 0x118) = v69;
        *(uint64_t*)(v1 - 0x180) = v68;
        uint64_t v71;
        uint64_t v70 = tx2_internal_server___Server__gmOnlineNames(*(uint64_t*)v15, &rcx=v71) /* arguments inferred */;
        *(uint128_t*)v17 = unknown_xmm15_a01d26;
        *(uint64_t*)v19 = v23;
        uint64_t v72;
        uint64_t v73 = sub_46562b(v70, &rbx=v72) /* arguments inferred */;
        *(uint64_t*)v18 = *(uint64_t*)(v1 - 0x118);
        *(uint64_t*)(v1 + 0x18) = *(uint64_t*)(v1 - 0x180);
        *(uint64_t*)(v1 + 0x58) = v73;
        *(uint64_t*)(v1 + 0x60) = v72;
        *(uint64_t*)(v1 + 0x68) = v71;
        *(uint8_t*)v16 = 0;
        ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v14))(v73) /* arguments inferred */;
        return;
    }
    uint64_t v74 = v66[2];
    if (v74 == 0 || *(uint64_t*)(v74 + 0x28) == 0) {
        *(uint128_t*)(v1 - 0x100) = unknown_xmm15_a00986;
        uint64_t v75 = v66[0xa];
        uint64_t v76 = runtime_convTstring(v75, v66[0xb], v75) /* arguments inferred */;
        *(uint64_t*)(v1 - 0x100) = 0xc42c20;
        *(uint64_t*)(v1 - 0xf8) = v76;
        uint64_t v77 = fmt_Sprintf(0xd0ffc5, 0x31, v1 - 0x100, 1, 1) /* arguments inferred */;
        *(uint128_t*)v17 = unknown_xmm15_a01c9a;
        *(uint64_t*)v19 = v23;
        uint64_t v78;
        uint64_t v79 = sub_46562b(v77, &rbx=v78) /* arguments inferred */;
        *(uint64_t*)v18 = v79;
        *(uint64_t*)(v1 + 0x18) = v78;
        *(uint8_t*)v16 = 0;
        ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v14))(v79) /* arguments inferred */;
        return;
    }
    uint64_t v80 = v1 - 0x158;
    *(uint64_t*)v80 = (uint64_t)v66;
    uint64_t v81 = v1 - 0x130;
    *(uint64_t*)v81 = v74;
    if (*(uint64_t*)v50 == 0) {
        v82 = *(uint64_t*)v49;
        v83 = __flags_x86_logic_and64(v82, v82);
        v84 = 0;
        v85 = 0;
        v86 = 0;
    } else {
        uint64_t v87 = v66[0x59];
        uint64_t v88 = v1 - 0x1a8;
        *(uint64_t*)v88 = v87;
        uint64_t v89 = *(uint64_t*)(*(uint64_t*)v50);
        if (v89 != v87) {
            uint64_t v90 = v1 - 0x1a0;
            *(uint64_t*)v90 = v89;
            uint64_t v91 = tx2_internal_server___Server__applySchoolChange(*(uint64_t*)v15, v74, v66, v89, &g_ce1868, 0x11) /* arguments inferred */;
            if (v91 != 0) tx2_internal_logg___Logger__Error(*(uint64_t*)(*(uint64_t*)v15), &g_cf7903, 0x1d, v91) /* arguments inferred */;
            uint8_t v92;
            struct s_a00560_2 *v93 = (struct s_a00560_2 *)runtime_mapaccess2_fast64(&g_c58b20, g_197e270, *(uint64_t*)v88, &rbx=v92) /* arguments inferred */;
            v94 = v93->field_0;
            v95 = v93->field_8;
            if (v92 == 0) {
                *(uint128_t*)(v1 - 0x100) = unknown_xmm15_a00b85;
                uint64_t v96 = runtime_convT64(*(uint64_t*)v88) /* arguments inferred */;
                *(uint64_t*)(v1 - 0x100) = (uint64_t)&g_c42360;
                *(uint64_t*)(v1 - 0xf8) = v96;
                v94 = fmt_Sprintf(&g_cd6fa4, 0xa, v1 - 0x100, 1, 1, &rbx=v95) /* arguments inferred */;
            }
            uint64_t v97 = v1 - 0x1f8;
            *(uint64_t*)v97 = v95;
            uint64_t v98 = v1 - 0x160;
            *(uint64_t*)v98 = v94;
            uint8_t v99;
            v100 = runtime_mapaccess2_fast64(&g_c58b20, g_197e270, *(uint64_t*)v90, &rbx=v99) /* arguments inferred */;
            v101 = *(uint64_t*)v100;
            v102 = *(uint64_t*)(v100 + 8);
            if (v99 == 0) {
                *(uint128_t*)(v1 - 0x100) = unknown_xmm15_a00c0e;
                uint64_t v103 = runtime_convT64(*(uint64_t*)v90) /* arguments inferred */;
                *(uint64_t*)(v1 - 0x100) = (uint64_t)&g_c42360;
                *(uint64_t*)(v1 - 0xf8) = v103;
                v100 = fmt_Sprintf(&g_cd6fa4, 0xa, v1 - 0x100, 1, 1, &rbx=v102) /* arguments inferred */;
                v101 = v100;
            }
            uint64_t v104 = v1 - 0x200;
            *(uint64_t*)v104 = v102;
            uint64_t v105 = v1 - 0x168;
            *(uint64_t*)v105 = v101;
            uint64_t v106 = v1 - 0x60;
            *(uint64_t*)v19 = v23;
            sub_465630(v100) /* arguments inferred */;
            v23 = *(uint64_t*)v19;
            struct s_a00560_3 *v107 = (struct s_a00560_3 *)*(uint64_t*)v80;
            uint64_t v108 = runtime_convTstring(v107->field_50, v107->field_58, v107) /* arguments inferred */;
            *(uint64_t*)v106 = (uint64_t)&g_c42c20;
            *(uint64_t*)(v1 - 0x58) = v108;
            uint64_t v109 = runtime_convTstring(*(uint64_t*)v98, *(uint64_t*)v97, (uint64_t)&g_c42c20) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x50) = (uint64_t)&g_c42c20;
            *(uint64_t*)(v1 - 0x48) = v109;
            uint64_t v110 = runtime_convT64(*(uint64_t*)v88) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x40) = (uint64_t)&g_c42360;
            *(uint64_t*)(v1 - 0x38) = v110;
            uint64_t v111 = runtime_convTstring(*(uint64_t*)v105, *(uint64_t*)v104, (uint64_t)&g_c42360) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x30) = (uint64_t)&g_c42c20;
            *(uint64_t*)(v1 - 0x28) = v111;
            uint64_t v112 = runtime_convT64(*(uint64_t*)v90) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x20) = (uint64_t)&g_c42360;
            *(uint64_t*)(v1 - 0x18) = v112;
            uint64_t v113 = fmt_Sprintf(&g_d06394, 0x28, v106, 5, 5) /* arguments inferred */;
            tx2_internal_logg___Logger__Info(*(uint64_t*)(*(uint64_t*)v15), v113) /* arguments inferred */;
            uint8_t v114;
            struct s_a00560_4 *v115 = (struct s_a00560_4 *)runtime_mapaccess2_fast64(&g_c58b20, g_197e270, *(uint64_t*)v88, &rbx=v114) /* arguments inferred */;
            v116 = v115->field_0;
            v117 = v115->field_8;
            if (v114 == 0) {
                *(uint128_t*)(v1 - 0x100) = unknown_xmm15_a00dc0;
                uint64_t v118 = runtime_convT64(*(uint64_t*)v88) /* arguments inferred */;
                *(uint64_t*)(v1 - 0x100) = (uint64_t)&g_c42360;
                *(uint64_t*)(v1 - 0xf8) = v118;
                v116 = fmt_Sprintf(&g_cd6fa4, 0xa, v1 - 0x100, 1, 1, &rbx=v117) /* arguments inferred */;
            }
            uint64_t v119 = v1 - 0x208;
            *(uint64_t*)v119 = v117;
            uint64_t v120 = v1 - 0x170;
            *(uint64_t*)v120 = v116;
            uint8_t v121;
            struct s_a00560_5 *v122 = (struct s_a00560_5 *)runtime_mapaccess2_fast64(&g_c58b20, g_197e270, *(uint64_t*)v90, &rbx=v121) /* arguments inferred */;
            v123 = v122->field_0;
            v124 = v122->field_8;
            if (v121 == 0) {
                *(uint128_t*)(v1 - 0x100) = unknown_xmm15_a00e47;
                uint64_t v125 = runtime_convT64(*(uint64_t*)v90) /* arguments inferred */;
                *(uint64_t*)(v1 - 0x100) = (uint64_t)&g_c42360;
                *(uint64_t*)(v1 - 0xf8) = v125;
                v123 = fmt_Sprintf(&g_cd6fa4, 0xa, v1 - 0x100, 1, 1, &rbx=v124) /* arguments inferred */;
            }
            uint64_t v126 = v1 - 0x210;
            *(uint64_t*)v126 = v124;
            uint64_t v127 = v1 - 0x178;
            *(uint64_t*)v127 = v123;
            uint64_t v128 = v1 - 0xf0;
            *(uint128_t*)v128 = unknown_xmm15_a00e47;
            uint64_t v129 = v1 - 0xe0;
            *(uint128_t*)v129 = unknown_xmm15_a00e47;
            uint64_t v130 = runtime_convTstring(*(uint64_t*)v120, *(uint64_t*)v119) /* arguments inferred */;
            *(uint64_t*)v128 = (uint64_t)&g_c42c20;
            *(uint64_t*)(v1 - 0xe8) = v130;
            uint64_t v131 = runtime_convTstring(*(uint64_t*)v127, *(uint64_t*)v126, (uint64_t)&g_c42c20) /* arguments inferred */;
            *(uint64_t*)v129 = (uint64_t)&g_c42c20;
            *(uint64_t*)(v1 - 0xd8) = v131;
            uint64_t v132;
            uint64_t v133 = fmt_Sprintf(&g_cdc30a, 0xe, v128, 2, 2, &rbx=v132) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x118) = v133;
            *(uint64_t*)(v1 - 0x180) = v132;
            v86 = runtime_growslice(&g_c42c20, 0, 0, 0, 1, &rbx=v134, &rcx=v85) /* arguments inferred */;
            *(uint64_t*)(v86 + 8) = *(uint64_t*)(v1 - 0x180);
            if (g_19d7cc0 != 0) {
                v86 = runtime_gcWriteBarrierDX(v86, &rbx=v134, &rcx=v85) /* arguments inferred */;
            } else {
                *(uint64_t*)v86 = *(uint64_t*)(v1 - 0x118);
            }
            v84 = v134 + 1;
            v82 = *(uint64_t*)v49;
            v83 = __flags_x86_logic_and64(v82, v82);
        } else {
            uint8_t v135;
            struct s_a00560_1 *v136 = (struct s_a00560_1 *)runtime_mapaccess2_fast64(&g_c58b20, g_197e270, v87, v89, &rbx=v135) /* arguments inferred */;
            v137 = v136->field_0;
            if (v135 == 0) {
                uint64_t v138 = v1 - 0x100;
                *(uint128_t*)v138 = unknown_xmm15_a00a00;
                uint64_t v139 = runtime_convT64(*(uint64_t*)v88) /* arguments inferred */;
                *(uint64_t*)v138 = (uint64_t)&g_c42360;
                *(uint64_t*)(v1 - 0xf8) = v139;
                v137 = fmt_Sprintf(&g_cd6fa4, 0xa, v138, 1, 1) /* arguments inferred */;
            }
            uint64_t v140 = v1 - 0x100;
            *(uint128_t*)v140 = unknown_xmm15_a00a00;
            uint64_t v141 = runtime_convTstring(v137) /* arguments inferred */;
            *(uint64_t*)v140 = (uint64_t)&g_c42c20;
            *(uint64_t*)(v1 - 0xf8) = v141;
            uint64_t v142;
            uint64_t v143 = fmt_Sprintf(&g_ce7c29, 0x14, v140, 1, 1, &rbx=v142) /* arguments inferred */;
            uint64_t v144 = v1 - 0x118;
            *(uint64_t*)v144 = v143;
            uint64_t v145 = v1 - 0x180;
            *(uint64_t*)v145 = v142;
            v86 = runtime_growslice(&g_c42c20, 0, 0, 0, 1, &rbx=v146, &rcx=v85) /* arguments inferred */;
            *(uint64_t*)(v86 + 8) = *(uint64_t*)v145;
            if (g_19d7cc0 != 0) {
                v86 = runtime_gcWriteBarrierDX(v86, &rbx=v146, &rcx=v85) /* arguments inferred */;
            } else {
                *(uint64_t*)v86 = *(uint64_t*)v144;
            }
            v84 = v146 + 1;
            v82 = *(uint64_t*)v49;
            v83 = __flags_x86_logic_and64(v82, v82);
        }
        v74 = *(uint64_t*)v81;
        v66 = *(uint64_t **)v80;
    }
    if (__x86_cond_ne(v83)) {
        uint64_t v147 = v1 - 0x140;
        *(uint64_t*)v147 = v86;
        uint64_t v148 = v1 - 0x1b8;
        *(uint64_t*)v148 = v85;
        uint64_t v149 = v1 - 0x1c0;
        *(uint64_t*)v149 = v84;
        uint64_t *v150 = v66 + 0x29 /* 0x148 bytes */;
        uint64_t v151 = v1 - 0x1b0;
        *(uint64_t*)v151 = *v150;
        uint64_t v152 = *(uint64_t*)v82;
        *v150 = v152;
        uint64_t v153 = v66[3];
        uint64_t v154 = tx2_internal_protocol_BuildCashPropUpdate(v153, v152, 0, 0, v153, v82) /* arguments inferred */;
        uint64_t v155;
        uint64_t v157;
        uint64_t v156 = tx2_internal_server___Server__chanWrap(*(uint64_t*)v15, v154, &rbx=v155, &rcx=v157) /* arguments inferred */;
        uint64_t v158 = v1 - 0x148;
        *(uint64_t*)v158 = v156;
        uint64_t v159 = v1 - 0x1d0;
        *(uint64_t*)v159 = v155;
        uint64_t v160 = v1 - 0x1c8;
        *(uint64_t*)v160 = v157;
        uint64_t v161 = v1 - 0xa0;
        *(uint128_t*)v161 = unknown_xmm15_a01042;
        uint64_t v162 = v1 - 0x90;
        *(uint128_t*)v162 = unknown_xmm15_a01042;
        uint64_t v163 = v1 - 0x80;
        *(uint128_t*)v163 = unknown_xmm15_a01042;
        uint64_t v164 = v1 - 0x70;
        *(uint128_t*)v164 = unknown_xmm15_a01042;
        struct s_a00560_6 *v165 = (struct s_a00560_6 *)*(uint64_t*)v80;
        uint64_t v166 = runtime_convTstring(v165->field_50, v165->field_58) /* arguments inferred */;
        *(uint64_t*)v161 = 0xc42c20;
        *(uint64_t*)(v1 - 0x98) = v166;
        uint64_t v167 = runtime_convT64(*(uint64_t*)v151) /* arguments inferred */;
        *(uint64_t*)v162 = 0xc42360;
        *(uint64_t*)(v1 - 0x88) = v167;
        uint64_t v168 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v80 + 0x148)) /* arguments inferred */;
        *(uint64_t*)v163 = 0xc42360;
        *(uint64_t*)(v1 - 0x78) = v168;
        *(uint64_t*)v164 = 0xc42360;
        *(uint64_t*)(v1 - 0x68) = 0x1010100;
        uint64_t v169 = fmt_Sprintf(0xd0fc53, 0x31, v161, 4, 4) /* arguments inferred */;
        uint64_t v170;
        tx2_internal_server___Server__rawSend(*(uint64_t*)v15, *(uint64_t*)v158, *(uint64_t*)v159, *(uint64_t*)v160, *(uint64_t*)(*(uint64_t*)v81 + 0x28), v169, &r8=v170) /* arguments inferred */;
        uint64_t v171 = *(uint64_t*)(*(uint64_t*)v81 + 0xd0);
        if ((int64_t)v171 > 0) {
            uint64_t *v172 = *(uint64_t **)v15;
            uint64_t *v173 = *(uint64_t **)(v172 + 1 /* 8 bytes */);
            if (v173 != 0) {
                uint64_t v174 = tx2_internal_store___Db__SaveCharacterCash(v173[2], v171, *(uint64_t*)(*(uint64_t*)v80 + 0x148), v173, v172, /*?*/ v170) /* arguments inferred */;
                if (v174 != 0) tx2_internal_logg___Logger__Error(*(uint64_t*)(*(uint64_t*)v15), 0xcf78e6, 0x1d, v174) /* arguments inferred */;
            }
        }
        uint64_t v175 = v1 - 0xd0;
        *(uint128_t*)v175 = unknown_xmm15_a01174;
        uint64_t v176 = v1 - 0xc0;
        *(uint128_t*)v176 = unknown_xmm15_a01174;
        uint64_t v177 = v1 - 0xb0;
        *(uint128_t*)v177 = unknown_xmm15_a01174;
        struct s_a00560_7 *v178 = (struct s_a00560_7 *)*(uint64_t*)v80;
        uint64_t v179 = runtime_convTstring(v178->field_50, v178->field_58, v178) /* arguments inferred */;
        *(uint64_t*)v175 = 0xc42c20;
        *(uint64_t*)(v1 - 0xc8) = v179;
        uint64_t v180 = runtime_convT64(*(uint64_t*)v151) /* arguments inferred */;
        *(uint64_t*)v176 = 0xc42360;
        *(uint64_t*)(v1 - 0xb8) = v180;
        uint64_t v181 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v80 + 0x148)) /* arguments inferred */;
        *(uint64_t*)v177 = 0xc42360;
        *(uint64_t*)(v1 - 0xa8) = v181;
        uint64_t v182 = fmt_Sprintf(0xcfbe55, 0x20, v175, 3, 3) /* arguments inferred */;
        tx2_internal_logg___Logger__Info(*(uint64_t*)(*(uint64_t*)v15), v182) /* arguments inferred */;
        uint64_t v183 = v1 - 0xf0;
        *(uint128_t*)v183 = unknown_xmm15_a012c2;
        uint64_t v184 = v1 - 0xe0;
        *(uint128_t*)v184 = unknown_xmm15_a012c2;
        uint64_t v185 = runtime_convT64(*(uint64_t*)v151) /* arguments inferred */;
        *(uint64_t*)v183 = 0xc42360;
        *(uint64_t*)(v1 - 0xe8) = v185;
        uint64_t v186 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v80 + 0x148)) /* arguments inferred */;
        *(uint64_t*)v184 = 0xc42360;
        *(uint64_t*)(v1 - 0xd8) = v186;
        v188 = fmt_Sprintf(0xcdc2fc, 0xe, v183, 2, 2, &rbx=v187) /* arguments inferred */;
        v189 = *(uint64_t*)v149;
        v84 = v189 + 1;
        v85 = *(uint64_t*)v148;
        if (v85 < v84) {
            *(uint64_t*)(v1 - 0x180) = v187;
            *(uint64_t*)(v1 - 0x118) = v188;
            uint64_t v190;
            v86 = runtime_growslice(0xc42c20, *(uint64_t*)v147, v189, v85, v84, &rbx=v190, &rcx=v85) /* arguments inferred */;
            v84 = v190 + 1;
            v187 = *(uint64_t*)(v1 - 0x180);
            v188 = *(uint64_t*)(v1 - 0x118);
            v189 = *(uint64_t*)v149;
        } else {
            v86 = *(uint64_t*)v147;
        }
        uint64_t v191 = v86 + (v189 << 4);
        *(uint64_t*)(v191 + 8) = v187;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrier(v188) /* arguments inferred */;
            v192 = *(uint64_t*)v48;
            v193 = __flags_x86_logic_and64(v192, v192);
        } else {
            *(uint64_t*)v191 = v188;
            v192 = *(uint64_t*)v48;
            v193 = __flags_x86_logic_and64(v192, v192);
        }
        v66 = *(uint64_t **)v80;
        v74 = *(uint64_t*)v81;
    } else {
        v192 = *(uint64_t*)v48;
        v193 = __flags_x86_logic_and64(v192, v192);
    }
    if (!__x86_cond_e(v193)) {
        uint64_t v194 = v1 - 0x188;
        *(uint64_t*)v194 = v85;
        uint64_t v195 = v1 - 0x190;
        *(uint64_t*)v195 = v84;
        uint64_t v196 = v1 - 0x138;
        *(uint64_t*)v196 = v86;
        uint64_t v197 = *(uint64_t*)v192;
        uint64_t *v198 = v66 + 0x5a /* 0x2d0 bytes */;
        uint64_t v199 = *v198;
        if (v199 == v197) {
            if (v192 != 0) {
                *(uint128_t*)(v1 - 0x100) = unknown_xmm15_a00986;
                uint64_t v200 = runtime_convT64(*v198, v74, *v198) /* arguments inferred */;
                *(uint64_t*)(v1 - 0x100) = 0xc42360;
                *(uint64_t*)(v1 - 0xf8) = v200;
                v202 = fmt_Sprintf(0xce7b75, 0x14, v1 - 0x100, 1, 1, &rbx=v201) /* arguments inferred */;
                v203 = *(uint64_t*)v195;
                v84 = v203 + 1;
                if (*(uint64_t*)v194 < v84) {
                    *(uint64_t*)(v1 - 0x180) = v201;
                    *(uint64_t*)(v1 - 0x118) = v202;
                    uint64_t v204;
                    v74 = runtime_growslice(0xc42c20, *(uint64_t*)v196, v203, *(uint64_t*)v194, v84, &rbx=v204) /* arguments inferred */;
                    v84 = v204 + 1;
                    v201 = *(uint64_t*)(v1 - 0x180);
                    v202 = *(uint64_t*)(v1 - 0x118);
                    v203 = *(uint64_t*)v195;
                } else {
                    v74 = *(uint64_t*)v196;
                }
                uint64_t v205 = v74 + (v203 << 4);
                *(uint64_t*)(v205 + 8) = v201;
                if (g_19d7cc0 != 0) {
                    runtime_gcWriteBarrier(v202) /* arguments inferred */;
                } else {
                    *(uint64_t*)v205 = v202;
                }
                v86 = v74;
            }
        } else {
            *(uint64_t*)(v1 - 0x180) = v197;
            uint64_t v206 = v1 - 0x198;
            *(uint64_t*)v206 = v199;
            *v198 = v197;
            if ((int64_t)v197 > 1) {
                v207 = ((int64_t)v197 <= 0x64) ? v197 : 0x64;
                if (v207 >= 0x65) {
                    runtime_panicIndex(v207, v74, 0x65, v207, v86, v192, v197, v199) /* arguments inferred */;
                    __no_fallthrough(); /* inferred after call */
                }
                v208 = *(uint64_t*)(v207 * 8 + 0x13f5380);
            } else {
                v208 = 0;
            }
            v66[0x5b] = v208;
            uint64_t v209 = tx2_internal_protocol_BuildExpPropUpdate(v66[3], v208, 0, 0, v86, v208, v197, v199) /* arguments inferred */;
            uint64_t v210;
            uint64_t v212;
            uint64_t v211 = tx2_internal_server___Server__chanWrap(*(uint64_t*)v15, v209, &rbx=v210, &rcx=v212) /* arguments inferred */;
            uint64_t v213 = v1 - 0x150;
            *(uint64_t*)v213 = v211;
            uint64_t v214 = v1 - 0x1e0;
            *(uint64_t*)v214 = v210;
            *(uint64_t*)v11 = v212;
            uint64_t v215 = *(uint64_t*)(v1 - 0x180);
            v216 = (v215 - 1 < 0x63) ? g_13f56c0[v215] : 0;
            uint64_t v217 = v1 - 0x1e8;
            *(uint64_t*)v217 = v216;
            uint64_t v218 = v1 - 0xa0;
            *(uint128_t*)v218 = unknown_xmm15_a014c9;
            uint64_t v219 = v1 - 0x90;
            *(uint128_t*)v219 = unknown_xmm15_a014c9;
            uint64_t v220 = v1 - 0x80;
            *(uint128_t*)v220 = unknown_xmm15_a014c9;
            uint64_t v221 = v1 - 0x70;
            *(uint128_t*)v221 = unknown_xmm15_a014c9;
            struct s_a00560_8 *v222 = (struct s_a00560_8 *)*(uint64_t*)v80;
            uint64_t v223 = runtime_convTstring(v222->field_50, v222->field_58, v222) /* arguments inferred */;
            *(uint64_t*)v218 = 0xc42c20;
            *(uint64_t*)(v1 - 0x98) = v223;
            uint64_t v224 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v80 + 0x2d8)) /* arguments inferred */;
            *(uint64_t*)v219 = 0xc42360;
            *(uint64_t*)(v1 - 0x88) = v224;
            uint64_t v225 = runtime_convT64(*(uint64_t*)v217) /* arguments inferred */;
            *(uint64_t*)v220 = 0xc42360;
            *(uint64_t*)(v1 - 0x78) = v225;
            *(uint64_t*)v221 = 0xc42360;
            *(uint64_t*)(v1 - 0x68) = 0x100ffa8;
            uint64_t v226 = fmt_Sprintf(0xd21cd8, 0x47, v218, 4, 4) /* arguments inferred */;
            tx2_internal_server___Server__rawSend(*(uint64_t*)v15, *(uint64_t*)v213, *(uint64_t*)v214, *(uint64_t*)v11, *(uint64_t*)(*(uint64_t*)v81 + 0x28), v226) /* arguments inferred */;
            tx2_internal_server___Server__pushLevelCurve(*(uint64_t*)v15, *(uint64_t*)v81, *(uint64_t*)v80, *(uint64_t*)v206, *(uint64_t*)(v1 - 0x180), 0xcdc0da, 0xe) /* arguments inferred */;
            if ((int64_t)*(uint64_t*)(*(uint64_t*)v81 + 0xd0) > 0 && *(uint64_t*)(*(uint64_t*)v15 + 8) != 0) {
                struct s_a00560_9 *v227 = (struct s_a00560_9 *)*(uint64_t*)v80;
                uint64_t v228 = tx2_internal_leveldata_ToLocal(v227->field_2d0, v227->field_2d8, v227) /* arguments inferred */;
                uint64_t *v229 = *(uint64_t **)v81;
                uint64_t v230 = tx2_internal_store___Db__SaveCharacterExp(*(uint64_t*)(*(uint64_t*)(*(uint64_t*)v15 + 8) + 0x10), v229[0x1a], *(uint64_t*)(v1 - 0x180), v228, v229) /* arguments inferred */;
                if (v230 != 0) tx2_internal_logg___Logger__Error(*(uint64_t*)(*(uint64_t*)v15), 0xcf2d86, 0x1a, v230) /* arguments inferred */;
            }
            struct s_a00560_10 *v231 = (struct s_a00560_10 *)*(uint64_t*)v80;
            uint64_t v232 = tx2_internal_leveldata_ToLocal(v231->field_2d0, v231->field_2d8, v231) /* arguments inferred */;
            uint64_t v233 = v1 - 0x1f0;
            *(uint64_t*)v233 = v232;
            uint64_t v234 = v1 - 0x60;
            *(uint64_t*)v19 = v23;
            sub_465630(v232) /* arguments inferred */;
            v23 = *(uint64_t*)v19;
            struct s_a00560_11 *v235 = (struct s_a00560_11 *)*(uint64_t*)v80;
            uint64_t v236 = runtime_convTstring(v235->field_50, v235->field_58, v235) /* arguments inferred */;
            *(uint64_t*)v234 = 0xc42c20;
            *(uint64_t*)(v1 - 0x58) = v236;
            uint64_t v237 = runtime_convT64(*(uint64_t*)v206) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x50) = 0xc42360;
            *(uint64_t*)(v1 - 0x48) = v237;
            uint64_t v238 = runtime_convT64(*(uint64_t*)(v1 - 0x180)) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x40) = 0xc42360;
            *(uint64_t*)(v1 - 0x38) = v238;
            uint64_t v239 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v80 + 0x2d8)) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x30) = 0xc42360;
            *(uint64_t*)(v1 - 0x28) = v239;
            uint64_t v240 = runtime_convT64(*(uint64_t*)v233) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x20) = 0xc42360;
            *(uint64_t*)(v1 - 0x18) = v240;
            uint64_t v241 = fmt_Sprintf(0xd25432, 0x4b, v234, 5, 5) /* arguments inferred */;
            tx2_internal_logg___Logger__Info(*(uint64_t*)(*(uint64_t*)v15), v241) /* arguments inferred */;
            uint64_t v242 = v1 - 0xf0;
            *(uint128_t*)v242 = unknown_xmm15_a01840;
            uint64_t v243 = v1 - 0xe0;
            *(uint128_t*)v243 = unknown_xmm15_a01840;
            uint64_t v244 = runtime_convT64(*(uint64_t*)v206) /* arguments inferred */;
            *(uint64_t*)v242 = 0xc42360;
            *(uint64_t*)(v1 - 0xe8) = v244;
            uint64_t v245 = runtime_convT64(*(uint64_t*)(v1 - 0x180)) /* arguments inferred */;
            *(uint64_t*)v243 = 0xc42360;
            *(uint64_t*)(v1 - 0xd8) = v245;
            v247 = fmt_Sprintf(0xcdc28c, 0xe, v242, 2, 2, &rbx=v246) /* arguments inferred */;
            v248 = *(uint64_t*)v195;
            v84 = v248 + 1;
            if (*(uint64_t*)v194 < v84) {
                *(uint64_t*)(v1 - 0x118) = v247;
                *(uint64_t*)(v1 - 0x180) = v246;
                uint64_t v249;
                v74 = runtime_growslice(0xc42c20, *(uint64_t*)v196, v248, *(uint64_t*)v194, v84, &rbx=v249) /* arguments inferred */;
                v84 = v249 + 1;
                v246 = *(uint64_t*)(v1 - 0x180);
                v247 = *(uint64_t*)(v1 - 0x118);
                v248 = *(uint64_t*)v195;
            } else {
                v74 = *(uint64_t*)v196;
            }
            uint64_t v250 = v74 + (v248 << 4);
            *(uint64_t*)(v250 + 8) = v246;
            if (g_19d7cc0 != 0) {
                runtime_gcWriteBarrier(v247) /* arguments inferred */;
            } else {
                *(uint64_t*)v250 = v247;
            }
            v86 = v74;
        }
    }
    if (v84 != 0) {
        uint64_t v251;
        uint64_t v252 = strings_Join(v86, v84, &rbx=v251) /* arguments inferred */;
        *(uint64_t*)(v1 - 0x118) = v252;
        *(uint64_t*)(v1 - 0x180) = v251;
        *(uint128_t*)(v1 - 0xf0) = unknown_xmm15_a01b1a;
        *(uint128_t*)(v1 - 0xe0) = unknown_xmm15_a01b1a;
        struct s_a00560_12 *v253 = (struct s_a00560_12 *)*(uint64_t*)v80;
        uint64_t v254 = runtime_convTstring(v253->field_50, v253->field_58) /* arguments inferred */;
        *(uint64_t*)(v1 - 0xf0) = 0xc42c20;
        *(uint64_t*)(v1 - 0xe8) = v254;
        uint64_t v255 = runtime_convTstring(*(uint64_t*)(v1 - 0x118), *(uint64_t*)(v1 - 0x180)) /* arguments inferred */;
        *(uint64_t*)(v1 - 0xe0) = 0xc42c20;
        *(uint64_t*)(v1 - 0xd8) = v255;
        uint64_t v256 = fmt_Sprintf(0xcd373b, 7, v1 - 0xf0, 2, 2) /* arguments inferred */;
        *(uint128_t*)v17 = unknown_xmm15_a01bc0;
        *(uint64_t*)v19 = v23;
        uint64_t v257;
        uint64_t v258 = sub_46562b(v256, &rbx=v257) /* arguments inferred */;
        *(uint8_t*)v17 = 1;
        struct s_a00560_13 *v259 = (struct s_a00560_13 *)*(uint64_t*)v80;
        uint64_t v260 = v259->field_58;
        *(uint64_t*)(v1 + 0x38) = v259->field_50;
        *(uint64_t*)(v1 + 0x40) = v260;
        *(uint64_t*)v18 = v258;
        *(uint64_t*)(v1 + 0x18) = v257;
        *(uint8_t*)v16 = 0;
        ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v14))(v258) /* arguments inferred */;
        return;
    }
    uint64_t v262;
    uint64_t v261 = tx2_internal_server___Server__gmOnlineNames(*(uint64_t*)v15, v74, &rcx=v262) /* arguments inferred */;
    *(uint128_t*)v17 = unknown_xmm15_a01a84;
    *(uint64_t*)v19 = v23;
    uint64_t v263;
    uint64_t v264 = sub_46562b(v261, &rbx=v263) /* arguments inferred */;
    *(uint64_t*)v18 = 0xd25a59;
    *(uint64_t*)(v1 + 0x18) = 0x4b;
    *(uint64_t*)(v1 + 0x58) = v264;
    *(uint64_t*)(v1 + 0x60) = v263;
    *(uint64_t*)(v1 + 0x68) = v262;
    *(uint8_t*)v16 = 0;
    ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v14))(v264) /* arguments inferred */;
}
