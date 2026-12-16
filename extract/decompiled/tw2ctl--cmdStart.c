struct s_5241e0_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_5241e0_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_5241e0_3 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_5241e0_4 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_5241e0_5 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 52 calls with inferred arguments; the return value is not shown: every call in the image (2 sites) overwrites the result registers before reading them
void main_cmdStart(uint64_t *rax, uint64_t rbx, uint64_t rcx) {
    extern uint32_t g_6bb370;
    extern uint64_t g_664f30;
    uint8_t v25, v40;
    uint64_t v8, v13, v14, v15, v48, v53, v73, v83, v84, v85, v94, v95, v97, v98, v104, v111;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t *v5 = rax;
    uint64_t v6 = rcx;
    uint128_t v7 = xmm15;
    while (true) {
        v8 = v1 - 0x1f0;
        if (v8 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = (uint64_t)v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t **)(unknown_rsp_524da0 + 8);
        v4 = *(uint64_t*)(unknown_rsp_524da0 + 0x10);
        v6 = *(uint64_t*)(unknown_rsp_524da0 + 0x18);
        v1 = unknown_rsp_524da0;
        v2 = unknown_r14_524da0;
        v3 = unknown_rbp_524da0;
        v7 = unknown_xmm15_524da0;
    }
    uint64_t v9 = v1 - 8;
    *(uint64_t*)v9 = v3;
    uint64_t v10 = v1 + 0x10;
    *(uint64_t*)v10 = v4;
    uint64_t v11 = v5[5];
    uint64_t v12 = v5[4];
    if (v11 == 0) {
        v13 = 0;
        v14 = v1 - 0x168;
        *(uint128_t*)v14 = v7;
        v15 = runtime_convT64(v13) /* arguments inferred */;
        *(uint64_t*)v14 = (uint64_t)&g_536b20;
        *(uint64_t*)(v1 - 0x160) = v15;
        fmt_Fprintf(&g_597538, g_664f30, &g_56e0f2, 0x96, v14, 1, 1) /* arguments inferred */;
        return;
    }
    uint64_t v16 = v1 + 8;
    *(uint64_t*)v16 = (uint64_t)v5;
    *(uint64_t*)v10 = v4;
    uint64_t v17 = v1 + 0x18;
    *(uint64_t*)v17 = v6;
    uint64_t v18 = v1 - 0x1c8;
    *(uint64_t*)v18 = v11;
    uint64_t v19 = 0;
    v13 = 0;
    while (true) {
        uint64_t v20 = v1 - 0x1d0;
        *(uint64_t*)v20 = v19;
        uint64_t v21 = v1 - 0x180;
        *(uint64_t*)v21 = v12;
        uint64_t v22 = v1 - 0x208;
        *(uint64_t*)v22 = v13;
        uint64_t v23 = v1 - 0x58;
        uint64_t v24 = v1 - 0x280;
        *(uint64_t*)v24 = v9;
        v5 = (uint64_t *)sub_46239a(v5) /* arguments inferred */;
        v9 = *(uint64_t*)v24;
        if (v6 == 0) {
            v25 = 0;
        } else if (v6 == *(uint64_t*)(v1 - 0x50)) {
            v25 = runtime_memequal(*(uint64_t*)v23) /* arguments inferred */ ^ 1;
            v6 = *(uint64_t*)v17;
            v11 = *(uint64_t*)v18;
            v12 = *(uint64_t*)v21;
            v13 = *(uint64_t*)v22;
            v19 = *(uint64_t*)v20;
            v5 = *(uint64_t **)v16;
        } else {
            v25 = 1;
        }
        if (v25 == 0) {
            uint64_t v26 = v1 - 0xf8;
            *(uint128_t*)v26 = unknown_xmm15_5242ea;
            uint64_t v27 = v1 - 0xe8;
            *(uint128_t*)v27 = unknown_xmm15_5242ea;
            uint64_t v28 = v5[1];
            *(uint64_t*)v26 = *v5;
            uint64_t v29 = v1 - 0xf0;
            *(uint64_t*)v29 = v28;
            uint64_t v30 = v1 - 0x48;
            uint64_t v31 = v1 - 0x40;
            *(uint64_t*)v27 = *(uint64_t*)v30;
            uint64_t v32 = v1 - 0xe0;
            *(uint64_t*)v32 = *(uint64_t*)v31;
            uint64_t v33;
            uint64_t v35;
            uint64_t v34 = path_filepath_Join(v26, 2, 2, &rbx=v33, &rcx=v35) /* arguments inferred */;
            uint64_t v36 = v1 - 0x1b0;
            *(uint64_t*)v36 = v34;
            uint64_t v37 = v1 - 0x1f8;
            *(uint64_t*)v37 = v33;
            uint64_t v39;
            uint64_t v38 = os_Stat(v34, /*?*/ v33, /*?*/ v35, &rcx=v39) /* arguments inferred */;
            if (v39 == 0) {
                v40 = ((uint64_t (*)())*(uint64_t*)(v38 + 0x18))(/* unknown arguments */);
            } else {
                v40 = 1;
            }
            if (v40 == 0) {
                struct s_5241e0_1 *v41 = (struct s_5241e0_1 *)*(uint64_t*)v16;
                uint64_t v42 = v1 - 0x50;
                uint64_t v43;
                uint64_t v45;
                uint64_t v46;
                uint64_t v44 = main_readPID(v41->field_0, v41->field_8, *(uint64_t*)v23, *(uint64_t*)v42, &rbx=v43, &rcx=v45, &rdi=v46) /* arguments inferred */;
                uint64_t v47 = v1 - 0x200;
                *(uint64_t*)v47 = v44;
                if ((uint8_t)v43 != 0) {
                    v48 = (uint32_t)main_processAlive(v44, /*?*/ v43, /*?*/ v45, /*?*/ v46) /* arguments inferred */;
                } else {
                    v48 = 0;
                }
                if ((uint8_t)v48 == 0) {
                    *(uint128_t*)v26 = unknown_xmm15_5244e9;
                    *(uint128_t*)v27 = unknown_xmm15_5244e9;
                    struct s_5241e0_2 *v49 = (struct s_5241e0_2 *)*(uint64_t*)v16;
                    uint64_t v50 = v49->field_8;
                    *(uint64_t*)v26 = v49->field_0;
                    *(uint64_t*)v29 = v50;
                    *(uint64_t*)v27 = (uint64_t)&g_55db76;
                    *(uint64_t*)v32 = 3;
                    uint64_t v51 = path_filepath_Join(v26, 2, 2, v50, (uint64_t)&g_55db76) /* arguments inferred */;
                    uint64_t v52;
                    v53 = os_MkdirAll(v51, &rbx=v52) /* arguments inferred */;
                    bool v54 = v53 == 0;
                    if (!v54) {
                        uint64_t v55 = v1 - 0x178;
                        *(uint128_t*)v55 = unknown_xmm15_52464a;
                        if (!v54) v53 = *(uint64_t*)(v53 + 8);
                        *(uint64_t*)v55 = v53;
                        *(uint64_t*)(v1 - 0x170) = v52;
                        main_fatal(&g_566326, 0x18, v55, 1, 1) /* arguments inferred */;
                    }
                    uint64_t v56 = v1 - 0xb8;
                    *(uint128_t*)v56 = unknown_xmm15_52464a;
                    uint64_t v57 = v1 - 0xa8;
                    *(uint128_t*)v57 = unknown_xmm15_52464a;
                    uint64_t v58 = v1 - 0x98;
                    *(uint128_t*)v58 = unknown_xmm15_52464a;
                    struct s_5241e0_3 *v59 = (struct s_5241e0_3 *)*(uint64_t*)v16;
                    uint64_t v60 = v59->field_8;
                    *(uint64_t*)v56 = v59->field_0;
                    *(uint64_t*)(v1 - 0xb0) = v60;
                    *(uint64_t*)v57 = (uint64_t)&g_55db76;
                    *(uint64_t*)(v1 - 0xa0) = 3;
                    uint64_t v61;
                    uint64_t v62 = runtime_concatstring2(0, *(uint64_t*)v23, *(uint64_t*)v42, &g_55fce0, 0xc, (uint64_t)&g_55db76, v60, &rbx=v61) /* arguments inferred */;
                    *(uint64_t*)v58 = v62;
                    *(uint64_t*)(v1 - 0x90) = v61;
                    uint64_t v63 = path_filepath_Join(v56, 3, 3) /* arguments inferred */;
                    uint64_t v64;
                    uint64_t v66;
                    uint64_t v65 = os_OpenFile(v63, &rbx=v64, &rcx=v66) /* arguments inferred */;
                    uint64_t v67 = v1 - 0x1b8;
                    *(uint64_t*)v67 = v65;
                    if (v64 != 0) {
                        uint64_t v68 = v1 - 0x1a0;
                        *(uint64_t*)v68 = v66;
                        uint64_t v69 = v1 - 0x1e8;
                        *(uint64_t*)v69 = v64;
                        uint64_t v70 = v1 - 0x118;
                        *(uint128_t*)v70 = unknown_xmm15_524740;
                        uint64_t v71 = v1 - 0x108;
                        *(uint128_t*)v71 = unknown_xmm15_524740;
                        uint64_t v72 = runtime_convTstring(*(uint64_t*)v23, *(uint64_t*)v42) /* arguments inferred */;
                        *(uint64_t*)v70 = (uint64_t)&g_537260;
                        *(uint64_t*)(v1 - 0x110) = v72;
                        v73 = *(uint64_t*)v69;
                        if (v73 != 0) v73 = *(uint64_t*)(v73 + 8);
                        *(uint64_t*)v71 = v73;
                        *(uint64_t*)(v1 - 0x100) = *(uint64_t*)v68;
                        main_fatal(&g_569553, 0x22, v70, 2, 2) /* arguments inferred */;
                    }
                    uint64_t v74 = v1 - 0x38;
                    uint64_t v75 = v1 - 0x30;
                    uint64_t v76 = v1 - 0x28;
                    uint64_t v77 = os_exec_Command(*(uint64_t*)v36, *(uint64_t*)v37, *(uint64_t*)v74, *(uint64_t*)v75, *(uint64_t*)v76) /* arguments inferred */;
                    uint64_t v78 = v1 - 0x198;
                    *(uint64_t*)v78 = v77;
                    *(uint128_t*)v26 = unknown_xmm15_524818;
                    *(uint128_t*)v27 = unknown_xmm15_524818;
                    struct s_5241e0_4 *v79 = (struct s_5241e0_4 *)*(uint64_t*)v16;
                    uint64_t v80 = v79->field_8;
                    *(uint64_t*)v26 = v79->field_0;
                    *(uint64_t*)v29 = v80;
                    *(uint64_t*)v27 = (uint64_t)&g_55db34;
                    *(uint64_t*)v32 = 3;
                    uint64_t v81;
                    uint64_t v82 = path_filepath_Join(v26, 2, 2, &rbx=v81) /* arguments inferred */;
                    v83 = *(uint64_t*)v78;
                    *(uint64_t*)(v83 + 0x48) = v81;
                    if (g_6bb370 != 0) {
                        runtime_gcWriteBarrier(v82) /* arguments inferred */;
                    } else {
                        *(uint64_t*)(v83 + 0x40) = v82;
                    }
                    *(uint64_t*)(v83 + 0x60) = (uint64_t)&g_597538;
                    if (g_6bb370 != 0) {
                        v84 = runtime_gcWriteBarrierCX((uint64_t)&g_597538, &rcx=v85) /* arguments inferred */;
                        v83 = unknown_rdx_5248d9;
                    } else {
                        v85 = *(uint64_t*)v67;
                        *(uint64_t*)(v83 + 0x68) = v85;
                        v84 = (uint64_t)&g_597538;
                    }
                    *(uint64_t*)(v83 + 0x70) = v84;
                    if (g_6bb370 != 0) {
                        v84 = runtime_gcWriteBarrierCX(v84) /* arguments inferred */;
                        v83 = unknown_rdx_5248f5;
                    } else {
                        *(uint64_t*)(v83 + 0x78) = v85;
                    }
                    *(uint64_t*)(v83 + 0x50) = 0;
                    if (g_6bb370 != 0) {
                        v84 = runtime_gcWriteBarrierBX(v84, 0) /* arguments inferred */;
                    } else {
                        *(uint64_t*)(v83 + 0x58) = 0;
                    }
                    uint64_t v86;
                    uint64_t v88;
                    uint64_t v87 = syscall_Environ(v84, &rbx=v86, &rcx=v88) /* arguments inferred */;
                    uint64_t v89 = v1 - 0x1c0;
                    *(uint64_t*)v89 = v87;
                    uint64_t v90 = v1 - 0x218;
                    *(uint64_t*)v90 = v86;
                    uint64_t v91 = v1 - 0x210;
                    *(uint64_t*)v91 = v88;
                    *(uint64_t*)v24 = v9;
                    sub_46239a(v87) /* arguments inferred */;
                    v9 = *(uint64_t*)v24;
                    uint64_t v92;
                    uint64_t v93 = main_svcEnv(*(uint64_t*)v16, &rbx=v92) /* arguments inferred */;
                    v94 = *(uint64_t*)v90;
                    v95 = v94 + v92;
                    uint64_t v96 = v1 - 0x1d8;
                    *(uint64_t*)v96 = v95;
                    v97 = *(uint64_t*)v91;
                    if (v97 < v95) {
                        *(uint64_t*)(v1 - 0x1e0) = v92;
                        *(uint64_t*)(v1 - 0x188) = v93;
                        v98 = runtime_growslice(&g_537260, *(uint64_t*)v89, v94, v97, v95, &rcx=v97) /* arguments inferred */;
                        v95 = *(uint64_t*)v96;
                        v94 = *(uint64_t*)v90;
                    } else {
                        v98 = *(uint64_t*)v89;
                    }
                    if (v94 > v95) {
                        runtime_panicSliceB(v94) /* arguments inferred */;
                        __no_fallthrough(); /* inferred after call */
                    }
                    uint64_t v99 = v1 - 0x188;
                    *(uint64_t*)v99 = v98;
                    uint64_t v100 = v1 - 0x1e0;
                    *(uint64_t*)v100 = v97;
                    uint64_t v101 = runtime_typedslicecopy(&g_537260, ((v94 << 4) & (uint64_t)((int64_t)(v94 - v97) >> 63)) + v98) /* arguments inferred */;
                    uint64_t *v102 = *(uint64_t **)v78;
                    v102[6] = *(uint64_t*)v96;
                    v102[7] = *(uint64_t*)v100;
                    if (g_6bb370 != 0) {
                        runtime_gcWriteBarrierCX(v101) /* arguments inferred */;
                    } else {
                        v102[5] = *(uint64_t*)v99;
                    }
                    uint64_t v103 = runtime_newobject(&g_5546c0) /* arguments inferred */;
                    *(uint32_t*)(v103 + 0x18) = 0x200;
                    if (g_6bb370 != 0) {
                        v104 = *(uint64_t*)v78;
                        runtime_gcWriteBarrier(v103) /* arguments inferred */;
                    } else {
                        v104 = *(uint64_t*)v78;
                        *(uint64_t*)(v104 + 0x98) = v103;
                    }
                    uint64_t v105;
                    uint64_t v106 = os_exec___Cmd__Start(v104, &rbx=v105) /* arguments inferred */;
                    if (v106 != 0) {
                        uint64_t v107 = v1 - 0x1a8;
                        *(uint64_t*)v107 = v105;
                        *(uint64_t*)v8 = v106;
                        uint64_t v108 = v1 - 0xd8;
                        *(uint128_t*)v108 = unknown_xmm15_524aaa;
                        uint64_t v109 = v1 - 0xc8;
                        *(uint128_t*)v109 = unknown_xmm15_524aaa;
                        uint64_t v110 = runtime_convTstring(*(uint64_t*)v23, *(uint64_t*)v42) /* arguments inferred */;
                        *(uint64_t*)v108 = (uint64_t)&g_537260;
                        *(uint64_t*)(v1 - 0xd0) = v110;
                        v111 = *(uint64_t*)v8;
                        if (v111 != 0) v111 = *(uint64_t*)(v111 + 8);
                        *(uint64_t*)v109 = v111;
                        *(uint64_t*)(v1 - 0xc0) = *(uint64_t*)v107;
                        uint64_t v112;
                        uint64_t v114;
                        uint64_t v116;
                        uint64_t v115;
                        uint64_t v113;
                        uint64_t v117;
                        fmt_Fprintf(&g_597538, g_664f30, &g_567898, 0x1d, v108, 2, 2, &rbx=v112, &rcx=v114, &rdi=v116, &rsi=v115, &r8=v113, &r9=v117) /* arguments inferred */;
                        uint64_t *v118 = *(uint64_t **)v67;
                        if (v118 != 0) os___file__close(*v118, /*?*/ v112, /*?*/ v114, /*?*/ v116, /*?*/ v115, /*?*/ v113, /*?*/ v117) /* arguments inferred */;
                        v5 = *(uint64_t **)v16;
                        v6 = *(uint64_t*)v17;
                        v11 = *(uint64_t*)v18;
                        v12 = *(uint64_t*)v21;
                        v19 = *(uint64_t*)v20;
                        v13 = *(uint64_t*)v22;
                    } else {
                        uint64_t *v119 = *(uint64_t **)v67;
                        if (v119 != 0) os___file__close(*v119) /* arguments inferred */;
                        uint64_t *v120 = *(uint64_t **)(*(uint64_t*)v78 + 0xa0);
                        struct s_5241e0_5 *v121 = (struct s_5241e0_5 *)*(uint64_t*)v16;
                        main_writePID(v121->field_0, v121->field_8, *(uint64_t*)v23, *(uint64_t*)v42, *v120, v120, v121) /* arguments inferred */;
                        uint64_t v122;
                        uint64_t v123 = strings_Join(*(uint64_t*)v74, *(uint64_t*)v75, *(uint64_t*)v76, &g_55d7a8, 1, &rbx=v122) /* arguments inferred */;
                        uint64_t v124 = v1 - 0x190;
                        *(uint64_t*)v124 = v123;
                        *(uint64_t*)v96 = v122;
                        uint64_t v125 = v1 - 0x88;
                        *(uint128_t*)v125 = unknown_xmm15_524b29;
                        uint64_t v126 = v1 - 0x78;
                        *(uint128_t*)v126 = unknown_xmm15_524b29;
                        uint64_t v127 = v1 - 0x68;
                        *(uint128_t*)v127 = unknown_xmm15_524b29;
                        uint64_t v128 = runtime_convTstring(*(uint64_t*)v23, *(uint64_t*)v42) /* arguments inferred */;
                        *(uint64_t*)v125 = (uint64_t)&g_537260;
                        *(uint64_t*)(v1 - 0x80) = v128;
                        uint64_t v129 = runtime_convT64(*(uint64_t*)(*(uint64_t*)(*(uint64_t*)v78 + 0xa0))) /* arguments inferred */;
                        *(uint64_t*)v126 = (uint64_t)&g_536b20;
                        *(uint64_t*)(v1 - 0x70) = v129;
                        uint64_t v130 = runtime_convTstring(*(uint64_t*)v124, *(uint64_t*)v96) /* arguments inferred */;
                        *(uint64_t*)v127 = (uint64_t)&g_537260;
                        *(uint64_t*)(v1 - 0x60) = v130;
                        fmt_Fprintf(&g_597538, g_664f30, &g_5654ff, 0x17, v125, 3, 3) /* arguments inferred */;
                        os___Process__release(*(uint64_t*)(*(uint64_t*)v78 + 0xa0)) /* arguments inferred */;
                        time_Sleep(0x17d78400) /* arguments inferred */;
                        v13 = *(uint64_t*)v22 + 1;
                        v5 = *(uint64_t **)v16;
                        v6 = *(uint64_t*)v17;
                        v11 = *(uint64_t*)v18;
                        v12 = *(uint64_t*)v21;
                        v19 = *(uint64_t*)v20;
                    }
                } else {
                    uint64_t v131 = v1 - 0x158;
                    *(uint128_t*)v131 = unknown_xmm15_5244e9;
                    uint64_t v132 = v1 - 0x148;
                    *(uint128_t*)v132 = unknown_xmm15_5244e9;
                    uint64_t v133 = runtime_convTstring(*(uint64_t*)v23, *(uint64_t*)v42, v48) /* arguments inferred */;
                    *(uint64_t*)v131 = (uint64_t)&g_537260;
                    *(uint64_t*)(v1 - 0x150) = v133;
                    uint64_t v134 = runtime_convT64(*(uint64_t*)v47) /* arguments inferred */;
                    *(uint64_t*)v132 = (uint64_t)&g_536b20;
                    *(uint64_t*)(v1 - 0x140) = v134;
                    fmt_Fprintf(&g_597538, g_664f30, &g_56b281, 0x2c, v131, 2, 2) /* arguments inferred */;
                    v5 = *(uint64_t **)v16;
                    v6 = *(uint64_t*)v17;
                    v11 = *(uint64_t*)v18;
                    v12 = *(uint64_t*)v21;
                    v19 = *(uint64_t*)v20;
                    v13 = *(uint64_t*)v22;
                }
            } else {
                uint64_t v135 = v1 - 0x138;
                *(uint128_t*)v135 = unknown_xmm15_5243d4;
                uint64_t v136 = v1 - 0x128;
                *(uint128_t*)v136 = unknown_xmm15_5243d4;
                uint64_t v137 = runtime_convTstring(*(uint64_t*)v23, *(uint64_t*)(v1 - 0x50)) /* arguments inferred */;
                *(uint64_t*)v135 = (uint64_t)&g_537260;
                *(uint64_t*)(v1 - 0x130) = v137;
                uint64_t v138 = runtime_convTstring(*(uint64_t*)v30, *(uint64_t*)v31, (uint64_t)&g_537260) /* arguments inferred */;
                *(uint64_t*)v136 = (uint64_t)&g_537260;
                *(uint64_t*)(v1 - 0x120) = v138;
                fmt_Fprintf(&g_597538, g_664f30, &g_568cb6, 0x21, v135, 2, 2) /* arguments inferred */;
                v5 = *(uint64_t **)v16;
                v6 = *(uint64_t*)v17;
                v11 = *(uint64_t*)v18;
                v12 = *(uint64_t*)v21;
                v19 = *(uint64_t*)v20;
                v13 = *(uint64_t*)v22;
            }
        }
        v19 = v19 + 1;
        if ((int64_t)v11 <= (int64_t)v19) {
            v7 = unknown_xmm15_5242ea;
            v14 = v1 - 0x168;
            *(uint128_t*)v14 = v7;
            v15 = runtime_convT64(v13) /* arguments inferred */;
            *(uint64_t*)v14 = (uint64_t)&g_536b20;
            *(uint64_t*)(v1 - 0x160) = v15;
            fmt_Fprintf(&g_597538, g_664f30, &g_56e0f2, 0x96, v14, 1, 1) /* arguments inferred */;
            return;
        }
        v12 = v12 + 0x50;
    }
}
