struct s_a6d920_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_a6d920_2 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
struct s_a6d920_3 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
struct s_a6d920_4 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_a6d920_5 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_a6d920_6 {
    uint8_t pad_0[0x58];
    uint64_t field_58;
    uint64_t field_60;
};
struct s_a6d920_7 {
    uint8_t pad_0[0x18];
    uint64_t field_18;
    uint64_t field_20;
};
struct s_a6d920_8 {
    uint8_t pad_0[0x58];
    uint64_t field_58;
    uint64_t field_60;
};
struct s_a6d920_9 {
    uint8_t pad_0[0x58];
    uint64_t field_58;
    uint64_t field_60;
};
struct s_a6d920_10 {
    uint64_t field_0;
    uint8_t pad_8[8];
    uint64_t field_10;
};
struct s_a6d920_11 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_a6d920_12 {
    uint8_t pad_0[0x38];
    uint64_t field_38;
    uint8_t pad_40[8];
    uint64_t field_48;
};
struct s_a6d920_13 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
struct s_a6d920_14 {
    uint8_t pad_0[0x30];
    uint64_t field_30;
    uint64_t field_38;
    uint8_t pad_40[8];
    uint64_t field_48;
};
struct s_a6d920_15 {
    uint8_t pad_0[0x38];
    uint64_t field_38;
    uint8_t pad_40[8];
    uint64_t field_48;
};
struct s_a6d920_16 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_a6d920_17 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_a6d920_18 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_a6d920_19 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 169 calls with inferred arguments
uint64_t tx2_internal_server_resolvePortalGeometry() {
    extern uint8_t g_19d6bca;
    extern uint32_t g_19d7cc0;
    extern uint64_t g_1980320, g_1966978, g_1966970, g_1980348, g_1980350, g_1980340, g_197f6b0, g_197f6b8, g_1980328, g_1980330, g_197e348, g_197e400, g_1966bb8, g_197e430, g_19d7498, g_100f060, g_100ef10, g_100f4e8, g_100f128;
    extern uint128_t *g_1966bb0;
    bool v52, v65, v75, v222, v247, v424;
    uint8_t v13, v433;
    uint32_t v53, v83, v152;
    uint64_t v6, v18, v19, v20, v21, v28, v50, v51, v64, v74, v76, v80, v81, v84, v103, v104, v105, v107, v108, v122, v123, v124, v125, v138, v139, v140, v141, v148, v151, v153, v161, v171, v172, v173, v175, v176, v189, v190, v191, v192, v199, v200, v220, v221, v245, v246, v281, v282, v283, v284, v290, v291, v293, v295, v321, v322, v323, v324, v331, v349, v350, v351, v352, v359, v361, v368, v369, v373, v374, v376, v377, v378, v379, v380, v381, v382, v388, v389, v399, v405, v406, v407, v422, v423, v454, v455, v456, v457, v477, v478, v479, v480, v517, v518, v519, v520, v533, v534, v535, v536;
    uint128_t v231, v232, v233, v234, v256, v257, v258, v259, v434, v435, v436, v437, v485, v487, v489;
    struct s_a6d920_2 *v219;
    uint128_t *v149;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint128_t v4 = xmm15;
    uint64_t v5 = mxcsr;
    while (true) {
        v6 = v1 - 0x988;
        if (v6 > *(uint64_t*)(v2 + 0x10)) break;
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_a709d4;
        v2 = unknown_r14_a709d4;
        v3 = unknown_rbp_a709d4;
        v4 = unknown_xmm15_a709d4;
        v5 = unknown_mxcsr_a709d4;
    }
    uint64_t v7 = v1 - 0xa08;
    uint64_t v8 = v1 - 8;
    *(uint64_t*)v8 = v3;
    *(uint128_t*)&g_1980328 = v4;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierDX(/* unknown arguments */);
    } else {
        g_1980320 = 0;
    }
    uint64_t v9 = g_1966978;
    uint64_t v10 = v1 - 0x848;
    *(uint64_t*)v10 = v9;
    uint64_t v11 = runtime_makeslicecopy(&g_cba460, v9, v9, g_1966970) /* arguments inferred */;
    uint64_t v12 = *(uint64_t*)v10;
    g_1980348 = v12;
    g_1980350 = v12;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrier(v11) /* arguments inferred */;
    } else {
        g_1980340 = v11;
    }
    v13 = (g_197f6b8 == 8) ? (g_197f6b0 & 0xffffffffffffff00) | (*(uint64_t*)(g_197f6b0) != 0x646572757361656d) : 1;
    uint8_t v14 = v13;
    uint64_t v15 = v1 - 0x9c5;
    *(uint8_t*)v15 = v14;
    if (v14 == 0) {
        uint64_t v16 = v1 - 0x7e0;
        *(uint128_t*)v16 = unknown_xmm15_a6d995;
        uint64_t v17 = runtime_convTstring(g_197f6b0, g_197f6b8) /* arguments inferred */;
        *(uint64_t*)v16 = (uint64_t)&g_c42c20;
        *(uint64_t*)(v1 - 0x7d8) = v17;
        v18 = fmt_Sprintf(&g_d26849, 0x4c, v16, 1, 1, &rbx=v19) /* arguments inferred */;
        v20 = g_1980328;
        v21 = g_1980320;
        uint64_t v22 = g_1980330;
        uint64_t v23 = v20 + 1;
        if (v22 < v23) {
            *(uint64_t*)v10 = v19;
            uint64_t v24 = v1 - 0x7e8;
            *(uint64_t*)v24 = v18;
            uint64_t v25;
            v21 = runtime_growslice(&g_c42c20, v21, v20, v22, v23, &rbx=v20, &rcx=v25) /* arguments inferred */;
            g_1980330 = v25;
            if (g_19d7cc0 != 0) {
                runtime_gcWriteBarrier(v21) /* arguments inferred */;
            } else {
                g_1980320 = v21;
            }
            v18 = *(uint64_t*)v24;
            v19 = *(uint64_t*)v10;
        }
        g_1980328 = v20 + 1;
        uint64_t v26 = v21 + (v20 << 4);
        *(uint64_t*)(v26 + 8) = v19;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrier(v18) /* arguments inferred */;
        } else {
            *(uint64_t*)v26 = v18;
        }
        v13 = *(uint8_t*)v15;
    }
    if (g_197f6b8 == 7 && *(uint32_t*)(g_197f6b0) == 0x74617473 && *(uint16_t*)(g_197f6b0 + 4) == 0x6f69 && *(uint8_t*)(g_197f6b0 + 6) == 0x6e) {
        uint64_t v27 = g_1980348;
        v28 = 0;
        while ((int64_t)v28 < (int64_t)v27) {
            if (v28 >= g_1980348) {
                runtime_panicIndex(v28) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            *(uint8_t*)(g_1980340 + v28 * 0x78 + 0x70) = 1;
            v28 = v28 + 1;
        }
    }
    uint64_t v29 = g_1980348;
    *(uint64_t*)v10 = v29;
    uint64_t v30 = 0;
    while ((int64_t)v30 < (int64_t)v29) {
        if (v13 == 0) break;
        uint64_t v31 = g_1980340;
        uint64_t v32 = g_1980348;
        if (v30 >= v32) {
            runtime_panicIndex(v30) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v33 = v1 - 0x8b8;
        *(uint64_t*)v33 = v30;
        uint64_t v34 = v30 * 0x78;
        uint64_t v35 = v1 - 0x850;
        *(uint64_t*)v35 = v34;
        uint64_t v36 = v1 - 0x110;
        *(uint64_t*)v36 = *(uint64_t*)(v34 + v31);
        uint64_t v37 = v1 - 0x108;
        uint64_t v38 = v1 - 0xa18;
        *(uint64_t*)v38 = v8;
        uint64_t v39 = sub_46597e(v30) /* arguments inferred */;
        uint64_t v40 = v1 - 0xe0;
        uint64_t v41 = v1 - 0x930;
        *(uint64_t*)v41 = *(uint64_t*)v40;
        uint64_t v42 = v1 - 0x2e0;
        *(uint128_t*)v42 = unknown_xmm15_a6dbea;
        uint64_t v43 = v1 - 0x2d8;
        *(uint128_t*)v43 = unknown_xmm15_a6dbea;
        uint64_t v44 = v1 - 0x2c8;
        *(uint128_t*)v44 = unknown_xmm15_a6dbea;
        uint64_t v45 = v1 - 0x2b8;
        *(uint128_t*)v45 = unknown_xmm15_a6dbea;
        uint64_t v46 = v1 - 0x2a8;
        *(uint128_t*)v46 = unknown_xmm15_a6dbea;
        uint64_t v47 = v1 - 0x1e8;
        uint64_t v48 = v1 - 0x208;
        uint64_t v49 = g_197e348;
        *(uint64_t*)v38 = *(uint64_t*)v38;
        sub_46562b(v39, v49, v32, v48) /* arguments inferred */;
        v8 = *(uint64_t*)v38;
        v50 = runtime_mapiterinit(&g_c590c0) /* arguments inferred */;
        v51 = *(uint64_t*)v41;
        while (true) {
            v52 = *(uint64_t*)v47 == 0;
            if (v52) {
                v53 = 0;
                break;
            }
            uint64_t *v54 = *(uint64_t **)(v1 - 0x1e0);
            *(uint64_t*)v42 = *v54;
            *(uint128_t*)v43 = *(uint128_t*)(v54 + 1 /* 8 bytes */);
            *(uint128_t*)v44 = *(uint128_t*)(v54 + 3 /* 0x18 bytes */);
            *(uint128_t*)v45 = *(uint128_t*)(v54 + 5 /* 0x28 bytes */);
            *(uint128_t*)v46 = *(uint128_t*)(v54 + 7 /* 0x38 bytes */);
            if (*(uint64_t*)v46 == v51) {
                v53 = *(uint64_t*)(v1 - 0x2a0);
                break;
            }
            v50 = runtime_mapiternext(v47) /* arguments inferred */;
            v51 = *(uint64_t*)v41;
        }
        if (!v52) {
            uint64_t v55 = v1 - 0x9c4;
            *(uint32_t*)v55 = v53;
            uint64_t v56 = v1 - 0x100;
            uint64_t v57 = v1 - 0x938;
            *(uint64_t*)v57 = *(uint64_t*)v56;
            uint64_t v58 = v1 - 0x5b0;
            *(uint128_t*)v58 = unknown_xmm15_a6dc65;
            uint64_t v59 = v1 - 0x5a8;
            *(uint128_t*)v59 = unknown_xmm15_a6dc65;
            uint64_t v60 = v1 - 0x598;
            *(uint128_t*)v60 = unknown_xmm15_a6dc65;
            uint64_t v61 = v1 - 0x588;
            *(uint128_t*)v61 = unknown_xmm15_a6dc65;
            uint64_t v62 = v1 - 0x578;
            *(uint128_t*)v62 = unknown_xmm15_a6dc65;
            uint64_t v63 = g_197e348;
            *(uint64_t*)v38 = v8;
            sub_46562b(v50, v63) /* arguments inferred */;
            v8 = *(uint64_t*)v38;
            runtime_mapiterinit(&g_c590c0) /* arguments inferred */;
            v64 = *(uint64_t*)v57;
            while (true) {
                v65 = *(uint64_t*)v47 == 0;
                if (v65) {
                    *(uint128_t*)v58 = unknown_xmm15_a6dd05;
                    *(uint128_t*)v59 = unknown_xmm15_a6dd05;
                    *(uint128_t*)v60 = unknown_xmm15_a6dd05;
                    *(uint128_t*)v61 = unknown_xmm15_a6dd05;
                    *(uint128_t*)v62 = unknown_xmm15_a6dd05;
                    break;
                }
                uint64_t *v66 = *(uint64_t **)(v1 - 0x1e0);
                uint64_t v67 = v1 - 0x328;
                *(uint64_t*)v67 = *v66;
                uint64_t v68 = v1 - 0x320;
                *(uint128_t*)v68 = *(uint128_t*)(v66 + 1 /* 8 bytes */);
                uint64_t v69 = v1 - 0x310;
                *(uint128_t*)v69 = *(uint128_t*)(v66 + 3 /* 0x18 bytes */);
                uint64_t v70 = v1 - 0x300;
                *(uint128_t*)v70 = *(uint128_t*)(v66 + 5 /* 0x28 bytes */);
                uint64_t v71 = v1 - 0x2f0;
                *(uint128_t*)v71 = *(uint128_t*)(v66 + 7 /* 0x38 bytes */);
                if (*(uint64_t*)v71 == v64) {
                    *(uint64_t*)v58 = *(uint64_t*)v67;
                    *(uint128_t*)v59 = *(uint128_t*)v68;
                    *(uint128_t*)v60 = *(uint128_t*)v69;
                    *(uint128_t*)v61 = *(uint128_t*)v70;
                    *(uint128_t*)v62 = *(uint128_t*)v71;
                    break;
                }
                runtime_mapiternext(v47) /* arguments inferred */;
                v64 = *(uint64_t*)v57;
            }
            uint64_t v72 = v1 - 0x448;
            *(uint64_t*)v72 = *(uint64_t*)v58;
            uint64_t v73 = v1 - 0x440;
            *(uint128_t*)v73 = *(uint128_t*)v59;
            *(uint128_t*)(v1 - 0x430) = *(uint128_t*)v60;
            *(uint128_t*)(v1 - 0x420) = *(uint128_t*)v61;
            *(uint128_t*)(v1 - 0x410) = *(uint128_t*)v62;
            if (v65 || (v74 = *(uint64_t*)v73, v76 = *(uint64_t*)v72, v74 == 0)) {
                v74 = 0;
                v75 = 0;
                v76 = 0;
            } else {
                v75 = 1;
            }
            if ((uint8_t)v75 != 0) {
                uint64_t v77 = v1 - 0x840;
                *(uint64_t*)v77 = v76;
                uint64_t v78 = v1 - 0x980;
                *(uint64_t*)v78 = v74;
                struct s_a6d920_1 *v79 = (struct s_a6d920_1 *)runtime_mapaccess1_faststr(&g_c5a560, g_197e400, v76, v74) /* arguments inferred */;
                v80 = v79->field_8;
                v81 = v79->field_0;
                if (v80 != 0) {
                    uint64_t v82 = v1 - 0x858;
                    *(uint64_t*)v82 = v80;
                    v83 = *(uint32_t*)v55;
                    v84 = 0;
                    while (true) {
                        uint64_t v85 = v1 - 0x568;
                        *(uint64_t*)v85 = *(uint64_t*)v81;
                        uint64_t v86 = v1 - 0x560;
                        *(uint128_t*)v86 = *(uint128_t*)(v81 + 8);
                        uint64_t v87 = v1 - 0x550;
                        *(uint128_t*)v87 = *(uint128_t*)(v81 + 0x18);
                        uint64_t v88 = v1 - 0x540;
                        *(uint128_t*)v88 = *(uint128_t*)(v81 + 0x28);
                        *(uint128_t*)(v1 - 0x530) = *(uint128_t*)(v81 + 0x38);
                        if (v83 == (uint32_t)*(uint64_t*)(v1 - 0x528)) {
                            uint64_t v89 = v1 - 0x870;
                            *(uint64_t*)v89 = v84;
                            uint64_t v90 = v1 - 0x818;
                            *(uint64_t*)v90 = v81;
                            uint64_t v91 = tx2_internal_server_nearestPortalOf(*(uint64_t*)v56, *(uint64_t*)v40) /* arguments inferred */;
                            if (v91 == *(uint64_t*)v33) {
                                uint64_t v92 = v1 - 0x7d0;
                                *(uint128_t*)v92 = unknown_xmm15_a70400;
                                uint64_t v93 = v1 - 0x7c0;
                                *(uint128_t*)v93 = unknown_xmm15_a70400;
                                uint64_t v94 = v1 - 0x558;
                                uint64_t v95 = runtime_convTstring(*(uint64_t*)v86, *(uint64_t*)v94, *(uint64_t*)v33) /* arguments inferred */;
                                *(uint64_t*)v92 = (uint64_t)&g_c42c20;
                                *(uint64_t*)(v1 - 0x7c8) = v95;
                                uint64_t v96 = runtime_convT64(*(uint64_t*)v85) /* arguments inferred */;
                                *(uint64_t*)v93 = (uint64_t)&g_c42360;
                                *(uint64_t*)(v1 - 0x7b8) = v96;
                                uint64_t v98;
                                uint64_t v97 = fmt_Sprintf(&g_cddfa1, 0xf, v92, 2, 2, &rbx=v98) /* arguments inferred */;
                                uint64_t v99 = v1 - 0x760;
                                *(uint128_t*)v99 = unknown_xmm15_a70612;
                                uint64_t v100 = v1 - 0x758;
                                *(uint128_t*)v100 = unknown_xmm15_a70612;
                                uint64_t v101 = v1 - 0x748;
                                *(uint128_t*)v101 = unknown_xmm15_a70612;
                                *(uint64_t*)v99 = *(uint64_t*)v87;
                                uint64_t v102 = v1 - 0x548;
                                *(uint64_t*)v100 = *(uint64_t*)v102;
                                *(uint64_t*)(v1 - 0x750) = *(uint64_t*)v88;
                                *(uint64_t*)v101 = v97;
                                *(uint64_t*)(v1 - 0x740) = v98;
                                v103 = g_1980340;
                                v104 = *(uint64_t*)v33;
                                if (v104 >= g_1980348) {
                                    runtime_panicIndex(v104) /* arguments inferred */;
                                    __no_fallthrough(); /* inferred after call */
                                }
                                v105 = *(uint64_t*)v35;
                                uint64_t v106 = v105 + v103;
                                v107 = *(uint64_t*)(v106 + 0x60);
                                v108 = *(uint64_t*)(v106 + 0x58);
                                uint64_t v109 = *(uint64_t*)(v106 + 0x68);
                                uint64_t v110 = v107 + 1;
                                if (v109 < v110) {
                                    *(uint64_t*)(v1 - 0x820) = v106 + 0x58;
                                    uint64_t v111 = v1 - 0x7f0;
                                    *(uint64_t*)v111 = v103;
                                    uint64_t v112;
                                    v108 = runtime_growslice(0xc98ee0, v108, v107, v109, v110, v107, v106 + 0x58, &rbx=v107, &rcx=v112) /* arguments inferred */;
                                    v105 = *(uint64_t*)v35;
                                    v103 = *(uint64_t*)v111;
                                    uint64_t *v113 = (uint64_t *)(v103 + v105);
                                    v113[0xd] = v112;
                                    if (g_19d7cc0 != 0) {
                                        runtime_gcWriteBarrier(v108) /* arguments inferred */;
                                    } else {
                                        v113[0xb] = v108;
                                    }
                                    v104 = *(uint64_t*)v33;
                                }
                                *(uint64_t*)(v103 + v105 + 0x60) = v107 + 1;
                                uint64_t v114 = v108 + (v107 + v107 * 4) * 8;
                                if (g_19d7cc0 != 0) {
                                    v104 = runtime_typedmemmove(0xc98ee0, v114, v99) /* arguments inferred */;
                                } else {
                                    *(uint64_t*)v114 = *(uint64_t*)v99;
                                    *(uint128_t*)(v114 + 8) = *(uint128_t*)v100;
                                    *(uint128_t*)(v114 + 0x18) = *(uint128_t*)v101;
                                }
                                uint64_t v115 = v1 - 0x248;
                                *(uint64_t*)v38 = v8;
                                sub_46562b(v104) /* arguments inferred */;
                                v8 = *(uint64_t*)v38;
                                uint64_t v116 = runtime_convTstring(*(uint64_t*)v86, *(uint64_t*)v94) /* arguments inferred */;
                                *(uint64_t*)v115 = 0xc42c20;
                                *(uint64_t*)(v1 - 0x240) = v116;
                                uint64_t v117 = runtime_convT64(*(uint64_t*)v85) /* arguments inferred */;
                                *(uint64_t*)(v1 - 0x238) = 0xc42360;
                                *(uint64_t*)(v1 - 0x230) = v117;
                                uint64_t v118 = runtime_convTstring(*(uint64_t*)v36, *(uint64_t*)v37, 0xc42360) /* arguments inferred */;
                                *(uint64_t*)(v1 - 0x228) = 0xc42c20;
                                *(uint64_t*)(v1 - 0x220) = v118;
                                uint64_t v119 = runtime_convT64(*(uint64_t*)v87) /* arguments inferred */;
                                *(uint64_t*)(v1 - 0x218) = 0xc415a0;
                                *(uint64_t*)(v1 - 0x210) = v119;
                                uint64_t v120 = runtime_convT64(*(uint64_t*)v102) /* arguments inferred */;
                                *(uint64_t*)v48 = 0xc415a0;
                                *(uint64_t*)(v1 - 0x200) = v120;
                                uint64_t v121 = runtime_convT64(*(uint64_t*)v88) /* arguments inferred */;
                                *(uint64_t*)(v1 - 0x1f8) = 0xc415a0;
                                *(uint64_t*)(v1 - 0x1f0) = v121;
                                v122 = fmt_Sprintf(0xd14784, 0x36, v115, 6, 6, &rbx=v123) /* arguments inferred */;
                                v124 = g_1980328;
                                v125 = g_1980320;
                                uint64_t v126 = g_1980330;
                                uint64_t v127 = v124 + 1;
                                if (v126 < v127) {
                                    uint64_t v128 = v1 - 0x7e8;
                                    *(uint64_t*)v128 = v122;
                                    uint64_t v129 = v1 - 0x878;
                                    *(uint64_t*)v129 = v123;
                                    uint64_t v130;
                                    v125 = runtime_growslice(0xc42c20, v125, v124, v126, v127, &rbx=v124, &rcx=v130) /* arguments inferred */;
                                    g_1980330 = v130;
                                    if (g_19d7cc0 != 0) {
                                        runtime_gcWriteBarrier(v125) /* arguments inferred */;
                                    } else {
                                        g_1980320 = v125;
                                    }
                                    v122 = *(uint64_t*)v128;
                                    v123 = *(uint64_t*)v129;
                                }
                                g_1980328 = v124 + 1;
                                uint64_t v131 = v125 + (v124 << 4);
                                *(uint64_t*)(v131 + 8) = v123;
                                if (g_19d7cc0 != 0) {
                                    runtime_gcWriteBarrier(v122) /* arguments inferred */;
                                } else {
                                    *(uint64_t*)v131 = v122;
                                }
                                v84 = *(uint64_t*)v89;
                                v80 = *(uint64_t*)v82;
                                v81 = *(uint64_t*)v90;
                                v83 = *(uint32_t*)v55;
                            } else {
                                uint64_t v132 = v1 - 0x738;
                                *(uint128_t*)v132 = unknown_xmm15_a70400;
                                uint64_t v133 = v1 - 0x728;
                                *(uint128_t*)v133 = unknown_xmm15_a70400;
                                uint64_t v134 = v1 - 0x718;
                                *(uint128_t*)v134 = unknown_xmm15_a70400;
                                uint64_t v135 = runtime_convTstring(*(uint64_t*)v86, *(uint64_t*)(v1 - 0x558), *(uint64_t*)v33) /* arguments inferred */;
                                *(uint64_t*)v132 = (uint64_t)&g_c42c20;
                                *(uint64_t*)(v1 - 0x730) = v135;
                                uint64_t v136 = runtime_convT64(*(uint64_t*)v85) /* arguments inferred */;
                                *(uint64_t*)v133 = (uint64_t)&g_c42360;
                                *(uint64_t*)(v1 - 0x720) = v136;
                                uint64_t v137 = runtime_convTstring(*(uint64_t*)v36, *(uint64_t*)v37, (uint64_t)&g_c42360) /* arguments inferred */;
                                *(uint64_t*)v134 = (uint64_t)&g_c42c20;
                                *(uint64_t*)(v1 - 0x710) = v137;
                                v138 = fmt_Sprintf(&g_d2d8b5, 0x53, v132, 3, 3, &rbx=v139) /* arguments inferred */;
                                v140 = g_1980328;
                                v141 = g_1980320;
                                uint64_t v142 = g_1980330;
                                uint64_t v143 = v140 + 1;
                                if (v142 < v143) {
                                    uint64_t v144 = v1 - 0x878;
                                    *(uint64_t*)v144 = v139;
                                    uint64_t v145 = v1 - 0x7e8;
                                    *(uint64_t*)v145 = v138;
                                    uint64_t v146;
                                    v141 = runtime_growslice(&g_c42c20, v141, v140, v142, v143, &rbx=v140, &rcx=v146) /* arguments inferred */;
                                    g_1980330 = v146;
                                    if (g_19d7cc0 != 0) {
                                        runtime_gcWriteBarrier(v141) /* arguments inferred */;
                                    } else {
                                        g_1980320 = v141;
                                    }
                                    v138 = *(uint64_t*)v145;
                                    v139 = *(uint64_t*)v144;
                                }
                                g_1980328 = v140 + 1;
                                uint64_t v147 = v141 + (v140 << 4);
                                *(uint64_t*)(v147 + 8) = v139;
                                if (g_19d7cc0 != 0) {
                                    runtime_gcWriteBarrier(v138) /* arguments inferred */;
                                } else {
                                    *(uint64_t*)v147 = v138;
                                }
                                v84 = *(uint64_t*)v89;
                                v80 = *(uint64_t*)v82;
                                v81 = *(uint64_t*)v90;
                                v83 = *(uint32_t*)v55;
                            }
                        }
                        v84 = v84 + 1;
                        if ((int64_t)v80 <= (int64_t)v84) break;
                        v81 = v81 + 0x48;
                    }
                }
                v148 = g_1966bb8;
                v149 = g_1966bb0;
                if (v148 != 0) {
                    uint64_t v150 = v1 - 0x858;
                    *(uint64_t*)v150 = v148;
                    v151 = *(uint64_t*)v78;
                    v152 = *(uint32_t*)v55;
                    v153 = 0;
                    while (true) {
                        uint64_t v154 = v1 - 0x870;
                        *(uint64_t*)v154 = v153;
                        uint64_t v155 = v1 - 0x808;
                        *(uint64_t*)v155 = (uint64_t)v149;
                        uint64_t v156 = v1 - 0x708;
                        *(uint128_t*)v156 = *v149;
                        uint64_t v157 = v1 - 0x6f8;
                        *(uint128_t*)v157 = v149[1];
                        uint64_t v158 = v1 - 0x6e8;
                        *(uint128_t*)v158 = v149[2];
                        uint64_t v159 = v1 - 0x6d8;
                        *(uint128_t*)v159 = v149[3];
                        uint64_t v160 = *(uint64_t*)(v1 - 0x700);
                        if (v151 == v160) {
                            v161 = (uint32_t)runtime_memequal(*(uint64_t*)v156, *(uint64_t*)v77, v160) /* arguments inferred */ ^ 1;
                            v148 = *(uint64_t*)v150;
                            v149 = *(uint128_t **)v155;
                            v151 = *(uint64_t*)v78;
                            v152 = *(uint32_t*)v55;
                            v153 = *(uint64_t*)v154;
                        } else {
                            v161 = 1;
                        }
                        if ((uint8_t)v161 == 0 && v152 == (uint32_t)*(uint64_t*)v157) {
                            uint64_t v162 = v1 - 0x6e0;
                            uint64_t v163 = v1 - 0x6d0;
                            uint64_t v164 = tx2_internal_server_nearestPortalOf(*(uint64_t*)v56, *(uint64_t*)v40, v161) /* arguments inferred */;
                            if (v164 == *(uint64_t*)v33) {
                                uint64_t v165 = v1 - 0x788;
                                *(uint128_t*)v165 = unknown_xmm15_a6ff8e;
                                uint64_t v166 = v1 - 0x780;
                                *(uint128_t*)v166 = unknown_xmm15_a6ff8e;
                                uint64_t v167 = v1 - 0x770;
                                *(uint128_t*)v167 = unknown_xmm15_a6ff8e;
                                *(uint64_t*)v165 = *(uint64_t*)v162;
                                *(uint64_t*)v166 = *(uint64_t*)v159;
                                *(uint64_t*)(v1 - 0x778) = *(uint64_t*)v163;
                                uint64_t v168 = v1 - 0x6f0;
                                uint64_t v170;
                                uint64_t v169 = runtime_concatstring2(0, 0xcd4f4e, 8, *(uint64_t*)v168, *(uint64_t*)v158, &rbx=v170) /* arguments inferred */;
                                *(uint64_t*)v167 = v169;
                                *(uint64_t*)(v1 - 0x768) = v170;
                                v171 = g_1980340;
                                v172 = *(uint64_t*)v33;
                                if (v172 >= g_1980348) {
                                    runtime_panicIndex(v172) /* arguments inferred */;
                                    __no_fallthrough(); /* inferred after call */
                                }
                                v173 = *(uint64_t*)v35;
                                uint64_t v174 = v173 + v171;
                                v175 = *(uint64_t*)(v174 + 0x60);
                                v176 = *(uint64_t*)(v174 + 0x58);
                                uint64_t v177 = *(uint64_t*)(v174 + 0x68);
                                uint64_t v178 = v175 + 1;
                                if (v177 < v178) {
                                    *(uint64_t*)(v1 - 0x810) = v174 + 0x58;
                                    uint64_t v179 = v1 - 0x7f0;
                                    *(uint64_t*)v179 = v171;
                                    uint64_t v180;
                                    v176 = runtime_growslice(0xc98ee0, v176, v175, v177, v178, v173, v174 + 0x58, &rbx=v175, &rcx=v180) /* arguments inferred */;
                                    v171 = *(uint64_t*)v179;
                                    uint64_t v181 = v171 + *(uint64_t*)v35;
                                    *(uint64_t*)(v181 + 0x68) = v180;
                                    if (g_19d7cc0 != 0) {
                                        runtime_gcWriteBarrier(v176) /* arguments inferred */;
                                    } else {
                                        *(uint64_t*)(v181 + 0x58) = v176;
                                    }
                                    v173 = *(uint64_t*)v35;
                                    v172 = *(uint64_t*)v33;
                                }
                                *(uint64_t*)(v171 + v173 + 0x60) = v175 + 1;
                                uint64_t v182 = v176 + (v175 + v175 * 4) * 8;
                                if (g_19d7cc0 != 0) {
                                    v172 = runtime_typedmemmove(0xc98ee0, v182, v165) /* arguments inferred */;
                                } else {
                                    *(uint64_t*)v182 = *(uint64_t*)v165;
                                    *(uint128_t*)(v182 + 8) = *(uint128_t*)v166;
                                    *(uint128_t*)(v182 + 0x18) = *(uint128_t*)v167;
                                }
                                uint64_t v183 = v1 - 0x298;
                                *(uint64_t*)v38 = v8;
                                sub_465630(v172) /* arguments inferred */;
                                v8 = *(uint64_t*)v38;
                                uint64_t v184 = runtime_convTstring(*(uint64_t*)v168, *(uint64_t*)v158) /* arguments inferred */;
                                *(uint64_t*)v183 = 0xc42c20;
                                *(uint64_t*)(v1 - 0x290) = v184;
                                uint64_t v185 = runtime_convTstring(*(uint64_t*)v36, *(uint64_t*)v37, 0xc42c20) /* arguments inferred */;
                                *(uint64_t*)(v1 - 0x288) = 0xc42c20;
                                *(uint64_t*)(v1 - 0x280) = v185;
                                uint64_t v186 = runtime_convT64(*(uint64_t*)v162) /* arguments inferred */;
                                *(uint64_t*)(v1 - 0x278) = 0xc415a0;
                                *(uint64_t*)(v1 - 0x270) = v186;
                                uint64_t v187 = runtime_convT64(*(uint64_t*)v159) /* arguments inferred */;
                                *(uint64_t*)(v1 - 0x268) = 0xc415a0;
                                *(uint64_t*)(v1 - 0x260) = v187;
                                uint64_t v188 = runtime_convT64(*(uint64_t*)v163) /* arguments inferred */;
                                *(uint64_t*)(v1 - 0x258) = 0xc415a0;
                                *(uint64_t*)(v1 - 0x250) = v188;
                                v189 = fmt_Sprintf(0xd0fe6e, 0x31, v183, 5, 5, &rbx=v190) /* arguments inferred */;
                                v191 = g_1980328;
                                v192 = g_1980320;
                                uint64_t v193 = g_1980330;
                                uint64_t v194 = v191 + 1;
                                if (v193 < v194) {
                                    uint64_t v195 = v1 - 0x7e8;
                                    *(uint64_t*)v195 = v189;
                                    uint64_t v196 = v1 - 0x878;
                                    *(uint64_t*)v196 = v190;
                                    uint64_t v197;
                                    v192 = runtime_growslice(0xc42c20, v192, v191, v193, v194, &rbx=v191, &rcx=v197) /* arguments inferred */;
                                    g_1980330 = v197;
                                    if (g_19d7cc0 != 0) {
                                        runtime_gcWriteBarrier(v192) /* arguments inferred */;
                                    } else {
                                        g_1980320 = v192;
                                    }
                                    v189 = *(uint64_t*)v195;
                                    v190 = *(uint64_t*)v196;
                                }
                                g_1980328 = v191 + 1;
                                uint64_t v198 = v192 + (v191 << 4);
                                *(uint64_t*)(v198 + 8) = v190;
                                if (g_19d7cc0 != 0) {
                                    runtime_gcWriteBarrier(v189) /* arguments inferred */;
                                } else {
                                    *(uint64_t*)v198 = v189;
                                }
                                v153 = *(uint64_t*)v154;
                                v148 = *(uint64_t*)v150;
                                v149 = *(uint128_t **)v155;
                                v151 = *(uint64_t*)v78;
                                v152 = *(uint32_t*)v55;
                            } else {
                                v153 = *(uint64_t*)v154;
                                v148 = *(uint64_t*)v150;
                                v149 = *(uint128_t **)v155;
                                v151 = *(uint64_t*)v78;
                                v152 = *(uint32_t*)v55;
                            }
                        }
                        v153 = v153 + 1;
                        if ((int64_t)v148 <= (int64_t)v153) break;
                        v149 = v149 + 4 /* 0x40 bytes */;
                    }
                }
            }
        }
        v30 = *(uint64_t*)v33 + 1;
        v29 = *(uint64_t*)v10;
        v13 = *(uint8_t*)v15;
    }
    if (g_19d6bca != 0) {
        v199 = g_1980348;
        *(uint64_t*)v10 = v199;
        v200 = 0;
        while ((int64_t)v200 < (int64_t)v199) {
            uint64_t v201 = g_1980340;
            uint64_t v202 = g_1980348;
            if (v200 >= v202) {
                runtime_panicIndex(v200) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint64_t v203 = v1 - 0x8c0;
            *(uint64_t*)v203 = v200;
            uint64_t v204 = v1 - 0x7f0;
            *(uint64_t*)v204 = v201;
            uint64_t v205 = v200 * 0x78;
            uint64_t v206 = v1 - 0x850;
            *(uint64_t*)v206 = v205;
            uint64_t v207 = *(uint64_t*)(v205 + v201 + 0x10);
            uint64_t v208 = v1 - 0x940;
            *(uint64_t*)v208 = v207;
            uint64_t v209 = v1 - 0x5f8;
            *(uint128_t*)v209 = unknown_xmm15_a6d995;
            uint64_t v210 = v1 - 0x5f0;
            *(uint128_t*)v210 = unknown_xmm15_a6d995;
            uint64_t v211 = v1 - 0x5e0;
            *(uint128_t*)v211 = unknown_xmm15_a6d995;
            uint64_t v212 = v1 - 0x5d0;
            *(uint128_t*)v212 = unknown_xmm15_a6d995;
            uint64_t v213 = v1 - 0x5c0;
            *(uint128_t*)v213 = unknown_xmm15_a6d995;
            uint64_t v214 = v1 - 0x1e8;
            uint64_t v215 = v1 - 0x208;
            uint64_t v216 = v1 - 0xa18;
            uint64_t v217 = g_197e348;
            *(uint64_t*)v216 = v8;
            sub_46562b(v200, v217, v202, v215, v201, v207) /* arguments inferred */;
            uint64_t v218 = *(uint64_t*)v216;
            v219 = (struct s_a6d920_2 *)runtime_mapiterinit(0xc590c0) /* arguments inferred */;
            v220 = *(uint64_t*)v208;
            while (true) {
                v221 = *(uint64_t*)v214;
                v222 = v221 == 0;
                if (v222) {
                    *(uint128_t*)v209 = unknown_xmm15_a6efc2;
                    *(uint128_t*)v210 = unknown_xmm15_a6efc2;
                    *(uint128_t*)v211 = unknown_xmm15_a6efc2;
                    *(uint128_t*)v212 = unknown_xmm15_a6efc2;
                    *(uint128_t*)v213 = unknown_xmm15_a6efc2;
                    break;
                }
                uint64_t *v223 = *(uint64_t **)(v1 - 0x1e0);
                uint64_t v224 = v1 - 0x370;
                *(uint64_t*)v224 = *v223;
                uint64_t v225 = v1 - 0x368;
                *(uint128_t*)v225 = *(uint128_t*)(v223 + 1 /* 8 bytes */);
                uint64_t v226 = v1 - 0x358;
                *(uint128_t*)v226 = *(uint128_t*)(v223 + 3 /* 0x18 bytes */);
                uint64_t v227 = v1 - 0x348;
                *(uint128_t*)v227 = *(uint128_t*)(v223 + 5 /* 0x28 bytes */);
                uint64_t v228 = v1 - 0x338;
                *(uint128_t*)v228 = *(uint128_t*)(v223 + 7 /* 0x38 bytes */);
                if (*(uint64_t*)v228 == v220) {
                    *(uint64_t*)v209 = *(uint64_t*)v224;
                    *(uint128_t*)v210 = *(uint128_t*)v225;
                    *(uint128_t*)v211 = *(uint128_t*)v226;
                    *(uint128_t*)v212 = *(uint128_t*)v227;
                    *(uint128_t*)v213 = *(uint128_t*)v228;
                    break;
                }
                v219 = (struct s_a6d920_2 *)runtime_mapiternext(v214) /* arguments inferred */;
                v220 = *(uint64_t*)v208;
            }
            uint64_t v229 = v1 - 0x490;
            *(uint64_t*)v229 = *(uint64_t*)v209;
            uint64_t v230 = v1 - 0x488;
            *(uint128_t*)v230 = *(uint128_t*)v210;
            *(uint128_t*)(v1 - 0x478) = *(uint128_t*)v211;
            *(uint128_t*)(v1 - 0x468) = *(uint128_t*)v212;
            *(uint128_t*)(v1 - 0x458) = *(uint128_t*)v213;
            if (v222 || *(uint64_t*)v230 == 0) {
                v231 = 0;
                v232 = 0;
                v233 = 0;
                v234 = 0;
            } else {
                v219 = (struct s_a6d920_2 *)runtime_mapaccess2_faststr(0xc5b520, g_197e430, *(uint64_t*)v229, *(uint64_t*)v230, v221) /* arguments inferred */;
                v232 = (uint128_t)v219->field_0;
                v233 = (uint128_t)v219->field_8;
                v231 = (uint128_t)v219->field_10;
                v234 = (uint128_t)v219->field_18;
            }
            uint64_t v235 = v1 - 0x9b8;
            *(uint64_t*)v235 = v231;
            uint64_t v236 = v1 - 0x998;
            *(uint64_t*)v236 = v234;
            *(uint64_t*)v6 = v233;
            uint64_t v237 = v1 - 0x9a8;
            *(uint64_t*)v237 = v232;
            uint64_t v238 = v1 - 0x948;
            *(uint64_t*)v238 = *(uint64_t*)(*(uint64_t*)v206 + *(uint64_t*)v204 + 0x30);
            uint64_t v239 = v1 - 0x640;
            *(uint128_t*)v239 = unknown_xmm15_a6efc2;
            uint64_t v240 = v1 - 0x638;
            *(uint128_t*)v240 = unknown_xmm15_a6efc2;
            uint64_t v241 = v1 - 0x628;
            *(uint128_t*)v241 = unknown_xmm15_a6efc2;
            uint64_t v242 = v1 - 0x618;
            *(uint128_t*)v242 = unknown_xmm15_a6efc2;
            uint64_t v243 = v1 - 0x608;
            *(uint128_t*)v243 = unknown_xmm15_a6efc2;
            uint64_t v244 = g_197e348;
            *(uint64_t*)v216 = v218;
            sub_46562b(v219, v244) /* arguments inferred */;
            v8 = *(uint64_t*)v216;
            runtime_mapiterinit(0xc590c0) /* arguments inferred */;
            v245 = *(uint64_t*)v238;
            while (true) {
                v246 = *(uint64_t*)v214;
                v247 = v246 == 0;
                if (v247) {
                    *(uint128_t*)v239 = unknown_xmm15_a6f18c;
                    *(uint128_t*)v240 = unknown_xmm15_a6f18c;
                    *(uint128_t*)v241 = unknown_xmm15_a6f18c;
                    *(uint128_t*)v242 = unknown_xmm15_a6f18c;
                    *(uint128_t*)v243 = unknown_xmm15_a6f18c;
                    break;
                }
                uint64_t *v248 = *(uint64_t **)(v1 - 0x1e0);
                uint64_t v249 = v1 - 0x3b8;
                *(uint64_t*)v249 = *v248;
                uint64_t v250 = v1 - 0x3b0;
                *(uint128_t*)v250 = *(uint128_t*)(v248 + 1 /* 8 bytes */);
                uint64_t v251 = v1 - 0x3a0;
                *(uint128_t*)v251 = *(uint128_t*)(v248 + 3 /* 0x18 bytes */);
                uint64_t v252 = v1 - 0x390;
                *(uint128_t*)v252 = *(uint128_t*)(v248 + 5 /* 0x28 bytes */);
                uint64_t v253 = v1 - 0x380;
                *(uint128_t*)v253 = *(uint128_t*)(v248 + 7 /* 0x38 bytes */);
                if (*(uint64_t*)v253 == v245) {
                    *(uint64_t*)v239 = *(uint64_t*)v249;
                    *(uint128_t*)v240 = *(uint128_t*)v250;
                    *(uint128_t*)v241 = *(uint128_t*)v251;
                    *(uint128_t*)v242 = *(uint128_t*)v252;
                    *(uint128_t*)v243 = *(uint128_t*)v253;
                    break;
                }
                runtime_mapiternext(v214) /* arguments inferred */;
                v245 = *(uint64_t*)v238;
            }
            uint64_t v254 = v1 - 0x4d8;
            *(uint64_t*)v254 = *(uint64_t*)v239;
            uint64_t v255 = v1 - 0x4d0;
            *(uint128_t*)v255 = *(uint128_t*)v240;
            *(uint128_t*)(v1 - 0x4c0) = *(uint128_t*)v241;
            *(uint128_t*)(v1 - 0x4b0) = *(uint128_t*)v242;
            *(uint128_t*)(v1 - 0x4a0) = *(uint128_t*)v243;
            if (v247 || *(uint64_t*)v255 == 0) {
                v256 = 0;
                v257 = 0;
                v258 = 0;
                v259 = 0;
            } else {
                struct s_a6d920_3 *v260 = (struct s_a6d920_3 *)runtime_mapaccess2_faststr(0xc5b520, g_197e430, *(uint64_t*)v254, *(uint64_t*)v255, v246) /* arguments inferred */;
                v257 = (uint128_t)v260->field_0;
                v258 = (uint128_t)v260->field_8;
                v256 = (uint128_t)v260->field_10;
                v259 = (uint128_t)v260->field_18;
            }
            uint64_t v261 = v1 - 0x990;
            *(uint64_t*)v261 = v258;
            uint64_t v262 = v1 - 0x9b0;
            *(uint64_t*)v262 = v257;
            uint64_t v263 = v1 - 0x9a0;
            *(uint64_t*)v263 = v259;
            uint64_t v264 = v1 - 0x9c0;
            *(uint64_t*)v264 = v256;
            uint64_t v265 = tx2_internal_server_clampToBounds(*(uint64_t*)(*(uint64_t*)v206 + *(uint64_t*)v204 + 0x10)) /* arguments inferred */;
            uint128_t v266 = __result_xmm0();
            uint128_t v267 = __result_xmm1();
            if ((uint8_t)v265 != 0) {
                uint64_t v268 = v1 - 0x8f0;
                *(uint64_t*)v268 = v266;
                uint64_t v269 = v1 - 0x908;
                *(uint64_t*)v269 = v267;
                uint64_t v270 = v1 - 0x98;
                *(uint64_t*)v216 = v8;
                sub_465619(v265) /* arguments inferred */;
                v8 = *(uint64_t*)v216;
                struct s_a6d920_4 *v271 = (struct s_a6d920_4 *)(*(uint64_t*)v206 + *(uint64_t*)v204);
                uint64_t v272 = runtime_convTstring(v271->field_0, v271->field_8, *(uint64_t*)v204) /* arguments inferred */;
                *(uint64_t*)v270 = 0xc42c20;
                *(uint64_t*)(v1 - 0x90) = v272;
                uint64_t v273 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v204 + *(uint64_t*)v206 + 0x18)) /* arguments inferred */;
                *(uint64_t*)(v1 - 0x88) = 0xc415a0;
                *(uint64_t*)(v1 - 0x80) = v273;
                uint64_t v274 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v204 + *(uint64_t*)v206 + 0x28)) /* arguments inferred */;
                *(uint64_t*)(v1 - 0x78) = 0xc415a0;
                *(uint64_t*)(v1 - 0x70) = v274;
                uint64_t v275 = runtime_convT64(*(uint64_t*)v268) /* arguments inferred */;
                *(uint64_t*)(v1 - 0x68) = 0xc415a0;
                *(uint64_t*)(v1 - 0x60) = v275;
                uint64_t v276 = runtime_convT64(*(uint64_t*)v269) /* arguments inferred */;
                *(uint64_t*)(v1 - 0x58) = 0xc415a0;
                *(uint64_t*)(v1 - 0x50) = v276;
                uint64_t v277 = runtime_convT64(*(uint64_t*)v237) /* arguments inferred */;
                *(uint64_t*)(v1 - 0x48) = 0xc415a0;
                *(uint64_t*)(v1 - 0x40) = v277;
                uint64_t v278 = runtime_convT64(*(uint64_t*)v6) /* arguments inferred */;
                *(uint64_t*)(v1 - 0x38) = 0xc415a0;
                *(uint64_t*)(v1 - 0x30) = v278;
                uint64_t v279 = runtime_convT64(*(uint64_t*)v235) /* arguments inferred */;
                *(uint64_t*)(v1 - 0x28) = 0xc415a0;
                *(uint64_t*)(v1 - 0x20) = v279;
                uint64_t v280 = runtime_convT64(*(uint64_t*)v236) /* arguments inferred */;
                *(uint64_t*)(v1 - 0x18) = 0xc415a0;
                *(uint64_t*)(v1 - 0x10) = v280;
                v281 = fmt_Sprintf(0xd3787f, 0x5f, v270, 9, 9, &rbx=v282) /* arguments inferred */;
                v283 = g_1980328;
                v284 = g_1980320;
                uint64_t v285 = g_1980330;
                uint64_t v286 = v283 + 1;
                if (v285 < v286) {
                    *(uint64_t*)(v1 - 0x7e8) = v281;
                    uint64_t v287 = v1 - 0x858;
                    *(uint64_t*)v287 = v282;
                    uint64_t v288;
                    v284 = runtime_growslice(0xc42c20, v284, v283, v285, v286, &rbx=v283, &rcx=v288) /* arguments inferred */;
                    g_1980330 = v288;
                    if (g_19d7cc0 != 0) {
                        runtime_gcWriteBarrier(v284) /* arguments inferred */;
                    } else {
                        g_1980320 = v284;
                    }
                    v281 = *(uint64_t*)(v1 - 0x7e8);
                    v282 = *(uint64_t*)v287;
                }
                g_1980328 = v283 + 1;
                uint64_t v289 = v284 + (v283 << 4);
                *(uint64_t*)(v289 + 8) = v282;
                if (g_19d7cc0 != 0) {
                    runtime_gcWriteBarrier(v281) /* arguments inferred */;
                } else {
                    *(uint64_t*)v289 = v281;
                }
                v290 = *(uint64_t*)v206;
                v291 = *(uint64_t*)v204;
                uint64_t *v292 = (uint64_t *)(v291 + v290);
                v292[3] = *(uint64_t*)v268;
                v292[5] = *(uint64_t*)v269;
            } else {
                v290 = *(uint64_t*)v206;
                v291 = *(uint64_t*)v204;
            }
            v293 = *(uint64_t*)(v290 + v291 + 0x60);
            uint64_t v294 = v1 - 0x858;
            *(uint64_t*)v294 = v293;
            v295 = 0;
            while ((int64_t)v295 < (int64_t)v293) {
                uint64_t *v296 = (uint64_t *)(v290 + v291);
                uint64_t v297 = v296[2];
                uint64_t v298 = v296[0xb];
                if (v295 >= v296[0xc]) {
                    runtime_panicIndex(v295, v291, v296[0xc], v297, v293, v298) /* arguments inferred */;
                    __no_fallthrough(); /* inferred after call */
                }
                uint64_t v299 = v1 - 0x8d0;
                *(uint64_t*)v299 = v295;
                uint64_t v300 = v295 + v295 * 4;
                uint64_t v301 = v1 - 0x870;
                *(uint64_t*)v301 = v300;
                uint64_t v302 = tx2_internal_server_clampToBounds(v297, v291, v300, v297, v293, v298) /* arguments inferred */;
                uint128_t v303 = __result_xmm0();
                uint128_t v304 = __result_xmm1();
                if ((uint8_t)v302 != 0) {
                    uint64_t v305 = v1 - 0x8f8;
                    *(uint64_t*)v305 = v303;
                    uint64_t v306 = v1 - 0x910;
                    *(uint64_t*)v306 = v304;
                    uint64_t v307 = v1 - 0x248;
                    *(uint64_t*)v216 = v8;
                    sub_46562b(v302) /* arguments inferred */;
                    v8 = *(uint64_t*)v216;
                    struct s_a6d920_5 *v308 = (struct s_a6d920_5 *)(*(uint64_t*)v206 + *(uint64_t*)v204);
                    uint64_t v309 = runtime_convTstring(v308->field_0, v308->field_8, *(uint64_t*)v204) /* arguments inferred */;
                    *(uint64_t*)v307 = 0xc42c20;
                    *(uint64_t*)(v1 - 0x240) = v309;
                    struct s_a6d920_6 *v310 = (struct s_a6d920_6 *)(*(uint64_t*)v206 + *(uint64_t*)v204);
                    if (*(uint64_t*)v299 >= v310->field_60) {
                        runtime_panicIndex(*(uint64_t*)v299) /* arguments inferred */;
                        __no_fallthrough(); /* inferred after call */
                    }
                    struct s_a6d920_7 *v311 = (struct s_a6d920_7 *)(v310->field_58 + *(uint64_t*)v301 * 8);
                    uint64_t v312 = runtime_convTstring(v311->field_18, v311->field_20, *(uint64_t*)v301) /* arguments inferred */;
                    *(uint64_t*)(v1 - 0x238) = 0xc42c20;
                    *(uint64_t*)(v1 - 0x230) = v312;
                    struct s_a6d920_8 *v313 = (struct s_a6d920_8 *)(*(uint64_t*)v206 + *(uint64_t*)v204);
                    uint64_t *v314 = v313->field_58;
                    if (*(uint64_t*)v299 >= v313->field_60) {
                        runtime_panicIndex(*(uint64_t*)v299) /* arguments inferred */;
                        __no_fallthrough(); /* inferred after call */
                    }
                    uint64_t v315 = runtime_convT64(v314[*(uint64_t*)v301]) /* arguments inferred */;
                    *(uint64_t*)(v1 - 0x228) = 0xc415a0;
                    *(uint64_t*)(v1 - 0x220) = v315;
                    struct s_a6d920_9 *v316 = (struct s_a6d920_9 *)(*(uint64_t*)v206 + *(uint64_t*)v204);
                    uint64_t v317 = v316->field_60;
                    if (*(uint64_t*)v299 >= v317) {
                        runtime_panicIndex(*(uint64_t*)v299, *(uint64_t*)v206, v317, v316->field_58, v317) /* arguments inferred */;
                        __no_fallthrough(); /* inferred after call */
                    }
                    uint64_t v318 = runtime_convT64(*(uint64_t*)(v316->field_58 + *(uint64_t*)v301 * 8 + 0x10), *(uint64_t*)v206, *(uint64_t*)v301, v316->field_58, v317) /* arguments inferred */;
                    *(uint64_t*)(v1 - 0x218) = 0xc415a0;
                    *(uint64_t*)(v1 - 0x210) = v318;
                    uint64_t v319 = runtime_convT64(*(uint64_t*)v305) /* arguments inferred */;
                    *(uint64_t*)v215 = 0xc415a0;
                    *(uint64_t*)(v1 - 0x200) = v319;
                    uint64_t v320 = runtime_convT64(*(uint64_t*)v306) /* arguments inferred */;
                    *(uint64_t*)(v1 - 0x1f8) = 0xc415a0;
                    *(uint64_t*)(v1 - 0x1f0) = v320;
                    v321 = fmt_Sprintf(0xd11a90, 0x33, v307, 6, 6, &rbx=v322) /* arguments inferred */;
                    v323 = g_1980328;
                    v324 = g_1980320;
                    uint64_t v325 = g_1980330;
                    uint64_t v326 = v323 + 1;
                    if (v325 < v326) {
                        *(uint64_t*)(v1 - 0x7e8) = v321;
                        uint64_t v327 = v1 - 0x878;
                        *(uint64_t*)v327 = v322;
                        uint64_t v328;
                        v324 = runtime_growslice(0xc42c20, v324, v323, v325, v326, &rbx=v323, &rcx=v328) /* arguments inferred */;
                        g_1980330 = v328;
                        if (g_19d7cc0 != 0) {
                            runtime_gcWriteBarrier(v324) /* arguments inferred */;
                        } else {
                            g_1980320 = v324;
                        }
                        v321 = *(uint64_t*)(v1 - 0x7e8);
                        v322 = *(uint64_t*)v327;
                    }
                    g_1980328 = v323 + 1;
                    uint64_t v329 = v324 + (v323 << 4);
                    *(uint64_t*)(v329 + 8) = v322;
                    if (g_19d7cc0 != 0) {
                        runtime_gcWriteBarrier(v321) /* arguments inferred */;
                    } else {
                        *(uint64_t*)v329 = v321;
                    }
                    v290 = *(uint64_t*)v206;
                    uint64_t v330 = v290 + *(uint64_t*)v204;
                    v331 = *(uint64_t*)v299;
                    if (v331 >= *(uint64_t*)(v330 + 0x60)) {
                        runtime_panicIndex(v331, v290, *(uint64_t*)(v330 + 0x60), v329, *(uint64_t*)(v330 + 0x58)) /* arguments inferred */;
                        __no_fallthrough(); /* inferred after call */
                    }
                    struct s_a6d920_10 *v332 = (struct s_a6d920_10 *)(*(uint64_t*)(v330 + 0x58) + *(uint64_t*)v301 * 8);
                    v332->field_0 = *(uint64_t*)v305;
                    v332->field_10 = *(uint64_t*)v306;
                } else {
                    v331 = *(uint64_t*)v299;
                    v290 = *(uint64_t*)v206;
                }
                v295 = v331 + 1;
                v293 = *(uint64_t*)v294;
                v291 = *(uint64_t*)v204;
            }
            uint64_t v333 = tx2_internal_server_clampToBounds(*(uint64_t*)(v290 + v291 + 0x30), v291) /* arguments inferred */;
            uint128_t v334 = __result_xmm0();
            uint128_t v335 = __result_xmm1();
            if ((uint8_t)v333 != 0) {
                uint64_t v336 = v1 - 0x900;
                *(uint64_t*)v336 = v334;
                uint64_t v337 = v1 - 0x918;
                *(uint64_t*)v337 = v335;
                uint64_t v338 = v1 - 0x98;
                *(uint64_t*)v216 = v8;
                sub_465619(v333) /* arguments inferred */;
                v8 = *(uint64_t*)v216;
                struct s_a6d920_11 *v339 = (struct s_a6d920_11 *)(*(uint64_t*)v206 + *(uint64_t*)v204);
                uint64_t v340 = runtime_convTstring(v339->field_0, v339->field_8, *(uint64_t*)v204) /* arguments inferred */;
                *(uint64_t*)v338 = 0xc42c20;
                *(uint64_t*)(v1 - 0x90) = v340;
                uint64_t v341 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v204 + *(uint64_t*)v206 + 0x38)) /* arguments inferred */;
                *(uint64_t*)(v1 - 0x88) = 0xc415a0;
                *(uint64_t*)(v1 - 0x80) = v341;
                uint64_t v342 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v204 + *(uint64_t*)v206 + 0x48)) /* arguments inferred */;
                *(uint64_t*)(v1 - 0x78) = 0xc415a0;
                *(uint64_t*)(v1 - 0x70) = v342;
                uint64_t v343 = runtime_convT64(*(uint64_t*)v336) /* arguments inferred */;
                *(uint64_t*)(v1 - 0x68) = 0xc415a0;
                *(uint64_t*)(v1 - 0x60) = v343;
                uint64_t v344 = runtime_convT64(*(uint64_t*)v337) /* arguments inferred */;
                *(uint64_t*)(v1 - 0x58) = 0xc415a0;
                *(uint64_t*)(v1 - 0x50) = v344;
                uint64_t v345 = runtime_convT64(*(uint64_t*)v262) /* arguments inferred */;
                *(uint64_t*)(v1 - 0x48) = 0xc415a0;
                *(uint64_t*)(v1 - 0x40) = v345;
                uint64_t v346 = runtime_convT64(*(uint64_t*)v261) /* arguments inferred */;
                *(uint64_t*)(v1 - 0x38) = 0xc415a0;
                *(uint64_t*)(v1 - 0x30) = v346;
                uint64_t v347 = runtime_convT64(*(uint64_t*)v264) /* arguments inferred */;
                *(uint64_t*)(v1 - 0x28) = 0xc415a0;
                *(uint64_t*)(v1 - 0x20) = v347;
                uint64_t v348 = runtime_convT64(*(uint64_t*)v263) /* arguments inferred */;
                *(uint64_t*)(v1 - 0x18) = 0xc415a0;
                *(uint64_t*)(v1 - 0x10) = v348;
                v349 = fmt_Sprintf(0xd3566c, 0x5c, v338, 9, 9, &rbx=v350) /* arguments inferred */;
                v351 = g_1980328;
                v352 = g_1980320;
                uint64_t v353 = g_1980330;
                uint64_t v354 = v351 + 1;
                if (v353 < v354) {
                    *(uint64_t*)v294 = v350;
                    *(uint64_t*)(v1 - 0x7e8) = v349;
                    uint64_t v355;
                    v352 = runtime_growslice(0xc42c20, v352, v351, v353, v354, &rbx=v351, &rcx=v355) /* arguments inferred */;
                    g_1980330 = v355;
                    if (g_19d7cc0 != 0) {
                        runtime_gcWriteBarrier(v352) /* arguments inferred */;
                    } else {
                        g_1980320 = v352;
                    }
                    v349 = *(uint64_t*)(v1 - 0x7e8);
                    v350 = *(uint64_t*)v294;
                }
                g_1980328 = v351 + 1;
                uint64_t v356 = v352 + (v351 << 4);
                *(uint64_t*)(v356 + 8) = v350;
                if (g_19d7cc0 != 0) {
                    runtime_gcWriteBarrier(v349) /* arguments inferred */;
                } else {
                    *(uint64_t*)v356 = v349;
                }
                struct s_a6d920_12 *v357 = (struct s_a6d920_12 *)(*(uint64_t*)v204 + *(uint64_t*)v206);
                v357->field_38 = *(uint64_t*)v336;
                v357->field_48 = *(uint64_t*)v337;
            }
            v29 = *(uint64_t*)v203;
            v200 = v29 + 1;
            v199 = *(uint64_t*)v10;
        }
    }
    flags_t v358 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm3=0, src=(uint64_t)g_19d7498);
    if (__x86_cond_ae(v358)) {
        v359 = g_1980328;
        uint64_t v360 = v359 + 1;
        v361 = g_1980320;
        if (g_1980330 < v360) {
            uint64_t v362;
            v361 = runtime_growslice(0xc42c20, v361, v359, g_1980330, v360, v29, &rbx=v359, &rcx=v362) /* arguments inferred */;
            g_1980330 = v362;
            if (g_19d7cc0 != 0) {
                runtime_gcWriteBarrier(v361) /* arguments inferred */;
            } else {
                g_1980320 = v361;
            }
        }
        g_1980328 = v359 + 1;
        uint64_t v363 = v359 << 4;
        uint64_t *v364 = (uint64_t *)(v361 + v363);
        v364[1] = 0x5f;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrier(0xd37a5a, v361, v363, v364) /* arguments inferred */;
        } else {
            *v364 = 0xd37a5a;
        }
        return 0xd37a5a;
    }
    uint64_t v365 = v1 - 0x8e0;
    *(uint64_t*)v365 = g_19d7498;
    uint64_t v366 = g_1980348;
    *(uint64_t*)v10 = v366;
    uint64_t v367 = 0;
    while ((int64_t)v367 < (int64_t)v366) {
        v368 = g_1980340;
        v369 = g_1980348;
        if (v367 >= v369) {
            runtime_panicIndex(v367) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v370 = v1 - 0x850;
        *(uint64_t*)v370 = v369;
        uint64_t v371 = v1 - 0x7f0;
        *(uint64_t*)v371 = v368;
        uint64_t v372 = v1 - 0x8d8;
        *(uint64_t*)v372 = v367;
        v373 = v367 * 0x78;
        *(uint64_t*)(v1 - 0x858) = v373;
        v374 = *(uint64_t*)(v373 + v368 + 0x30);
        uint64_t v375 = v1 - 0x950;
        *(uint64_t*)v375 = v374;
        v376 = 0;
        v377 = 0;
        v378 = 0;
        v379 = 0;
        while (true) {
            v380 = v1 - 0x920;
            *(uint64_t*)v380 = v376;
            v381 = v1 - 0x928;
            *(uint64_t*)v381 = v378;
            v382 = v1 - 0x828;
            *(uint64_t*)v382 = v379;
            if ((int64_t)v377 >= (int64_t)v369) break;
            uint64_t v383 = v368 + v377 * 0x78;
            if (*(uint64_t*)(v383 + 0x10) == v374) {
                uint64_t v384 = v1 - 0x8c8;
                *(uint64_t*)v384 = v377;
                uint64_t v385 = v1 - 0x188;
                *(uint64_t*)v385 = *(uint64_t*)v383;
                uint64_t v386 = v1 - 0x180;
                uint64_t v387 = v1 - 0xa18;
                *(uint64_t*)v387 = v8;
                sub_46597e(v367, v377, v369, v386, v383 + 8, v368, v373, v374, v379) /* arguments inferred */;
                v8 = *(uint64_t*)v387;
                if (*(uint8_t*)(v1 - 0x118) != 0) {
                    v388 = unknown_r13_a6e66a;
                    v389 = unknown_r15_a6e66a;
                } else {
                    uint64_t v390 = v1 - 0x7b0;
                    *(uint128_t*)v390 = unknown_xmm15_a6e66a;
                    uint64_t v391 = v1 - 0x7a8;
                    *(uint128_t*)v391 = unknown_xmm15_a6e66a;
                    uint64_t v392 = v1 - 0x798;
                    *(uint128_t*)v392 = unknown_xmm15_a6e66a;
                    *(uint64_t*)v390 = *(uint64_t*)(v1 - 0x170);
                    *(uint64_t*)v391 = *(uint64_t*)(v1 - 0x168);
                    *(uint64_t*)(v1 - 0x7a0) = *(uint64_t*)(v1 - 0x160);
                    uint64_t v394;
                    uint64_t v395;
                    uint64_t v396;
                    uint64_t v397;
                    uint64_t v398;
                    uint64_t v393 = runtime_concatstring2(0, 0xcd4f66, 8, *(uint64_t*)v385, *(uint64_t*)v386, v368, v373, v374, v379, &rbx=v394, &r8=v395, &r9=v396, &r10=v397, &r11=v398) /* arguments inferred */;
                    *(uint64_t*)v392 = v393;
                    *(uint64_t*)(v1 - 0x790) = v394;
                    v399 = *(uint64_t*)v381;
                    v389 = v399 + 1;
                    v388 = *(uint64_t*)v380;
                    if (v388 < v389) {
                        uint64_t v400;
                        v379 = runtime_growslice(0xc98ee0, *(uint64_t*)v382, v399, v388, v389, /*?*/ v395, /*?*/ v396, /*?*/ v397, /*?*/ v398, &rbx=v400, &rcx=v388) /* arguments inferred */;
                        v389 = v400 + 1;
                        v399 = *(uint64_t*)v381;
                    } else {
                        v379 = *(uint64_t*)v382;
                    }
                    uint64_t v401 = v379 + (v399 + v399 * 4) * 8;
                    if (g_19d7cc0 != 0) {
                        uint64_t v402 = v1 - 0x7f8;
                        *(uint64_t*)v402 = v379;
                        uint64_t v403 = v1 - 0x860;
                        *(uint64_t*)v403 = v389;
                        uint64_t v404 = v1 - 0x868;
                        *(uint64_t*)v404 = v388;
                        runtime_typedmemmove(0xc98ee0, v401, v390) /* arguments inferred */;
                        v379 = *(uint64_t*)v402;
                        v389 = *(uint64_t*)v403;
                        v388 = *(uint64_t*)v404;
                    } else {
                        *(uint64_t*)v401 = *(uint64_t*)v390;
                        *(uint128_t*)(v401 + 8) = *(uint128_t*)v391;
                        *(uint128_t*)(v401 + 0x18) = *(uint128_t*)v392;
                    }
                    v368 = *(uint64_t*)v371;
                    v373 = *(uint64_t*)(v1 - 0x858);
                    v374 = *(uint64_t*)v375;
                }
                v405 = *(uint64_t*)(v1 - 0x128);
                v406 = v389 + v405;
                *(uint64_t*)v381 = v406;
                v407 = *(uint64_t*)(v1 - 0x130);
                if (v388 < v406) {
                    uint64_t v408 = v1 - 0x870;
                    *(uint64_t*)v408 = v405;
                    uint64_t v409 = v1 - 0x800;
                    *(uint64_t*)v409 = v407;
                    *(uint64_t*)(v1 - 0x878) = v389;
                    v379 = runtime_growslice(0xc98ee0, v379, &rcx=v388) /* arguments inferred */;
                    v405 = *(uint64_t*)v408;
                    v407 = *(uint64_t*)v409;
                    v368 = *(uint64_t*)v371;
                    v373 = *(uint64_t*)(v1 - 0x858);
                    v374 = *(uint64_t*)v375;
                    v406 = *(uint64_t*)v381;
                    v389 = *(uint64_t*)(v1 - 0x878);
                }
                if (v389 > v406) {
                    runtime_panicSliceB(/* unknown arguments */);
                    __no_fallthrough(); /* inferred after call */
                }
                *(uint64_t*)v380 = v388;
                *(uint64_t*)v382 = v379;
                runtime_typedslicecopy(0xc98ee0, v379 + (((v389 + v389 * 4) << 3) & (uint64_t)((int64_t)(v389 - v388) >> 63)), v405, v407, v405, v368, v373, v374, v379) /* arguments inferred */;
                v367 = *(uint64_t*)v372;
                v369 = *(uint64_t*)v370;
                v366 = *(uint64_t*)v10;
                v377 = *(uint64_t*)v384;
                v368 = *(uint64_t*)v371;
                v373 = *(uint64_t*)(v1 - 0x858);
                v374 = *(uint64_t*)v375;
                v376 = *(uint64_t*)v380;
                v378 = *(uint64_t*)v381;
                v379 = *(uint64_t*)v382;
            }
            v377 = v377 + 1;
        }
        if (v378 != 0) {
            uint64_t v410 = tx2_internal_server_minTrigDist(v379, v378, v376, v376, v378, v368, v373, v374, v379) /* arguments inferred */;
            uint128_t v411 = __result_xmm0();
            flags_t v412 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm0=v411, src=(uint64_t)*(uint64_t*)v365);
            if (__x86_cond_b(v412)) {
                uint64_t v413 = v1 - 0x958;
                *(uint64_t*)v413 = *(uint64_t*)(*(uint64_t*)(v1 - 0x858) + *(uint64_t*)v371 + 0x30);
                uint64_t v414 = v1 - 0x688;
                *(uint128_t*)v414 = unknown_xmm15_a6e009;
                uint64_t v415 = v1 - 0x680;
                *(uint128_t*)v415 = unknown_xmm15_a6e009;
                uint64_t v416 = v1 - 0x670;
                *(uint128_t*)v416 = unknown_xmm15_a6e009;
                uint64_t v417 = v1 - 0x660;
                *(uint128_t*)v417 = unknown_xmm15_a6e009;
                uint64_t v418 = v1 - 0x650;
                *(uint128_t*)v418 = unknown_xmm15_a6e009;
                uint64_t v419 = v1 - 0x1e8;
                uint64_t v420 = v1 - 0xa18;
                uint64_t v421 = g_197e348;
                *(uint64_t*)v420 = v8;
                sub_46562b(v410, v421) /* arguments inferred */;
                v8 = *(uint64_t*)v420;
                runtime_mapiterinit(0xc590c0) /* arguments inferred */;
                v422 = *(uint64_t*)v413;
                while (true) {
                    v423 = *(uint64_t*)v419;
                    v424 = v423 == 0;
                    if (v424) {
                        *(uint128_t*)v414 = unknown_xmm15_a6e0c2;
                        *(uint128_t*)v415 = unknown_xmm15_a6e0c2;
                        *(uint128_t*)v416 = unknown_xmm15_a6e0c2;
                        *(uint128_t*)v417 = unknown_xmm15_a6e0c2;
                        *(uint128_t*)v418 = unknown_xmm15_a6e0c2;
                        break;
                    }
                    uint64_t *v425 = *(uint64_t **)(v1 - 0x1e0);
                    uint64_t v426 = v1 - 0x400;
                    *(uint64_t*)v426 = *v425;
                    uint64_t v427 = v1 - 0x3f8;
                    *(uint128_t*)v427 = *(uint128_t*)(v425 + 1 /* 8 bytes */);
                    uint64_t v428 = v1 - 0x3e8;
                    *(uint128_t*)v428 = *(uint128_t*)(v425 + 3 /* 0x18 bytes */);
                    uint64_t v429 = v1 - 0x3d8;
                    *(uint128_t*)v429 = *(uint128_t*)(v425 + 5 /* 0x28 bytes */);
                    uint64_t v430 = v1 - 0x3c8;
                    *(uint128_t*)v430 = *(uint128_t*)(v425 + 7 /* 0x38 bytes */);
                    if (*(uint64_t*)v430 == v422) {
                        *(uint64_t*)v414 = *(uint64_t*)v426;
                        *(uint128_t*)v415 = *(uint128_t*)v427;
                        *(uint128_t*)v416 = *(uint128_t*)v428;
                        *(uint128_t*)v417 = *(uint128_t*)v429;
                        *(uint128_t*)v418 = *(uint128_t*)v430;
                        break;
                    }
                    runtime_mapiternext(v419) /* arguments inferred */;
                    v422 = *(uint64_t*)v413;
                }
                uint64_t v431 = v1 - 0x520;
                *(uint64_t*)v431 = *(uint64_t*)v414;
                uint64_t v432 = v1 - 0x518;
                *(uint128_t*)v432 = *(uint128_t*)v415;
                *(uint128_t*)(v1 - 0x508) = *(uint128_t*)v416;
                *(uint128_t*)(v1 - 0x4f8) = *(uint128_t*)v417;
                *(uint128_t*)(v1 - 0x4e8) = *(uint128_t*)v418;
                if (v424 || *(uint64_t*)v432 == 0) {
                    v433 = 0;
                    v434 = 0;
                    v435 = 0;
                    v436 = 0;
                    v437 = 0;
                } else {
                    struct s_a6d920_13 *v438 = (struct s_a6d920_13 *)runtime_mapaccess2_faststr(0xc5b520, g_197e430, *(uint64_t*)v431, *(uint64_t*)v432, v423, &rbx=v433) /* arguments inferred */;
                    v435 = (uint128_t)v438->field_0;
                    v436 = (uint128_t)v438->field_8;
                    v434 = (uint128_t)v438->field_10;
                    v437 = (uint128_t)v438->field_18;
                }
                if (v433 == 0) {
                    uint64_t v440;
                    uint64_t v439 = tx2_internal_server_minTrigDist(*(uint64_t*)v382, *(uint64_t*)v381, *(uint64_t*)v380, &rbx=v440) /* arguments inferred */;
                    uint128_t v441 = __result_xmm0();
                    uint64_t v442 = v1 - 0x898;
                    *(uint64_t*)v442 = v441;
                    uint64_t v443 = v1 - 0x830;
                    *(uint64_t*)v443 = v439;
                    uint64_t v444 = v1 - 0x970;
                    *(uint64_t*)v444 = v440;
                    uint64_t v445 = v1 - 0x6c8;
                    *(uint128_t*)v445 = unknown_xmm15_a6e403;
                    uint64_t v446 = v1 - 0x6b8;
                    *(uint128_t*)v446 = unknown_xmm15_a6e403;
                    uint64_t v447 = v1 - 0x6a8;
                    *(uint128_t*)v447 = unknown_xmm15_a6e403;
                    uint64_t v448 = v1 - 0x698;
                    *(uint128_t*)v448 = unknown_xmm15_a6e403;
                    struct s_a6d920_19 *v449 = (struct s_a6d920_19 *)(*(uint64_t*)(v1 - 0x858) + *(uint64_t*)v371);
                    uint64_t v450 = runtime_convTstring(v449->field_0, v449->field_8) /* arguments inferred */;
                    *(uint64_t*)v445 = 0xc42c20;
                    *(uint64_t*)(v1 - 0x6c0) = v450;
                    uint64_t v451 = runtime_convTstring(*(uint64_t*)v443, *(uint64_t*)v444) /* arguments inferred */;
                    *(uint64_t*)v446 = 0xc42c20;
                    *(uint64_t*)(v1 - 0x6b0) = v451;
                    uint64_t v452 = runtime_convT64(*(uint64_t*)v442) /* arguments inferred */;
                    *(uint64_t*)v447 = 0xc415a0;
                    *(uint64_t*)(v1 - 0x6a0) = v452;
                    uint64_t v453 = runtime_convT64(*(uint64_t*)v365) /* arguments inferred */;
                    *(uint64_t*)v448 = 0xc415a0;
                    *(uint64_t*)(v1 - 0x690) = v453;
                    v454 = fmt_Sprintf(0xd487f4, 0x7b, v445, 4, 4, &rbx=v455) /* arguments inferred */;
                    v456 = g_1980328;
                    v457 = g_1980320;
                    uint64_t v458 = g_1980330;
                    uint64_t v459 = v456 + 1;
                    if (v458 < v459) {
                        *(uint64_t*)v370 = v455;
                        *(uint64_t*)(v1 - 0x7e8) = v454;
                        uint64_t v460;
                        v457 = runtime_growslice(0xc42c20, v457, v456, v458, v459, &rbx=v456, &rcx=v460) /* arguments inferred */;
                        g_1980330 = v460;
                        if (g_19d7cc0 != 0) {
                            runtime_gcWriteBarrier(v457) /* arguments inferred */;
                        } else {
                            g_1980320 = v457;
                        }
                        v454 = *(uint64_t*)(v1 - 0x7e8);
                        v455 = *(uint64_t*)v370;
                    }
                    g_1980328 = v456 + 1;
                    uint64_t v461 = v457 + (v456 << 4);
                    *(uint64_t*)(v461 + 8) = v455;
                    if (g_19d7cc0 != 0) {
                        runtime_gcWriteBarrier(v454) /* arguments inferred */;
                    } else {
                        *(uint64_t*)v461 = v454;
                    }
                    v367 = *(uint64_t*)v372;
                    v366 = *(uint64_t*)v10;
                } else {
                    uint128_t v462 = __x86_float_bits64_add__xmm0(mxcsr=v5, xmm0=v435, src=(uint64_t)v436);
                    uint128_t v463 = (uint128_t)g_100f060;
                    uint128_t v464 = __x86_float_bits64_multiply__xmm0(mxcsr=v5, xmm0=v462, src=(uint64_t)v463);
                    uint128_t v465 = __x86_float_bits64_add__xmm3(mxcsr=v5, xmm3=v437, src=(uint64_t)v434);
                    uint128_t v466 = __x86_float_bits64_multiply__xmm3(mxcsr=v5, xmm3=v465, src=(uint64_t)v463);
                    uint64_t v467 = *(uint64_t*)(v1 - 0x858);
                    uint128_t v468 = __x86_float_bits64_subtract__xmm0(mxcsr=v5, xmm0=v464, src=*(uint64_t*)(*(uint64_t*)v371 + v467 + 0x38));
                    uint64_t v469 = v1 - 0x8a8;
                    *(uint64_t*)v469 = v468;
                    uint128_t v470 = __x86_float_bits64_subtract__xmm3(mxcsr=v5, xmm3=v466, src=*(uint64_t*)(*(uint64_t*)v371 + v467 + 0x48));
                    uint64_t v471 = v1 - 0x8b0;
                    *(uint64_t*)v471 = v470;
                    *(uint64_t*)v7 = v468;
                    *(uint64_t*)(v1 - 0xa00) = v470;
                    math_archHypot(v467) /* arguments inferred */;
                    uint128_t v472 = (uint128_t)*(uint64_t*)(v1 - 0x9f8);
                    flags_t v473 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm1=(uint128_t)g_100ef10, src=(uint64_t)v472);
                    if (__x86_cond_a(v473)) {
                        uint64_t v474 = v1 - 0x7e0;
                        *(uint128_t*)v474 = 0;
                        struct s_a6d920_18 *v475 = (struct s_a6d920_18 *)(*(uint64_t*)(v1 - 0x858) + *(uint64_t*)v371);
                        uint64_t v476 = runtime_convTstring(v475->field_0, v475->field_8, *(uint64_t*)v371) /* arguments inferred */;
                        *(uint64_t*)v474 = 0xc42c20;
                        *(uint64_t*)(v1 - 0x7d8) = v476;
                        v477 = fmt_Sprintf(0xd248d3, 0x4a, v474, 1, 1, &rbx=v478) /* arguments inferred */;
                        v479 = g_1980328;
                        v480 = g_1980320;
                        uint64_t v481 = g_1980330;
                        uint64_t v482 = v479 + 1;
                        if (v481 < v482) {
                            *(uint64_t*)v370 = v478;
                            *(uint64_t*)(v1 - 0x7e8) = v477;
                            uint64_t v483;
                            v480 = runtime_growslice(0xc42c20, v480, v479, v481, v482, &rbx=v479, &rcx=v483) /* arguments inferred */;
                            g_1980330 = v483;
                            if (g_19d7cc0 != 0) {
                                runtime_gcWriteBarrier(v480) /* arguments inferred */;
                            } else {
                                g_1980320 = v480;
                            }
                            v477 = *(uint64_t*)(v1 - 0x7e8);
                            v478 = *(uint64_t*)v370;
                        }
                        g_1980328 = v479 + 1;
                        uint64_t v484 = v480 + (v479 << 4);
                        *(uint64_t*)(v484 + 8) = v478;
                        if (g_19d7cc0 != 0) {
                            runtime_gcWriteBarrier(v477) /* arguments inferred */;
                        } else {
                            *(uint64_t*)v484 = v477;
                        }
                        v367 = *(uint64_t*)v372;
                        v366 = *(uint64_t*)v10;
                    } else {
                        v485 = __x86_float_bits64_divide__xmm2(mxcsr=v5, xmm2=(uint128_t)*(uint64_t*)v469, src=(uint64_t)v472);
                        uint64_t v486 = v1 - 0x960;
                        *(uint64_t*)v486 = v485;
                        v487 = __x86_float_bits64_divide__xmm3(mxcsr=v5, xmm3=(uint128_t)*(uint64_t*)v471, src=(uint64_t)v472);
                        uint64_t v488 = v1 - 0x968;
                        *(uint64_t*)v488 = v487;
                        v489 = 0;
                        while (true) {
                            flags_t v490 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm4=(uint128_t)g_100f4e8, src=(uint64_t)v489);
                            if (__x86_cond_be(v490)) break;
                            uint64_t v491 = v1 - 0x8e8;
                            *(uint64_t*)v491 = v489;
                            struct s_a6d920_14 *v492 = (struct s_a6d920_14 *)(*(uint64_t*)v371 + *(uint64_t*)(v1 - 0x858));
                            uint128_t v493 = __x86_float_bits64_add__xmm0(mxcsr=v5, xmm0=(uint128_t)v492->field_38, src=(uint64_t)v485);
                            v492->field_38 = v493;
                            uint128_t v494 = __x86_float_bits64_add__xmm1(mxcsr=v5, xmm1=(uint128_t)v492->field_48, src=(uint64_t)v487);
                            v492->field_48 = v494;
                            uint8_t v495 = tx2_internal_server_clampToBounds(v492->field_30) /* arguments inferred */;
                            uint128_t v496 = __result_xmm0();
                            uint128_t v497 = __result_xmm1();
                            if (v495 != 0) {
                                struct s_a6d920_15 *v498 = (struct s_a6d920_15 *)(*(uint64_t*)v371 + *(uint64_t*)(v1 - 0x858));
                                v498->field_38 = v496;
                                v498->field_48 = v497;
                            }
                            tx2_internal_server_minTrigDist(*(uint64_t*)v382, *(uint64_t*)v381, *(uint64_t*)v380) /* arguments inferred */;
                            uint128_t v499 = __result_xmm0();
                            v489 = __x86_float_bits64_add__xmm3(mxcsr=v5, xmm3=(uint128_t)*(uint64_t*)v491, src=(uint64_t)g_100f128);
                            flags_t v500 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm0=v499, src=(uint64_t)*(uint64_t*)v365);
                            if (!__x86_cond_b(v500)) break;
                            v485 = (uint128_t)*(uint64_t*)v486;
                            v487 = (uint128_t)*(uint64_t*)v488;
                        }
                        uint64_t v501 = v1 - 0x880;
                        *(uint64_t*)v501 = v489;
                        uint64_t v503;
                        uint64_t v502 = tx2_internal_server_minTrigDist(*(uint64_t*)v382, *(uint64_t*)v381, *(uint64_t*)v380, &rbx=v503) /* arguments inferred */;
                        uint128_t v504 = __result_xmm0();
                        uint64_t v505 = v1 - 0x8a0;
                        *(uint64_t*)v505 = v504;
                        uint64_t v506 = v1 - 0x838;
                        *(uint64_t*)v506 = v502;
                        uint64_t v507 = v1 - 0x978;
                        *(uint64_t*)v507 = v503;
                        uint64_t v508 = v1 - 0x298;
                        *(uint64_t*)v420 = v8;
                        sub_465630(v502) /* arguments inferred */;
                        v8 = *(uint64_t*)v420;
                        struct s_a6d920_16 *v509 = (struct s_a6d920_16 *)(*(uint64_t*)(v1 - 0x858) + *(uint64_t*)v371);
                        uint64_t v510 = runtime_convTstring(v509->field_0, v509->field_8) /* arguments inferred */;
                        *(uint64_t*)v508 = 0xc42c20;
                        *(uint64_t*)(v1 - 0x290) = v510;
                        uint64_t v511 = runtime_convT64(*(uint64_t*)v501) /* arguments inferred */;
                        *(uint64_t*)(v1 - 0x288) = 0xc415a0;
                        *(uint64_t*)(v1 - 0x280) = v511;
                        uint64_t v512 = runtime_convTstring(*(uint64_t*)v506, *(uint64_t*)v507) /* arguments inferred */;
                        *(uint64_t*)(v1 - 0x278) = 0xc42c20;
                        *(uint64_t*)(v1 - 0x270) = v512;
                        uint64_t v513 = v1 - 0x888;
                        *(uint64_t*)v513 = *(uint64_t*)v505;
                        uint64_t v514 = runtime_convT64(*(uint64_t*)v505) /* arguments inferred */;
                        *(uint64_t*)(v1 - 0x268) = 0xc415a0;
                        *(uint64_t*)(v1 - 0x260) = v514;
                        uint64_t v515 = v1 - 0x890;
                        *(uint64_t*)v515 = *(uint64_t*)v365;
                        uint64_t v516 = runtime_convT64(*(uint64_t*)v365) /* arguments inferred */;
                        *(uint64_t*)(v1 - 0x258) = 0xc415a0;
                        *(uint64_t*)(v1 - 0x250) = v516;
                        v517 = fmt_Sprintf(0xd33e24, 0x5a, v508, 5, 5, &rbx=v518) /* arguments inferred */;
                        v519 = g_1980328;
                        v520 = g_1980320;
                        uint64_t v521 = g_1980330;
                        uint64_t v522 = v519 + 1;
                        if (v521 < v522) {
                            *(uint64_t*)v370 = v518;
                            *(uint64_t*)(v1 - 0x7e8) = v517;
                            uint64_t v523;
                            v520 = runtime_growslice(0xc42c20, v520, v519, v521, v522, &rbx=v519, &rcx=v523) /* arguments inferred */;
                            g_1980330 = v523;
                            if (g_19d7cc0 != 0) {
                                runtime_gcWriteBarrier(v520) /* arguments inferred */;
                            } else {
                                g_1980320 = v520;
                            }
                            v517 = *(uint64_t*)(v1 - 0x7e8);
                            v518 = *(uint64_t*)v370;
                        }
                        g_1980328 = v519 + 1;
                        uint64_t v524 = v520 + (v519 << 4);
                        *(uint64_t*)(v524 + 8) = v518;
                        if (g_19d7cc0 != 0) {
                            runtime_gcWriteBarrier(v517) /* arguments inferred */;
                        } else {
                            *(uint64_t*)v524 = v517;
                        }
                        flags_t v525 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm2=(uint128_t)*(uint64_t*)v365, src=(uint64_t)*(uint64_t*)v505);
                        if (!__x86_cond_be(v525)) {
                            uint64_t v526 = v1 - 0x738;
                            *(uint128_t*)v526 = unknown_xmm15_a6ecaa;
                            uint64_t v527 = v1 - 0x728;
                            *(uint128_t*)v527 = unknown_xmm15_a6ecaa;
                            uint64_t v528 = v1 - 0x718;
                            *(uint128_t*)v528 = unknown_xmm15_a6ecaa;
                            struct s_a6d920_17 *v529 = (struct s_a6d920_17 *)(*(uint64_t*)(v1 - 0x858) + *(uint64_t*)v371);
                            uint64_t v530 = runtime_convTstring(v529->field_0, v529->field_8, *(uint64_t*)v371, v524) /* arguments inferred */;
                            *(uint64_t*)v526 = 0xc42c20;
                            *(uint64_t*)(v1 - 0x730) = v530;
                            uint64_t v531 = runtime_convT64(*(uint64_t*)v513) /* arguments inferred */;
                            *(uint64_t*)v527 = 0xc415a0;
                            *(uint64_t*)(v1 - 0x720) = v531;
                            uint64_t v532 = runtime_convT64(*(uint64_t*)v515) /* arguments inferred */;
                            *(uint64_t*)v528 = 0xc415a0;
                            *(uint64_t*)(v1 - 0x710) = v532;
                            v533 = fmt_Sprintf(0xd32d4b, 0x59, v526, 3, 3, &rbx=v534) /* arguments inferred */;
                            v535 = g_1980328;
                            v536 = g_1980320;
                            uint64_t v537 = g_1980330;
                            uint64_t v538 = v535 + 1;
                            if (v537 < v538) {
                                *(uint64_t*)(v1 - 0x7e8) = v533;
                                *(uint64_t*)v370 = v534;
                                uint64_t v539;
                                v536 = runtime_growslice(0xc42c20, v536, v535, v537, v538, &rbx=v535, &rcx=v539) /* arguments inferred */;
                                g_1980330 = v539;
                                if (g_19d7cc0 != 0) {
                                    runtime_gcWriteBarrier(v536) /* arguments inferred */;
                                } else {
                                    g_1980320 = v536;
                                }
                                v533 = *(uint64_t*)(v1 - 0x7e8);
                                v534 = *(uint64_t*)v370;
                            }
                            g_1980328 = v535 + 1;
                            uint64_t v540 = v536 + (v535 << 4);
                            *(uint64_t*)(v540 + 8) = v534;
                            if (g_19d7cc0 != 0) {
                                runtime_gcWriteBarrier(v533) /* arguments inferred */;
                            } else {
                                *(uint64_t*)v540 = v533;
                            }
                        }
                        v367 = *(uint64_t*)v372;
                        v366 = *(uint64_t*)v10;
                    }
                }
            } else {
                v367 = *(uint64_t*)v372;
                v366 = *(uint64_t*)v10;
            }
        }
        v367 = v367 + 1;
    }
    return v367;
}
