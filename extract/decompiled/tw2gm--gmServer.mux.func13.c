struct s_8c34a0_1 {
    uint64_t field_0;
    struct s_8c34a0_2 *field_8;
};
struct s_8c34a0_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c34a0_3 {
    uint8_t pad_0[0x10];
    uint64_t field_10;
    uint64_t field_18;
};
struct s_8c34a0_4 {
    uint8_t pad_0[0x10];
    uint64_t field_10;
    uint64_t field_18;
};
struct s_8c34a0_5 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
};
struct s_8c34a0_6 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c34a0_7 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c34a0_8 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c34a0_9 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c34a0_10 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c34a0_11 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c34a0_12 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c34a0_13 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c34a0_14 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c34a0_15 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 68 calls with inferred arguments
uint64_t main___gmServer__mux_func13(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint32_t g_e0ff30;
    uint8_t v94;
    uint32_t v116;
    uint64_t v9, v34, v35, v36, v37, v38, v39, v40, v41, v42, v43, v44, v45, v46, v53, v54, v55, v56, v57, v59, v60, v61, v63, v82, v91, v97, v100, v117;
    uint128_t v103, v106, v109, v112;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    uint64_t v6 = rdx;
    uint64_t v7 = rcx;
    uint64_t v8 = mxcsr;
    while (true) {
        v9 = v1 - 0xe8;
        if (v9 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v7;
        runtime_morestack(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_8c439a + 8);
        v5 = *(uint64_t*)(unknown_rsp_8c439a + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_8c439a + 0x18);
        v1 = unknown_rsp_8c439a;
        v2 = unknown_r14_8c439a;
        v3 = unknown_rbp_8c439a;
        v6 = unknown_rdx_8c439a;
        v8 = unknown_mxcsr_8c439a;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v10 = v1 + 8;
    *(uint64_t*)v10 = v4;
    uint64_t v11 = v1 + 0x10;
    *(uint64_t*)v11 = v5;
    uint64_t v12 = *(uint64_t*)(v6 + 8);
    uint64_t v13 = v1 - 0x58;
    *(uint64_t*)v13 = v12;
    int64_t v15;
    uint64_t v14 = main___gmServer__gather(v12, &g_950ec2, 0xc, &rbx=v15) /* arguments inferred */;
    uint64_t v16 = v1 - 0x70;
    *(uint64_t*)v16 = v14;
    uint64_t v17 = v1 - 0xf0;
    *(uint64_t*)v17 = v15;
    uint64_t v18 = v1 - 0xd8;
    *(uint64_t*)v18 = 0;
    uint64_t v19 = 0;
    uint64_t v20 = 0;
    uint64_t v21 = 0;
    uint64_t v22 = 0;
    uint64_t v23 = 0;
    uint64_t v24 = 0;
    uint64_t v25 = 0;
    uint64_t v26 = 0;
    uint64_t v27 = 0;
    uint8_t v28 = 0;
    uint64_t v29 = 0;
    uint128_t v30 = 0;
    uint128_t v31 = 0;
    uint128_t v32 = 0;
    uint128_t v33 = 0;
    while (true) {
        v34 = v1 - 0x110;
        *(uint64_t*)v34 = v19;
        v35 = v1 - 0x80;
        *(uint64_t*)v35 = v27;
        v36 = v1 - 0x100;
        *(uint64_t*)v36 = v22;
        v37 = v1 - 0x108;
        *(uint64_t*)v37 = v23;
        v38 = v1 - 0x78;
        *(uint64_t*)v38 = v24;
        v39 = v1 - 0xb0;
        *(uint64_t*)v39 = v25;
        v40 = v1 - 0xe0;
        *(uint64_t*)v40 = v26;
        v41 = v1 - 0xd0;
        *(uint64_t*)v41 = v20;
        v42 = v1 - 0xa8;
        *(uint64_t*)v42 = v33;
        v43 = v1 - 0x118;
        *(uint64_t*)v43 = v32;
        v44 = v1 - 0xc0;
        *(uint64_t*)v44 = v31;
        v45 = v1 - 0xf8;
        *(uint64_t*)v45 = v30;
        *(uint64_t*)v9 = v29;
        v46 = v1 - 0x121;
        *(uint8_t*)v46 = v28;
        if (v15 <= (int64_t)v21) break;
        uint64_t v47 = *(uint64_t*)(v14 + v21 * 8);
        if (v47 != 0) {
            uint64_t v48 = v1 - 0xc8;
            *(uint64_t*)v48 = v21;
            uint64_t v49 = v1 - 0x68;
            *(uint64_t*)v49 = v47;
            struct s_8c34a0_1 *v50 = (struct s_8c34a0_1 *)runtime_mapaccess1_faststr(&g_8fd7e0, v47, &g_94c963, 4, v22, v24, v25, v26, v27) /* arguments inferred */;
            struct s_8c34a0_2 *v51 = v50->field_8;
            bool v52 = v50->field_0 != (uint64_t)&g_8e84c0;
            if (v52) {
                v53 = 0;
                v54 = 0;
            } else {
                v54 = v51->field_0;
                v53 = v51->field_8;
            }
            if (v52) {
                v55 = *(uint64_t*)v36;
                v56 = *(uint64_t*)v37;
                v57 = *(uint64_t*)v38;
            } else if (v53 == 0) {
                v55 = *(uint64_t*)v36;
                v56 = *(uint64_t*)v37;
                v57 = *(uint64_t*)v38;
            } else {
                uint64_t v58 = v1 - 0x120;
                *(uint64_t*)v58 = v53;
                v57 = *(uint64_t*)v38;
                v56 = *(uint64_t*)v37;
                v55 = *(uint64_t*)v36;
                v59 = 0;
                while (true) {
                    v60 = *(uint64_t*)(v54 + 8);
                    v61 = *(uint64_t*)v54;
                    bool v62 = v61 != (uint64_t)&g_8fd7e0;
                    v63 = (v62) ? 0 : v60;
                    uint64_t v64 = v1 - 0x90;
                    *(uint64_t*)v64 = v59;
                    uint64_t v65 = v1 - 0x40;
                    *(uint64_t*)v65 = v54;
                    *(uint64_t*)v37 = v56;
                    uint64_t v66 = v1 - 0xb8;
                    *(uint64_t*)v66 = v61;
                    uint64_t v67 = v1 - 0x48;
                    *(uint64_t*)v67 = v60;
                    if (!v62) {
                        struct s_8c34a0_3 *v68 = (struct s_8c34a0_3 *)*(uint64_t*)v13;
                        uint64_t v69 = v68->field_10;
                        uint64_t v70 = *(uint64_t*)v48;
                        if (v70 >= v68->field_18) {
                            runtime_panicIndex(v70, v68, v68->field_18) /* arguments inferred */;
                            __no_fallthrough(); /* inferred after call */
                        }
                        uint64_t v71 = v1 - 0x60;
                        *(uint64_t*)v71 = v63;
                        uint64_t v72 = v1 - 0x98;
                        *(uint64_t*)v72 = v55;
                        uint64_t v73 = v1 - 0x50;
                        *(uint64_t*)v73 = v57;
                        uint64_t v74 = v70 + v70 * 4;
                        uint64_t v75 = v1 - 0xa0;
                        *(uint64_t*)v75 = v74;
                        uint64_t v76 = runtime_convT32(*(uint32_t*)(v69 + v74 * 8), v68, v74) /* arguments inferred */;
                        uint64_t v77 = v1 - 0x38;
                        *(uint64_t*)v77 = v76;
                        uint64_t *v78 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v71, &g_94ecef, 8) /* arguments inferred */;
                        *v78 = (uint64_t)&g_8ec4c0;
                        if (g_e0ff30 != 0) {
                            runtime_gcWriteBarrierDX(v78) /* arguments inferred */;
                        } else {
                            v78[1] = *(uint64_t*)v77;
                        }
                        struct s_8c34a0_4 *v79 = (struct s_8c34a0_4 *)*(uint64_t*)v13;
                        if (*(uint64_t*)v48 >= v79->field_18) {
                            runtime_panicIndex(*(uint64_t*)v48) /* arguments inferred */;
                            __no_fallthrough(); /* inferred after call */
                        }
                        struct s_8c34a0_5 *v80 = (struct s_8c34a0_5 *)(v79->field_10 + *(uint64_t*)v75 * 8);
                        *(uint64_t*)v77 = runtime_convTstring(v80->field_8, v80->field_10, *(uint64_t*)v75, v79->field_18, v79->field_10) /* arguments inferred */;
                        uint64_t *v81 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v71, &g_94e314, 7) /* arguments inferred */;
                        *v81 = (uint64_t)&g_8ec380;
                        if (g_e0ff30 != 0) {
                            runtime_gcWriteBarrierDX(v81) /* arguments inferred */;
                        } else {
                            v81[1] = *(uint64_t*)v77;
                        }
                        v59 = *(uint64_t*)v64;
                        v60 = *(uint64_t*)v67;
                        v53 = *(uint64_t*)v58;
                        v56 = *(uint64_t*)v37;
                        v54 = *(uint64_t*)v65;
                        v57 = *(uint64_t*)v73;
                        v55 = *(uint64_t*)v72;
                        v61 = *(uint64_t*)v66;
                    }
                    v82 = v56 + 1;
                    if (v55 < v82) {
                        uint64_t v83;
                        v57 = runtime_growslice(&g_8f6560, &rbx=v83, &rcx=v55) /* arguments inferred */;
                        v82 = v83 + 1;
                        v53 = *(uint64_t*)v58;
                        v56 = *(uint64_t*)v37;
                        v54 = *(uint64_t*)v65;
                        v61 = *(uint64_t*)v66;
                        v59 = *(uint64_t*)v64;
                        v60 = *(uint64_t*)v67;
                    }
                    uint64_t v84 = v57 + (v56 << 4);
                    *(uint64_t*)v84 = v61;
                    if (g_e0ff30 != 0) {
                        v59 = runtime_gcWriteBarrierCX(v59, &r8=v54, &r9=v57, &r10=v55, &r11=v56) /* arguments inferred */;
                        v53 = unknown_rdx_8c4354;
                    } else {
                        *(uint64_t*)(v84 + 8) = v60;
                        v56 = v82;
                    }
                    v59 = v59 + 1;
                    if ((int64_t)v53 <= (int64_t)v59) break;
                    v54 = v54 + 0x10;
                }
            }
            *(uint64_t*)v36 = v55;
            *(uint64_t*)v37 = v56;
            *(uint64_t*)v38 = v57;
            struct s_8c34a0_6 *v85 = (struct s_8c34a0_6 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v49, &g_94cf51, 5) /* arguments inferred */;
            uint64_t *v86 = v85->field_8;
            if (v85->field_0 != (uint64_t)&g_8eab00) {
                v25 = *(uint64_t*)v39;
            } else {
                uint64_t v87 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v8, src=(uint64_t)*v86);
                v25 = *(uint64_t*)v39 + v87;
            }
            v26 = *(uint64_t*)v40;
            if (v26 == 0) {
                uint64_t v88 = v1 - 0x88;
                *(uint64_t*)v88 = v25;
                struct s_8c34a0_7 *v89 = (struct s_8c34a0_7 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v49, &g_94c537, 3, (uint64_t)&g_8eab00) /* arguments inferred */;
                uint64_t *v90 = v89->field_8;
                if (v89->field_0 != (uint64_t)&g_8eab00) {
                    v91 = *(uint64_t*)v40;
                } else {
                    v91 = __x86_float_bits64_integer_bits64_to_signed_truncate__r10(mxcsr=v8, src=(uint64_t)*v90);
                }
                *(uint64_t*)v40 = v91;
                struct s_8c34a0_8 *v92 = (struct s_8c34a0_8 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v49, &g_94e1ee, 7, (uint64_t)&g_8eab00) /* arguments inferred */;
                uint8_t *v93 = v92->field_8;
                v94 = (v92->field_0 != (uint64_t)&g_8ea1c0) ? *(uint8_t*)v46 : *v93;
                *(uint8_t*)v46 = v94;
                struct s_8c34a0_9 *v95 = (struct s_8c34a0_9 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v49, &g_94ed1f, 8, (uint64_t)&g_8ea1c0) /* arguments inferred */;
                uint64_t *v96 = v95->field_8;
                if (v95->field_0 != (uint64_t)&g_8eab00) {
                    v97 = *(uint64_t*)v9;
                } else {
                    v97 = __x86_float_bits64_integer_bits64_to_signed_truncate__r15(mxcsr=v8, src=(uint64_t)*v96);
                }
                *(uint64_t*)v9 = v97;
                struct s_8c34a0_10 *v98 = (struct s_8c34a0_10 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v49, &g_94ed07, 8, (uint64_t)&g_8eab00) /* arguments inferred */;
                uint64_t *v99 = v98->field_8;
                if (v98->field_0 != (uint64_t)&g_8eab00) {
                    v100 = *(uint64_t*)v18;
                } else {
                    v100 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v8, src=(uint64_t)*v99);
                }
                *(uint64_t*)v18 = v100;
                struct s_8c34a0_11 *v101 = (struct s_8c34a0_11 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v49, &g_94e3ae, 7, (uint64_t)&g_8eab00) /* arguments inferred */;
                uint64_t *v102 = v101->field_8;
                v103 = (v101->field_0 != (uint64_t)&g_8eab00) ? (uint128_t)*(uint64_t*)v45 : (uint128_t)*v102;
                *(uint64_t*)v45 = v103;
                struct s_8c34a0_12 *v104 = (struct s_8c34a0_12 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v49, &g_94e1f5, 7, (uint64_t)&g_8eab00) /* arguments inferred */;
                uint64_t *v105 = v104->field_8;
                v106 = (v104->field_0 != (uint64_t)&g_8eab00) ? (uint128_t)*(uint64_t*)v44 : (uint128_t)*v105;
                *(uint64_t*)v44 = v106;
                struct s_8c34a0_13 *v107 = (struct s_8c34a0_13 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v49, &g_94dbc3, 6, (uint64_t)&g_8eab00) /* arguments inferred */;
                uint64_t *v108 = v107->field_8;
                v109 = (v107->field_0 != (uint64_t)&g_8eab00) ? (uint128_t)*(uint64_t*)v43 : (uint128_t)*v108;
                *(uint64_t*)v43 = v109;
                struct s_8c34a0_14 *v110 = (struct s_8c34a0_14 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v49, &g_94d76d, 6, (uint64_t)&g_8eab00) /* arguments inferred */;
                uint64_t *v111 = v110->field_8;
                v112 = (v110->field_0 != (uint64_t)&g_8eab00) ? (uint128_t)*(uint64_t*)v42 : (uint128_t)*v111;
                *(uint64_t*)v42 = v112;
                uint8_t v114;
                struct s_8c34a0_15 *v113 = (struct s_8c34a0_15 *)runtime_mapaccess2_faststr(&g_8fd7e0, *(uint64_t*)v49, &g_94e433, 7, (uint64_t)&g_8eab00, &rbx=v114) /* arguments inferred */;
                bool v115 = v114 != 0;
                v19 = v115 ? v113->field_0 : *(uint64_t*)v34;
                v27 = v115 ? v113->field_8 : *(uint64_t*)v35;
                v25 = *(uint64_t*)v88;
                v26 = *(uint64_t*)v40;
                v116 = *(uint8_t*)v46;
                v29 = *(uint64_t*)v9;
                v117 = *(uint64_t*)v18;
                v30 = (uint128_t)*(uint64_t*)v45;
                v31 = (uint128_t)*(uint64_t*)v44;
                v32 = (uint128_t)*(uint64_t*)v43;
                v33 = (uint128_t)*(uint64_t*)v42;
            } else {
                v19 = *(uint64_t*)v34;
                v27 = *(uint64_t*)v35;
                v116 = *(uint8_t*)v46;
                v29 = *(uint64_t*)v9;
                v117 = *(uint64_t*)v18;
                v30 = (uint128_t)*(uint64_t*)v45;
                v31 = (uint128_t)*(uint64_t*)v44;
                v32 = (uint128_t)*(uint64_t*)v43;
                v33 = (uint128_t)*(uint64_t*)v42;
            }
            v20 = *(uint64_t*)v41 + 1;
            v22 = *(uint64_t*)v36;
            v24 = *(uint64_t*)v38;
            v28 = v116;
            *(uint64_t*)v18 = v117;
            v14 = *(uint64_t*)v16;
            v21 = *(uint64_t*)v48;
            v15 = *(uint64_t*)v17;
            v23 = *(uint64_t*)v37;
        } else {
            v20 = *(uint64_t*)v41;
        }
        v21 = v21 + 1;
    }
    uint64_t v118 = runtime_convTslice(v24, v23, v22, v23, v22, v24, v25, v26, v27) /* arguments inferred */;
    uint64_t v119 = v1 - 0x28;
    *(uint128_t*)v119 = unknown_xmm15_8c3a40;
    uint64_t v120 = v1 - 0x18;
    *(uint128_t*)v120 = unknown_xmm15_8c3a40;
    *(uint64_t*)v119 = (uint64_t)main___gmServer__mux_func13_1 /* 0x8c43c0 */;
    *(uint64_t*)(v1 - 0x20) = *(uint64_t*)v38;
    *(uint64_t*)v120 = *(uint64_t*)v37;
    *(uint64_t*)(v1 - 0x10) = *(uint64_t*)v36;
    uint64_t v121 = sort_SliceStable(&g_8e84c0, v118, v119, *(uint64_t*)v36, *(uint64_t*)v37) /* arguments inferred */;
    uint64_t v122 = runtime_makemap_small(v121) /* arguments inferred */;
    uint64_t v123 = v1 - 0x30;
    *(uint64_t*)v123 = v122;
    uint64_t *v124 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, v122, &g_94c153, 2) /* arguments inferred */;
    *v124 = (uint64_t)&g_8ea1c0;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierCX(v124) /* arguments inferred */;
    } else {
        v124[1] = (uint64_t)&g_d81128;
    }
    uint64_t v125 = runtime_convT64(*(uint64_t*)v39) /* arguments inferred */;
    uint64_t v126 = v1 - 0x38;
    *(uint64_t*)v126 = v125;
    uint64_t *v127 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v123, &g_94cf51, 5) /* arguments inferred */;
    *v127 = (uint64_t)&g_8eba80;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v127) /* arguments inferred */;
    } else {
        v127[1] = *(uint64_t*)v126;
    }
    *(uint64_t*)v126 = runtime_convTslice(*(uint64_t*)v38, *(uint64_t*)v37, *(uint64_t*)v36) /* arguments inferred */;
    uint64_t *v128 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v123, &g_94c963, 4) /* arguments inferred */;
    *v128 = (uint64_t)&g_8e84c0;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v128) /* arguments inferred */;
    } else {
        v128[1] = *(uint64_t*)v126;
    }
    uint64_t *v129 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v123, &g_94e1ee, 7) /* arguments inferred */;
    *v129 = (uint64_t)&g_8ea1c0;
    uint64_t v130 = (uint64_t)*(uint8_t*)v46 * 8 + 0xd81120;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierSI(v129) /* arguments inferred */;
    } else {
        v129[1] = v130;
    }
    *(uint64_t*)v126 = runtime_convT64(*(uint64_t*)v40) /* arguments inferred */;
    uint64_t *v131 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v123, &g_94c537, 3) /* arguments inferred */;
    *v131 = (uint64_t)&g_8eba80;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v131) /* arguments inferred */;
    } else {
        v131[1] = *(uint64_t*)v126;
    }
    uint64_t *v132 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v123, &g_94e433, 7) /* arguments inferred */;
    *v132 = *(uint64_t*)v34;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierCX(v132) /* arguments inferred */;
    } else {
        v132[1] = *(uint64_t*)v35;
    }
    *(uint64_t*)v126 = runtime_convT64(*(uint64_t*)v9) /* arguments inferred */;
    uint64_t *v133 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v123, &g_94ed1f, 8) /* arguments inferred */;
    *v133 = (uint64_t)&g_8eba80;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v133) /* arguments inferred */;
    } else {
        v133[1] = *(uint64_t*)v126;
    }
    *(uint64_t*)v126 = runtime_convT64(*(uint64_t*)v18) /* arguments inferred */;
    uint64_t *v134 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v123, &g_94ed07, 8) /* arguments inferred */;
    *v134 = (uint64_t)&g_8eba80;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v134) /* arguments inferred */;
    } else {
        v134[1] = *(uint64_t*)v126;
    }
    *(uint64_t*)v126 = runtime_convT64(*(uint64_t*)v45) /* arguments inferred */;
    uint64_t *v135 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v123, &g_94e3ae, 7) /* arguments inferred */;
    *v135 = (uint64_t)&g_8eab00;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v135) /* arguments inferred */;
    } else {
        v135[1] = *(uint64_t*)v126;
    }
    *(uint64_t*)v126 = runtime_convT64(*(uint64_t*)v44) /* arguments inferred */;
    uint64_t *v136 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v123, &g_94e1f5, 7) /* arguments inferred */;
    *v136 = (uint64_t)&g_8eab00;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v136) /* arguments inferred */;
    } else {
        v136[1] = *(uint64_t*)v126;
    }
    *(uint64_t*)v126 = runtime_convT64(*(uint64_t*)v43) /* arguments inferred */;
    uint64_t *v137 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v123, 0x94dbc3, 6) /* arguments inferred */;
    *v137 = 0x8eab00;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v137) /* arguments inferred */;
    } else {
        v137[1] = *(uint64_t*)v126;
    }
    *(uint64_t*)v126 = runtime_convT64(*(uint64_t*)v42) /* arguments inferred */;
    uint64_t *v138 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v123, 0x94d76d, 6) /* arguments inferred */;
    *v138 = 0x8eab00;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierCX(v138) /* arguments inferred */;
    } else {
        v138[1] = *(uint64_t*)v126;
    }
    *(uint64_t*)v126 = runtime_convT64(*(uint64_t*)v41) /* arguments inferred */;
    uint64_t *v139 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v123, 0x94ecff, 8) /* arguments inferred */;
    *v139 = 0x8eba80;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v139) /* arguments inferred */;
    } else {
        v139[1] = *(uint64_t*)v126;
    }
    *(uint64_t*)v126 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v13 + 0x18)) /* arguments inferred */;
    uint64_t *v140 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v123, 0x94f665, 9) /* arguments inferred */;
    *v140 = 0x8eba80;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v140) /* arguments inferred */;
    } else {
        v140[1] = *(uint64_t*)v126;
    }
    uint64_t *v141 = (uint64_t *)runtime_mapassign_faststr(0x8fd7e0, *(uint64_t*)v123, 0x94fecd, 0xa) /* arguments inferred */;
    *v141 = 0x8ea1c0;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v141) /* arguments inferred */;
    } else {
        v141[1] = 0xd81128;
    }
    return main___gmServer__writeJSON(*(uint64_t*)v13, *(uint64_t*)v10, *(uint64_t*)v11, 0xc8, 0x8fd7e0, *(uint64_t*)v123) /* arguments inferred */;
}
