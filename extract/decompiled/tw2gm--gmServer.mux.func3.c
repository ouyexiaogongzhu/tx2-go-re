struct s_8c7120_1 {
    uint64_t field_0;
    struct s_8c7120_2 *field_8;
};
struct s_8c7120_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c7120_3 {
    uint64_t field_0;
    struct s_8c7120_4 *field_8;
};
struct s_8c7120_4 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c7120_5 {
    uint8_t pad_0[0x10];
    uint64_t field_10;
    uint64_t field_18;
};
struct s_8c7120_6 {
    uint8_t pad_0[0x10];
    uint64_t field_10;
    uint64_t field_18;
};
struct s_8c7120_7 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
};
// assumes: go_internal_amd64 at 33 calls with inferred arguments
uint64_t main___gmServer__mux_func3(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint32_t g_e0ff30;
    uint64_t v8, v25, v26, v27, v28, v29, v30, v37, v38, v39, v40, v41, v42, v43, v45, v48, v53, v54, v56, v57, v58, v60, v82;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    uint64_t v6 = rdx;
    uint64_t v7 = rcx;
    while (true) {
        v8 = v1 - 0x90;
        if (v8 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v7;
        runtime_morestack(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_8c7920 + 8);
        v4 = *(uint64_t*)(unknown_rsp_8c7920 + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_8c7920 + 0x18);
        v1 = unknown_rsp_8c7920;
        v2 = unknown_r14_8c7920;
        v3 = unknown_rbp_8c7920;
        v6 = unknown_rdx_8c7920;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v9 = v1 + 0x10;
    *(uint64_t*)v9 = v4;
    uint64_t v10 = v1 + 8;
    *(uint64_t*)v10 = v5;
    uint64_t v11 = *(uint64_t*)(v6 + 8);
    uint64_t v12 = v1 - 0x40;
    *(uint64_t*)v12 = v11;
    uint64_t v13;
    uint64_t v14 = main___gmServer__gather(v11, &g_952666, 0xe, &rbx=v13) /* arguments inferred */;
    uint64_t v15 = v1 - 0x60;
    *(uint64_t*)v15 = v14;
    uint64_t v16 = v1 - 0xc0;
    *(uint64_t*)v16 = v13;
    uint64_t v17 = 0;
    uint64_t v18 = 0;
    uint64_t v19 = 0;
    uint64_t v20 = 0;
    uint64_t v21 = 0;
    uint64_t v22 = 0;
    uint64_t v23 = 0;
    uint64_t v24 = 0;
    while (true) {
        v25 = v1 - 0xb8;
        *(uint64_t*)v25 = v19;
        v26 = v1 - 0x50;
        *(uint64_t*)v26 = v21;
        v27 = v1 - 0x38;
        *(uint64_t*)v27 = v24;
        v28 = v1 - 0x88;
        *(uint64_t*)v28 = v22;
        *(uint64_t*)v8 = v23;
        v29 = v1 - 0xb0;
        *(uint64_t*)v29 = v20;
        v30 = v1 - 0xa8;
        *(uint64_t*)v30 = v17;
        if ((int64_t)v13 <= (int64_t)v18) break;
        uint64_t v31 = *(uint64_t*)(v14 + v18 * 8);
        if (v31 != 0) {
            uint64_t v32 = v1 - 0xa0;
            *(uint64_t*)v32 = v18;
            uint64_t v33 = v1 - 0x58;
            *(uint64_t*)v33 = v31;
            struct s_8c7120_1 *v34 = (struct s_8c7120_1 *)runtime_mapaccess1_faststr(&g_8fd7e0, v31, &g_94d9c5, 6, v19, v21) /* arguments inferred */;
            struct s_8c7120_2 *v35 = v34->field_8;
            bool v36 = v34->field_0 != (uint64_t)&g_8e84c0;
            if (v36) {
                v37 = 0;
                v38 = 0;
            } else {
                v38 = v35->field_0;
                v37 = v35->field_8;
            }
            if (v36) {
                v39 = *(uint64_t*)v25;
                v40 = *(uint64_t*)v29;
                v41 = *(uint64_t*)v26;
            } else {
                v42 = *(uint64_t*)v25;
                v43 = v42 + v37;
                uint64_t v44 = v1 - 0x70;
                *(uint64_t*)v44 = v43;
                v45 = *(uint64_t*)v29;
                if (v45 < v43) {
                    uint64_t v46 = v1 - 0x68;
                    *(uint64_t*)v46 = v38;
                    uint64_t v47 = v1 - 0xc8;
                    *(uint64_t*)v47 = v37;
                    v48 = runtime_growslice(&g_8f6560, *(uint64_t*)v26, v42, v45, v43, v38, &rcx=v45) /* arguments inferred */;
                    v37 = *(uint64_t*)v47;
                    v38 = *(uint64_t*)v46;
                    v42 = *(uint64_t*)v25;
                    v43 = *(uint64_t*)v44;
                } else {
                    v48 = *(uint64_t*)v26;
                }
                if (v42 > v43) {
                    runtime_panicSliceB(v42, v48, v43) /* arguments inferred */;
                    __no_fallthrough(); /* inferred after call */
                }
                *(uint64_t*)v29 = v45;
                *(uint64_t*)v26 = v48;
                uint64_t v49 = ((v42 << 4) & (uint64_t)((int64_t)(v42 - v45) >> 63)) + v48;
                runtime_typedslicecopy(&g_8f6560, v49, v37, v38, v37, v38, v49) /* arguments inferred */;
                v39 = *(uint64_t*)v44;
                v40 = *(uint64_t*)v29;
                v41 = *(uint64_t*)v26;
            }
            *(uint64_t*)v25 = v39;
            *(uint64_t*)v26 = v41;
            *(uint64_t*)v29 = v40;
            struct s_8c7120_3 *v50 = (struct s_8c7120_3 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v33, &g_94cf33, 5) /* arguments inferred */;
            struct s_8c7120_4 *v51 = v50->field_8;
            bool v52 = v50->field_0 != (uint64_t)&g_8e84c0;
            if (v52) {
                v53 = 0;
                v54 = 0;
            } else {
                v54 = v51->field_0;
                v53 = v51->field_8;
            }
            if (v52) {
                v22 = *(uint64_t*)v28;
                v23 = *(uint64_t*)v8;
                v24 = *(uint64_t*)v27;
            } else if (v53 == 0) {
                v23 = *(uint64_t*)v8;
                v22 = *(uint64_t*)v28;
                v24 = *(uint64_t*)v27;
            } else {
                uint64_t v55 = v1 - 0xd0;
                *(uint64_t*)v55 = v53;
                v24 = *(uint64_t*)v27;
                v22 = *(uint64_t*)v28;
                v23 = *(uint64_t*)v8;
                v56 = 0;
                while (true) {
                    v57 = *(uint64_t*)(v54 + 8);
                    v58 = *(uint64_t*)v54;
                    bool v59 = v58 != (uint64_t)&g_8fd7e0;
                    v60 = (v59) ? 0 : v57;
                    *(uint64_t*)v8 = v23;
                    uint64_t v61 = v1 - 0x70;
                    *(uint64_t*)v61 = v56;
                    uint64_t v62 = v1 - 0x20;
                    *(uint64_t*)v62 = v54;
                    uint64_t v63 = v1 - 0x28;
                    *(uint64_t*)v63 = v57;
                    uint64_t v64 = v1 - 0x98;
                    *(uint64_t*)v64 = v58;
                    if (!v59) {
                        struct s_8c7120_5 *v65 = (struct s_8c7120_5 *)*(uint64_t*)v12;
                        uint64_t v66 = v65->field_18;
                        uint64_t v67 = v65->field_10;
                        uint64_t v68 = *(uint64_t*)v32;
                        if (v68 >= v66) {
                            runtime_panicIndex(v68, v65, v66, v66, v67, v68) /* arguments inferred */;
                            __no_fallthrough(); /* inferred after call */
                        }
                        uint64_t v69 = v1 - 0x30;
                        *(uint64_t*)v69 = v24;
                        uint64_t v70 = v1 - 0x48;
                        *(uint64_t*)v70 = v60;
                        uint64_t v71 = v1 - 0x78;
                        *(uint64_t*)v71 = v22;
                        uint64_t v72 = v68 + v68 * 4;
                        uint64_t v73 = v1 - 0x80;
                        *(uint64_t*)v73 = v72;
                        uint64_t v75;
                        uint64_t v76;
                        uint64_t v74 = runtime_convT32(*(uint32_t*)(v67 + v72 * 8), v65, v72, v66, v67, v68, &rsi=v75, &r8=v76) /* arguments inferred */;
                        uint64_t v77 = v1 - 0x18;
                        *(uint64_t*)v77 = v74;
                        uint64_t *v78 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v70, &g_94d221, 5, /*?*/ v75, /*?*/ v76) /* arguments inferred */;
                        *v78 = (uint64_t)&g_8ec4c0;
                        if (g_e0ff30 != 0) {
                            runtime_gcWriteBarrierDX(v78) /* arguments inferred */;
                        } else {
                            v78[1] = *(uint64_t*)v77;
                        }
                        struct s_8c7120_6 *v79 = (struct s_8c7120_6 *)*(uint64_t*)v12;
                        if (*(uint64_t*)v32 >= v79->field_18) {
                            runtime_panicIndex(*(uint64_t*)v32) /* arguments inferred */;
                            __no_fallthrough(); /* inferred after call */
                        }
                        struct s_8c7120_7 *v80 = (struct s_8c7120_7 *)(v79->field_10 + *(uint64_t*)v73 * 8);
                        *(uint64_t*)v77 = runtime_convTstring(v80->field_8, v80->field_10, *(uint64_t*)v73, v79->field_18, v79->field_10) /* arguments inferred */;
                        uint64_t *v81 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v70, &g_94f77c, 9) /* arguments inferred */;
                        *v81 = (uint64_t)&g_8ec380;
                        if (g_e0ff30 != 0) {
                            runtime_gcWriteBarrierDX(v81) /* arguments inferred */;
                        } else {
                            v81[1] = *(uint64_t*)v77;
                        }
                        v56 = *(uint64_t*)v61;
                        v57 = *(uint64_t*)v63;
                        v53 = *(uint64_t*)v55;
                        v54 = *(uint64_t*)v62;
                        v22 = *(uint64_t*)v71;
                        v23 = *(uint64_t*)v8;
                        v24 = *(uint64_t*)v69;
                        v58 = *(uint64_t*)v64;
                    }
                    v82 = v23 + 1;
                    if (v22 < v82) {
                        uint64_t v83;
                        v24 = runtime_growslice(&g_8f6560, &rbx=v83, &rcx=v22) /* arguments inferred */;
                        v82 = v83 + 1;
                        v53 = *(uint64_t*)v55;
                        v54 = *(uint64_t*)v62;
                        v23 = *(uint64_t*)v8;
                        v58 = *(uint64_t*)v64;
                        v56 = *(uint64_t*)v61;
                        v57 = *(uint64_t*)v63;
                    }
                    uint64_t v84 = v24 + (v23 << 4);
                    *(uint64_t*)v84 = v58;
                    if (g_e0ff30 != 0) {
                        v56 = runtime_gcWriteBarrierCX(v56, &r8=v54, &r9=v22, &r11=v24) /* arguments inferred */;
                        v23 = unknown_r12_8c78d0;
                        v53 = unknown_rdx_8c78d0;
                    } else {
                        *(uint64_t*)(v84 + 8) = v57;
                        v23 = v82;
                    }
                    v56 = v56 + 1;
                    if ((int64_t)v53 <= (int64_t)v56) break;
                    v54 = v54 + 0x10;
                }
            }
            v17 = *(uint64_t*)v30 + 1;
            v13 = *(uint64_t*)v16;
            v20 = *(uint64_t*)v29;
            v19 = *(uint64_t*)v25;
            v21 = *(uint64_t*)v26;
            v14 = *(uint64_t*)v15;
            v18 = *(uint64_t*)v32;
        }
        v18 = v18 + 1;
    }
    uint64_t v85 = runtime_makemap_small(v14) /* arguments inferred */;
    uint64_t v86 = v1 - 0x10;
    *(uint64_t*)v86 = v85;
    uint64_t *v87 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, v85, &g_94c153, 2) /* arguments inferred */;
    *v87 = (uint64_t)&g_8ea1c0;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v87) /* arguments inferred */;
    } else {
        v87[1] = (uint64_t)&g_d81128;
    }
    uint64_t v88 = runtime_convTslice(*(uint64_t*)v26, *(uint64_t*)v25, *(uint64_t*)v29) /* arguments inferred */;
    uint64_t v89 = v1 - 0x18;
    *(uint64_t*)v89 = v88;
    uint64_t *v90 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v86, &g_94d9c5, 6) /* arguments inferred */;
    *v90 = (uint64_t)&g_8e84c0;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierSI(v90) /* arguments inferred */;
    } else {
        v90[1] = *(uint64_t*)v89;
    }
    *(uint64_t*)v89 = runtime_convTslice(*(uint64_t*)v27, *(uint64_t*)v8, *(uint64_t*)v28) /* arguments inferred */;
    uint64_t *v91 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v86, &g_94cf33, 5) /* arguments inferred */;
    *v91 = (uint64_t)&g_8e84c0;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierCX(v91) /* arguments inferred */;
    } else {
        v91[1] = *(uint64_t*)v89;
    }
    *(uint64_t*)v89 = runtime_convT64(*(uint64_t*)v30) /* arguments inferred */;
    uint64_t *v92 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v86, &g_94ecff, 8) /* arguments inferred */;
    *v92 = (uint64_t)&g_8eba80;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v92) /* arguments inferred */;
    } else {
        v92[1] = *(uint64_t*)v89;
    }
    *(uint64_t*)v89 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v12 + 0x18)) /* arguments inferred */;
    uint64_t *v93 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v86, &g_94f665, 9) /* arguments inferred */;
    *v93 = (uint64_t)&g_8eba80;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v93) /* arguments inferred */;
    } else {
        v93[1] = *(uint64_t*)v89;
    }
    return main___gmServer__writeJSON(*(uint64_t*)v12, *(uint64_t*)v10, *(uint64_t*)v9, 0xc8, &g_8fd7e0, *(uint64_t*)v86) /* arguments inferred */;
}
