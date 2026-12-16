struct s_8c45a0_1 {
    uint8_t pad_0[0x10];
    uint64_t field_10;
    uint64_t field_18;
};
struct s_8c45a0_2 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
struct s_8c45a0_3 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c45a0_4 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c45a0_5 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
struct s_8c45a0_6 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c45a0_7 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c45a0_8 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c45a0_9 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c45a0_10 {
    uint64_t field_0;
    struct s_8c45a0_11 *field_8;
};
struct s_8c45a0_11 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c45a0_12 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c45a0_13 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c45a0_14 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c45a0_15 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c45a0_16 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 98 calls with inferred arguments
uint64_t main___gmServer__mux_func12(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint32_t g_e0ff30;
    uint8_t v152;
    uint32_t v70, v205;
    uint64_t v9, v41, v42, v44, v45, v46, v47, v56, v57, v65, v66, v67, v69, v72, v73, v100, v101, v102, v103, v104, v105, v106, v117, v118, v119, v120, v170, v174, v175, v177, v190, v191, v194, v195, v196, v214, v220, v221, v225, v226, v227, v228, v263, v264, v274, v282, v301;
    uint128_t v157, v161, v165, v243, v247, v251;
    flags_t v297;
    struct s_8c45a0_2 *v71;
    struct s_8c45a0_6 *v153;
    uint64_t *v116;
    uint8_t *v154;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    uint64_t v6 = rdx;
    uint64_t v7 = rcx;
    uint64_t v8 = mxcsr;
    while (true) {
        v9 = v1 - 0x410;
        if (v9 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v7;
        runtime_morestack(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_8c5f11 + 8);
        v4 = *(uint64_t*)(unknown_rsp_8c5f11 + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_8c5f11 + 0x18);
        v1 = unknown_rsp_8c5f11;
        v2 = unknown_r14_8c5f11;
        v3 = unknown_rbp_8c5f11;
        v6 = unknown_rdx_8c5f11;
        v8 = unknown_mxcsr_8c5f11;
    }
    uint64_t v10 = v1 - 0x490;
    uint64_t v11 = v1 - 8;
    *(uint64_t*)v11 = v3;
    uint64_t v12 = v1 + 0x10;
    *(uint64_t*)v12 = v4;
    uint64_t v13 = v1 + 8;
    *(uint64_t*)v13 = v5;
    uint64_t v14 = *(uint64_t*)(v6 + 0x10);
    uint64_t v15 = v1 - 0x2d0;
    *(uint64_t*)v15 = v14;
    uint64_t v16 = *(uint64_t*)(v6 + 0x18);
    uint64_t v17 = v1 - 0x2e0;
    *(uint64_t*)v17 = v16;
    uint64_t v18 = *(uint64_t*)(*(uint64_t*)(v6 + 8));
    uint64_t v19;
    uint64_t v22;
    uint8_t v21;
    uint64_t v20 = ((uint64_t (*)())v18)(v7, v4, v7, v16, v14, v18, &rbx=v19, &rcx=v22, &rdi=v21) /* arguments inferred */;
    if (v21 == 0) {
        uint64_t v23 = fmt_Errorf(0x95cd70, 0x15, 0, 0, 0) /* arguments inferred */;
        return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v15))(*(uint64_t*)v13, *(uint64_t*)v12, v23) /* arguments inferred */;
    }
    uint64_t v24 = v1 - 0x368;
    *(uint64_t*)v24 = v19;
    uint64_t v25 = v1 - 0x2c8;
    *(uint64_t*)v25 = v20;
    uint64_t v26 = v1 - 0x360;
    *(uint64_t*)v26 = v22;
    uint64_t v27 = runtime_newobject(&g_90ea80) /* arguments inferred */;
    uint64_t v28 = v1 - 0x280;
    *(uint64_t*)v28 = v27;
    uint64_t v29;
    uint64_t v30 = encoding_json_Unmarshal(*(uint64_t*)v25, *(uint64_t*)v24, *(uint64_t*)v26, &g_8e5b80, v27, &rbx=v29) /* arguments inferred */;
    if (v30 != 0) {
        *(uint128_t*)(v1 - 0x270) = unknown_xmm15_8c4657;
        if (v30 != 0) v30 = *(uint64_t*)(v30 + 8);
        *(uint64_t*)(v1 - 0x270) = v30;
        *(uint64_t*)(v1 - 0x268) = v29;
        uint64_t v31 = fmt_Errorf(0x9679c1, 0x20, v1 - 0x270, 1, 1) /* arguments inferred */;
        return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v15))(*(uint64_t*)v13, *(uint64_t*)v12, v31) /* arguments inferred */;
    }
    if (*(uint64_t*)(*(uint64_t*)v28 + 0x18) == 0) {
        uint64_t v32 = fmt_Errorf(0x95821d, 0x12, 0, 0, 0) /* arguments inferred */;
        return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v15))(*(uint64_t*)v13, *(uint64_t*)v12, v32) /* arguments inferred */;
    }
    uint64_t v33 = v1 - 0x1c8;
    *(uint128_t*)v33 = unknown_xmm15_8c4657;
    uint64_t v34 = v1 - 0x1b8;
    *(uint128_t*)v34 = unknown_xmm15_8c4657;
    *(uint128_t*)(v1 - 0x1a8) = unknown_xmm15_8c4657;
    uint64_t v35 = v1 - 0xf8;
    uint64_t v36 = v1 - 0x4a0;
    *(uint64_t*)v36 = v11;
    sub_463618(v30) /* arguments inferred */;
    uint64_t v37 = *(uint64_t*)v36;
    *(uint64_t*)v34 = v35;
    *(uint32_t*)(v1 - 0x1bc) = runtime_fastrand(v35) /* arguments inferred */;
    struct s_8c45a0_1 *v38 = (struct s_8c45a0_1 *)*(uint64_t*)v28;
    uint64_t v39 = v38->field_18;
    uint64_t v40 = v38->field_10;
    if (v39 == 0) {
        v41 = 0;
        v42 = 0;
    } else {
        uint64_t v43 = v1 - 0x338;
        *(uint64_t*)v43 = v39;
        v44 = 0;
        v45 = 0;
        v46 = 0;
        v47 = 0;
        while (true) {
            uint32_t v48 = *(uint32_t*)(v40 + 8);
            uint32_t *v49 = *(uint32_t **)v40;
            if (v49 == 0) {
                uint64_t v50 = v1 - 0x270;
                *(uint128_t*)v50 = unknown_xmm15_8c46c6;
                uint64_t v51 = runtime_convT64(v44 + 1, v44, v39, v46, v45, v47, v48, v49) /* arguments inferred */;
                *(uint64_t*)v50 = (uint64_t)&g_8eba80;
                *(uint64_t*)(v1 - 0x268) = v51;
                uint64_t v52 = fmt_Errorf(&g_972feb, 0x52, v50, 1, 1) /* arguments inferred */;
                return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v15))(*(uint64_t*)v13, *(uint64_t*)v12, v52) /* arguments inferred */;
            }
            uint64_t v53 = v1 - 0x3b8;
            *(uint64_t*)v53 = v44;
            uint64_t v54 = v1 - 0x2b8;
            *(uint64_t*)v54 = v40;
            uint64_t v55 = v1 - 0x3c0;
            *(uint64_t*)v55 = v45;
            v56 = v1 - 0x3c8;
            *(uint64_t*)v56 = v46;
            v57 = v1 - 0x2f8;
            *(uint64_t*)v57 = v47;
            uint64_t v58 = v1 - 0x428;
            *(uint32_t*)v58 = v48;
            uint32_t v59 = *v49;
            uint64_t v60 = v1 - 0x42c;
            *(uint32_t*)v60 = v59;
            uint8_t v61;
            uint64_t v62;
            uint64_t v63;
            uint64_t v64;
            runtime_mapaccess2_fast32(&g_8fdfc0, v33, v59, v46, v45, v47, v48, v49, &rbx=v61, &r8=v62, &r9=v63, &r10=v64) /* arguments inferred */;
            if (v61 == 0) {
                v65 = *(uint64_t*)v56;
                v66 = v65 + 1;
                v67 = *(uint64_t*)v55;
                if (v67 < v66) {
                    uint64_t v68;
                    v69 = runtime_growslice(&g_8ec4c0, *(uint64_t*)v57, v65, v67, v66, /*?*/ v62, /*?*/ v63, /*?*/ v64, &rbx=v68, &rcx=v67) /* arguments inferred */;
                    v66 = v68 + 1;
                    v65 = *(uint64_t*)v56;
                } else {
                    v69 = *(uint64_t*)v57;
                }
                v70 = *(uint32_t*)v60;
                *(uint32_t*)(v69 + v65 * 4) = *(uint32_t*)v60;
            } else {
                v70 = *(uint32_t*)v60;
                v66 = *(uint64_t*)v56;
                v69 = *(uint64_t*)v57;
                v67 = *(uint64_t*)v55;
            }
            *(uint64_t*)v55 = v67;
            *(uint64_t*)v56 = v66;
            *(uint64_t*)v57 = v69;
            v71 = (struct s_8c45a0_2 *)runtime_mapassign_fast32(&g_8fdfc0, v33, v70) /* arguments inferred */;
            v72 = v71->field_8;
            v73 = v71->field_0;
            uint64_t v74 = v71->field_10;
            uint64_t v75 = v72 + 1;
            if (v74 < v75) {
                uint64_t v76 = v1 - 0x2c0;
                *(uint64_t*)v76 = (uint64_t)v71;
                uint64_t v77;
                v73 = runtime_growslice(&g_8ebb00, v73, v72, v74, v75, &rbx=v72, &rcx=v77) /* arguments inferred */;
                v71 = (struct s_8c45a0_2 *)*(uint64_t*)v76;
                v71->field_10 = v77;
                if (g_e0ff30 != 0) {
                    runtime_gcWriteBarrier(v73) /* arguments inferred */;
                } else {
                    v71->field_0 = v73;
                }
            }
            v71->field_8 = v72 + 1;
            *(uint32_t*)(v73 + v72 * 4) = *(uint32_t*)v58;
            v44 = *(uint64_t*)v53 + 1;
            v39 = *(uint64_t*)v43;
            if ((int64_t)v39 <= (int64_t)v44) break;
            v40 = *(uint64_t*)v54 + 0x10;
            v45 = *(uint64_t*)v55;
            v46 = *(uint64_t*)v56;
            v47 = *(uint64_t*)v57;
        }
        v42 = *(uint64_t*)v56;
        v41 = *(uint64_t*)v57;
    }
    uint64_t v78 = v1 - 0x2f8;
    *(uint64_t*)v78 = v41;
    uint64_t v79 = v1 - 0x3c8;
    *(uint64_t*)v79 = v42;
    uint64_t v80 = runtime_newobject(&g_8fd7e0) /* arguments inferred */;
    uint64_t v81 = v1 - 0x278;
    *(uint64_t*)v81 = v80;
    uint64_t v82;
    uint64_t v83 = encoding_json_Unmarshal(*(uint64_t*)v25, *(uint64_t*)v24, *(uint64_t*)v26, &g_8e3840, v80, &rbx=v82) /* arguments inferred */;
    if (v83 != 0) {
        uint64_t v84 = v1 - 0x270;
        *(uint128_t*)v84 = unknown_xmm15_8c4859;
        if (v83 != 0) v83 = *(uint64_t*)(v83 + 8);
        *(uint64_t*)v84 = v83;
        *(uint64_t*)(v1 - 0x268) = v82;
        uint64_t v85 = fmt_Errorf(0x9679c1, 0x20, v84, 1, 1) /* arguments inferred */;
        return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v15))(*(uint64_t*)v13, *(uint64_t*)v12, v85) /* arguments inferred */;
    }
    runtime_mapdelete_faststr(&g_8fd7e0, *(uint64_t*)(*(uint64_t*)v81), &g_94d0af, 5) /* arguments inferred */;
    uint32_t *v86 = *(uint32_t **)v78;
    uint64_t *v87 = *(uint64_t **)v17;
    uint64_t v88 = *(uint64_t*)v79;
    uint64_t v89 = v1 - 0x398;
    *(uint64_t*)v89 = 0;
    uint8_t v90 = 0;
    uint64_t v91 = 0;
    uint64_t v92 = 0;
    uint64_t v93 = 0;
    uint64_t v94 = 0;
    uint64_t v95 = 0;
    uint64_t v96 = 0;
    uint64_t v97 = 0;
    uint64_t v98 = 0;
    uint64_t v99 = 0;
    while (true) {
        v100 = v1 - 0x2d8;
        *(uint64_t*)v100 = v97;
        v101 = v1 - 0x3d8;
        *(uint64_t*)v101 = v94;
        v102 = v1 - 0x3a8;
        *(uint64_t*)v102 = v95;
        v103 = v1 - 0x380;
        *(uint64_t*)v103 = v98;
        v104 = v1 - 0x408;
        *(uint64_t*)v104 = v99;
        v105 = v1 - 0x432;
        *(uint8_t*)v105 = v90;
        v106 = v1 - 0x3a0;
        *(uint64_t*)v106 = v96;
        if ((int64_t)v92 >= (int64_t)v88) break;
        uint64_t v107 = v1 - 0x338;
        *(uint64_t*)v107 = v92;
        uint64_t v108 = v1 - 0x308;
        *(uint64_t*)v108 = v93;
        uint64_t v109 = v1 - 0x3d0;
        *(uint64_t*)v109 = v91;
        uint32_t v110 = v86[v92];
        uint64_t v111 = v1 - 0x430;
        *(uint32_t*)v111 = v110;
        uint64_t v112 = v1 - 0x240;
        *(uint128_t*)v112 = unknown_xmm15_8c4883;
        uint64_t v113 = v1 - 0x238;
        *(uint128_t*)v113 = unknown_xmm15_8c4883;
        uint64_t v114 = v1 - 0x228;
        *(uint128_t*)v114 = unknown_xmm15_8c4883;
        uint64_t v115 = v87[3];
        v116 = *(uint64_t **)(v87 + 2 /* 0x10 bytes */);
        if (v115 == 0) {
            v117 = v1 - 0x270;
            *(uint128_t*)v117 = unknown_xmm15_8c4883;
            v118 = runtime_convT32(v110) /* arguments inferred */;
            *(uint64_t*)v117 = (uint64_t)&g_8ec4c0;
            *(uint64_t*)(v1 - 0x268) = v118;
            v120 = fmt_Errorf(&g_96b918, 0x29, v117, 1, 1, &rbx=v119) /* arguments inferred */;
            *(uint128_t*)v112 = unknown_xmm15_8c4a98;
            *(uint128_t*)v113 = unknown_xmm15_8c4a98;
            *(uint128_t*)v114 = unknown_xmm15_8c4a98;
        } else {
            *(uint64_t*)(v1 - 0x358) = v92;
            uint64_t v121 = v1 - 0x340;
            *(uint64_t*)v121 = 0;
            while (true) {
                uint64_t v122 = v1 - 0x218;
                *(uint64_t*)v122 = *v116;
                uint64_t v123 = v1 - 0x210;
                *(uint128_t*)v123 = *(uint128_t*)(v116 + 1 /* 8 bytes */);
                uint64_t v124 = v1 - 0x200;
                *(uint128_t*)v124 = *(uint128_t*)(v116 + 3 /* 0x18 bytes */);
                if (*(uint32_t*)v122 == v110) {
                    *(uint64_t*)v112 = *(uint64_t*)v122;
                    *(uint128_t*)v113 = *(uint128_t*)v123;
                    *(uint128_t*)v114 = *(uint128_t*)v124;
                    v119 = 0;
                    v120 = 0;
                    break;
                }
                uint64_t v125 = *(uint64_t*)v121 + 1;
                if ((int64_t)v115 <= (int64_t)v125) {
                    v117 = v1 - 0x270;
                    *(uint128_t*)v117 = unknown_xmm15_8c4883;
                    v118 = runtime_convT32(v110) /* arguments inferred */;
                    *(uint64_t*)v117 = (uint64_t)&g_8ec4c0;
                    *(uint64_t*)(v1 - 0x268) = v118;
                    v120 = fmt_Errorf(&g_96b918, 0x29, v117, 1, 1, &rbx=v119) /* arguments inferred */;
                    *(uint128_t*)v112 = unknown_xmm15_8c4a98;
                    *(uint128_t*)v113 = unknown_xmm15_8c4a98;
                    *(uint128_t*)v114 = unknown_xmm15_8c4a98;
                    break;
                }
                v116 = v116 + 5 /* 0x28 bytes */;
                *(uint64_t*)v121 = v125;
            }
        }
        uint64_t v126 = v1 - 0x1f0;
        *(uint64_t*)v126 = *(uint64_t*)v112;
        uint64_t v127 = v1 - 0x1e8;
        *(uint128_t*)v127 = *(uint128_t*)v113;
        uint64_t v128 = v1 - 0x1d8;
        *(uint128_t*)v128 = *(uint128_t*)v114;
        if (v120 == 0) {
            uint64_t v129 = runtime_makemap_small(v120) /* arguments inferred */;
            uint64_t v130 = v1 - 0x2f0;
            *(uint64_t*)v130 = v129;
            uint64_t *v131 = *(uint64_t **)v81;
            uint64_t v132 = v1 - 0x158;
            uint64_t v133 = *v131;
            *(uint64_t*)v36 = v37;
            sub_46364b(v129, v133, v131, v1 - 0x178) /* arguments inferred */;
            v37 = *(uint64_t*)v36;
            runtime_mapiterinit(&g_8fd7e0) /* arguments inferred */;
            while (true) {
                struct s_8c45a0_3 *v134 = (struct s_8c45a0_3 *)*(uint64_t*)v132;
                if (v134 == 0) break;
                struct s_8c45a0_4 *v135 = (struct s_8c45a0_4 *)*(uint64_t*)(v1 - 0x150);
                uint64_t v136 = v135->field_8;
                uint64_t v137 = v1 - 0x320;
                *(uint64_t*)v137 = v136;
                uint64_t v138 = v135->field_0;
                *(uint64_t*)v9 = v138;
                uint64_t *v139 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v130, v134->field_0, v134->field_8, v138, v136) /* arguments inferred */;
                *v139 = *(uint64_t*)v9;
                if (g_e0ff30 != 0) {
                    runtime_gcWriteBarrierCX(v139) /* arguments inferred */;
                } else {
                    v139[1] = *(uint64_t*)v137;
                }
                runtime_mapiternext(v132) /* arguments inferred */;
            }
            struct s_8c45a0_5 *v140 = (struct s_8c45a0_5 *)runtime_mapaccess1_fast32(&g_8fdfc0, v33, *(uint32_t*)v111) /* arguments inferred */;
            uint64_t v141 = runtime_convTslice(v140->field_0, v140->field_8, v140->field_10) /* arguments inferred */;
            uint64_t v142 = v1 - 0x288;
            *(uint64_t*)v142 = v141;
            uint64_t *v143 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v130, &g_94c9fb, 4) /* arguments inferred */;
            *v143 = (uint64_t)&g_8e8400;
            if (g_e0ff30 != 0) {
                runtime_gcWriteBarrierCX(v143) /* arguments inferred */;
            } else {
                v143[1] = *(uint64_t*)v142;
            }
            uint64_t v144;
            uint64_t v147;
            uint64_t v146;
            uint64_t v145 = encoding_json_Marshal(&g_8fd7e0, *(uint64_t*)v130, &rbx=v144, &rcx=v147, &rdi=v146) /* arguments inferred */;
            if (v146 == 0) {
                uint64_t v148 = v1 - 0x1e0;
                *(uint64_t*)v10 = v145;
                *(uint64_t*)(v1 - 0x488) = v144;
                *(uint64_t*)(v1 - 0x480) = v147;
                uint64_t v149;
                int64_t v150 = main___gmServer__postOne(*(uint64_t*)v17, *(uint32_t*)v126, *(uint64_t*)v127, *(uint64_t*)v148, *(uint64_t*)v128, *(uint64_t*)(v1 - 0x1d0), &g_95b417, 0x15, *(uint64_t*)v127, &rbx=v149) /* arguments inferred */;
                uint64_t v151 = v1 - 0x2e8;
                *(uint64_t*)v151 = v149;
                v152 = (v150 >= 0x190 || (v153 = (struct s_8c45a0_6 *)runtime_mapaccess1_faststr(&g_8fd7e0) /* arguments inferred */, v154 = v153->field_8, v153->field_0 != (uint64_t)&g_8ea1c0) || *v154 == 0) ? 1 : *(uint8_t*)v105;
                *(uint8_t*)v105 = v152;
                struct s_8c45a0_7 *v155 = (struct s_8c45a0_7 *)runtime_mapaccess1_faststr(&g_8fd7e0) /* arguments inferred */;
                uint64_t *v156 = v155->field_8;
                v157 = (v155->field_0 != (uint64_t)&g_8eab00) ? 0 : (uint128_t)*v156;
                uint64_t v158 = v1 - 0x370;
                *(uint64_t*)v158 = v157;
                struct s_8c45a0_8 *v159 = (struct s_8c45a0_8 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v151, &g_94cfa6, 5, (uint64_t)&g_8eab00) /* arguments inferred */;
                uint64_t *v160 = v159->field_8;
                v161 = (v159->field_0 != (uint64_t)&g_8eab00) ? 0 : (uint128_t)*v160;
                uint64_t v162 = v1 - 0x388;
                *(uint64_t*)v162 = v161;
                struct s_8c45a0_9 *v163 = (struct s_8c45a0_9 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v151, &g_94d294, 5, (uint64_t)&g_8eab00) /* arguments inferred */;
                uint64_t *v164 = v163->field_8;
                v165 = (v163->field_0 != (uint64_t)&g_8eab00) ? 0 : (uint128_t)*v164;
                uint64_t v166 = v1 - 0x3f8;
                *(uint64_t*)v166 = v165;
                struct s_8c45a0_10 *v167 = (struct s_8c45a0_10 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v151, &g_94d809, 6, (uint64_t)&g_8eab00) /* arguments inferred */;
                uint64_t v168 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v8, src=(uint64_t)*(uint64_t*)v158);
                v98 = v168 + *(uint64_t*)v103;
                uint64_t v169 = __x86_float_bits64_integer_bits64_to_signed_truncate__rsi(mxcsr=v8, src=(uint64_t)*(uint64_t*)v162);
                v170 = v169 + *(uint64_t*)v89;
                uint64_t v171 = __x86_float_bits64_integer_bits64_to_signed_truncate__r8(mxcsr=v8, src=(uint64_t)*(uint64_t*)v166);
                v99 = v171 + *(uint64_t*)v104;
                struct s_8c45a0_11 *v172 = v167->field_8;
                bool v173 = v167->field_0 != (uint64_t)&g_8e84c0;
                if (v173) {
                    v174 = 0;
                    v175 = 0;
                } else {
                    v175 = v172->field_0;
                    v174 = v172->field_8;
                }
                *(uint64_t*)v103 = v98;
                *(uint64_t*)v89 = v170;
                *(uint64_t*)v104 = v99;
                if (v173) {
                    v96 = *(uint64_t*)v106;
                    v95 = *(uint64_t*)v102;
                    v97 = *(uint64_t*)v100;
                } else if (v174 != 0) {
                    uint64_t v176 = v1 - 0x3b0;
                    *(uint64_t*)v176 = v174;
                    v96 = *(uint64_t*)v106;
                    v95 = *(uint64_t*)v102;
                    v97 = *(uint64_t*)v100;
                    v177 = 0;
                    while (true) {
                        *(uint64_t*)v106 = v96;
                        *(uint64_t*)v102 = v95;
                        *(uint64_t*)v100 = v97;
                        uint64_t v178 = v1 - 0x340;
                        *(uint64_t*)v178 = v177;
                        uint64_t v179 = v1 - 0x2b0;
                        *(uint64_t*)v179 = v175;
                        uint64_t v180 = v1 - 0x418;
                        *(uint64_t*)v180 = *(uint64_t*)v175;
                        uint64_t v181 = v1 - 0x328;
                        *(uint64_t*)v181 = *(uint64_t*)(v175 + 8);
                        uint64_t v182 = v1 - 0x260;
                        *(uint128_t*)v182 = unknown_xmm15_8c4f96;
                        uint64_t v183 = v1 - 0x250;
                        *(uint128_t*)v183 = unknown_xmm15_8c4f96;
                        uint64_t v184 = runtime_convT32(*(uint32_t*)v111, v95) /* arguments inferred */;
                        *(uint64_t*)v182 = 0x8ec4c0;
                        *(uint64_t*)(v1 - 0x258) = v184;
                        *(uint64_t*)v183 = *(uint64_t*)v180;
                        *(uint64_t*)(v1 - 0x248) = *(uint64_t*)v181;
                        uint64_t v185;
                        uint64_t v189;
                        uint64_t v188;
                        uint64_t v187;
                        uint64_t v186 = fmt_Sprintf(0x95028d, 0xa, v182, 2, 2, &rbx=v185, &rcx=v189, &rdi=v188, &rsi=v187) /* arguments inferred */;
                        v190 = runtime_convTstring(v186, /*?*/ v185, /*?*/ v189, /*?*/ v188, /*?*/ v187) /* arguments inferred */;
                        v191 = *(uint64_t*)v102;
                        v95 = v191 + 1;
                        v96 = *(uint64_t*)v106;
                        if (v96 < v95) {
                            *(uint64_t*)v142 = v190;
                            uint64_t v192;
                            v97 = runtime_growslice(0x8f6560, *(uint64_t*)v100, v191, v96, v95, &rbx=v192, &rcx=v96) /* arguments inferred */;
                            v95 = v192 + 1;
                            v190 = *(uint64_t*)v142;
                            v191 = *(uint64_t*)v102;
                        } else {
                            v97 = *(uint64_t*)v100;
                        }
                        uint64_t v193 = v97 + (v191 << 4);
                        *(uint64_t*)v193 = (uint64_t)&g_8ec380;
                        if (g_e0ff30 != 0) {
                            runtime_gcWriteBarrier(v190) /* arguments inferred */;
                        } else {
                            *(uint64_t*)(v193 + 8) = v190;
                        }
                        v177 = *(uint64_t*)v178 + 1;
                        if ((int64_t)*(uint64_t*)v176 <= (int64_t)v177) break;
                        v175 = *(uint64_t*)v179 + 0x10;
                    }
                    v99 = *(uint64_t*)v104;
                    v98 = *(uint64_t*)v103;
                    v170 = *(uint64_t*)v89;
                } else {
                    v96 = *(uint64_t*)v106;
                    v95 = *(uint64_t*)v102;
                    v97 = *(uint64_t*)v100;
                }
                v194 = *(uint64_t*)v101;
                v94 = v194 + 1;
                v195 = *(uint64_t*)v127;
                v196 = *(uint64_t*)v148;
                v91 = *(uint64_t*)v109;
                if (v91 < v94) {
                    uint64_t v197 = v1 - 0x348;
                    *(uint64_t*)v197 = v96;
                    uint64_t v198 = v1 - 0x350;
                    *(uint64_t*)v198 = v95;
                    uint64_t v199 = v1 - 0x2a8;
                    *(uint64_t*)v199 = v97;
                    uint64_t v200 = v1 - 0x340;
                    *(uint64_t*)v200 = v196;
                    uint64_t v201 = v1 - 0x2a0;
                    *(uint64_t*)v201 = v195;
                    uint64_t v202;
                    v93 = runtime_growslice(0x91d400, *(uint64_t*)v108, v194, v91, v94, v99, v194, (uint64_t)&g_8e84c0, v94, &rbx=v202, &rcx=v91) /* arguments inferred */;
                    v94 = v202 + 1;
                    v98 = *(uint64_t*)v103;
                    v97 = *(uint64_t*)v199;
                    v170 = *(uint64_t*)v89;
                    v99 = *(uint64_t*)v104;
                    v194 = *(uint64_t*)v101;
                    v195 = *(uint64_t*)v201;
                    v196 = *(uint64_t*)v200;
                    v96 = *(uint64_t*)v197;
                    v95 = *(uint64_t*)v198;
                } else {
                    v93 = *(uint64_t*)v108;
                }
                uint64_t v203 = v93 + (v194 << 5);
                *(uint32_t*)v203 = *(uint32_t*)v111;
                *(uint64_t*)(v203 + 0x10) = v196;
                if (g_e0ff30 != 0) {
                    uint64_t v204 = runtime_gcWriteBarrierDX(/* unknown arguments */);
                    v96 = runtime_gcWriteBarrierDX(v204, &rbx=v97, &rcx=v95, &rsi=v170, &r8=v99, &r9=v91, &r11=v94) /* arguments inferred */;
                    v98 = *(uint64_t*)v103;
                    v93 = unknown_r15_8c51b0;
                } else {
                    *(uint64_t*)(v203 + 8) = v195;
                    *(uint64_t*)(v203 + 0x18) = *(uint64_t*)v151;
                }
                v205 = *(uint8_t*)v105;
            } else {
                uint64_t v206 = runtime_mapaccess1_fast32(&g_8fdfc0, v33, *(uint32_t*)v111) /* arguments inferred */;
                v170 = *(uint64_t*)v89 + *(uint64_t*)(v206 + 8);
                v91 = *(uint64_t*)v109;
                v94 = *(uint64_t*)v101;
                v93 = *(uint64_t*)v108;
                v96 = *(uint64_t*)v106;
                v95 = *(uint64_t*)v102;
                v97 = *(uint64_t*)v100;
                v98 = *(uint64_t*)v103;
                v99 = *(uint64_t*)v104;
                v205 = 1;
            }
        } else {
            uint64_t v207 = v1 - 0x330;
            *(uint64_t*)v207 = v119;
            uint64_t v208 = v1 - 0x420;
            *(uint64_t*)v208 = v120;
            uint64_t v209 = runtime_mapaccess1_fast32(&g_8fdfc0, v33, *(uint32_t*)v111) /* arguments inferred */;
            uint64_t v210 = v1 - 0x340;
            *(uint64_t*)v210 = *(uint64_t*)(v209 + 8);
            uint64_t v211 = v1 - 0x260;
            *(uint128_t*)v211 = unknown_xmm15_8c4b11;
            uint64_t v212 = v1 - 0x250;
            *(uint128_t*)v212 = unknown_xmm15_8c4b11;
            uint64_t v213 = runtime_convT32(*(uint32_t*)v111) /* arguments inferred */;
            *(uint64_t*)v211 = (uint64_t)&g_8ec4c0;
            *(uint64_t*)(v1 - 0x258) = v213;
            *(uint64_t*)v89 = *(uint64_t*)v210 + *(uint64_t*)v89;
            v214 = *(uint64_t*)v208;
            if (v214 != 0) v214 = *(uint64_t*)(v214 + 8);
            *(uint64_t*)v212 = v214;
            *(uint64_t*)(v1 - 0x248) = *(uint64_t*)v207;
            uint64_t v215;
            uint64_t v219;
            uint64_t v218;
            uint64_t v217;
            uint64_t v216 = fmt_Sprintf(&g_95028d, 0xa, v211, 2, 2, &rbx=v215, &rcx=v219, &rdi=v218, &rsi=v217) /* arguments inferred */;
            v220 = runtime_convTstring(v216, /*?*/ v215, /*?*/ v219, /*?*/ v218, /*?*/ v217) /* arguments inferred */;
            v221 = *(uint64_t*)v102;
            v95 = v221 + 1;
            v96 = *(uint64_t*)v106;
            if (v96 < v95) {
                uint64_t v222 = v1 - 0x288;
                *(uint64_t*)v222 = v220;
                uint64_t v223;
                v97 = runtime_growslice(&g_8f6560, *(uint64_t*)v100, v221, v96, v95, &rbx=v223, &rcx=v96) /* arguments inferred */;
                v95 = v223 + 1;
                v220 = *(uint64_t*)v222;
                v221 = *(uint64_t*)v102;
            } else {
                v97 = *(uint64_t*)v100;
            }
            uint64_t v224 = v97 + (v221 << 4);
            *(uint64_t*)v224 = (uint64_t)&g_8ec380;
            if (g_e0ff30 != 0) {
                runtime_gcWriteBarrier(v220) /* arguments inferred */;
            } else {
                *(uint64_t*)(v224 + 8) = v220;
            }
            v94 = *(uint64_t*)v101;
            v93 = *(uint64_t*)v108;
            v98 = *(uint64_t*)v103;
            v99 = *(uint64_t*)v104;
            v170 = *(uint64_t*)v89;
            v91 = *(uint64_t*)v109;
            v205 = 1;
        }
        v92 = *(uint64_t*)v107 + 1;
        v90 = v205;
        *(uint64_t*)v89 = v170;
        v87 = *(uint64_t **)v17;
        v88 = *(uint64_t*)v79;
        v86 = *(uint32_t **)v78;
    }
    if (v94 == 0) {
        v225 = 0;
        v226 = 0;
        v227 = 0;
    } else {
        v225 = 0;
        v228 = 0;
        v227 = 0;
        v226 = 0;
        while (true) {
            uint64_t v229 = v1 - 0x338;
            *(uint64_t*)v229 = v228;
            uint64_t v230 = v1 - 0x290;
            *(uint64_t*)v230 = v93;
            uint64_t v231 = v1 - 0x318;
            *(uint64_t*)v231 = v226;
            uint64_t v232 = v1 - 0x3f0;
            *(uint64_t*)v232 = v227;
            uint64_t v233 = v1 - 0x3e8;
            *(uint64_t*)v233 = v225;
            uint64_t v234 = *(uint64_t*)(v93 + 0x18);
            uint64_t v235 = v1 - 0x298;
            *(uint64_t*)v235 = v234;
            uint64_t v236 = *(uint64_t*)(v93 + 8);
            uint64_t v237 = v1 - 0x2a0;
            *(uint64_t*)v237 = v236;
            uint64_t v238 = *(uint64_t*)(v93 + 0x10);
            *(uint64_t*)(v1 - 0x340) = v238;
            uint32_t v239 = *(uint32_t*)v93;
            uint64_t v240 = v1 - 0x424;
            *(uint32_t*)v240 = v239;
            struct s_8c45a0_12 *v241 = (struct s_8c45a0_12 *)runtime_mapaccess1_faststr(0x8fd7e0, v234, 0x94c9eb, 4, v234, v226, v236, v238, v239) /* arguments inferred */;
            uint64_t *v242 = v241->field_8;
            v243 = (v241->field_0 != 0x8eab00) ? 0 : (uint128_t)*v242;
            uint64_t v244 = v1 - 0x378;
            *(uint64_t*)v244 = v243;
            struct s_8c45a0_13 *v245 = (struct s_8c45a0_13 *)runtime_mapaccess1_faststr(0x8fd7e0, *(uint64_t*)v235, 0x94cfa6, 5, 0x8eab00) /* arguments inferred */;
            uint64_t *v246 = v245->field_8;
            v247 = (v245->field_0 != 0x8eab00) ? 0 : (uint128_t)*v246;
            uint64_t v248 = v1 - 0x390;
            *(uint64_t*)v248 = v247;
            struct s_8c45a0_14 *v249 = (struct s_8c45a0_14 *)runtime_mapaccess1_faststr(0x8fd7e0, *(uint64_t*)v235, 0x94d294, 5, 0x8eab00) /* arguments inferred */;
            uint64_t *v250 = v249->field_8;
            v251 = (v249->field_0 != 0x8eab00) ? 0 : (uint128_t)*v250;
            uint64_t v252 = v1 - 0x400;
            *(uint64_t*)v252 = v251;
            uint64_t v253 = v1 - 0x198;
            *(uint128_t*)v253 = unknown_xmm15_8c5754;
            uint64_t v254 = v1 - 0x188;
            *(uint128_t*)v254 = unknown_xmm15_8c5754;
            uint64_t v255 = v1 - 0x178;
            *(uint128_t*)v255 = unknown_xmm15_8c5754;
            uint64_t v256 = v1 - 0x168;
            *(uint128_t*)v256 = unknown_xmm15_8c5754;
            uint64_t v257 = runtime_convT32(*(uint32_t*)v240) /* arguments inferred */;
            *(uint64_t*)v253 = 0x8ec4c0;
            *(uint64_t*)(v1 - 0x190) = v257;
            uint64_t v258 = runtime_convTstring(*(uint64_t*)v237, *(uint64_t*)(v1 - 0x340), 0x8ec4c0) /* arguments inferred */;
            *(uint64_t*)v254 = 0x8ec380;
            *(uint64_t*)(v1 - 0x180) = v258;
            uint64_t v259 = __x86_float_bits64_integer_bits64_to_signed_truncate__rax(mxcsr=v8, src=(uint64_t)*(uint64_t*)v244);
            uint64_t v260 = runtime_convT64(v259) /* arguments inferred */;
            *(uint64_t*)v255 = 0x8eba80;
            *(uint64_t*)(v1 - 0x170) = v260;
            uint64_t v261 = __x86_float_bits64_integer_bits64_to_signed_truncate__rax(mxcsr=v8, src=(uint64_t)*(uint64_t*)v252);
            uint64_t v262 = runtime_convT64(v261) /* arguments inferred */;
            *(uint64_t*)v256 = 0x8eba80;
            *(uint64_t*)(v1 - 0x160) = v262;
            v264 = fmt_Sprintf(0x9559bf, 0x10, v253, 4, 4, &rbx=v263) /* arguments inferred */;
            uint128_t v265 = (uint128_t)*(uint64_t*)v248;
            flags_t v266 = __x86_float_bits64_compare_unordered__flags(mxcsr=v8, xmm0=v265, src=(uint64_t)0);
            if (!__x86_cond_be(v266)) {
                uint64_t v267 = v1 - 0x310;
                *(uint64_t*)v267 = v264;
                uint64_t v268 = v1 - 0x3e0;
                *(uint64_t*)v268 = v263;
                uint64_t v269 = v1 - 0x270;
                *(uint128_t*)v269 = unknown_xmm15_8c5860;
                uint64_t v270 = __x86_float_bits64_integer_bits64_to_signed_truncate__rax(mxcsr=v8, src=(uint64_t)v265);
                uint64_t v271 = runtime_convT64(v270) /* arguments inferred */;
                *(uint64_t*)v269 = 0x8eba80;
                *(uint64_t*)(v1 - 0x268) = v271;
                uint64_t v272;
                uint64_t v273 = fmt_Sprintf(0x95ce03, 0x15, v269, 1, 1, &rbx=v272) /* arguments inferred */;
                v264 = runtime_concatstring2(0, *(uint64_t*)v267, *(uint64_t*)v268, v273, /*?*/ v272, &rbx=v263) /* arguments inferred */;
            }
            v274 = *(uint64_t*)v232;
            v227 = v274 + 1;
            v225 = *(uint64_t*)v233;
            if (v225 < v227) {
                *(uint64_t*)v237 = v264;
                *(uint64_t*)(v1 - 0x340) = v263;
                uint64_t v275;
                v226 = runtime_growslice(0x8ec380, *(uint64_t*)v231, v274, v225, v227, &rbx=v275, &rcx=v225) /* arguments inferred */;
                v227 = v275 + 1;
                v263 = *(uint64_t*)(v1 - 0x340);
                v264 = *(uint64_t*)v237;
                v274 = *(uint64_t*)v232;
            } else {
                v226 = *(uint64_t*)v231;
            }
            uint64_t v276 = v226 + (v274 << 4);
            *(uint64_t*)(v276 + 8) = v263;
            if (g_e0ff30 != 0) {
                runtime_gcWriteBarrier(v264) /* arguments inferred */;
            } else {
                *(uint64_t*)v276 = v264;
            }
            v228 = *(uint64_t*)v229 + 1;
            if ((int64_t)*(uint64_t*)v101 <= (int64_t)v228) break;
            v93 = *(uint64_t*)v230 + 0x20;
        }
        v95 = *(uint64_t*)v102;
    }
    uint64_t v277 = v1 - 0x3e8;
    *(uint64_t*)v277 = v225;
    uint64_t v278 = v1 - 0x3f0;
    *(uint64_t*)v278 = v227;
    uint64_t v279 = v1 - 0x318;
    *(uint64_t*)v279 = v226;
    if ((int64_t)v95 > 0x14) v95 = 0x14;
    *(uint64_t*)v102 = v95;
    uint64_t v281;
    uint64_t v280 = runtime_makemap_small(/* unknown arguments */&rsi=v281);
    v282 = (*(uint8_t*)v105 == 0) ? 1 : (v281 & 0xffffffffffffff00) | ((int64_t)*(uint64_t*)v103 > 0);
    uint64_t v283 = v1 - 0x300;
    *(uint64_t*)v283 = v280;
    uint64_t v284 = v1 - 0x431;
    *(uint8_t*)v284 = v282;
    uint64_t *v285 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, v280, 0x94c153, 2, v282) /* arguments inferred */;
    *v285 = 0x8ea1c0;
    uint64_t v286 = (uint64_t)*(uint8_t*)v284 * 8 + 0xd81120;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierSI(v285) /* arguments inferred */;
    } else {
        v285[1] = v286;
    }
    struct s_8c45a0_15 *v287 = (struct s_8c45a0_15 *)*(uint64_t*)v28;
    uint64_t v288 = runtime_convTstring(v287->field_0, v287->field_8, v287) /* arguments inferred */;
    uint64_t v289 = v1 - 0x288;
    *(uint64_t*)v289 = v288;
    uint64_t *v290 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v283, 0x94d6e3, 6) /* arguments inferred */;
    *v290 = 0x8ec380;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v290) /* arguments inferred */;
    } else {
        v290[1] = *(uint64_t*)v289;
    }
    *(uint64_t*)v289 = runtime_convT64(*(uint64_t*)v104) /* arguments inferred */;
    uint64_t *v291 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v283, 0x94d294, 5) /* arguments inferred */;
    *v291 = 0x8eba80;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v291) /* arguments inferred */;
    } else {
        v291[1] = *(uint64_t*)v289;
    }
    *(uint64_t*)v289 = runtime_convT64(*(uint64_t*)v103) /* arguments inferred */;
    uint64_t *v292 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v283, 0x94c9eb, 4) /* arguments inferred */;
    *v292 = 0x8eba80;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v292) /* arguments inferred */;
    } else {
        v292[1] = *(uint64_t*)v289;
    }
    *(uint64_t*)v289 = runtime_convT64(*(uint64_t*)v89) /* arguments inferred */;
    uint64_t *v293 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v283, 0x94cfa6, 5) /* arguments inferred */;
    *v293 = 0x8eba80;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v293) /* arguments inferred */;
    } else {
        v293[1] = *(uint64_t*)v289;
    }
    uint64_t v294 = strings_Join(*(uint64_t*)v279, *(uint64_t*)v278, *(uint64_t*)v277, 0x94c6f9, 3) /* arguments inferred */;
    *(uint64_t*)v289 = runtime_convTstring(v294) /* arguments inferred */;
    uint64_t *v295 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v283, 0x94c540, 3) /* arguments inferred */;
    *v295 = 0x8ec380;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v295) /* arguments inferred */;
    } else {
        v295[1] = *(uint64_t*)v289;
    }
    if (*(uint64_t*)v102 != 0) {
        *(uint64_t*)v289 = runtime_convTslice(*(uint64_t*)v100, *(uint64_t*)v102, *(uint64_t*)v106) /* arguments inferred */;
        uint64_t *v296 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v283, 0x94d809, 6) /* arguments inferred */;
        *v296 = 0x8e84c0;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierDX(v296) /* arguments inferred */;
            v297 = __flags_x86_logic_and8(*(uint8_t*)v105, *(uint8_t*)v105);
        } else {
            v296[1] = *(uint64_t*)v289;
            v297 = __flags_x86_logic_and8(*(uint8_t*)v105, *(uint8_t*)v105);
        }
    } else {
        v297 = __flags_x86_logic_and8(*(uint8_t*)v105, *(uint8_t*)v105);
    }
    if (!__x86_cond_e(v297) && *(uint64_t*)v103 == 0) {
        uint64_t *v298 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v283, 0x94c153, 2) /* arguments inferred */;
        *v298 = 0x8ea1c0;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierSI(v298) /* arguments inferred */;
        } else {
            v298[1] = 0xd81120;
        }
    }
    struct s_8c45a0_16 *v299 = (struct s_8c45a0_16 *)runtime_mapaccess1_faststr(0x8fd7e0, *(uint64_t*)v283, 0x94c153, 2) /* arguments inferred */;
    uint8_t *v300 = v299->field_8;
    v301 = (v299->field_0 != 0x8ea1c0 || *v300 == 0) ? 0x190 : 0xc8;
    return main___gmServer__writeJSON(*(uint64_t*)v17, *(uint64_t*)v13, *(uint64_t*)v12, v301, 0x8fd7e0, *(uint64_t*)v283) /* arguments inferred */;
}
