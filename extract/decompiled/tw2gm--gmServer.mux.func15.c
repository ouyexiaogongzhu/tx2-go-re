struct s_8bed20_1 {
    uint16_t field_0;
    uint8_t field_2;
};
struct s_8bed20_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bed20_3 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bed20_4 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bed20_5 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bed20_6 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bed20_7 {
    uint64_t field_0;
    struct s_8bed20_8 *field_8;
};
struct s_8bed20_8 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bed20_9 {
    uint64_t field_0;
    struct s_8bed20_10 *field_8;
};
struct s_8bed20_10 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bed20_11 {
    uint64_t field_0;
    struct s_8bed20_12 *field_8;
};
struct s_8bed20_12 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bed20_13 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bed20_14 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bed20_15 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bed20_16 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bed20_17 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bed20_18 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bed20_19 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bed20_20 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bed20_21 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bed20_22 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bed20_23 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bed20_24 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bed20_25 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bed20_26 {
    uint64_t field_0;
    struct s_8bed20_27 *field_8;
};
struct s_8bed20_27 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bed20_28 {
    uint64_t field_0;
    struct s_8bed20_29 *field_8;
};
struct s_8bed20_29 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bed20_30 {
    uint8_t pad_0[0x10];
    uint64_t field_10;
    uint64_t field_18;
};
struct s_8bed20_31 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bed20_32 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 215 calls with inferred arguments
uint64_t main___gmServer__mux_func15(uint64_t rax, uint64_t rbx, uint64_t *rcx) {
    extern uint32_t g_e0ff30;
    uint8_t v323, v380;
    uint64_t v9, v54, v57, v60, v87, v177, v178, v179, v180, v181, v182, v183, v184, v185, v186, v187, v188, v189, v190, v191, v192, v193, v194, v195, v196, v197, v198, v202, v245, v246, v249, v250, v251, v253, v258, v270, v271, v274, v275, v276, v278, v283, v295, v296, v299, v300, v301, v303, v308, v359, v360, v363, v364, v373, v374, v379, v389, v393, v404, v405, v406, v407, v408, v410, v411, v412;
    uint128_t v203, v204, v205, v206, v207, v208, v209, v210, v211, v224, v228, v232, v236, v240, v257, v282, v307, v319, v326, v329, v332, v335, v338, v341, v344, v347, v350, v353, v356, v365, v366, v367, v368, v369, v370, v371, v372;
    int64_t v254;
    int64_t v279;
    int64_t v304;
    uint64_t *v69;
    uint64_t *v252;
    uint64_t *v277;
    uint64_t *v302;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    uint64_t v6 = rdx;
    uint64_t *v7 = rcx;
    uint64_t v8 = mxcsr;
    while (true) {
        v9 = v1 - 0x3a0;
        if (v9 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = (uint64_t)v7;
        runtime_morestack(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_8c1fd7 + 8);
        v4 = *(uint64_t*)(unknown_rsp_8c1fd7 + 0x10);
        v7 = *(uint64_t **)(unknown_rsp_8c1fd7 + 0x18);
        v1 = unknown_rsp_8c1fd7;
        v2 = unknown_r14_8c1fd7;
        v3 = unknown_rbp_8c1fd7;
        v6 = unknown_rdx_8c1fd7;
        v8 = unknown_mxcsr_8c1fd7;
    }
    uint64_t v10 = v1 - 8;
    *(uint64_t*)v10 = v3;
    uint64_t v11 = v1 + 0x10;
    *(uint64_t*)v11 = v4;
    uint64_t v12 = v1 + 8;
    *(uint64_t*)v12 = v5;
    uint64_t *v13 = *(uint64_t **)(v6 + 0x10);
    uint64_t v14 = *(uint64_t*)(v6 + 0x18);
    uint64_t v15 = v1 - 0x210;
    *(uint64_t*)v15 = v14;
    uint64_t v16 = *(uint64_t*)(v6 + 8);
    uint64_t v17 = v1 - 0x220;
    *(uint64_t*)v17 = v16;
    struct s_8bed20_1 *v18 = (struct s_8bed20_1 *)*v7;
    if (v7[1] != 3) {
    L_8beec8:
        uint64_t v19 = *v13;
        uint64_t v20;
        uint64_t v23;
        uint8_t v22;
        uint64_t v21 = ((uint64_t (*)())v19)(v7, v19, v7, v14, v13, v16, v18, &rbx=v20, &rcx=v23, &rdi=v22) /* arguments inferred */;
        if (v22 == 0) {
            uint64_t v24 = fmt_Errorf(0x95cd70, 0x15, 0, 0, 0) /* arguments inferred */;
            return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v15))(*(uint64_t*)v12, *(uint64_t*)v11, v24) /* arguments inferred */;
        }
        uint64_t v25 = v1 - 0x200;
        *(uint64_t*)v25 = v21;
        uint64_t v26 = v1 - 0x2c8;
        *(uint64_t*)v26 = v23;
        uint64_t v27 = v1 - 0x2d0;
        *(uint64_t*)v27 = v20;
        uint64_t v28 = runtime_newobject(0x916920) /* arguments inferred */;
        uint64_t v29 = v1 - 0x180;
        *(uint64_t*)v29 = v28;
        uint64_t v30 = runtime_newobject(0x8eba80) /* arguments inferred */;
        uint64_t v31 = v1 - 0x130;
        *(uint64_t*)v31 = v30;
        uint64_t v32 = runtime_newobject(0x8ea1c0) /* arguments inferred */;
        uint64_t v33 = v1 - 0x148;
        *(uint64_t*)v33 = v32;
        *(uint64_t*)(*(uint64_t*)v31) = 0;
        *(uint8_t*)v32 = 0;
        uint64_t v34 = runtime_newobject(0x8eab00) /* arguments inferred */;
        uint64_t v35 = v1 - 0x160;
        *(uint64_t*)v35 = v34;
        uint64_t v36 = runtime_newobject(0x8eab00) /* arguments inferred */;
        uint64_t v37 = v1 - 0x158;
        *(uint64_t*)v37 = v36;
        uint64_t v38 = runtime_newobject(0x8eab00) /* arguments inferred */;
        uint64_t v39 = v1 - 0x138;
        *(uint64_t*)v39 = v38;
        uint64_t v40 = runtime_newobject(0x8eab00) /* arguments inferred */;
        uint64_t v41 = v1 - 0x170;
        *(uint64_t*)v41 = v40;
        uint64_t v42 = runtime_newobject(0x8eab00) /* arguments inferred */;
        uint64_t v43 = v1 - 0x150;
        *(uint64_t*)v43 = v42;
        uint64_t *v44 = *(uint64_t **)v35;
        *v44 = 0;
        *(uint64_t*)(*(uint64_t*)v37) = 0;
        uint64_t *v45 = *(uint64_t **)v39;
        *v45 = 0;
        *(uint64_t*)(*(uint64_t*)v41) = 0;
        *(uint64_t*)v42 = 0;
        uint64_t v46 = runtime_newobject(0x8eba80, v45, v44) /* arguments inferred */;
        uint64_t v47 = v1 - 0x168;
        *(uint64_t*)v47 = v46;
        uint64_t v48 = runtime_newobject(0x8eba80) /* arguments inferred */;
        uint64_t v49 = v1 - 0x178;
        *(uint64_t*)v49 = v48;
        *(uint64_t*)(*(uint64_t*)v47) = 0;
        *(uint64_t*)v48 = 0;
        uint64_t v50 = runtime_newobject(0x8ec380) /* arguments inferred */;
        uint64_t v51 = v1 - 0x188;
        *(uint64_t*)v51 = v50;
        *(uint64_t*)v50 = 0;
        uint64_t v52 = runtime_newobject(0x8eab00) /* arguments inferred */;
        uint64_t v53 = v1 - 0x140;
        *(uint64_t*)v53 = v52;
        v54 = runtime_newobject(0x91f980) /* arguments inferred */;
        struct s_8bed20_30 *v55 = (struct s_8bed20_30 *)*(uint64_t*)v17;
        uint64_t v56 = v55->field_18;
        v57 = v55->field_10;
        if (v56 != 0) {
            uint64_t v58 = v1 - 0x190;
            *(uint64_t*)v58 = v54;
            uint64_t v59 = v1 - 0x258;
            *(uint64_t*)v59 = v56;
            v60 = 0;
            while (true) {
                uint64_t v61 = v1 - 0x260;
                *(uint64_t*)v61 = v60;
                uint64_t v62 = v1 - 0x1a0;
                *(uint64_t*)v62 = v57;
                uint64_t v63 = *(uint64_t*)v57;
                uint64_t v64 = v1 - 0x128;
                *(uint64_t*)v64 = v63;
                uint64_t v65 = v1 - 0x120;
                *(uint128_t*)v65 = *(uint128_t*)(v57 + 8);
                uint64_t v66 = v1 - 0x110;
                *(uint128_t*)v66 = *(uint128_t*)(v57 + 0x18);
                uint64_t v67;
                uint64_t v68;
                sync___WaitGroup__Add(v54, 1, v63, &rbx=v67, &rcx=v68) /* arguments inferred */;
                v69 = (uint64_t *)runtime_newobject(0x93f540, /*?*/ v67, /*?*/ v68) /* arguments inferred */;
                *v69 = 0x8c2060;
                if (g_e0ff30 != 0) {
                    uint64_t v70 = runtime_gcWriteBarrierDX(v69) /* arguments inferred */;
                    v69 = (uint64_t *)runtime_gcWriteBarrierBX(v70, *(uint64_t*)v17) /* arguments inferred */;
                } else {
                    v69[1] = *(uint64_t*)v58;
                    v69[2] = *(uint64_t*)v17;
                }
                uint64_t v71 = v1 - 0x1a8;
                *(uint64_t*)v71 = (uint64_t)v69;
                v69[4] = *(uint64_t*)v27;
                v69[5] = *(uint64_t*)v26;
                if (g_e0ff30 != 0) {
                    uint64_t v72 = runtime_gcWriteBarrierR9(v69) /* arguments inferred */;
                    uint64_t v73 = runtime_gcWriteBarrierR9(v72) /* arguments inferred */;
                    uint64_t v74 = runtime_gcWriteBarrierR9(v73) /* arguments inferred */;
                    uint64_t v75 = runtime_gcWriteBarrierR9(v74) /* arguments inferred */;
                    uint64_t v76 = runtime_gcWriteBarrierR9(v75) /* arguments inferred */;
                    uint64_t v77 = runtime_gcWriteBarrierR9(v76) /* arguments inferred */;
                    uint64_t v78 = runtime_gcWriteBarrierR9(v77) /* arguments inferred */;
                    uint64_t v79 = runtime_gcWriteBarrierR9(v78) /* arguments inferred */;
                    uint64_t v80 = runtime_gcWriteBarrierR9(v79) /* arguments inferred */;
                    uint64_t v81 = runtime_gcWriteBarrierR9(v80) /* arguments inferred */;
                    uint64_t v82 = runtime_gcWriteBarrierR9(v81) /* arguments inferred */;
                    uint64_t v83 = runtime_gcWriteBarrierR9(v82) /* arguments inferred */;
                    runtime_gcWriteBarrierR9(v83) /* arguments inferred */;
                } else {
                    v69[3] = *(uint64_t*)v25;
                    v69[6] = *(uint64_t*)v29;
                    v69[7] = *(uint64_t*)v31;
                    v69[8] = *(uint64_t*)v35;
                    v69[9] = *(uint64_t*)v37;
                    v69[0xa] = *(uint64_t*)v39;
                    v69[0xb] = *(uint64_t*)v41;
                    v69[0xc] = *(uint64_t*)v43;
                    v69[0xd] = *(uint64_t*)v53;
                    v69[0xe] = *(uint64_t*)v47;
                    v69[0xf] = *(uint64_t*)v49;
                    v69[0x10] = *(uint64_t*)v33;
                    v69[0x11] = *(uint64_t*)v51;
                }
                uint64_t v84 = v1 - 0x100;
                *(uint64_t*)v84 = *(uint64_t*)v64;
                uint64_t v85 = v1 - 0xf8;
                *(uint128_t*)v85 = *(uint128_t*)v65;
                uint64_t v86 = v1 - 0xe8;
                *(uint128_t*)v86 = *(uint128_t*)v66;
                v87 = runtime_newobject(0x9199c0) /* arguments inferred */;
                *(uint64_t*)v87 = 0x8c2000;
                if (g_e0ff30 != 0) {
                    v87 = runtime_gcWriteBarrierDX(v87) /* arguments inferred */;
                } else {
                    *(uint64_t*)(v87 + 8) = *(uint64_t*)v71;
                }
                if (g_e0ff30 != 0) {
                    uint64_t v88 = v1 - 0x1b0;
                    *(uint64_t*)v88 = v87;
                    runtime_typedmemmove(0x91d4c0, v87 + 0x10, v84) /* arguments inferred */;
                    v87 = *(uint64_t*)v88;
                } else {
                    *(uint64_t*)(v87 + 0x10) = *(uint64_t*)v84;
                    *(uint128_t*)(v87 + 0x18) = *(uint128_t*)v85;
                    *(uint128_t*)(v87 + 0x28) = *(uint128_t*)v86;
                }
                runtime_newproc(v87) /* arguments inferred */;
                v60 = *(uint64_t*)v61 + 1;
                if ((int64_t)*(uint64_t*)v59 <= (int64_t)v60) break;
                v57 = *(uint64_t*)v62 + 0x28;
                v54 = *(uint64_t*)v58;
            }
            v54 = *(uint64_t*)v58;
        }
        uint64_t v89 = sync___WaitGroup__Wait(v54) /* arguments inferred */;
        uint64_t v90 = runtime_makemap_small(v89) /* arguments inferred */;
        uint64_t v91 = v1 - 0x238;
        *(uint64_t*)v91 = v90;
        uint64_t *v92 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, v90, 0x94c153, 2) /* arguments inferred */;
        *v92 = 0x8ea1c0;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierDX(v92) /* arguments inferred */;
        } else {
            v92[1] = 0xd81128;
        }
        uint64_t v93 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v35)) /* arguments inferred */;
        uint64_t v94 = v1 - 0x198;
        *(uint64_t*)v94 = v93;
        uint64_t *v95 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v91, 0x94c4f5, 3) /* arguments inferred */;
        *v95 = 0x8eab00;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierDX(v95) /* arguments inferred */;
        } else {
            v95[1] = *(uint64_t*)v94;
        }
        *(uint64_t*)v94 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v37)) /* arguments inferred */;
        uint64_t *v96 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v91, 0x94c9ef, 4) /* arguments inferred */;
        *v96 = 0x8eab00;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierDX(v96) /* arguments inferred */;
        } else {
            v96[1] = *(uint64_t*)v94;
        }
        *(uint64_t*)v94 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v39)) /* arguments inferred */;
        uint64_t *v97 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v91, 0x94c4aa, 3) /* arguments inferred */;
        *v97 = 0x8eab00;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierDX(v97) /* arguments inferred */;
        } else {
            v97[1] = *(uint64_t*)v94;
        }
        *(uint64_t*)v94 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v41)) /* arguments inferred */;
        uint64_t *v98 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v91, 0x94c123, 2) /* arguments inferred */;
        *v98 = 0x8eab00;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierDX(v98) /* arguments inferred */;
        } else {
            v98[1] = *(uint64_t*)v94;
        }
        *(uint64_t*)v94 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v43)) /* arguments inferred */;
        uint64_t *v99 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v91, 0x94cf7e, 5) /* arguments inferred */;
        *v99 = 0x8eab00;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierDX(v99) /* arguments inferred */;
        } else {
            v99[1] = *(uint64_t*)v94;
        }
        *(uint64_t*)v94 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v53)) /* arguments inferred */;
        uint64_t *v100 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v91, 0x94e162, 7) /* arguments inferred */;
        *v100 = 0x8eab00;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierCX(v100) /* arguments inferred */;
        } else {
            v100[1] = *(uint64_t*)v94;
        }
        *(uint64_t*)v94 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v47)) /* arguments inferred */;
        uint64_t *v101 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v91, 0x94f5d5, 9) /* arguments inferred */;
        *v101 = 0x8eba80;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierDX(v101) /* arguments inferred */;
        } else {
            v101[1] = *(uint64_t*)v94;
        }
        *(uint64_t*)v94 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v49)) /* arguments inferred */;
        uint64_t *v102 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v91, 0x95007b, 0xa) /* arguments inferred */;
        *v102 = 0x8eba80;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierDX(v102) /* arguments inferred */;
        } else {
            v102[1] = *(uint64_t*)v94;
        }
        *(uint64_t*)v94 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v31)) /* arguments inferred */;
        uint64_t *v103 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v91, 0x94e123, 7) /* arguments inferred */;
        *v103 = 0x8eba80;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierDX(v103) /* arguments inferred */;
        } else {
            v103[1] = *(uint64_t*)v94;
        }
        *(uint64_t*)v94 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v31)) /* arguments inferred */;
        uint64_t *v104 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v91, 0x94ecff, 8) /* arguments inferred */;
        *v104 = 0x8eba80;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierDX(v104) /* arguments inferred */;
        } else {
            v104[1] = *(uint64_t*)v94;
        }
        *(uint64_t*)v94 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v17 + 0x18)) /* arguments inferred */;
        uint64_t *v105 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v91, 0x94f665, 9) /* arguments inferred */;
        *v105 = 0x8eba80;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierDX(v105) /* arguments inferred */;
        } else {
            v105[1] = *(uint64_t*)v94;
        }
        uint64_t v106 = v1 - 0x258;
        *(uint64_t*)v106 = *(uint8_t*)(*(uint64_t*)v33);
        uint64_t *v107 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v91, 0x94e177, 7) /* arguments inferred */;
        *v107 = 0x8ea1c0;
        uint64_t v108 = *(uint64_t*)v106 * 8 + 0xd81120;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierDX(v107) /* arguments inferred */;
        } else {
            v107[1] = v108;
        }
        uint64_t *v109 = *(uint64_t **)v17;
        *(uint64_t*)v106 = v109[3];
        uint64_t v110 = v1 - 0xd8;
        *(uint128_t*)v110 = unknown_xmm15_8bf620;
        uint64_t v111 = v1 - 0xc8;
        *(uint128_t*)v111 = unknown_xmm15_8bf620;
        uint64_t v112 = v1 - 0xb8;
        *(uint128_t*)v112 = unknown_xmm15_8bf620;
        uint64_t *v113 = *(uint64_t **)v31;
        uint64_t v114 = runtime_convT64(*v113, v113, v109) /* arguments inferred */;
        *(uint64_t*)v110 = 0x8eba80;
        uint64_t v115 = v1 - 0xd0;
        *(uint64_t*)v115 = v114;
        uint64_t v116 = runtime_convT64(*(uint64_t*)v106) /* arguments inferred */;
        *(uint64_t*)v111 = 0x8eba80;
        uint64_t v117 = v1 - 0xc0;
        *(uint64_t*)v117 = v116;
        uint64_t v118 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v47)) /* arguments inferred */;
        *(uint64_t*)v112 = 0x8eba80;
        uint64_t v119 = v1 - 0xb0;
        *(uint64_t*)v119 = v118;
        uint64_t v120 = fmt_Sprintf(0x971be5, 0x44, v110, 3, 3) /* arguments inferred */;
        *(uint64_t*)v94 = runtime_convTstring(v120) /* arguments inferred */;
        uint64_t *v121 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v91, 0x94c540, 3) /* arguments inferred */;
        *v121 = 0x8ec380;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierDX(v121) /* arguments inferred */;
        } else {
            v121[1] = *(uint64_t*)v94;
        }
        struct s_8bed20_31 *v122 = (struct s_8bed20_31 *)*(uint64_t*)v51;
        if (v122->field_8 != 0) {
            *(uint64_t*)v94 = runtime_convTstring(v122->field_0, v122->field_8) /* arguments inferred */;
            uint64_t *v123 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v91, 0x94e42c, 7) /* arguments inferred */;
            *v123 = 0x8ec380;
            if (g_e0ff30 != 0) {
                runtime_gcWriteBarrierDX(v123) /* arguments inferred */;
            } else {
                v123[1] = *(uint64_t*)v94;
            }
            uint64_t *v124 = *(uint64_t **)v17;
            *(uint64_t*)v106 = v124[3];
            *(uint128_t*)v110 = unknown_xmm15_8bf7c8;
            *(uint128_t*)v111 = unknown_xmm15_8bf7c8;
            *(uint128_t*)v112 = unknown_xmm15_8bf7c8;
            uint64_t *v125 = *(uint64_t **)v31;
            uint64_t v126 = runtime_convT64(*v125, v125, v124) /* arguments inferred */;
            *(uint64_t*)v110 = 0x8eba80;
            *(uint64_t*)v115 = v126;
            uint64_t v127 = runtime_convT64(*(uint64_t*)v106) /* arguments inferred */;
            *(uint64_t*)v111 = 0x8eba80;
            *(uint64_t*)v117 = v127;
            struct s_8bed20_32 *v128 = (struct s_8bed20_32 *)*(uint64_t*)v51;
            uint64_t v129 = runtime_convTstring(v128->field_0, v128->field_8, v128) /* arguments inferred */;
            *(uint64_t*)v112 = 0x8ec380;
            *(uint64_t*)v119 = v129;
            uint64_t v130 = fmt_Sprintf(0x972c7e, 0x4e, v110, 3, 3) /* arguments inferred */;
            *(uint64_t*)v94 = runtime_convTstring(v130) /* arguments inferred */;
            uint64_t *v131 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v91, 0x94c540, 3) /* arguments inferred */;
            *v131 = 0x8ec380;
            if (g_e0ff30 != 0) {
                runtime_gcWriteBarrierDX(v131) /* arguments inferred */;
            } else {
                v131[1] = *(uint64_t*)v94;
            }
        }
        return main___gmServer__writeJSON(*(uint64_t*)v17, *(uint64_t*)v12, *(uint64_t*)v11, 0xc8, 0x8fd7e0, *(uint64_t*)v91) /* arguments inferred */;
    }
    if (v18->field_0 != 0x4547 || v18->field_2 != 0x54) goto L_8beec8;
    uint64_t v132;
    uint64_t v133 = main___gmServer__gather(v16, &g_9534a6, 0xf, v14, v13, v16, v18, &rbx=v132) /* arguments inferred */;
    uint64_t v134 = v1 - 0x248;
    *(uint64_t*)v134 = v133;
    uint64_t v135 = v1 - 0x3c8;
    *(uint64_t*)v135 = v132;
    uint64_t v136 = *(uint64_t*)(*(uint64_t*)v17 + 0x18);
    uint64_t v137 = v1 - 0x3d0;
    *(uint64_t*)v137 = v136;
    uint64_t v138 = runtime_makeslice(&g_93d960, 0, v136) /* arguments inferred */;
    uint64_t *v139 = *(uint64_t **)v17;
    uint64_t v140 = *(uint64_t*)v135;
    uint64_t *v141 = *(uint64_t **)v134;
    uint64_t v142 = *(uint64_t*)v137;
    uint64_t v143 = v1 - 0x370;
    *(uint64_t*)v143 = 0;
    uint64_t v144 = v1 - 0x320;
    *(uint64_t*)v144 = 0;
    uint64_t v145 = v1 - 0x208;
    *(uint64_t*)v145 = 0;
    uint64_t v146 = v1 - 0x318;
    *(uint64_t*)v146 = 0;
    uint64_t v147 = v1 - 0x3d8;
    *(uint64_t*)v147 = 0;
    uint64_t v148 = v1 - 0x2e0;
    *(uint64_t*)v148 = 0;
    uint64_t v149 = v1 - 0x3a8;
    *(uint64_t*)v149 = 0;
    uint64_t v150 = v1 - 0x360;
    *(uint64_t*)v150 = 0;
    uint64_t v151 = v1 - 0x218;
    *(uint64_t*)v151 = 0;
    *(uint64_t*)v9 = 0;
    uint64_t v152 = v1 - 0x230;
    *(uint64_t*)v152 = 0;
    uint64_t v153 = v1 - 0x3da;
    *(uint8_t*)v153 = 1;
    uint64_t v154 = 0;
    uint64_t v155 = 0;
    uint64_t v156 = 0;
    uint64_t v157 = 0;
    uint128_t v158 = 0;
    uint128_t v159 = 0;
    uint128_t v160 = 0;
    uint128_t v161 = 0;
    uint128_t v162 = 0;
    uint128_t v163 = 0;
    uint64_t v164 = 0;
    uint64_t v165 = 0;
    uint64_t v166 = 0;
    uint64_t v167 = 0;
    uint128_t v168 = 0;
    uint128_t v169 = 0;
    uint128_t v170 = 0;
    uint128_t v171 = 0;
    uint128_t v172 = 0;
    uint128_t v173 = 0;
    uint128_t v174 = 0;
    uint128_t v175 = 0;
    uint128_t v176 = 0;
    while (true) {
        v177 = v1 - 0x2b0;
        *(uint64_t*)v177 = v154;
        v178 = v1 - 0x2b8;
        *(uint64_t*)v178 = v164;
        v179 = v1 - 0x1f8;
        *(uint64_t*)v179 = v165;
        v180 = v1 - 0x378;
        *(uint64_t*)v180 = v166;
        v181 = v1 - 0x228;
        *(uint64_t*)v181 = v167;
        *(uint64_t*)v137 = v142;
        v182 = v1 - 0x250;
        *(uint64_t*)v182 = v138;
        v183 = v1 - 0x2d8;
        *(uint64_t*)v183 = v163;
        v184 = v1 - 0x328;
        *(uint64_t*)v184 = v162;
        v185 = v1 - 0x368;
        *(uint64_t*)v185 = v161;
        v186 = v1 - 0x2a8;
        *(uint64_t*)v186 = v160;
        v187 = v1 - 0x338;
        *(uint64_t*)v187 = v159;
        v188 = v1 - 0x340;
        *(uint64_t*)v188 = v158;
        v189 = v1 - 0x398;
        *(uint64_t*)v189 = v155;
        v190 = v1 - 0x2f0;
        *(uint64_t*)v190 = v176;
        v191 = v1 - 0x330;
        *(uint64_t*)v191 = v175;
        v192 = v1 - 0x380;
        *(uint64_t*)v192 = v174;
        v193 = v1 - 0x2f8;
        *(uint64_t*)v193 = v173;
        v194 = v1 - 0x310;
        *(uint64_t*)v194 = v172;
        v195 = v1 - 0x2c0;
        *(uint64_t*)v195 = v171;
        v196 = v1 - 0x2e8;
        *(uint64_t*)v196 = v170;
        v197 = v1 - 0x300;
        *(uint64_t*)v197 = v169;
        v198 = v1 - 0x308;
        *(uint64_t*)v198 = v168;
        if ((int64_t)v140 <= (int64_t)v156) break;
        uint64_t v199 = v141[v156];
        uint64_t v200 = v1 - 0xa8;
        uint64_t v201 = v1 - 0x430;
        *(uint64_t*)v201 = v10;
        sub_463634(v138, v155, v156, v1 - 0xc8, v140, v199, v157, v164, v165, &rbx=v202) /* arguments inferred */;
        v203 = __result_xmm8();
        v204 = __result_xmm9();
        v205 = __result_xmm10();
        v206 = __result_xmm4();
        v207 = __result_xmm5();
        v208 = __result_xmm0();
        v209 = __result_xmm1();
        v210 = __result_xmm2();
        v211 = __result_xmm3();
        v10 = *(uint64_t*)v201;
        uint64_t *v212 = v139 + 3 /* 0x18 bytes */;
        uint64_t *v213 = v139 + 2 /* 0x10 bytes */;
        uint64_t v214 = *v213;
        if (v156 >= *v212) {
            runtime_panicIndex(v156) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v215 = (v156 + v156 * 4) * 8;
        *(uint32_t*)v200 = *(uint32_t*)(v214 + v215);
        uint64_t v216 = *v213;
        if (v156 >= *v212) {
            runtime_panicIndex(v156) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v217 = v1 - 0x388;
        *(uint64_t*)v217 = v156;
        uint64_t *v218 = (uint64_t *)(v216 + v215);
        uint64_t v219 = v218[2];
        *(uint64_t*)(v1 - 0xa0) = v218[1];
        *(uint64_t*)(v1 - 0x98) = v219;
        if (v199 != 0) {
            uint64_t v220 = v1 - 0x240;
            *(uint64_t*)v220 = v199;
            uint64_t v221 = v1 - 0x3d9;
            *(uint8_t*)v221 = v157;
            *(uint8_t*)(v1 - 0x90) = 1;
            struct s_8bed20_2 *v222 = (struct s_8bed20_2 *)runtime_mapaccess1_faststr(&g_8fd7e0, v199, &g_94c4f5, 3) /* arguments inferred */;
            uint64_t *v223 = v222->field_8;
            v224 = (v222->field_0 != (uint64_t)&g_8eab00) ? 0 : (uint128_t)*v223;
            uint64_t v225 = v1 - 0x88;
            *(uint64_t*)v225 = v224;
            struct s_8bed20_3 *v226 = (struct s_8bed20_3 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v220, &g_94c9ef, 4, (uint64_t)&g_8eab00) /* arguments inferred */;
            uint64_t *v227 = v226->field_8;
            v228 = (v226->field_0 != (uint64_t)&g_8eab00) ? 0 : (uint128_t)*v227;
            uint64_t v229 = v1 - 0x80;
            *(uint64_t*)v229 = v228;
            struct s_8bed20_4 *v230 = (struct s_8bed20_4 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v220, &g_94c4aa, 3, (uint64_t)&g_8eab00) /* arguments inferred */;
            uint64_t *v231 = v230->field_8;
            v232 = (v230->field_0 != (uint64_t)&g_8eab00) ? 0 : (uint128_t)*v231;
            uint64_t v233 = v1 - 0x78;
            *(uint64_t*)v233 = v232;
            struct s_8bed20_5 *v234 = (struct s_8bed20_5 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v220, &g_94c123, 2, (uint64_t)&g_8eab00) /* arguments inferred */;
            uint64_t *v235 = v234->field_8;
            v236 = (v234->field_0 != (uint64_t)&g_8eab00) ? 0 : (uint128_t)*v235;
            uint64_t v237 = v1 - 0x70;
            *(uint64_t*)v237 = v236;
            struct s_8bed20_6 *v238 = (struct s_8bed20_6 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v220, &g_94cf7e, 5, (uint64_t)&g_8eab00) /* arguments inferred */;
            uint64_t *v239 = v238->field_8;
            v240 = (v238->field_0 != (uint64_t)&g_8eab00) ? 0 : (uint128_t)*v239;
            uint64_t v241 = v1 - 0x68;
            *(uint64_t*)v241 = v240;
            struct s_8bed20_7 *v242 = (struct s_8bed20_7 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v220, &g_94eaf7, 8, (uint64_t)&g_8eab00) /* arguments inferred */;
            struct s_8bed20_8 *v243 = v242->field_8;
            uint64_t v244 = v242->field_0;
            if (v244 != (uint64_t)&g_8e84c0) {
                v245 = 0;
                v246 = 0;
            } else {
                v246 = v243->field_0;
                v245 = v243->field_8;
            }
            if (v244 == (uint64_t)&g_8e84c0) {
                uint64_t v247 = v1 - 0x290;
                *(uint64_t*)v247 = v245;
                uint64_t v248 = v1 - 0x1e0;
                *(uint64_t*)v248 = v246;
                v249 = runtime_makeslice(&g_8eab00, 0, v245) /* arguments inferred */;
                v250 = *(uint64_t*)v247;
                if (v250 == 0) {
                    v251 = 0;
                } else {
                    v252 = *(uint64_t **)v248;
                    v253 = 0;
                    v251 = 0;
                    v254 = v250;
                    while (true) {
                        uint64_t *v255 = *(uint64_t **)(v252 + 1 /* 8 bytes */);
                        bool v256 = *v252 != (uint64_t)&g_8eab00;
                        v257 = (v256) ? 0 : (uint128_t)*v255;
                        if (!v256) {
                            v258 = v251 + 1;
                            if (v250 < v258) {
                                uint64_t v259 = v1 - 0x260;
                                *(uint64_t*)v259 = v253;
                                uint64_t v260 = v1 - 0x1d8;
                                *(uint64_t*)v260 = (uint64_t)v252;
                                uint64_t v261 = v1 - 0x348;
                                *(uint64_t*)v261 = v257;
                                uint64_t v262 = v1 - 0x3b0;
                                *(uint64_t*)v262 = v251;
                                uint64_t v263;
                                v249 = runtime_growslice((uint64_t)&g_8eab00, v249, v251, &rbx=v263, &rcx=v250) /* arguments inferred */;
                                v258 = v263 + 1;
                                v253 = *(uint64_t*)v259;
                                v251 = *(uint64_t*)v262;
                                v252 = *(uint64_t **)v260;
                                v257 = (uint128_t)*(uint64_t*)v261;
                                v254 = *(uint64_t*)v247;
                            }
                            *(uint64_t*)(v249 + v251 * 8) = v257;
                            v251 = v258;
                        }
                        v253 = v253 + 1;
                        if (v254 <= (int64_t)v253) break;
                        v252 = v252 + 2 /* 0x10 bytes */;
                    }
                }
            } else {
                v249 = 0;
                v250 = 0;
                v251 = 0;
            }
            uint64_t v264 = v1 - 0x60;
            *(uint64_t*)v264 = v249;
            uint64_t v265 = v1 - 0x58;
            *(uint64_t*)v265 = v251;
            uint64_t v266 = v1 - 0x50;
            *(uint64_t*)v266 = v250;
            struct s_8bed20_9 *v267 = (struct s_8bed20_9 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v220, &g_94e26c, 7) /* arguments inferred */;
            struct s_8bed20_10 *v268 = v267->field_8;
            uint64_t v269 = v267->field_0;
            if (v269 != (uint64_t)&g_8e84c0) {
                v270 = 0;
                v271 = 0;
            } else {
                v271 = v268->field_0;
                v270 = v268->field_8;
            }
            if (v269 == (uint64_t)&g_8e84c0) {
                uint64_t v272 = v1 - 0x298;
                *(uint64_t*)v272 = v270;
                uint64_t v273 = v1 - 0x1e8;
                *(uint64_t*)v273 = v271;
                v274 = runtime_makeslice(&g_8eab00, 0, v270) /* arguments inferred */;
                v275 = *(uint64_t*)v272;
                if (v275 == 0) {
                    v276 = 0;
                } else {
                    v277 = *(uint64_t **)v273;
                    v278 = 0;
                    v276 = 0;
                    v279 = v275;
                    while (true) {
                        uint64_t *v280 = *(uint64_t **)(v277 + 1 /* 8 bytes */);
                        bool v281 = *v277 != (uint64_t)&g_8eab00;
                        v282 = (v281) ? 0 : (uint128_t)*v280;
                        if (!v281) {
                            v283 = v276 + 1;
                            if (v275 < v283) {
                                uint64_t v284 = v1 - 0x260;
                                *(uint64_t*)v284 = v278;
                                uint64_t v285 = v1 - 0x1d0;
                                *(uint64_t*)v285 = (uint64_t)v277;
                                uint64_t v286 = v1 - 0x350;
                                *(uint64_t*)v286 = v282;
                                uint64_t v287 = v1 - 0x3b8;
                                *(uint64_t*)v287 = v276;
                                uint64_t v288;
                                v274 = runtime_growslice((uint64_t)&g_8eab00, v274, v276, &rbx=v288, &rcx=v275) /* arguments inferred */;
                                v283 = v288 + 1;
                                v278 = *(uint64_t*)v284;
                                v276 = *(uint64_t*)v287;
                                v277 = *(uint64_t **)v285;
                                v282 = (uint128_t)*(uint64_t*)v286;
                                v279 = *(uint64_t*)v272;
                            }
                            *(uint64_t*)(v274 + v276 * 8) = v282;
                            v276 = v283;
                        }
                        v278 = v278 + 1;
                        if (v279 <= (int64_t)v278) break;
                        v277 = v277 + 2 /* 0x10 bytes */;
                    }
                }
            } else {
                v274 = 0;
                v275 = 0;
                v276 = 0;
            }
            uint64_t v289 = v1 - 0x48;
            *(uint64_t*)v289 = v274;
            uint64_t v290 = v1 - 0x40;
            *(uint64_t*)v290 = v276;
            uint64_t v291 = v1 - 0x38;
            *(uint64_t*)v291 = v275;
            struct s_8bed20_11 *v292 = (struct s_8bed20_11 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v220, &g_94ffb3, 0xa) /* arguments inferred */;
            struct s_8bed20_12 *v293 = v292->field_8;
            uint64_t v294 = v292->field_0;
            if (v294 != (uint64_t)&g_8e84c0) {
                v295 = 0;
                v296 = 0;
            } else {
                v296 = v293->field_0;
                v295 = v293->field_8;
            }
            if (v294 == (uint64_t)&g_8e84c0) {
                uint64_t v297 = v1 - 0x2a0;
                *(uint64_t*)v297 = v295;
                uint64_t v298 = v1 - 0x1f0;
                *(uint64_t*)v298 = v296;
                v299 = runtime_makeslice(&g_8eab00, 0, v295) /* arguments inferred */;
                v300 = *(uint64_t*)v297;
                if (v300 == 0) {
                    v301 = 0;
                } else {
                    v302 = *(uint64_t **)v298;
                    v303 = 0;
                    v301 = 0;
                    v304 = v300;
                    while (true) {
                        uint64_t *v305 = *(uint64_t **)(v302 + 1 /* 8 bytes */);
                        bool v306 = *v302 != (uint64_t)&g_8eab00;
                        v307 = (v306) ? 0 : (uint128_t)*v305;
                        if (!v306) {
                            v308 = v301 + 1;
                            if (v300 < v308) {
                                uint64_t v309 = v1 - 0x260;
                                *(uint64_t*)v309 = v303;
                                uint64_t v310 = v1 - 0x1c8;
                                *(uint64_t*)v310 = (uint64_t)v302;
                                uint64_t v311 = v1 - 0x358;
                                *(uint64_t*)v311 = v307;
                                uint64_t v312 = v1 - 0x3c0;
                                *(uint64_t*)v312 = v301;
                                uint64_t v313;
                                v299 = runtime_growslice((uint64_t)&g_8eab00, v299, v301, &rbx=v313, &rcx=v300) /* arguments inferred */;
                                v308 = v313 + 1;
                                v303 = *(uint64_t*)v309;
                                v301 = *(uint64_t*)v312;
                                v302 = *(uint64_t **)v310;
                                v307 = (uint128_t)*(uint64_t*)v311;
                                v304 = *(uint64_t*)v297;
                            }
                            *(uint64_t*)(v299 + v301 * 8) = v307;
                            v301 = v308;
                        }
                        v303 = v303 + 1;
                        if (v304 <= (int64_t)v303) break;
                        v302 = v302 + 2 /* 0x10 bytes */;
                    }
                }
            } else {
                v299 = 0;
                v300 = 0;
                v301 = 0;
            }
            uint64_t v314 = v1 - 0x30;
            *(uint64_t*)v314 = v299;
            uint64_t v315 = v1 - 0x28;
            *(uint64_t*)v315 = v301;
            uint64_t v316 = v1 - 0x20;
            *(uint64_t*)v316 = v300;
            struct s_8bed20_13 *v317 = (struct s_8bed20_13 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v220, &g_94e162, 7) /* arguments inferred */;
            uint64_t *v318 = v317->field_8;
            v319 = (v317->field_0 != (uint64_t)&g_8eab00) ? 0 : (uint128_t)*v318;
            uint64_t v320 = v1 - 0x18;
            *(uint64_t*)v320 = v319;
            struct s_8bed20_14 *v321 = (struct s_8bed20_14 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v220, &g_94d911, 6, (uint64_t)&g_8eab00) /* arguments inferred */;
            uint8_t *v322 = v321->field_8;
            v323 = (v321->field_0 != (uint64_t)&g_8ea1c0) ? 0 : *v322;
            *(uint8_t*)(v1 - 0x10) = v323;
            if (*(uint8_t*)v221 == 0) {
                struct s_8bed20_15 *v324 = (struct s_8bed20_15 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v220, &g_94d7a9, 6, (uint64_t)&g_8ea1c0) /* arguments inferred */;
                uint64_t *v325 = v324->field_8;
                v326 = (v324->field_0 != (uint64_t)&g_8eab00) ? 0 : (uint128_t)*v325;
                *(uint64_t*)v198 = v326;
                struct s_8bed20_16 *v327 = (struct s_8bed20_16 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v220, &g_94e1c4, 7, (uint64_t)&g_8eab00) /* arguments inferred */;
                uint64_t *v328 = v327->field_8;
                v329 = (v327->field_0 != 0x8eab00) ? 0 : (uint128_t)*v328;
                *(uint64_t*)v197 = v329;
                struct s_8bed20_17 *v330 = (struct s_8bed20_17 *)runtime_mapaccess1_faststr(0x8fd7e0, *(uint64_t*)v220, 0x94d7a3, 6, 0x8eab00) /* arguments inferred */;
                uint64_t *v331 = v330->field_8;
                v332 = (v330->field_0 != 0x8eab00) ? 0 : (uint128_t)*v331;
                *(uint64_t*)v196 = v332;
                struct s_8bed20_18 *v333 = (struct s_8bed20_18 *)runtime_mapaccess1_faststr(0x8fd7e0, *(uint64_t*)v220, 0x94d719, 6, 0x8eab00) /* arguments inferred */;
                uint64_t *v334 = v333->field_8;
                v335 = (v333->field_0 != 0x8eab00) ? 0 : (uint128_t)*v334;
                *(uint64_t*)v195 = v335;
                struct s_8bed20_19 *v336 = (struct s_8bed20_19 *)runtime_mapaccess1_faststr(0x8fd7e0, *(uint64_t*)v220, 0x94cf65, 5, 0x8eab00) /* arguments inferred */;
                uint64_t *v337 = v336->field_8;
                v338 = (v336->field_0 != 0x8eab00) ? 0 : (uint128_t)*v337;
                *(uint64_t*)v194 = v338;
                struct s_8bed20_20 *v339 = (struct s_8bed20_20 *)runtime_mapaccess1_faststr(0x8fd7e0, *(uint64_t*)v220, 0x94ebdf, 8, 0x8eab00) /* arguments inferred */;
                uint64_t *v340 = v339->field_8;
                v341 = (v339->field_0 != 0x8eab00) ? 0 : (uint128_t)*v340;
                *(uint64_t*)v193 = v341;
                struct s_8bed20_21 *v342 = (struct s_8bed20_21 *)runtime_mapaccess1_faststr(0x8fd7e0, *(uint64_t*)v220, 0x94d03c, 5, 0x8eab00) /* arguments inferred */;
                uint64_t *v343 = v342->field_8;
                v344 = (v342->field_0 != 0x8eab00) ? 0 : (uint128_t)*v343;
                *(uint64_t*)v192 = v344;
                struct s_8bed20_22 *v345 = (struct s_8bed20_22 *)runtime_mapaccess1_faststr(0x8fd7e0, *(uint64_t*)v220, 0x94ebf7, 8, 0x8eab00) /* arguments inferred */;
                uint64_t *v346 = v345->field_8;
                v347 = (v345->field_0 != 0x8eab00) ? 0 : (uint128_t)*v346;
                *(uint64_t*)v191 = v347;
                struct s_8bed20_23 *v348 = (struct s_8bed20_23 *)runtime_mapaccess1_faststr(0x8fd7e0, *(uint64_t*)v220, 0x94ff9f, 0xa, 0x8eab00) /* arguments inferred */;
                uint64_t *v349 = v348->field_8;
                v350 = (v348->field_0 != 0x8eab00) ? 0 : (uint128_t)*v349;
                *(uint64_t*)v190 = v350;
                struct s_8bed20_24 *v351 = (struct s_8bed20_24 *)runtime_mapaccess1_faststr(0x8fd7e0, *(uint64_t*)v220, 0x94ff4f, 0xa, 0x8eab00) /* arguments inferred */;
                uint64_t *v352 = v351->field_8;
                v353 = (v351->field_0 != 0x8eab00) ? 0 : (uint128_t)*v352;
                *(uint64_t*)v148 = v353;
                struct s_8bed20_25 *v354 = (struct s_8bed20_25 *)runtime_mapaccess1_faststr(0x8fd7e0, *(uint64_t*)v220, 0x94c537, 3, 0x8eab00) /* arguments inferred */;
                uint64_t *v355 = v354->field_8;
                v356 = (v354->field_0 != 0x8eab00) ? 0 : (uint128_t)*v355;
                *(uint64_t*)v149 = v356;
                struct s_8bed20_26 *v357 = (struct s_8bed20_26 *)runtime_mapaccess1_faststr(0x8fd7e0, *(uint64_t*)v220, 0x94ec27, 8, 0x8eab00) /* arguments inferred */;
                struct s_8bed20_27 *v358 = v357->field_8;
                if (v357->field_0 != 0x8ec380) {
                    v359 = 0;
                    v360 = 0;
                } else {
                    v360 = v358->field_0;
                    v359 = v358->field_8;
                }
                *(uint64_t*)v150 = v359;
                *(uint64_t*)v151 = v360;
                struct s_8bed20_28 *v361 = (struct s_8bed20_28 *)runtime_mapaccess1_faststr(0x8fd7e0, *(uint64_t*)v220, 0x94e2e3, 7, 0x8ec380, v360) /* arguments inferred */;
                struct s_8bed20_29 *v362 = v361->field_8;
                if (v361->field_0 != 0x8ec380) {
                    v363 = 0;
                    v364 = 0;
                } else {
                    v364 = v362->field_0;
                    v363 = v362->field_8;
                }
                v365 = (uint128_t)*(uint64_t*)v198;
                v366 = (uint128_t)*(uint64_t*)v197;
                v203 = (uint128_t)*(uint64_t*)v196;
                v204 = (uint128_t)*(uint64_t*)v195;
                v205 = (uint128_t)*(uint64_t*)v194;
                v367 = (uint128_t)*(uint64_t*)v193;
                v368 = (uint128_t)*(uint64_t*)v192;
                v369 = (uint128_t)*(uint64_t*)v191;
                v370 = (uint128_t)*(uint64_t*)v190;
                v371 = (uint128_t)*(uint64_t*)v148;
                v372 = (uint128_t)*(uint64_t*)v149;
                v373 = *(uint64_t*)v150;
                v374 = *(uint64_t*)v151;
            } else {
                v365 = (uint128_t)*(uint64_t*)v198;
                v366 = (uint128_t)*(uint64_t*)v197;
                v203 = (uint128_t)*(uint64_t*)v196;
                v204 = (uint128_t)*(uint64_t*)v195;
                v205 = (uint128_t)*(uint64_t*)v194;
                v367 = (uint128_t)*(uint64_t*)v193;
                v368 = (uint128_t)*(uint64_t*)v192;
                v369 = (uint128_t)*(uint64_t*)v191;
                v370 = (uint128_t)*(uint64_t*)v190;
                v371 = (uint128_t)*(uint64_t*)v148;
                v372 = (uint128_t)*(uint64_t*)v149;
                v373 = *(uint64_t*)v150;
                v374 = *(uint64_t*)v151;
                v363 = *(uint64_t*)v9;
                v364 = *(uint64_t*)v152;
            }
            *(uint64_t*)v191 = v369;
            *(uint64_t*)v192 = v368;
            if (*(uint64_t*)v189 != 0) {
                uint64_t v375 = v1 - 0x268;
                *(uint64_t*)v375 = v203;
                uint64_t v376 = v1 - 0x270;
                *(uint64_t*)v376 = v366;
                uint64_t v377 = v1 - 0x278;
                *(uint64_t*)v377 = v365;
                v208 = (uint128_t)*(uint64_t*)v188;
                flags_t v378 = __x86_float_bits64_compare_unordered__flags(mxcsr=v8, xmm12=v208, src=(uint64_t)*(uint64_t*)v225);
                if (__x86_cond_ne(v378) || !__x86_cond_np(v378)) {
                    v165 = *(uint64_t*)v179;
                    v379 = *(uint64_t*)v180;
                    v209 = (uint128_t)*(uint64_t*)v187;
                    v210 = (uint128_t)*(uint64_t*)v186;
                    v380 = 0;
                } else {
                    v209 = (uint128_t)*(uint64_t*)v187;
                    flags_t v381 = __x86_float_bits64_compare_unordered__flags(mxcsr=v8, xmm13=v209, src=(uint64_t)*(uint64_t*)v229);
                    if (__x86_cond_ne(v381) || !__x86_cond_np(v381)) {
                        v165 = *(uint64_t*)v179;
                        v379 = *(uint64_t*)v180;
                        v210 = (uint128_t)*(uint64_t*)v186;
                        v380 = 0;
                    } else {
                        v210 = (uint128_t)*(uint64_t*)v186;
                        flags_t v382 = __x86_float_bits64_compare_unordered__flags(mxcsr=v8, xmm14=v210, src=(uint64_t)*(uint64_t*)v233);
                        if (__x86_cond_ne(v382) || !__x86_cond_np(v382)) {
                            v165 = *(uint64_t*)v179;
                            v379 = *(uint64_t*)v180;
                            v380 = 0;
                        } else {
                            flags_t v383 = __x86_float_bits64_compare_unordered__flags(mxcsr=v8, xmm0=(uint128_t)*(uint64_t*)v185, src=(uint64_t)*(uint64_t*)v237);
                            if (__x86_cond_ne(v383) || !__x86_cond_np(v383)) {
                                v165 = *(uint64_t*)v179;
                                v379 = *(uint64_t*)v180;
                                v380 = 0;
                            } else {
                                flags_t v384 = __x86_float_bits64_compare_unordered__flags(mxcsr=v8, xmm1=(uint128_t)*(uint64_t*)v184, src=(uint64_t)*(uint64_t*)v241);
                                if (__x86_cond_ne(v384) || !__x86_cond_np(v384)) {
                                    v165 = *(uint64_t*)v179;
                                    v379 = *(uint64_t*)v180;
                                    v380 = 0;
                                } else {
                                    flags_t v385 = __x86_float_bits64_compare_unordered__flags(mxcsr=v8, xmm2=(uint128_t)*(uint64_t*)v183, src=(uint64_t)*(uint64_t*)v320);
                                    if (__x86_cond_ne(v385) || !__x86_cond_np(v385)) {
                                        v165 = *(uint64_t*)v179;
                                        v379 = *(uint64_t*)v180;
                                        v380 = 0;
                                    } else {
                                        int64_t v386 = *(uint64_t*)v265;
                                        uint64_t v387 = *(uint64_t*)v264;
                                        if (*(uint64_t*)v178 == v386) {
                                            uint64_t v388 = v1 - 0x280;
                                            *(uint64_t*)v388 = v204;
                                            v165 = *(uint64_t*)v179;
                                            v389 = 0;
                                            while (true) {
                                                if ((int64_t)v389 >= v386) {
                                                    int64_t v390 = *(uint64_t*)v290;
                                                    uint64_t v391 = *(uint64_t*)v289;
                                                    v379 = *(uint64_t*)v180;
                                                    if (v379 == v390) {
                                                        uint64_t v392 = *(uint64_t*)v181;
                                                        v393 = 0;
                                                        while (true) {
                                                            if ((int64_t)v393 >= v390) {
                                                                int64_t v394 = *(uint64_t*)v315;
                                                                uint64_t v395 = *(uint64_t*)v314;
                                                                if (*(uint64_t*)v144 == v394) {
                                                                    uint64_t v396 = v1 - 0x1c0;
                                                                    *(uint64_t*)v396 = v364;
                                                                    uint64_t v397 = v1 - 0x390;
                                                                    *(uint64_t*)v397 = 0;
                                                                    while (true) {
                                                                        if ((int64_t)*(uint64_t*)v397 >= v394) {
                                                                            v364 = *(uint64_t*)v396;
                                                                            v380 = *(uint8_t*)v153;
                                                                            break;
                                                                        }
                                                                        uint64_t v398 = *(uint64_t*)v397 * 8;
                                                                        flags_t v399 = __x86_float_bits64_compare_unordered__flags(mxcsr=v8, xmm3=(uint128_t)*(uint64_t*)(*(uint64_t*)v145 + v398), src=(uint64_t)*(uint64_t*)(v395 + v398));
                                                                        if (__x86_cond_ne(v399) || !__x86_cond_np(v399)) {
                                                                            v364 = *(uint64_t*)v396;
                                                                            v204 = (uint128_t)*(uint64_t*)v388;
                                                                            v380 = 0;
                                                                            break;
                                                                        }
                                                                        v204 = (uint128_t)*(uint64_t*)v388;
                                                                        *(uint64_t*)v397 = *(uint64_t*)v397 + 1;
                                                                    }
                                                                    break;
                                                                }
                                                                v380 = 0;
                                                                break;
                                                            }
                                                            uint64_t v400 = v393 * 8;
                                                            flags_t v401 = __x86_float_bits64_compare_unordered__flags(mxcsr=v8, xmm3=(uint128_t)*(uint64_t*)(v392 + v400), src=(uint64_t)*(uint64_t*)(v391 + v400));
                                                            if (__x86_cond_ne(v401) || !__x86_cond_np(v401)) {
                                                                v204 = (uint128_t)*(uint64_t*)v388;
                                                                v380 = 0;
                                                                break;
                                                            }
                                                            v393 = v393 + 1;
                                                            v204 = (uint128_t)*(uint64_t*)v388;
                                                        }
                                                        break;
                                                    }
                                                    v380 = 0;
                                                    break;
                                                }
                                                uint64_t v402 = v389 * 8;
                                                flags_t v403 = __x86_float_bits64_compare_unordered__flags(mxcsr=v8, xmm3=(uint128_t)*(uint64_t*)(v165 + v402), src=(uint64_t)*(uint64_t*)(v387 + v402));
                                                if (__x86_cond_ne(v403) || !__x86_cond_np(v403)) {
                                                    v379 = *(uint64_t*)v180;
                                                    v204 = (uint128_t)*(uint64_t*)v388;
                                                    v380 = 0;
                                                    break;
                                                }
                                                v389 = v389 + 1;
                                                v204 = (uint128_t)*(uint64_t*)v388;
                                            }
                                        } else {
                                            v165 = *(uint64_t*)v179;
                                            v379 = *(uint64_t*)v180;
                                            v380 = 0;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                v365 = (uint128_t)*(uint64_t*)v377;
                v366 = (uint128_t)*(uint64_t*)v376;
                v203 = (uint128_t)*(uint64_t*)v375;
                v211 = (uint128_t)*(uint64_t*)v185;
                v206 = (uint128_t)*(uint64_t*)v184;
                v207 = (uint128_t)*(uint64_t*)v183;
                v404 = *(uint64_t*)v177;
                v405 = *(uint64_t*)v181;
                v406 = *(uint64_t*)v146;
                v407 = *(uint64_t*)v144;
                v408 = *(uint64_t*)v145;
                *(uint8_t*)v153 = v380;
                v164 = *(uint64_t*)v178;
            } else {
                v208 = (uint128_t)*(uint64_t*)v225;
                v209 = (uint128_t)*(uint64_t*)v229;
                v210 = (uint128_t)*(uint64_t*)v233;
                v211 = (uint128_t)*(uint64_t*)v237;
                v206 = (uint128_t)*(uint64_t*)v241;
                v207 = (uint128_t)*(uint64_t*)v320;
                v165 = *(uint64_t*)v264;
                v164 = *(uint64_t*)v265;
                v404 = *(uint64_t*)v266;
                v405 = *(uint64_t*)v289;
                v379 = *(uint64_t*)v290;
                *(uint64_t*)v143 = *(uint64_t*)v291;
                v408 = *(uint64_t*)v314;
                v407 = *(uint64_t*)v315;
                v406 = *(uint64_t*)v316;
            }
            v202 = *(uint64_t*)v189 + 1;
            uint64_t v409 = v1 - 0x288;
            *(uint64_t*)v409 = v373;
            *(uint8_t*)(v1 - 0x3db) = 1;
            v410 = *(uint64_t*)v409;
        } else {
            *(uint8_t*)(v1 - 0x3db) = v157;
            v164 = *(uint64_t*)v178;
            v406 = *(uint64_t*)v146;
            v407 = *(uint64_t*)v144;
            v408 = *(uint64_t*)v145;
            v365 = (uint128_t)*(uint64_t*)v198;
            v366 = (uint128_t)*(uint64_t*)v197;
            v367 = (uint128_t)*(uint64_t*)v193;
            v370 = (uint128_t)*(uint64_t*)v190;
            v371 = (uint128_t)*(uint64_t*)v148;
            v372 = (uint128_t)*(uint64_t*)v149;
            v410 = *(uint64_t*)v150;
            v374 = *(uint64_t*)v151;
            v363 = *(uint64_t*)v9;
            v364 = *(uint64_t*)v152;
            v404 = unknown_r12_8bfe8a;
            v379 = unknown_r13_8bfe8a;
            v405 = unknown_r15_8bfe8a;
        }
        *(uint64_t*)v150 = v410;
        *(uint64_t*)v151 = v374;
        *(uint64_t*)v9 = v363;
        *(uint64_t*)v152 = v364;
        *(uint64_t*)v177 = v404;
        *(uint64_t*)v178 = v164;
        *(uint64_t*)v179 = v165;
        *(uint64_t*)v180 = v379;
        *(uint64_t*)v146 = v406;
        *(uint64_t*)v144 = v407;
        *(uint64_t*)v145 = v408;
        *(uint64_t*)v181 = v405;
        *(uint64_t*)v183 = v207;
        *(uint64_t*)v184 = v206;
        *(uint64_t*)v185 = v211;
        *(uint64_t*)v186 = v210;
        *(uint64_t*)v187 = v209;
        *(uint64_t*)v188 = v208;
        *(uint64_t*)v189 = v202;
        *(uint64_t*)v149 = v372;
        *(uint64_t*)v148 = v371;
        *(uint64_t*)v190 = v370;
        *(uint64_t*)v193 = v367;
        *(uint64_t*)v194 = v205;
        *(uint64_t*)v195 = v204;
        *(uint64_t*)v196 = v203;
        *(uint64_t*)v197 = v366;
        *(uint64_t*)v198 = v365;
        v411 = *(uint64_t*)v147;
        v412 = v411 + 1;
        v142 = *(uint64_t*)v137;
        if (v142 < v412) {
            uint64_t v413;
            uint64_t v414 = runtime_growslice(0x93d960, *(uint64_t*)v182, v411, v142, v412, v412, v142, v164, v165, &rbx=v413, &rcx=v142) /* arguments inferred */;
            v412 = v413 + 1;
            v411 = *(uint64_t*)v147;
            v363 = *(uint64_t*)v9;
            v364 = *(uint64_t*)v152;
            v164 = *(uint64_t*)v178;
            v165 = *(uint64_t*)v179;
            *(uint64_t*)v182 = v414;
            v410 = *(uint64_t*)v150;
            v374 = *(uint64_t*)v151;
        }
        *(uint64_t*)v147 = v412;
        uint64_t v415 = ((v411 + v411 * 4) << 5) + *(uint64_t*)v182;
        if (g_e0ff30 != 0) {
            uint64_t v416 = v1 - 0x258;
            *(uint64_t*)v416 = v142;
            runtime_typedmemmove(0x93d960, v415, v200, v364) /* arguments inferred */;
            v142 = *(uint64_t*)v416;
            v164 = *(uint64_t*)v178;
            v165 = *(uint64_t*)v179;
            v154 = *(uint64_t*)v177;
            v166 = *(uint64_t*)v180;
            v167 = *(uint64_t*)v181;
            v162 = (uint128_t)*(uint64_t*)v184;
            v163 = (uint128_t)*(uint64_t*)v183;
            v158 = (uint128_t)*(uint64_t*)v188;
            v159 = (uint128_t)*(uint64_t*)v187;
            v160 = (uint128_t)*(uint64_t*)v186;
            v161 = (uint128_t)*(uint64_t*)v185;
        } else {
            *(uint64_t*)v201 = v10;
            sub_463974(v410, v363, v374, v415, v200, *(uint64_t*)v182) /* arguments inferred */;
            v162 = __result_xmm6();
            v163 = __result_xmm7();
            v158 = __result_xmm11();
            v159 = __result_xmm12();
            v160 = __result_xmm13();
            v161 = __result_xmm14();
            v10 = *(uint64_t*)v201;
            v154 = unknown_r12_8c0f6d;
            v166 = unknown_r13_8c0f6d;
            v167 = unknown_r15_8c0f6d;
        }
        v156 = *(uint64_t*)v217 + 1;
        v140 = *(uint64_t*)v135;
        v141 = *(uint64_t **)v134;
        v155 = *(uint64_t*)v189;
        v138 = *(uint64_t*)v182;
        v168 = (uint128_t)*(uint64_t*)v198;
        v169 = (uint128_t)*(uint64_t*)v197;
        v170 = (uint128_t)*(uint64_t*)v196;
        v171 = (uint128_t)*(uint64_t*)v195;
        v172 = (uint128_t)*(uint64_t*)v194;
        v173 = (uint128_t)*(uint64_t*)v193;
        v174 = (uint128_t)*(uint64_t*)v192;
        v175 = (uint128_t)*(uint64_t*)v191;
        v176 = (uint128_t)*(uint64_t*)v190;
        v139 = *(uint64_t **)v17;
        v157 = *(uint8_t*)(v1 - 0x3db);
    }
    uint64_t v418;
    uint64_t v417 = runtime_makemap_small(v138, v155, v156, v141, v140, &rsi=v418) /* arguments inferred */;
    uint64_t v419 = v1 - 0x1b8;
    *(uint64_t*)v419 = v417;
    uint64_t *v420 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, v417, 0x94c153, 2, /*?*/ v418) /* arguments inferred */;
    *v420 = 0x8ea1c0;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v420) /* arguments inferred */;
    } else {
        v420[1] = 0xd81128;
    }
    uint64_t v421 = runtime_convT64(*(uint64_t*)v188) /* arguments inferred */;
    uint64_t v422 = v1 - 0x198;
    *(uint64_t*)v422 = v421;
    uint64_t *v423 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v419, 0x94c4f5, 3) /* arguments inferred */;
    *v423 = 0x8eab00;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v423) /* arguments inferred */;
    } else {
        v423[1] = *(uint64_t*)v422;
    }
    *(uint64_t*)v422 = runtime_convT64(*(uint64_t*)v187) /* arguments inferred */;
    uint64_t *v424 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v419, 0x94c9ef, 4) /* arguments inferred */;
    *v424 = 0x8eab00;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v424) /* arguments inferred */;
    } else {
        v424[1] = *(uint64_t*)v422;
    }
    *(uint64_t*)v422 = runtime_convT64(*(uint64_t*)v186) /* arguments inferred */;
    uint64_t *v425 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v419, 0x94c4aa, 3) /* arguments inferred */;
    *v425 = 0x8eab00;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v425) /* arguments inferred */;
    } else {
        v425[1] = *(uint64_t*)v422;
    }
    *(uint64_t*)v422 = runtime_convT64(*(uint64_t*)v185) /* arguments inferred */;
    uint64_t *v426 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v419, 0x94c123, 2) /* arguments inferred */;
    *v426 = 0x8eab00;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v426) /* arguments inferred */;
    } else {
        v426[1] = *(uint64_t*)v422;
    }
    *(uint64_t*)v422 = runtime_convT64(*(uint64_t*)v184) /* arguments inferred */;
    uint64_t *v427 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v419, 0x94cf7e, 5) /* arguments inferred */;
    *v427 = 0x8eab00;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v427) /* arguments inferred */;
    } else {
        v427[1] = *(uint64_t*)v422;
    }
    *(uint64_t*)v422 = runtime_convTslice(*(uint64_t*)v179, *(uint64_t*)v178, *(uint64_t*)v177) /* arguments inferred */;
    uint64_t *v428 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v419, 0x94eaf7, 8) /* arguments inferred */;
    *v428 = 0x8e8200;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierSI(v428) /* arguments inferred */;
    } else {
        v428[1] = *(uint64_t*)v422;
    }
    *(uint64_t*)v422 = runtime_convTslice(*(uint64_t*)v181, *(uint64_t*)v180, *(uint64_t*)v143) /* arguments inferred */;
    uint64_t *v429 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v419, 0x94e26c, 7) /* arguments inferred */;
    *v429 = 0x8e8200;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierSI(v429) /* arguments inferred */;
    } else {
        v429[1] = *(uint64_t*)v422;
    }
    *(uint64_t*)v422 = runtime_convTslice(*(uint64_t*)v145, *(uint64_t*)v144, *(uint64_t*)v146) /* arguments inferred */;
    uint64_t *v430 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v419, 0x94ffb3, 0xa) /* arguments inferred */;
    *v430 = 0x8e8200;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierCX(v430) /* arguments inferred */;
    } else {
        v430[1] = *(uint64_t*)v422;
    }
    *(uint64_t*)v422 = runtime_convT64(*(uint64_t*)v183) /* arguments inferred */;
    uint64_t *v431 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v419, 0x94e162, 7) /* arguments inferred */;
    *v431 = 0x8eab00;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v431) /* arguments inferred */;
    } else {
        v431[1] = *(uint64_t*)v422;
    }
    *(uint64_t*)v422 = runtime_convT64(*(uint64_t*)v198) /* arguments inferred */;
    uint64_t *v432 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v419, 0x94d7a9, 6) /* arguments inferred */;
    *v432 = 0x8eab00;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v432) /* arguments inferred */;
    } else {
        v432[1] = *(uint64_t*)v422;
    }
    *(uint64_t*)v422 = runtime_convT64(*(uint64_t*)v197) /* arguments inferred */;
    uint64_t *v433 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v419, 0x94e1c4, 7) /* arguments inferred */;
    *v433 = 0x8eab00;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v433) /* arguments inferred */;
    } else {
        v433[1] = *(uint64_t*)v422;
    }
    *(uint64_t*)v422 = runtime_convT64(*(uint64_t*)v196) /* arguments inferred */;
    uint64_t *v434 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v419, 0x94d7a3, 6) /* arguments inferred */;
    *v434 = 0x8eab00;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v434) /* arguments inferred */;
    } else {
        v434[1] = *(uint64_t*)v422;
    }
    *(uint64_t*)v422 = runtime_convT64(*(uint64_t*)v195) /* arguments inferred */;
    uint64_t *v435 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v419, 0x94d719, 6) /* arguments inferred */;
    *v435 = 0x8eab00;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v435) /* arguments inferred */;
    } else {
        v435[1] = *(uint64_t*)v422;
    }
    *(uint64_t*)v422 = runtime_convT64(*(uint64_t*)v194) /* arguments inferred */;
    uint64_t *v436 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v419, 0x94cf65, 5) /* arguments inferred */;
    *v436 = 0x8eab00;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v436) /* arguments inferred */;
    } else {
        v436[1] = *(uint64_t*)v422;
    }
    *(uint64_t*)v422 = runtime_convT64(*(uint64_t*)v193) /* arguments inferred */;
    uint64_t *v437 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v419, 0x94ebdf, 8) /* arguments inferred */;
    *v437 = 0x8eab00;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v437) /* arguments inferred */;
    } else {
        v437[1] = *(uint64_t*)v422;
    }
    *(uint64_t*)v422 = runtime_convT64(*(uint64_t*)v192) /* arguments inferred */;
    uint64_t *v438 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v419, 0x94d03c, 5) /* arguments inferred */;
    *v438 = 0x8eab00;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v438) /* arguments inferred */;
    } else {
        v438[1] = *(uint64_t*)v422;
    }
    *(uint64_t*)v422 = runtime_convT64(*(uint64_t*)v191) /* arguments inferred */;
    uint64_t *v439 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v419, 0x94ebf7, 8) /* arguments inferred */;
    *v439 = 0x8eab00;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v439) /* arguments inferred */;
    } else {
        v439[1] = *(uint64_t*)v422;
    }
    *(uint64_t*)v422 = runtime_convT64(*(uint64_t*)v190) /* arguments inferred */;
    uint64_t *v440 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v419, 0x94ff9f, 0xa) /* arguments inferred */;
    *v440 = 0x8eab00;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v440) /* arguments inferred */;
    } else {
        v440[1] = *(uint64_t*)v422;
    }
    *(uint64_t*)v422 = runtime_convT64(*(uint64_t*)v148) /* arguments inferred */;
    uint64_t *v441 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v419, 0x94ff4f, 0xa) /* arguments inferred */;
    *v441 = 0x8eab00;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v441) /* arguments inferred */;
    } else {
        v441[1] = *(uint64_t*)v422;
    }
    *(uint64_t*)v422 = runtime_convT64(*(uint64_t*)v149) /* arguments inferred */;
    uint64_t *v442 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v419, 0x94c537, 3) /* arguments inferred */;
    *v442 = 0x8eab00;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierCX(v442) /* arguments inferred */;
    } else {
        v442[1] = *(uint64_t*)v422;
    }
    *(uint64_t*)v422 = runtime_convTstring(*(uint64_t*)v151, *(uint64_t*)v150) /* arguments inferred */;
    uint64_t *v443 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v419, 0x94ec27, 8) /* arguments inferred */;
    *v443 = 0x8ec380;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v443) /* arguments inferred */;
    } else {
        v443[1] = *(uint64_t*)v422;
    }
    *(uint64_t*)v422 = runtime_convTstring(*(uint64_t*)v152, *(uint64_t*)v9) /* arguments inferred */;
    uint64_t *v444 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v419, 0x94e2e3, 7) /* arguments inferred */;
    *v444 = 0x8ec380;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v444) /* arguments inferred */;
    } else {
        v444[1] = *(uint64_t*)v422;
    }
    *(uint64_t*)v422 = runtime_convTslice(*(uint64_t*)v182, *(uint64_t*)v147, *(uint64_t*)v137) /* arguments inferred */;
    uint64_t *v445 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v419, 0x94cadf, 4) /* arguments inferred */;
    *v445 = 0x8e8600;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierCX(v445) /* arguments inferred */;
    } else {
        v445[1] = *(uint64_t*)v422;
    }
    *(uint64_t*)v422 = runtime_convT64(*(uint64_t*)v189) /* arguments inferred */;
    uint64_t *v446 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v419, 0x94ecff, 8) /* arguments inferred */;
    *v446 = 0x8eba80;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v446) /* arguments inferred */;
    } else {
        v446[1] = *(uint64_t*)v422;
    }
    *(uint64_t*)v422 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v17 + 0x18)) /* arguments inferred */;
    uint64_t *v447 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v419, 0x94f665, 9) /* arguments inferred */;
    *v447 = 0x8eba80;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v447) /* arguments inferred */;
    } else {
        v447[1] = *(uint64_t*)v422;
    }
    uint64_t *v448 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v419, 0x94ff8b, 0xa) /* arguments inferred */;
    *v448 = 0x8ea1c0;
    uint64_t v449 = (uint64_t)*(uint8_t*)v153 * 8 + 0xd81120;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierSI(v448) /* arguments inferred */;
    } else {
        v448[1] = v449;
    }
    uint64_t *v450 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v419, 0x94fecd, 0xa) /* arguments inferred */;
    *v450 = 0x8ea1c0;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v450) /* arguments inferred */;
    } else {
        v450[1] = 0xd81128;
    }
    return main___gmServer__writeJSON(*(uint64_t*)v17, *(uint64_t*)v12, *(uint64_t*)v11, 0xc8, 0x8fd7e0, *(uint64_t*)v419) /* arguments inferred */;
}
