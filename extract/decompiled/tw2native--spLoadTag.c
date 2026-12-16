struct s_795c40_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_795c40_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_795c40_3 {
    uint32_t field_0;
    uint16_t field_4;
};
struct s_795c40_4 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
struct s_795c40_5 {
    uint8_t pad_0[0x20];
    struct s_795c40_4 *field_20;
    uint64_t field_28;
    uint8_t pad_30[8];
    uint64_t field_38;
    uint64_t field_40;
    uint8_t pad_48[8];
    uint64_t field_50;
};
struct s_795c40_6 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_795c40_7 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_795c40_8 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
struct s_795c40_9 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
struct s_795c40_10 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
struct s_795c40_11 {
    uint8_t pad_0[0x20];
    uint64_t field_20;
    uint64_t field_28;
};
struct s_795c40_12 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
struct s_795c40_13 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
struct s_795c40_14 {
    uint8_t pad_0[0x30];
    uint64_t field_30;
    uint64_t field_38;
};
struct s_795c40_15 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_795c40_16 {
    uint8_t pad_0[0x10];
    uint64_t field_10;
    uint8_t pad_18[0x28];
    uint64_t field_40;
};
// assumes: go_internal_amd64 at 118 calls with inferred arguments
uint64_t main_spLoadTag(uint64_t rax, uint64_t rbx) {
    extern uint8_t g_193afa6;
    extern uint32_t g_193b1a0, g_193bc50;
    extern uint64_t g_18e3f10, g_18da110, g_18e4428, g_aa9a98, g_aa9e90, g_aa9838, g_aa93d8;
    uint64_t v8, v37, v56, v85, v89, v94, v96, v110, v111, v116, v118, v119, v133, v136, v143, v144, v148, v166, v167, v168, v169, v182, v198, v201, v204, v205, v210, v213, v214, v225, v252, v257, v276, v287, v295, v313, v324, v332, v347, v348, v364;
    uint128_t v74, v75, v183, v184, v187, v188, v254, v256, v280, v282, v285, v314, v315, v317, v352;
    int64_t v69;
    int64_t v249;
    int64_t v273;
    int64_t v310;
    struct s_795c40_10 *v275;
    struct s_795c40_12 *v308;
    struct s_795c40_13 *v312;
    struct s_795c40_8 *v247;
    struct s_795c40_9 *v271;
    uint64_t *v63;
    uint64_t *v197;
    uint64_t *v250;
    uint64_t *v259;
    uint64_t *v274;
    uint64_t *v289;
    uint64_t *v297;
    uint64_t *v311;
    uint64_t *v326;
    uint64_t *v334;
    uint64_t *v346;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    uint128_t v6 = xmm15;
    uint64_t v7 = mxcsr;
    while (true) {
        v8 = v1 - 0x9e8;
        if (v8 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_797ab8 + 8);
        v4 = *(uint64_t*)(unknown_rsp_797ab8 + 0x10);
        v1 = unknown_rsp_797ab8;
        v2 = unknown_r14_797ab8;
        v3 = unknown_rbp_797ab8;
        v6 = unknown_xmm15_797ab8;
        v7 = unknown_mxcsr_797ab8;
    }
    uint64_t v9 = v1 - 0xa68;
    uint64_t v10 = v1 - 8;
    *(uint64_t*)v10 = v3;
    uint64_t v11 = v1 - 0x10;
    *(uint64_t*)v11 = 0;
    uint64_t v12 = v1 + 0x10;
    *(uint64_t*)v12 = v4;
    uint64_t v13 = v1 + 8;
    *(uint64_t*)v13 = v5;
    uint64_t v14 = v1 - 0xa21;
    *(uint8_t*)v14 = 0;
    uint64_t v15 = v1 - 0x908;
    *(uint64_t*)v15 = 0;
    uint32_t v16 = g_193b1a0;
    bool v17 = v16 == 0;
    g_193b1a0 = v17 ? 1 : v16;
    if (!v17) {
        sync___Mutex__lockSlow(&g_193b1a0, v4, v5) /* arguments inferred */;
        v5 = *(uint64_t*)v13;
        v4 = *(uint64_t*)v12;
        v6 = unknown_xmm15_795cc0;
    }
    uint64_t v18 = v1 - 0x840;
    *(uint128_t*)v18 = v6;
    *(uint64_t*)v18 = (uint64_t)main_spLoadTag_func1 /* 0x797ae0 */;
    *(uint64_t*)(v1 - 0x838) = (uint64_t)&g_193b1a0;
    *(uint64_t*)v11 = v18;
    *(uint8_t*)v14 = 1;
    uint8_t v19;
    uint64_t v20 = runtime_mapaccess2_faststr(&g_7cd3c0, g_18e3f10, v5, v4, &rbx=v19) /* arguments inferred */;
    if (v19 != 0) {
        *(uint64_t*)v15 = *(uint64_t*)v20;
        *(uint8_t*)v14 = 0;
        uint64_t v21 = *(uint64_t*)(*(uint64_t*)v11);
        ((uint64_t (*)())v21)(v21) /* arguments inferred */;
        return *(uint64_t*)v15;
    }
    uint64_t v22;
    uint64_t v25;
    uint64_t v24;
    uint64_t v23 = runtime_concatstring3(0, &g_8003b4, 0xd, *(uint64_t*)v13, *(uint64_t*)v12, &g_7fb783, 5, &rbx=v22, &rdi=v25, &rsi=v24) /* arguments inferred */;
    uint64_t v26;
    uint64_t v28;
    uint64_t v30;
    uint64_t v29;
    uint64_t v27 = embed_FS_ReadFile(g_18da110, v23, /*?*/ v22, /*?*/ v25, /*?*/ v24, &rbx=v26, &rcx=v28, &rdi=v30, &rsi=v29) /* arguments inferred */;
    if (v30 != 0) {
        uint64_t v31 = v1 - 0x8b0;
        *(uint64_t*)v31 = v29;
        uint64_t v32 = v1 - 0x9b8;
        *(uint64_t*)v32 = v30;
        uint64_t v33 = v1 - 0x800;
        *(uint128_t*)v33 = unknown_xmm15_795d75;
        uint64_t v34 = v1 - 0x7f0;
        *(uint128_t*)v34 = unknown_xmm15_795d75;
        uint64_t v35 = runtime_convTstring(*(uint64_t*)v13, *(uint64_t*)v12) /* arguments inferred */;
        *(uint64_t*)v33 = (uint64_t)&g_7c3440;
        *(uint64_t*)(v1 - 0x7f8) = v35;
        uint64_t v36 = *(uint64_t*)v32;
        v37 = (v36 == 0) ? v36 : *(uint64_t*)(v36 + 8);
        *(uint64_t*)v34 = v37;
        *(uint64_t*)(v1 - 0x7e8) = *(uint64_t*)v31;
        if (g_193afa6 != 0) {
            uint64_t v38 = runtime_concatstring3(v1 - 0x928, &g_7fc0a2, 6, &g_80ad9e, 0x16, &g_aaa5a0, 1, *(uint64_t*)v31) /* arguments inferred */;
            fmt_Fprintf(&g_aab880, g_18e4428, v38) /* arguments inferred */;
        }
        *(uint64_t*)v15 = 0;
        *(uint8_t*)v14 = 0;
        uint64_t v39 = *(uint64_t*)(*(uint64_t*)v11);
        ((uint64_t (*)())v39)(v39) /* arguments inferred */;
        return *(uint64_t*)v15;
    }
    uint64_t v40 = v1 - 0x9f8;
    *(uint64_t*)v40 = v28;
    uint64_t v41 = v1 - 0xa00;
    *(uint64_t*)v41 = v26;
    uint64_t v42 = v1 - 0x8d0;
    *(uint64_t*)v42 = v27;
    uint64_t v43 = runtime_newobject(&g_7e7c00) /* arguments inferred */;
    uint64_t v44 = v1 - 0x848;
    *(uint64_t*)v44 = v43;
    uint64_t v45;
    uint64_t v47;
    uint64_t v49;
    uint64_t v48;
    uint64_t v46 = encoding_json_Unmarshal(*(uint64_t*)v42, *(uint64_t*)v41, *(uint64_t*)v40, &g_7bd480, v43, &rbx=v45, &rcx=v47, &rdi=v49, &rsi=v48) /* arguments inferred */;
    if (v46 != 0) {
        uint64_t v50 = v1 - 0x8b8;
        *(uint64_t*)v50 = v45;
        uint64_t v51 = v1 - 0x9c0;
        *(uint64_t*)v51 = v46;
        uint64_t v52 = v1 - 0x820;
        *(uint128_t*)v52 = unknown_xmm15_795eea;
        uint64_t v53 = v1 - 0x810;
        *(uint128_t*)v53 = unknown_xmm15_795eea;
        uint64_t v54 = runtime_convTstring(*(uint64_t*)v13, *(uint64_t*)v12, /*?*/ v47, /*?*/ v49, /*?*/ v48) /* arguments inferred */;
        *(uint64_t*)v52 = 0x7c3440;
        *(uint64_t*)(v1 - 0x818) = v54;
        uint64_t v55 = *(uint64_t*)v51;
        v56 = (v55 == 0) ? v55 : *(uint64_t*)(v55 + 8);
        *(uint64_t*)v53 = v56;
        *(uint64_t*)(v1 - 0x808) = *(uint64_t*)v50;
        if (g_193afa6 != 0) {
            uint64_t v57 = runtime_concatstring3(v1 - 0x948, 0x7fc0a2, 6, 0x80e34e, 0x19, 0xaaa5a0, 1, *(uint64_t*)v50) /* arguments inferred */;
            fmt_Fprintf(0xaab880, g_18e4428, v57) /* arguments inferred */;
        }
        *(uint64_t*)v15 = 0;
        *(uint8_t*)v14 = 0;
        uint64_t v58 = *(uint64_t*)(*(uint64_t*)v11);
        ((uint64_t (*)())v58)(v58) /* arguments inferred */;
        return *(uint64_t*)v15;
    }
    uint64_t v59 = runtime_newobject(&g_7eca80) /* arguments inferred */;
    uint64_t v60 = v1 - 0x8d8;
    *(uint64_t*)v60 = v59;
    *(uint64_t*)v59 = *(uint64_t*)(*(uint64_t*)v44);
    uint64_t v61 = runtime_makemap_small(v59) /* arguments inferred */;
    if (g_193bc50 != 0) {
        runtime_gcWriteBarrier(v61) /* arguments inferred */;
    } else {
        *(uint64_t*)(*(uint64_t*)v60 + 0x80) = v61;
    }
    uint64_t v62 = runtime_makemap_small(v61) /* arguments inferred */;
    if (g_193bc50 != 0) {
        v63 = *(uint64_t **)v60;
        runtime_gcWriteBarrier(v62) /* arguments inferred */;
    } else {
        v63 = *(uint64_t **)v60;
        v63[0x11] = v62;
    }
    flags_t v64 = __x86_float_bits64_compare_unordered__flags(mxcsr=v7, xmm1=(uint128_t)g_aa9a98, src=(uint64_t)*v63);
    if (!__x86_cond_be(v64)) *v63 = g_aa9e90;
    uint64_t *v65 = *(uint64_t **)v44;
    uint64_t v66 = v65[2];
    uint128_t *v67 = *(uint128_t **)(v65 + 1 /* 8 bytes */);
    if (v66 != 0) {
        uint64_t v68 = v1 - 0x970;
        *(uint64_t*)v68 = v66;
        v69 = 0;
        while (true) {
            uint64_t v70 = v1 - 0x758;
            *(uint128_t*)v70 = *v67;
            uint64_t v71 = v1 - 0x748;
            *(uint128_t*)v71 = v67[1];
            uint64_t v72 = v1 - 0x738;
            *(uint128_t*)v72 = v67[2];
            uint64_t v73 = v1 - 0x728;
            *(uint128_t*)v73 = v67[3];
            v74 = (uint128_t)*(uint64_t*)v73;
            v75 = (uint128_t)*(uint64_t*)(v1 - 0x720);
            flags_t v76 = __x86_float_bits64_compare_unordered__flags(mxcsr=v7, xmm2=0, src=(uint64_t)v74);
            if (!__x86_cond_ne(v76) && !__x86_cond_p(v76)) v74 = (uint128_t)g_aa9838;
            flags_t v77 = __x86_float_bits64_compare_unordered__flags(mxcsr=v7, xmm2=0, src=(uint64_t)v75);
            if (!__x86_cond_ne(v77) && !__x86_cond_p(v77)) v75 = (uint128_t)g_aa9838;
            uint64_t v78 = v1 - 0x9d0;
            *(uint64_t*)v78 = v69;
            uint64_t v79 = v1 - 0x898;
            *(uint64_t*)v79 = (uint64_t)v67;
            uint64_t v80 = v1 - 0xa10;
            *(uint64_t*)v80 = v75;
            uint64_t v81 = v1 - 0xa08;
            *(uint64_t*)v81 = v74;
            struct s_795c40_1 *v82 = (struct s_795c40_1 *)*(uint64_t*)v71;
            if (v82 != 0) {
                uint8_t v83;
                uint64_t v84 = runtime_mapaccess2_faststr(&g_7cd660, v63[0x11], v82->field_0, v82->field_8, v65, v66, v67, v82, &rbx=v83) /* arguments inferred */;
                v85 = v83 != 0 ? *(uint64_t*)v84 : 0xffffffffffffffff;
                v63 = *(uint64_t **)v60;
            } else {
                v85 = 0xffffffffffffffff;
            }
            uint64_t v86 = v1 - 0x9f0;
            *(uint64_t*)v86 = v85;
            uint64_t v87 = v1 - 0x750;
            uint64_t v88 = runtime_mapassign_faststr(&g_7cd660, v63[0x11], *(uint64_t*)v70, *(uint64_t*)v87, *(uint64_t*)v70) /* arguments inferred */;
            v89 = *(uint64_t*)v78;
            *(uint64_t*)v88 = v89;
            uint64_t v90 = v1 - 0x718;
            *(uint128_t*)v90 = unknown_xmm15_7978d7;
            uint64_t v91 = v1 - 0x708;
            *(uint128_t*)v91 = unknown_xmm15_7978d7;
            uint64_t v92 = v1 - 0x6f8;
            *(uint128_t*)v92 = unknown_xmm15_7978d7;
            uint64_t v93 = v1 - 0x6e8;
            *(uint128_t*)v93 = unknown_xmm15_7978d7;
            *(uint64_t*)v90 = *(uint64_t*)v70;
            *(uint64_t*)(v1 - 0x710) = *(uint64_t*)v87;
            *(uint64_t*)v91 = *(uint64_t*)v86;
            *(uint64_t*)(v1 - 0x700) = *(uint64_t*)(v1 - 0x740);
            *(uint64_t*)v92 = *(uint64_t*)v72;
            *(uint64_t*)(v1 - 0x6f0) = *(uint64_t*)(v1 - 0x730);
            *(uint64_t*)v93 = *(uint64_t*)v81;
            *(uint64_t*)(v1 - 0x6e0) = *(uint64_t*)v80;
            v63 = *(uint64_t **)v60;
            v94 = v63[2];
            uint64_t v95 = v63[3];
            v96 = v63[1];
            uint64_t v97 = v94 + 1;
            if (v95 < v97) {
                uint64_t v98;
                v96 = runtime_growslice(&g_7ebbe0, v96, v94, v95, v97, v97, &rbx=v94, &rcx=v98) /* arguments inferred */;
                uint64_t *v99 = *(uint64_t **)v60;
                v99[3] = v98;
                if (g_193bc50 != 0) {
                    runtime_gcWriteBarrier(v96) /* arguments inferred */;
                } else {
                    v99[1] = v96;
                }
                v89 = *(uint64_t*)v78;
                v63 = *(uint64_t **)v60;
            }
            v63[2] = v94 + 1;
            uint64_t v100 = v96 + (v94 << 6);
            if (g_193bc50 != 0) {
                runtime_typedmemmove(&g_7ebbe0, v100, v90) /* arguments inferred */;
                v89 = *(uint64_t*)v78;
                v63 = *(uint64_t **)v60;
            } else {
                *(uint128_t*)v100 = *(uint128_t*)v90;
                *(uint128_t*)(v100 + 0x10) = *(uint128_t*)v91;
                *(uint128_t*)(v100 + 0x20) = *(uint128_t*)v92;
                *(uint128_t*)(v100 + 0x30) = *(uint128_t*)v93;
            }
            v69 = v89 + 1;
            v66 = *(uint64_t*)v68;
            if ((int64_t)v66 <= v69) break;
            v67 = (uint128_t *)(*(uint64_t*)v79 + 0x40);
            v65 = *(uint64_t **)v44;
            v63 = *(uint64_t **)v60;
        }
    }
    uint64_t v101 = v63[2];
    uint64_t v102 = v1 - 0x9b0;
    *(uint64_t*)v102 = v101;
    uint64_t v103 = runtime_makeslice(&g_7c2cc0, v101, v101) /* arguments inferred */;
    uint64_t *v104 = *(uint64_t **)v60;
    uint64_t *v105 = v104 + 2 /* 0x10 bytes */;
    uint64_t v106 = *v105;
    uint64_t v107 = 0;
    while ((int64_t)v107 < (int64_t)v106) {
        uint64_t v108 = *v105;
        uint64_t v109 = v104[1];
        if (v107 >= v108) {
            runtime_panicIndex(v107) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        v110 = *(uint64_t*)(v109 + (v107 << 6) + 0x10);
        v111 = 0;
        while ((int64_t)v110 >= 0) {
            if ((int64_t)v111 >= 0x40) break;
            if (v110 >= v108) {
                runtime_panicIndex(v110) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            v111 = v111 + 1;
            v110 = *(uint64_t*)(v109 + (v110 << 6) + 0x10);
        }
        if (v107 >= *(uint64_t*)v102) {
            runtime_panicIndex(v107) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        *(uint64_t*)(v103 + v107 * 8) = v111;
        v107 = v107 + 1;
    }
    uint64_t v112 = v1 - 0x850;
    *(uint64_t*)v112 = v103;
    uint64_t v113 = *(uint64_t*)v102;
    uint64_t v114 = 0;
    while ((int64_t)v114 <= 8) {
        uint64_t v115 = v1 - 0x9e0;
        *(uint64_t*)v115 = v114;
        v116 = v104[2];
        uint64_t v117 = v1 - 0x970;
        *(uint64_t*)v117 = v116;
        v106 = 0;
        while ((int64_t)v106 < (int64_t)v116) {
            if (v106 >= v113) {
                runtime_panicIndex(v106, v114, v113) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            if (*(uint64_t*)(v103 + v106 * 8) == v114) {
                v118 = v104[5];
                v119 = v104[4];
                uint64_t v120 = v104[6];
                uint64_t v121 = v118 + 1;
                if (v120 < v121) {
                    uint64_t v122 = v1 - 0x9d8;
                    *(uint64_t*)v122 = v106;
                    uint64_t v123;
                    v119 = runtime_growslice(&g_7c2cc0, v119, v118, v120, v121, v116, v118, v119, v121, &rbx=v118, &rcx=v123) /* arguments inferred */;
                    v104 = *(uint64_t **)v60;
                    v104[6] = v123;
                    if (g_193bc50 != 0) {
                        runtime_gcWriteBarrier(v119) /* arguments inferred */;
                    } else {
                        v104[4] = v119;
                    }
                    v113 = *(uint64_t*)v102;
                    v106 = *(uint64_t*)v122;
                    v116 = *(uint64_t*)v117;
                    v103 = *(uint64_t*)v112;
                    v114 = *(uint64_t*)v115;
                }
                v104[5] = v118 + 1;
                *(uint64_t*)(v119 + v118 * 8) = v106;
            }
            v106 = v106 + 1;
        }
        v114 = v114 + 1;
    }
    uint64_t v124 = v1 - 0x788;
    *(uint128_t*)v124 = unknown_xmm15_796130;
    uint64_t v125 = v1 - 0x778;
    *(uint128_t*)v125 = unknown_xmm15_796130;
    *(uint128_t*)(v1 - 0x768) = unknown_xmm15_796130;
    uint64_t v126 = v1 - 0x360;
    uint64_t v127 = v1 - 0xa78;
    *(uint64_t*)v127 = v10;
    sub_4629dc(v103, v114, v113, v1 - 0x390, v106) /* arguments inferred */;
    uint64_t v128 = *(uint64_t*)v127;
    *(uint64_t*)v125 = v126;
    *(uint32_t*)(v1 - 0x77c) = runtime_fastrand(v126) /* arguments inferred */;
    struct s_795c40_5 *v129 = (struct s_795c40_5 *)*(uint64_t*)v44;
    uint64_t *v130 = v129->field_38;
    if (v129->field_40 != 0) {
        uint64_t v131 = v1 - 0x3c0;
        uint64_t v132 = *v130;
        *(uint64_t*)v127 = v128;
        sub_462aeb(v129, v132, v130, v1 - 0x3e0) /* arguments inferred */;
        v128 = *(uint64_t*)v127;
        v133 = runtime_mapiterinit(&g_7cd840) /* arguments inferred */;
        while (*(uint64_t*)v131 != 0) {
            uint64_t v134 = v1 - 0x420;
            uint64_t v135 = *(uint64_t*)(*(uint64_t*)(v1 - 0x3b8));
            *(uint64_t*)v127 = v128;
            sub_462aeb(v133, v135) /* arguments inferred */;
            v128 = *(uint64_t*)v127;
            v136 = runtime_mapiterinit(&g_7cd780) /* arguments inferred */;
            while (true) {
                struct s_795c40_2 *v137 = (struct s_795c40_2 *)*(uint64_t*)v134;
                if (v137 == 0) break;
                uint64_t v138 = v137->field_0;
                uint64_t v139 = v137->field_8;
                uint64_t v140 = v1 - 0x5f0;
                *(uint64_t*)v140 = *(uint64_t*)(*(uint64_t*)(v1 - 0x418));
                *(uint64_t*)v127 = v128;
                sub_462e5a(v136) /* arguments inferred */;
                v128 = *(uint64_t*)v127;
                uint64_t v141 = *(uint64_t*)(v1 - 0x5e8);
                struct s_795c40_3 *v142 = (struct s_795c40_3 *)*(uint64_t*)v140;
                if (v141 == 0) {
                    v143 = runtime_mapassign_faststr(&g_7cd780, v124, v138, v139, &rdi=v144) /* arguments inferred */;
                    if (g_193bc50 != 0) {
                        runtime_typedmemmove(&g_7ed760, v143, v140, /*?*/ v144) /* arguments inferred */;
                    } else {
                        *(uint64_t*)v143 = *(uint64_t*)v140;
                        *(uint64_t*)v127 = v128;
                        sub_462e5a(v143) /* arguments inferred */;
                        v128 = *(uint64_t*)v127;
                    }
                } else if (v141 == 6) {
                    if (v142->field_0 == 0x69676572 && v142->field_4 == 0x6e6f) {
                        v143 = runtime_mapassign_faststr(&g_7cd780, v124, v138, v139, &rdi=v144) /* arguments inferred */;
                        if (g_193bc50 != 0) {
                            runtime_typedmemmove(&g_7ed760, v143, v140, /*?*/ v144) /* arguments inferred */;
                        } else {
                            *(uint64_t*)v143 = *(uint64_t*)v140;
                            *(uint64_t*)v127 = v128;
                            sub_462e5a(v143) /* arguments inferred */;
                            v128 = *(uint64_t*)v127;
                        }
                    }
                }
                v136 = runtime_mapiternext(v134) /* arguments inferred */;
            }
            v133 = runtime_mapiternext(v131) /* arguments inferred */;
        }
        v129 = (struct s_795c40_5 *)*(uint64_t*)v44;
    }
    uint64_t v145 = v129->field_28;
    struct s_795c40_4 *v146 = v129->field_20;
    if (v145 != 0) {
        uint64_t v147 = v1 - 0x970;
        *(uint64_t*)v147 = v145;
        v148 = 0;
        while (true) {
            uint64_t v149 = v1 - 0x978;
            *(uint64_t*)v149 = v148;
            uint64_t v150 = v1 - 0x888;
            *(uint64_t*)v150 = (uint64_t)v146;
            uint64_t v151 = v1 - 0x890;
            *(uint64_t*)v151 = v146->field_10;
            uint64_t v152 = v146->field_18;
            uint64_t v153 = v1 - 0x998;
            *(uint64_t*)v153 = v152;
            uint64_t v154 = v146->field_0;
            uint64_t *v155 = *(uint64_t **)v60;
            uint8_t v156;
            uint64_t v157 = runtime_mapaccess2_faststr(&g_7cd660, v155[0x11], v154, v146->field_8, v146, v152, v154, v155, &rbx=v156) /* arguments inferred */;
            if (v156 != 0) {
                uint64_t v158 = v1 - 0x9a0;
                *(uint64_t*)v158 = *(uint64_t*)v157;
                uint64_t v159 = v1 - 0x598;
                *(uint128_t*)v159 = unknown_xmm15_79704b;
                *(uint64_t*)v127 = v128;
                sub_462af0(v157) /* arguments inferred */;
                uint64_t v160 = *(uint64_t*)v127;
                uint64_t v161 = runtime_mapaccess2_faststr(&g_7cd780, v124, *(uint64_t*)v151, *(uint64_t*)v153) /* arguments inferred */;
                *(uint64_t*)v159 = *(uint64_t*)v161;
                *(uint64_t*)v127 = v160;
                uint64_t v162 = sub_462e5a(v161) /* arguments inferred */;
                *(uint64_t*)(v1 - 0x648) = *(uint64_t*)v159;
                *(uint64_t*)v127 = *(uint64_t*)v127;
                uint8_t v163;
                sub_462e5a(v162, &rbx=v163) /* arguments inferred */;
                v128 = *(uint64_t*)v127;
                if (v163 != 0) {
                    uint64_t v164 = *(uint64_t*)(v1 - 0x630);
                    bool v165 = v164 == 0;
                    v166 = v165 ? *(uint64_t*)v153 : v164;
                    v167 = v165 ? *(uint64_t*)v151 : *(uint64_t*)(v1 - 0x638);
                    if ((int64_t)v166 < 4) {
                        v169 = runtime_concatstring2(0, v167, v166, &g_7fb221, 4, &rbx=v168) /* arguments inferred */;
                    } else {
                        uint64_t v170 = v1 - 0x8c0;
                        *(uint64_t*)v170 = v167;
                        uint64_t v171 = v1 - 0x9c8;
                        *(uint64_t*)v171 = v166;
                        if ((uint8_t)runtime_memequal(v166 + v167 - 4, &g_7fb221, 4) /* arguments inferred */ == 0) {
                            v166 = *(uint64_t*)v171;
                            v167 = *(uint64_t*)v170;
                            v169 = runtime_concatstring2(0, v167, v166, &g_7fb221, 4, &rbx=v168) /* arguments inferred */;
                        } else {
                            v168 = *(uint64_t*)v171;
                            v169 = *(uint64_t*)v170;
                        }
                    }
                    uint64_t v172 = v1 - 0x9c8;
                    *(uint64_t*)v172 = v168;
                    uint64_t v173 = v1 - 0x8c0;
                    *(uint64_t*)v173 = v169;
                    uint64_t v174 = v1 - 0x7b8;
                    *(uint128_t*)v174 = unknown_xmm15_7971a0;
                    uint64_t v175 = v1 - 0x7a8;
                    *(uint128_t*)v175 = unknown_xmm15_7971a0;
                    uint64_t v176 = v1 - 0x798;
                    *(uint128_t*)v176 = unknown_xmm15_7971a0;
                    *(uint64_t*)v174 = (uint64_t)&g_805158;
                    *(uint64_t*)(v1 - 0x7b0) = 0x12;
                    *(uint64_t*)v175 = *(uint64_t*)v13;
                    *(uint64_t*)(v1 - 0x7a0) = *(uint64_t*)v12;
                    *(uint64_t*)v176 = v169;
                    *(uint64_t*)(v1 - 0x790) = v168;
                    uint64_t v177;
                    uint64_t v179;
                    uint64_t v181;
                    uint64_t v180;
                    uint64_t v178 = path_Join(v174, 3, 3, *(uint64_t*)v12, *(uint64_t*)v13, &rbx=v177, &rcx=v179, &rdi=v181, &rsi=v180) /* arguments inferred */;
                    v182 = main_spLoadTex(v178, /*?*/ v177, /*?*/ v179, /*?*/ v181, /*?*/ v180) /* arguments inferred */;
                    if (v182 != 0) {
                        v183 = (uint128_t)*(uint64_t*)(v1 - 0x600);
                        v184 = (uint128_t)*(uint64_t*)(v1 - 0x5f8);
                        flags_t v185 = __x86_float_bits64_compare_unordered__flags(mxcsr=v7, xmm0=v183, src=(uint64_t)0);
                        if (!__x86_cond_ne(v185) && !__x86_cond_p(v185)) v183 = (uint128_t)g_aa9838;
                        flags_t v186 = __x86_float_bits64_compare_unordered__flags(mxcsr=v7, xmm1=v184, src=(uint64_t)0);
                        if (!__x86_cond_ne(v186) && !__x86_cond_p(v186)) v184 = (uint128_t)g_aa9838;
                        v187 = (uint128_t)*(uint64_t*)(v1 - 0x618);
                        v188 = (uint128_t)*(uint64_t*)(v1 - 0x610);
                        flags_t v189 = __x86_float_bits64_compare_unordered__flags(mxcsr=v7, xmm2=0, src=(uint64_t)v187);
                        if (!__x86_cond_b(v189)) v187 = __x86_float_bits64_integer_bits64_from_signed__xmm3(mxcsr=v7, xmm3=0, src=*(uint64_t*)v182);
                        flags_t v190 = __x86_float_bits64_compare_unordered__flags(mxcsr=v7, xmm2=0, src=(uint64_t)v188);
                        if (!__x86_cond_b(v190)) v188 = __x86_float_bits64_integer_bits64_from_signed__xmm4(mxcsr=v7, xmm4=0, src=*(uint64_t*)(v182 + 8));
                        uint64_t v191 = v1 - 0x8a8;
                        *(uint64_t*)v191 = v182;
                        uint64_t v192 = v1 - 0x690;
                        *(uint128_t*)v192 = unknown_xmm15_797269;
                        uint64_t v193 = v1 - 0x688;
                        *(uint128_t*)v193 = unknown_xmm15_797269;
                        uint64_t v194 = v1 - 0x678;
                        *(uint128_t*)v194 = unknown_xmm15_797269;
                        uint64_t v195 = v1 - 0x668;
                        *(uint128_t*)v195 = unknown_xmm15_797269;
                        uint64_t v196 = v1 - 0x658;
                        *(uint128_t*)v196 = unknown_xmm15_797269;
                        *(uint64_t*)v192 = *(uint64_t*)v173;
                        *(uint64_t*)v193 = *(uint64_t*)v172;
                        *(uint64_t*)(v1 - 0x680) = *(uint64_t*)(v1 - 0x628);
                        *(uint64_t*)v194 = *(uint64_t*)(v1 - 0x620);
                        *(uint64_t*)(v1 - 0x670) = v187;
                        *(uint64_t*)v195 = v188;
                        *(uint64_t*)(v1 - 0x660) = *(uint64_t*)(v1 - 0x608);
                        *(uint64_t*)v196 = v183;
                        *(uint64_t*)(v1 - 0x650) = v184;
                        v197 = *(uint64_t **)v60;
                        v198 = v197[0xb];
                        uint64_t v199 = v197[0xc];
                        uint64_t v200 = v198 + 1;
                        v201 = v197[0xa];
                        if (v199 < v200) {
                            uint64_t v202;
                            v201 = runtime_growslice(0x7ec960, v201, v198, v199, v200, &rbx=v198, &rcx=v202) /* arguments inferred */;
                            v197 = *(uint64_t **)v60;
                            v197[0xc] = v202;
                            if (g_193bc50 != 0) {
                                runtime_gcWriteBarrier(v201) /* arguments inferred */;
                            } else {
                                v197[0xa] = v201;
                            }
                            v182 = *(uint64_t*)v191;
                        }
                        v197[0xb] = v198 + 1;
                        uint64_t v203 = v201 + (v198 + v198 * 8) * 8;
                        if (g_193bc50 != 0) {
                            runtime_typedmemmove(0x7ec960, v203, v192) /* arguments inferred */;
                            v182 = *(uint64_t*)v191;
                            v197 = *(uint64_t **)v60;
                        } else {
                            *(uint64_t*)v203 = *(uint64_t*)v192;
                            *(uint128_t*)(v203 + 8) = *(uint128_t*)v193;
                            *(uint128_t*)(v203 + 0x18) = *(uint128_t*)v194;
                            *(uint128_t*)(v203 + 0x28) = *(uint128_t*)v195;
                            *(uint128_t*)(v203 + 0x38) = *(uint128_t*)v196;
                        }
                        v204 = v197[0xe];
                        v205 = v197[0xd];
                        uint64_t v206 = v197[0xf];
                        uint64_t v207 = v204 + 1;
                        if (v206 < v207) {
                            uint64_t v208;
                            v205 = runtime_growslice(0x7f48e0, v205, v204, v206, v207, &rbx=v204, &rcx=v208) /* arguments inferred */;
                            v197 = *(uint64_t **)v60;
                            v197[0xf] = v208;
                            if (g_193bc50 != 0) {
                                runtime_gcWriteBarrier(v205) /* arguments inferred */;
                            } else {
                                v197[0xd] = v205;
                            }
                            v182 = *(uint64_t*)v191;
                        }
                        v197[0xe] = v204 + 1;
                        uint64_t v209 = v205 + v204 * 8;
                        if (g_193bc50 != 0) {
                            runtime_gcWriteBarrier(v182, v205) /* arguments inferred */;
                        } else {
                            *(uint64_t*)v209 = v182;
                        }
                        v210 = v197[8];
                        uint64_t v211 = v197[9];
                        uint64_t v212 = v210 + 1;
                        v213 = v197[7];
                        v214 = v197[0xb];
                        if (v211 < v212) {
                            *(uint64_t*)v153 = v214;
                            uint64_t v215;
                            v213 = runtime_growslice(0x7d8400, v213, v210, v211, v212, v214, &rbx=v210, &rcx=v215) /* arguments inferred */;
                            v197 = *(uint64_t **)v60;
                            v197[9] = v215;
                            if (g_193bc50 != 0) {
                                runtime_gcWriteBarrier(v213) /* arguments inferred */;
                            } else {
                                v197[7] = v213;
                            }
                            v214 = *(uint64_t*)v153;
                        }
                        v197[8] = v210 + 1;
                        uint64_t v216 = v213 + (v210 << 4);
                        *(uint64_t*)v216 = *(uint64_t*)v158;
                        *(uint64_t*)(v216 + 8) = v214 - 1;
                    }
                }
            }
            v148 = *(uint64_t*)v149 + 1;
            if ((int64_t)*(uint64_t*)v147 <= (int64_t)v148) break;
            v146 = (struct s_795c40_4 *)(*(uint64_t*)v150 + 0x20);
        }
        v129 = (struct s_795c40_5 *)*(uint64_t*)v44;
    }
    uint64_t v217 = v1 - 0x480;
    uint64_t v218 = v129->field_50;
    *(uint64_t*)v127 = v128;
    sub_462aeb(v129, v218) /* arguments inferred */;
    uint64_t v219 = *(uint64_t*)v127;
    runtime_mapiterinit(0x7cd960) /* arguments inferred */;
    while (true) {
        struct s_795c40_6 *v220 = (struct s_795c40_6 *)*(uint64_t*)v217;
        if (v220 == 0) break;
        uint64_t v221 = v220->field_0;
        uint64_t v222 = v1 - 0x8c8;
        *(uint64_t*)v222 = v221;
        *(uint64_t*)v8 = v220->field_8;
        uint64_t v223 = *(uint64_t*)(*(uint64_t*)(v1 - 0x478));
        uint64_t v224 = v1 - 0x858;
        *(uint64_t*)v224 = v223;
        v225 = runtime_newobject(0x7ebac0, v221, v223) /* arguments inferred */;
        uint64_t v226 = v1 - 0x8a0;
        *(uint64_t*)v226 = v225;
        *(uint64_t*)(v225 + 8) = *(uint64_t*)v8;
        if (g_193bc50 != 0) {
            v225 = runtime_gcWriteBarrierDX(v225) /* arguments inferred */;
        } else {
            *(uint64_t*)v225 = *(uint64_t*)v222;
        }
        uint64_t v227 = runtime_makemap_small(v225) /* arguments inferred */;
        if (g_193bc50 != 0) {
            runtime_gcWriteBarrier(v227) /* arguments inferred */;
        } else {
            *(uint64_t*)(*(uint64_t*)v226 + 0x18) = v227;
        }
        uint64_t v228 = runtime_makemap_small(v227) /* arguments inferred */;
        if (g_193bc50 != 0) {
            runtime_gcWriteBarrier(v228) /* arguments inferred */;
        } else {
            *(uint64_t*)(*(uint64_t*)v226 + 0x20) = v228;
        }
        uint64_t v229 = runtime_makemap_small(v228) /* arguments inferred */;
        if (g_193bc50 != 0) {
            runtime_gcWriteBarrier(v229) /* arguments inferred */;
        } else {
            *(uint64_t*)(*(uint64_t*)v226 + 0x28) = v229;
        }
        uint64_t v230 = runtime_makemap_small(v229) /* arguments inferred */;
        if (g_193bc50 != 0) {
            runtime_gcWriteBarrier(v230) /* arguments inferred */;
        } else {
            *(uint64_t*)(*(uint64_t*)v226 + 0x30) = v230;
        }
        uint64_t v231 = runtime_makemap_small(v230) /* arguments inferred */;
        if (g_193bc50 != 0) {
            runtime_gcWriteBarrier(v231) /* arguments inferred */;
        } else {
            *(uint64_t*)(*(uint64_t*)v226 + 0x38) = v231;
        }
        uint64_t v232 = v1 - 0x4e0;
        *(uint64_t*)v127 = v219;
        sub_462aeb(v231) /* arguments inferred */;
        v219 = *(uint64_t*)v127;
        runtime_mapiterinit(0x7cd9c0, *(uint64_t*)v224, v232) /* arguments inferred */;
        while (true) {
            struct s_795c40_7 *v233 = (struct s_795c40_7 *)*(uint64_t*)v232;
            if (v233 == 0) break;
            uint64_t *v234 = *(uint64_t **)(v1 - 0x4d8);
            uint64_t v235 = v1 - 0x6d8;
            uint64_t v236 = v233->field_0;
            uint64_t v237 = v233->field_8;
            *(uint64_t*)v235 = *v234;
            uint64_t v238 = v1 - 0x6d0;
            *(uint128_t*)v238 = *(uint128_t*)(v234 + 1 /* 8 bytes */);
            uint64_t v239 = v1 - 0x6c0;
            *(uint128_t*)v239 = *(uint128_t*)(v234 + 3 /* 0x18 bytes */);
            *(uint128_t*)(v1 - 0x6b0) = *(uint128_t*)(v234 + 5 /* 0x28 bytes */);
            uint64_t v240 = v1 - 0x6a0;
            *(uint128_t*)v240 = *(uint128_t*)(v234 + 7 /* 0x38 bytes */);
            uint64_t v241;
            uint64_t v243;
            uint64_t v245;
            uint64_t v244;
            uint64_t v242 = runtime_mapaccess2_faststr(0x7cd660, *(uint64_t*)(*(uint64_t*)v60 + 0x88), v236, v237, v234, &rbx=v241, &rcx=v243, &rdi=v245, &rsi=v244) /* arguments inferred */;
            if ((uint8_t)v241 != 0) {
                uint64_t v246 = v1 - 0x9a8;
                *(uint64_t*)v246 = *(uint64_t*)v242;
                if (*(uint64_t*)v238 != 0) {
                    v247 = (struct s_795c40_8 *)runtime_newobject(0x7d3c40, /*?*/ v241, /*?*/ v243, /*?*/ v245, /*?*/ v244) /* arguments inferred */;
                    uint64_t v248 = v1 - 0x8f0;
                    *(uint64_t*)v248 = (uint64_t)v247;
                    v247->field_0 = 0;
                    v249 = *(uint64_t*)v238;
                    v250 = *(uint64_t **)v235;
                    if (v249 != 0) {
                        uint64_t v251 = v1 - 0x970;
                        *(uint64_t*)v251 = v249;
                        v252 = 0;
                        while (true) {
                            uint64_t v253 = v250[1];
                            v254 = (uint128_t)v253;
                            uint64_t v255 = *v250;
                            v256 = (uint128_t)v255;
                            v257 = v247->field_8;
                            uint64_t v258 = v257 + 1;
                            v259 = v247->field_0;
                            uint64_t v260 = v247->field_10;
                            if (v260 < v258) {
                                uint64_t v261 = v1 - 0x978;
                                *(uint64_t*)v261 = v252;
                                uint64_t v262 = v1 - 0x880;
                                *(uint64_t*)v262 = (uint64_t)v250;
                                uint64_t v263 = v1 - 0x980;
                                *(uint64_t*)v263 = v253;
                                uint64_t v264 = v1 - 0x988;
                                *(uint64_t*)v264 = v255;
                                uint64_t v265;
                                v259 = (uint64_t *)runtime_growslice(0x7dda00, v259, v257, v260, v258, v257, v259, &rbx=v257, &rcx=v265) /* arguments inferred */;
                                v247 = (struct s_795c40_8 *)*(uint64_t*)v248;
                                v247->field_10 = v265;
                                if (g_193bc50 != 0) {
                                    runtime_gcWriteBarrier(v259) /* arguments inferred */;
                                } else {
                                    v247->field_0 = (uint64_t)v259;
                                }
                                v249 = *(uint64_t*)v251;
                                v250 = *(uint64_t **)v262;
                                v254 = (uint128_t)*(uint64_t*)v263;
                                v256 = (uint128_t)*(uint64_t*)v264;
                                v252 = *(uint64_t*)v261;
                            }
                            v247->field_8 = v257 + 1;
                            uint64_t *v266 = v259 + (v257 + v257 * 2);
                            *v266 = v256;
                            v266[1] = v254;
                            v266[2] = 0;
                            v252 = v252 + 1;
                            if (v249 <= (int64_t)v252) break;
                            v250 = v250 + 2 /* 0x10 bytes */;
                        }
                    }
                    uint64_t v267 = runtime_mapassign_fast64(0x7ccb80, *(uint64_t*)(*(uint64_t*)v226 + 0x18), *(uint64_t*)v246) /* arguments inferred */;
                    if (g_193bc50 != 0) {
                        runtime_gcWriteBarrierCX(v267) /* arguments inferred */;
                    } else {
                        *(uint64_t*)v267 = *(uint64_t*)v248;
                    }
                }
                uint64_t v268 = v1 - 0x6b8;
                if (*(uint64_t*)v268 != 0) {
                    uint64_t v269 = runtime_newobject(0x7d3c40) /* arguments inferred */;
                    uint64_t v270 = v1 - 0x8f8;
                    *(uint64_t*)v270 = v269;
                    *(uint64_t*)v269 = 0;
                    v271 = (struct s_795c40_9 *)runtime_newobject(0x7d3c40) /* arguments inferred */;
                    uint64_t v272 = v1 - 0x900;
                    *(uint64_t*)v272 = (uint64_t)v271;
                    v271->field_0 = 0;
                    v273 = *(uint64_t*)v268;
                    v274 = *(uint64_t **)v239;
                    if (v273 != 0) {
                        *(uint64_t*)(v1 - 0x970) = v273;
                        v275 = (struct s_795c40_10 *)*(uint64_t*)v270;
                        v276 = 0;
                        while (true) {
                            uint64_t v277 = v1 - 0x978;
                            *(uint64_t*)v277 = v276;
                            uint64_t v278 = v1 - 0x878;
                            *(uint64_t*)v278 = (uint64_t)v274;
                            uint64_t v279 = v274[1];
                            v280 = (uint128_t)v279;
                            uint64_t v281 = v274[2];
                            v282 = (uint128_t)v281;
                            uint64_t v283 = v1 - 0x980;
                            *(uint64_t*)v283 = v281;
                            uint64_t v284 = *v274;
                            v285 = (uint128_t)v284;
                            uint64_t v286 = v1 - 0x988;
                            *(uint64_t*)v286 = v284;
                            v287 = v275->field_8;
                            uint64_t v288 = v287 + 1;
                            v289 = v275->field_0;
                            uint64_t v290 = v275->field_10;
                            if (v290 < v288) {
                                uint64_t v291 = v1 - 0x990;
                                *(uint64_t*)v291 = v279;
                                uint64_t v292;
                                v289 = (uint64_t *)runtime_growslice(0x7dda00, v289, v287, v290, v288, v275, v287, v289, &rbx=v287, &rcx=v292) /* arguments inferred */;
                                v275 = (struct s_795c40_10 *)*(uint64_t*)v270;
                                v275->field_10 = v292;
                                if (g_193bc50 != 0) {
                                    runtime_gcWriteBarrier(v289) /* arguments inferred */;
                                } else {
                                    v275->field_0 = (uint64_t)v289;
                                }
                                v273 = *(uint64_t*)(v1 - 0x970);
                                v274 = *(uint64_t **)v278;
                                v280 = (uint128_t)*(uint64_t*)v291;
                                v282 = (uint128_t)*(uint64_t*)v283;
                                v285 = (uint128_t)*(uint64_t*)v286;
                                v271 = (struct s_795c40_9 *)*(uint64_t*)v272;
                                v276 = *(uint64_t*)v277;
                            }
                            uint64_t v293 = v287 + 1;
                            v275->field_8 = v293;
                            uint64_t *v294 = v289 + (v287 + v287 * 2);
                            *v294 = v285;
                            v294[1] = v280;
                            v294[2] = 0;
                            v295 = v271->field_8;
                            uint64_t v296 = v295 + 1;
                            v297 = v271->field_0;
                            uint64_t v298 = v271->field_10;
                            if (v298 < v296) {
                                uint64_t v299;
                                v297 = (uint64_t *)runtime_growslice(0x7dda00, v297, v295, v298, v296, v275, v295, v297, v293, &rbx=v295, &rcx=v299) /* arguments inferred */;
                                v271 = (struct s_795c40_9 *)*(uint64_t*)v272;
                                v271->field_10 = v299;
                                if (g_193bc50 != 0) {
                                    runtime_gcWriteBarrier(v297) /* arguments inferred */;
                                } else {
                                    v271->field_0 = (uint64_t)v297;
                                }
                                v273 = *(uint64_t*)(v1 - 0x970);
                                v274 = *(uint64_t **)v278;
                                v275 = (struct s_795c40_10 *)*(uint64_t*)v270;
                                v282 = (uint128_t)*(uint64_t*)v283;
                                v285 = (uint128_t)*(uint64_t*)v286;
                                v276 = *(uint64_t*)v277;
                            }
                            v271->field_8 = v295 + 1;
                            uint64_t *v300 = v297 + (v295 + v295 * 2);
                            *v300 = v285;
                            v300[1] = v282;
                            v300[2] = 0;
                            v276 = v276 + 1;
                            if (v273 <= (int64_t)v276) break;
                            v274 = v274 + 3 /* 0x18 bytes */;
                        }
                    }
                    struct s_795c40_11 *v301 = (struct s_795c40_11 *)*(uint64_t*)v226;
                    uint64_t v302 = v1 - 0x860;
                    uint64_t v303 = v301->field_20;
                    *(uint64_t*)v302 = v301->field_28;
                    uint64_t v304 = runtime_mapassign_fast64(0x7ccb80, v303, *(uint64_t*)v246) /* arguments inferred */;
                    if (g_193bc50 != 0) {
                        runtime_gcWriteBarrierDX(v304) /* arguments inferred */;
                    } else {
                        *(uint64_t*)v304 = *(uint64_t*)v270;
                    }
                    uint64_t v305 = runtime_mapassign_fast64(0x7ccb80, *(uint64_t*)v302, *(uint64_t*)v246) /* arguments inferred */;
                    if (g_193bc50 != 0) {
                        runtime_gcWriteBarrierCX(v305) /* arguments inferred */;
                    } else {
                        *(uint64_t*)v305 = *(uint64_t*)v272;
                    }
                }
                if (*(uint64_t*)v240 != 0) {
                    uint64_t v306 = runtime_newobject(0x7d3c40) /* arguments inferred */;
                    uint64_t v307 = v1 - 0x8e0;
                    *(uint64_t*)v307 = v306;
                    *(uint64_t*)v306 = 0;
                    v308 = (struct s_795c40_12 *)runtime_newobject(0x7d3c40) /* arguments inferred */;
                    uint64_t v309 = v1 - 0x8e8;
                    *(uint64_t*)v309 = (uint64_t)v308;
                    v308->field_0 = 0;
                    v310 = *(uint64_t*)v240;
                    v311 = *(uint64_t **)(v1 - 0x6a8);
                    if (v310 != 0) {
                        *(uint64_t*)(v1 - 0x970) = v310;
                        v312 = (struct s_795c40_13 *)*(uint64_t*)v307;
                        v313 = 0;
                        while (true) {
                            v314 = (uint128_t)v311[1];
                            v315 = (uint128_t)v311[2];
                            uint64_t v316 = *v311;
                            v317 = (uint128_t)v316;
                            flags_t v318 = __x86_float_bits64_compare_unordered__flags(mxcsr=v7, xmm0=v314, src=(uint64_t)0);
                            if (!__x86_cond_ne(v318) && !__x86_cond_p(v318)) {
                                flags_t v319 = __x86_float_bits64_compare_unordered__flags(mxcsr=v7, xmm1=v315, src=(uint64_t)0);
                                if (!__x86_cond_ne(v319) && !__x86_cond_p(v319)) {
                                    v314 = (uint128_t)g_aa9838;
                                    v315 = (uint128_t)g_aa9838;
                                }
                            }
                            uint64_t v320 = v1 - 0x978;
                            *(uint64_t*)v320 = v313;
                            uint64_t v321 = v1 - 0x870;
                            *(uint64_t*)v321 = (uint64_t)v311;
                            uint64_t v322 = v1 - 0x980;
                            *(uint64_t*)v322 = v316;
                            uint64_t v323 = v1 - 0xa20;
                            *(uint64_t*)v323 = v315;
                            v324 = v312->field_8;
                            uint64_t v325 = v324 + 1;
                            v326 = v312->field_0;
                            uint64_t v327 = v312->field_10;
                            if (v327 < v325) {
                                uint64_t v328 = v1 - 0xa18;
                                *(uint64_t*)v328 = v314;
                                uint64_t v329;
                                v326 = (uint64_t *)runtime_growslice(0x7dda00, v326, v324, v327, v325, v312, v324, v326, &rbx=v324, &rcx=v329) /* arguments inferred */;
                                v312 = (struct s_795c40_13 *)*(uint64_t*)v307;
                                v312->field_10 = v329;
                                if (g_193bc50 != 0) {
                                    runtime_gcWriteBarrier(v326) /* arguments inferred */;
                                } else {
                                    v312->field_0 = (uint64_t)v326;
                                }
                                v310 = *(uint64_t*)(v1 - 0x970);
                                v311 = *(uint64_t **)v321;
                                v314 = (uint128_t)*(uint64_t*)v328;
                                v315 = (uint128_t)*(uint64_t*)v323;
                                v317 = (uint128_t)*(uint64_t*)v322;
                                v308 = (struct s_795c40_12 *)*(uint64_t*)v309;
                                v313 = *(uint64_t*)v320;
                            }
                            uint64_t v330 = v324 + 1;
                            v312->field_8 = v330;
                            uint64_t *v331 = v326 + (v324 + v324 * 2);
                            *v331 = v317;
                            v331[1] = v314;
                            v331[2] = 0;
                            v332 = v308->field_8;
                            uint64_t v333 = v332 + 1;
                            v334 = v308->field_0;
                            uint64_t v335 = v308->field_10;
                            if (v335 < v333) {
                                uint64_t v336;
                                v334 = (uint64_t *)runtime_growslice(0x7dda00, v334, v332, v335, v333, v312, v332, v334, v330, &rbx=v332, &rcx=v336) /* arguments inferred */;
                                v308 = (struct s_795c40_12 *)*(uint64_t*)v309;
                                v308->field_10 = v336;
                                if (g_193bc50 != 0) {
                                    runtime_gcWriteBarrier(v334) /* arguments inferred */;
                                } else {
                                    v308->field_0 = (uint64_t)v334;
                                }
                                v310 = *(uint64_t*)(v1 - 0x970);
                                v311 = *(uint64_t **)v321;
                                v312 = (struct s_795c40_13 *)*(uint64_t*)v307;
                                v315 = (uint128_t)*(uint64_t*)v323;
                                v317 = (uint128_t)*(uint64_t*)v322;
                                v313 = *(uint64_t*)v320;
                            }
                            v308->field_8 = v332 + 1;
                            uint64_t *v337 = v334 + (v332 + v332 * 2);
                            *v337 = v317;
                            v337[1] = v315;
                            v337[2] = 0;
                            v313 = v313 + 1;
                            if (v310 <= (int64_t)v313) break;
                            v311 = v311 + 3 /* 0x18 bytes */;
                        }
                    }
                    struct s_795c40_14 *v338 = (struct s_795c40_14 *)*(uint64_t*)v226;
                    uint64_t v339 = v1 - 0x868;
                    uint64_t v340 = v338->field_30;
                    *(uint64_t*)v339 = v338->field_38;
                    uint64_t v341 = runtime_mapassign_fast64(0x7ccb80, v340, *(uint64_t*)v246) /* arguments inferred */;
                    if (g_193bc50 != 0) {
                        runtime_gcWriteBarrierDX(v341) /* arguments inferred */;
                    } else {
                        *(uint64_t*)v341 = *(uint64_t*)v307;
                    }
                    uint64_t v342 = runtime_mapassign_fast64(0x7ccb80, *(uint64_t*)v339, *(uint64_t*)v246) /* arguments inferred */;
                    if (g_193bc50 != 0) {
                        runtime_gcWriteBarrierCX(v342) /* arguments inferred */;
                    } else {
                        *(uint64_t*)v342 = *(uint64_t*)v309;
                    }
                }
            }
            runtime_mapiternext(v232) /* arguments inferred */;
        }
        uint64_t v343 = v1 - 0x7e0;
        *(uint128_t*)v343 = unknown_xmm15_79650a;
        uint64_t v344 = v1 - 0x7d8;
        *(uint128_t*)v344 = unknown_xmm15_79650a;
        uint64_t v345 = v1 - 0x7c8;
        *(uint128_t*)v345 = unknown_xmm15_79650a;
        v346 = *(uint64_t **)v226;
        *(uint64_t*)v343 = v346[3];
        *(uint64_t*)v344 = v346[4];
        *(uint64_t*)(v1 - 0x7d0) = v346[5];
        *(uint64_t*)v345 = v346[6];
        v347 = v346[7];
        *(uint64_t*)(v1 - 0x7c0) = v347;
        v348 = 0;
        while ((int64_t)v348 < 5) {
            *(uint64_t*)(v1 - 0x970) = v348;
            uint64_t v349 = v1 - 0x540;
            uint64_t v350 = *(uint64_t*)(v9 + v348 * 8 + 0x288);
            *(uint64_t*)v127 = v219;
            sub_462aeb(v348, v350) /* arguments inferred */;
            v219 = *(uint64_t*)v127;
            runtime_mapiterinit(0x7ccb80) /* arguments inferred */;
            while (*(uint64_t*)v349 != 0) {
                struct s_795c40_15 *v351 = (struct s_795c40_15 *)*(uint64_t*)(*(uint64_t*)(v1 - 0x538));
                v352 = (v351 == 0 || v351->field_8 == 0) ? 0 : (uint128_t)*(uint64_t*)(v351->field_0 + (v351->field_8 + v351->field_8 * 2) * 8 - 0x18);
                uint64_t *v353 = (uint64_t *)(*(uint64_t*)v226 + 0x10);
                flags_t v354 = __x86_float_bits64_compare_unordered__flags(mxcsr=v7, xmm0=v352, src=(uint64_t)*v353);
                if (!__x86_cond_be(v354)) *v353 = v352;
                runtime_mapiternext(v349) /* arguments inferred */;
            }
            v347 = *(uint64_t*)(v1 - 0x970);
            v348 = v347 + 1;
            v346 = *(uint64_t **)v226;
        }
        uint64_t *v355 = v346 + 2 /* 0x10 bytes */;
        flags_t v356 = __x86_float_bits64_compare_unordered__flags(mxcsr=v7, xmm1=(uint128_t)g_aa93d8, src=(uint64_t)*v355);
        if (!__x86_cond_b(v356)) *v355 = g_aa9838;
        uint64_t v357 = runtime_mapassign_faststr(0x7cd360, *(uint64_t*)(*(uint64_t*)v60 + 0x80), *(uint64_t*)v222, *(uint64_t*)v8, v347) /* arguments inferred */;
        if (g_193bc50 != 0) {
            runtime_gcWriteBarrierCX(v357) /* arguments inferred */;
        } else {
            *(uint64_t*)v357 = *(uint64_t*)v226;
        }
        runtime_mapiternext(v217) /* arguments inferred */;
    }
    struct s_795c40_16 *v358 = (struct s_795c40_16 *)*(uint64_t*)v60;
    if (v358->field_40 == 0 || v358->field_10 == 0) {
        uint64_t v359 = v1 - 0x830;
        *(uint128_t*)v359 = unknown_xmm15_796346;
        uint64_t v360 = runtime_convTstring(*(uint64_t*)v13, *(uint64_t*)v12) /* arguments inferred */;
        *(uint64_t*)v359 = 0x7c3440;
        *(uint64_t*)(v1 - 0x828) = v360;
        if (g_193afa6 != 0) {
            uint64_t v361 = runtime_concatstring3(v1 - 0x968, 0x7fc0a2, 6, 0x80d3d1, 0x18, 0xaaa5a0, 1) /* arguments inferred */;
            fmt_Fprintf(0xaab880, g_18e4428, v361) /* arguments inferred */;
        }
        *(uint64_t*)v15 = 0;
        *(uint8_t*)v14 = 0;
        uint64_t v362 = *(uint64_t*)(*(uint64_t*)v11);
        ((uint64_t (*)())v362)(v362) /* arguments inferred */;
        return *(uint64_t*)v15;
    }
    uint64_t v363 = runtime_mapassign_faststr(0x7cd3c0, g_18e3f10, *(uint64_t*)v13, *(uint64_t*)v12) /* arguments inferred */;
    if (g_193bc50 != 0) {
        v364 = *(uint64_t*)v60;
        runtime_gcWriteBarrier(v364) /* arguments inferred */;
    } else {
        v364 = *(uint64_t*)v60;
        *(uint64_t*)v363 = v364;
    }
    *(uint64_t*)v15 = v364;
    *(uint8_t*)v14 = 0;
    uint64_t v365 = *(uint64_t*)(*(uint64_t*)v11);
    ((uint64_t (*)())v365)(v365) /* arguments inferred */;
    return *(uint64_t*)v15;
}
