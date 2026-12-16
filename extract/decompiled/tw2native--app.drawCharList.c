struct s_7a6240_1 {
    uint8_t pad_0[0x1b8];
    uint64_t field_1b8;
    uint64_t field_1c0;
    uint8_t pad_1c8[0x38];
    uint64_t field_200;
};
struct s_7a6240_2 {
    uint8_t pad_0[0x1f8];
    uint64_t field_1f8;
    uint64_t field_200;
};
struct s_7a6240_3 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
struct s_7a6240_4 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
struct s_7a6240_5 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
struct s_7a6240_6 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
struct s_7a6240_7 {
    uint8_t pad_0[0x1b8];
    uint64_t field_1b8;
    uint64_t field_1c0;
    uint8_t pad_1c8[0x38];
    uint64_t field_200;
};
struct s_7a6240_8 {
    uint8_t pad_0[0x1f8];
    uint64_t field_1f8;
    uint64_t field_200;
};
struct s_7a6240_9 {
    uint8_t pad_0[0xa8];
    uint64_t field_a8;
    uint8_t pad_b0[8];
    uint64_t field_b8;
};
struct s_7a6240_10 {
    uint8_t pad_0[0x1b8];
    uint64_t field_1b8;
    uint64_t field_1c0;
};
struct s_7a6240_11 {
    uint8_t pad_0[0x1f8];
    uint64_t field_1f8;
    uint64_t field_200;
};
struct s_7a6240_12 {
    uint64_t field_0;
    uint8_t pad_8[0x30];
    uint64_t field_38;
    uint64_t field_40;
};
struct s_7a6240_13 {
    uint8_t pad_0[0x228];
    uint64_t field_228;
    uint64_t field_230;
    uint64_t field_238;
    uint64_t field_240;
};
struct s_7a6240_14 {
    uint8_t pad_0[0x220];
    uint64_t field_220;
    uint64_t field_228;
};
struct s_7a6240_15 {
    uint64_t field_0;
    uint8_t pad_8[0x38];
    uint64_t field_40;
    uint8_t pad_48[0x60];
    uint64_t field_a8;
    uint64_t field_b0;
    uint64_t field_b8;
    uint64_t field_c0;
    uint64_t field_c8;
    uint64_t field_d0;
};
// assumes: go_internal_amd64 at 38 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main___app__drawCharList(uint64_t *rax) {
    extern uint32_t g_193bc50;
    extern uint64_t g_18dae70, g_18dae78, g_18dae80, g_aa97e8, g_aa97d8, g_aa97e0, g_aa9ce0, g_aa9ac8;
    uint8_t v19, v48;
    uint32_t v125;
    uint64_t v7, v17, v21, v33, v34, v49, v52, v70, v72, v96, v117, v135, v136, v137;
    uint128_t *v18;
    uint128_t *v50;
    uint64_t *v66;
    uint64_t *v115;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t *v4 = rax;
    uint128_t v5 = xmm15;
    uint64_t v6 = mxcsr;
    while (true) {
        v7 = v1 - 0x368;
        if (v7 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = (uint64_t)v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t **)(unknown_rsp_7a7140 + 8);
        v1 = unknown_rsp_7a7140;
        v2 = unknown_r14_7a7140;
        v3 = unknown_rbp_7a7140;
        v5 = unknown_xmm15_7a7140;
        v6 = unknown_mxcsr_7a7140;
    }
    uint64_t v8 = v1 - 0x3e8;
    uint64_t v9 = v1 - 8;
    *(uint64_t*)v9 = v3;
    uint64_t v10 = v1 + 8;
    *(uint64_t*)v10 = (uint64_t)v4;
    uint64_t v11 = v4[7];
    uint64_t v12 = v1 - 0x350;
    *(uint64_t*)v12 = v11;
    uint64_t v13 = v1 - 0x258;
    *(uint128_t*)v13 = v5;
    uint64_t v14 = v1 - 0x248;
    *(uint128_t*)v14 = v5;
    uint64_t v15 = v1 - 0x238;
    *(uint128_t*)v15 = v5;
    struct s_7a6240_1 *v16 = (struct s_7a6240_1 *)*v4;
    if (v16->field_200 != 0) {
        v17 = v16->field_1c0;
        v18 = v16->field_1b8;
        if (v17 == 0) {
            *(uint128_t*)v13 = v5;
            *(uint128_t*)v14 = v5;
            *(uint128_t*)v15 = v5;
            v19 = 0;
        } else {
            uint64_t v20 = v1 - 0x358;
            *(uint64_t*)v20 = v17;
            v21 = 0;
            while (true) {
                uint64_t v22 = v1 - 0x108;
                *(uint128_t*)v22 = *v18;
                uint64_t v23 = v1 - 0xf8;
                *(uint128_t*)v23 = v18[1];
                uint64_t v24 = v1 - 0xe8;
                *(uint128_t*)v24 = v18[2];
                struct s_7a6240_2 *v25 = (struct s_7a6240_2 *)*v4;
                uint64_t v26 = *(uint64_t*)(v1 - 0x100);
                uint64_t v27 = v25->field_1f8;
                if (v25->field_200 == v26) {
                    uint64_t v28 = v1 - 0x360;
                    *(uint64_t*)v28 = v21;
                    uint64_t v29 = v1 - 0x298;
                    *(uint64_t*)v29 = (uint64_t)v18;
                    if ((uint8_t)runtime_memequal(*(uint64_t*)v22, v27, v26) /* arguments inferred */ != 0) {
                        *(uint128_t*)v13 = *(uint128_t*)v22;
                        *(uint128_t*)v14 = *(uint128_t*)v23;
                        *(uint128_t*)v15 = *(uint128_t*)v24;
                        v4 = *(uint64_t **)v10;
                        v11 = *(uint64_t*)v12;
                        v5 = unknown_xmm15_7a70a2;
                        v19 = 1;
                        break;
                    }
                    v4 = *(uint64_t **)v10;
                    v21 = *(uint64_t*)v28;
                    v11 = *(uint64_t*)v12;
                    v18 = *(uint128_t **)v29;
                    v17 = *(uint64_t*)v20;
                    v5 = unknown_xmm15_7a70a2;
                }
                v21 = v21 + 1;
                if ((int64_t)v17 <= (int64_t)v21) {
                    *(uint128_t*)v13 = v5;
                    *(uint128_t*)v14 = v5;
                    *(uint128_t*)v15 = v5;
                    v19 = 0;
                    break;
                }
                v18 = v18 + 3 /* 0x30 bytes */;
            }
        }
    } else {
        v19 = 0;
    }
    uint64_t v30 = v1 - 0x168;
    *(uint128_t*)v30 = *(uint128_t*)v13;
    *(uint128_t*)(v1 - 0x158) = *(uint128_t*)v14;
    *(uint128_t*)(v1 - 0x148) = *(uint128_t*)v15;
    if (v19 != 0) {
        uint64_t v31 = v1 - 0x1f8;
        *(uint128_t*)v31 = *(uint128_t*)v13;
        uint64_t v32 = v1 - 0x1e8;
        *(uint128_t*)v32 = *(uint128_t*)v14;
        *(uint128_t*)(v1 - 0x1d8) = *(uint128_t*)v15;
        v33 = *(uint64_t*)(v1 - 0x1e0);
        if (v33 == 0) {
            v33 = *(uint64_t*)runtime_mapaccess1_faststr(&g_7cd660, *(uint64_t*)(*v4 + 0x208), *(uint64_t*)v31, *(uint64_t*)(v1 - 0x1f0)) /* arguments inferred */;
            v4 = *(uint64_t **)v10;
            v11 = *(uint64_t*)v12;
            v5 = unknown_xmm15_7a6386;
        }
        if (v33 == 9 || v33 > 8) {
            if ((int64_t)*(uint64_t*)v32 < 0xa) v33 = 9;
        }
        v34 = *(uint64_t*)(v1 - 0x140);
        if (v34 == 0) {
            uint64_t v35 = v1 - 0x390;
            *(uint64_t*)v35 = v33;
            v34 = *(uint64_t*)runtime_mapaccess1_faststr(&g_7cd660, *(uint64_t*)(*v4 + 0x218), *(uint64_t*)v30, *(uint64_t*)(v1 - 0x160)) /* arguments inferred */;
            v4 = *(uint64_t **)v10;
            v11 = *(uint64_t*)v12;
            v33 = *(uint64_t*)v35;
            v5 = unknown_xmm15_7a63f0;
        }
        if (v33 == 8) {
            struct s_7a6240_5 *v36 = (struct s_7a6240_5 *)main___app__sceneCover(v4, 4, g_18dae70, g_18dae78, g_18dae80) /* arguments inferred */;
            if (v36 == 0) {
                v4 = *(uint64_t **)v10;
            } else {
                v4 = *(uint64_t **)v10;
                struct s_7a6240_6 *v37 = (struct s_7a6240_6 *)v4[6];
                if (v37->field_0 == v36->field_0 && v37->field_8 == v36->field_8) {
                    uint64_t v38 = v37->field_18;
                    uint64_t v39 = v36->field_18;
                    if (v37->field_10 != v36->field_10) {
                        runtime_memmove(v37->field_10, v36->field_10, ((int64_t)v38 > (int64_t)v39 ? v39 : v38)) /* arguments inferred */;
                        v4 = *(uint64_t **)v10;
                    }
                }
            }
            v11 = *(uint64_t*)v12;
            v5 = unknown_xmm15_7a64ca;
        } else if (v33 == 9) {
            if (v34 - 1 <= 2) {
                struct s_7a6240_3 *v40 = (struct s_7a6240_3 *)main___app__birthScene(v4, v34) /* arguments inferred */;
                if (v40 == 0) {
                    v4 = *(uint64_t **)v10;
                } else {
                    v4 = *(uint64_t **)v10;
                    struct s_7a6240_4 *v41 = (struct s_7a6240_4 *)v4[6];
                    if (v41->field_0 == v40->field_0 && v41->field_8 == v40->field_8) {
                        uint64_t v42 = v41->field_18;
                        uint64_t v43 = v40->field_18;
                        if (v41->field_10 != v40->field_10) {
                            runtime_memmove(v41->field_10, v40->field_10, ((int64_t)v42 > (int64_t)v43 ? v43 : v42)) /* arguments inferred */;
                            v4 = *(uint64_t **)v10;
                        }
                    }
                }
                v11 = *(uint64_t*)v12;
                v5 = unknown_xmm15_7a6440;
            }
        }
    }
    uint64_t v44 = v1 - 0x288;
    *(uint128_t*)v44 = v5;
    uint64_t v45 = v1 - 0x278;
    *(uint128_t*)v45 = v5;
    uint64_t v46 = v1 - 0x268;
    *(uint128_t*)v46 = v5;
    struct s_7a6240_7 *v47 = (struct s_7a6240_7 *)*v4;
    if (v47->field_200 == 0) {
        v48 = 0;
    } else {
        v49 = v47->field_1c0;
        v50 = v47->field_1b8;
        if (v49 == 0) {
            *(uint128_t*)v44 = v5;
            *(uint128_t*)v45 = v5;
            *(uint128_t*)v46 = v5;
            v48 = 0;
        } else {
            uint64_t v51 = v1 - 0x358;
            *(uint64_t*)v51 = v49;
            v52 = 0;
            while (true) {
                uint64_t v53 = v1 - 0x138;
                *(uint128_t*)v53 = *v50;
                uint64_t v54 = v1 - 0x128;
                *(uint128_t*)v54 = v50[1];
                uint64_t v55 = v1 - 0x118;
                *(uint128_t*)v55 = v50[2];
                struct s_7a6240_8 *v56 = (struct s_7a6240_8 *)*v4;
                uint64_t v57 = *(uint64_t*)(v1 - 0x130);
                uint64_t v58 = v56->field_1f8;
                if (v56->field_200 == v57) {
                    uint64_t v59 = v1 - 0x360;
                    *(uint64_t*)v59 = v52;
                    uint64_t v60 = v1 - 0x298;
                    *(uint64_t*)v60 = (uint64_t)v50;
                    if ((uint8_t)runtime_memequal(*(uint64_t*)v53, v58, v57) /* arguments inferred */ != 0) {
                        *(uint128_t*)v44 = *(uint128_t*)v53;
                        *(uint128_t*)v45 = *(uint128_t*)v54;
                        *(uint128_t*)v46 = *(uint128_t*)v55;
                        v4 = *(uint64_t **)v10;
                        v11 = *(uint64_t*)v12;
                        v5 = unknown_xmm15_7a6fad;
                        v48 = 1;
                        break;
                    }
                    v4 = *(uint64_t **)v10;
                    v52 = *(uint64_t*)v59;
                    v11 = *(uint64_t*)v12;
                    v50 = *(uint128_t **)v60;
                    v49 = *(uint64_t*)v51;
                    v5 = unknown_xmm15_7a6fad;
                }
                v52 = v52 + 1;
                if ((int64_t)v49 <= (int64_t)v52) {
                    *(uint128_t*)v44 = v5;
                    *(uint128_t*)v45 = v5;
                    *(uint128_t*)v46 = v5;
                    v48 = 0;
                    break;
                }
                v50 = v50 + 3 /* 0x30 bytes */;
            }
        }
    }
    uint64_t v61 = v1 - 0x198;
    *(uint128_t*)v61 = *(uint128_t*)v44;
    uint64_t v62 = v1 - 0x188;
    *(uint128_t*)v62 = *(uint128_t*)v45;
    uint64_t v63 = v1 - 0x178;
    *(uint128_t*)v63 = *(uint128_t*)v46;
    uint64_t v64 = v11 - 0xc0;
    uint64_t v65 = v1 - 0x380;
    *(uint64_t*)v65 = v64;
    if (v48 == 0) {
        v66 = v4;
    } else {
        uint64_t v67 = v1 - 0x358;
        *(uint64_t*)v67 = v4[8];
        uint64_t v68 = v1 - 0x228;
        *(uint128_t*)v68 = *(uint128_t*)v44;
        uint64_t v69 = v1 - 0x218;
        *(uint128_t*)v69 = *(uint128_t*)v45;
        *(uint128_t*)(v1 - 0x208) = *(uint128_t*)v46;
        v70 = *(uint64_t*)(v1 - 0x210);
        if (v70 == 0) {
            v70 = *(uint64_t*)runtime_mapaccess1_faststr(&g_7cd660, *(uint64_t*)(*v4 + 0x208), *(uint64_t*)v68, *(uint64_t*)(v1 - 0x220)) /* arguments inferred */;
            v4 = *(uint64_t **)v10;
            v64 = *(uint64_t*)v65;
            v5 = unknown_xmm15_7a6635;
        }
        if (v70 == 9 || v70 > 8) {
            if ((int64_t)*(uint64_t*)v69 < 0xa) v70 = 9;
        }
        uint64_t v71 = v1 - 0x170;
        v72 = *(uint64_t*)v71;
        if (v72 == 0) {
            uint64_t v73 = v1 - 0x398;
            *(uint64_t*)v73 = v70;
            v72 = *(uint64_t*)runtime_mapaccess1_faststr(&g_7cd660, *(uint64_t*)(*v4 + 0x218), *(uint64_t*)v61, *(uint64_t*)(v1 - 0x190)) /* arguments inferred */;
            v4 = *(uint64_t **)v10;
            v64 = *(uint64_t*)v65;
            v70 = *(uint64_t*)v73;
            v5 = unknown_xmm15_7a66b0;
        }
        if (v70 != 8 && v70 == 9 && v72 - 1 <= 2) {
            *(uint64_t*)v7 = v72;
            *(uint64_t*)v67 = v4[8];
            uint64_t v74 = v1 - 0xd8;
            *(uint128_t*)v74 = v5;
            uint64_t v75 = v1 - 0xc8;
            *(uint128_t*)v75 = v5;
            *(uint128_t*)(v1 - 0xb8) = v5;
            uint64_t v76 = v1 - 0x3f8;
            *(uint64_t*)v76 = v9;
            uint64_t v77 = sub_462ad9(v4) /* arguments inferred */;
            v9 = *(uint64_t*)v76;
            *(uint64_t*)v75 = v1 - 0x328;
            *(uint32_t*)(v1 - 0xcc) = runtime_fastrand(v77) /* arguments inferred */;
            uint64_t v78 = runtime_mapassign_fast64(&g_7ccd60, v74, 1) /* arguments inferred */;
            *(uint64_t*)v78 = g_aa97e8;
            uint64_t v79 = runtime_mapassign_fast64(&g_7ccd60, v74, 2) /* arguments inferred */;
            *(uint64_t*)v79 = g_aa97d8;
            uint64_t v80 = runtime_mapassign_fast64(&g_7ccd60, v74, 3) /* arguments inferred */;
            *(uint64_t*)v80 = g_aa97e0;
            uint8_t v81;
            runtime_mapaccess2_fast64(&g_7ccd60, v74, *(uint64_t*)v7, &rbx=v81) /* arguments inferred */;
            v64 = *(uint64_t*)v65;
            v4 = (uint64_t *)*(uint64_t*)v10;
        }
        main___app__drawCharStage(v4, *(uint64_t*)v61, *(uint64_t*)(v1 - 0x190), *(uint64_t*)v62, *(uint64_t*)(v1 - 0x180), *(uint64_t*)v63, *(uint64_t*)v71, v64) /* arguments inferred */;
        v66 = *(uint64_t **)v10;
        v11 = *(uint64_t*)v12;
        v64 = *(uint64_t*)v65;
    }
    uint64_t v82 = v1 - 0xa8;
    uint64_t v83 = v1 - 0x3f8;
    *(uint64_t*)v83 = v9;
    uint64_t *v84 = (uint64_t *)sub_462e5a(v66) /* arguments inferred */;
    uint64_t v85 = *(uint64_t*)v83;
    uint64_t v86 = v11 - 0x76;
    uint64_t v87 = v1 - 0x358;
    *(uint64_t*)v87 = v86;
    *(uint64_t*)(v1 - 0x98) = v86;
    uint64_t v88 = v84[0x16];
    uint64_t v89 = v88 + 1;
    uint64_t *v90 = v84 + 0x15 /* 0xa8 bytes */;
    uint64_t v91 = *v90;
    uint64_t v92 = v84[0x17];
    *(uint64_t*)(v1 - 0x290) = (uint64_t)v90;
    if (v92 < v89) {
        uint64_t v93;
        v91 = runtime_growslice(&g_7ef1e0, v91, v88, v92, v89, v86, v90, v64, &rbx=v88, &rcx=v93) /* arguments inferred */;
        struct s_7a6240_9 *v94 = (struct s_7a6240_9 *)*(uint64_t*)v10;
        v94->field_b8 = v93;
        if (g_193bc50 != 0) {
            runtime_gcWriteBarrier(v91) /* arguments inferred */;
        } else {
            v94->field_a8 = v91;
        }
        v11 = *(uint64_t*)v12;
        v86 = *(uint64_t*)v87;
        v84 = *(uint64_t **)v10;
    }
    v84[0x16] = v88 + 1;
    uint64_t v95 = v91 + ((v88 + v88 * 4) << 4);
    if (g_193bc50 != 0) {
        runtime_typedmemmove(&g_7ef1e0, v95, v82, v95) /* arguments inferred */;
        v96 = *(uint64_t*)v10;
        v11 = *(uint64_t*)v12;
        v86 = *(uint64_t*)v87;
    } else {
        *(uint64_t*)v83 = v85;
        v96 = sub_462e5a(v84, v91) /* arguments inferred */;
        v85 = *(uint64_t*)v83;
    }
    uint64_t v97 = v1 - 0x348;
    *(uint128_t*)v97 = unknown_xmm15_7a69d4;
    uint64_t v98 = v1 - 0x338;
    *(uint128_t*)v98 = unknown_xmm15_7a69d4;
    uint64_t v99 = v11 - 0xb4;
    uint128_t v100 = __x86_float_bits64_integer_bits64_from_signed__xmm2(mxcsr=v6, xmm2=0, src=v99);
    *(uint64_t*)v97 = v100;
    uint64_t v101 = g_aa9ce0;
    uint64_t v102 = v1 - 0x340;
    *(uint64_t*)v102 = v101;
    uint128_t v103 = __x86_float_bits64_integer_bits64_from_signed__xmm3(mxcsr=v6, xmm3=0, src=v86);
    uint64_t v104 = v1 - 0x378;
    *(uint64_t*)v104 = v103;
    uint128_t v105 = __x86_float_bits64_subtract__xmm3(mxcsr=v6, xmm3=v103, src=(uint64_t)g_aa9ac8);
    *(uint64_t*)v98 = v105;
    uint64_t v106 = v1 - 0x330;
    *(uint64_t*)v106 = v101;
    uint64_t v107 = *(uint64_t*)(v96 + 0x30);
    uint64_t v108;
    main___canvas__inkStroke(v107, v97, 2, 2, 0x1d2127, v107, v99, &r9=v108) /* arguments inferred */;
    *(uint128_t*)v97 = unknown_xmm15_7a6aa1;
    *(uint128_t*)v98 = unknown_xmm15_7a6aa1;
    uint128_t v109 = __x86_float_bits64_add__xmm2(mxcsr=v6, xmm2=(uint128_t)*(uint64_t*)v104, src=(uint64_t)g_aa9ac8);
    *(uint64_t*)v97 = v109;
    uint64_t v110 = g_aa9ce0;
    *(uint64_t*)v102 = v110;
    uint128_t v111 = __x86_float_bits64_integer_bits64_from_signed__xmm3(mxcsr=v6, xmm3=0, src=*(uint64_t*)v12 - 0x38);
    *(uint64_t*)v98 = v111;
    *(uint64_t*)v106 = v110;
    uint64_t *v112 = *(uint64_t **)v10;
    main___canvas__inkStroke(v112[6], v97, 2, 2, 0x1d2127, v112, /*?*/ v108) /* arguments inferred */;
    uint64_t v113 = 0;
    while ((int64_t)v113 < 6) {
        uint64_t v114 = v1 - 0x370;
        *(uint64_t*)v114 = v113;
        v115 = *(uint64_t **)v10;
        struct s_7a6240_10 *v116 = (struct s_7a6240_10 *)*v115;
        v117 = v113 * 0x3c + 0x6a;
        if ((int64_t)v116->field_1c0 <= (int64_t)v113) {
            main___app__charSlotEmpty(v115, *(uint64_t*)v65, v117, v113) /* arguments inferred */;
        } else {
            uint128_t *v118 = (uint128_t *)(v116->field_1b8 + ((v113 + v113 * 2) << 4));
            uint64_t v119 = v1 - 0x1c8;
            *(uint128_t*)v119 = *v118;
            *(uint128_t*)(v1 - 0x1b8) = v118[1];
            *(uint128_t*)(v1 - 0x1a8) = v118[2];
            struct s_7a6240_11 *v120 = (struct s_7a6240_11 *)*v115;
            uint64_t v121 = v120->field_200;
            uint64_t v122 = v120->field_1f8;
            if (*(uint64_t*)(v1 - 0x1c0) == v121) {
                uint64_t v123 = v1 - 0x388;
                *(uint64_t*)v123 = v117;
                uint32_t v124 = runtime_memequal(v122, *(uint64_t*)v119, v121) /* arguments inferred */;
                v117 = *(uint64_t*)v123;
                v115 = *(uint64_t **)v10;
                v125 = v124;
            } else {
                v125 = 0;
            }
            main___app__charSlot(v115, *(uint64_t*)v65, v117, v119, v125) /* arguments inferred */;
        }
        v113 = *(uint64_t*)v114 + 1;
    }
    uint64_t *v126 = *(uint64_t **)v10;
    uint64_t v127 = v126[8];
    *(uint8_t*)v8 = 0;
    main___app__button(v126, &g_7fb5e9, 4, &g_8024ca, 0xf, 0x1a, v127 - 0x64, 0x54, 0x18) /* arguments inferred */;
    uint64_t *v128 = *(uint64_t **)v10;
    uint64_t v129 = v128[8];
    *(uint8_t*)v8 = 0;
    main___app__button(v128, &g_7fb3c5, 4, &g_7fcf32, 7, 0x1a, v129 - 0x40, 0x54, 0x18) /* arguments inferred */;
    struct s_7a6240_12 *v130 = (struct s_7a6240_12 *)*(uint64_t*)v10;
    if (*(uint64_t*)(v130->field_0 + 0x200) == 0) {
        main___app__buttonDim(v130, &g_7fb9c7, 5, &g_7fcf16, 7, v130->field_38 - 0x72, v130->field_40 - 0x40, 0x58, 0x18) /* arguments inferred */;
    } else {
        uint64_t v131 = v130->field_38;
        uint64_t v132 = v130->field_40;
        *(uint8_t*)v8 = 1;
        main___app__button(v130, &g_7fb9c7, 5, &g_7fcf16, 7, v131 - 0x72, v132 - 0x40, 0x58, 0x18) /* arguments inferred */;
    }
    struct s_7a6240_15 *v133 = (struct s_7a6240_15 *)*(uint64_t*)v10;
    struct s_7a6240_13 *v134 = (struct s_7a6240_13 *)v133->field_0;
    if (v134->field_228 == 0) {
        v135 = 0xfcf8ef;
        v136 = 0x34;
        v137 = (uint64_t)&g_81760f;
    } else {
        uint64_t v138 = v134->field_240;
        if ((uint8_t)time_Time_Before(v133->field_c0, v133->field_c8, v133->field_d0, v134->field_230, v134->field_238, v138, v134) /* arguments inferred */ == 0) {
            v133 = (struct s_7a6240_15 *)*(uint64_t*)v10;
            v135 = 0xfcf8ef;
            v136 = 0x34;
            v137 = (uint64_t)&g_81760f;
        } else {
            v133 = (struct s_7a6240_15 *)*(uint64_t*)v10;
            struct s_7a6240_14 *v139 = (struct s_7a6240_14 *)v133->field_0;
            v137 = v139->field_220;
            v136 = v139->field_228;
            v135 = 0xf2c49c;
        }
    }
    uint64_t v140 = v1 - 0x58;
    *(uint64_t*)v83 = v85;
    uint64_t v141 = sub_462e5a(v135) /* arguments inferred */;
    uint64_t v142 = *(uint64_t*)v83;
    *(uint64_t*)v140 = v137;
    *(uint64_t*)(v1 - 0x50) = v136;
    *(uint64_t*)(v1 - 0x48) = (uint64_t)((int64_t)((*(uint64_t*)v65 >> 0x3f) + *(uint64_t*)v12 - 0xc0) >> 1);
    uint64_t v143 = v133->field_40 - 0x2e;
    *(uint64_t*)(v1 - 0x40) = v143;
    *(uint32_t*)(v1 - 0x30) = v141;
    uint64_t v144 = v133->field_b0;
    uint64_t v145 = v144 + 1;
    uint64_t v146 = v133->field_a8;
    uint64_t v147 = v133->field_b8;
    if (v147 < v145) {
        uint64_t v148;
        v141 = runtime_growslice(0x7ef1e0, v146, v144, v147, v145, v143, *(uint64_t*)v12, &rbx=v144, &rcx=v148) /* arguments inferred */;
        v133 = (struct s_7a6240_15 *)*(uint64_t*)v10;
        v133->field_b8 = v148;
        if (g_193bc50 != 0) {
            runtime_gcWriteBarrier(v141) /* arguments inferred */;
        } else {
            v133->field_a8 = v141;
        }
        v146 = v141;
    }
    v133->field_b0 = v144 + 1;
    uint64_t v149 = v146 + ((v144 + v144 * 4) << 4);
    if (g_193bc50 != 0) {
        runtime_typedmemmove(0x7ef1e0, v149, v140, v149) /* arguments inferred */;
    } else {
        *(uint64_t*)v83 = v142;
        sub_462e5a(v141, v146) /* arguments inferred */;
    }
}
