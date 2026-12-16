struct s_8b98c0_1 {
    uint8_t pad_0[0x10];
    uint64_t field_10;
    uint64_t field_18;
};
struct s_8b98c0_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8b98c0_3 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
struct s_8b98c0_4 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
struct s_8b98c0_5 {
    uint64_t field_0;
    struct s_8b98c0_6 *field_8;
};
struct s_8b98c0_6 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 104 calls with inferred arguments
uint64_t main___gmServer__mux_func20(uint64_t rax, uint64_t rbx, uint64_t *rcx) {
    extern uint32_t g_e0ff30;
    uint64_t v8, v55, v78, v133, v134, v135, v136, v145, v146, v147;
    uint64_t *v64;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    uint64_t v6 = rdx;
    uint64_t *v7 = rcx;
    while (true) {
        v8 = v1 - 0x150;
        if (v8 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = (uint64_t)v7;
        runtime_morestack(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_8ba997 + 8);
        v4 = *(uint64_t*)(unknown_rsp_8ba997 + 0x10);
        v7 = *(uint64_t **)(unknown_rsp_8ba997 + 0x18);
        v1 = unknown_rsp_8ba997;
        v2 = unknown_r14_8ba997;
        v3 = unknown_rbp_8ba997;
        v6 = unknown_rdx_8ba997;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v9 = v1 + 0x10;
    *(uint64_t*)v9 = v4;
    uint64_t v10 = v1 + 8;
    *(uint64_t*)v10 = v5;
    uint64_t *v11 = *(uint64_t **)(v6 + 0x10);
    uint64_t v12 = *(uint64_t*)(v6 + 0x18);
    uint64_t v13 = *(uint64_t*)(v6 + 8);
    uint64_t v14 = v1 - 0x148;
    *(uint64_t*)v14 = v13;
    uint32_t *v15 = *(uint32_t **)v7;
    if (v7[1] != 4 || *v15 != 0x54534f50) {
        uint64_t v17;
        uint64_t v18;
        uint64_t v19;
        uint64_t v16 = runtime_makemap_small(v5, v4, v7, v12, v11, v13, v15, &rsi=v17, &r8=v18, &r9=v19) /* arguments inferred */;
        uint64_t v20 = v1 - 0xf8;
        *(uint64_t*)v20 = v16;
        uint64_t *v21 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, v16, 0x94c153, 2, /*?*/ v17, /*?*/ v18, /*?*/ v19) /* arguments inferred */;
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
            v22[1] = 0xaaac60;
        }
        return main___gmServer__writeJSON(*(uint64_t*)v14, *(uint64_t*)v10, *(uint64_t*)v9, 0x195, 0x8fd7e0, *(uint64_t*)v20) /* arguments inferred */;
    }
    uint64_t v23 = v1 - 0x140;
    *(uint64_t*)v23 = v12;
    uint64_t v24 = *v11;
    uint64_t v25;
    uint64_t v28;
    uint8_t v27;
    uint64_t v26 = ((uint64_t (*)())v24)(v7, v24, v7, v12, v11, v13, v15, &rbx=v25, &rcx=v28, &rdi=v27) /* arguments inferred */;
    if (v27 == 0) {
        uint64_t v29 = fmt_Errorf(0x95cd70, 0x15, 0, 0, 0) /* arguments inferred */;
        return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v23))(*(uint64_t*)v10, *(uint64_t*)v9, v29) /* arguments inferred */;
    }
    uint64_t v30 = v1 - 0x138;
    *(uint64_t*)v30 = v26;
    uint64_t v31 = v1 - 0x170;
    *(uint64_t*)v31 = v28;
    uint64_t v32 = v1 - 0x178;
    *(uint64_t*)v32 = v25;
    uint64_t v33 = runtime_newobject(&g_916920) /* arguments inferred */;
    uint64_t v34 = v1 - 0xd8;
    *(uint64_t*)v34 = v33;
    uint64_t v35 = runtime_newobject(&g_8eba80) /* arguments inferred */;
    uint64_t v36 = v1 - 0xd0;
    *(uint64_t*)v36 = v35;
    uint64_t v37 = runtime_newobject(&g_8eba80) /* arguments inferred */;
    uint64_t v38 = v1 - 0xb0;
    *(uint64_t*)v38 = v37;
    uint64_t v39 = runtime_newobject(&g_8eba80) /* arguments inferred */;
    uint64_t v40 = v1 - 0xc8;
    *(uint64_t*)v40 = v39;
    *(uint64_t*)(*(uint64_t*)v36) = 0;
    *(uint64_t*)(*(uint64_t*)v38) = 0;
    *(uint64_t*)v39 = 0;
    uint64_t v41 = runtime_newobject(&g_8e84c0) /* arguments inferred */;
    uint64_t v42 = v1 - 0xe8;
    *(uint64_t*)v42 = v41;
    *(uint64_t*)v41 = 0;
    uint64_t v43 = runtime_newobject(&g_8e91c0) /* arguments inferred */;
    uint64_t v44 = v1 - 0xe0;
    *(uint64_t*)v44 = v43;
    *(uint64_t*)v43 = 0;
    uint64_t v45 = runtime_newobject(&g_8eba80) /* arguments inferred */;
    uint64_t v46 = v1 - 0xb8;
    *(uint64_t*)v46 = v45;
    uint64_t v47 = runtime_newobject(&g_8ec380) /* arguments inferred */;
    uint64_t v48 = v1 - 0xc0;
    *(uint64_t*)v48 = v47;
    *(uint64_t*)(*(uint64_t*)v46) = 0;
    *(uint64_t*)(v47 + 8) = 0;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v47) /* arguments inferred */;
    } else {
        *(uint64_t*)v47 = 0;
    }
    uint64_t v49 = runtime_newobject(&g_91f980) /* arguments inferred */;
    struct s_8b98c0_1 *v50 = (struct s_8b98c0_1 *)*(uint64_t*)v14;
    uint64_t v51 = v50->field_18;
    uint64_t v52 = v50->field_10;
    if (v51 != 0) {
        uint64_t v53 = v1 - 0xf0;
        *(uint64_t*)v53 = v49;
        uint64_t v54 = v1 - 0x160;
        *(uint64_t*)v54 = v51;
        v55 = 0;
        while (true) {
            uint64_t v56 = v1 - 0x168;
            *(uint64_t*)v56 = v55;
            uint64_t v57 = v1 - 0x120;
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
            v64 = (uint64_t *)runtime_newobject(&g_93c380, /*?*/ v62, /*?*/ v63) /* arguments inferred */;
            *v64 = (uint64_t)main___gmServer__mux_func20_1 /* 0x8baa20 */;
            if (g_e0ff30 != 0) {
                uint64_t v65 = runtime_gcWriteBarrierDX(v64) /* arguments inferred */;
                v64 = (uint64_t *)runtime_gcWriteBarrierBX(v65, *(uint64_t*)v14) /* arguments inferred */;
            } else {
                v64[1] = *(uint64_t*)v53;
                v64[2] = *(uint64_t*)v14;
            }
            uint64_t v66 = v1 - 0x128;
            *(uint64_t*)v66 = (uint64_t)v64;
            v64[4] = *(uint64_t*)v32;
            v64[5] = *(uint64_t*)v31;
            if (g_e0ff30 != 0) {
                uint64_t v67 = runtime_gcWriteBarrierR9(v64) /* arguments inferred */;
                uint64_t v68 = runtime_gcWriteBarrierR9(v67) /* arguments inferred */;
                uint64_t v69 = runtime_gcWriteBarrierR9(v68) /* arguments inferred */;
                uint64_t v70 = runtime_gcWriteBarrierR8(v69) /* arguments inferred */;
                uint64_t v71 = runtime_gcWriteBarrierSI(v70) /* arguments inferred */;
                uint64_t v72 = runtime_gcWriteBarrierSI(v71) /* arguments inferred */;
                uint64_t v73 = runtime_gcWriteBarrierSI(v72) /* arguments inferred */;
                uint64_t v74 = runtime_gcWriteBarrierBX(v73, *(uint64_t*)v48) /* arguments inferred */;
                runtime_gcWriteBarrierBX(v74, *(uint64_t*)v44) /* arguments inferred */;
            } else {
                v64[3] = *(uint64_t*)v30;
                v64[6] = *(uint64_t*)v34;
                v64[7] = *(uint64_t*)v36;
                v64[8] = *(uint64_t*)v38;
                v64[9] = *(uint64_t*)v40;
                v64[0xa] = *(uint64_t*)v42;
                v64[0xb] = *(uint64_t*)v46;
                v64[0xc] = *(uint64_t*)v48;
                v64[0xd] = *(uint64_t*)v44;
            }
            uint64_t v75 = v1 - 0x60;
            *(uint64_t*)v75 = *(uint64_t*)v59;
            uint64_t v76 = v1 - 0x58;
            *(uint128_t*)v76 = *(uint128_t*)v60;
            uint64_t v77 = v1 - 0x48;
            *(uint128_t*)v77 = *(uint128_t*)v61;
            v78 = runtime_newobject(&g_9197e0) /* arguments inferred */;
            *(uint64_t*)v78 = (uint64_t)main___gmServer__mux_func20_2 /* 0x8ba9c0 */;
            if (g_e0ff30 != 0) {
                v78 = runtime_gcWriteBarrierDX(v78) /* arguments inferred */;
            } else {
                *(uint64_t*)(v78 + 8) = *(uint64_t*)v66;
            }
            if (g_e0ff30 != 0) {
                uint64_t v79 = v1 - 0x130;
                *(uint64_t*)v79 = v78;
                runtime_typedmemmove(&g_91d4c0, v78 + 0x10, v75) /* arguments inferred */;
                v78 = *(uint64_t*)v79;
            } else {
                *(uint64_t*)(v78 + 0x10) = *(uint64_t*)v75;
                *(uint128_t*)(v78 + 0x18) = *(uint128_t*)v76;
                *(uint128_t*)(v78 + 0x28) = *(uint128_t*)v77;
            }
            runtime_newproc(v78) /* arguments inferred */;
            v55 = *(uint64_t*)v56 + 1;
            if ((int64_t)*(uint64_t*)v54 <= (int64_t)v55) break;
            v52 = *(uint64_t*)v57 + 0x28;
            v49 = *(uint64_t*)v53;
        }
        v49 = *(uint64_t*)v53;
    }
    uint64_t v80 = sync___WaitGroup__Wait(v49) /* arguments inferred */;
    if (*(uint64_t*)(*(uint64_t*)v36) == 0) {
        uint64_t v81 = runtime_makemap_small(v80) /* arguments inferred */;
        uint64_t v82 = v1 - 0x118;
        *(uint64_t*)v82 = v81;
        uint64_t *v83 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, v81, 0x94c153, 2) /* arguments inferred */;
        *v83 = 0x8ea1c0;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierDX(v83) /* arguments inferred */;
        } else {
            v83[1] = 0xd81120;
        }
        uint64_t *v84 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v82, 0x94c540, 3) /* arguments inferred */;
        *v84 = 0x8ec380;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierCX(v84) /* arguments inferred */;
        } else {
            v84[1] = 0xaaac70;
        }
        uint64_t v85 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v14 + 0x18)) /* arguments inferred */;
        uint64_t v86 = v1 - 0x108;
        *(uint64_t*)v86 = v85;
        uint64_t *v87 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v82, 0x94f665, 9) /* arguments inferred */;
        *v87 = 0x8eba80;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierDX(v87) /* arguments inferred */;
        } else {
            v87[1] = *(uint64_t*)v86;
        }
        return main___gmServer__writeJSON(*(uint64_t*)v14, *(uint64_t*)v10, *(uint64_t*)v9, 0x1f7, 0x8fd7e0, *(uint64_t*)v82) /* arguments inferred */;
    }
    uint64_t *v88 = *(uint64_t **)v38;
    if (*v88 == 0 && *(uint64_t*)(*(uint64_t*)v46) != 0) {
        uint64_t v89 = runtime_makemap_small(v88) /* arguments inferred */;
        uint64_t v90 = v1 - 0x100;
        *(uint64_t*)v90 = v89;
        uint64_t *v91 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, v89, &g_94c153, 2) /* arguments inferred */;
        *v91 = (uint64_t)&g_8ea1c0;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierCX(v91) /* arguments inferred */;
        } else {
            v91[1] = (uint64_t)&g_d81120;
        }
        struct s_8b98c0_2 *v92 = (struct s_8b98c0_2 *)*(uint64_t*)v48;
        uint64_t v93 = runtime_convTstring(v92->field_0, v92->field_8, v92) /* arguments inferred */;
        uint64_t v94 = v1 - 0x108;
        *(uint64_t*)v94 = v93;
        uint64_t *v95 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v90, &g_94c540, 3) /* arguments inferred */;
        *v95 = (uint64_t)&g_8ec380;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierCX(v95) /* arguments inferred */;
        } else {
            v95[1] = *(uint64_t*)v94;
        }
        *(uint64_t*)v94 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v36)) /* arguments inferred */;
        uint64_t *v96 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v90, &g_94ecff, 8) /* arguments inferred */;
        *v96 = (uint64_t)&g_8eba80;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierDX(v96) /* arguments inferred */;
        } else {
            v96[1] = *(uint64_t*)v94;
        }
        *(uint64_t*)v94 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v14 + 0x18)) /* arguments inferred */;
        uint64_t *v97 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v90, &g_94f665, 9) /* arguments inferred */;
        *v97 = (uint64_t)&g_8eba80;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierDX(v97) /* arguments inferred */;
        } else {
            v97[1] = *(uint64_t*)v94;
        }
        return main___gmServer__writeJSON(*(uint64_t*)v14, *(uint64_t*)v10, *(uint64_t*)v9, *(uint64_t*)(*(uint64_t*)v46), &g_8fd7e0, *(uint64_t*)v90) /* arguments inferred */;
    }
    uint64_t v98 = runtime_makemap_small(v88) /* arguments inferred */;
    uint64_t v99 = v1 - 0x158;
    *(uint64_t*)v99 = v98;
    uint64_t *v100 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, v98, &g_94c153, 2) /* arguments inferred */;
    *v100 = (uint64_t)&g_8ea1c0;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierCX(v100) /* arguments inferred */;
    } else {
        v100[1] = (uint64_t)&g_d81128;
    }
    uint64_t v101 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v40)) /* arguments inferred */;
    uint64_t v102 = v1 - 0x108;
    *(uint64_t*)v102 = v101;
    uint64_t *v103 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v99, &g_94d8ed, 6) /* arguments inferred */;
    *v103 = (uint64_t)&g_8eba80;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v103) /* arguments inferred */;
    } else {
        v103[1] = *(uint64_t*)v102;
    }
    struct s_8b98c0_3 *v104 = (struct s_8b98c0_3 *)*(uint64_t*)v42;
    *(uint64_t*)v102 = runtime_convTslice(v104->field_0, v104->field_8, v104->field_10) /* arguments inferred */;
    uint64_t *v105 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v99, &g_94cb97, 4) /* arguments inferred */;
    *v105 = (uint64_t)&g_8e84c0;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierCX(v105) /* arguments inferred */;
    } else {
        v105[1] = *(uint64_t*)v102;
    }
    *(uint64_t*)v102 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v38)) /* arguments inferred */;
    uint64_t *v106 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v99, &g_94e123, 7) /* arguments inferred */;
    *v106 = (uint64_t)&g_8eba80;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v106) /* arguments inferred */;
    } else {
        v106[1] = *(uint64_t*)v102;
    }
    *(uint64_t*)v102 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v36)) /* arguments inferred */;
    uint64_t *v107 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v99, &g_94ecff, 8) /* arguments inferred */;
    *v107 = (uint64_t)&g_8eba80;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v107) /* arguments inferred */;
    } else {
        v107[1] = *(uint64_t*)v102;
    }
    *(uint64_t*)v102 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v14 + 0x18)) /* arguments inferred */;
    uint64_t *v108 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v99, &g_94f665, 9) /* arguments inferred */;
    *v108 = (uint64_t)&g_8eba80;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v108) /* arguments inferred */;
    } else {
        v108[1] = *(uint64_t*)v102;
    }
    uint64_t *v109 = *(uint64_t **)v40;
    if ((int64_t)*v109 <= 0) {
        uint64_t *v110 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v99, &g_94c540, 3) /* arguments inferred */;
        *v110 = (uint64_t)&g_8ec380;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierR9(v110) /* arguments inferred */;
        } else {
            v110[1] = (uint64_t)&g_aaac80;
        }
    } else {
        uint64_t *v111 = *(uint64_t **)v14;
        uint64_t v112 = v111[3];
        uint64_t v113 = v1 - 0x160;
        *(uint64_t*)v113 = v112;
        uint64_t v114 = v1 - 0x38;
        *(uint128_t*)v114 = unknown_xmm15_8ba028;
        uint64_t v115 = v1 - 0x28;
        *(uint128_t*)v115 = unknown_xmm15_8ba028;
        uint64_t v116 = v1 - 0x18;
        *(uint128_t*)v116 = unknown_xmm15_8ba028;
        uint64_t v117 = runtime_convT64(*v109, v112, v111) /* arguments inferred */;
        *(uint64_t*)v114 = (uint64_t)&g_8eba80;
        *(uint64_t*)(v1 - 0x30) = v117;
        uint64_t v118 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v36)) /* arguments inferred */;
        *(uint64_t*)v115 = (uint64_t)&g_8eba80;
        *(uint64_t*)(v1 - 0x20) = v118;
        uint64_t v119 = runtime_convT64(*(uint64_t*)v113) /* arguments inferred */;
        *(uint64_t*)v116 = (uint64_t)&g_8eba80;
        *(uint64_t*)(v1 - 0x10) = v119;
        uint64_t v120 = fmt_Sprintf(&g_96c791, 0x2b, v114, 3, 3) /* arguments inferred */;
        *(uint64_t*)v102 = runtime_convTstring(v120) /* arguments inferred */;
        uint64_t *v121 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v99, &g_94c540, 3) /* arguments inferred */;
        *v121 = (uint64_t)&g_8ec380;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierDX(v121) /* arguments inferred */;
        } else {
            v121[1] = *(uint64_t*)v102;
        }
    }
    uint64_t *v122 = *(uint64_t **)v14;
    uint64_t v123 = v122[3];
    uint64_t *v124 = *(uint64_t **)v36;
    if ((int64_t)*v124 < (int64_t)v123) {
        uint64_t v125 = v1 - 0x160;
        *(uint64_t*)v125 = v123;
        uint64_t v126 = v1 - 0xa8;
        *(uint128_t*)v126 = unknown_xmm15_8ba150;
        uint64_t v127 = v1 - 0x98;
        *(uint128_t*)v127 = unknown_xmm15_8ba150;
        uint64_t v128 = runtime_convT64(v123 - *v124) /* arguments inferred */;
        *(uint64_t*)v126 = (uint64_t)&g_8eba80;
        *(uint64_t*)(v1 - 0xa0) = v128;
        uint64_t v129 = runtime_convT64(*(uint64_t*)v125) /* arguments inferred */;
        *(uint64_t*)v127 = (uint64_t)&g_8eba80;
        *(uint64_t*)(v1 - 0x90) = v129;
        uint64_t v130;
        uint64_t v131 = fmt_Sprintf(&g_962132, 0x19, v126, 2, 2, &rbx=v130) /* arguments inferred */;
        uint64_t v132 = v1 - 0x110;
        *(uint64_t*)v132 = v131;
        *(uint64_t*)v125 = v130;
        v134 = runtime_growslice(&g_8ec380, 0, 0, 0, 1, &rbx=v133, &rcx=v135) /* arguments inferred */;
        *(uint64_t*)(v134 + 8) = *(uint64_t*)v125;
        if (g_e0ff30 != 0) {
            v134 = runtime_gcWriteBarrierDX(v134, &rbx=v133, &rcx=v135) /* arguments inferred */;
        } else {
            *(uint64_t*)v134 = *(uint64_t*)v132;
        }
        v136 = v133 + 1;
        v122 = *(uint64_t **)v14;
    } else {
        v136 = 0;
        v135 = 0;
        v134 = 0;
    }
    struct s_8b98c0_4 *v137 = (struct s_8b98c0_4 *)*(uint64_t*)v44;
    uint64_t v138 = v137->field_8;
    uint64_t v139 = v137->field_0;
    uint64_t v140 = v137->field_10;
    if (v138 != 0) {
        *(uint64_t*)v8 = v134;
        uint64_t v141 = v1 - 0x180;
        *(uint64_t*)v141 = v135;
        uint64_t v142 = v1 - 0x188;
        *(uint64_t*)v142 = v136;
        uint64_t v143;
        uint64_t v144 = strings_Join(v139, v138, v140, 0x94c6f9, 3, &rbx=v143) /* arguments inferred */;
        v146 = runtime_concatstring2(0, 0x9559af, 0x10, v144, /*?*/ v143, &rbx=v145) /* arguments inferred */;
        v147 = *(uint64_t*)v142;
        v136 = v147 + 1;
        v135 = *(uint64_t*)v141;
        if (v135 < v136) {
            uint64_t v148 = v1 - 0x110;
            *(uint64_t*)v148 = v146;
            uint64_t v149 = v1 - 0x160;
            *(uint64_t*)v149 = v145;
            uint64_t v150;
            v134 = runtime_growslice(0x8ec380, *(uint64_t*)v8, v147, v135, v136, &rbx=v150, &rcx=v135) /* arguments inferred */;
            v136 = v150 + 1;
            v145 = *(uint64_t*)v149;
            v146 = *(uint64_t*)v148;
            v147 = *(uint64_t*)v142;
        } else {
            v134 = *(uint64_t*)v8;
        }
        uint64_t v151 = v134 + (v147 << 4);
        *(uint64_t*)(v151 + 8) = v145;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrier(v146) /* arguments inferred */;
        } else {
            *(uint64_t*)v151 = v146;
        }
        v122 = *(uint64_t **)v14;
    }
    if (v136 != 0) {
        uint64_t v152 = v1 - 0x180;
        *(uint64_t*)v152 = v135;
        uint64_t v153 = v1 - 0x188;
        *(uint64_t*)v153 = v136;
        *(uint64_t*)v8 = v134;
        struct s_8b98c0_5 *v154 = (struct s_8b98c0_5 *)runtime_mapaccess1_faststr(0x8fd7e0, *(uint64_t*)v99, 0x94c540, 3, v134) /* arguments inferred */;
        struct s_8b98c0_6 *v155 = v154->field_8;
        if (v154->field_0 != 0x8ec380) {
            runtime_panicdottypeE(v154->field_0, 0x8ec380, 0x8f6560) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v156 = v1 - 0x110;
        *(uint64_t*)v156 = v155->field_0;
        uint64_t v157 = v155->field_8;
        *(uint64_t*)(v1 - 0x160) = v157;
        uint64_t v158 = strings_Join(*(uint64_t*)v8, *(uint64_t*)v153, *(uint64_t*)v152, 0x94c6f9, 3, v157) /* arguments inferred */;
        uint64_t v159 = runtime_concatstring4(0, *(uint64_t*)v156, *(uint64_t*)(v1 - 0x160), 0x94c6f0, 3, v158) /* arguments inferred */;
        *(uint64_t*)v102 = runtime_convTstring(v159) /* arguments inferred */;
        uint64_t *v160 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v99, 0x94c540, 3) /* arguments inferred */;
        *v160 = 0x8ec380;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierDX(v160) /* arguments inferred */;
        } else {
            v160[1] = *(uint64_t*)v102;
        }
        v122 = *(uint64_t **)v14;
    }
    return main___gmServer__writeJSON(v122, *(uint64_t*)v10, *(uint64_t*)v9, 0xc8, 0x8fd7e0, *(uint64_t*)v99) /* arguments inferred */;
}
