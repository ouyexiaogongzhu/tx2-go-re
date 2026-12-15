struct s_b4e7a0_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_b4e7a0_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_b4e7a0_3 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
struct s_b4e7a0_4 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_b4e7a0_5 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_b4e7a0_6 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
struct s_b4e7a0_7 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_b4e7a0_8 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
// assumes: go_internal_amd64 at 40 calls with inferred arguments
uint64_t tx2_internal_server_terrainInit_func1() {
    extern uint8_t g_19d6b33;
    extern uint32_t g_19d7cc0;
    extern uint64_t g_197e540, g_19d77a8, g_197e348;
    uint8_t v60, v110, v166;
    uint32_t v51, v101, v157;
    uint64_t v5, v18, v19, v22, v25, v36, v37, v38, v39, v40, v42, v43, v45, v46, v47, v48, v55, v58, v69, v70, v75, v86, v87, v88, v89, v90, v92, v93, v95, v96, v97, v98, v105, v108, v115, v121, v123, v124, v125, v147, v148, v161, v164;
    uint128_t v52, v53, v102, v103, v158, v159;
    flags_t v32, v54, v74, v104, v128, v160;
    struct s_b4e7a0_3 *v41;
    struct s_b4e7a0_3 *v44;
    struct s_b4e7a0_6 *v91;
    struct s_b4e7a0_6 *v94;
    struct s_b4e7a0_8 *v146;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = mxcsr;
    while (true) {
        v5 = v1 - 0x398;
        if (v5 > *(uint64_t*)(v2 + 0x10)) break;
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_b4f6a3;
        v2 = unknown_r14_b4f6a3;
        v3 = unknown_rbp_b4f6a3;
        v4 = unknown_mxcsr_b4f6a3;
    }
    uint64_t v6 = v1 - 8;
    *(uint64_t*)v6 = v3;
    uint64_t v7 = v1 - 0x10;
    *(uint64_t*)v7 = 0;
    uint64_t v8 = v1 - 0x3d1;
    *(uint8_t*)v8 = 0;
    uint64_t v9 = sync___RWMutex__Lock(&g_19d7fb0) /* arguments inferred */;
    uint64_t v10 = v1 - 0x2e0;
    *(uint128_t*)v10 = unknown_xmm15_b4e7e4;
    *(uint64_t*)v10 = (uint64_t)tx2_internal_server_terrainInit_func1_1 /* 0xb4f6c0 */;
    *(uint64_t*)(v1 - 0x2d8) = (uint64_t)&g_19d7fb0;
    *(uint64_t*)v7 = v10;
    *(uint8_t*)v8 = 1;
    uint64_t v12;
    uint64_t v11 = tx2_internal_npcdata_Spaces(v9, &rbx=v12) /* arguments inferred */;
    if (v12 == 0) {
        uint64_t v13 = v1 - 0xf8;
        uint64_t v14 = v1 - 0x428;
        *(uint64_t*)v14 = v6;
        uint64_t v15 = sub_46562b(v11) /* arguments inferred */;
        v6 = *(uint64_t*)v14;
        v11 = runtime_mapiterinit(&g_c5c000, v15, v13) /* arguments inferred */;
        while (*(uint64_t*)v13 != 0) {
            struct s_b4e7a0_1 *v16 = (struct s_b4e7a0_1 *)*(uint64_t*)(v1 - 0xf0);
            uint32_t v17 = *(uint32_t*)(*(uint64_t*)v13);
            v18 = v17;
            v19 = v16->field_0;
            if (v16->field_8 != 0) {
                uint64_t v20 = v1 - 0x380;
                *(uint64_t*)v20 = v16->field_8;
                uint64_t v21 = v1 - 0x3cc;
                *(uint32_t*)v21 = v17;
                v22 = 0;
                while (true) {
                    uint64_t v23 = v1 - 0x330;
                    *(uint64_t*)v23 = v22;
                    uint64_t v24 = v1 - 0x310;
                    *(uint64_t*)v24 = v19;
                    *(uint64_t*)(v1 - 0x98) = *(uint64_t*)v19;
                    *(uint64_t*)v14 = v6;
                    v25 = sub_465970(v22) /* arguments inferred */;
                    v6 = *(uint64_t*)v14;
                    uint64_t v26 = v1 - 0x390;
                    *(uint64_t*)v26 = *(uint64_t*)(v1 - 0x68);
                    uint64_t v27 = v1 - 0x3a0;
                    *(uint64_t*)v27 = *(uint64_t*)(v1 - 0x60);
                    uint64_t v28 = v1 - 0x3b8;
                    *(uint64_t*)v28 = *(uint64_t*)(v1 - 0x58);
                    uint8_t v29 = g_19d6b33;
                    flags_t v30 = __flags_x86_logic_and32((uint32_t)v29, (uint32_t)v29);
                    if (v29 == 0) {
                        math_Floor(v25) /* arguments inferred */;
                        uint32_t v31 = g_19d6b33;
                        v25 = *(uint64_t*)v23;
                        v18 = *(uint32_t*)v21;
                        v32 = __flags_x86_logic_and32(v31, v31);
                    } else {
                        __opaque("instruction semantics are not implemented");
                        v32 = v30;
                    }
                    uint64_t v33 = v1 - 0x348;
                    *(uint64_t*)v33 = (uint64_t)unknown_xmm5_b4f31f;
                    if (__x86_cond_e(v32)) {
                        math_Floor(v25) /* arguments inferred */;
                        v18 = *(uint32_t*)v21;
                    } else {
                        __opaque("instruction semantics are not implemented");
                    }
                    uint64_t v34 = v1 - 0x360;
                    *(uint64_t*)v34 = (uint64_t)unknown_xmm0_b4f38c;
                    struct s_b4e7a0_2 *v35 = (struct s_b4e7a0_2 *)runtime_mapaccess1_fast32(&g_c5c120, g_197e540, v18) /* arguments inferred */;
                    v36 = v35->field_8;
                    v37 = v35->field_0;
                    if (v36 == 0) {
                        v38 = v1 - 0x258;
                        *(uint128_t*)v38 = unknown_xmm15_b4f3b4;
                        v39 = v1 - 0x250;
                        *(uint128_t*)v39 = unknown_xmm15_b4f3b4;
                        v40 = v1 - 0x240;
                        *(uint128_t*)v40 = unknown_xmm15_b4f3b4;
                        *(uint64_t*)v38 = *(uint64_t*)v26;
                        *(uint64_t*)v39 = *(uint64_t*)v27;
                        *(uint64_t*)(v1 - 0x248) = *(uint64_t*)v28;
                        *(uint64_t*)v40 = (uint64_t)&g_cd0d5a;
                        *(uint64_t*)(v1 - 0x238) = 3;
                        v41 = (struct s_b4e7a0_3 *)runtime_mapassign_fast32(&g_c5c120, g_197e540, *(uint32_t*)v21) /* arguments inferred */;
                        v42 = v41->field_8;
                        v43 = v41->field_0;
                        v44 = (struct s_b4e7a0_3 *)v41->field_10;
                        v45 = v42 + 1;
                        if ((uint64_t)v44 < v45) {
                            v46 = v1 - 0x318;
                            *(uint64_t*)v46 = (uint64_t)v41;
                            v43 = runtime_growslice(&g_c99d20, v43, v42, v44, v45, &rbx=v42, &rcx=v47) /* arguments inferred */;
                            v41 = (struct s_b4e7a0_3 *)*(uint64_t*)v46;
                            v41->field_10 = v47;
                            if (g_19d7cc0 != 0) {
                                runtime_gcWriteBarrier(v43) /* arguments inferred */;
                            } else {
                                v41->field_0 = v43;
                            }
                            v44 = v41;
                        }
                        v41->field_8 = v42 + 1;
                        v48 = v43 + (v42 + v42 * 4) * 8;
                        if (g_19d7cc0 != 0) {
                            runtime_typedmemmove(&g_c99d20, v48, v38, v44) /* arguments inferred */;
                        } else {
                            *(uint64_t*)v48 = *(uint64_t*)v38;
                            *(uint128_t*)(v48 + 8) = *(uint128_t*)v39;
                            *(uint128_t*)(v48 + 0x18) = *(uint128_t*)v40;
                        }
                        g_19d77a8 = g_19d77a8 + 1;
                    } else {
                        uint64_t v49 = v1 - 0x338;
                        *(uint64_t*)v49 = v36;
                        uint8_t v50 = g_19d6b33;
                        v51 = v50;
                        v52 = (uint128_t)*(uint64_t*)v33;
                        v53 = (uint128_t)*(uint64_t*)v34;
                        v54 = __flags_x86_logic_and32((uint32_t)v50, (uint32_t)v50);
                        v55 = 0;
                        while (true) {
                            uint64_t v56 = v1 - 0x340;
                            *(uint64_t*)v56 = v55;
                            uint64_t v57 = v1 - 0x320;
                            *(uint64_t*)v57 = v37;
                            v58 = *(uint64_t*)v37;
                            *(uint64_t*)(v1 - 0x280) = v58;
                            *(uint128_t*)(v1 - 0x278) = *(uint128_t*)(v37 + 8);
                            *(uint128_t*)(v1 - 0x268) = *(uint128_t*)(v37 + 0x18);
                            if (__x86_cond_e(v54)) {
                                math_Floor(v55, &r9=v58) /* arguments inferred */;
                                v55 = *(uint64_t*)v56;
                                v36 = *(uint64_t*)v49;
                                v37 = *(uint64_t*)v57;
                                v51 = g_19d6b33;
                                v52 = (uint128_t)*(uint64_t*)v33;
                                v53 = (uint128_t)*(uint64_t*)v34;
                            } else {
                                __opaque("instruction semantics are not implemented");
                            }
                            flags_t v59 = __x86_float_bits64_compare_unordered__flags(mxcsr=v4, xmm4=unknown_xmm4_b4f5a2, src=(uint64_t)v52);
                            if (__x86_cond_ne(v59) || __x86_cond_p(v59)) {
                                v60 = 0;
                            } else {
                                if (v51 == 0) {
                                    math_Floor(v55, &r9=v58) /* arguments inferred */;
                                    v55 = *(uint64_t*)v56;
                                    v36 = *(uint64_t*)v49;
                                    v37 = *(uint64_t*)v57;
                                    v51 = g_19d6b33;
                                    v52 = (uint128_t)*(uint64_t*)v33;
                                    v53 = (uint128_t)*(uint64_t*)v34;
                                } else {
                                    __opaque("instruction semantics are not implemented");
                                }
                                flags_t v61 = __x86_float_bits64_compare_unordered__flags(mxcsr=v4, xmm4=unknown_xmm4_b4f606, src=(uint64_t)v53);
                                v60 = (uint32_t)((v58 & 0xffffffffffffff00) | (uint8_t)__x86_cond_e(v61)) & (uint32_t)((v55 & 0xffffffffffffff00) | (uint8_t)__x86_cond_np(v61));
                                v55 = *(uint64_t*)v56;
                            }
                            if (v60 != 0) break;
                            v55 = v55 + 1;
                            if ((int64_t)v36 <= (int64_t)v55) {
                                v38 = v1 - 0x258;
                                *(uint128_t*)v38 = unknown_xmm15_b4f3b4;
                                v39 = v1 - 0x250;
                                *(uint128_t*)v39 = unknown_xmm15_b4f3b4;
                                v40 = v1 - 0x240;
                                *(uint128_t*)v40 = unknown_xmm15_b4f3b4;
                                *(uint64_t*)v38 = *(uint64_t*)v26;
                                *(uint64_t*)v39 = *(uint64_t*)v27;
                                *(uint64_t*)(v1 - 0x248) = *(uint64_t*)v28;
                                *(uint64_t*)v40 = (uint64_t)&g_cd0d5a;
                                *(uint64_t*)(v1 - 0x238) = 3;
                                v41 = (struct s_b4e7a0_3 *)runtime_mapassign_fast32(&g_c5c120, g_197e540, *(uint32_t*)v21) /* arguments inferred */;
                                v42 = v41->field_8;
                                v43 = v41->field_0;
                                v44 = (struct s_b4e7a0_3 *)v41->field_10;
                                v45 = v42 + 1;
                                if ((uint64_t)v44 < v45) {
                                    v46 = v1 - 0x318;
                                    *(uint64_t*)v46 = (uint64_t)v41;
                                    v43 = runtime_growslice(&g_c99d20, v43, v42, v44, v45, &rbx=v42, &rcx=v47) /* arguments inferred */;
                                    v41 = (struct s_b4e7a0_3 *)*(uint64_t*)v46;
                                    v41->field_10 = v47;
                                    if (g_19d7cc0 != 0) {
                                        runtime_gcWriteBarrier(v43) /* arguments inferred */;
                                    } else {
                                        v41->field_0 = v43;
                                    }
                                    v44 = v41;
                                }
                                v41->field_8 = v42 + 1;
                                v48 = v43 + (v42 + v42 * 4) * 8;
                                if (g_19d7cc0 != 0) {
                                    runtime_typedmemmove(&g_c99d20, v48, v38, v44) /* arguments inferred */;
                                } else {
                                    *(uint64_t*)v48 = *(uint64_t*)v38;
                                    *(uint128_t*)(v48 + 8) = *(uint128_t*)v39;
                                    *(uint128_t*)(v48 + 0x18) = *(uint128_t*)v40;
                                }
                                g_19d77a8 = g_19d77a8 + 1;
                                break;
                            }
                            v37 = v37 + 0x28;
                            uint32_t v62 = v51;
                            v54 = __flags_x86_logic_and32(v62, v62);
                        }
                    }
                    v22 = *(uint64_t*)v23 + 1;
                    if ((int64_t)*(uint64_t*)v20 <= (int64_t)v22) break;
                    v19 = *(uint64_t*)v24 + 0x88;
                    v18 = *(uint32_t*)v21;
                }
            }
            v11 = runtime_mapiternext(v13) /* arguments inferred */;
        }
    }
    uint64_t v64;
    uint64_t v63 = tx2_internal_stonedata_Spaces(v11, &rbx=v64) /* arguments inferred */;
    if (v64 == 0) {
        uint64_t v65 = v1 - 0x158;
        *(uint64_t*)(v1 - 0x428) = v6;
        uint64_t v66 = sub_46562b(v63) /* arguments inferred */;
        runtime_mapiterinit(&g_c5c180, v66, v65) /* arguments inferred */;
        while (*(uint64_t*)v65 != 0) {
            struct s_b4e7a0_4 *v67 = (struct s_b4e7a0_4 *)*(uint64_t*)(v1 - 0x150);
            uint32_t v68 = *(uint32_t*)(*(uint64_t*)v65);
            v69 = v68;
            v70 = v67->field_0;
            if (v67->field_8 != 0) {
                uint64_t v71 = v1 - 0x388;
                *(uint64_t*)v71 = v67->field_8;
                uint64_t v72 = v1 - 0x3d0;
                *(uint32_t*)v72 = v68;
                uint32_t v73 = g_19d6b33;
                v74 = __flags_x86_logic_and32(v73, v73);
                v75 = 0;
                while (true) {
                    uint64_t v76 = v1 - 0x330;
                    *(uint64_t*)v76 = v75;
                    uint64_t v77 = v1 - 0x2f8;
                    *(uint64_t*)v77 = v70;
                    *(uint64_t*)(v1 - 0x230) = *(uint64_t*)v70;
                    *(uint128_t*)(v1 - 0x228) = *(uint128_t*)(v70 + 8);
                    *(uint128_t*)(v1 - 0x218) = *(uint128_t*)(v70 + 0x18);
                    uint64_t v78 = v1 - 0x208;
                    *(uint128_t*)v78 = *(uint128_t*)(v70 + 0x28);
                    uint64_t v79 = v1 - 0x1f8;
                    *(uint128_t*)v79 = *(uint128_t*)(v70 + 0x38);
                    *(uint64_t*)v5 = *(uint64_t*)v78;
                    uint64_t v80 = v1 - 0x3a8;
                    *(uint64_t*)v80 = *(uint64_t*)(v1 - 0x200);
                    uint64_t v81 = v1 - 0x3c0;
                    *(uint64_t*)v81 = *(uint64_t*)v79;
                    if (__x86_cond_e(v74)) {
                        math_Floor(v75) /* arguments inferred */;
                        uint32_t v82 = g_19d6b33;
                        v75 = *(uint64_t*)v76;
                        v69 = *(uint32_t*)v72;
                        v74 = __flags_x86_logic_and32(v82, v82);
                    } else {
                        __opaque("instruction semantics are not implemented");
                    }
                    uint64_t v83 = v1 - 0x350;
                    *(uint64_t*)v83 = (uint64_t)unknown_xmm5_b4ef0d;
                    if (__x86_cond_e(v74)) {
                        math_Floor(v75) /* arguments inferred */;
                        v69 = *(uint32_t*)v72;
                    } else {
                        __opaque("instruction semantics are not implemented");
                    }
                    uint64_t v84 = v1 - 0x368;
                    *(uint64_t*)v84 = (uint64_t)unknown_xmm0_b4ef7a;
                    struct s_b4e7a0_5 *v85 = (struct s_b4e7a0_5 *)runtime_mapaccess1_fast32(&g_c5c120, g_197e540, v69) /* arguments inferred */;
                    v86 = v85->field_8;
                    v87 = v85->field_0;
                    if (v86 == 0) {
                        v88 = v1 - 0x258;
                        *(uint128_t*)v88 = unknown_xmm15_b4efa2;
                        v89 = v1 - 0x250;
                        *(uint128_t*)v89 = unknown_xmm15_b4efa2;
                        v90 = v1 - 0x240;
                        *(uint128_t*)v90 = unknown_xmm15_b4efa2;
                        *(uint64_t*)v88 = *(uint64_t*)v5;
                        *(uint64_t*)v89 = *(uint64_t*)v80;
                        *(uint64_t*)(v1 - 0x248) = *(uint64_t*)v81;
                        *(uint64_t*)v90 = (uint64_t)&g_cd2116;
                        *(uint64_t*)(v1 - 0x238) = 5;
                        v91 = (struct s_b4e7a0_6 *)runtime_mapassign_fast32(&g_c5c120, g_197e540, *(uint32_t*)v72) /* arguments inferred */;
                        v92 = v91->field_8;
                        v93 = v91->field_0;
                        v94 = (struct s_b4e7a0_6 *)v91->field_10;
                        v95 = v92 + 1;
                        if ((uint64_t)v94 < v95) {
                            v96 = v1 - 0x300;
                            *(uint64_t*)v96 = (uint64_t)v91;
                            v93 = runtime_growslice(&g_c99d20, v93, v92, v94, v95, &rbx=v92, &rcx=v97) /* arguments inferred */;
                            v91 = (struct s_b4e7a0_6 *)*(uint64_t*)v96;
                            v91->field_10 = v97;
                            if (g_19d7cc0 != 0) {
                                runtime_gcWriteBarrier(v93) /* arguments inferred */;
                            } else {
                                v91->field_0 = v93;
                            }
                            v94 = v91;
                        }
                        v91->field_8 = v92 + 1;
                        v98 = v93 + (v92 + v92 * 4) * 8;
                        if (g_19d7cc0 != 0) {
                            runtime_typedmemmove(&g_c99d20, v98, v88, v94, v98) /* arguments inferred */;
                        } else {
                            *(uint64_t*)v98 = *(uint64_t*)v88;
                            *(uint128_t*)(v98 + 8) = *(uint128_t*)v89;
                            *(uint128_t*)(v98 + 0x18) = *(uint128_t*)v90;
                        }
                        g_19d77a8 = g_19d77a8 + 1;
                    } else {
                        uint64_t v99 = v1 - 0x338;
                        *(uint64_t*)v99 = v86;
                        uint8_t v100 = g_19d6b33;
                        v101 = v100;
                        v102 = (uint128_t)*(uint64_t*)v83;
                        v103 = (uint128_t)*(uint64_t*)v84;
                        v104 = __flags_x86_logic_and32((uint32_t)v100, (uint32_t)v100);
                        v105 = 0;
                        while (true) {
                            uint64_t v106 = v1 - 0x340;
                            *(uint64_t*)v106 = v105;
                            uint64_t v107 = v1 - 0x308;
                            *(uint64_t*)v107 = v87;
                            v108 = *(uint64_t*)v87;
                            *(uint64_t*)(v1 - 0x2a8) = v108;
                            *(uint128_t*)(v1 - 0x2a0) = *(uint128_t*)(v87 + 8);
                            *(uint128_t*)(v1 - 0x290) = *(uint128_t*)(v87 + 0x18);
                            if (__x86_cond_e(v104)) {
                                math_Floor(v105, &r8=v108) /* arguments inferred */;
                                v105 = *(uint64_t*)v106;
                                v86 = *(uint64_t*)v99;
                                v87 = *(uint64_t*)v107;
                                v101 = g_19d6b33;
                                v102 = (uint128_t)*(uint64_t*)v83;
                                v103 = (uint128_t)*(uint64_t*)v84;
                            } else {
                                __opaque("instruction semantics are not implemented");
                            }
                            flags_t v109 = __x86_float_bits64_compare_unordered__flags(mxcsr=v4, xmm4=unknown_xmm4_b4f18d, src=(uint64_t)v102);
                            if (__x86_cond_ne(v109) || __x86_cond_p(v109)) {
                                v110 = 0;
                            } else {
                                if (v101 == 0) {
                                    math_Floor(v105, &r8=v108) /* arguments inferred */;
                                    v105 = *(uint64_t*)v106;
                                    v86 = *(uint64_t*)v99;
                                    v87 = *(uint64_t*)v107;
                                    v101 = g_19d6b33;
                                    v102 = (uint128_t)*(uint64_t*)v83;
                                    v103 = (uint128_t)*(uint64_t*)v84;
                                } else {
                                    __opaque("instruction semantics are not implemented");
                                }
                                flags_t v111 = __x86_float_bits64_compare_unordered__flags(mxcsr=v4, xmm4=unknown_xmm4_b4f1f0, src=(uint64_t)v103);
                                v110 = (uint32_t)((v108 & 0xffffffffffffff00) | (uint8_t)__x86_cond_e(v111)) & (uint32_t)((v105 & 0xffffffffffffff00) | (uint8_t)__x86_cond_np(v111));
                                v105 = *(uint64_t*)v106;
                            }
                            if (v110 != 0) break;
                            v105 = v105 + 1;
                            if ((int64_t)v86 <= (int64_t)v105) {
                                v88 = v1 - 0x258;
                                *(uint128_t*)v88 = unknown_xmm15_b4efa2;
                                v89 = v1 - 0x250;
                                *(uint128_t*)v89 = unknown_xmm15_b4efa2;
                                v90 = v1 - 0x240;
                                *(uint128_t*)v90 = unknown_xmm15_b4efa2;
                                *(uint64_t*)v88 = *(uint64_t*)v5;
                                *(uint64_t*)v89 = *(uint64_t*)v80;
                                *(uint64_t*)(v1 - 0x248) = *(uint64_t*)v81;
                                *(uint64_t*)v90 = (uint64_t)&g_cd2116;
                                *(uint64_t*)(v1 - 0x238) = 5;
                                v91 = (struct s_b4e7a0_6 *)runtime_mapassign_fast32(&g_c5c120, g_197e540, *(uint32_t*)v72) /* arguments inferred */;
                                v92 = v91->field_8;
                                v93 = v91->field_0;
                                v94 = (struct s_b4e7a0_6 *)v91->field_10;
                                v95 = v92 + 1;
                                if ((uint64_t)v94 < v95) {
                                    v96 = v1 - 0x300;
                                    *(uint64_t*)v96 = (uint64_t)v91;
                                    v93 = runtime_growslice(&g_c99d20, v93, v92, v94, v95, &rbx=v92, &rcx=v97) /* arguments inferred */;
                                    v91 = (struct s_b4e7a0_6 *)*(uint64_t*)v96;
                                    v91->field_10 = v97;
                                    if (g_19d7cc0 != 0) {
                                        runtime_gcWriteBarrier(v93) /* arguments inferred */;
                                    } else {
                                        v91->field_0 = v93;
                                    }
                                    v94 = v91;
                                }
                                v91->field_8 = v92 + 1;
                                v98 = v93 + (v92 + v92 * 4) * 8;
                                if (g_19d7cc0 != 0) {
                                    runtime_typedmemmove(&g_c99d20, v98, v88, v94, v98) /* arguments inferred */;
                                } else {
                                    *(uint64_t*)v98 = *(uint64_t*)v88;
                                    *(uint128_t*)(v98 + 8) = *(uint128_t*)v89;
                                    *(uint128_t*)(v98 + 0x18) = *(uint128_t*)v90;
                                }
                                g_19d77a8 = g_19d77a8 + 1;
                                break;
                            }
                            v87 = v87 + 0x28;
                            uint32_t v112 = v101;
                            v104 = __flags_x86_logic_and32(v112, v112);
                        }
                    }
                    v75 = *(uint64_t*)v76 + 1;
                    if ((int64_t)*(uint64_t*)v71 <= (int64_t)v75) break;
                    v70 = *(uint64_t*)v77 + 0x48;
                    uint32_t v113 = g_19d6b33;
                    v69 = *(uint32_t*)v72;
                    v74 = __flags_x86_logic_and32(v113, v113);
                }
            }
            runtime_mapiternext(v65) /* arguments inferred */;
        }
    }
    uint64_t v114 = 1;
L_b4e96f:
    while ((int64_t)v114 <= 3) {
        v115 = v1 - 0x378;
        *(uint64_t*)v115 = v114;
        uint64_t v116 = v1 - 0x1a0;
        *(uint128_t*)v116 = unknown_xmm15_b4e8b8;
        uint64_t v117 = v1 - 0x198;
        *(uint128_t*)v117 = unknown_xmm15_b4e8b8;
        uint64_t v118 = v1 - 0x188;
        *(uint128_t*)v118 = unknown_xmm15_b4e8b8;
        uint64_t v119 = v1 - 0x178;
        *(uint128_t*)v119 = unknown_xmm15_b4e8b8;
        uint64_t v120 = v1 - 0x168;
        *(uint128_t*)v120 = unknown_xmm15_b4e8b8;
        uint8_t v122;
        v121 = runtime_mapaccess2_fast64(0xc590c0, g_197e348, v114, &rbx=v122) /* arguments inferred */;
        *(uint64_t*)v116 = *(uint64_t*)v121;
        *(uint128_t*)v117 = *(uint128_t*)(v121 + 8);
        *(uint128_t*)v118 = *(uint128_t*)(v121 + 0x18);
        *(uint128_t*)v119 = *(uint128_t*)(v121 + 0x28);
        *(uint128_t*)v120 = *(uint128_t*)(v121 + 0x38);
        *(uint64_t*)(v1 - 0x1e8) = *(uint64_t*)v116;
        *(uint128_t*)(v1 - 0x1e0) = *(uint128_t*)v117;
        *(uint128_t*)(v1 - 0x1d0) = *(uint128_t*)v118;
        v123 = v1 - 0x1c0;
        *(uint128_t*)v123 = *(uint128_t*)v119;
        v124 = v1 - 0x1b0;
        *(uint128_t*)v124 = *(uint128_t*)v120;
        if (v122 != 0) {
            v125 = *(uint64_t*)(v1 - 0x1c8);
            flags_t v126 = __x86_float_bits64_compare_unordered__flags(mxcsr=v4, xmm1=0, src=(uint64_t)v125);
            if (__x86_cond_ne(v126) || __x86_cond_p(v126)) {
                uint32_t v127 = g_19d6b33;
                v128 = __flags_x86_logic_and32(v127, v127);
                goto L_b4ea9c;
            }
            flags_t v129 = __x86_float_bits64_compare_unordered__flags(mxcsr=v4, xmm1=0, src=(uint64_t)*(uint64_t*)(v1 - 0x1b8));
            if (__x86_cond_ne(v129) || !__x86_cond_np(v129)) {
                uint32_t v130 = g_19d6b33;
                v128 = __flags_x86_logic_and32(v130, v130);
                goto L_b4ea9c;
            }
        }
        v114 = *(uint64_t*)v115 + 1;
    }
    *(uint8_t*)v8 = 0;
    uint64_t v131 = *(uint64_t*)(*(uint64_t*)v7);
    return ((uint64_t (*)())v131)(v131) /* arguments inferred */;
L_b4ea9c:
    uint64_t v132 = v1 - 0x328;
    *(uint64_t*)v132 = v125;
    uint64_t v133 = *(uint64_t*)v124;
    uint64_t v134 = v1 - 0x330;
    *(uint64_t*)v134 = v133;
    uint64_t v135 = v1 - 0x3b0;
    *(uint64_t*)v135 = *(uint64_t*)v123;
    uint64_t v136 = v1 - 0x3c8;
    *(uint64_t*)v136 = *(uint64_t*)(v1 - 0x1b8);
    if (__x86_cond_e(v128)) {
        math_Floor(v121) /* arguments inferred */;
        uint8_t v137 = g_19d6b33;
        v121 = v137;
        v133 = *(uint64_t*)v134;
        v128 = __flags_x86_logic_and32((uint32_t)v137, (uint32_t)v137);
    } else {
        __opaque("instruction semantics are not implemented");
    }
    uint64_t v138 = v1 - 0x358;
    *(uint64_t*)v138 = (uint64_t)unknown_xmm6_b4eae4;
    if (__x86_cond_e(v128)) {
        math_Floor(v121) /* arguments inferred */;
        v133 = *(uint64_t*)v134;
    } else {
        __opaque("instruction semantics are not implemented");
    }
    uint64_t v139 = v1 - 0x370;
    *(uint64_t*)v139 = (uint64_t)unknown_xmm0_b4eb42;
    struct s_b4e7a0_7 *v140 = (struct s_b4e7a0_7 *)runtime_mapaccess1_fast32(0xc5c120, g_197e540, v133) /* arguments inferred */;
    uint64_t v141 = v140->field_8;
    uint64_t v142 = v140->field_0;
    if (v141 == 0) {
    L_b4ebd7:
        uint64_t v143 = v1 - 0x258;
        *(uint128_t*)v143 = unknown_xmm15_b4eb6e;
        uint64_t v144 = v1 - 0x250;
        *(uint128_t*)v144 = unknown_xmm15_b4eb6e;
        uint64_t v145 = v1 - 0x240;
        *(uint128_t*)v145 = unknown_xmm15_b4eb6e;
        *(uint64_t*)v143 = *(uint64_t*)v132;
        *(uint64_t*)v144 = *(uint64_t*)v135;
        *(uint64_t*)(v1 - 0x248) = *(uint64_t*)v136;
        *(uint64_t*)v145 = 0xcd1d5b;
        *(uint64_t*)(v1 - 0x238) = 5;
        v146 = (struct s_b4e7a0_8 *)runtime_mapassign_fast32(0xc5c120, g_197e540, *(uint64_t*)v134) /* arguments inferred */;
        v147 = v146->field_8;
        v148 = v146->field_0;
        uint64_t v149 = v146->field_10;
        uint64_t v150 = v147 + 1;
        if (v149 < v150) {
            uint64_t v151 = v1 - 0x2e8;
            *(uint64_t*)v151 = (uint64_t)v146;
            uint64_t v152;
            v148 = runtime_growslice(0xc99d20, v148, v147, v149, v150, &rbx=v147, &rcx=v152) /* arguments inferred */;
            v146 = (struct s_b4e7a0_8 *)*(uint64_t*)v151;
            v146->field_10 = v152;
            if (g_19d7cc0 != 0) {
                runtime_gcWriteBarrier(v148) /* arguments inferred */;
            } else {
                v146->field_0 = v148;
            }
        }
        v146->field_8 = v147 + 1;
        uint64_t v153 = v147 + v147 * 4;
        uint64_t v154 = v148 + v153 * 8;
        if (g_19d7cc0 != 0) {
            runtime_typedmemmove(0xc99d20, v154, v143, v154, v153) /* arguments inferred */;
        } else {
            *(uint64_t*)v154 = *(uint64_t*)v143;
            *(uint128_t*)(v154 + 8) = *(uint128_t*)v144;
            *(uint128_t*)(v154 + 0x18) = *(uint128_t*)v145;
        }
        g_19d77a8 = g_19d77a8 + 1;
    } else {
        uint64_t v155 = v1 - 0x338;
        *(uint64_t*)v155 = v141;
        uint8_t v156 = g_19d6b33;
        v157 = v156;
        v158 = (uint128_t)*(uint64_t*)v138;
        v159 = (uint128_t)*(uint64_t*)v139;
        v160 = __flags_x86_logic_and32((uint32_t)v156, (uint32_t)v156);
        v161 = 0;
        while (true) {
            uint64_t v162 = v1 - 0x340;
            *(uint64_t*)v162 = v161;
            uint64_t v163 = v1 - 0x2f0;
            *(uint64_t*)v163 = v142;
            v164 = *(uint64_t*)v142;
            *(uint64_t*)(v1 - 0x2d0) = v164;
            *(uint128_t*)(v1 - 0x2c8) = *(uint128_t*)(v142 + 8);
            *(uint128_t*)(v1 - 0x2b8) = *(uint128_t*)(v142 + 0x18);
            if (__x86_cond_e(v160)) {
                math_Floor(v161, &r8=v164) /* arguments inferred */;
                v161 = *(uint64_t*)v162;
                v141 = *(uint64_t*)v155;
                v142 = *(uint64_t*)v163;
                v157 = g_19d6b33;
                v158 = (uint128_t)*(uint64_t*)v138;
                v159 = (uint128_t)*(uint64_t*)v139;
            } else {
                __opaque("instruction semantics are not implemented");
            }
            flags_t v165 = __x86_float_bits64_compare_unordered__flags(mxcsr=v4, xmm4=unknown_xmm4_b4ed6d, src=(uint64_t)v158);
            if (__x86_cond_ne(v165) || __x86_cond_p(v165)) {
                v166 = 0;
            } else {
                if (v157 == 0) {
                    math_Floor(v161, &r8=v164) /* arguments inferred */;
                    v161 = *(uint64_t*)v162;
                    v141 = *(uint64_t*)v155;
                    v142 = *(uint64_t*)v163;
                    v157 = g_19d6b33;
                    v158 = (uint128_t)*(uint64_t*)v138;
                    v159 = (uint128_t)*(uint64_t*)v139;
                } else {
                    __opaque("instruction semantics are not implemented");
                }
                flags_t v167 = __x86_float_bits64_compare_unordered__flags(mxcsr=v4, xmm4=unknown_xmm4_b4edd0, src=(uint64_t)v159);
                v166 = (uint32_t)((v164 & 0xffffffffffffff00) | (uint8_t)__x86_cond_e(v167)) & (uint32_t)((v161 & 0xffffffffffffff00) | (uint8_t)__x86_cond_np(v167));
                v161 = *(uint64_t*)v162;
            }
            if (v166 != 0) break;
            v161 = v161 + 1;
            if ((int64_t)v141 <= (int64_t)v161) goto L_b4ebd7;
            v142 = v142 + 0x28;
            uint32_t v168 = v157;
            v160 = __flags_x86_logic_and32(v168, v168);
        }
    }
    v114 = *(uint64_t*)v115 + 1;
    goto L_b4e96f;
}
