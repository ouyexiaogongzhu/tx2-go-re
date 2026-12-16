struct s_8bb340_1 {
    uint8_t pad_0[0x10];
    uint64_t field_10;
    uint64_t field_18;
};
struct s_8bb340_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bb340_3 {
    uint64_t field_0;
    struct s_8bb340_4 *field_8;
};
struct s_8bb340_4 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 78 calls with inferred arguments
uint64_t main___gmServer__mux_func19(uint64_t rax, uint64_t rbx, uint64_t *rcx) {
    extern uint32_t g_e0ff30;
    uint64_t v8, v55, v76, v111, v112, v113, v114, v118;
    uint64_t *v64;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    uint64_t v6 = rdx;
    uint64_t *v7 = rcx;
    while (true) {
        v8 = v1 - 0x130;
        if (v8 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = (uint64_t)v7;
        runtime_morestack(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_8bc027 + 8);
        v4 = *(uint64_t*)(unknown_rsp_8bc027 + 0x10);
        v7 = *(uint64_t **)(unknown_rsp_8bc027 + 0x18);
        v1 = unknown_rsp_8bc027;
        v2 = unknown_r14_8bc027;
        v3 = unknown_rbp_8bc027;
        v6 = unknown_rdx_8bc027;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v9 = v1 + 0x10;
    *(uint64_t*)v9 = v4;
    uint64_t v10 = v1 + 8;
    *(uint64_t*)v10 = v5;
    uint64_t *v11 = *(uint64_t **)(v6 + 0x10);
    uint64_t v12 = *(uint64_t*)(v6 + 0x18);
    uint64_t v13 = *(uint64_t*)(v6 + 8);
    uint64_t v14 = v1 - 0x128;
    *(uint64_t*)v14 = v13;
    uint32_t *v15 = *(uint32_t **)v7;
    if (v7[1] != 4 || *v15 != 0x54534f50) {
        uint64_t v17;
        uint64_t v18;
        uint64_t v19;
        uint64_t v16 = runtime_makemap_small(v5, v4, v7, v12, v11, v13, v15, &rsi=v17, &r8=v18, &r9=v19) /* arguments inferred */;
        uint64_t v20 = v1 - 0xe8;
        *(uint64_t*)v20 = v16;
        uint64_t *v21 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, v16, &g_94c153, 2, /*?*/ v17, /*?*/ v18, /*?*/ v19) /* arguments inferred */;
        *v21 = 0x8ea1c0;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierDX(v21) /* arguments inferred */;
        } else {
            v21[1] = 0xd81120;
        }
        uint64_t *v22 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v20, 0x94c540, 3) /* arguments inferred */;
        *v22 = 0x8ec380;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierDX(v22) /* arguments inferred */;
        } else {
            v22[1] = 0xaaac90;
        }
        return main___gmServer__writeJSON(*(uint64_t*)v14, *(uint64_t*)v10, *(uint64_t*)v9, 0x195, 0x8fd7e0, *(uint64_t*)v20) /* arguments inferred */;
    }
    uint64_t v23 = v1 - 0x120;
    *(uint64_t*)v23 = v12;
    uint64_t v24 = *v11;
    uint64_t v25;
    uint64_t v28;
    uint8_t v27;
    uint64_t v26 = ((uint64_t (*)())v24)(v7, v24, v7, v12, v11, v13, v15, &rbx=v25, &rcx=v28, &rdi=v27) /* arguments inferred */;
    if (v27 == 0) {
        uint64_t v29 = fmt_Errorf(&g_95cd70, 0x15, 0, 0, 0) /* arguments inferred */;
        return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v23))(*(uint64_t*)v10, *(uint64_t*)v9, v29) /* arguments inferred */;
    }
    uint64_t v30 = v1 - 0x118;
    *(uint64_t*)v30 = v26;
    uint64_t v31 = v1 - 0x150;
    *(uint64_t*)v31 = v28;
    uint64_t v32 = v1 - 0x158;
    *(uint64_t*)v32 = v25;
    uint64_t v33 = runtime_newobject(&g_916920) /* arguments inferred */;
    uint64_t v34 = v1 - 0xc0;
    *(uint64_t*)v34 = v33;
    uint64_t v35 = runtime_newobject(&g_8eba80) /* arguments inferred */;
    uint64_t v36 = v1 - 0xb0;
    *(uint64_t*)v36 = v35;
    uint64_t v37 = runtime_newobject(&g_8eba80) /* arguments inferred */;
    uint64_t v38 = v1 - 0xc8;
    *(uint64_t*)v38 = v37;
    uint64_t v39 = runtime_newobject(&g_8eba80) /* arguments inferred */;
    uint64_t v40 = v1 - 0xd0;
    *(uint64_t*)v40 = v39;
    uint64_t v41 = runtime_newobject(&g_8eba80) /* arguments inferred */;
    uint64_t v42 = v1 - 0xb8;
    *(uint64_t*)v42 = v41;
    uint64_t *v43 = *(uint64_t **)v36;
    *v43 = 0;
    *(uint64_t*)(*(uint64_t*)v38) = 0;
    uint64_t *v44 = *(uint64_t **)v40;
    *v44 = 0;
    *(uint64_t*)v41 = 0;
    uint64_t v45;
    uint64_t v47;
    uint64_t v46 = runtime_newobject(&g_8ec380, v44, v43, &rbx=v45, &rcx=v47) /* arguments inferred */;
    uint64_t v48 = v1 - 0xd8;
    *(uint64_t*)v48 = v46;
    *(uint64_t*)v46 = 0;
    uint64_t v49 = runtime_newobject(&g_91f980, /*?*/ v45, /*?*/ v47) /* arguments inferred */;
    struct s_8bb340_1 *v50 = (struct s_8bb340_1 *)*(uint64_t*)v14;
    uint64_t v51 = v50->field_18;
    uint64_t v52 = v50->field_10;
    if (v51 != 0) {
        uint64_t v53 = v1 - 0xe0;
        *(uint64_t*)v53 = v49;
        uint64_t v54 = v1 - 0x140;
        *(uint64_t*)v54 = v51;
        v55 = 0;
        while (true) {
            uint64_t v56 = v1 - 0x148;
            *(uint64_t*)v56 = v55;
            uint64_t v57 = v1 - 0x100;
            *(uint64_t*)v57 = v52;
            uint64_t v58 = *(uint64_t*)v52;
            uint64_t v59 = v1 - 0x88;
            *(uint64_t*)v59 = v58;
            uint64_t v60 = v1 - 0x80;
            *(uint128_t*)v60 = *(uint128_t*)(v52 + 8);
            uint64_t v61 = v1 - 0x70;
            *(uint128_t*)v61 = *(uint128_t*)(v52 + 0x18);
            uint64_t v62;
            uint64_t v63;
            sync___WaitGroup__Add(v49, 1, v58, &rbx=v62, &rcx=v63) /* arguments inferred */;
            v64 = (uint64_t *)runtime_newobject(&g_938f60, /*?*/ v62, /*?*/ v63) /* arguments inferred */;
            *v64 = (uint64_t)main___gmServer__mux_func19_1 /* 0x8bc0c0 */;
            if (g_e0ff30 != 0) {
                uint64_t v65 = runtime_gcWriteBarrierDX(v64) /* arguments inferred */;
                v64 = (uint64_t *)runtime_gcWriteBarrierBX(v65, *(uint64_t*)v14) /* arguments inferred */;
            } else {
                v64[1] = *(uint64_t*)v53;
                v64[2] = *(uint64_t*)v14;
            }
            uint64_t v66 = v1 - 0x108;
            *(uint64_t*)v66 = (uint64_t)v64;
            v64[4] = *(uint64_t*)v32;
            v64[5] = *(uint64_t*)v31;
            if (g_e0ff30 != 0) {
                uint64_t v67 = runtime_gcWriteBarrierR9(v64) /* arguments inferred */;
                uint64_t v68 = runtime_gcWriteBarrierR9(v67) /* arguments inferred */;
                uint64_t v69 = runtime_gcWriteBarrierR9(v68) /* arguments inferred */;
                uint64_t v70 = runtime_gcWriteBarrierR9(v69) /* arguments inferred */;
                uint64_t v71 = runtime_gcWriteBarrierR9(v70) /* arguments inferred */;
                uint64_t v72 = runtime_gcWriteBarrierR9(v71) /* arguments inferred */;
                runtime_gcWriteBarrierR9(v72) /* arguments inferred */;
            } else {
                v64[3] = *(uint64_t*)v30;
                v64[6] = *(uint64_t*)v34;
                v64[7] = *(uint64_t*)v36;
                v64[8] = *(uint64_t*)v38;
                v64[9] = *(uint64_t*)v40;
                v64[0xa] = *(uint64_t*)v48;
                v64[0xb] = *(uint64_t*)v42;
            }
            uint64_t v73 = v1 - 0x60;
            *(uint64_t*)v73 = *(uint64_t*)v59;
            uint64_t v74 = v1 - 0x58;
            *(uint128_t*)v74 = *(uint128_t*)v60;
            uint64_t v75 = v1 - 0x48;
            *(uint128_t*)v75 = *(uint128_t*)v61;
            v76 = runtime_newobject(&g_919740) /* arguments inferred */;
            *(uint64_t*)v76 = (uint64_t)main___gmServer__mux_func19_2 /* 0x8bc060 */;
            if (g_e0ff30 != 0) {
                v76 = runtime_gcWriteBarrierDX(v76) /* arguments inferred */;
            } else {
                *(uint64_t*)(v76 + 8) = *(uint64_t*)v66;
            }
            if (g_e0ff30 != 0) {
                uint64_t v77 = v1 - 0x110;
                *(uint64_t*)v77 = v76;
                runtime_typedmemmove(&g_91d4c0, v76 + 0x10, v73) /* arguments inferred */;
                v76 = *(uint64_t*)v77;
            } else {
                *(uint64_t*)(v76 + 0x10) = *(uint64_t*)v73;
                *(uint128_t*)(v76 + 0x18) = *(uint128_t*)v74;
                *(uint128_t*)(v76 + 0x28) = *(uint128_t*)v75;
            }
            runtime_newproc(v76) /* arguments inferred */;
            v55 = *(uint64_t*)v56 + 1;
            if ((int64_t)*(uint64_t*)v54 <= (int64_t)v55) break;
            v52 = *(uint64_t*)v57 + 0x28;
            v49 = *(uint64_t*)v53;
        }
        v49 = *(uint64_t*)v53;
    }
    uint64_t v78 = sync___WaitGroup__Wait(v49) /* arguments inferred */;
    uint64_t v79 = runtime_makemap_small(v78) /* arguments inferred */;
    uint64_t v80 = v1 - 0x138;
    *(uint64_t*)v80 = v79;
    uint64_t *v81 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, v79, &g_94c153, 2) /* arguments inferred */;
    *v81 = (uint64_t)&g_8ea1c0;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v81) /* arguments inferred */;
    } else {
        v81[1] = (uint64_t)&g_d81128;
    }
    uint64_t v82 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v36)) /* arguments inferred */;
    uint64_t v83 = v1 - 0xf0;
    *(uint64_t*)v83 = v82;
    uint64_t *v84 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v80, &g_94e123, 7) /* arguments inferred */;
    *v84 = (uint64_t)&g_8eba80;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v84) /* arguments inferred */;
    } else {
        v84[1] = *(uint64_t*)v83;
    }
    *(uint64_t*)v83 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v36)) /* arguments inferred */;
    uint64_t *v85 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v80, &g_94ecff, 8) /* arguments inferred */;
    *v85 = (uint64_t)&g_8eba80;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v85) /* arguments inferred */;
    } else {
        v85[1] = *(uint64_t*)v83;
    }
    *(uint64_t*)v83 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v14 + 0x18)) /* arguments inferred */;
    uint64_t *v86 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v80, &g_94f665, 9) /* arguments inferred */;
    *v86 = (uint64_t)&g_8eba80;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v86) /* arguments inferred */;
    } else {
        v86[1] = *(uint64_t*)v83;
    }
    *(uint64_t*)v83 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v38)) /* arguments inferred */;
    uint64_t *v87 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v80, &g_94cbb7, 4) /* arguments inferred */;
    *v87 = (uint64_t)&g_8eba80;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v87) /* arguments inferred */;
    } else {
        v87[1] = *(uint64_t*)v83;
    }
    *(uint64_t*)v83 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v40)) /* arguments inferred */;
    uint64_t *v88 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v80, &g_94e45d, 7) /* arguments inferred */;
    *v88 = (uint64_t)&g_8eba80;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v88) /* arguments inferred */;
    } else {
        v88[1] = *(uint64_t*)v83;
    }
    *(uint64_t*)v83 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v42)) /* arguments inferred */;
    uint64_t *v89 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v80, &g_94cf1f, 5) /* arguments inferred */;
    *v89 = (uint64_t)&g_8eba80;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v89) /* arguments inferred */;
    } else {
        v89[1] = *(uint64_t*)v83;
    }
    uint64_t *v90 = *(uint64_t **)v14;
    uint64_t v91 = v1 - 0x140;
    *(uint64_t*)v91 = v90[3];
    uint64_t v92 = v1 - 0x38;
    *(uint128_t*)v92 = unknown_xmm15_8bb8a7;
    uint64_t v93 = v1 - 0x28;
    *(uint128_t*)v93 = unknown_xmm15_8bb8a7;
    uint64_t v94 = v1 - 0x18;
    *(uint128_t*)v94 = unknown_xmm15_8bb8a7;
    uint64_t *v95 = *(uint64_t **)v36;
    uint64_t v96 = runtime_convT64(*v95, v95, v90) /* arguments inferred */;
    *(uint64_t*)v92 = (uint64_t)&g_8eba80;
    *(uint64_t*)(v1 - 0x30) = v96;
    uint64_t v97 = runtime_convT64(*(uint64_t*)v91) /* arguments inferred */;
    *(uint64_t*)v93 = (uint64_t)&g_8eba80;
    *(uint64_t*)(v1 - 0x20) = v97;
    uint64_t v98 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v38)) /* arguments inferred */;
    *(uint64_t*)v94 = (uint64_t)&g_8eba80;
    *(uint64_t*)(v1 - 0x10) = v98;
    uint64_t v99 = fmt_Sprintf(&g_96ecc7, 0x32, v92, 3, 3) /* arguments inferred */;
    *(uint64_t*)v83 = runtime_convTstring(v99) /* arguments inferred */;
    uint64_t *v100 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v80, &g_94c540, 3) /* arguments inferred */;
    *v100 = (uint64_t)&g_8ec380;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v100) /* arguments inferred */;
    } else {
        v100[1] = *(uint64_t*)v83;
    }
    uint64_t *v101 = *(uint64_t **)v14;
    uint64_t v102 = v101[3];
    uint64_t *v103 = *(uint64_t **)v36;
    if ((int64_t)*v103 < (int64_t)v102) {
        *(uint64_t*)v91 = v102;
        uint64_t v104 = v1 - 0xa8;
        *(uint128_t*)v104 = unknown_xmm15_8bb9c5;
        uint64_t v105 = v1 - 0x98;
        *(uint128_t*)v105 = unknown_xmm15_8bb9c5;
        uint64_t v106 = runtime_convT64(v102 - *v103) /* arguments inferred */;
        *(uint64_t*)v104 = (uint64_t)&g_8eba80;
        *(uint64_t*)(v1 - 0xa0) = v106;
        uint64_t v107 = runtime_convT64(*(uint64_t*)v91) /* arguments inferred */;
        *(uint64_t*)v105 = (uint64_t)&g_8eba80;
        *(uint64_t*)(v1 - 0x90) = v107;
        uint64_t v108;
        uint64_t v109 = fmt_Sprintf(&g_9720d1, 0x47, v104, 2, 2, &rbx=v108) /* arguments inferred */;
        uint64_t v110 = v1 - 0xf8;
        *(uint64_t*)v110 = v109;
        *(uint64_t*)v91 = v108;
        v112 = runtime_growslice(&g_8ec380, 0, 0, 0, 1, &rbx=v111, &rcx=v113) /* arguments inferred */;
        *(uint64_t*)(v112 + 8) = *(uint64_t*)v91;
        if (g_e0ff30 != 0) {
            v112 = runtime_gcWriteBarrierDX(v112, &rbx=v111, &rcx=v113) /* arguments inferred */;
        } else {
            *(uint64_t*)v112 = *(uint64_t*)v110;
        }
        v114 = v111 + 1;
        v101 = *(uint64_t **)v14;
    } else {
        v114 = 0;
        v113 = 0;
        v112 = 0;
    }
    if (*(uint64_t*)(*(uint64_t*)v48 + 8) != 0) {
        uint64_t v115 = v1 - 0x160;
        *(uint64_t*)v115 = v113;
        uint64_t v116 = v1 - 0x168;
        *(uint64_t*)v116 = v114;
        *(uint64_t*)v8 = v112;
        uint64_t *v117 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v80, &g_94f7c4, 9, v112) /* arguments inferred */;
        *v117 = (uint64_t)&g_8ea1c0;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierDX(v117) /* arguments inferred */;
        } else {
            v117[1] = (uint64_t)&g_d81128;
        }
        v118 = *(uint64_t*)v116;
        v114 = v118 + 1;
        v113 = *(uint64_t*)v115;
        if (v113 < v114) {
            uint64_t v119;
            v112 = runtime_growslice(&g_8ec380, *(uint64_t*)v8, v118, v113, v114, &rbx=v119, &rcx=v113) /* arguments inferred */;
            v114 = v119 + 1;
            v118 = *(uint64_t*)v116;
        } else {
            v112 = *(uint64_t*)v8;
        }
        struct s_8bb340_2 *v120 = (struct s_8bb340_2 *)*(uint64_t*)v48;
        uint64_t v121 = v120->field_0;
        uint64_t v122 = v112 + (v118 << 4);
        *(uint64_t*)(v122 + 8) = v120->field_8;
        if (g_e0ff30 != 0) {
            v112 = runtime_gcWriteBarrierR9(v112, &rcx=v113, &rsi=v114) /* arguments inferred */;
        } else {
            *(uint64_t*)v122 = v121;
        }
        v101 = *(uint64_t **)v14;
    }
    if (v114 != 0) {
        uint64_t v123 = v1 - 0x160;
        *(uint64_t*)v123 = v113;
        uint64_t v124 = v1 - 0x168;
        *(uint64_t*)v124 = v114;
        *(uint64_t*)v8 = v112;
        struct s_8bb340_3 *v125 = (struct s_8bb340_3 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v80, &g_94c540, 3, v112) /* arguments inferred */;
        struct s_8bb340_4 *v126 = v125->field_8;
        if (v125->field_0 != (uint64_t)&g_8ec380) {
            runtime_panicdottypeE(v125->field_0, (uint64_t)&g_8ec380, &g_8f6560) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v127 = v1 - 0xf8;
        *(uint64_t*)v127 = v126->field_0;
        uint64_t v128 = v126->field_8;
        *(uint64_t*)v91 = v128;
        uint64_t v129 = strings_Join(*(uint64_t*)v8, *(uint64_t*)v124, *(uint64_t*)v123, &g_94c6f9, 3, v128) /* arguments inferred */;
        uint64_t v130 = runtime_concatstring4(0, *(uint64_t*)v127, *(uint64_t*)v91, &g_94c6f0, 3, v129) /* arguments inferred */;
        *(uint64_t*)v83 = runtime_convTstring(v130) /* arguments inferred */;
        uint64_t *v131 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v80, &g_94c540, 3) /* arguments inferred */;
        *v131 = (uint64_t)&g_8ec380;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierDX(v131) /* arguments inferred */;
        } else {
            v131[1] = *(uint64_t*)v83;
        }
        v101 = *(uint64_t **)v14;
    }
    return main___gmServer__writeJSON(v101, *(uint64_t*)v10, *(uint64_t*)v9, 0xc8, &g_8fd7e0, *(uint64_t*)v80) /* arguments inferred */;
}
