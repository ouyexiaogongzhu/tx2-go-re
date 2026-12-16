struct s_8c40a0_1 {
    struct s_8c40a0_2 *field_0;
    uint64_t field_8;
    uint8_t pad_10[0xa0];
    uint64_t field_b0;
    uint64_t field_b8;
};
struct s_8c40a0_2 {
    uint16_t field_0;
    uint8_t field_2;
};
struct s_8c40a0_3 {
    uint8_t pad_0[0xb0];
    uint64_t field_b0;
    uint64_t field_b8;
};
// assumes: go_internal_amd64 at 63 calls with inferred arguments
uint64_t main___queryServer__handle(uint64_t rax, uint64_t rbx, uint64_t rcx, struct s_8c40a0_1 *rdi) {
    extern uint8_t g_de82fe;
    extern uint32_t g_de8f20;
    extern uint64_t g_d7c0a0, g_d7c0a8, g_d8ff70;
    uint64_t v8, v15, v16, v65, v66, v67, v68, v69, v71, v84, v102, v104, v105;
    uint128_t *v70;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rcx;
    uint64_t v5 = rbx;
    struct s_8c40a0_1 *v6 = rdi;
    uint64_t v7 = rax;
    while (true) {
        v8 = v1 - 0x278;
        if (v8 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v7;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v4;
        *(uint64_t*)(v1 + 0x20) = (uint64_t)v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v7 = *(uint64_t*)(unknown_rsp_8c4dda + 8);
        v5 = *(uint64_t*)(unknown_rsp_8c4dda + 0x10);
        v4 = *(uint64_t*)(unknown_rsp_8c4dda + 0x18);
        v6 = (struct s_8c40a0_1 *)*(uint64_t*)(unknown_rsp_8c4dda + 0x20);
        v1 = unknown_rsp_8c4dda;
        v2 = unknown_r14_8c4dda;
        v3 = unknown_rbp_8c4dda;
    }
    uint64_t v9 = v1 - 8;
    *(uint64_t*)v9 = v3;
    uint64_t v10 = v1 + 0x18;
    *(uint64_t*)v10 = v4;
    uint64_t v11 = v1 + 0x10;
    *(uint64_t*)v11 = v5;
    struct s_8c40a0_2 *v12 = v6->field_0;
    if (v6->field_8 == 3 && v12->field_0 == 0x4547 && v12->field_2 == 0x54) {
        uint64_t v13 = v1 + 8;
        *(uint64_t*)v13 = v7;
        uint64_t v14 = v1 + 0x20;
        *(uint64_t*)v14 = (uint64_t)v6;
        uint64_t v17;
        v16 = net_SplitHostPort(v6->field_b0, v6->field_b8, v4, v6, &rbx=v15, &rsi=v17) /* arguments inferred */;
        if (v17 != 0) {
            struct s_8c40a0_3 *v18 = (struct s_8c40a0_3 *)*(uint64_t*)v14;
            v16 = v18->field_b0;
            v15 = v18->field_b8;
        }
        uint64_t v19 = v1 - 0x2a8;
        *(uint64_t*)v19 = v15;
        uint64_t v20 = v1 - 0x250;
        *(uint64_t*)v20 = v16;
        uint64_t *v21 = *(uint64_t **)v13;
        uint64_t v22 = main___queryServer__allow(v21, v21[5], v16) /* arguments inferred */;
        if ((uint8_t)v22 == 0) {
            uint64_t v23 = runtime_makemap_small(v22) /* arguments inferred */;
            uint64_t v24 = v1 - 0x218;
            *(uint64_t*)v24 = v23;
            uint64_t *v25 = (uint64_t *)runtime_mapassign_faststr(0x8fa040, v23, 0x9491a7, 2) /* arguments inferred */;
            *v25 = 0x8e7280;
            if (g_de8f20 != 0) {
                runtime_gcWriteBarrierDX(v25) /* arguments inferred */;
            } else {
                v25[1] = 0xd53d60;
            }
            uint64_t *v26 = (uint64_t *)runtime_mapassign_faststr(0x8fa040, *(uint64_t*)v24, 0x949572, 3) /* arguments inferred */;
            *v26 = 0x8e9340;
            if (g_de8f20 != 0) {
                runtime_gcWriteBarrierDX(v26) /* arguments inferred */;
            } else {
                v26[1] = 0xa7cf10;
            }
            return main_writeQueryJSON(*(uint64_t*)v11, *(uint64_t*)v10, 0x1ad, 0x8fa040, *(uint64_t*)v24) /* arguments inferred */;
        }
        if ((uint8_t)main___queryServer__authOKWith(*(uint64_t*)v13, *(uint64_t*)v14, 0, 0) /* arguments inferred */ == 0) {
            uint64_t *v27 = *(uint64_t **)v13;
            main___queryServer__note(v27, v27[5], *(uint64_t*)v20, *(uint64_t*)v19) /* arguments inferred */;
            uint64_t v28 = v1 - 0x1d8;
            *(uint128_t*)v28 = unknown_xmm15_8c4620;
            uint64_t v29 = runtime_convTstring(*(uint64_t*)v20, *(uint64_t*)v19) /* arguments inferred */;
            *(uint64_t*)v28 = 0x8e9340;
            *(uint64_t*)(v1 - 0x1d0) = v29;
            uint64_t v30 = fmt_Fprintf(0xa7e520, g_d8ff70, 0x96d4a5, 0x37, v28, 1, 1) /* arguments inferred */;
            uint64_t v31 = runtime_makemap_small(v30) /* arguments inferred */;
            uint64_t v32 = v1 - 0x210;
            *(uint64_t*)v32 = v31;
            uint64_t *v33 = (uint64_t *)runtime_mapassign_faststr(0x8fa040, v31, 0x9491a7, 2) /* arguments inferred */;
            *v33 = 0x8e7280;
            if (g_de8f20 != 0) {
                runtime_gcWriteBarrierDX(v33) /* arguments inferred */;
            } else {
                v33[1] = 0xd53d60;
            }
            uint64_t *v34 = (uint64_t *)runtime_mapassign_faststr(0x8fa040, *(uint64_t*)v32, 0x949572, 3) /* arguments inferred */;
            *v34 = 0x8e9340;
            if (g_de8f20 != 0) {
                runtime_gcWriteBarrierDX(v34) /* arguments inferred */;
            } else {
                v34[1] = 0xa7cf20;
            }
            return main_writeQueryJSON(*(uint64_t*)v11, *(uint64_t*)v10, 0x191, 0x8fa040, *(uint64_t*)v32) /* arguments inferred */;
        }
        uint64_t *v35 = *(uint64_t **)v13;
        if ((uint8_t)main___queryServer__allow(v35, v35[6], *(uint64_t*)v20, *(uint64_t*)v19, 0x3c) /* arguments inferred */ == 0) {
            uint64_t v36 = v1 - 0x1e8;
            *(uint128_t*)v36 = unknown_xmm15_8c428c;
            uint64_t v37 = runtime_convTstring(*(uint64_t*)v20, *(uint64_t*)v19) /* arguments inferred */;
            *(uint64_t*)v36 = (uint64_t)&g_8e9340;
            *(uint64_t*)(v1 - 0x1e0) = v37;
            uint64_t v38 = fmt_Fprintf(&g_a7e520, g_d8ff70, &g_96c7fd, 0x34, v36, 1, 1) /* arguments inferred */;
            uint64_t v39 = runtime_makemap_small(v38) /* arguments inferred */;
            uint64_t v40 = v1 - 0x208;
            *(uint64_t*)v40 = v39;
            uint64_t *v41 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, v39, &g_9491a7, 2) /* arguments inferred */;
            *v41 = (uint64_t)&g_8e7280;
            if (g_de8f20 != 0) {
                runtime_gcWriteBarrierDX(v41) /* arguments inferred */;
            } else {
                v41[1] = (uint64_t)&g_d53d60;
            }
            uint64_t v42 = v1 - 0x1c8;
            *(uint128_t*)v42 = unknown_xmm15_8c44cf;
            *(uint64_t*)v42 = (uint64_t)&g_8e8a80;
            *(uint64_t*)(v1 - 0x1c0) = (uint64_t)&g_a7c940;
            uint64_t v43 = fmt_Sprint(v42, 1, 1) /* arguments inferred */;
            uint64_t v44 = runtime_concatstring3(0, &g_965da0, 0x22, v43) /* arguments inferred */;
            uint64_t v45 = runtime_convTstring(v44) /* arguments inferred */;
            uint64_t v46 = v1 - 0x200;
            *(uint64_t*)v46 = v45;
            uint64_t *v47 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, *(uint64_t*)v40, &g_949572, 3) /* arguments inferred */;
            *v47 = 0x8e9340;
            if (g_de8f20 != 0) {
                runtime_gcWriteBarrierDX(v47) /* arguments inferred */;
            } else {
                v47[1] = *(uint64_t*)v46;
            }
            return main_writeQueryJSON(*(uint64_t*)v11, *(uint64_t*)v10, 0x1ad, 0x8fa040, *(uint64_t*)v40) /* arguments inferred */;
        }
        uint64_t *v48 = *(uint64_t **)v13;
        main___queryServer__note(v48, v48[6], *(uint64_t*)v20, *(uint64_t*)v19) /* arguments inferred */;
        uint64_t v49;
        uint64_t v50;
        uint64_t v52;
        uint64_t v51 = tx2_internal_store___Db__ListActCodes(*(uint64_t*)(*(uint64_t*)(*(uint64_t*)v13) + 0x10), 0, 0, &rbx=v49, &rdi=v50, &rsi=v52) /* arguments inferred */;
        if (v50 != 0) {
            uint64_t v53 = v1 - 0x288;
            *(uint64_t*)v53 = v50;
            uint64_t v54 = v1 - 0x238;
            *(uint64_t*)v54 = v52;
            uint64_t v55 = runtime_makemap_small(v51) /* arguments inferred */;
            uint64_t v56 = v1 - 0x1f8;
            *(uint64_t*)v56 = v55;
            uint64_t *v57 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, v55, &g_9491a7, 2) /* arguments inferred */;
            *v57 = (uint64_t)&g_8e7280;
            if (g_de8f20 != 0) {
                runtime_gcWriteBarrierCX(v57) /* arguments inferred */;
            } else {
                v57[1] = (uint64_t)&g_d53d60;
            }
            uint64_t v58 = ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v53 + 0x18))(*(uint64_t*)v54) /* arguments inferred */;
            uint64_t v59 = runtime_concatstring2(0, &g_955897, 0x12, v58) /* arguments inferred */;
            uint64_t v60 = runtime_convTstring(v59) /* arguments inferred */;
            uint64_t v61 = v1 - 0x200;
            *(uint64_t*)v61 = v60;
            uint64_t *v62 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, *(uint64_t*)v56, &g_949572, 3) /* arguments inferred */;
            *v62 = (uint64_t)&g_8e9340;
            if (g_de8f20 != 0) {
                runtime_gcWriteBarrierDX(v62) /* arguments inferred */;
            } else {
                v62[1] = *(uint64_t*)v61;
            }
            return main_writeQueryJSON(*(uint64_t*)v11, *(uint64_t*)v10, 0x1f4, &g_8fa040, *(uint64_t*)v56) /* arguments inferred */;
        }
        uint64_t v63 = v1 - 0x298;
        *(uint64_t*)v63 = v49;
        uint64_t v64 = v1 - 0x248;
        *(uint64_t*)v64 = v51;
        v65 = runtime_makeslice(&g_92eec0, 0, /*?*/ v49) /* arguments inferred */;
        v66 = *(uint64_t*)v63;
        if (v66 == 0) {
            v67 = 0;
            v68 = 0;
            v69 = v66;
        } else {
            v70 = *(uint128_t **)v64;
            v71 = 0;
            v68 = 0;
            v69 = v66;
            v67 = 0;
            while (true) {
                uint64_t v72 = v1 - 0x260;
                *(uint64_t*)v72 = v71;
                uint64_t v73 = v1 - 0x220;
                *(uint64_t*)v73 = (uint64_t)v70;
                uint64_t v74 = v1 - 0x108;
                *(uint128_t*)v74 = *v70;
                uint64_t v75 = v1 - 0xf8;
                *(uint128_t*)v75 = v70[1];
                uint64_t v76 = v1 - 0xe8;
                *(uint128_t*)v76 = v70[2];
                uint64_t v77 = v1 - 0xd8;
                *(uint128_t*)v77 = v70[3];
                *(uint128_t*)(v1 - 0x148) = *(uint128_t*)v74;
                *(uint128_t*)(v1 - 0x138) = *(uint128_t*)v75;
                *(uint128_t*)(v1 - 0x128) = *(uint128_t*)v76;
                *(uint128_t*)(v1 - 0x118) = *(uint128_t*)v77;
                *(uint128_t*)(v1 - 0x188) = *(uint128_t*)v74;
                *(uint128_t*)(v1 - 0x178) = *(uint128_t*)v75;
                *(uint128_t*)(v1 - 0x168) = *(uint128_t*)v76;
                *(uint128_t*)(v1 - 0x158) = *(uint128_t*)v77;
                uint64_t v78 = v1 - 0xc8;
                *(uint128_t*)v78 = unknown_xmm15_8c42ed;
                uint64_t v79 = v1 - 0xc0;
                *(uint128_t*)v79 = unknown_xmm15_8c42ed;
                uint64_t v80 = v1 - 0xb0;
                *(uint128_t*)v80 = unknown_xmm15_8c42ed;
                uint64_t v81 = v1 - 0xa0;
                *(uint128_t*)v81 = unknown_xmm15_8c42ed;
                uint64_t v82 = v1 - 0x90;
                *(uint128_t*)v82 = unknown_xmm15_8c42ed;
                *(uint64_t*)v78 = *(uint64_t*)v74;
                *(uint64_t*)v79 = *(uint64_t*)(v1 - 0x100);
                *(uint8_t*)(v1 - 0xb8) = (int64_t)*(uint64_t*)(v1 - 0x160) > 0;
                *(uint64_t*)v80 = *(uint64_t*)v77;
                *(uint64_t*)(v1 - 0xa8) = *(uint64_t*)(v1 - 0xd0);
                *(uint64_t*)v81 = *(uint64_t*)v75;
                *(uint64_t*)(v1 - 0x98) = *(uint64_t*)(v1 - 0xf0);
                *(uint64_t*)v82 = *(uint64_t*)v76;
                *(uint64_t*)(v1 - 0x88) = *(uint64_t*)(v1 - 0xe0);
                v68 = (int64_t)*(uint64_t*)(v1 - 0x120) > 0 ? v68 + 1 : v68;
                uint64_t v83 = v1 - 0x2a0;
                *(uint64_t*)v83 = v68;
                v84 = v67 + 1;
                if (v69 < v84) {
                    uint64_t v85 = v1 - 0x280;
                    *(uint64_t*)v85 = v67;
                    uint64_t v86;
                    v65 = runtime_growslice(&g_92eec0, v65, v67, &rbx=v86, &rcx=v69) /* arguments inferred */;
                    v84 = v86 + 1;
                    v71 = *(uint64_t*)v72;
                    v67 = *(uint64_t*)v85;
                    v68 = *(uint64_t*)v83;
                    v70 = *(uint128_t **)v73;
                    v66 = *(uint64_t*)v63;
                }
                uint64_t v87 = v67 + v67 * 8;
                uint64_t v88 = v65 + v87 * 8;
                if (g_de8f20 != 0) {
                    uint64_t v89 = v1 - 0x230;
                    *(uint64_t*)v89 = v65;
                    uint64_t v90 = v1 - 0x268;
                    *(uint64_t*)v90 = v84;
                    *(uint64_t*)v8 = v69;
                    runtime_typedmemmove(&g_92eec0, v88, v78, v68, v67, v70, v84, v87, v88) /* arguments inferred */;
                    v65 = *(uint64_t*)v89;
                    v66 = *(uint64_t*)v63;
                    v69 = *(uint64_t*)v8;
                    v71 = *(uint64_t*)v72;
                    v68 = *(uint64_t*)v83;
                    v70 = *(uint128_t **)v73;
                    v67 = *(uint64_t*)v90;
                } else {
                    *(uint64_t*)v88 = *(uint64_t*)v78;
                    *(uint128_t*)(v88 + 8) = *(uint128_t*)v79;
                    *(uint128_t*)(v88 + 0x18) = *(uint128_t*)v80;
                    *(uint128_t*)(v88 + 0x28) = *(uint128_t*)v81;
                    *(uint128_t*)(v88 + 0x38) = *(uint128_t*)v82;
                    v67 = v84;
                }
                v71 = v71 + 1;
                if ((int64_t)v66 <= (int64_t)v71) break;
                v70 = v70 + 4 /* 0x40 bytes */;
            }
        }
        *(uint64_t*)v8 = v69;
        uint64_t v91 = v1 - 0x280;
        *(uint64_t*)v91 = v67;
        uint64_t v92 = v1 - 0x230;
        *(uint64_t*)v92 = v65;
        uint64_t v93 = v1 - 0x2a0;
        *(uint64_t*)v93 = v68;
        uint64_t v94;
        uint64_t v95 = tx2_internal_store___Db__ActCodeBatchAt(*(uint64_t*)(*(uint64_t*)(*(uint64_t*)v13) + 0x10), v68, v67, &rbx=v94) /* arguments inferred */;
        uint64_t v96 = v1 - 0x228;
        *(uint64_t*)v96 = v95;
        uint64_t v97 = v1 - 0x270;
        *(uint64_t*)v97 = v94;
        uint64_t v98;
        uint64_t v99 = os_hostname(v95, /*?*/ v94, &rbx=v98) /* arguments inferred */;
        uint64_t v100 = v1 - 0x240;
        *(uint64_t*)v100 = v99;
        uint64_t v101 = v1 - 0x290;
        *(uint64_t*)v101 = v98;
        v102 = ((uint8_t)tx2_internal_config_actCodeForceOff(v99) /* arguments inferred */ == 0) ? g_de82fe : 0;
        uint64_t v103 = v1 - 0x2b1;
        *(uint8_t*)v103 = v102;
        if ((uint8_t)tx2_internal_config_actCodeForceOff(v102) /* arguments inferred */ == 0) {
            v104 = g_d7c0a0;
            v105 = g_d7c0a8;
        } else {
            v104 = (uint64_t)&g_95d113;
            v105 = 0x17;
        }
        uint64_t v106 = v1 - 0x2b0;
        *(uint64_t*)v106 = v105;
        uint64_t v107 = v1 - 0x258;
        *(uint64_t*)v107 = v104;
        uint64_t v108 = v1 - 0x1b8;
        *(uint128_t*)v108 = unknown_xmm15_8c48c0;
        uint64_t v109 = v1 - 0x1a8;
        *(uint128_t*)v109 = unknown_xmm15_8c48c0;
        uint64_t v110 = v1 - 0x198;
        *(uint128_t*)v110 = unknown_xmm15_8c48c0;
        uint64_t v111 = runtime_convT64(*(uint64_t*)v91) /* arguments inferred */;
        *(uint64_t*)v108 = (uint64_t)&g_8e8a80;
        *(uint64_t*)(v1 - 0x1b0) = v111;
        uint64_t v112 = *(uint64_t*)v91 - *(uint64_t*)v93;
        uint64_t v113 = v1 - 0x260;
        *(uint64_t*)v113 = v112;
        uint64_t v114 = runtime_convT64(v112) /* arguments inferred */;
        *(uint64_t*)v109 = (uint64_t)&g_8e8a80;
        *(uint64_t*)(v1 - 0x1a0) = v114;
        uint64_t v115 = runtime_convT64(*(uint64_t*)v93) /* arguments inferred */;
        *(uint64_t*)v110 = (uint64_t)&g_8e8a80;
        *(uint64_t*)(v1 - 0x190) = v115;
        uint64_t v116 = fmt_Sprintf(&g_965d5c, 0x22, v108, 3, 3) /* arguments inferred */;
        uint64_t v117 = v1 - 0x80;
        *(uint64_t*)v117 = 1;
        *(uint64_t*)(v1 - 0x308) = v9;
        uint64_t v118 = sub_4637be(v116) /* arguments inferred */;
        *(uint8_t*)(v1 - 0x7f) = *(uint8_t*)v103;
        *(uint64_t*)(v1 - 0x78) = *(uint64_t*)v107;
        *(uint64_t*)(v1 - 0x70) = *(uint64_t*)v106;
        *(uint64_t*)(v1 - 0x68) = *(uint64_t*)v113;
        *(uint64_t*)(v1 - 0x60) = *(uint64_t*)v93;
        *(uint64_t*)(v1 - 0x58) = *(uint64_t*)v91;
        *(uint64_t*)(v1 - 0x50) = *(uint64_t*)v96;
        *(uint64_t*)(v1 - 0x48) = *(uint64_t*)v97;
        *(uint64_t*)(v1 - 0x40) = *(uint64_t*)v100;
        *(uint64_t*)(v1 - 0x38) = *(uint64_t*)v101;
        *(uint64_t*)(v1 - 0x30) = *(uint64_t*)v92;
        *(uint64_t*)(v1 - 0x28) = *(uint64_t*)v91;
        *(uint64_t*)(v1 - 0x20) = *(uint64_t*)v8;
        uint64_t v119;
        uint64_t v120 = runtime_concatstring2(0, &g_9613a1, 0x1b, v118, &rbx=v119) /* arguments inferred */;
        *(uint64_t*)(v1 - 0x18) = v120;
        *(uint64_t*)(v1 - 0x10) = v119;
        uint64_t v121 = runtime_convT(&g_935e80, v117) /* arguments inferred */;
        return main_writeQueryJSON(*(uint64_t*)v11, *(uint64_t*)v10, 0xc8, &g_935e80, v121) /* arguments inferred */;
    }
    uint64_t v122 = runtime_makemap_small(v7, v5, v4, v6) /* arguments inferred */;
    uint64_t v123 = v1 - 0x1f0;
    *(uint64_t*)v123 = v122;
    uint64_t *v124 = (uint64_t *)runtime_mapassign_faststr(0x8fa040, v122, 0x9491a7, 2) /* arguments inferred */;
    *v124 = 0x8e7280;
    if (g_de8f20 != 0) {
        runtime_gcWriteBarrierDX(v124) /* arguments inferred */;
    } else {
        v124[1] = 0xd53d60;
    }
    uint64_t *v125 = (uint64_t *)runtime_mapassign_faststr(0x8fa040, *(uint64_t*)v123, 0x949572, 3) /* arguments inferred */;
    *v125 = 0x8e9340;
    if (g_de8f20 != 0) {
        runtime_gcWriteBarrierDX(v125) /* arguments inferred */;
    } else {
        v125[1] = 0xa7cef0;
    }
    return main_writeQueryJSON(*(uint64_t*)v11, *(uint64_t*)v10, 0x195, 0x8fa040, *(uint64_t*)v123) /* arguments inferred */;
}
