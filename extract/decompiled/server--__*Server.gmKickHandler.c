struct s_a13c00_1 {
    uint8_t pad_0[0x40];
    uint64_t field_40;
    uint64_t field_48;
};
struct s_a13c00_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_a13c00_3 {
    uint8_t pad_0[0x10];
    uint64_t field_10;
    uint8_t field_18;
};
// assumes: go_internal_amd64 at 75 calls with inferred arguments
uint64_t tx2_internal_server___Server__gmKickHandler(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8, uint64_t r9) {
    extern uint32_t g_19d7cc0;
    uint64_t v11, v30, v43, v44, v45, v46, v47, v48, v55, v56, v66, v84, v109;
    flags_t v110;
    uint64_t *v25;
    uint64_t *v65;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rcx;
    uint64_t v6 = rsi;
    uint64_t v7 = r8;
    uint64_t v8 = r9;
    uint64_t v9 = rdi;
    uint64_t v10 = rax;
    while (true) {
        v11 = v1 - 0xe8;
        if (v11 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v10;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v5;
        *(uint64_t*)(v1 + 0x20) = v9;
        *(uint64_t*)(v1 + 0x28) = v6;
        *(uint64_t*)(v1 + 0x30) = v7;
        *(uint64_t*)(v1 + 0x38) = v8;
        runtime_morestack_noctxt(/* unknown arguments */);
        v10 = *(uint64_t*)(unknown_rsp_a147d6 + 8);
        v4 = *(uint64_t*)(unknown_rsp_a147d6 + 0x10);
        v5 = *(uint64_t*)(unknown_rsp_a147d6 + 0x18);
        v9 = *(uint64_t*)(unknown_rsp_a147d6 + 0x20);
        v6 = *(uint64_t*)(unknown_rsp_a147d6 + 0x28);
        v7 = *(uint64_t*)(unknown_rsp_a147d6 + 0x30);
        v8 = *(uint64_t*)(unknown_rsp_a147d6 + 0x38);
        v1 = unknown_rsp_a147d6;
        v2 = unknown_r14_a147d6;
        v3 = unknown_rbp_a147d6;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 0x10) = v4;
    uint64_t v12 = v1 + 0x18;
    *(uint64_t*)v12 = v5;
    *(uint64_t*)(v1 + 0x28) = v6;
    *(uint64_t*)(v1 + 0x30) = v7;
    uint64_t v13 = v1 + 0x38;
    *(uint64_t*)v13 = v8;
    uint32_t *v14 = *(uint32_t **)v9;
    if (*(uint64_t*)(v9 + 8) == 4 && *v14 == 0x54534f50) {
        uint64_t v15 = v1 + 0x20;
        *(uint64_t*)v15 = v9;
        uint64_t v16 = v1 - 0x90;
        *(uint64_t*)v16 = v4;
        uint64_t v17 = v1 - 0x98;
        *(uint64_t*)v17 = v7;
        uint64_t v18 = v1 - 0xa0;
        *(uint64_t*)v18 = v6;
        uint64_t v19 = v1 + 8;
        *(uint64_t*)v19 = v10;
        *(uint64_t*)v12 = v5;
        uint64_t v20 = runtime_newobject(&g_c7de00, v4, v5, v9, v6, v7, v8) /* arguments inferred */;
        uint64_t v21 = v1 - 0x80;
        *(uint64_t*)v21 = v20;
        *(uint64_t*)v20 = 0;
        struct s_a13c00_1 *v22 = (struct s_a13c00_1 *)*(uint64_t*)v15;
        uint64_t v23 = v1 - 0xf8;
        *(uint64_t*)v23 = v22->field_48;
        uint64_t v24 = v1 - 0x120;
        *(uint64_t*)v24 = v22->field_40;
        v25 = (uint64_t *)runtime_newobject(&g_c970e0) /* arguments inferred */;
        *v25 = *(uint64_t*)v16;
        if (g_19d7cc0 != 0) {
            v25 = (uint64_t *)runtime_gcWriteBarrierCX(v25) /* arguments inferred */;
        } else {
            v25[1] = *(uint64_t*)v12;
        }
        v25[2] = *(uint64_t*)v24;
        if (g_19d7cc0 != 0) {
            v25 = (uint64_t *)runtime_gcWriteBarrierCX(v25) /* arguments inferred */;
        } else {
            v25[3] = *(uint64_t*)v23;
        }
        uint64_t v26 = v1 - 0xa8;
        *(uint64_t*)v26 = (uint64_t)v25;
        v25[4] = 0x4000;
        uint64_t v27;
        uint64_t v28 = runtime_convI2I(&g_c65060, &g_1013338, &rbx=v27) /* arguments inferred */;
        uint64_t v29 = v1 - 0xb0;
        *(uint64_t*)v29 = v28;
        v30 = runtime_newobject(&g_caeaa0, /*?*/ v27) /* arguments inferred */;
        *(uint64_t*)v30 = *(uint64_t*)v29;
        if (g_19d7cc0 != 0) {
            v30 = runtime_gcWriteBarrierDX(v30) /* arguments inferred */;
        } else {
            *(uint64_t*)(v30 + 8) = *(uint64_t*)v26;
        }
        uint64_t v31 = encoding_json___Decoder__Decode(v30, &g_c36500, *(uint64_t*)v21) /* arguments inferred */;
        if (v31 != 0) {
            uint64_t v32 = runtime_makemap_small(v31) /* arguments inferred */;
            uint64_t v33 = v1 - 0xb8;
            *(uint64_t*)v33 = v32;
            uint64_t *v34 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, v32, &g_cd08cc, 2) /* arguments inferred */;
            *v34 = (uint64_t)&g_c40d60;
            if (g_19d7cc0 != 0) {
                runtime_gcWriteBarrierDX(v34) /* arguments inferred */;
            } else {
                v34[1] = (uint64_t)&g_1401900;
            }
            uint64_t *v35 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v33, &g_cd0d42, 3) /* arguments inferred */;
            *v35 = (uint64_t)&g_c42c20;
            if (g_19d7cc0 != 0) {
                runtime_gcWriteBarrierSI(v35) /* arguments inferred */;
            } else {
                v35[1] = (uint64_t)&g_10110f0;
            }
            return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v13))(0x190, &g_c5a920, *(uint64_t*)v33) /* arguments inferred */;
        }
        struct s_a13c00_2 *v36 = (struct s_a13c00_2 *)*(uint64_t*)v21;
        uint64_t v37;
        uint64_t v38 = strings_TrimSpace(v36->field_0, v36->field_8, v36, &rbx=v37) /* arguments inferred */;
        uint64_t v39 = v1 - 0x100;
        *(uint64_t*)v39 = v38;
        uint64_t v40 = v1 - 0x138;
        *(uint64_t*)v40 = v37;
        struct s_a13c00_3 *v41 = (struct s_a13c00_3 *)*(uint64_t*)v21;
        uint8_t v42 = v41->field_18;
        if (v42 != 0) {
            v43 = *(uint64_t*)(*(uint64_t*)v17);
            v44 = ((uint64_t (*)())v43)(v43) /* arguments inferred */;
            v45 = v1 - 0x78;
            *(uint128_t*)v45 = unknown_xmm15_a140a8;
            v46 = runtime_convT64(v44) /* arguments inferred */;
            *(uint64_t*)v45 = (uint64_t)&g_c42360;
            *(uint64_t*)(v1 - 0x70) = v46;
            v48 = fmt_Sprintf(&g_d0fddb, 0x31, v45, 1, 1, &rbx=v47) /* arguments inferred */;
        } else {
            bool v49 = v37 != 0;
            if (!v49 && (int64_t)v41->field_10 <= 0) {
                uint64_t v50 = runtime_makemap_small(v38) /* arguments inferred */;
                uint64_t v51 = v1 - 0xc0;
                *(uint64_t*)v51 = v50;
                uint64_t *v52 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, v50, &g_cd08cc, 2) /* arguments inferred */;
                *v52 = (uint64_t)&g_c40d60;
                if (g_19d7cc0 != 0) {
                    runtime_gcWriteBarrierDX(v52) /* arguments inferred */;
                } else {
                    v52[1] = (uint64_t)&g_1401900;
                }
                uint64_t *v53 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v51, &g_cd0d42, 3) /* arguments inferred */;
                *v53 = (uint64_t)&g_c42c20;
                if (g_19d7cc0 != 0) {
                    runtime_gcWriteBarrierSI(v53) /* arguments inferred */;
                } else {
                    v53[1] = (uint64_t)&g_1011180;
                }
                return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v13))(0x190, &g_c5a920, *(uint64_t*)v51) /* arguments inferred */;
            }
            if (v42 == 0) {
                bool v54 = (int64_t)v41->field_10 <= 0;
                if (v54) {
                    v55 = v1 - 0x78;
                    *(uint128_t*)v55 = unknown_xmm15_a13f81;
                    v56 = runtime_convTstring(v38) /* arguments inferred */;
                    *(uint64_t*)v55 = (uint64_t)&g_c42c20;
                    *(uint64_t*)(v1 - 0x70) = v56;
                    v48 = fmt_Sprintf(&g_cf4941, 0x1b, v55, 1, 1, &rbx=v47) /* arguments inferred */;
                } else if (v49) {
                    uint64_t v57 = v1 - 0x68;
                    *(uint128_t*)v57 = unknown_xmm15_a13f81;
                    uint64_t v58 = v1 - 0x58;
                    *(uint128_t*)v58 = unknown_xmm15_a13f81;
                    uint64_t v59 = runtime_convTstring(v38) /* arguments inferred */;
                    *(uint64_t*)v57 = (uint64_t)&g_c42c20;
                    *(uint64_t*)(v1 - 0x60) = v59;
                    uint64_t v60 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v21 + 0x10)) /* arguments inferred */;
                    *(uint64_t*)v58 = (uint64_t)&g_c42420;
                    *(uint64_t*)(v1 - 0x50) = v60;
                    v48 = fmt_Sprintf(&g_d002ee, 0x23, v57, 2, 2, &rbx=v47) /* arguments inferred */;
                } else if (v54) {
                    v55 = v1 - 0x78;
                    *(uint128_t*)v55 = unknown_xmm15_a13f81;
                    v56 = runtime_convTstring(v38) /* arguments inferred */;
                    *(uint64_t*)v55 = (uint64_t)&g_c42c20;
                    *(uint64_t*)(v1 - 0x70) = v56;
                    v48 = fmt_Sprintf(&g_cf4941, 0x1b, v55, 1, 1, &rbx=v47) /* arguments inferred */;
                } else {
                    uint64_t v61 = v1 - 0x78;
                    *(uint128_t*)v61 = unknown_xmm15_a13f81;
                    uint64_t v62 = runtime_convT64(v41->field_10) /* arguments inferred */;
                    *(uint64_t*)v61 = (uint64_t)&g_c42420;
                    *(uint64_t*)(v1 - 0x70) = v62;
                    v48 = fmt_Sprintf(&g_cf1843, 0x19, v61, 1, 1, &rbx=v47) /* arguments inferred */;
                }
            } else {
                v43 = *(uint64_t*)(*(uint64_t*)v17);
                v44 = ((uint64_t (*)())v43)(v43) /* arguments inferred */;
                v45 = v1 - 0x78;
                *(uint128_t*)v45 = unknown_xmm15_a140a8;
                v46 = runtime_convT64(v44) /* arguments inferred */;
                *(uint64_t*)v45 = (uint64_t)&g_c42360;
                *(uint64_t*)(v1 - 0x70) = v46;
                v48 = fmt_Sprintf(&g_d0fddb, 0x31, v45, 1, 1, &rbx=v47) /* arguments inferred */;
            }
        }
        uint64_t v63 = v1 - 0x110;
        *(uint64_t*)v63 = v47;
        *(uint64_t*)v11 = v48;
        uint64_t v64;
        tx2_internal_server___Server__gmNoteWrite(*(uint64_t*)v19, v48, &rbx=v64) /* arguments inferred */;
        v65 = (uint64_t *)runtime_newobject(&g_c7d0e0, /*?*/ v64) /* arguments inferred */;
        *v65 = (uint64_t)tx2_internal_server___Server__gmKickHandler_func1 /* 0xa14820 */;
        if (g_19d7cc0 != 0) {
            v65 = (uint64_t *)runtime_gcWriteBarrierCX(v65, &rcx=v66) /* arguments inferred */;
        } else {
            v66 = *(uint64_t*)v21;
            v65[1] = v66;
        }
        uint64_t v67 = v1 - 0xc8;
        *(uint64_t*)v67 = (uint64_t)v65;
        v65[3] = *(uint64_t*)v40;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierDX(v65, &rcx=v66) /* arguments inferred */;
        } else {
            v65[2] = *(uint64_t*)v39;
        }
        uint64_t v68 = v1 - 0x139;
        *(uint8_t*)v68 = *(uint8_t*)(v66 + 0x18);
        uint64_t v69 = *(uint64_t*)v19 + 0x28;
        uint64_t v70 = v1 - 0xd0;
        *(uint64_t*)v70 = v69;
        tx2_internal_server___tracedMutex__Lock(v69) /* arguments inferred */;
        bool v71 = *(uint8_t*)v68 != 0;
        uint64_t v72;
        uint64_t v73;
        uint64_t v74;
        uint64_t v75 = ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v18))(*(uint64_t*)v67, (uint64_t)(v71 ? (uint64_t)&g_d059e4 : (uint64_t)&g_cfe344), (uint64_t)(v71 ? 0x28 : 0x22), &rbx=v72, &rcx=v73, &rdi=v74) /* arguments inferred */;
        *(uint64_t*)v16 = v75;
        uint64_t v76 = v1 - 0x130;
        *(uint64_t*)v76 = v72;
        uint64_t v77 = v1 - 0x128;
        *(uint64_t*)v77 = v73;
        uint64_t v78 = v1 - 0x118;
        *(uint64_t*)v78 = v74;
        tx2_internal_server___tracedMutex__Unlock(*(uint64_t*)v70) /* arguments inferred */;
        if ((int64_t)*(uint64_t*)v78 <= 0) {
            uint64_t v79 = v1 - 0x78;
            *(uint128_t*)v79 = unknown_xmm15_a14341;
            uint64_t v80 = runtime_convTstring(*(uint64_t*)v11, *(uint64_t*)v63, *(uint64_t*)v78) /* arguments inferred */;
            *(uint64_t*)v79 = (uint64_t)&g_c42c20;
            *(uint64_t*)(v1 - 0x70) = v80;
            uint64_t v81;
            uint64_t v82;
            uint64_t v83 = fmt_Sprintf(&g_d2a6a5, 0x50, v79, 1, 1, &rbx=v81, &rdi=v82) /* arguments inferred */;
            v84 = tx2_internal_logg___Logger__Info(*(uint64_t*)(*(uint64_t*)v19), v83, /*?*/ v81, /*?*/ v82, /*?*/ v81) /* arguments inferred */;
        } else {
            uint64_t v85;
            uint64_t v86 = tx2_internal_server_gmKickRowsBrief(*(uint64_t*)v16, *(uint64_t*)v76, *(uint64_t*)v77, &rbx=v85) /* arguments inferred */;
            uint64_t v87 = v1 - 0xd8;
            *(uint64_t*)v87 = v86;
            uint64_t v88 = v1 - 0x108;
            *(uint64_t*)v88 = v85;
            uint64_t v89 = v1 - 0x48;
            *(uint128_t*)v89 = unknown_xmm15_a14366;
            uint64_t v90 = v1 - 0x38;
            *(uint128_t*)v90 = unknown_xmm15_a14366;
            uint64_t v91 = v1 - 0x28;
            *(uint128_t*)v91 = unknown_xmm15_a14366;
            uint64_t v92 = v1 - 0x18;
            *(uint128_t*)v92 = unknown_xmm15_a14366;
            uint64_t v93 = runtime_convTstring(*(uint64_t*)v11, *(uint64_t*)v63) /* arguments inferred */;
            *(uint64_t*)v89 = (uint64_t)&g_c42c20;
            *(uint64_t*)(v1 - 0x40) = v93;
            uint64_t v94 = runtime_convT64(*(uint64_t*)v78) /* arguments inferred */;
            *(uint64_t*)v90 = (uint64_t)&g_c42360;
            *(uint64_t*)(v1 - 0x30) = v94;
            uint64_t v95 = runtime_convT64(*(uint64_t*)v76) /* arguments inferred */;
            *(uint64_t*)v91 = (uint64_t)&g_c42360;
            *(uint64_t*)(v1 - 0x20) = v95;
            uint64_t v96 = runtime_convTstring(*(uint64_t*)v87, *(uint64_t*)v88) /* arguments inferred */;
            *(uint64_t*)v92 = (uint64_t)&g_c42c20;
            *(uint64_t*)(v1 - 0x10) = v96;
            uint64_t v97;
            uint64_t v99;
            uint64_t v98;
            uint64_t v100 = fmt_Sprintf(&g_d2bace, 0x51, v89, 4, 4, &rbx=v97, &rdi=v99, &rsi=v98) /* arguments inferred */;
            v84 = tx2_internal_logg___Logger__Info(*(uint64_t*)(*(uint64_t*)v19), v100, /*?*/ v97, /*?*/ v99, /*?*/ v98) /* arguments inferred */;
        }
        uint64_t v101 = runtime_makemap_small(v84) /* arguments inferred */;
        uint64_t v102 = v1 - 0xf0;
        *(uint64_t*)v102 = v101;
        uint64_t *v103 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, v101, &g_cd08cc, 2) /* arguments inferred */;
        *v103 = (uint64_t)&g_c40d60;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierCX(v103) /* arguments inferred */;
        } else {
            v103[1] = (uint64_t)&g_1401908;
        }
        uint64_t v104 = runtime_convT64(*(uint64_t*)v78) /* arguments inferred */;
        uint64_t v105 = v1 - 0xe0;
        *(uint64_t*)v105 = v104;
        uint64_t *v106 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v102, &g_cd2975, 6) /* arguments inferred */;
        *v106 = (uint64_t)&g_c42360;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierDX(v106) /* arguments inferred */;
        } else {
            v106[1] = *(uint64_t*)v105;
        }
        *(uint64_t*)v105 = runtime_convTslice(*(uint64_t*)v16, *(uint64_t*)v76, *(uint64_t*)v77) /* arguments inferred */;
        uint64_t *v107 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v102, &g_cd1706, 4) /* arguments inferred */;
        *v107 = (uint64_t)&g_c3f380;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierCX(v107) /* arguments inferred */;
        } else {
            v107[1] = *(uint64_t*)v105;
        }
        *(uint64_t*)v105 = runtime_convTstring(*(uint64_t*)v11, *(uint64_t*)v63) /* arguments inferred */;
        uint64_t *v108 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v102, &g_cd282b, 6) /* arguments inferred */;
        *v108 = (uint64_t)&g_c42c20;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierDX(v108) /* arguments inferred */;
            v109 = *(uint64_t*)v78;
            v110 = __flags_x86_logic_and64(v109, v109);
        } else {
            v108[1] = *(uint64_t*)v105;
            v109 = *(uint64_t*)v78;
            v110 = __flags_x86_logic_and64(v109, v109);
        }
        if (__x86_cond_ne(v110)) {
            *(uint128_t*)(v1 - 0x78) = unknown_xmm15_a14637;
            uint64_t v111 = runtime_convT64(v109) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x78) = 0xc42360;
            *(uint64_t*)(v1 - 0x70) = v111;
            uint64_t v112 = fmt_Sprintf(0xcf18d9, 0x19, v1 - 0x78, 1, 1) /* arguments inferred */;
            *(uint64_t*)v105 = runtime_convTstring(v112) /* arguments inferred */;
            uint64_t *v113 = (uint64_t *)runtime_mapassign_faststr(0xc5a920, *(uint64_t*)v102, 0xcd0d42, 3) /* arguments inferred */;
            *v113 = 0xc42c20;
            if (g_19d7cc0 != 0) {
                runtime_gcWriteBarrierSI(v113) /* arguments inferred */;
            } else {
                v113[1] = *(uint64_t*)v105;
            }
        } else {
            uint64_t *v114 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v102, &g_cd0d42, 3) /* arguments inferred */;
            *v114 = (uint64_t)&g_c42c20;
            if (g_19d7cc0 != 0) {
                runtime_gcWriteBarrierSI(v114) /* arguments inferred */;
            } else {
                v114[1] = (uint64_t)&g_1011190;
            }
        }
        return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v13))(0xc8, 0xc5a920, *(uint64_t*)v102) /* arguments inferred */;
    }
    uint64_t v115;
    uint64_t v116;
    uint64_t v117;
    uint64_t v118 = runtime_makemap_small(v10, v4, v5, v9, v6, v7, v8, &rsi=v115, &r8=v116, &r9=v117) /* arguments inferred */;
    uint64_t v119 = v1 - 0x88;
    *(uint64_t*)v119 = v118;
    uint64_t *v120 = (uint64_t *)runtime_mapassign_faststr(0xc5a920, v118, 0xcd08cc, 2, /*?*/ v115, /*?*/ v116, /*?*/ v117) /* arguments inferred */;
    *v120 = 0xc40d60;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierDX(v120) /* arguments inferred */;
    } else {
        v120[1] = 0x1401900;
    }
    uint64_t *v121 = (uint64_t *)runtime_mapassign_faststr(0xc5a920, *(uint64_t*)v119, 0xcd0d42, 3) /* arguments inferred */;
    *v121 = 0xc42c20;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierSI(v121) /* arguments inferred */;
    } else {
        v121[1] = 0x1011170;
    }
    return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v13))(0x195, 0xc5a920, *(uint64_t*)v119) /* arguments inferred */;
}
