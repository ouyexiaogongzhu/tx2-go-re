struct s_520c20_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint8_t pad_20[0x18];
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
};
struct s_520c20_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_520c20_3 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_520c20_4 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_520c20_5 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 33 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main_buildListJSON(uint64_t rax) {
    extern uint32_t g_6bb370;
    extern uint64_t g_666418, g_666410;
    uint8_t v130;
    uint32_t v52;
    uint64_t v6, v30, v34, v36, v38, v47, v48, v49, v50, v54, v57, v79, v82, v138, v139, v141;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint128_t v5 = xmm15;
    while (true) {
        v6 = v1 - 0x2d8;
        if (v6 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 0x90) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_521662 + 0x90);
        v1 = unknown_rsp_521662;
        v2 = unknown_r14_521662;
        v3 = unknown_rbp_521662;
        v5 = unknown_xmm15_521662;
    }
    uint64_t v7 = v1 - 8;
    *(uint64_t*)v7 = v3;
    uint64_t v8 = v1 + 0x90;
    *(uint64_t*)v8 = v4;
    uint64_t v9 = v1 + 8;
    *(uint128_t*)v9 = v5;
    uint64_t v10 = v1 - 0x368;
    *(uint64_t*)v10 = v7;
    uint64_t v11 = *(uint64_t*)(sub_462022(v4) /* arguments inferred */ + 0x28);
    uint64_t v12 = v1 - 0x2a0;
    *(uint64_t*)v12 = v11;
    uint64_t v13 = *(uint64_t*)v10;
    uint64_t v14 = runtime_makeslice(&g_5563c0, 0, v11) /* arguments inferred */;
    uint64_t v15 = v1 - 0x150;
    *(uint64_t*)v15 = 1;
    *(uint64_t*)v10 = v13;
    uint64_t v16 = sub_462370(v14) /* arguments inferred */;
    struct s_520c20_1 *v17 = (struct s_520c20_1 *)*(uint64_t*)v8;
    uint64_t v18 = v17->field_8;
    *(uint64_t*)(v1 - 0x148) = v17->field_0;
    *(uint64_t*)(v1 - 0x140) = v18;
    uint64_t v19 = v17->field_18;
    *(uint64_t*)(v1 - 0x138) = v17->field_10;
    *(uint64_t*)(v1 - 0x130) = v19;
    *(uint64_t*)(v1 - 0x128) = v17->field_40;
    uint64_t v20 = v17->field_50;
    *(uint64_t*)(v1 - 0x120) = v17->field_48;
    *(uint64_t*)(v1 - 0x118) = v20;
    uint64_t v21 = v1 - 0x110;
    *(uint64_t*)v21 = v16;
    uint64_t v22 = v1 - 0x108;
    *(uint64_t*)v22 = 0;
    uint64_t v23 = v1 - 0x100;
    *(uint64_t*)v23 = *(uint64_t*)v12;
    uint64_t v24 = v1 - 0x1b0;
    uint64_t v25 = v1 - 0x1d0;
    uint64_t v26 = v17->field_38;
    *(uint64_t*)v10 = *(uint64_t*)v10;
    sub_46202b(v16, v26) /* arguments inferred */;
    uint64_t v27 = *(uint64_t*)v10;
    runtime_mapiterinit(&g_53dd40) /* arguments inferred */;
    while (true) {
        struct s_520c20_2 *v28 = (struct s_520c20_2 *)*(uint64_t*)v24;
        if (v28 == 0) break;
        struct s_520c20_3 *v29 = (struct s_520c20_3 *)*(uint64_t*)(v1 - 0x1a8);
        uint64_t v31;
        uint64_t v32;
        uint64_t v33;
        v30 = runtime_concatstring3(0, v28->field_0, v28->field_8, &g_55d7b7, 1, v29->field_0, v29->field_8, v29, &rbx=v34, &r8=v31, &r9=v32, &r10=v33) /* arguments inferred */;
        uint64_t v35 = v1 - 0xf0;
        v36 = *(uint64_t*)v35;
        uint64_t v37 = v1 - 0xf8;
        v38 = *(uint64_t*)v37;
        uint64_t v39 = v1 - 0xe8;
        uint64_t v40 = v36 + 1;
        if (*(uint64_t*)v39 < v40) {
            uint64_t v41 = v1 - 0x248;
            *(uint64_t*)v41 = v30;
            *(uint64_t*)v12 = v34;
            uint64_t v42;
            v38 = runtime_growslice(&g_537260, v38, v36, *(uint64_t*)v39, v40, /*?*/ v31, /*?*/ v32, /*?*/ v33, &rbx=v36, &rcx=v42) /* arguments inferred */;
            *(uint64_t*)v39 = v42;
            *(uint64_t*)v37 = v38;
            v30 = *(uint64_t*)v41;
            v34 = *(uint64_t*)v12;
        }
        *(uint64_t*)v35 = v36 + 1;
        uint64_t v43 = v38 + (v36 << 4);
        *(uint64_t*)(v43 + 8) = v34;
        if (g_6bb370 != 0) {
            runtime_gcWriteBarrier(v30) /* arguments inferred */;
        } else {
            *(uint64_t*)v43 = v30;
        }
        runtime_mapiternext(v24) /* arguments inferred */;
    }
    uint64_t v44 = g_666418;
    uint64_t v45 = g_666410;
    if (v44 != 0) {
        uint64_t v46 = v1 - 0x2f8;
        *(uint64_t*)v46 = v44;
        v47 = 0;
        while (true) {
            v48 = *(uint64_t*)(v45 + 8);
            v49 = *(uint64_t*)(v45 + 0x10);
            v50 = *(uint64_t*)(v45 + 0x18);
            uint32_t v51 = *(uint32_t*)v45;
            v52 = v51;
            uint64_t v53 = v1 - 0xd8;
            v54 = *(uint64_t*)v53;
            uint64_t v55 = v54 + 1;
            uint64_t v56 = v1 - 0xe0;
            v57 = *(uint64_t*)v56;
            uint64_t v58 = v1 - 0xd0;
            if (*(uint64_t*)v58 < v55) {
                *(uint64_t*)v12 = v47;
                uint64_t v59 = v1 - 0x278;
                *(uint64_t*)v59 = v45;
                uint64_t v60 = v1 - 0x2a8;
                *(uint64_t*)v60 = v49;
                uint64_t v61 = v1 - 0x248;
                *(uint64_t*)v61 = v48;
                uint64_t v62 = v1 - 0x2b0;
                *(uint64_t*)v62 = v50;
                uint64_t v63 = v1 - 0x2fc;
                *(uint32_t*)v63 = v51;
                uint64_t v64;
                v57 = runtime_growslice(&g_54a3c0, v57, v54, *(uint64_t*)v58, v55, v45, v48, v49, v50, &rbx=v54, &rcx=v64) /* arguments inferred */;
                *(uint64_t*)v58 = v64;
                *(uint64_t*)v56 = v57;
                v44 = *(uint64_t*)v46;
                v45 = *(uint64_t*)v59;
                v48 = *(uint64_t*)v61;
                v49 = *(uint64_t*)v60;
                v50 = *(uint64_t*)v62;
                v52 = *(uint32_t*)v63;
                v47 = *(uint64_t*)v12;
            }
            *(uint64_t*)v53 = v54 + 1;
            uint64_t v65 = v54 << 5;
            uint64_t *v66 = (uint64_t *)(v57 + v65);
            *(uint32_t*)v66 = v52;
            v66[2] = v49;
            v66[3] = v50;
            if (g_6bb370 != 0) {
                v47 = runtime_gcWriteBarrierR9(v47, v57, v65, v66 + 1 /* 8 bytes */, &r8=v45) /* arguments inferred */;
                v44 = unknown_rdx_521643;
            } else {
                v66[1] = v48;
            }
            v47 = v47 + 1;
            if ((int64_t)v44 <= (int64_t)v47) break;
            v45 = v45 + 0x20;
        }
    }
    uint64_t v67 = *(uint64_t*)v8;
    uint64_t v68 = *(uint64_t*)(v67 + 0x28);
    uint64_t v69 = *(uint64_t*)(v67 + 0x20);
    if (v68 == 0) {
        *(uint64_t*)v9 = *(uint64_t*)v15;
        *(uint64_t*)v10 = v27;
        sub_462370(*(uint64_t*)v15) /* arguments inferred */;
        return;
    }
    *(uint64_t*)v12 = v68;
    uint64_t v70 = 0;
    while (true) {
        uint64_t v71 = v1 - 0x2d0;
        *(uint64_t*)v71 = v70;
        uint64_t v72 = v1 - 0x250;
        *(uint64_t*)v72 = v69;
        uint64_t v73 = v1 - 0x200;
        *(uint64_t*)v10 = v27;
        uint64_t v74 = sub_46239a(v67, v70, v68, v73, v69) /* arguments inferred */;
        uint64_t v75 = *(uint64_t*)v10;
        uint64_t v76 = runtime_makemap_small(v74) /* arguments inferred */;
        uint64_t v77 = v1 - 0x288;
        *(uint64_t*)v77 = v76;
        *(uint64_t*)v10 = v75;
        sub_46239a(v76) /* arguments inferred */;
        uint64_t v78 = *(uint64_t*)v10;
        uint64_t v80;
        v79 = main_svcEnv(*(uint64_t*)v8, &rbx=v80) /* arguments inferred */;
        if (v80 != 0) {
            uint64_t v81 = v1 - 0x2a8;
            *(uint64_t*)v81 = v80;
            v82 = 0;
            while (true) {
                uint64_t v83 = v1 - 0x2b0;
                *(uint64_t*)v83 = v82;
                uint64_t v84 = v1 - 0x270;
                *(uint64_t*)v84 = v79;
                uint64_t v85 = *(uint64_t*)(v79 + 8);
                uint64_t v86 = v1 - 0x2e0;
                *(uint64_t*)v86 = v85;
                uint64_t v87 = *(uint64_t*)v79;
                uint64_t v88 = v1 - 0x290;
                *(uint64_t*)v88 = v87;
                v79 = strings_Index(v87, v85, &g_55d7b7, 1) /* arguments inferred */;
                if ((int64_t)v79 > 0) {
                    if (v79 > *(uint64_t*)v86) {
                        runtime_panicSliceAlen(v79) /* arguments inferred */;
                        __no_fallthrough(); /* inferred after call */
                    }
                    uint64_t v89 = v79 + 1;
                    if (*(uint64_t*)v86 < v89) {
                        runtime_panicSliceB(v89) /* arguments inferred */;
                        __no_fallthrough(); /* inferred after call */
                    }
                    *(uint64_t*)v6 = v79;
                    uint64_t v90 = v1 - 0x2b8;
                    *(uint64_t*)v90 = v89;
                    v79 = runtime_mapassign_faststr(&g_53dd40, *(uint64_t*)v77, *(uint64_t*)v88, v79, v89) /* arguments inferred */;
                    uint64_t v91 = *(uint64_t*)v86 - *(uint64_t*)v6 - 1;
                    *(uint64_t*)(v79 + 8) = v91;
                    uint64_t v92 = *(uint64_t*)v88 + (*(uint64_t*)v90 & (uint64_t)((int64_t)(0 - v91) >> 63));
                    if (g_6bb370 != 0) {
                        v79 = runtime_gcWriteBarrierDX(v79) /* arguments inferred */;
                    } else {
                        *(uint64_t*)v79 = v92;
                    }
                }
                v82 = *(uint64_t*)v83 + 1;
                if ((int64_t)*(uint64_t*)v81 <= (int64_t)v82) break;
                v79 = *(uint64_t*)v84 + 0x10;
            }
        }
        *(uint64_t*)v10 = v78;
        sub_46239a(v79) /* arguments inferred */;
        uint64_t v93 = *(uint64_t*)v10;
        uint64_t v96;
        uint64_t v95;
        uint64_t v94 = main_svcNeeds(*(uint64_t*)v8, &rbx=v96, &rcx=v95) /* arguments inferred */;
        uint64_t v97 = v1 - 0x248;
        *(uint64_t*)v97 = v94;
        uint64_t v98 = v1 - 0x2f0;
        *(uint64_t*)v98 = v96;
        uint64_t v99 = v1 - 0x2e8;
        *(uint64_t*)v99 = v95;
        uint64_t v100 = v1 - 0x280;
        *(uint64_t*)v100 = *(uint64_t*)(v1 - 0x1e0);
        uint64_t v101 = v1 - 0x2c8;
        *(uint64_t*)v101 = *(uint64_t*)(v1 - 0x1d8);
        uint64_t v102 = v1 - 0x2c0;
        *(uint64_t*)v102 = *(uint64_t*)v25;
        uint64_t v103 = v1 - 0x1c8;
        uint64_t v105;
        uint64_t v104 = tx2_internal_cluster_Kind_String(*(uint8_t*)v103, &rbx=v105) /* arguments inferred */;
        uint64_t v106 = v1 - 0x258;
        *(uint64_t*)v106 = v104;
        uint64_t v107 = v1 - 0x2a8;
        *(uint64_t*)v107 = v105;
        uint64_t v108 = v1 - 0x220;
        *(uint128_t*)v108 = unknown_xmm15_520ff8;
        uint64_t v109 = v1 - 0x210;
        *(uint128_t*)v109 = unknown_xmm15_520ff8;
        struct s_520c20_4 *v110 = (struct s_520c20_4 *)*(uint64_t*)v8;
        uint64_t v111 = v110->field_8;
        *(uint64_t*)v108 = v110->field_0;
        *(uint64_t*)(v1 - 0x218) = v111;
        uint64_t v112 = v1 - 0x1f0;
        uint64_t v113 = v1 - 0x1e8;
        *(uint64_t*)v109 = *(uint64_t*)v112;
        *(uint64_t*)(v1 - 0x208) = *(uint64_t*)v113;
        uint64_t v115;
        uint64_t v114 = path_filepath_Join(v108, 2, 2, &rbx=v115) /* arguments inferred */;
        uint64_t v116 = v1 - 0x260;
        *(uint64_t*)v116 = v114;
        uint64_t v117 = v1 - 0x2b0;
        *(uint64_t*)v117 = v115;
        uint64_t v118 = v1 - 0x240;
        *(uint128_t*)v118 = unknown_xmm15_52106e;
        uint64_t v119 = v1 - 0x230;
        *(uint128_t*)v119 = unknown_xmm15_52106e;
        struct s_520c20_5 *v120 = (struct s_520c20_5 *)*(uint64_t*)v8;
        uint64_t v121 = v120->field_8;
        *(uint64_t*)v118 = v120->field_0;
        *(uint64_t*)(v1 - 0x238) = v121;
        *(uint64_t*)v119 = (uint64_t)&g_55db34;
        *(uint64_t*)(v1 - 0x228) = 3;
        uint64_t v123;
        uint64_t v122 = path_filepath_Join(v118, 2, 2, &rbx=v123) /* arguments inferred */;
        uint64_t v124 = v1 - 0x268;
        *(uint64_t*)v124 = v122;
        uint64_t v125 = v1 - 0x2b8;
        *(uint64_t*)v125 = v123;
        bool v126 = *(uint64_t*)v100 != 0;
        *(uint64_t*)v102 = v126 ? *(uint64_t*)v102 : 0;
        *(uint64_t*)v101 = v126 ? *(uint64_t*)v101 : 0;
        *(uint64_t*)v100 = v126 ? *(uint64_t*)v100 : (uint64_t)&g_6bac70;
        bool v127 = *(uint64_t*)v97 != 0;
        *(uint64_t*)v99 = v127 ? *(uint64_t*)v99 : 0;
        *(uint64_t*)v98 = v127 ? *(uint64_t*)v98 : 0;
        uint64_t v128 = v1 - 0x298;
        *(uint64_t*)v128 = v127 ? *(uint64_t*)v97 : (uint64_t)&g_6bac70;
        uint8_t v129 = *(uint8_t*)v103;
        v130 = (v129 == 5) ? 0 : ((uint64_t)v129 & 0xffffffffffffff00) | (v129 != 0xa);
        uint64_t v131 = v1 - 0x2fd;
        *(uint8_t*)v131 = v130;
        *(uint64_t*)v10 = v93;
        uint64_t v132 = sub_46239a(v122) /* arguments inferred */;
        uint64_t v133 = *(uint64_t*)v10;
        uint64_t v134 = main_svcHealthTCP(v132) /* arguments inferred */;
        uint64_t v135 = v1 - 0xc8;
        *(uint64_t*)v10 = v133;
        uint64_t v137;
        uint64_t v136 = sub_46200b(v134, &rbx=v137) /* arguments inferred */;
        v27 = *(uint64_t*)v10;
        v138 = *(uint64_t*)v71;
        *(uint64_t*)v135 = v138;
        *(uint64_t*)(v1 - 0xc0) = *(uint64_t*)v73;
        *(uint64_t*)(v1 - 0xb8) = *(uint64_t*)(v1 - 0x1f8);
        *(uint64_t*)(v1 - 0xb0) = *(uint64_t*)v106;
        *(uint64_t*)(v1 - 0xa8) = *(uint64_t*)v107;
        *(uint32_t*)(v1 - 0xa0) = *(uint32_t*)(v1 - 0x1c4);
        *(uint64_t*)(v1 - 0x98) = *(uint64_t*)(v1 - 0x1c0);
        *(uint64_t*)(v1 - 0x90) = *(uint64_t*)(v1 - 0x1b8);
        *(uint64_t*)(v1 - 0x88) = *(uint64_t*)v112;
        *(uint64_t*)(v1 - 0x80) = *(uint64_t*)v113;
        *(uint64_t*)(v1 - 0x78) = *(uint64_t*)v116;
        *(uint64_t*)(v1 - 0x70) = *(uint64_t*)v117;
        *(uint64_t*)(v1 - 0x68) = *(uint64_t*)v100;
        *(uint64_t*)(v1 - 0x60) = *(uint64_t*)v101;
        *(uint64_t*)(v1 - 0x58) = *(uint64_t*)v102;
        *(uint64_t*)(v1 - 0x50) = *(uint64_t*)v124;
        *(uint64_t*)(v1 - 0x48) = *(uint64_t*)v125;
        *(uint64_t*)(v1 - 0x40) = *(uint64_t*)v77;
        *(uint64_t*)(v1 - 0x38) = *(uint64_t*)v128;
        *(uint64_t*)(v1 - 0x30) = *(uint64_t*)v98;
        *(uint64_t*)(v1 - 0x28) = *(uint64_t*)v99;
        *(uint8_t*)(v1 - 0x20) = *(uint8_t*)v131;
        *(uint64_t*)(v1 - 0x18) = v136;
        *(uint64_t*)(v1 - 0x10) = v137;
        v139 = *(uint64_t*)v22;
        uint64_t v140 = v139 + 1;
        v141 = *(uint64_t*)v21;
        if (*(uint64_t*)v23 < v140) {
            uint64_t v142;
            v141 = runtime_growslice(&g_5563c0, v141, v139, *(uint64_t*)v23, v140, *(uint64_t*)v113, &rbx=v139, &rcx=v142) /* arguments inferred */;
            *(uint64_t*)v23 = v142;
            *(uint64_t*)v21 = v141;
            v138 = *(uint64_t*)v71;
        }
        *(uint64_t*)v22 = v139 + 1;
        uint64_t v143 = v141 + ((v139 + v139 * 2) << 6);
        if (g_6bb370 != 0) {
            runtime_typedmemmove(&g_5563c0, v143, v135, v143) /* arguments inferred */;
            v138 = *(uint64_t*)v71;
        } else {
            *(uint64_t*)v10 = v27;
            sub_462338(/* unknown arguments */);
            v27 = *(uint64_t*)v10;
        }
        v67 = v138 + 1;
        v68 = *(uint64_t*)v12;
        if ((int64_t)v68 <= (int64_t)v67) {
            *(uint64_t*)v9 = *(uint64_t*)v15;
            *(uint64_t*)v10 = v27;
            sub_462370(*(uint64_t*)v15) /* arguments inferred */;
            return;
        }
        v69 = *(uint64_t*)v72 + 0x50;
        v70 = v67;
    }
}
