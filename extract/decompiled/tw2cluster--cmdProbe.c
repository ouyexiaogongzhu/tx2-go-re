struct s_526220_1 {
    uint8_t pad_0[0x18];
    uint64_t field_18;
    uint64_t field_20;
};
struct s_526220_2 {
    uint8_t pad_0[0x18];
    uint64_t field_18;
    uint64_t field_20;
};
struct s_526220_3 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
struct s_526220_4 {
    uint8_t pad_0[0x40];
    uint64_t field_40;
    uint64_t field_48;
};
struct s_526220_5 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
};
struct s_526220_6 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
};
// assumes: go_internal_amd64 at 58 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main_cmdProbe(uint64_t rax) {
    extern uint32_t g_6c06f0;
    extern uint64_t g_66b1a0, g_59c758;
    uint32_t v113;
    uint64_t v7, v51, v52, v59, v60, v77, v78, v79, v80, v81, v82, v87, v88, v89, v102, v103, v105, v109, v111, v112, v125, v126, v127, v130, v136, v137, v138, v139, v140, v141, v142, v143;
    struct s_526220_3 *v58;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint128_t v5 = xmm15;
    uint64_t v6 = mxcsr;
    while (true) {
        v7 = v1 - 0x7e8;
        if (v7 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_527248 + 8);
        v1 = unknown_rsp_527248;
        v2 = unknown_r14_527248;
        v3 = unknown_rbp_527248;
        v5 = unknown_xmm15_527248;
        v6 = unknown_mxcsr_527248;
    }
    uint64_t v8 = v1 - 8;
    *(uint64_t*)v8 = v3;
    uint64_t v9 = v1 - 0x10;
    *(uint64_t*)v9 = 0;
    uint64_t v10 = v1 + 8;
    *(uint64_t*)v10 = v4;
    uint64_t v11 = v1 - 0x805;
    *(uint8_t*)v11 = 0;
    uint64_t v12 = v1 - 0x6e8;
    *(uint128_t*)v12 = v5;
    uint64_t v13 = v1 - 0x6d8;
    *(uint128_t*)v13 = v5;
    uint64_t v14 = *(uint64_t*)(v4 + 8);
    uint64_t v15 = runtime_convTstring(v14, *(uint64_t*)(v4 + 0x10), v14) /* arguments inferred */;
    *(uint64_t*)v12 = (uint64_t)&g_53b540;
    *(uint64_t*)(v1 - 0x6e0) = v15;
    struct s_526220_1 *v16 = (struct s_526220_1 *)*(uint64_t*)v10;
    uint64_t v17 = runtime_convTstring(v16->field_18, v16->field_20, (uint64_t)&g_53b540) /* arguments inferred */;
    *(uint64_t*)v13 = (uint64_t)&g_53b540;
    *(uint64_t*)(v1 - 0x6d0) = v17;
    fmt_Fprintf(&g_59d468, g_66b1a0, &g_56c9c9, 0x25, v12, 2, 2) /* arguments inferred */;
    struct s_526220_2 *v18 = (struct s_526220_2 *)*(uint64_t*)v10;
    uint64_t v21;
    uint64_t v20;
    uint64_t v19 = main_clusterDialQuiet(v18->field_18, v18->field_20, v18, &rbx=v21, &rcx=v20) /* arguments inferred */;
    if (v21 != 0) {
        uint64_t v22 = v1 - 0x728;
        *(uint128_t*)v22 = unknown_xmm15_52630a;
        if (v21 != 0) v21 = *(uint64_t*)(v21 + 8);
        *(uint64_t*)v22 = v21;
        *(uint64_t*)(v1 - 0x720) = v20;
        fmt_Fprintf(0x59d468, g_66b1a0, 0x570ed3, 0xd9, v22, 1, 1) /* arguments inferred */;
        return;
    }
    uint64_t v23 = v1 - 0x770;
    *(uint64_t*)v23 = v19;
    uint64_t v24 = v1 - 0x738;
    *(uint128_t*)v24 = unknown_xmm15_52630a;
    *(uint64_t*)v24 = (uint64_t)main_cmdProbe_func1 /* 0x527260 */;
    *(uint64_t*)(v1 - 0x730) = v19;
    *(uint64_t*)v9 = v24;
    *(uint8_t*)v11 = 1;
    time_Sleep(0xee6b280) /* arguments inferred */;
    uint64_t v26;
    uint64_t v25 = tx2_internal_cluster___Node__Services(*(uint64_t*)v23, &rbx=v26) /* arguments inferred */;
    uint64_t v27 = v1 - 0x790;
    *(uint64_t*)v27 = v25;
    *(uint64_t*)v7 = v26;
    uint64_t v28 = tx2_internal_cluster___Node__ID(*(uint64_t*)v23) /* arguments inferred */;
    uint64_t v29 = v1 - 0x804;
    *(uint32_t*)v29 = v28;
    uint64_t v30 = v1 - 0x6c8;
    *(uint128_t*)v30 = unknown_xmm15_526384;
    uint64_t v31 = v1 - 0x6c0;
    *(uint128_t*)v31 = unknown_xmm15_526384;
    uint64_t v32 = v1 - 0x6b0;
    *(uint128_t*)v32 = unknown_xmm15_526384;
    uint64_t v33 = v1 - 0x650;
    *(uint128_t*)v33 = unknown_xmm15_526384;
    uint64_t v34 = v1 - 0x648;
    *(uint128_t*)v34 = unknown_xmm15_526384;
    uint64_t v35 = v1 - 0x638;
    *(uint128_t*)v35 = unknown_xmm15_526384;
    *(uint8_t*)v33 = (uint32_t)v28 != 0;
    uint64_t v36 = v1 - 0x5f8;
    *(uint128_t*)v36 = unknown_xmm15_526384;
    uint64_t v37 = v1 - 0x5e8;
    *(uint128_t*)v37 = unknown_xmm15_526384;
    *(uint128_t*)(v1 - 0x5d8) = unknown_xmm15_526384;
    uint64_t v38 = v1 - 0x878;
    *(uint64_t*)v38 = v8;
    uint64_t v39 = sub_462713(v28) /* arguments inferred */;
    *(uint64_t*)v37 = v1 - 0x320;
    uint64_t v40 = *(uint64_t*)v38;
    uint64_t v41 = runtime_fastrand(v39) /* arguments inferred */;
    *(uint32_t*)(v1 - 0x5ec) = v41;
    *(uint64_t*)v35 = v36;
    uint64_t v42 = v1 - 0x628;
    *(uint128_t*)v42 = unknown_xmm15_526423;
    uint64_t v43 = v1 - 0x618;
    *(uint128_t*)v43 = unknown_xmm15_526423;
    *(uint128_t*)(v1 - 0x608) = unknown_xmm15_526423;
    uint64_t v44 = v1 - 0x3f8;
    *(uint128_t*)v44 = unknown_xmm15_526423;
    uint64_t v45 = v1 - 0x420;
    *(uint64_t*)v38 = v40;
    uint64_t v46 = sub_4627e2(v41) /* arguments inferred */;
    uint64_t v47 = *(uint64_t*)v38;
    *(uint64_t*)v43 = v44;
    *(uint32_t*)(v1 - 0x61c) = runtime_fastrand(v46) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x630) = v42;
    uint64_t v48 = v1 - 0x6a0;
    *(uint64_t*)v48 = *(uint64_t*)v33;
    uint64_t v49 = v1 - 0x698;
    *(uint128_t*)v49 = *(uint128_t*)v34;
    uint64_t v50 = v1 - 0x688;
    *(uint128_t*)v50 = *(uint128_t*)v35;
    if (*(uint32_t*)v29 == 0) {
        *(uint64_t*)v30 = *(uint64_t*)v33;
        *(uint128_t*)v31 = *(uint128_t*)v34;
        *(uint128_t*)v32 = *(uint128_t*)v35;
    } else {
        if (*(uint64_t*)v7 != 0) {
            v51 = *(uint64_t*)v27;
            v52 = 0;
            while (true) {
                uint64_t v53 = v1 - 0x7a8;
                *(uint64_t*)v53 = v52;
                uint64_t v54 = v1 - 0x758;
                *(uint64_t*)v54 = v51;
                uint64_t v55 = v1 - 0x588;
                *(uint64_t*)v38 = v47;
                sub_462b7a(v51) /* arguments inferred */;
                v47 = *(uint64_t*)v38;
                uint64_t v57;
                uint64_t v56 = runtime_mapassign_faststr(&g_541e80, *(uint64_t*)v50, *(uint64_t*)(v1 - 0x580), *(uint64_t*)(v1 - 0x578), &rdi=v57) /* arguments inferred */;
                if (g_6c06f0 != 0) {
                    runtime_typedmemmove(&g_558340, v56, v55, /*?*/ v57) /* arguments inferred */;
                } else {
                    *(uint64_t*)v38 = v47;
                    sub_462b7a(v56) /* arguments inferred */;
                    v47 = *(uint64_t*)v38;
                }
                v58 = (struct s_526220_3 *)runtime_mapassign(&g_541f40, *(uint64_t*)(v1 - 0x680), v1 - 0x584) /* arguments inferred */;
                v59 = v58->field_8;
                v60 = v58->field_0;
                uint64_t v61 = v58->field_10;
                uint64_t v62 = v59 + 1;
                if (v61 < v62) {
                    uint64_t v63 = v1 - 0x760;
                    *(uint64_t*)v63 = (uint64_t)v58;
                    uint64_t v64;
                    v60 = runtime_growslice(&g_558340, v60, v59, v61, v62, &rbx=v59, &rcx=v64) /* arguments inferred */;
                    v58 = (struct s_526220_3 *)*(uint64_t*)v63;
                    v58->field_10 = v64;
                    if (g_6c06f0 != 0) {
                        runtime_gcWriteBarrier(v60) /* arguments inferred */;
                    } else {
                        v58->field_0 = v60;
                    }
                }
                v58->field_8 = v59 + 1;
                uint64_t v65 = v60 + ((v59 + v59 * 4) << 4);
                if (g_6c06f0 != 0) {
                    runtime_typedmemmove(&g_558340, v65, v55, v65) /* arguments inferred */;
                } else {
                    *(uint64_t*)v38 = v47;
                    sub_462b7a(v58, v60) /* arguments inferred */;
                    v47 = *(uint64_t*)v38;
                }
                v52 = *(uint64_t*)v53 + 1;
                if ((int64_t)*(uint64_t*)v7 <= (int64_t)v52) break;
                v51 = *(uint64_t*)v54 + 0x50;
            }
        }
        *(uint64_t*)v30 = *(uint64_t*)v48;
        *(uint128_t*)v31 = *(uint128_t*)v49;
        *(uint128_t*)v32 = *(uint128_t*)v50;
    }
    uint64_t v66 = v1 - 0x678;
    *(uint64_t*)v66 = *(uint64_t*)v30;
    *(uint128_t*)(v1 - 0x670) = *(uint128_t*)v31;
    *(uint128_t*)(v1 - 0x660) = *(uint128_t*)v32;
    struct s_526220_4 *v67 = (struct s_526220_4 *)*(uint64_t*)v10;
    uint64_t v68 = v67->field_48;
    uint64_t v69 = v1 - 0x7a8;
    *(uint64_t*)v69 = v68;
    uint64_t v70 = 0;
    uint64_t v71 = 0;
    uint64_t v72 = 0;
    uint64_t v73 = 0;
    uint64_t v74 = 0;
    uint64_t v75 = 0;
    uint64_t v76 = 0;
    while (true) {
        v77 = v1 - 0x788;
        *(uint64_t*)v77 = v76;
        v78 = v1 - 0x7d8;
        *(uint64_t*)v78 = v75;
        v79 = v1 - 0x7e0;
        *(uint64_t*)v79 = v73;
        v80 = v1 - 0x7f0;
        *(uint64_t*)v80 = v72;
        v81 = v1 - 0x7f8;
        *(uint64_t*)v81 = v71;
        v82 = v1 - 0x798;
        *(uint64_t*)v82 = v74;
        if ((int64_t)v70 >= (int64_t)v68) break;
        uint64_t v83 = v67->field_40;
        if (v70 >= v67->field_48) {
            runtime_panicIndex(v70) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v84 = v1 - 0x7c8;
        *(uint64_t*)v84 = v70;
        uint64_t v85 = (v70 + v70 * 2) << 6;
        uint64_t *v86 = (uint64_t *)(v83 + v85);
        if (*(uint8_t*)(v86 + 0x15 /* 0xa8 bytes */) == 0) {
            v87 = runtime_concatstring2(0, v86[1], v86[2], &g_569c87, 0x1b, &rbx=v88) /* arguments inferred */;
            v89 = *(uint64_t*)v79;
            v73 = v89 + 1;
            v75 = *(uint64_t*)v78;
            if (v75 < v73) {
                uint64_t v90 = v1 - 0x7b0;
                *(uint64_t*)v90 = v88;
                uint64_t v91 = v1 - 0x748;
                *(uint64_t*)v91 = v87;
                uint64_t v92;
                v76 = runtime_growslice(&g_53b540, *(uint64_t*)v77, v89, v75, v73, &rbx=v92, &rcx=v75) /* arguments inferred */;
                v73 = v92 + 1;
                v88 = *(uint64_t*)v90;
                v87 = *(uint64_t*)v91;
                v89 = *(uint64_t*)v79;
            } else {
                v76 = *(uint64_t*)v77;
            }
            uint64_t v93 = v76 + (v89 << 4);
            *(uint64_t*)(v93 + 8) = v88;
            if (g_6c06f0 != 0) {
                runtime_gcWriteBarrier(v87) /* arguments inferred */;
            } else {
                *(uint64_t*)v93 = v87;
            }
            v74 = *(uint64_t*)v82;
            v72 = *(uint64_t*)v80;
            v71 = *(uint64_t*)v81;
        } else {
            uint64_t v94 = v1 - 0x740;
            *(uint64_t*)v94 = v83;
            uint64_t v95 = v1 - 0x7b0;
            *(uint64_t*)v95 = v85;
            *(uint64_t*)v38 = v47;
            sub_462810(v70) /* arguments inferred */;
            uint64_t v96 = *(uint64_t*)v38;
            uint64_t v97 = main___registryView__lookup(v66) /* arguments inferred */;
            *(uint64_t*)v38 = v96;
            uint64_t v98 = sub_462b7a(v97) /* arguments inferred */;
            uint64_t v99 = v1 - 0x538;
            *(uint64_t*)v38 = *(uint64_t*)v38;
            uint8_t v100 = sub_462b7a(v98) /* arguments inferred */;
            v47 = *(uint64_t*)v38;
            if (v100 == 0) {
                struct s_526220_6 *v101 = (struct s_526220_6 *)(*(uint64_t*)v95 + *(uint64_t*)v94);
                uint64_t v104;
                v102 = runtime_concatstring2(0, v101->field_8, v101->field_10, &g_56ba93, 0x21, *(uint64_t*)v95, &rbx=v103, &r8=v104) /* arguments inferred */;
                v105 = *(uint64_t*)v79;
                v73 = v105 + 1;
                v75 = *(uint64_t*)v78;
                if (v75 < v73) {
                    *(uint64_t*)v95 = v103;
                    uint64_t v106 = v1 - 0x748;
                    *(uint64_t*)v106 = v102;
                    uint64_t v107;
                    v76 = runtime_growslice(&g_53b540, *(uint64_t*)v77, v105, v75, v73, /*?*/ v104, &rbx=v107, &rcx=v75) /* arguments inferred */;
                    v73 = v107 + 1;
                    v103 = *(uint64_t*)v95;
                    v102 = *(uint64_t*)v106;
                    v105 = *(uint64_t*)v79;
                } else {
                    v76 = *(uint64_t*)v77;
                }
                uint64_t v108 = v76 + (v105 << 4);
                *(uint64_t*)(v108 + 8) = v103;
                if (g_6c06f0 != 0) {
                    runtime_gcWriteBarrier(v102) /* arguments inferred */;
                } else {
                    *(uint64_t*)v108 = v102;
                }
                v74 = *(uint64_t*)v82;
                v72 = *(uint64_t*)v80;
                v71 = *(uint64_t*)v81;
            } else {
                v109 = *(uint64_t*)v81;
                v71 = v109 + 1;
                struct s_526220_5 *v110 = (struct s_526220_5 *)(*(uint64_t*)v95 + *(uint64_t*)v94);
                v111 = v110->field_8;
                v112 = v110->field_10;
                v113 = *(uint32_t*)v99;
                v72 = *(uint64_t*)v80;
                if (v72 < v71) {
                    *(uint32_t*)v29 = *(uint32_t*)v99;
                    uint64_t v114 = v1 - 0x748;
                    *(uint64_t*)v114 = v111;
                    *(uint64_t*)v95 = v112;
                    uint64_t v115;
                    v74 = runtime_growslice(&g_54a180, *(uint64_t*)v82, v109, v72, v71, &rbx=v115, &rcx=v72) /* arguments inferred */;
                    v71 = v115 + 1;
                    v112 = *(uint64_t*)v95;
                    v113 = *(uint32_t*)v29;
                    v111 = *(uint64_t*)v114;
                    v109 = *(uint64_t*)v81;
                } else {
                    v74 = *(uint64_t*)v82;
                }
                uint64_t v116 = v74 + (v109 + v109 * 2) * 8;
                *(uint64_t*)(v116 + 8) = v112;
                *(uint32_t*)(v116 + 0x10) = v113;
                if (g_6c06f0 != 0) {
                    v74 = runtime_gcWriteBarrierDX(v74, &rcx=v72, &rsi=v71) /* arguments inferred */;
                } else {
                    *(uint64_t*)v116 = v111;
                }
                v75 = *(uint64_t*)v78;
                v73 = *(uint64_t*)v79;
                v76 = *(uint64_t*)v77;
            }
        }
        v70 = *(uint64_t*)v84 + 1;
        v68 = *(uint64_t*)v69;
        v67 = (struct s_526220_4 *)*(uint64_t*)v10;
    }
    uint64_t v117 = v1 - 0x448;
    uint64_t v118 = v1 - 0x478;
    *(uint64_t*)v38 = v47;
    sub_462810(v70) /* arguments inferred */;
    uint64_t v119 = *(uint64_t*)v38;
    *(uint64_t*)v117 = (uint64_t)&g_53b540;
    *(uint64_t*)(v1 - 0x440) = (uint64_t)&g_59cae8;
    *(uint64_t*)(v1 - 0x438) = (uint64_t)&g_53b540;
    *(uint64_t*)(v1 - 0x430) = (uint64_t)&g_59ca98;
    *(uint64_t*)(v1 - 0x428) = (uint64_t)&g_53b540;
    *(uint64_t*)v45 = (uint64_t)&g_59caa8;
    *(uint64_t*)(v1 - 0x418) = (uint64_t)&g_53b540;
    *(uint64_t*)(v1 - 0x410) = (uint64_t)&g_59cab8;
    *(uint64_t*)(v1 - 0x408) = (uint64_t)&g_53b540;
    *(uint64_t*)(v1 - 0x400) = (uint64_t)&g_59ca88;
    uint64_t v120;
    uint64_t v121;
    uint64_t v122;
    fmt_Fprintf(&g_59d468, g_66b1a0, &g_568cdc, 0x19, v117, 5, 5, (uint64_t)&g_59ca88, &r8=v120, &r9=v121, &r10=v122) /* arguments inferred */;
    uint64_t v124;
    uint64_t v123 = main_probeAll(*(uint64_t*)v23, *(uint64_t*)v82, *(uint64_t*)v81, *(uint64_t*)v80, 0x59682f00, /*?*/ v120, /*?*/ v121, /*?*/ v122, &rbx=v124) /* arguments inferred */;
    if (v124 == 0) {
        v125 = 0;
    } else {
        *(uint64_t*)v69 = v124;
        v126 = 0;
        v127 = 0;
        while (true) {
            uint64_t v128 = v1 - 0x7b0;
            *(uint64_t*)v128 = v126;
            uint64_t v129 = v1 - 0x750;
            *(uint64_t*)v129 = v123;
            v130 = v1 - 0x7b8;
            *(uint64_t*)v130 = v127;
            uint64_t v131 = v1 - 0x5c8;
            *(uint128_t*)v131 = *(uint128_t*)v123;
            uint64_t v132 = v1 - 0x5b8;
            *(uint128_t*)v132 = *(uint128_t*)(v123 + 0x10);
            uint64_t v133 = v1 - 0x5a8;
            *(uint128_t*)v133 = *(uint128_t*)(v123 + 0x20);
            uint64_t v134 = v1 - 0x598;
            *(uint128_t*)v134 = *(uint128_t*)(v123 + 0x30);
            if (*(uint8_t*)v132 == 0) {
                uint64_t v135 = *(uint64_t*)(v1 - 0x590);
                if (v135 != 0) {
                    v136 = runtime_concatstring3(0, 0x56eeb9, 0x35, 0x563239, 4, *(uint64_t*)v134, v135, &rbx=v137) /* arguments inferred */;
                    v127 = *(uint64_t*)v130;
                    v123 = *(uint64_t*)v129;
                } else {
                    v136 = 0x56eeb9;
                    v137 = 0x35;
                }
                v138 = v127 + 1;
                v139 = 0x562f6f;
                v140 = 1;
                v141 = 1;
                v142 = 0x5631f7;
                v143 = 0x562f6f;
            } else if (*(uint8_t*)(v1 - 0x5a0) == 0) {
                uint64_t v144 = v1 - 0x718;
                *(uint128_t*)v144 = unknown_xmm15_526ac0;
                uint64_t v145 = runtime_convT64(*(uint64_t*)(v1 - 0x5b0)) /* arguments inferred */;
                *(uint64_t*)v144 = 0x53ae00;
                *(uint64_t*)(v1 - 0x710) = v145;
                v123 = fmt_Sprintf(0x56323d, 4, v144, 1, 1, &rbx=v140) /* arguments inferred */;
                v138 = *(uint64_t*)v130;
                v139 = 0x5659c6;
                v136 = 0x56ba72;
                v137 = 0x21;
                v141 = 0xf;
                v142 = 0x5631f4;
                v143 = v123;
            } else {
                uint64_t v146 = v1 - 0x718;
                *(uint128_t*)v146 = unknown_xmm15_526ac0;
                uint64_t v147 = runtime_convT64(*(uint64_t*)(v1 - 0x5b0)) /* arguments inferred */;
                *(uint64_t*)v146 = (uint64_t)&g_53ae00;
                uint64_t v148 = v1 - 0x710;
                *(uint64_t*)v148 = v147;
                uint64_t v150;
                uint64_t v149 = fmt_Sprintf(&g_56323d, 4, v146, 1, 1, &rbx=v150) /* arguments inferred */;
                uint64_t v151 = v1 - 0x780;
                *(uint64_t*)v151 = v149;
                uint64_t v152 = v1 - 0x7d0;
                *(uint64_t*)v152 = v150;
                *(uint128_t*)v146 = unknown_xmm15_526cb8;
                uint128_t v153 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v6, xmm0=0, src=*(uint64_t*)v133);
                uint128_t v154 = __x86_float_bits64_divide__xmm0(mxcsr=v6, xmm0=v153, src=(uint64_t)g_59c758);
                uint64_t v155 = runtime_convT64(v154) /* arguments inferred */;
                *(uint64_t*)v146 = (uint64_t)&g_53a700;
                *(uint64_t*)v148 = v155;
                v139 = fmt_Sprintf(&g_5633fa, 5, v146, 1, 1, &rbx=v141) /* arguments inferred */;
                bool v156 = (int64_t)*(uint64_t*)v133 >= 0x1770;
                v137 = (uint64_t)(v156 ? 0x46 : 6);
                v136 = (uint64_t)(v156 ? (uint64_t)&g_56fc5c : (uint64_t)&g_563869);
                v140 = *(uint64_t*)v152;
                v143 = *(uint64_t*)v151;
                v138 = *(uint64_t*)v130;
                v123 = v139;
                v142 = 0x5631f4;
            }
            uint64_t v157 = v1 - 0x778;
            *(uint64_t*)v157 = v142;
            uint64_t v158 = v1 - 0x7d0;
            *(uint64_t*)v158 = v140;
            uint64_t v159 = v1 - 0x780;
            *(uint64_t*)v159 = v143;
            uint64_t v160 = v1 - 0x800;
            *(uint64_t*)v160 = v137;
            uint64_t v161 = v1 - 0x7a0;
            *(uint64_t*)v161 = v136;
            uint64_t v162 = v1 - 0x7c0;
            *(uint64_t*)v162 = v141;
            uint64_t v163 = v1 - 0x768;
            *(uint64_t*)v163 = v139;
            *(uint64_t*)v130 = v138;
            uint64_t v164 = v1 - 0x498;
            *(uint64_t*)v38 = v119;
            sub_462810(v123) /* arguments inferred */;
            v119 = *(uint64_t*)v38;
            uint64_t v165 = runtime_convTstring(*(uint64_t*)v131, *(uint64_t*)(v1 - 0x5c0), *(uint64_t*)v131) /* arguments inferred */;
            *(uint64_t*)v164 = 0x53b540;
            *(uint64_t*)(v1 - 0x490) = v165;
            uint64_t v166 = runtime_convTstring(*(uint64_t*)v157, 3, 0x53b540) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x488) = 0x53b540;
            *(uint64_t*)(v1 - 0x480) = v166;
            uint64_t v167 = runtime_convTstring(*(uint64_t*)v159, *(uint64_t*)v158, 0x53b540) /* arguments inferred */;
            *(uint64_t*)v118 = 0x53b540;
            *(uint64_t*)(v1 - 0x470) = v167;
            uint64_t v168 = runtime_convTstring(*(uint64_t*)v163, *(uint64_t*)v162, 0x53b540) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x468) = 0x53b540;
            *(uint64_t*)(v1 - 0x460) = v168;
            uint64_t v169 = runtime_convTstring(*(uint64_t*)v161, *(uint64_t*)v160, 0x53b540) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x458) = 0x53b540;
            *(uint64_t*)(v1 - 0x450) = v169;
            fmt_Fprintf(0x59d468, g_66b1a0, 0x568cdc, 0x19, v164, 5, 5) /* arguments inferred */;
            v126 = *(uint64_t*)v128 + 1;
            if ((int64_t)*(uint64_t*)v69 <= (int64_t)v126) break;
            v123 = *(uint64_t*)v129 + 0x40;
            v127 = *(uint64_t*)v130;
        }
        v125 = *(uint64_t*)v130;
    }
    if (*(uint64_t*)v79 != 0) {
        uint64_t v170 = v1 - 0x7b8;
        *(uint64_t*)v170 = v125;
        uint64_t v171 = strings_Join(*(uint64_t*)v77, *(uint64_t*)v79, *(uint64_t*)v78, 0x563239, 4) /* arguments inferred */;
        uint64_t v172 = v1 - 0x6f8;
        *(uint128_t*)v172 = unknown_xmm15_526b12;
        uint64_t v173 = runtime_convTstring(v171) /* arguments inferred */;
        *(uint64_t*)v172 = 0x53b540;
        *(uint64_t*)(v1 - 0x6f0) = v173;
        fmt_Fprintf(0x59d468, g_66b1a0, 0x5650d7, 0xd, v172, 1, 1) /* arguments inferred */;
        v125 = *(uint64_t*)v170;
    }
    if ((int64_t)v125 > 0) {
        uint64_t v174 = v1 - 0x708;
        *(uint128_t*)v174 = unknown_xmm15_526ac0;
        uint64_t v175 = runtime_convT64(v125) /* arguments inferred */;
        *(uint64_t*)v174 = 0x53ae00;
        *(uint64_t*)(v1 - 0x700) = v175;
        fmt_Fprintf(0x59d468, g_66b1a0, 0x570bd2, 0xb6, v174, 1, 1) /* arguments inferred */;
    }
    *(uint8_t*)v11 = 0;
    uint64_t v176 = *(uint64_t*)(*(uint64_t*)v9);
    ((uint64_t (*)())v176)(v176) /* arguments inferred */;
}
