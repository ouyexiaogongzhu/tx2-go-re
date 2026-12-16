struct s_79af00_1 {
    uint64_t field_0;
    struct s_79af00_2 *field_8;
};
struct s_79af00_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_79af00_3 {
    uint64_t field_0;
    struct s_79af00_4 *field_8;
};
struct s_79af00_4 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_79af00_5 {
    uint64_t field_0;
    struct s_79af00_6 *field_8;
};
struct s_79af00_6 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_79af00_7 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_79af00_8 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_79af00_9 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_79af00_10 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_79af00_11 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_79af00_12 {
    uint64_t field_0;
    struct s_79af00_13 *field_8;
};
struct s_79af00_13 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_79af00_14 {
    uint8_t pad_0[0x1b8];
    uint64_t field_1b8;
    uint64_t field_1c0;
};
struct s_79af00_15 {
    uint8_t pad_0[0xa0];
    uint64_t field_a0;
    uint64_t field_a8;
    uint64_t field_b0;
};
struct s_79af00_16 {
    uint8_t pad_0[0x98];
    uint64_t field_98;
    uint64_t field_a0;
    uint64_t field_a8;
    uint64_t field_b0;
    uint64_t field_b8;
    uint64_t field_c0;
    uint64_t field_c8;
};
struct s_79af00_17 {
    uint64_t field_0;
    struct s_79af00_18 *field_8;
};
struct s_79af00_18 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_79af00_19 {
    uint64_t field_0;
    struct s_79af00_20 *field_8;
};
struct s_79af00_20 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_79af00_21 {
    uint8_t pad_0[0xa0];
    uint64_t field_a0;
    uint64_t field_a8;
    uint64_t field_b0;
};
struct s_79af00_22 {
    uint64_t field_0;
    struct s_79af00_23 *field_8;
};
struct s_79af00_23 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_79af00_24 {
    uint64_t field_0;
    struct s_79af00_25 *field_8;
};
struct s_79af00_25 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_79af00_26 {
    uint64_t field_0;
    struct s_79af00_27 *field_8;
};
struct s_79af00_27 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_79af00_28 {
    uint64_t field_0;
    struct s_79af00_29 *field_8;
};
struct s_79af00_29 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_79af00_30 {
    uint64_t field_0;
    struct s_79af00_31 *field_8;
};
struct s_79af00_31 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_79af00_32 {
    uint32_t field_0;
    uint8_t field_4;
};
// assumes: go_internal_amd64 at 111 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main___game__handle(uint64_t rax, uint64_t rbx) {
    extern uint32_t g_193bc50;
    extern uint64_t g_aaa180;
    uint8_t v200;
    uint64_t v7, v13, v19, v20, v24, v25, v31, v32, v37, v38, v39, v55, v56, v60, v89, v91, v111, v112, v117, v118, v132, v142, v143, v149, v150, v168, v171, v172, v179, v180, v194, v199, v206, v207, v231, v232, v245, v247, v250, v252, v256, v257, v258, v262, v277, v279;
    uint128_t v198;
    flags_t v263;
    struct s_79af00_16 *v224;
    uint16_t *v14;
    uint64_t *v61;
    uint64_t *v113;
    uint64_t *v131;
    uint64_t *v133;
    uint64_t *v151;
    uint64_t *v169;
    uint64_t *v205;
    uint64_t *v249;
    uint8_t *v137;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    uint64_t v6 = mxcsr;
    while (true) {
        v7 = v1 - 0x1f8;
        if (v7 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_79cbe5 + 8);
        v5 = *(uint64_t*)(unknown_rsp_79cbe5 + 0x10);
        v1 = unknown_rsp_79cbe5;
        v2 = unknown_r14_79cbe5;
        v3 = unknown_rbp_79cbe5;
        v6 = unknown_mxcsr_79cbe5;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v8 = v1 + 8;
    *(uint64_t*)v8 = v4;
    uint64_t v9 = v1 - 0xb8;
    *(uint64_t*)v9 = v5;
    uint8_t v11;
    struct s_79af00_1 *v10 = (struct s_79af00_1 *)runtime_mapaccess2_faststr(&g_7d1840, v5, &g_7fab84, 1, &rbx=v11) /* arguments inferred */;
    struct s_79af00_2 *v12 = v10->field_8;
    if (v11 == 0 || v10->field_0 != (uint64_t)&g_7c3440) {
        v13 = 0;
        v14 = 0;
    } else {
        v14 = v12->field_0;
        v13 = v12->field_8;
    }
    if ((int64_t)v13 <= 6) {
        if ((int64_t)v13 <= 4) {
            if (v13 == 3) {
                if (*v14 != 0x6f6c || *(uint8_t*)(v14 + 1 /* 2 bytes */) != 0x67) return;
                uint8_t v16;
                struct s_79af00_17 *v15 = (struct s_79af00_17 *)runtime_mapaccess2_faststr(&g_7d1840, *(uint64_t*)v9, &g_7fafe7, 3, v14, (uint64_t)&g_7c3440, &rbx=v16) /* arguments inferred */;
                struct s_79af00_18 *v17 = v15->field_8;
                if (v16 == 0) return;
                bool v18 = v15->field_0 != (uint64_t)&g_7c3440;
                if (v18) {
                    v19 = 0;
                    v20 = 0;
                } else {
                    v20 = v17->field_0;
                    v19 = v17->field_8;
                }
                if (v18) return;
                main___game__logf(*(uint64_t*)v8, v20, v19, 0x6d7370, v20, (uint64_t)&g_7c3440) /* arguments inferred */;
                return;
            }
            if (v13 != 4) return;
            if (*(uint32_t*)v14 == 0x74616863) {
                uint8_t v22;
                struct s_79af00_22 *v21 = (struct s_79af00_22 *)runtime_mapaccess2_faststr(0x7d1840, *(uint64_t*)v9, 0x7fac2a, 2, v14, (uint64_t)&g_7c3440, &rbx=v22) /* arguments inferred */;
                struct s_79af00_23 *v23 = v21->field_8;
                if (v22 == 0 || v21->field_0 != 0x7c3440) {
                    v24 = 0;
                    v25 = 0;
                } else {
                    v25 = v23->field_0;
                    v24 = v23->field_8;
                }
                uint64_t v26 = v1 - 0x220;
                *(uint64_t*)v26 = v24;
                uint64_t v27 = v1 - 0x110;
                *(uint64_t*)v27 = v25;
                uint8_t v29;
                struct s_79af00_24 *v28 = (struct s_79af00_24 *)runtime_mapaccess2_faststr(0x7d1840, *(uint64_t*)v9, 0x7fcde9, 7, v25, &rbx=v29) /* arguments inferred */;
                struct s_79af00_25 *v30 = v28->field_8;
                if (v29 == 0 || v28->field_0 != 0x7c3440) {
                    v31 = 0;
                    v32 = 0;
                } else {
                    v32 = v30->field_0;
                    v31 = v30->field_8;
                }
                uint64_t v33 = v1 - 0x228;
                *(uint64_t*)v33 = v31;
                *(uint64_t*)(v1 - 0x118) = v32;
                uint8_t v35;
                struct s_79af00_26 *v34 = (struct s_79af00_26 *)runtime_mapaccess2_faststr(0x7d1840, *(uint64_t*)v9, 0x7fb695, 4, v32, &rbx=v35) /* arguments inferred */;
                struct s_79af00_27 *v36 = v34->field_8;
                if (v35 == 0 || v34->field_0 != 0x7c3440) {
                    v37 = 0;
                    v38 = 0;
                } else {
                    v38 = v36->field_0;
                    v37 = v36->field_8;
                }
                *(uint64_t*)(v1 - 0x230) = v37;
                *(uint64_t*)(v1 - 0x120) = v38;
                v39 = runtime_concatstring3(v1 - 0x140, 0xaa92f0, 1, *(uint64_t*)v27, *(uint64_t*)v26, 0xaa92f4, 1, v38) /* arguments inferred */;
                if (*(uint64_t*)v33 != 0) v39 = runtime_concatstring3(0, v39) /* arguments inferred */;
                uint64_t v40 = runtime_concatstring2(0, v39) /* arguments inferred */;
                main___game__logf(*(uint64_t*)v8, v40) /* arguments inferred */;
                return;
            }
            if (*(uint32_t*)v14 == 0x65766f6d) {
                uint8_t v41 = main_evF(*(uint64_t*)v9, 0x7faf87, 3) /* arguments inferred */;
                uint128_t v42 = __result_xmm0();
                if (v41 == 0) return;
                uint64_t v43 = __x86_float_bits64_integer_bits64_to_signed_truncate__rcx(mxcsr=v6, src=(uint64_t)v42);
                uint8_t v45;
                uint64_t v44 = runtime_mapaccess2_fast32(0x7cdc00, *(uint64_t*)(*(uint64_t*)v8 + 0xe0), v43, &rbx=v45) /* arguments inferred */;
                if (v45 == 0) return;
                uint64_t v46 = v1 - 0xd0;
                *(uint64_t*)v46 = *(uint64_t*)v44;
                uint8_t v47 = main_evF(*(uint64_t*)v9, 0x7fab86, 1) /* arguments inferred */;
                uint128_t v48 = __result_xmm0();
                if (v47 != 0) *(uint64_t*)(*(uint64_t*)v46 + 0x10) = v48;
                uint8_t v49 = main_evF(*(uint64_t*)v9, 0x7fab88, 1) /* arguments inferred */;
                uint128_t v50 = __result_xmm0();
                if (v49 == 0) return;
                *(uint64_t*)(*(uint64_t*)v46 + 0x20) = v50;
                return;
            }
            if (*(uint32_t*)v14 != 0x666c6573) return;
            uint8_t v52;
            struct s_79af00_19 *v51 = (struct s_79af00_19 *)runtime_mapaccess2_faststr(&g_7d1840, *(uint64_t*)v9, &g_7fb579, 4, v14, (uint64_t)&g_7c3440, &rbx=v52) /* arguments inferred */;
            struct s_79af00_20 *v53 = v51->field_8;
            if (v52 != 0) {
                bool v54 = v51->field_0 != (uint64_t)&g_7c3440;
                if (v54) {
                    v55 = 0;
                    v56 = 0;
                } else {
                    v56 = v53->field_0;
                    v55 = v53->field_8;
                }
                if (!v54) {
                    uint64_t *v57 = *(uint64_t **)v8;
                    v57[0xc] = v55;
                    if (g_193bc50 != 0) {
                        runtime_gcWriteBarrierSI(v51) /* arguments inferred */;
                    } else {
                        v57[0xb] = v56;
                    }
                }
            }
            uint8_t v58 = main_evF(*(uint64_t*)v9, &g_7fac46, 2) /* arguments inferred */;
            uint128_t v59 = __result_xmm0();
            if (v58 != 0) {
                v60 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v6, src=(uint64_t)v59);
                v61 = *(uint64_t **)v8;
                uint64_t v62 = v61[0xd];
                if ((int64_t)v62 > 0 && (int64_t)v62 < (int64_t)v60) {
                    uint64_t v63 = v1 - 0x1b8;
                    *(uint64_t*)v63 = v60;
                    uint64_t v65;
                    uint64_t v64 = strconv_FormatInt(v62, 0xa, &rbx=v65) /* arguments inferred */;
                    uint64_t v66 = v1 - 0x100;
                    *(uint64_t*)v66 = v64;
                    uint64_t v67 = v1 - 0x210;
                    *(uint64_t*)v67 = v65;
                    uint64_t v68 = strconv_FormatInt(*(uint64_t*)v63, 0xa) /* arguments inferred */;
                    uint64_t v69 = runtime_concatstring4(0, &g_810469, 0x1b, *(uint64_t*)v66, *(uint64_t*)v67, &g_7fcfbe, 8, v68) /* arguments inferred */;
                    main___game__logf(*(uint64_t*)v8, v69) /* arguments inferred */;
                    uint64_t v71;
                    uint64_t v70 = strconv_FormatInt(*(uint64_t*)v63, 0xa, &rbx=v71) /* arguments inferred */;
                    uint64_t v72 = v1 - 0x108;
                    *(uint64_t*)v72 = v70;
                    uint64_t v73 = v1 - 0x218;
                    *(uint64_t*)v73 = v71;
                    uint64_t v75;
                    uint64_t v76;
                    uint64_t v74 = time_Now(v70, /*?*/ v71, &rbx=v75, &rcx=v76) /* arguments inferred */;
                    uint64_t v77 = v1 - 0x150;
                    *(uint64_t*)v77 = v74;
                    uint64_t v78 = v1 - 0x158;
                    *(uint64_t*)v78 = v75;
                    uint64_t v79 = v1 - 0xc0;
                    *(uint64_t*)v79 = v76;
                    uint64_t v80 = v1 - 0x50;
                    *(uint64_t*)v80 = 0;
                    uint64_t v81 = v1 - 0x48;
                    *(uint128_t*)v81 = unknown_xmm15_79b672;
                    uint64_t v82 = v1 - 0x38;
                    *(uint128_t*)v82 = unknown_xmm15_79b672;
                    uint64_t v83 = v1 - 0x28;
                    *(uint64_t*)v83 = 0x1008d6420;
                    uint64_t v84 = v1 - 0x20;
                    *(uint64_t*)v84 = 0;
                    uint64_t v85 = v1 - 0x18;
                    *(uint128_t*)v85 = unknown_xmm15_79b672;
                    struct s_79af00_21 *v86 = (struct s_79af00_21 *)*(uint64_t*)v8;
                    *(uint64_t*)v80 = v86->field_a0;
                    *(uint64_t*)v81 = v86->field_a8;
                    *(uint64_t*)(v1 - 0x40) = v86->field_b0;
                    uint64_t v88;
                    uint64_t v87 = runtime_concatstring2(0, 0x7fe8c2, 0xa, *(uint64_t*)v72, *(uint64_t*)v73, &rbx=v88) /* arguments inferred */;
                    *(uint64_t*)v82 = v87;
                    *(uint64_t*)(v1 - 0x30) = v88;
                    *(uint64_t*)v84 = *(uint64_t*)v77;
                    *(uint64_t*)v85 = *(uint64_t*)v78;
                    *(uint64_t*)(v1 - 0x10) = *(uint64_t*)v79;
                    v61 = *(uint64_t **)v8;
                    v89 = v61[0x4d];
                    uint64_t v90 = v89 + 1;
                    v91 = v61[0x4c];
                    uint64_t v92 = v61[0x4e];
                    if (v92 < v90) {
                        uint64_t v93;
                        v91 = runtime_growslice(0x7eb9a0, v91, v89, v92, v90, &rbx=v89, &rcx=v93) /* arguments inferred */;
                        v61 = *(uint64_t **)v8;
                        v61[0x4e] = v93;
                        if (g_193bc50 != 0) {
                            runtime_gcWriteBarrier(v91) /* arguments inferred */;
                        } else {
                            v61[0x4c] = v91;
                        }
                    }
                    v61[0x4d] = v89 + 1;
                    uint64_t v94 = v91 + (v89 + v89 * 8) * 8;
                    if (g_193bc50 != 0) {
                        runtime_typedmemmove(0x7eb9a0, v94, v80) /* arguments inferred */;
                        v61 = *(uint64_t **)v8;
                    } else {
                        *(uint64_t*)v94 = *(uint64_t*)v80;
                        *(uint128_t*)(v94 + 8) = *(uint128_t*)v81;
                        *(uint128_t*)(v94 + 0x18) = *(uint128_t*)v82;
                        *(uint128_t*)(v94 + 0x28) = *(uint128_t*)v83;
                        *(uint128_t*)(v94 + 0x38) = *(uint128_t*)v85;
                    }
                    v60 = *(uint64_t*)v63;
                }
                v61[0xd] = v60;
            }
            uint8_t v95 = main_evF(*(uint64_t*)v9, 0x7fac34, 2) /* arguments inferred */;
            uint128_t v96 = __result_xmm0();
            if (v95 != 0) {
                uint64_t v97 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v6, src=(uint64_t)v96);
                *(uint64_t*)(*(uint64_t*)v8 + 0x70) = v97;
            }
            uint8_t v98 = main_evF(*(uint64_t*)v9, 0x7fafe1, 3) /* arguments inferred */;
            uint128_t v99 = __result_xmm0();
            if (v98 != 0) {
                uint64_t v100 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v6, src=(uint64_t)v99);
                *(uint64_t*)(*(uint64_t*)v8 + 0x78) = v100;
            }
            uint8_t v101 = main_evF(*(uint64_t*)v9, 0x7fac6e, 2) /* arguments inferred */;
            uint128_t v102 = __result_xmm0();
            if (v101 != 0) {
                uint64_t v103 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v6, src=(uint64_t)v102);
                *(uint64_t*)(*(uint64_t*)v8 + 0x80) = v103;
            }
            uint8_t v104 = main_evF(*(uint64_t*)v9, 0x7fafea, 3) /* arguments inferred */;
            uint128_t v105 = __result_xmm0();
            if (v104 == 0) return;
            uint64_t v106 = __x86_float_bits64_integer_bits64_to_signed_truncate__rax(mxcsr=v6, src=(uint64_t)v105);
            *(uint64_t*)(*(uint64_t*)v8 + 0x88) = v106;
            return;
        }
        if (v13 != 5) {
            if (*(uint32_t*)v14 == 0x736f6c63 && v14[2] == 0x6465) {
                main___game__logf(*(uint64_t*)v8, 0x811fc1, 0x1e, 0xb44a30, v14, (uint64_t)&g_7c3440) /* arguments inferred */;
                return;
            }
            if (*(uint32_t*)v14 == 0x6b63696b && v14[2] == 0x6465) {
                uint8_t v108;
                struct s_79af00_28 *v107 = (struct s_79af00_28 *)runtime_mapaccess2_faststr(0x7d1840, *(uint64_t*)v9, 0x7fafe7, 3, v14, (uint64_t)&g_7c3440, &rbx=v108) /* arguments inferred */;
                struct s_79af00_29 *v109 = v107->field_8;
                if (v108 != 0) {
                    bool v110 = v107->field_0 != 0x7c3440;
                    if (v110) {
                        v111 = 0;
                        v112 = 0;
                    } else {
                        v112 = v109->field_0;
                        v111 = v109->field_8;
                    }
                    if (!v110) main___game__logf(*(uint64_t*)v8, v112, v111, 0xb44a30, v112, 0x7c3440) /* arguments inferred */;
                }
                v113 = *(uint64_t **)v8;
                v113[5] = 5;
                if (g_193bc50 != 0) {
                    v113 = (uint64_t *)runtime_gcWriteBarrierCX(v113) /* arguments inferred */;
                } else {
                    v113[4] = 0x7fbb25;
                }
                v113[0x40] = 0;
                if (g_193bc50 != 0) {
                    v113 = (uint64_t *)runtime_gcWriteBarrierCX(v113) /* arguments inferred */;
                } else {
                    v113[0x3f] = 0;
                }
                *(uint8_t*)(v113 + 0x4f /* 0x278 bytes */) = 0;
                return;
            }
            if (*(uint32_t*)v14 != 0x69746f6e || v14[2] != 0x6563) return;
            uint8_t v115;
            struct s_79af00_30 *v114 = (struct s_79af00_30 *)runtime_mapaccess2_faststr(0x7d1840, *(uint64_t*)v9, 0x7fafe7, 3, v14, (uint64_t)&g_7c3440, &rbx=v115) /* arguments inferred */;
            struct s_79af00_31 *v116 = v114->field_8;
            if (v115 == 0 || v114->field_0 != 0x7c3440) {
                v117 = 0;
                v118 = 0;
            } else {
                v118 = v116->field_0;
                v117 = v116->field_8;
            }
            if (v117 == 0) return;
            main___game__logf(*(uint64_t*)v8, v118, v117, 0x4c765e, v118) /* arguments inferred */;
            uint64_t *v119 = *(uint64_t **)v8;
            v119[9] = 0;
            if (g_193bc50 != 0) {
                runtime_gcWriteBarrier(0) /* arguments inferred */;
                return;
            }
            v119[8] = 0;
            return;
        }
        uint64_t v120 = v1 - 0xf0;
        *(uint64_t*)v120 = (uint64_t)v14;
        uint64_t v122;
        uint64_t v123;
        uint64_t v124;
        uint64_t v121 = runtime_cmpstring(v14, v13, 0x7fba80, 5, v14, (uint64_t)&g_7c3440, &rdi=v122, &rsi=v123, &r8=v124) /* arguments inferred */;
        if ((int64_t)v121 > 0) {
            uint8_t *v125 = *(uint8_t **)v120;
            if (*(uint32_t*)v125 == 0x65736572 && v125[4] == 0x74) {
                uint64_t v126 = runtime_makemap_small(v121) /* arguments inferred */;
                uint8_t *v127 = *(uint8_t **)v8;
                if (g_193bc50 != 0) {
                    runtime_gcWriteBarrier(v126) /* arguments inferred */;
                } else {
                    *(uint64_t*)(v127 + 0xe0) = v126;
                }
                *(uint32_t*)(v127 + 0xf0) = 0;
                if (g_193bc50 != 0) {
                    runtime_gcWriteBarrier(0) /* arguments inferred */;
                } else {
                    *(uint64_t*)(v127 + 0xf8) = 0;
                }
                v127[0x27a] = 0;
                return;
            }
            if (*(uint32_t*)v125 == 0x77617073 && v125[4] == 0x6e) {
                main___game__onSpawn(*(uint64_t*)v8, *(uint64_t*)v9) /* arguments inferred */;
                return;
            }
            if (*(uint32_t*)v125 != 0x67617473 || v125[4] != 0x65) return;
            uint8_t v129;
            uint64_t *v128 = (uint64_t *)runtime_mapaccess2_faststr(0x7d1840, *(uint64_t*)v9, 0x7fbc92, 5, /*?*/ v123, /*?*/ v124, &rbx=v129) /* arguments inferred */;
            uint64_t *v130 = *(uint64_t **)(v128 + 1 /* 8 bytes */);
            if (v129 == 0 || *v128 != 0x7c3440) {
                v131 = 0;
                v132 = 0;
            } else {
                v131 = *(uint64_t **)v130;
                v132 = v130[1];
            }
            if (v132 != 8 || *v131 != 0x7473696c72616863) return;
            v133 = *(uint64_t **)v8;
            v133[5] = 8;
            if (g_193bc50 != 0) {
                v133 = (uint64_t *)runtime_gcWriteBarrierCX(v133) /* arguments inferred */;
            } else {
                v133[4] = 0x7fd47e;
            }
            v133[0x40] = 0;
            if (g_193bc50 != 0) {
                v133 = (uint64_t *)runtime_gcWriteBarrierCX(v133) /* arguments inferred */;
            } else {
                v133[0x3f] = 0;
            }
            v133[9] = 0;
            if (g_193bc50 != 0) {
                v133 = (uint64_t *)runtime_gcWriteBarrierCX(v133) /* arguments inferred */;
            } else {
                v133[8] = 0;
            }
            v133[0x45] = 0;
            if (g_193bc50 != 0) {
                runtime_gcWriteBarrier(0) /* arguments inferred */;
                return;
            }
            v133[0x44] = 0;
            return;
        }
        struct s_79af00_32 *v134 = (struct s_79af00_32 *)*(uint64_t*)v120;
        if (v134->field_0 == 0x76696c61 && v134->field_4 == 0x65) {
            main_evF(*(uint64_t*)v9, 0x7fab85, 1, /*?*/ v122, /*?*/ v123, /*?*/ v124) /* arguments inferred */;
            uint128_t v135 = __result_xmm0();
            uint64_t v136 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v6, src=(uint64_t)v135);
            v137 = *(uint8_t **)v8;
            *(uint64_t*)(v137 + 0x90) = v136;
            if (v136 == 0) {
                v137[0x278] = 1;
                *(uint32_t*)(v137 + 0xf0) = 0;
                if (g_193bc50 != 0) {
                    v137 = (uint8_t *)runtime_gcWriteBarrierDX(v137) /* arguments inferred */;
                } else {
                    *(uint64_t*)(v137 + 0xf8) = 0;
                }
                v137[0x27a] = 0;
                main___game__logf(v137, 0x80249d, 0xf, 0xb44a30) /* arguments inferred */;
                return;
            }
            if (v136 != 1) {
                if (v136 != 2) return;
                *(uint16_t*)(v137 + 0x278) = 0x100;
                main___game__logf(v137, 0x81843d, 0x3e, 0xb44a30) /* arguments inferred */;
                return;
            }
            *(uint16_t*)(v137 + 0x278) = 0;
            if (*(uint64_t*)(v137 + 0x98) == 0xe) return;
            main___game__logf(v137, 0x81201b, 0x1e, 0x4c765e) /* arguments inferred */;
            return;
        }
        if (v134->field_0 != 0x6f727265 || v134->field_4 != 0x72) {
            if (v134->field_0 != 0x6c6c6568 || v134->field_4 != 0x6f) return;
            uint8_t v139;
            uint64_t *v138 = (uint64_t *)runtime_mapaccess2_faststr(0x7d1840, *(uint64_t*)v9, 0x7fc462, 6, &rbx=v139) /* arguments inferred */;
            uint64_t *v140 = *(uint64_t **)(v138 + 1 /* 8 bytes */);
            if (v139 == 0) return;
            bool v141 = *v138 != 0x7c3440;
            if (v141) {
                v142 = 0;
                v143 = 0;
            } else {
                v143 = *v140;
                v142 = v140[1];
            }
            if (v141) return;
            uint64_t v144 = runtime_concatstring2(0, 0x8036c7, 0x10, v143, v142, v143) /* arguments inferred */;
            main___game__logf(*(uint64_t*)v8, v144) /* arguments inferred */;
            return;
        }
        uint8_t v146;
        uint64_t *v145 = (uint64_t *)runtime_mapaccess2_faststr(0x7d1840, *(uint64_t*)v9, 0x7fafe7, 3, /*?*/ v123, /*?*/ v124, &rbx=v146) /* arguments inferred */;
        uint64_t *v147 = *(uint64_t **)(v145 + 1 /* 8 bytes */);
        if (v146 == 0) return;
        bool v148 = *v145 != 0x7c3440;
        if (v148) {
            v149 = 0;
            v150 = 0;
        } else {
            v150 = *v147;
            v149 = v147[1];
        }
        if (v148) return;
        v151 = *(uint64_t **)v8;
        v151[9] = v149;
        if (g_193bc50 != 0) {
            v151 = (uint64_t *)runtime_gcWriteBarrierSI(v151) /* arguments inferred */;
        } else {
            v151[8] = v150;
        }
        main___game__logf(v151) /* arguments inferred */;
        uint64_t *v152 = *(uint64_t **)v8;
        v152[0x3c] = 0;
        if (g_193bc50 != 0) {
            runtime_gcWriteBarrier(0) /* arguments inferred */;
            return;
        }
        v152[0x3b] = 0;
        return;
    }
    if ((int64_t)v13 <= 8) {
        if (v13 == 7) {
            if (*(uint32_t*)v14 != 0x70746e65) {
            L_79b115:
                if (*(uint32_t*)v14 != 0x666c6573 || v14[2] != 0x6965 || *(uint8_t*)(v14 + 3 /* 6 bytes */) != 0x64) return;
                uint8_t v153 = main_evF(*(uint64_t*)v9, &g_7faf87, 3) /* arguments inferred */;
                uint128_t v154 = __result_xmm0();
                if (v153 == 0) return;
                uint32_t v155 = __x86_float_bits64_integer_bits64_to_signed_truncate__rax(mxcsr=v6, src=(uint64_t)v154);
                *(uint32_t*)(*(uint64_t*)v8 + 0x50) = v155;
                return;
            }
            if (v14[2] != 0x6f72 || *(uint8_t*)(v14 + 3 /* 6 bytes */) != 0x70) goto L_79b115;
            main___game__onEntProp(*(uint64_t*)v8, *(uint64_t*)v9) /* arguments inferred */;
            return;
        }
        if (*(uint64_t*)v14 != 0x7473696c72616863) {
            if (*(uint64_t*)v14 != 0x6576696c61746e65) return;
            uint8_t v156 = main_evF(*(uint64_t*)v9, &g_7faf87, 3) /* arguments inferred */;
            uint128_t v157 = __result_xmm0();
            if (v156 == 0) return;
            uint64_t v158 = __x86_float_bits64_integer_bits64_to_signed_truncate__rcx(mxcsr=v6, src=(uint64_t)v157);
            uint8_t v160;
            uint64_t v159 = runtime_mapaccess2_fast32(&g_7cdc00, *(uint64_t*)(*(uint64_t*)v8 + 0xe0), v158, &rbx=v160) /* arguments inferred */;
            if (v160 == 0) return;
            uint64_t v161 = v1 - 0xd8;
            *(uint64_t*)v161 = *(uint64_t*)v159;
            uint8_t v162 = main_evF(*(uint64_t*)v9, &g_7fab85, 1) /* arguments inferred */;
            uint128_t v163 = __result_xmm0();
            if (v162 == 0) return;
            uint64_t v164 = __x86_float_bits64_integer_bits64_to_signed_truncate__rax(mxcsr=v6, src=(uint64_t)v163);
            *(uint8_t*)(*(uint64_t*)v161 + 0x68) = v164 != 0;
            return;
        }
        *(uint64_t*)(*(uint64_t*)v8 + 0x1c0) = 0;
        struct s_79af00_3 *v165 = (struct s_79af00_3 *)runtime_mapaccess1_faststr(&g_7d1840, *(uint64_t*)v9, &g_7fb972, 5, v14, (uint64_t)&g_7c3440) /* arguments inferred */;
        struct s_79af00_4 *v166 = v165->field_8;
        bool v167 = v165->field_0 != (uint64_t)&g_7c0800;
        if (v167) {
            v168 = 0;
            v169 = 0;
        } else {
            v169 = v166->field_0;
            v168 = v166->field_8;
        }
        if (!v167 && v168 != 0) {
            uint64_t v170 = v1 - 0x168;
            *(uint64_t*)v170 = v168;
            v171 = 0;
            while (true) {
                v172 = v169[1];
                uint64_t v173 = *v169;
                if (v173 != (uint64_t)&g_7cd720) v172 = 0;
                if (v173 == (uint64_t)&g_7cd720) {
                    uint64_t v174 = v1 - 0xc8;
                    *(uint64_t*)v174 = (uint64_t)v169;
                    uint64_t v175 = v1 - 0x148;
                    *(uint64_t*)v175 = v171;
                    uint64_t v176 = v1 - 0xe0;
                    *(uint64_t*)v176 = v172;
                    struct s_79af00_5 *v177 = (struct s_79af00_5 *)runtime_mapaccess1_faststr((uint64_t)&g_7cd720, v172, &g_7fb579, 4, v169, v172, (uint64_t)&g_7cd720) /* arguments inferred */;
                    struct s_79af00_6 *v178 = v177->field_8;
                    if (v177->field_0 != (uint64_t)&g_7c3440) {
                        v179 = 0;
                        v180 = 0;
                    } else {
                        v180 = v178->field_0;
                        v179 = v178->field_8;
                    }
                    uint64_t v181 = v1 - 0xe8;
                    *(uint64_t*)v181 = v180;
                    uint64_t v182 = v1 - 0x1c8;
                    *(uint64_t*)v182 = v179;
                    struct s_79af00_7 *v183 = (struct s_79af00_7 *)runtime_mapaccess1_faststr(&g_7cd720, *(uint64_t*)v176, &g_7fbb11, 5, (uint64_t)&g_7c3440, v180) /* arguments inferred */;
                    main_numOf(v183->field_0, v183->field_8) /* arguments inferred */;
                    uint128_t v184 = __result_xmm0();
                    uint64_t v185 = v1 - 0x1b0;
                    *(uint64_t*)v185 = v184;
                    struct s_79af00_8 *v186 = (struct s_79af00_8 *)runtime_mapaccess1_faststr(&g_7cd720, *(uint64_t*)v176, &g_7fc44a, 6) /* arguments inferred */;
                    main_numOf(v186->field_0, v186->field_8) /* arguments inferred */;
                    uint128_t v187 = __result_xmm0();
                    uint64_t v188 = v1 - 0x1d8;
                    *(uint64_t*)v188 = v187;
                    uint64_t v190;
                    uint64_t v191;
                    struct s_79af00_9 *v189 = (struct s_79af00_9 *)runtime_mapaccess1_faststr(&g_7cd720, *(uint64_t*)v176, &g_7fb959, 5, &rcx=v190, &rdi=v191) /* arguments inferred */;
                    main_numOf(v189->field_0, v189->field_8, /*?*/ v190, /*?*/ v191) /* arguments inferred */;
                    uint128_t v192 = __result_xmm0();
                    uint64_t v193 = v1 - 0x180;
                    *(uint64_t*)v193 = v192;
                    v194 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v6, src=(uint64_t)*(uint64_t*)v188);
                    if (v194 == 0) {
                        v194 = *(uint64_t*)runtime_mapaccess1_faststr(&g_7cd660, *(uint64_t*)(*(uint64_t*)v8 + 0x208), *(uint64_t*)v181, *(uint64_t*)v182) /* arguments inferred */;
                    }
                    uint64_t v195 = v1 - 0x1a0;
                    *(uint64_t*)v195 = v194;
                    struct s_79af00_10 *v196 = (struct s_79af00_10 *)runtime_mapaccess1_faststr(&g_7cd720, *(uint64_t*)v176, &g_7fb03b, 3) /* arguments inferred */;
                    uint8_t v197 = main_numOf(v196->field_0, v196->field_8) /* arguments inferred */;
                    v198 = __result_xmm0();
                    if (v197 == 0) {
                        v199 = runtime_mapaccess2_faststr(&g_7cd660, *(uint64_t*)(*(uint64_t*)v8 + 0x210), *(uint64_t*)v181, *(uint64_t*)v182, &rbx=v200) /* arguments inferred */;
                        if (v200 == 0) {
                            v198 = (uint128_t)g_aaa180;
                        } else {
                            v198 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v6, xmm0=0, src=*(uint64_t*)v199);
                        }
                    } else {
                        flags_t v201 = __x86_float_bits64_compare_unordered__flags(mxcsr=v6, xmm1=0, src=(uint64_t)v198);
                        if (!__x86_cond_be(v201)) {
                            v199 = runtime_mapaccess2_faststr(&g_7cd660, *(uint64_t*)(*(uint64_t*)v8 + 0x210), *(uint64_t*)v181, *(uint64_t*)v182, &rbx=v200) /* arguments inferred */;
                            if (v200 == 0) {
                                v198 = (uint128_t)g_aaa180;
                            } else {
                                v198 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v6, xmm0=0, src=*(uint64_t*)v199);
                            }
                        }
                    }
                    uint64_t v202 = v1 - 0xb0;
                    *(uint128_t*)v202 = unknown_xmm15_79c9f1;
                    uint64_t v203 = v1 - 0xa0;
                    *(uint128_t*)v203 = unknown_xmm15_79c9f1;
                    uint64_t v204 = v1 - 0x90;
                    *(uint128_t*)v204 = unknown_xmm15_79c9f1;
                    *(uint64_t*)v202 = *(uint64_t*)v181;
                    *(uint64_t*)(v1 - 0xa8) = *(uint64_t*)v182;
                    *(uint64_t*)v203 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v6, src=(uint64_t)*(uint64_t*)v185);
                    *(uint64_t*)(v1 - 0x98) = *(uint64_t*)v195;
                    *(uint64_t*)v204 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v6, src=(uint64_t)v198);
                    *(uint64_t*)(v1 - 0x88) = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v6, src=(uint64_t)*(uint64_t*)v193);
                    v205 = *(uint64_t **)v8;
                    v206 = v205[0x38];
                    v207 = v205[0x37];
                    uint64_t v208 = v205[0x39];
                    uint64_t v209 = v206 + 1;
                    if (v208 < v209) {
                        uint64_t v210;
                        v207 = runtime_growslice(&g_7e7960, v207, v206, v208, v209, &rbx=v206, &rcx=v210) /* arguments inferred */;
                        v205 = *(uint64_t **)v8;
                        v205[0x39] = v210;
                        if (g_193bc50 != 0) {
                            runtime_gcWriteBarrier(v207) /* arguments inferred */;
                        } else {
                            v205[0x37] = v207;
                        }
                    }
                    v205[0x38] = v206 + 1;
                    uint64_t v211 = v207 + ((v206 + v206 * 2) << 4);
                    if (g_193bc50 != 0) {
                        runtime_typedmemmove(&g_7e7960, v211, v202) /* arguments inferred */;
                    } else {
                        *(uint128_t*)v211 = *(uint128_t*)v202;
                        *(uint128_t*)(v211 + 0x10) = *(uint128_t*)v203;
                        *(uint128_t*)(v211 + 0x20) = *(uint128_t*)v204;
                    }
                    v171 = *(uint64_t*)v175;
                    v168 = *(uint64_t*)v170;
                    v169 = *(uint64_t **)v174;
                }
                v171 = v171 + 1;
                if ((int64_t)v168 <= (int64_t)v171) break;
                v169 = v169 + 2 /* 0x10 bytes */;
            }
        }
        uint8_t v212 = main_evF(*(uint64_t*)v9, &g_7fdd30, 9) /* arguments inferred */;
        uint128_t v213 = __result_xmm0();
        if (v212 != 0) {
            uint64_t v214 = __x86_float_bits64_integer_bits64_to_signed_truncate__rax(mxcsr=v6, src=(uint64_t)v213);
            *(uint64_t*)(*(uint64_t*)v8 + 0x1d0) = v214;
            return;
        }
        struct s_79af00_11 *v215 = (struct s_79af00_11 *)runtime_mapaccess1_faststr(&g_7d1840, *(uint64_t*)v9, &g_7fdd30, 9) /* arguments inferred */;
        uint64_t *v216 = v215->field_8;
        if (v215->field_0 != (uint64_t)&g_7c2cc0) return;
        *(uint64_t*)(*(uint64_t*)v8 + 0x1d0) = *v216;
        return;
    }
    if (v13 == 9) {
        if (*(uint64_t*)v14 != 0x6c65736e77617073 || *(uint8_t*)(v14 + 4 /* 8 bytes */) != 0x66) return;
        main_evF(*(uint64_t*)v9, &g_7fab86, 1) /* arguments inferred */;
        uint128_t v217 = __result_xmm0();
        *(uint64_t*)v7 = v217;
        main_evF(*(uint64_t*)v9, &g_7fab87, 1) /* arguments inferred */;
        uint128_t v218 = __result_xmm0();
        uint64_t v219 = v1 - 0x200;
        *(uint64_t*)v219 = v218;
        main_evF(*(uint64_t*)v9, &g_7fab88, 1) /* arguments inferred */;
        uint128_t v220 = __result_xmm0();
        struct s_79af00_15 *v221 = (struct s_79af00_15 *)*(uint64_t*)v8;
        v221->field_a0 = *(uint64_t*)v7;
        v221->field_a8 = *(uint64_t*)v219;
        v221->field_b0 = v220;
        uint8_t v222 = main_evF(*(uint64_t*)v9, &g_7fbc6f, 5) /* arguments inferred */;
        uint128_t v223 = __result_xmm0();
        if (v222 == 0) {
            v224 = (struct s_79af00_16 *)*(uint64_t*)v8;
        } else {
            flags_t v225 = __x86_float_bits64_compare_unordered__flags(mxcsr=v6, xmm0=v223, src=(uint64_t)0);
            if (__x86_cond_be(v225)) {
                v224 = (struct s_79af00_16 *)*(uint64_t*)v8;
            } else {
                uint64_t v226 = __x86_float_bits64_integer_bits64_to_signed_truncate__rcx(mxcsr=v6, src=(uint64_t)v223);
                v224 = (struct s_79af00_16 *)*(uint64_t*)v8;
                v224->field_98 = v226;
            }
        }
        v224->field_b8 = v224->field_a0;
        v224->field_c0 = v224->field_a8;
        v224->field_c8 = v224->field_b0;
        main___game__toWorld(v224) /* arguments inferred */;
        uint64_t *v227 = *(uint64_t **)v8;
        if (v227[0x13] != 0xe) return;
        main___game__enterHell(v227) /* arguments inferred */;
        return;
    }
    if (v13 != 0xa || *(uint64_t*)v14 != 0x6174656472616863 || v14[4] != 0x6c69) return;
    uint8_t v229;
    struct s_79af00_12 *v228 = (struct s_79af00_12 *)runtime_mapaccess2_faststr(&g_7d1840, *(uint64_t*)v9, &g_7fb579, 4, v14, (uint64_t)&g_7c3440, &rbx=v229) /* arguments inferred */;
    struct s_79af00_13 *v230 = v228->field_8;
    if (v229 == 0 || v228->field_0 != (uint64_t)&g_7c3440) {
        v231 = 0;
        v232 = 0;
    } else {
        v232 = v230->field_0;
        v231 = v230->field_8;
    }
    uint64_t v233 = v1 - 0xf8;
    *(uint64_t*)v233 = v232;
    uint64_t v234 = v1 - 0x208;
    *(uint64_t*)v234 = v231;
    main_evF(*(uint64_t*)v9, &g_7fbb11, 5) /* arguments inferred */;
    uint128_t v235 = __result_xmm0();
    uint64_t v236 = v1 - 0x1a8;
    *(uint64_t*)v236 = v235;
    main_evF(*(uint64_t*)v9, &g_7fc44a, 6) /* arguments inferred */;
    uint128_t v237 = __result_xmm0();
    uint64_t v238 = v1 - 0x1d0;
    *(uint64_t*)v238 = v237;
    main_evF(*(uint64_t*)v9, &g_7fb03b, 3) /* arguments inferred */;
    uint128_t v239 = __result_xmm0();
    uint64_t v240 = v1 - 0x1f0;
    *(uint64_t*)v240 = v239;
    main_evF(*(uint64_t*)v9, &g_7fb959, 5) /* arguments inferred */;
    uint128_t v241 = __result_xmm0();
    uint64_t v242 = v1 - 0x178;
    *(uint64_t*)v242 = v241;
    uint64_t v243 = *(uint64_t*)v234;
    flags_t v244 = __flags_x86_logic_and64(v243, v243);
    if (v243 != 0) {
        v245 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v6, src=(uint64_t)*(uint64_t*)v236);
        uint64_t v246 = v1 - 0x1c0;
        *(uint64_t*)v246 = v245;
        v247 = __x86_float_bits64_integer_bits64_to_signed_truncate__r8(mxcsr=v6, src=(uint64_t)*(uint64_t*)v238);
        uint64_t v248 = v1 - 0x1e0;
        *(uint64_t*)v248 = v247;
        v249 = *(uint64_t **)v8;
        v250 = v249[0x38];
        uint64_t v251 = v1 - 0x148;
        *(uint64_t*)v251 = v250;
        v252 = 0;
        while (true) {
            if ((int64_t)v252 >= (int64_t)v250) {
                if (v247 == 0) {
                    v247 = *(uint64_t*)runtime_mapaccess1_faststr(&g_7cd660, v249[0x41], *(uint64_t*)v233, v243) /* arguments inferred */;
                    v245 = *(uint64_t*)v246;
                    v243 = *(uint64_t*)v234;
                    v249 = *(uint64_t **)v8;
                    v241 = (uint128_t)*(uint64_t*)v242;
                }
                uint64_t v253 = v1 - 0x80;
                *(uint128_t*)v253 = unknown_xmm15_79b284;
                uint64_t v254 = v1 - 0x70;
                *(uint128_t*)v254 = unknown_xmm15_79b284;
                uint64_t v255 = v1 - 0x60;
                *(uint128_t*)v255 = unknown_xmm15_79b284;
                v256 = *(uint64_t*)v233;
                *(uint64_t*)v253 = v256;
                *(uint64_t*)(v1 - 0x78) = v243;
                *(uint64_t*)v254 = v245;
                *(uint64_t*)(v1 - 0x68) = v247;
                v257 = v249[0x38];
                v258 = v249[0x37];
                uint64_t v259 = v249[0x39];
                uint64_t v260 = v257 + 1;
                if (v259 < v260) {
                    uint64_t v261;
                    v258 = runtime_growslice(&g_7e7960, v258, v257, v259, v260, v259, v249, &rbx=v257, &rcx=v261) /* arguments inferred */;
                    v249 = *(uint64_t **)v8;
                    v249[0x39] = v261;
                    if (g_193bc50 != 0) {
                        runtime_gcWriteBarrier(v258) /* arguments inferred */;
                        v256 = *(uint64_t*)v233;
                        v243 = *(uint64_t*)v234;
                        v241 = (uint128_t)*(uint64_t*)v242;
                        v249[0x38] = v257 + 1;
                        v262 = v258 + ((v257 + v257 * 2) << 4);
                        if (g_193bc50 != 0) {
                            runtime_typedmemmove(&g_7e7960, v262, v253, v243, v262) /* arguments inferred */;
                            v243 = *(uint64_t*)v234;
                            v256 = *(uint64_t*)v233;
                            v249 = *(uint64_t **)v8;
                            v241 = (uint128_t)*(uint64_t*)v242;
                            v263 = __flags_x86_logic_and64(v243, v243);
                        } else {
                            *(uint128_t*)v262 = *(uint128_t*)v253;
                            *(uint128_t*)(v262 + 0x10) = *(uint128_t*)v254;
                            *(uint128_t*)(v262 + 0x20) = *(uint128_t*)v255;
                            v263 = __flags_x86_logic_and64(v243, v243);
                        }
                        break;
                    }
                    v249[0x37] = v258;
                    v256 = *(uint64_t*)v233;
                    v243 = *(uint64_t*)v234;
                    v241 = (uint128_t)*(uint64_t*)v242;
                    v249[0x38] = v257 + 1;
                    v262 = v258 + ((v257 + v257 * 2) << 4);
                    if (g_193bc50 != 0) {
                        runtime_typedmemmove(&g_7e7960, v262, v253, v243, v262) /* arguments inferred */;
                        v243 = *(uint64_t*)v234;
                        v256 = *(uint64_t*)v233;
                        v249 = *(uint64_t **)v8;
                        v241 = (uint128_t)*(uint64_t*)v242;
                        v263 = __flags_x86_logic_and64(v243, v243);
                    } else {
                        *(uint128_t*)v262 = *(uint128_t*)v253;
                        *(uint128_t*)(v262 + 0x10) = *(uint128_t*)v254;
                        *(uint128_t*)(v262 + 0x20) = *(uint128_t*)v255;
                        v263 = __flags_x86_logic_and64(v243, v243);
                    }
                    break;
                }
                v249[0x38] = v257 + 1;
                v262 = v258 + ((v257 + v257 * 2) << 4);
                if (g_193bc50 != 0) {
                    runtime_typedmemmove(&g_7e7960, v262, v253, v243, v262) /* arguments inferred */;
                    v243 = *(uint64_t*)v234;
                    v256 = *(uint64_t*)v233;
                    v249 = *(uint64_t **)v8;
                    v241 = (uint128_t)*(uint64_t*)v242;
                    v263 = __flags_x86_logic_and64(v243, v243);
                    break;
                }
                *(uint128_t*)v262 = *(uint128_t*)v253;
                *(uint128_t*)(v262 + 0x10) = *(uint128_t*)v254;
                *(uint128_t*)(v262 + 0x20) = *(uint128_t*)v255;
                v263 = __flags_x86_logic_and64(v243, v243);
                break;
            }
            uint64_t v264 = v249[0x37];
            if (v252 >= v249[0x38]) {
                runtime_panicIndex(v252) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint64_t v265 = (v252 + v252 * 2) << 4;
            uint64_t *v266 = (uint64_t *)(v265 + v264);
            uint64_t v267 = v266[1];
            uint64_t v268 = *v266;
            if (v243 == v267) {
                uint64_t v269 = v1 - 0x160;
                *(uint64_t*)v269 = v265;
                uint64_t v270 = v1 - 0x188;
                *(uint64_t*)v270 = v252;
                if ((uint8_t)runtime_memequal(v268, *(uint64_t*)v233, v267, v243) /* arguments inferred */ != 0) {
                    v249 = *(uint64_t **)v8;
                    uint64_t *v271 = v249 + 0x38 /* 0x1c0 bytes */;
                    uint64_t *v272 = v249 + 0x37 /* 0x1b8 bytes */;
                    uint64_t v273 = *(uint64_t*)v270;
                    if (v273 >= *v271) {
                        runtime_panicIndex(v273) /* arguments inferred */;
                        __no_fallthrough(); /* inferred after call */
                    }
                    uint64_t v274 = *(uint64_t*)v269;
                    *(uint64_t*)(*v272 + v274 + 0x10) = *(uint64_t*)v246;
                    if (*(uint64_t*)v248 == 0) {
                        v243 = *(uint64_t*)v234;
                        v263 = __flags_x86_logic_and64(v243, v243);
                        v256 = *(uint64_t*)v233;
                        v241 = (uint128_t)*(uint64_t*)v242;
                        break;
                    }
                    if (v273 >= *v271) {
                        runtime_panicIndex(v273) /* arguments inferred */;
                        __no_fallthrough(); /* inferred after call */
                    }
                    *(uint64_t*)(*v272 + v274 + 0x18) = *(uint64_t*)v248;
                    v243 = *(uint64_t*)v234;
                    v263 = __flags_x86_logic_and64(v243, v243);
                    v256 = *(uint64_t*)v233;
                    v241 = (uint128_t)*(uint64_t*)v242;
                    break;
                }
                v252 = *(uint64_t*)v270;
                v245 = *(uint64_t*)v246;
                v243 = *(uint64_t*)v234;
                v247 = *(uint64_t*)v248;
                v249 = *(uint64_t **)v8;
                v250 = *(uint64_t*)v251;
                v241 = (uint128_t)*(uint64_t*)v242;
            }
            v252 = v252 + 1;
        }
    } else {
        v256 = *(uint64_t*)v233;
        v249 = *(uint64_t **)v8;
        v263 = v244;
    }
    if (!__x86_cond_e(v263)) {
        uint64_t v275 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v6, src=(uint64_t)*(uint64_t*)v240);
        if ((int64_t)v275 >= 0) {
            uint64_t v276 = v1 - 0x1e8;
            *(uint64_t*)v276 = v275;
            v277 = v249[0x38];
            uint64_t v278 = v1 - 0x148;
            *(uint64_t*)v278 = v277;
            v279 = 0;
            while (true) {
                if ((int64_t)v279 >= (int64_t)v277) {
                    uint64_t v280 = runtime_mapassign_faststr(&g_7cd660, v249[0x42], v256, v243, v277) /* arguments inferred */;
                    *(uint64_t*)v280 = *(uint64_t*)v276;
                    v243 = *(uint64_t*)v234;
                    v256 = *(uint64_t*)v233;
                    v249 = *(uint64_t **)v8;
                    v241 = (uint128_t)*(uint64_t*)v242;
                    v263 = __flags_x86_logic_and64(v243, v243);
                    break;
                }
                uint64_t v281 = v249[0x37];
                if (v279 >= v249[0x38]) {
                    runtime_panicIndex(v279) /* arguments inferred */;
                    __no_fallthrough(); /* inferred after call */
                }
                uint64_t v282 = (v279 + v279 * 2) << 4;
                uint64_t *v283 = (uint64_t *)(v282 + v281);
                uint64_t v284 = v283[1];
                uint64_t v285 = *v283;
                if (v243 == v284) {
                    uint64_t v286 = v1 - 0x160;
                    *(uint64_t*)v286 = v282;
                    uint64_t v287 = v1 - 0x190;
                    *(uint64_t*)v287 = v279;
                    if ((uint8_t)runtime_memequal(v285, v256, v284, v243, v277, v285, v249, v282, v284) /* arguments inferred */ != 0) {
                        v249 = *(uint64_t **)v8;
                        uint64_t v288 = v249[0x37];
                        if (*(uint64_t*)v287 >= v249[0x38]) {
                            runtime_panicIndex(*(uint64_t*)v287) /* arguments inferred */;
                            __no_fallthrough(); /* inferred after call */
                        }
                        *(uint64_t*)(v288 + *(uint64_t*)v286 + 0x20) = *(uint64_t*)v276;
                        v243 = *(uint64_t*)v234;
                        v256 = *(uint64_t*)v233;
                        v241 = (uint128_t)*(uint64_t*)v242;
                        v263 = __flags_x86_logic_and64(v243, v243);
                        break;
                    }
                    v279 = *(uint64_t*)v287;
                    v256 = *(uint64_t*)v233;
                    v277 = *(uint64_t*)v278;
                    v243 = *(uint64_t*)v234;
                    v249 = *(uint64_t **)v8;
                }
                v279 = v279 + 1;
            }
        } else {
            v263 = __flags_x86_logic_and64(v243, v243);
        }
    }
    if (__x86_cond_e(v263)) return;
    uint64_t v289 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v6, src=(uint64_t)v241);
    if ((int64_t)v289 <= 0) return;
    uint64_t v290 = v1 - 0x170;
    *(uint64_t*)v290 = v289;
    uint64_t v291 = v249[0x38];
    uint64_t v292 = v1 - 0x148;
    *(uint64_t*)v292 = v291;
    uint64_t v293 = 0;
    while ((int64_t)v293 < (int64_t)v291) {
        uint64_t v294 = v249[0x37];
        if (v293 >= v249[0x38]) {
            runtime_panicIndex(v293) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v295 = (v293 + v293 * 2) << 4;
        uint64_t *v296 = (uint64_t *)(v295 + v294);
        uint64_t v297 = v296[1];
        uint64_t v298 = *v296;
        if (v243 == v297) {
            uint64_t v299 = v1 - 0x160;
            *(uint64_t*)v299 = v295;
            uint64_t v300 = v1 - 0x198;
            *(uint64_t*)v300 = v293;
            if ((uint8_t)runtime_memequal(v298, v256, v297, v243, v291, v298, v249, v295, v297) /* arguments inferred */ != 0) {
                struct s_79af00_14 *v301 = (struct s_79af00_14 *)*(uint64_t*)v8;
                if (*(uint64_t*)v300 >= v301->field_1c0) {
                    runtime_panicIndex(*(uint64_t*)v300) /* arguments inferred */;
                    __no_fallthrough(); /* inferred after call */
                }
                *(uint64_t*)(v301->field_1b8 + *(uint64_t*)v299 + 0x28) = *(uint64_t*)v290;
                return;
            }
            v293 = *(uint64_t*)v300;
            v256 = *(uint64_t*)v233;
            v291 = *(uint64_t*)v292;
            v243 = *(uint64_t*)v234;
            v249 = *(uint64_t **)v8;
        }
        v293 = v293 + 1;
    }
    uint64_t v302 = runtime_mapassign_faststr(&g_7cd660, v249[0x43], v256, v243, v291) /* arguments inferred */;
    *(uint64_t*)v302 = *(uint64_t*)v290;
}
