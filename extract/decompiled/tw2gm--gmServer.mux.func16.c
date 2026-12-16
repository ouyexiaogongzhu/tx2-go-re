struct s_8bdd60_1 {
    struct s_8bdd60_2 *field_0;
    uint64_t field_8;
    struct s_8bdd60_3 *field_10;
};
struct s_8bdd60_2 {
    uint16_t field_0;
    uint8_t field_2;
};
struct s_8bdd60_3 {
    uint8_t pad_0[0x60];
    uint64_t field_60;
    uint64_t field_68;
};
struct s_8bdd60_4 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bdd60_5 {
    uint64_t field_0;
    struct s_8bdd60_6 *field_8;
};
struct s_8bdd60_6 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bdd60_7 {
    uint64_t field_0;
    struct s_8bdd60_8 *field_8;
};
struct s_8bdd60_8 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bdd60_9 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bdd60_10 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bdd60_11 {
    uint8_t pad_0[0x10];
    uint64_t field_10;
    uint64_t field_18;
};
struct s_8bdd60_12 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bdd60_13 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bdd60_14 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bdd60_15 {
    uint8_t pad_0[0x10];
    uint64_t field_10;
    uint64_t field_18;
};
struct s_8bdd60_16 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bdd60_17 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 76 calls with inferred arguments
uint64_t main___gmServer__mux_func16(uint64_t rax, uint64_t rbx, struct s_8bdd60_1 *rcx) {
    extern uint32_t g_e0ff30;
    uint64_t v9, v16, v27, v29, v31, v32, v33, v34, v35, v36, v37, v38, v39, v40, v41, v42, v43, v44, v45, v46, v54, v59, v60, v63, v66, v67, v97, v103, v145;
    uint128_t v53, v78, v86, v87, v110, v119;
    flags_t v146;
    struct s_8bdd60_16 *v93;
    uint64_t *v30;
    uint64_t *v64;
    uint64_t *v94;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    uint64_t v6 = rdx;
    struct s_8bdd60_1 *v7 = rcx;
    uint64_t v8 = mxcsr;
    while (true) {
        v9 = v1 - 0x130;
        if (v9 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = (uint64_t)v7;
        runtime_morestack(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_8becf5 + 8);
        v4 = *(uint64_t*)(unknown_rsp_8becf5 + 0x10);
        v7 = (struct s_8bdd60_1 *)*(uint64_t*)(unknown_rsp_8becf5 + 0x18);
        v1 = unknown_rsp_8becf5;
        v2 = unknown_r14_8becf5;
        v3 = unknown_rbp_8becf5;
        v6 = unknown_rdx_8becf5;
        v8 = unknown_mxcsr_8becf5;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v10 = v1 + 0x10;
    *(uint64_t*)v10 = v4;
    uint64_t v11 = v1 + 8;
    *(uint64_t*)v11 = v5;
    uint64_t v12 = *(uint64_t*)(v6 + 8);
    uint64_t v13 = v1 - 0xc0;
    *(uint64_t*)v13 = v12;
    struct s_8bdd60_2 *v14 = v7->field_0;
    if (v7->field_8 == 3 && v14->field_0 == 0x4547 && v14->field_2 == 0x54) {
        struct s_8bdd60_3 *v15 = v7->field_10;
        if (v15->field_68 != 0) {
            v16 = runtime_concatstring3(0, &g_950ee6, 0xc, &g_94c00f, 1, v15->field_60, v15->field_68, v15) /* arguments inferred */;
            v12 = *(uint64_t*)v13;
        } else {
            v16 = (uint64_t)&g_950ee6;
        }
        uint64_t v17;
        uint64_t v18 = main___gmServer__gather(v12, v16, &rbx=v17) /* arguments inferred */;
        uint64_t v19 = v1 - 0xe0;
        *(uint64_t*)v19 = v18;
        uint64_t v20 = v1 - 0x158;
        *(uint64_t*)v20 = v17;
        uint64_t v21 = runtime_makeslice(&g_8f6560, 0, 0x200) /* arguments inferred */;
        uint64_t v22 = v1 - 0x80;
        *(uint64_t*)v22 = v21;
        uint64_t v23 = v1 - 0x38;
        *(uint128_t*)v23 = unknown_xmm15_8bde40;
        *(uint128_t*)(v1 - 0x28) = unknown_xmm15_8bde40;
        *(uint128_t*)(v1 - 0x18) = unknown_xmm15_8bde40;
        uint64_t v24 = runtime_makemap(&g_8fc760, 0x200, v23) /* arguments inferred */;
        uint64_t v25 = v1 - 0xb0;
        *(uint64_t*)v25 = v24;
        uint64_t v26 = v1 - 0x68;
        *(uint128_t*)v26 = unknown_xmm15_8bde80;
        *(uint128_t*)(v1 - 0x58) = unknown_xmm15_8bde80;
        *(uint128_t*)(v1 - 0x48) = unknown_xmm15_8bde80;
        v27 = runtime_makemap(&g_8fc7c0, 0x200, v26) /* arguments inferred */;
        uint64_t v28 = v1 - 0xf8;
        *(uint64_t*)v28 = v27;
        v29 = *(uint64_t*)v20;
        v30 = *(uint64_t **)v19;
        v31 = *(uint64_t*)v22;
        v32 = 0;
        v33 = 0;
        v34 = 0;
        v35 = 0;
        v36 = 0x200;
        v37 = 0;
        v38 = 0;
        v39 = 0;
        while (true) {
            v40 = v1 - 0x138;
            *(uint64_t*)v40 = v35;
            v41 = v1 - 0xb8;
            *(uint64_t*)v41 = v38;
            v42 = v1 - 0x168;
            *(uint64_t*)v42 = v36;
            v43 = v1 - 0x170;
            *(uint64_t*)v43 = v37;
            v44 = v1 - 0xf0;
            *(uint64_t*)v44 = v31;
            *(uint64_t*)v9 = v39;
            v45 = v1 - 0x150;
            *(uint64_t*)v45 = v32;
            v46 = v1 - 0x148;
            *(uint64_t*)v46 = v33;
            if ((int64_t)v29 <= (int64_t)v34) break;
            uint64_t v47 = v30[v34];
            if (v47 != 0) {
                uint64_t v48 = v1 - 0x140;
                *(uint64_t*)v48 = v34;
                uint64_t v49 = v1 - 0xd8;
                *(uint64_t*)v49 = v47;
                struct s_8bdd60_4 *v50 = (struct s_8bdd60_4 *)runtime_mapaccess1_faststr(&g_8fd7e0, v47, &g_950125, 0xa, v30) /* arguments inferred */;
                uint64_t *v51 = v50->field_8;
                bool v52 = v50->field_0 != (uint64_t)&g_8eab00;
                v53 = (v52) ? 0 : (uint128_t)*v51;
                if (v52) {
                    v54 = *(uint64_t*)v45;
                } else {
                    uint64_t v55 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v8, src=(uint64_t)v53);
                    v54 = *(uint64_t*)v45;
                    if ((int64_t)v54 < (int64_t)v55) v54 = v55;
                }
                *(uint64_t*)v45 = v54;
                struct s_8bdd60_5 *v56 = (struct s_8bdd60_5 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v49, &g_94ca37, 4, (uint64_t)&g_8eab00, v54) /* arguments inferred */;
                struct s_8bdd60_6 *v57 = v56->field_8;
                bool v58 = v56->field_0 != (uint64_t)&g_8ec380;
                if (v58) {
                    v59 = 0;
                    v60 = 0;
                } else {
                    v60 = v57->field_0;
                    v59 = v57->field_8;
                }
                if (v58 || v59 == 0) {
                    v59 = *(uint64_t*)v40;
                    v60 = *(uint64_t*)v41;
                }
                *(uint64_t*)v41 = v60;
                *(uint64_t*)v40 = v59;
                struct s_8bdd60_7 *v61 = (struct s_8bdd60_7 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v49, &g_94cb03, 4, (uint64_t)&g_8ec380, v60) /* arguments inferred */;
                struct s_8bdd60_8 *v62 = v61->field_8;
                if (v61->field_0 != (uint64_t)&g_8e84c0) {
                    v63 = 0;
                    v64 = 0;
                } else {
                    v64 = v62->field_0;
                    v63 = v62->field_8;
                }
                if (v63 == 0) {
                    v36 = *(uint64_t*)v42;
                    v37 = *(uint64_t*)v43;
                    v31 = *(uint64_t*)v44;
                    v39 = *(uint64_t*)v9;
                } else {
                    uint64_t v65 = v1 - 0x128;
                    *(uint64_t*)v65 = v63;
                    v39 = *(uint64_t*)v9;
                    v31 = *(uint64_t*)v44;
                    v37 = *(uint64_t*)v43;
                    v36 = *(uint64_t*)v42;
                    v66 = 0;
                    while (true) {
                        v67 = v64[1];
                        uint64_t v68 = *v64;
                        if (v68 != (uint64_t)&g_8fd7e0) v67 = 0;
                        if (v68 == (uint64_t)&g_8fd7e0) {
                            uint64_t v69 = v1 - 0x100;
                            *(uint64_t*)v69 = v66;
                            uint64_t v70 = v1 - 0x98;
                            *(uint64_t*)v70 = (uint64_t)v64;
                            uint64_t v71 = v1 - 0xc8;
                            *(uint64_t*)v71 = v67;
                            uint64_t v72 = v1 - 0x108;
                            *(uint64_t*)v72 = v36;
                            uint64_t v73 = v1 - 0x110;
                            *(uint64_t*)v73 = v37;
                            uint64_t v74 = v1 - 0xa0;
                            *(uint64_t*)v74 = v31;
                            uint64_t v75 = v1 - 0x118;
                            *(uint64_t*)v75 = v39;
                            struct s_8bdd60_9 *v76 = (struct s_8bdd60_9 *)runtime_mapaccess1_faststr((uint64_t)&g_8fd7e0, v67, &g_94e3ca, 7, &g_8e84c0, v64) /* arguments inferred */;
                            uint64_t *v77 = v76->field_8;
                            v78 = (v76->field_0 != (uint64_t)&g_8eab00) ? 0 : (uint128_t)*v77;
                            uint64_t v79 = __x86_float_bits64_integer_bits64_to_signed_truncate__rcx(mxcsr=v8, src=(uint64_t)v78);
                            uint64_t v80 = v1 - 0x160;
                            *(uint64_t*)v80 = v79;
                            uint8_t v81;
                            uint64_t v82 = runtime_mapaccess2_fast64(&g_8fc760, *(uint64_t*)v25, v79, &rbx=v81) /* arguments inferred */;
                            if (v81 == 0) {
                                struct s_8bdd60_14 *v83 = (struct s_8bdd60_14 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v71, &g_94d221, 5) /* arguments inferred */;
                                uint64_t *v84 = v83->field_8;
                                bool v85 = v83->field_0 != (uint64_t)&g_8eab00;
                                v86 = (v85) ? 0 : (uint128_t)*v84;
                                if (v85) {
                                    v87 = 0;
                                } else {
                                    struct s_8bdd60_15 *v88 = (struct s_8bdd60_15 *)*(uint64_t*)v13;
                                    uint64_t v89 = *(uint64_t*)v48;
                                    if (v89 >= v88->field_18) {
                                        runtime_panicIndex(v89) /* arguments inferred */;
                                        __no_fallthrough(); /* inferred after call */
                                    }
                                    uint64_t v90 = __x86_float_bits64_integer_bits64_to_signed_truncate__r9(mxcsr=v8, src=(uint64_t)v86);
                                    uint64_t v91 = v89 + v89 * 4;
                                    uint64_t v92 = v88->field_10 + v91 * 8;
                                    v87 = (*(uint32_t*)v92 != (uint32_t)v90 || (v93 = (struct s_8bdd60_16 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v71, &g_94cacf, 4, (uint64_t)&g_8eab00, v92, v90, v91) /* arguments inferred */, v94 = v93->field_8, v93->field_0 != (uint64_t)&g_8eab00)) ? 0 : (uint128_t)*v94;
                                }
                                *(uint64_t*)v22 = runtime_convT64(v87) /* arguments inferred */;
                                uint64_t *v95 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v71, &g_94cacf, 4) /* arguments inferred */;
                                *v95 = (uint64_t)&g_8eab00;
                                if (g_e0ff30 != 0) {
                                    runtime_gcWriteBarrierDX(v95) /* arguments inferred */;
                                } else {
                                    v95[1] = *(uint64_t*)v22;
                                }
                                uint64_t v96 = runtime_mapassign_fast64(&g_8fc760, *(uint64_t*)v25, *(uint64_t*)v80) /* arguments inferred */;
                                if (g_e0ff30 != 0) {
                                    v97 = *(uint64_t*)v71;
                                    runtime_gcWriteBarrier(v97) /* arguments inferred */;
                                } else {
                                    v97 = *(uint64_t*)v71;
                                    *(uint64_t*)v96 = v97;
                                }
                                uint64_t v98;
                                uint64_t v99 = main_npcRowSig(v97, &rbx=v98) /* arguments inferred */;
                                uint64_t v100 = v1 - 0xa8;
                                *(uint64_t*)v100 = v99;
                                uint64_t v101 = v1 - 0x120;
                                *(uint64_t*)v101 = v98;
                                struct s_8bdd60_17 *v102 = (struct s_8bdd60_17 *)runtime_mapassign_fast64(&g_8fc7c0, *(uint64_t*)v28, *(uint64_t*)v80) /* arguments inferred */;
                                v102->field_8 = *(uint64_t*)v101;
                                if (g_e0ff30 != 0) {
                                    runtime_gcWriteBarrierDX(v102) /* arguments inferred */;
                                } else {
                                    v102->field_0 = *(uint64_t*)v100;
                                }
                                v103 = *(uint64_t*)v73;
                                v37 = v103 + 1;
                                v36 = *(uint64_t*)v72;
                                if (v36 < v37) {
                                    uint64_t v104;
                                    v31 = runtime_growslice(&g_8f6560, *(uint64_t*)v74, v103, v36, v37, &rbx=v104, &rcx=v36) /* arguments inferred */;
                                    v37 = v104 + 1;
                                    v103 = *(uint64_t*)v73;
                                } else {
                                    v31 = *(uint64_t*)v74;
                                }
                                uint64_t v105 = v31 + (v103 << 4);
                                *(uint64_t*)v105 = (uint64_t)&g_8fd7e0;
                                if (g_e0ff30 != 0) {
                                    v31 = runtime_gcWriteBarrierR9(v31, &rcx=v36, &rsi=v37) /* arguments inferred */;
                                } else {
                                    *(uint64_t*)(v105 + 8) = *(uint64_t*)v71;
                                }
                                v63 = *(uint64_t*)v65;
                                v64 = *(uint64_t **)v70;
                                v39 = *(uint64_t*)v75;
                                v66 = *(uint64_t*)v69;
                            } else {
                                uint64_t v106 = v1 - 0xe8;
                                *(uint64_t*)v106 = *(uint64_t*)v82;
                                struct s_8bdd60_10 *v107 = (struct s_8bdd60_10 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v71, &g_94d221, 5) /* arguments inferred */;
                                uint64_t *v108 = v107->field_8;
                                bool v109 = v107->field_0 != (uint64_t)&g_8eab00;
                                v110 = (v109) ? 0 : (uint128_t)*v108;
                                if (!v109) {
                                    struct s_8bdd60_11 *v111 = (struct s_8bdd60_11 *)*(uint64_t*)v13;
                                    uint64_t v112 = *(uint64_t*)v48;
                                    if (v112 >= v111->field_18) {
                                        runtime_panicIndex(v112) /* arguments inferred */;
                                        __no_fallthrough(); /* inferred after call */
                                    }
                                    uint64_t v113 = __x86_float_bits64_integer_bits64_to_signed_truncate__r9(mxcsr=v8, src=(uint64_t)v110);
                                    uint64_t v114 = v112 + v112 * 4;
                                    uint64_t v115 = v111->field_10 + v114 * 8;
                                    if (*(uint32_t*)v115 == (uint32_t)v113) {
                                        struct s_8bdd60_12 *v116 = (struct s_8bdd60_12 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v71, &g_94cacf, 4, (uint64_t)&g_8eab00, v115, v113, v114) /* arguments inferred */;
                                        uint64_t *v117 = v116->field_8;
                                        bool v118 = v116->field_0 != (uint64_t)&g_8eab00;
                                        v119 = (v118) ? 0 : (uint128_t)*v117;
                                        if (!v118) {
                                            flags_t v120 = __x86_float_bits64_compare_unordered__flags(mxcsr=v8, xmm0=v119, src=(uint64_t)0);
                                            if (!__x86_cond_be(v120)) {
                                                *(uint64_t*)v22 = runtime_convT64(v119) /* arguments inferred */;
                                                uint64_t *v121 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v106, &g_94cacf, 4) /* arguments inferred */;
                                                *v121 = (uint64_t)&g_8eab00;
                                                if (g_e0ff30 != 0) {
                                                    runtime_gcWriteBarrierDX(v121) /* arguments inferred */;
                                                } else {
                                                    v121[1] = *(uint64_t*)v22;
                                                }
                                            }
                                        }
                                    }
                                }
                                uint64_t v122;
                                uint64_t v123 = main_npcRowSig(*(uint64_t*)v71, &rbx=v122) /* arguments inferred */;
                                uint64_t v124 = v1 - 0xa8;
                                *(uint64_t*)v124 = v123;
                                uint64_t v125 = v1 - 0x120;
                                *(uint64_t*)v125 = v122;
                                struct s_8bdd60_13 *v126 = (struct s_8bdd60_13 *)runtime_mapaccess1_fast64(&g_8fc7c0, *(uint64_t*)v28, *(uint64_t*)v80) /* arguments inferred */;
                                v39 = (*(uint64_t*)v125 != v126->field_8 || (uint8_t)runtime_memequal(v126->field_0, *(uint64_t*)v124, v126->field_8) /* arguments inferred */ == 0) ? *(uint64_t*)v75 + 1 : *(uint64_t*)v75;
                                v66 = *(uint64_t*)v69;
                                v63 = *(uint64_t*)v65;
                                v64 = *(uint64_t **)v70;
                                v36 = *(uint64_t*)v72;
                                v37 = *(uint64_t*)v73;
                                v31 = *(uint64_t*)v74;
                            }
                        }
                        v66 = v66 + 1;
                        if ((int64_t)v63 <= (int64_t)v66) break;
                        v64 = v64 + 2 /* 0x10 bytes */;
                    }
                }
                v33 = *(uint64_t*)v46 + 1;
                v30 = *(uint64_t **)v19;
                v35 = *(uint64_t*)v40;
                v38 = *(uint64_t*)v41;
                v32 = *(uint64_t*)v45;
                v27 = *(uint64_t*)v28;
                v34 = *(uint64_t*)v48;
                v29 = *(uint64_t*)v20;
            }
            v34 = v34 + 1;
        }
        if (v33 == 0) {
            uint64_t v128;
            uint64_t v127 = runtime_makemap_small(v27, v33, v34, v31, v30, &rsi=v128) /* arguments inferred */;
            uint64_t v129 = v1 - 0x90;
            *(uint64_t*)v129 = v127;
            uint64_t *v130 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, v127, &g_94c153, 2, /*?*/ v128) /* arguments inferred */;
            *v130 = (uint64_t)&g_8ea1c0;
            if (g_e0ff30 != 0) {
                runtime_gcWriteBarrierDX(v130) /* arguments inferred */;
            } else {
                v130[1] = (uint64_t)&g_d81120;
            }
            uint64_t *v131 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v129, &g_94c540, 3) /* arguments inferred */;
            *v131 = (uint64_t)&g_8ec380;
            if (g_e0ff30 != 0) {
                runtime_gcWriteBarrierDX(v131) /* arguments inferred */;
            } else {
                v131[1] = (uint64_t)&g_aaac20;
            }
            return main___gmServer__writeJSON(*(uint64_t*)v13, *(uint64_t*)v11, *(uint64_t*)v10, 0x1f7, &g_8fd7e0, *(uint64_t*)v129) /* arguments inferred */;
        }
        uint64_t v133;
        uint64_t v132 = runtime_makemap_small(v27, v33, v34, v31, v30, &rsi=v133) /* arguments inferred */;
        uint64_t v134 = v1 - 0xd0;
        *(uint64_t*)v134 = v132;
        uint64_t *v135 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, v132, &g_94c153, 2, /*?*/ v133) /* arguments inferred */;
        *v135 = (uint64_t)&g_8ea1c0;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierDX(v135) /* arguments inferred */;
        } else {
            v135[1] = (uint64_t)&g_d81128;
        }
        *(uint64_t*)v22 = runtime_convT64(*(uint64_t*)v43) /* arguments inferred */;
        uint64_t *v136 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v134, &g_94cf51, 5) /* arguments inferred */;
        *v136 = (uint64_t)&g_8eba80;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierDX(v136) /* arguments inferred */;
        } else {
            v136[1] = *(uint64_t*)v22;
        }
        *(uint64_t*)v22 = runtime_convTslice(*(uint64_t*)v44, *(uint64_t*)v43, *(uint64_t*)v42) /* arguments inferred */;
        uint64_t *v137 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v134, &g_94cb03, 4) /* arguments inferred */;
        *v137 = (uint64_t)&g_8e84c0;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierCX(v137) /* arguments inferred */;
        } else {
            v137[1] = *(uint64_t*)v22;
        }
        *(uint64_t*)v22 = runtime_convTstring(*(uint64_t*)v41, *(uint64_t*)v40) /* arguments inferred */;
        uint64_t *v138 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v134, &g_94ca37, 4) /* arguments inferred */;
        *v138 = (uint64_t)&g_8ec380;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierDX(v138) /* arguments inferred */;
        } else {
            v138[1] = *(uint64_t*)v22;
        }
        *(uint64_t*)v22 = runtime_convT64(*(uint64_t*)v45) /* arguments inferred */;
        uint64_t *v139 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v134, &g_950125, 0xa) /* arguments inferred */;
        *v139 = (uint64_t)&g_8eba80;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierDX(v139) /* arguments inferred */;
        } else {
            v139[1] = *(uint64_t*)v22;
        }
        *(uint64_t*)v22 = runtime_convT64(*(uint64_t*)v46) /* arguments inferred */;
        uint64_t *v140 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v134, &g_94ecff, 8) /* arguments inferred */;
        *v140 = (uint64_t)&g_8eba80;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierDX(v140) /* arguments inferred */;
        } else {
            v140[1] = *(uint64_t*)v22;
        }
        *(uint64_t*)v22 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v13 + 0x18)) /* arguments inferred */;
        uint64_t *v141 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v134, 0x94f665, 9) /* arguments inferred */;
        *v141 = 0x8eba80;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierDX(v141) /* arguments inferred */;
        } else {
            v141[1] = *(uint64_t*)v22;
        }
        uint64_t *v142 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v134, 0x94ff8b, 0xa) /* arguments inferred */;
        *v142 = 0x8ea1c0;
        uint64_t v143 = (uint64_t)(*(uint64_t*)v9 == 0) * 8 + 0xd81120;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierR8(v142) /* arguments inferred */;
        } else {
            v142[1] = v143;
        }
        uint64_t *v144 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v134, 0x94d965, 6) /* arguments inferred */;
        *v144 = 0x8ea1c0;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierDX(v144) /* arguments inferred */;
            v145 = *(uint64_t*)v9;
            v146 = __flags_x86_logic_and64(v145, v145);
        } else {
            v144[1] = 0xd81128;
            v145 = *(uint64_t*)v9;
            v146 = __flags_x86_logic_and64(v145, v145);
        }
        if (!__x86_cond_le(v146)) {
            uint64_t v147 = v1 - 0x78;
            *(uint128_t*)v147 = unknown_xmm15_8be632;
            uint64_t v148 = runtime_convT64(v145) /* arguments inferred */;
            *(uint64_t*)v147 = 0x8eba80;
            *(uint64_t*)(v1 - 0x70) = v148;
            uint64_t v149 = fmt_Sprintf(0x97461a, 0x8d, v147, 1, 1) /* arguments inferred */;
            *(uint64_t*)v22 = runtime_convTstring(v149) /* arguments inferred */;
            uint64_t *v150 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v134, 0x94c540, 3) /* arguments inferred */;
            *v150 = 0x8ec380;
            if (g_e0ff30 != 0) {
                runtime_gcWriteBarrierDX(v150) /* arguments inferred */;
            } else {
                v150[1] = *(uint64_t*)v22;
            }
        }
        return main___gmServer__writeJSON(*(uint64_t*)v13, *(uint64_t*)v11, *(uint64_t*)v10, 0xc8, 0x8fd7e0, *(uint64_t*)v134) /* arguments inferred */;
    }
    uint64_t v151 = runtime_makemap_small(v5, v4, v7) /* arguments inferred */;
    uint64_t v152 = v1 - 0x88;
    *(uint64_t*)v152 = v151;
    uint64_t *v153 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, v151, 0x94c153, 2) /* arguments inferred */;
    *v153 = 0x8ea1c0;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v153) /* arguments inferred */;
    } else {
        v153[1] = 0xd81120;
    }
    uint64_t *v154 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v152, 0x94c540, 3) /* arguments inferred */;
    *v154 = 0x8ec380;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v154) /* arguments inferred */;
    } else {
        v154[1] = 0xaaacc0;
    }
    return main___gmServer__writeJSON(*(uint64_t*)v13, *(uint64_t*)v11, *(uint64_t*)v10, 0x195, 0x8fd7e0, *(uint64_t*)v152) /* arguments inferred */;
}
