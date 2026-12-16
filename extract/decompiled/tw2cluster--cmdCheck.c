struct s_524820_1 {
    uint8_t pad_0[0x18];
    uint64_t field_18;
    uint64_t field_20;
};
struct s_524820_2 {
    uint8_t pad_0[0x18];
    uint64_t field_18;
    uint64_t field_20;
};
struct s_524820_3 {
    uint8_t pad_0[0x18];
    uint64_t field_18;
    uint64_t field_20;
};
struct s_524820_4 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
struct s_524820_5 {
    uint8_t pad_0[0x40];
    uint64_t field_40;
    uint64_t field_48;
};
struct s_524820_6 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
};
struct s_524820_7 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
    uint8_t pad_18[0x28];
    uint64_t field_40;
    uint64_t field_48;
};
struct s_524820_8 {
    uint8_t pad_0[0xb0];
    uint64_t field_b0;
    uint64_t field_b8;
};
// assumes: go_internal_amd64 at 86 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main_cmdCheck(uint64_t rax) {
    extern uint32_t g_6c06f0;
    extern uint64_t g_66b1a0, g_59c758;
    uint8_t v30, v208, v221;
    uint32_t v122, v161;
    uint64_t v34, v35, v51, v52, v53, v54, v81, v82, v89, v90, v105, v106, v107, v118, v120, v121, v127, v131, v147, v155, v159, v179, v180, v183, v184, v185, v196, v197, v211, v212, v213, v214, v215, v219, v222, v227, v228;
    struct s_524820_4 *v88;
    uint128_t *v220;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint128_t v5 = xmm15;
    uint64_t v6 = mxcsr;
    while (v1 - 0xda8 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_5261a8 + 8);
        v1 = unknown_rsp_5261a8;
        v2 = unknown_r14_5261a8;
        v3 = unknown_rbp_5261a8;
        v5 = unknown_xmm15_5261a8;
        v6 = unknown_mxcsr_5261a8;
    }
    uint64_t v7 = v1 - 8;
    *(uint64_t*)v7 = v3;
    uint64_t v8 = v1 - 0x10;
    *(uint64_t*)v8 = 0;
    uint64_t v9 = v1 + 8;
    *(uint64_t*)v9 = v4;
    uint64_t v10 = v1 - 0xd15;
    *(uint8_t*)v10 = 0;
    uint64_t v11 = v1 - 0xb48;
    *(uint128_t*)v11 = v5;
    uint64_t v12 = v1 - 0xb38;
    *(uint128_t*)v12 = v5;
    uint64_t v13 = *(uint64_t*)(v4 + 8);
    uint64_t v14 = runtime_convTstring(v13, *(uint64_t*)(v4 + 0x10), v13) /* arguments inferred */;
    *(uint64_t*)v11 = (uint64_t)&g_53b540;
    *(uint64_t*)(v1 - 0xb40) = v14;
    struct s_524820_1 *v15 = (struct s_524820_1 *)*(uint64_t*)v9;
    uint64_t v16 = runtime_convTstring(v15->field_18, v15->field_20, (uint64_t)&g_53b540) /* arguments inferred */;
    *(uint64_t*)v12 = (uint64_t)&g_53b540;
    *(uint64_t*)(v1 - 0xb30) = v16;
    fmt_Fprintf(&g_59d468, g_66b1a0, &g_56c9c9, 0x25, v11, 2, 2) /* arguments inferred */;
    struct s_524820_2 *v17 = (struct s_524820_2 *)*(uint64_t*)v9;
    uint64_t v20;
    uint64_t v19;
    uint64_t v18 = main_clusterDialQuiet(v17->field_18, v17->field_20, v17, &rbx=v20, &rcx=v19) /* arguments inferred */;
    uint64_t v21 = v1 - 0xc48;
    *(uint64_t*)v21 = v18;
    bool v22 = v20 == 0;
    if (v22) {
        uint64_t v23 = v1 - 0xbc8;
        *(uint128_t*)v23 = unknown_xmm15_52490d;
        *(uint64_t*)v23 = (uint64_t)main_cmdCheck_func1 /* 0x5261c0 */;
        *(uint64_t*)(v1 - 0xbc0) = v18;
        *(uint64_t*)v8 = v23;
        *(uint8_t*)v10 = 1;
        time_Sleep(0xee6b280) /* arguments inferred */;
        uint64_t v25;
        uint64_t v24 = tx2_internal_cluster___Node__Services(*(uint64_t*)v21, &rbx=v25) /* arguments inferred */;
        uint64_t v26 = v1 - 0xc80;
        *(uint64_t*)v26 = v24;
        uint64_t v27 = v1 - 0xcf0;
        *(uint64_t*)v27 = v25;
        if ((uint32_t)tx2_internal_cluster___Node__ID(*(uint64_t*)v21) /* arguments inferred */ != 0) {
            struct s_524820_3 *v28 = (struct s_524820_3 *)*(uint64_t*)v9;
            uint64_t v29 = tx2_internal_remotedb_Dialable(v28->field_18, v28->field_20, v28) /* arguments inferred */;
            v30 = main_probeTCP(v29) /* arguments inferred */;
        } else {
            v30 = 0;
        }
        uint64_t v31 = v1 - 0xd19;
        *(uint8_t*)v31 = v30;
        uint64_t v32 = v1 - 0xbd8;
        *(uint128_t*)v32 = unknown_xmm15_5249e2;
        uint64_t v33 = runtime_convT64(*(uint64_t*)v27) /* arguments inferred */;
        *(uint64_t*)v32 = (uint64_t)&g_53ae00;
        *(uint64_t*)(v1 - 0xbd0) = v33;
        fmt_Fprintf(&g_59d468, g_66b1a0, &g_56ea5b, 0x31, v32, 1, 1) /* arguments inferred */;
        if (*(uint64_t*)v27 != 0) {
            v34 = *(uint64_t*)v26;
            v35 = 0;
            while (true) {
                uint64_t v36 = v1 - 0xca0;
                *(uint64_t*)v36 = v35;
                uint64_t v37 = v1 - 0xc38;
                *(uint64_t*)v37 = v34;
                uint64_t v38 = v1 - 0xe38;
                *(uint64_t*)v38 = v7;
                sub_462b7a(v34) /* arguments inferred */;
                v7 = *(uint64_t*)v38;
                uint64_t v39 = v1 - 0x9d8;
                *(uint128_t*)v39 = unknown_xmm15_525f8a;
                uint64_t v40 = v1 - 0x9c8;
                *(uint128_t*)v40 = unknown_xmm15_525f8a;
                uint64_t v41 = v1 - 0x9b8;
                *(uint128_t*)v41 = unknown_xmm15_525f8a;
                uint64_t v42 = *(uint64_t*)(v1 - 0x800);
                uint64_t v43 = runtime_convTstring(v42, *(uint64_t*)(v1 - 0x7f8), v42) /* arguments inferred */;
                *(uint64_t*)v39 = (uint64_t)&g_53b540;
                *(uint64_t*)(v1 - 0x9d0) = v43;
                *(uint64_t*)v40 = (uint64_t)&g_53fb00;
                *(uint64_t*)(v1 - 0x9c0) = (uint64_t)*(uint8_t*)(v1 - 0x804) * 8 + 0x65cbc0;
                uint64_t v44 = runtime_convTstring(*(uint64_t*)(v1 - 0x7f0), *(uint64_t*)(v1 - 0x7e8), (uint64_t)&g_53b540) /* arguments inferred */;
                *(uint64_t*)v41 = (uint64_t)&g_53b540;
                *(uint64_t*)(v1 - 0x9b0) = v44;
                fmt_Fprintf(&g_59d468, g_66b1a0, &g_566ed7, 0x14, v39, 3, 3) /* arguments inferred */;
                uint64_t v45 = v1 - 0x7d8;
                if (*(uint64_t*)v45 != 0) {
                    uint64_t v46 = v1 - 0xbe8;
                    *(uint128_t*)v46 = unknown_xmm15_526060;
                    uint64_t v47 = runtime_convTslice(*(uint64_t*)(v1 - 0x7e0), *(uint64_t*)v45, *(uint64_t*)(v1 - 0x7d0)) /* arguments inferred */;
                    *(uint64_t*)v46 = (uint64_t)&g_539d40;
                    *(uint64_t*)(v1 - 0xbe0) = v47;
                    fmt_Fprintf(&g_59d468, g_66b1a0, &g_5638d8, 7, v46, 1, 1) /* arguments inferred */;
                }
                uint64_t v48 = v1 - 0x7c0;
                if ((int64_t)*(uint64_t*)v48 > 0) {
                    uint64_t v49 = v1 - 0xbf8;
                    *(uint128_t*)v49 = unknown_xmm15_526060;
                    uint64_t v50 = runtime_convT64(*(uint64_t*)v48) /* arguments inferred */;
                    *(uint64_t*)v49 = (uint64_t)&g_53ae00;
                    *(uint64_t*)(v1 - 0xbf0) = v50;
                    fmt_Fprintf(&g_59d468, g_66b1a0, &g_5642f7, 0xa, v49, 1, 1) /* arguments inferred */;
                }
                fmt_Fprintln(&g_59d468, g_66b1a0, 0, 0, 0) /* arguments inferred */;
                v35 = *(uint64_t*)v36 + 1;
                if ((int64_t)*(uint64_t*)v27 <= (int64_t)v35) break;
                v34 = *(uint64_t*)v37 + 0x50;
            }
        }
        fmt_Fprintln(&g_59d468, g_66b1a0, 0, 0, 0) /* arguments inferred */;
        v51 = *(uint64_t*)v27;
        v52 = *(uint8_t*)v31;
        v53 = *(uint64_t*)v26;
        v54 = 1;
    } else {
        uint64_t v55 = v1 - 0xbb8;
        *(uint128_t*)v55 = unknown_xmm15_52490d;
        if (!v22) v20 = *(uint64_t*)(v20 + 8);
        *(uint64_t*)v55 = v20;
        *(uint64_t*)(v1 - 0xbb0) = v19;
        fmt_Fprintf(&g_59d468, g_66b1a0, &g_56fc16, 0x46, v55, 1, 1) /* arguments inferred */;
        v51 = 0;
        v52 = 0;
        v54 = 0;
        v53 = 0;
    }
    uint64_t v56 = v1 - 0xcf0;
    *(uint64_t*)v56 = v51;
    uint64_t v57 = v1 - 0xc78;
    *(uint64_t*)v57 = v53;
    uint8_t v58 = v52;
    uint64_t v59 = v1 - 0xd19;
    *(uint8_t*)v59 = v58;
    uint64_t v60 = v1 - 0xd16;
    *(uint8_t*)v60 = v54;
    uint64_t v61 = v1 - 0xb08;
    *(uint128_t*)v61 = unknown_xmm15_524969;
    uint64_t v62 = v1 - 0xb00;
    *(uint128_t*)v62 = unknown_xmm15_524969;
    uint64_t v63 = v1 - 0xaf0;
    *(uint128_t*)v63 = unknown_xmm15_524969;
    uint64_t v64 = v1 - 0xa90;
    *(uint128_t*)v64 = unknown_xmm15_524969;
    uint64_t v65 = v1 - 0xa88;
    *(uint128_t*)v65 = unknown_xmm15_524969;
    uint64_t v66 = v1 - 0xa78;
    *(uint128_t*)v66 = unknown_xmm15_524969;
    *(uint8_t*)v64 = v58;
    uint64_t v67 = v1 - 0xa08;
    *(uint128_t*)v67 = unknown_xmm15_524969;
    uint64_t v68 = v1 - 0x9f8;
    *(uint128_t*)v68 = unknown_xmm15_524969;
    *(uint128_t*)(v1 - 0x9e8) = unknown_xmm15_524969;
    uint64_t v69 = v1 - 0xe38;
    *(uint64_t*)v69 = v7;
    uint64_t v70 = sub_462713(v51, v54, v52, v1 - 0x350) /* arguments inferred */;
    *(uint64_t*)v68 = v1 - 0x320;
    uint64_t v71 = *(uint64_t*)v69;
    *(uint32_t*)(v1 - 0x9fc) = runtime_fastrand(v70) /* arguments inferred */;
    *(uint64_t*)v66 = v67;
    uint64_t v72 = v1 - 0xa38;
    *(uint128_t*)v72 = unknown_xmm15_524b83;
    uint64_t v73 = v1 - 0xa28;
    *(uint128_t*)v73 = unknown_xmm15_524b83;
    *(uint128_t*)(v1 - 0xa18) = unknown_xmm15_524b83;
    uint64_t v74 = v1 - 0x688;
    *(uint128_t*)v74 = unknown_xmm15_524b83;
    uint64_t v75 = v1 - 0x6b0;
    *(uint64_t*)v69 = v71;
    sub_4627e2(v67) /* arguments inferred */;
    uint64_t v76 = *(uint64_t*)v69;
    *(uint64_t*)v73 = v74;
    *(uint32_t*)(v1 - 0xa2c) = runtime_fastrand(v74) /* arguments inferred */;
    *(uint64_t*)(v1 - 0xa70) = v72;
    uint64_t v77 = v1 - 0xae0;
    *(uint64_t*)v77 = *(uint64_t*)v64;
    uint64_t v78 = v1 - 0xad8;
    *(uint128_t*)v78 = *(uint128_t*)v65;
    uint64_t v79 = v1 - 0xac8;
    *(uint128_t*)v79 = *(uint128_t*)v66;
    uint64_t v80 = *(uint8_t*)v59;
    if (*(uint8_t*)v59 == 0) {
        *(uint64_t*)v61 = *(uint64_t*)v64;
        *(uint128_t*)v62 = *(uint128_t*)v65;
        *(uint128_t*)v63 = *(uint128_t*)v66;
    } else {
        if (*(uint64_t*)v56 != 0) {
            v81 = *(uint64_t*)v57;
            v82 = 0;
            while (true) {
                uint64_t v83 = v1 - 0xca0;
                *(uint64_t*)v83 = v82;
                uint64_t v84 = v1 - 0xc28;
                *(uint64_t*)v84 = v81;
                uint64_t v85 = v1 - 0x8a8;
                *(uint64_t*)v69 = v76;
                sub_462b7a(v80, v82, v81, v85, v81) /* arguments inferred */;
                v76 = *(uint64_t*)v69;
                uint64_t v87;
                uint64_t v86 = runtime_mapassign_faststr(&g_541e80, *(uint64_t*)v79, *(uint64_t*)(v1 - 0x8a0), *(uint64_t*)(v1 - 0x898), &rdi=v87) /* arguments inferred */;
                if (g_6c06f0 != 0) {
                    runtime_typedmemmove(&g_558340, v86, v85, /*?*/ v87) /* arguments inferred */;
                } else {
                    *(uint64_t*)v69 = v76;
                    sub_462b7a(v86) /* arguments inferred */;
                    v76 = *(uint64_t*)v69;
                }
                v88 = (struct s_524820_4 *)runtime_mapassign(&g_541f40, *(uint64_t*)(v1 - 0xac0), v1 - 0x8a4) /* arguments inferred */;
                v89 = v88->field_8;
                v90 = v88->field_0;
                uint64_t v91 = v88->field_10;
                uint64_t v92 = v89 + 1;
                if (v91 < v92) {
                    uint64_t v93 = v1 - 0xc30;
                    *(uint64_t*)v93 = (uint64_t)v88;
                    uint64_t v94;
                    v90 = runtime_growslice(&g_558340, v90, v89, v91, v92, &rbx=v89, &rcx=v94) /* arguments inferred */;
                    v88 = (struct s_524820_4 *)*(uint64_t*)v93;
                    v88->field_10 = v94;
                    if (g_6c06f0 != 0) {
                        runtime_gcWriteBarrier(v90) /* arguments inferred */;
                    } else {
                        v88->field_0 = v90;
                    }
                }
                v88->field_8 = v89 + 1;
                uint64_t v95 = v90 + ((v89 + v89 * 4) << 4);
                if (g_6c06f0 != 0) {
                    v80 = runtime_typedmemmove(&g_558340, v95, v85, v95) /* arguments inferred */;
                } else {
                    *(uint64_t*)v69 = v76;
                    v80 = sub_462b7a(v88, v90) /* arguments inferred */;
                    v76 = *(uint64_t*)v69;
                }
                v82 = *(uint64_t*)v83 + 1;
                if ((int64_t)*(uint64_t*)v56 <= (int64_t)v82) break;
                v81 = *(uint64_t*)v84 + 0x50;
            }
            v80 = *(uint8_t*)v59;
        }
        *(uint64_t*)v61 = *(uint64_t*)v77;
        *(uint128_t*)v62 = *(uint128_t*)v78;
        *(uint128_t*)v63 = *(uint128_t*)v79;
    }
    uint64_t v96 = v1 - 0xab8;
    *(uint64_t*)v96 = *(uint64_t*)v61;
    uint64_t v97 = v1 - 0xab0;
    *(uint128_t*)v97 = *(uint128_t*)v62;
    *(uint128_t*)(v1 - 0xaa0) = *(uint128_t*)v63;
    struct s_524820_5 *v98 = (struct s_524820_5 *)*(uint64_t*)v9;
    uint64_t v99 = v98->field_48;
    uint64_t v100 = v1 - 0xca0;
    *(uint64_t*)v100 = v99;
    uint64_t v101 = 0;
    uint64_t v102 = 0;
    uint64_t v103 = 0;
    uint64_t v104 = 0;
    while (true) {
        v105 = v1 - 0xcf8;
        *(uint64_t*)v105 = v104;
        v106 = v1 - 0xd00;
        *(uint64_t*)v106 = v102;
        v107 = v1 - 0xc88;
        *(uint64_t*)v107 = v103;
        if ((int64_t)v101 >= (int64_t)v99) break;
        uint64_t v108 = v98->field_40;
        if (v101 >= v98->field_48) {
            runtime_panicIndex(v101) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v109 = (v101 + v101 * 2) << 6;
        if (*(uint8_t*)(v108 + v109 + 0xa8) != 0) {
            uint64_t v110 = v1 - 0xc10;
            *(uint64_t*)v110 = v108;
            uint64_t v111 = v1 - 0xcc0;
            *(uint64_t*)v111 = v101;
            uint64_t v112 = v1 - 0xca8;
            *(uint64_t*)v112 = v109;
            *(uint64_t*)v69 = v76;
            sub_462810(v80) /* arguments inferred */;
            uint64_t v113 = *(uint64_t*)v69;
            uint64_t v114 = main___registryView__lookup(v96) /* arguments inferred */;
            *(uint64_t*)v69 = v113;
            uint64_t v115 = sub_462b7a(v114) /* arguments inferred */;
            uint64_t v116 = v1 - 0x858;
            *(uint64_t*)v69 = *(uint64_t*)v69;
            uint8_t v117 = sub_462b7a(v115) /* arguments inferred */;
            v76 = *(uint64_t*)v69;
            if (v117 == 0) {
                v104 = *(uint64_t*)v105;
                v102 = *(uint64_t*)v106;
                v103 = *(uint64_t*)v107;
            } else {
                v118 = *(uint64_t*)v106;
                v102 = v118 + 1;
                struct s_524820_6 *v119 = (struct s_524820_6 *)(*(uint64_t*)v112 + *(uint64_t*)v110);
                v120 = v119->field_8;
                v121 = v119->field_10;
                v122 = *(uint32_t*)v116;
                v104 = *(uint64_t*)v105;
                if (v104 < v102) {
                    *(uint64_t*)v112 = v121;
                    uint64_t v123 = v1 - 0xc18;
                    *(uint64_t*)v123 = v120;
                    uint64_t v124 = v1 - 0xd14;
                    *(uint32_t*)v124 = *(uint32_t*)v116;
                    uint64_t v125;
                    v103 = runtime_growslice(0x54a180, *(uint64_t*)v107, v118, v104, v102, &rbx=v125, &rcx=v104) /* arguments inferred */;
                    v102 = v125 + 1;
                    v121 = *(uint64_t*)v112;
                    v122 = *(uint32_t*)v124;
                    v120 = *(uint64_t*)v123;
                    v118 = *(uint64_t*)v106;
                } else {
                    v103 = *(uint64_t*)v107;
                }
                uint64_t v126 = v103 + (v118 + v118 * 2) * 8;
                *(uint64_t*)(v126 + 8) = v121;
                *(uint32_t*)(v126 + 0x10) = v122;
                if (g_6c06f0 != 0) {
                    v103 = runtime_gcWriteBarrierDX(v103, &rcx=v104, &rsi=v102) /* arguments inferred */;
                } else {
                    *(uint64_t*)v126 = v120;
                }
            }
            v101 = *(uint64_t*)v111;
            v98 = (struct s_524820_5 *)*(uint64_t*)v9;
            v99 = *(uint64_t*)v100;
            v80 = *(uint8_t*)v59;
        }
        v101 = v101 + 1;
    }
    if (*(uint64_t*)v21 == 0 || v102 == 0) {
        v127 = 0;
    } else {
        v127 = v1 - 0xa68;
        *(uint128_t*)v127 = unknown_xmm15_524c03;
        uint64_t v128 = v1 - 0xa58;
        *(uint128_t*)v128 = unknown_xmm15_524c03;
        *(uint128_t*)(v1 - 0xa48) = unknown_xmm15_524c03;
        uint64_t v129 = v1 - 0x5b0;
        *(uint64_t*)v69 = v76;
        sub_462741(v80) /* arguments inferred */;
        v76 = *(uint64_t*)v69;
        *(uint64_t*)v128 = v129;
        *(uint32_t*)(v1 - 0xa5c) = runtime_fastrand(v129) /* arguments inferred */;
        uint64_t v130;
        v80 = main_probeAll(*(uint64_t*)v21, *(uint64_t*)v107, *(uint64_t*)v106, *(uint64_t*)v105, 0x47868c00, &rbx=v130) /* arguments inferred */;
        if (v130 != 0) {
            *(uint64_t*)v100 = v130;
            v131 = 0;
            while (true) {
                uint64_t v132 = v1 - 0xca8;
                *(uint64_t*)v132 = v131;
                uint64_t v133 = v1 - 0xc20;
                *(uint64_t*)v133 = v80;
                uint64_t v134 = v1 - 0x928;
                *(uint128_t*)v134 = *(uint128_t*)v80;
                uint64_t v135 = v1 - 0x918;
                *(uint128_t*)v135 = *(uint128_t*)(v80 + 0x10);
                uint64_t v136 = v1 - 0x908;
                *(uint128_t*)v136 = *(uint128_t*)(v80 + 0x20);
                uint64_t v137 = v1 - 0x8f8;
                *(uint128_t*)v137 = *(uint128_t*)(v80 + 0x30);
                uint64_t v138;
                v80 = runtime_mapassign_faststr(0x541ca0, v127, *(uint64_t*)v134, *(uint64_t*)(v1 - 0x920), &rdi=v138) /* arguments inferred */;
                if (g_6c06f0 != 0) {
                    v80 = runtime_typedmemmove(0x556f40, v80, v134, /*?*/ v138) /* arguments inferred */;
                } else {
                    *(uint128_t*)v80 = *(uint128_t*)v134;
                    *(uint128_t*)(v80 + 0x10) = *(uint128_t*)v135;
                    *(uint128_t*)(v80 + 0x20) = *(uint128_t*)v136;
                    *(uint128_t*)(v80 + 0x30) = *(uint128_t*)v137;
                }
                v131 = *(uint64_t*)v132 + 1;
                if ((int64_t)*(uint64_t*)v100 <= (int64_t)v131) break;
                v80 = *(uint64_t*)v133 + 0x40;
            }
        }
    }
    uint64_t v139 = v1 - 0xc70;
    *(uint64_t*)v139 = v127;
    uint64_t v140 = v1 - 0x6f8;
    uint64_t v141 = v1 - 0x708;
    *(uint64_t*)v69 = v76;
    sub_462806(v80) /* arguments inferred */;
    uint64_t v142 = *(uint64_t*)v69;
    *(uint64_t*)v140 = 0x53b540;
    *(uint64_t*)(v1 - 0x6f0) = 0x59cae8;
    *(uint64_t*)(v1 - 0x6e8) = 0x53b540;
    *(uint64_t*)(v1 - 0x6e0) = 0x59ca48;
    *(uint64_t*)(v1 - 0x6d8) = 0x53b540;
    *(uint64_t*)(v1 - 0x6d0) = 0x59ca58;
    *(uint64_t*)(v1 - 0x6c8) = 0x53b540;
    *(uint64_t*)(v1 - 0x6c0) = 0x59ca68;
    *(uint64_t*)(v1 - 0x6b8) = 0x53b540;
    *(uint64_t*)v75 = 0x59ca78;
    *(uint64_t*)(v1 - 0x6a8) = 0x53b540;
    *(uint64_t*)(v1 - 0x6a0) = 0x59ca88;
    *(uint64_t*)(v1 - 0x698) = 0x53b540;
    *(uint64_t*)(v1 - 0x690) = 0x59cb28;
    fmt_Fprintf(0x59d468, g_66b1a0, 0x56bed3, 0x23, v140, 7, 7, 0x59cb28) /* arguments inferred */;
    struct s_524820_7 *v143 = (struct s_524820_7 *)*(uint64_t*)v9;
    uint64_t v144 = v143->field_48;
    *(uint64_t*)v100 = v144;
    uint64_t v145 = 0;
    uint64_t v146 = 0;
    while (true) {
        v147 = v1 - 0xcb0;
        *(uint64_t*)v147 = v146;
        if ((int64_t)v145 >= (int64_t)v144) break;
        uint64_t v148 = v143->field_40;
        if (v145 >= v143->field_48) {
            runtime_panicIndex(v145) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v149 = v1 - 0xcc8;
        *(uint64_t*)v149 = v145;
        uint64_t v150 = v1 - 0xc10;
        *(uint64_t*)v150 = v148;
        uint64_t v151 = (v145 + v145 * 2) << 6;
        uint64_t v152 = v1 - 0xca8;
        *(uint64_t*)v152 = v151;
        uint64_t v153 = v143->field_8;
        uint64_t *v154 = (uint64_t *)(v151 + v148);
        uint8_t v156;
        v155 = main_readPID(v153, v143->field_10, v154[1], v154[2], v148, v151, v153, v144, &rbx=v156) /* arguments inferred */;
        uint64_t v157 = v1 - 0xcd8;
        *(uint64_t*)v157 = v155;
        uint64_t v158 = v1 - 0xd18;
        *(uint8_t*)v158 = v156;
        v159 = *(uint64_t*)v150 + *(uint64_t*)v152;
        if (v156 != 0) {
            uint64_t v160 = v1 - 0xc68;
            *(uint64_t*)v160 = v159;
            v155 = main_procAlive(v155) /* arguments inferred */;
            v159 = *(uint64_t*)v160;
            v161 = (uint32_t)v155;
        } else {
            v161 = 0;
        }
        uint64_t v162 = v1 - 0xd17;
        *(uint8_t*)v162 = v161;
        *(uint64_t*)v69 = v142;
        uint64_t v163 = *(uint8_t*)v96;
        uint64_t v164 = *(uint64_t*)v97;
        uint64_t v165 = sub_46280b(v155) /* arguments inferred */;
        *(uint64_t*)v69 = *(uint64_t*)v69;
        sub_462806(v165) /* arguments inferred */;
        uint64_t v166 = *(uint64_t*)v69;
        uint8_t v169;
        uint8_t v168;
        uint8_t v170;
        uint8_t v171;
        uint64_t v172;
        uint64_t v173;
        uint8_t v167 = main_evalHealth(v159, v161, v163, v164, &rbx=v169, &rcx=v168, &rdi=v170, &rsi=v171, &r8=v172, &r9=v173) /* arguments inferred */;
        uint64_t v174 = v1 - 0xb80;
        *(uint8_t*)v174 = v167;
        *(uint8_t*)(v1 - 0xb7f) = v169;
        *(uint8_t*)(v1 - 0xb7e) = v168;
        *(uint8_t*)(v1 - 0xb7d) = v170;
        *(uint8_t*)(v1 - 0xb7c) = v171;
        uint64_t v175 = v1 - 0xb78;
        *(uint64_t*)v175 = v172;
        *(uint64_t*)(v1 - 0xb70) = v173;
        *(uint64_t*)(v1 - 0xb98) = *(uint64_t*)v174;
        *(uint128_t*)(v1 - 0xb90) = *(uint128_t*)v175;
        uint8_t *v176 = *(uint8_t **)v150;
        uint8_t *v177 = v176 + *(uint64_t*)v152;
        uint64_t v178 = *(uint64_t*)(v177 + 0xb8);
        if (v178 == 0) {
            v179 = 1;
            v180 = 0x562f6f;
        } else {
            v180 = (uint64_t)(*(uint8_t*)(v1 - 0xb97) != 0 ? 0x5631f4 : 0x5631f7);
            v179 = 3;
        }
        uint64_t v181 = v1 - 0xce0;
        *(uint64_t*)v181 = v179;
        uint64_t v182 = v1 - 0xc58;
        *(uint64_t*)v182 = v180;
        v183 = v177[0xa8];
        if (v177[0xa8] == 0) {
            v184 = 3;
            v185 = 0x5631ee;
        } else {
            v183 = *(uint8_t*)v59;
            if (*(uint8_t*)v59 == 0) {
                v184 = 1;
                v185 = 0x562f7a;
            } else if (*(uint8_t*)(v1 - 0xb96) == 0) {
                v184 = 3;
                v185 = 0x5631f7;
            } else {
                v184 = 3;
                v185 = 0x5631f4;
            }
        }
        uint64_t v186 = v1 - 0xcb8;
        *(uint64_t*)v186 = v184;
        uint64_t v187 = v1 - 0xc40;
        *(uint64_t*)v187 = v185;
        uint64_t v188 = v1 - 0x8e8;
        *(uint128_t*)v188 = unknown_xmm15_5253e0;
        uint64_t v189 = v1 - 0x8d8;
        *(uint128_t*)v189 = unknown_xmm15_5253e0;
        uint64_t v190 = v1 - 0x8c8;
        *(uint128_t*)v190 = unknown_xmm15_5253e0;
        uint64_t v191 = v1 - 0x8b8;
        *(uint128_t*)v191 = unknown_xmm15_5253e0;
        uint8_t v193;
        uint128_t *v192 = (uint128_t *)runtime_mapaccess2_faststr(0x541ca0, *(uint64_t*)v139, *(uint64_t*)(v177 + 8), *(uint64_t*)(v177 + 0x10), *(uint64_t*)(v177 + 8), 0x5631f4, v183, v176, v178, &rbx=v193) /* arguments inferred */;
        *(uint128_t*)v188 = *v192;
        *(uint128_t*)v189 = v192[1];
        *(uint128_t*)v190 = v192[2];
        *(uint128_t*)v191 = v192[3];
        *(uint128_t*)(v1 - 0x968) = *(uint128_t*)v188;
        uint64_t v194 = v1 - 0x958;
        *(uint128_t*)v194 = *(uint128_t*)v189;
        uint64_t v195 = v1 - 0x948;
        *(uint128_t*)v195 = *(uint128_t*)v190;
        *(uint128_t*)(v1 - 0x938) = *(uint128_t*)v191;
        if (v193 == 0) {
            v196 = 0x5631ee;
            v197 = 3;
        } else if (*(uint8_t*)v194 == 0) {
            v196 = 0x5631f7;
            v197 = 3;
        } else if (*(uint8_t*)(v1 - 0x940) == 0) {
            uint64_t v198 = v1 - 0xba8;
            *(uint128_t*)v198 = unknown_xmm15_52554c;
            uint64_t v199 = runtime_convT64(*(uint64_t*)(v1 - 0x950)) /* arguments inferred */;
            *(uint64_t*)v198 = 0x53ae00;
            *(uint64_t*)(v1 - 0xba0) = v199;
            v196 = fmt_Sprintf(0x563b4e, 7, v198, 1, 1, &rbx=v197) /* arguments inferred */;
        } else {
            uint64_t v200 = v1 - 0xb28;
            *(uint128_t*)v200 = unknown_xmm15_52554c;
            uint64_t v201 = v1 - 0xb18;
            *(uint128_t*)v201 = unknown_xmm15_52554c;
            uint64_t v202 = runtime_convT64(*(uint64_t*)(v1 - 0x950)) /* arguments inferred */;
            *(uint64_t*)v200 = 0x53ae00;
            *(uint64_t*)(v1 - 0xb20) = v202;
            uint128_t v203 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v6, xmm0=0, src=*(uint64_t*)v195);
            uint128_t v204 = __x86_float_bits64_divide__xmm0(mxcsr=v6, xmm0=v203, src=(uint64_t)g_59c758);
            uint64_t v205 = runtime_convT64(v204) /* arguments inferred */;
            *(uint64_t*)v201 = 0x53a700;
            *(uint64_t*)(v1 - 0xb10) = v205;
            v196 = fmt_Sprintf(0x565229, 0xd, v200, 2, 2, &rbx=v197) /* arguments inferred */;
        }
        uint64_t v206 = v1 - 0xce8;
        *(uint64_t*)v206 = v197;
        uint64_t v207 = v1 - 0xc60;
        *(uint64_t*)v207 = v196;
        v208 = *(uint8_t*)v162;
        if (*(uint8_t*)v162 == 0) {
            if (*(uint8_t*)v158 != 0) {
                uint64_t v209 = v1 - 0xba8;
                *(uint128_t*)v209 = unknown_xmm15_52554c;
                uint64_t v210 = runtime_convT64(*(uint64_t*)v157) /* arguments inferred */;
                *(uint64_t*)v209 = 0x53ae00;
                *(uint64_t*)(v1 - 0xba0) = v210;
                v211 = fmt_Sprintf(0x56d1ed, 0x28, v209, 1, 1, &rbx=v212) /* arguments inferred */;
                v208 = *(uint8_t*)v162;
                v196 = *(uint64_t*)v207;
            } else {
                v211 = 0x56cd7d;
                v212 = 0x26;
            }
            v213 = *(uint64_t*)v152;
            v214 = 3;
            v215 = 0x5631fa;
        } else if (*(uint8_t*)(v1 - 0xb97) == 0) {
            struct s_524820_8 *v216 = (struct s_524820_8 *)(*(uint64_t*)v150 + *(uint64_t*)v152);
            v211 = runtime_concatstring3(0, 0x565e65, 0x10, v216->field_b0, v216->field_b8, 0x5638d1, 7, *(uint64_t*)v150, &rbx=v212) /* arguments inferred */;
            v208 = *(uint8_t*)v162;
            v213 = *(uint64_t*)v152;
            v196 = *(uint64_t*)v207;
            v214 = 6;
            v215 = 0x56381b;
        } else {
            uint64_t v217 = *(uint64_t*)v150;
            v213 = *(uint64_t*)v152;
            uint64_t *v218 = (uint64_t *)(v213 + v217);
            if (*(uint8_t*)(v218 + 0x15 /* 0xa8 bytes */) == 0) {
                v219 = *(uint8_t*)v59;
                if (*(uint8_t*)(v1 - 0xb94) != 0) {
                    *(uint128_t*)v188 = unknown_xmm15_52554c;
                    *(uint128_t*)v189 = unknown_xmm15_52554c;
                    *(uint128_t*)v190 = unknown_xmm15_52554c;
                    *(uint128_t*)v191 = unknown_xmm15_52554c;
                    v220 = (uint128_t *)runtime_mapaccess2_faststr(0x541ca0, *(uint64_t*)v139, v218[1], v218[2], v217, v213, v219, &rbx=v221) /* arguments inferred */;
                    *(uint128_t*)v188 = *v220;
                    *(uint128_t*)v189 = v220[1];
                    *(uint128_t*)v190 = v220[2];
                    *(uint128_t*)v191 = v220[3];
                    *(uint128_t*)(v1 - 0x9a8) = *(uint128_t*)v188;
                    v222 = v1 - 0x998;
                    *(uint128_t*)v222 = *(uint128_t*)v189;
                    *(uint128_t*)(v1 - 0x988) = *(uint128_t*)v190;
                    *(uint128_t*)(v1 - 0x978) = *(uint128_t*)v191;
                    if (v221 == 0 || *(uint8_t*)v222 != 0) {
                        v212 = 0;
                        v211 = 0;
                    } else {
                        v212 = 0x4f;
                        v211 = 0x56feed;
                    }
                    v208 = *(uint8_t*)v162;
                    v213 = *(uint64_t*)v152;
                    v196 = *(uint64_t*)v207;
                    v214 = 2;
                    v215 = 0x562fd4;
                } else {
                    v214 = 2;
                    v212 = 0;
                    v215 = 0x562fd4;
                    v211 = 0;
                }
            } else {
                v219 = *(uint8_t*)v59;
                if (*(uint8_t*)v59 == 0 || *(uint8_t*)(v1 - 0xb96) != 0) {
                    if (*(uint8_t*)(v1 - 0xb94) != 0) {
                        *(uint128_t*)v188 = unknown_xmm15_52554c;
                        *(uint128_t*)v189 = unknown_xmm15_52554c;
                        *(uint128_t*)v190 = unknown_xmm15_52554c;
                        *(uint128_t*)v191 = unknown_xmm15_52554c;
                        v220 = (uint128_t *)runtime_mapaccess2_faststr(0x541ca0, *(uint64_t*)v139, v218[1], v218[2], v217, v213, v219, &rbx=v221) /* arguments inferred */;
                        *(uint128_t*)v188 = *v220;
                        *(uint128_t*)v189 = v220[1];
                        *(uint128_t*)v190 = v220[2];
                        *(uint128_t*)v191 = v220[3];
                        *(uint128_t*)(v1 - 0x9a8) = *(uint128_t*)v188;
                        v222 = v1 - 0x998;
                        *(uint128_t*)v222 = *(uint128_t*)v189;
                        *(uint128_t*)(v1 - 0x988) = *(uint128_t*)v190;
                        *(uint128_t*)(v1 - 0x978) = *(uint128_t*)v191;
                        if (v221 == 0 || *(uint8_t*)v222 != 0) {
                            v212 = 0;
                            v211 = 0;
                        } else {
                            v212 = 0x4f;
                            v211 = 0x56feed;
                        }
                        v208 = *(uint8_t*)v162;
                        v213 = *(uint64_t*)v152;
                        v196 = *(uint64_t*)v207;
                        v214 = 2;
                        v215 = 0x562fd4;
                    } else {
                        v214 = 2;
                        v212 = 0;
                        v215 = 0x562fd4;
                        v211 = 0;
                    }
                } else {
                    v214 = 6;
                    v212 = 0x42;
                    v215 = 0x563857;
                    v211 = 0x56fa7a;
                }
            }
        }
        uint64_t v223 = v1 - 0xd08;
        *(uint64_t*)v223 = v214;
        uint64_t v224 = v1 - 0xc90;
        *(uint64_t*)v224 = v215;
        uint64_t v225 = v1 - 0xd10;
        *(uint64_t*)v225 = v212;
        uint64_t v226 = v1 - 0xc98;
        *(uint64_t*)v226 = v211;
        *(uint64_t*)v147 = *(uint8_t*)(v1 - 0xb94) != 0 ? *(uint64_t*)v147 : *(uint64_t*)v147 + 1;
        if (*(uint8_t*)v158 == 0) {
            v227 = 0x562f6f;
            v228 = 1;
        } else {
            if (v208 == 0) {
                uint64_t v229 = v1 - 0xba8;
                *(uint128_t*)v229 = unknown_xmm15_52554c;
                uint64_t v230 = runtime_convT64(*(uint64_t*)v157) /* arguments inferred */;
                *(uint64_t*)v229 = 0x53ae00;
                *(uint64_t*)(v1 - 0xba0) = v230;
                v227 = fmt_Sprintf(0x5633ff, 5, v229, 1, 1, &rbx=v228) /* arguments inferred */;
            } else {
                uint64_t v231 = v1 - 0xba8;
                *(uint128_t*)v231 = unknown_xmm15_52554c;
                uint64_t v232 = runtime_convT64(*(uint64_t*)v157) /* arguments inferred */;
                *(uint64_t*)v231 = 0x53ae00;
                *(uint64_t*)(v1 - 0xba0) = v232;
                v227 = fmt_Sprintf(0x562f92, 2, v231, 1, 1, &rbx=v228) /* arguments inferred */;
            }
            v213 = *(uint64_t*)v152;
            v196 = v227;
        }
        uint64_t v233 = v1 - 0xc50;
        *(uint64_t*)v233 = v227;
        uint64_t v234 = v1 - 0xcd0;
        *(uint64_t*)v234 = v228;
        uint64_t v235 = v1 - 0x768;
        *(uint64_t*)v69 = v166;
        uint64_t v236;
        sub_462806(v196, &rsi=v236) /* arguments inferred */;
        v142 = *(uint64_t*)v69;
        uint64_t *v237 = (uint64_t *)(v213 + v236);
        uint64_t v238 = runtime_convTstring(v237[1], v237[2]) /* arguments inferred */;
        *(uint64_t*)v235 = 0x53b540;
        *(uint64_t*)(v1 - 0x760) = v238;
        uint64_t v239 = runtime_convTstring(*(uint64_t*)v233, *(uint64_t*)v234, 0x53b540) /* arguments inferred */;
        *(uint64_t*)(v1 - 0x758) = 0x53b540;
        *(uint64_t*)(v1 - 0x750) = v239;
        uint64_t v240 = runtime_convTstring(*(uint64_t*)v182, *(uint64_t*)v181, 0x53b540) /* arguments inferred */;
        *(uint64_t*)(v1 - 0x748) = 0x53b540;
        *(uint64_t*)(v1 - 0x740) = v240;
        uint64_t v241 = runtime_convTstring(*(uint64_t*)v187, *(uint64_t*)v186, 0x53b540) /* arguments inferred */;
        *(uint64_t*)(v1 - 0x738) = 0x53b540;
        *(uint64_t*)(v1 - 0x730) = v241;
        uint64_t v242 = runtime_convTstring(*(uint64_t*)v207, *(uint64_t*)v206, 0x53b540) /* arguments inferred */;
        *(uint64_t*)(v1 - 0x728) = 0x53b540;
        *(uint64_t*)(v1 - 0x720) = v242;
        uint64_t v243 = runtime_convTstring(*(uint64_t*)v224, *(uint64_t*)v223, 0x53b540) /* arguments inferred */;
        *(uint64_t*)(v1 - 0x718) = 0x53b540;
        *(uint64_t*)(v1 - 0x710) = v243;
        uint64_t v244 = runtime_convTstring(*(uint64_t*)v226, *(uint64_t*)v225, 0x53b540) /* arguments inferred */;
        *(uint64_t*)v141 = 0x53b540;
        *(uint64_t*)(v1 - 0x700) = v244;
        fmt_Fprintf(0x59d468, g_66b1a0, 0x56bed3, 0x23, v235, 7, 7) /* arguments inferred */;
        v145 = *(uint64_t*)v149 + 1;
        v143 = (struct s_524820_7 *)*(uint64_t*)v9;
        v146 = *(uint64_t*)v147;
        v144 = *(uint64_t*)v100;
    }
    uint64_t v245 = v143->field_48;
    *(uint64_t*)v100 = v245;
    uint64_t v246 = v1 - 0xb68;
    *(uint128_t*)v246 = unknown_xmm15_5250e6;
    uint64_t v247 = v1 - 0xb58;
    *(uint128_t*)v247 = unknown_xmm15_5250e6;
    uint64_t v248 = runtime_convT64(v245 - v146) /* arguments inferred */;
    *(uint64_t*)v246 = 0x53ae00;
    *(uint64_t*)(v1 - 0xb60) = v248;
    uint64_t v249 = runtime_convT64(*(uint64_t*)v100) /* arguments inferred */;
    *(uint64_t*)v247 = 0x53ae00;
    *(uint64_t*)(v1 - 0xb50) = v249;
    fmt_Fprintf(0x59d468, g_66b1a0, 0x56ac6b, 0x1f, v246, 2, 2) /* arguments inferred */;
    if ((int64_t)*(uint64_t*)v147 > 0) {
        uint64_t v250 = v1 - 0xc08;
        *(uint128_t*)v250 = unknown_xmm15_525bab;
        uint64_t v251 = runtime_convT64(*(uint64_t*)v147) /* arguments inferred */;
        *(uint64_t*)v250 = 0x53ae00;
        *(uint64_t*)(v1 - 0xc00) = v251;
        fmt_Fprintf(0x59d468, g_66b1a0, 0x566817, 0x12, v250, 1, 1) /* arguments inferred */;
    }
    fmt_Fprintf(0x59d468, g_66b1a0, 0x571535, 0x357, 0, 0, 0) /* arguments inferred */;
    uint8_t v252 = *(uint8_t*)v60;
    if ((v252 & 1) != 0) {
        *(uint8_t*)v10 = v252 & 0xfe;
        uint64_t v253 = *(uint64_t*)(*(uint64_t*)v8);
        ((uint64_t (*)())v253)(v253) /* arguments inferred */;
    }
}
