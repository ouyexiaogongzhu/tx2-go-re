struct s_880120_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint8_t pad_20[0x48];
    uint64_t field_68;
    uint64_t field_70;
    uint64_t field_78;
    uint64_t field_80;
    uint8_t field_88;
    uint8_t pad_89[7];
    uint64_t field_90;
    uint64_t field_98;
};
struct s_880120_2 {
    uint8_t pad_0[0x20];
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint8_t field_40;
};
struct s_880120_3 {
    uint32_t field_0;
    uint16_t field_4;
};
struct s_880120_4 {
    uint8_t pad_0[0x48];
    uint64_t field_48;
    uint64_t field_50;
};
struct s_880120_5 {
    uint32_t field_0;
    uint16_t field_4;
};
struct s_880120_6 {
    uint8_t pad_0[0x48];
    uint64_t field_48;
    uint64_t field_50;
};
// assumes: go_internal_amd64 at 57 calls with inferred arguments
uint64_t main_serveWS(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8) {
    extern uint32_t g_d840a0;
    uint64_t v10;
    uint64_t *v73;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    uint64_t v6 = rdi;
    uint64_t v7 = r8;
    uint64_t v8 = rsi;
    uint64_t v9 = rcx;
    while (true) {
        v10 = v1 - 0x68;
        if (v10 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v9;
        *(uint64_t*)(v1 + 0x20) = v6;
        *(uint64_t*)(v1 + 0x28) = v8;
        *(uint64_t*)(v1 + 0x30) = v7;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_8809a1 + 8);
        v5 = *(uint64_t*)(unknown_rsp_8809a1 + 0x10);
        v9 = *(uint64_t*)(unknown_rsp_8809a1 + 0x18);
        v6 = *(uint64_t*)(unknown_rsp_8809a1 + 0x20);
        v8 = *(uint64_t*)(unknown_rsp_8809a1 + 0x28);
        v7 = *(uint64_t*)(unknown_rsp_8809a1 + 0x30);
        v1 = unknown_rsp_8809a1;
        v2 = unknown_r14_8809a1;
        v3 = unknown_rbp_8809a1;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 8) = v4;
    *(uint64_t*)(v1 + 0x10) = v5;
    uint64_t v11 = v1 - 0x10;
    *(uint64_t*)v11 = 0;
    uint64_t v12 = v1 + 0x20;
    *(uint64_t*)v12 = v6;
    uint64_t v13 = v1 - 0xa0;
    *(uint64_t*)v13 = v7;
    uint64_t v14 = v1 + 0x28;
    *(uint64_t*)v14 = v8;
    uint64_t v15 = v1 - 0xb1;
    *(uint8_t*)v15 = 0;
    uint64_t v17;
    uint64_t v16 = main_upgradeWS(v4, v5, v9, v6, v8, v7, &rbx=v17) /* arguments inferred */;
    if (v17 != 0) return v16;
    uint64_t v18 = v1 - 0x98;
    *(uint64_t*)v18 = v16;
    uint64_t v20;
    uint64_t v21;
    uint64_t v19 = tx2_internal_miniclient_New(*(uint64_t*)v12, *(uint64_t*)v14, *(uint64_t*)v13, &rbx=v20, &rcx=v21) /* arguments inferred */;
    if (v20 != 0) {
        uint64_t v22 = runtime_stringtoslicebyte(0, &g_9130a7, 0x2d) /* arguments inferred */;
        main___wsConn__writeFrame(*(uint64_t*)v18, 1, v22) /* arguments inferred */;
        return main___wsConn__Close(*(uint64_t*)v18) /* arguments inferred */;
    }
    uint64_t v23 = v1 - 0x90;
    *(uint64_t*)v23 = v19;
    uint64_t v24 = runtime_newobject(&g_8cb3a0, /*?*/ v20, /*?*/ v21) /* arguments inferred */;
    uint64_t v25 = v1 - 0x80;
    *(uint64_t*)v25 = v24;
    if (g_d840a0 != 0) {
        uint64_t v26 = runtime_gcWriteBarrierCX(v24) /* arguments inferred */;
        runtime_gcWriteBarrierBX(v26, *(uint64_t*)v23) /* arguments inferred */;
    } else {
        *(uint64_t*)v24 = *(uint64_t*)v18;
        *(uint64_t*)(v24 + 8) = *(uint64_t*)v23;
    }
    uint64_t v27 = runtime_newobject(&g_8bdea0) /* arguments inferred */;
    *(uint64_t*)v27 = (uint64_t)main_serveWS_func1 /* 0x880d80 */;
    if (g_d840a0 != 0) {
        v27 = runtime_gcWriteBarrierCX(v27) /* arguments inferred */;
    } else {
        *(uint64_t*)(v27 + 8) = *(uint64_t*)v23;
    }
    runtime_newproc(v27) /* arguments inferred */;
    uint64_t *v28 = (uint64_t *)runtime_newobject(&g_8c8280) /* arguments inferred */;
    *v28 = (uint64_t)main_serveWS_func2 /* 0x880c40 */;
    if (g_d840a0 != 0) {
        uint64_t v29 = runtime_gcWriteBarrierCX(v28) /* arguments inferred */;
        v28 = (uint64_t *)runtime_gcWriteBarrierDX(v29) /* arguments inferred */;
    } else {
        v28[1] = *(uint64_t*)v23;
        v28[2] = *(uint64_t*)v25;
    }
    runtime_newproc(v28) /* arguments inferred */;
    uint64_t v30 = runtime_newobject(&g_8bdea0) /* arguments inferred */;
    *(uint64_t*)v30 = (uint64_t)main_serveWS_func3 /* 0x880aa0 */;
    if (g_d840a0 != 0) {
        v30 = runtime_gcWriteBarrierCX(v30) /* arguments inferred */;
    } else {
        *(uint64_t*)(v30 + 8) = *(uint64_t*)v23;
    }
    uint64_t v31 = runtime_newproc(v30) /* arguments inferred */;
    uint64_t v32 = v1 - 0x48;
    *(uint128_t*)v32 = unknown_xmm15_8802d1;
    uint64_t v33 = v1 - 0x38;
    *(uint64_t*)v33 = 0;
    *(uint64_t*)v32 = (uint64_t)main_serveWS_func4 /* 0x880a40 */;
    *(uint64_t*)(v1 - 0x40) = *(uint64_t*)v23;
    *(uint64_t*)v33 = *(uint64_t*)v18;
    *(uint64_t*)v11 = v32;
    *(uint8_t*)v15 = 1;
    uint64_t v34 = runtime_makemap_small(v31) /* arguments inferred */;
    uint64_t v35 = v1 - 0x58;
    *(uint64_t*)v35 = v34;
    uint64_t *v36 = (uint64_t *)runtime_mapassign_faststr(&g_8af4e0, v34, &g_8f3b68, 1) /* arguments inferred */;
    *v36 = (uint64_t)&g_8a0de0;
    if (g_d840a0 != 0) {
        runtime_gcWriteBarrierDX(v36) /* arguments inferred */;
    } else {
        v36[1] = (uint64_t)&g_a26d70;
    }
    uint64_t v37 = v1 - 0x30;
    *(uint128_t*)v37 = unknown_xmm15_88034c;
    uint64_t v38 = v1 - 0x20;
    *(uint128_t*)v38 = unknown_xmm15_88034c;
    uint64_t v39 = runtime_convTstring(*(uint64_t*)v12, *(uint64_t*)v14) /* arguments inferred */;
    *(uint64_t*)v37 = (uint64_t)&g_8a0de0;
    *(uint64_t*)(v1 - 0x28) = v39;
    uint64_t v40 = runtime_convT64(*(uint64_t*)v13) /* arguments inferred */;
    *(uint64_t*)v38 = (uint64_t)&g_8a0560;
    *(uint64_t*)(v1 - 0x18) = v40;
    uint64_t v41 = fmt_Sprintf(&g_8f47a6, 5, v37, 2, 2) /* arguments inferred */;
    uint64_t v42 = runtime_convTstring(v41) /* arguments inferred */;
    uint64_t v43 = v1 - 0x60;
    *(uint64_t*)v43 = v42;
    uint64_t *v44 = (uint64_t *)runtime_mapassign_faststr(&g_8af4e0, *(uint64_t*)v35, &g_8f5576, 6) /* arguments inferred */;
    *v44 = (uint64_t)&g_8a0de0;
    if (g_d840a0 != 0) {
        runtime_gcWriteBarrierDX(v44) /* arguments inferred */;
    } else {
        v44[1] = *(uint64_t*)v43;
    }
    main___wsClient__send(*(uint64_t*)v25, *(uint64_t*)v35) /* arguments inferred */;
    while (true) {
        uint64_t v46;
        uint64_t v47;
        uint64_t v45 = main___wsConn__ReadText(*(uint64_t*)v18, &rbx=v46, &rcx=v47) /* arguments inferred */;
        if (v47 != 0) break;
        uint64_t v48 = v1 - 0xb0;
        *(uint64_t*)v48 = v46;
        uint64_t v49 = v1 - 0x88;
        *(uint64_t*)v49 = v45;
        uint64_t v50 = runtime_newobject(&g_8e7660) /* arguments inferred */;
        uint64_t v51 = v1 - 0x50;
        *(uint64_t*)v51 = v50;
        uint64_t v52 = runtime_stringtoslicebyte(0, *(uint64_t*)v49, *(uint64_t*)v48) /* arguments inferred */;
        if (encoding_json_Unmarshal(v52) /* arguments inferred */ == 0) {
            struct s_880120_1 *v53 = (struct s_880120_1 *)*(uint64_t*)v51;
            uint32_t *v54 = v53->field_0;
            uint64_t v55 = v53->field_8;
            if ((int64_t)v55 > 4) {
                if (v55 != 5) {
                    if (v55 == 6) {
                        uint64_t v56 = v1 - 0x70;
                        *(uint64_t*)v56 = (uint64_t)v54;
                        uint64_t v58;
                        uint64_t v59;
                        int64_t v57 = runtime_cmpstring(v54, v55, &g_8f525e, 6, v53, &rdi=v58, &rsi=v59) /* arguments inferred */;
                        if (v57 > 0) {
                            struct s_880120_5 *v60 = (struct s_880120_5 *)*(uint64_t*)v56;
                            if (v60->field_0 != 0x696c6572 || v60->field_4 != 0x6576) {
                                if (v60->field_0 == 0x656c6573 && v60->field_4 == 0x7463) {
                                    struct s_880120_6 *v61 = (struct s_880120_6 *)*(uint64_t*)v51;
                                    tx2_internal_miniclient___Session__SendSelect(*(uint64_t*)(*(uint64_t*)v25 + 8), v61->field_48, v61->field_50) /* arguments inferred */;
                                }
                            } else {
                                tx2_internal_miniclient___Session__SendRelive(*(uint64_t*)(*(uint64_t*)v25 + 8)) /* arguments inferred */;
                            }
                        } else {
                            struct s_880120_3 *v62 = (struct s_880120_3 *)*(uint64_t*)v56;
                            if (v62->field_0 != 0x61747461 || v62->field_4 != 0x6b63) {
                                if (v62->field_0 == 0x61657263 && v62->field_4 == 0x6574) {
                                    struct s_880120_4 *v63 = (struct s_880120_4 *)*(uint64_t*)v51;
                                    uint64_t v64 = strings_TrimSpace(v63->field_48, v63->field_50, v63) /* arguments inferred */;
                                    tx2_internal_miniclient___Session__SendCreate(*(uint64_t*)(*(uint64_t*)v25 + 8), v64) /* arguments inferred */;
                                }
                            } else {
                                uint64_t *v65 = *(uint64_t **)v25;
                                tx2_internal_miniclient___Session__SendAttack(v65[1], *(uint32_t*)(*(uint64_t*)v51 + 0x8c), v65, /*?*/ v58, /*?*/ v59) /* arguments inferred */;
                            }
                        }
                    }
                } else if (*v54 == 0x69676f6c) {
                    if (*(uint8_t*)(v54 + 1 /* 4 bytes */) == 0x6e) {
                        uint64_t v67;
                        uint64_t v66 = strings_TrimSpace(v53->field_10, v53->field_18, &rbx=v67) /* arguments inferred */;
                        if (v67 != 0) {
                            tx2_internal_miniclient___Session__StartLogin(*(uint64_t*)(*(uint64_t*)v25 + 8), v66) /* arguments inferred */;
                            struct s_880120_2 *v68 = (struct s_880120_2 *)*(uint64_t*)v51;
                            uint64_t v69 = v1 - 0x70;
                            *(uint64_t*)v69 = v68->field_20;
                            *(uint64_t*)v13 = v68->field_28;
                            uint64_t v70 = v1 - 0x78;
                            *(uint64_t*)v70 = v68->field_30;
                            uint64_t v71 = v1 - 0xa8;
                            *(uint64_t*)v71 = v68->field_38;
                            uint64_t v72 = v1 - 0xb2;
                            *(uint8_t*)v72 = v68->field_40;
                            v73 = (uint64_t *)runtime_newobject(&g_8d8500) /* arguments inferred */;
                            *v73 = (uint64_t)main_serveWS_func5 /* 0x8809e0 */;
                            if (g_d840a0 != 0) {
                                v73 = (uint64_t *)runtime_gcWriteBarrierCX(v73) /* arguments inferred */;
                            } else {
                                v73[1] = *(uint64_t*)v25;
                            }
                            v73[3] = *(uint64_t*)v13;
                            if (g_d840a0 != 0) {
                                v73 = (uint64_t *)runtime_gcWriteBarrierBX(v73, *(uint64_t*)v69) /* arguments inferred */;
                            } else {
                                v73[2] = *(uint64_t*)v69;
                            }
                            v73[5] = *(uint64_t*)v71;
                            if (g_d840a0 != 0) {
                                v73 = (uint64_t *)runtime_gcWriteBarrierBX(v73, *(uint64_t*)v70) /* arguments inferred */;
                            } else {
                                v73[4] = *(uint64_t*)v70;
                            }
                            *(uint8_t*)(v73 + 6 /* 0x30 bytes */) = *(uint8_t*)v72;
                            runtime_newproc(v73) /* arguments inferred */;
                        } else {
                            uint64_t v74 = runtime_makemap_small(v66) /* arguments inferred */;
                            *(uint64_t*)v10 = v74;
                            uint64_t *v75 = (uint64_t *)runtime_mapassign_faststr(&g_8af4e0, v74, &g_8f3b68, 1) /* arguments inferred */;
                            *v75 = (uint64_t)&g_8a0de0;
                            if (g_d840a0 != 0) {
                                runtime_gcWriteBarrierDX(v75) /* arguments inferred */;
                            } else {
                                v75[1] = (uint64_t)&g_a26d80;
                            }
                            uint64_t *v76 = (uint64_t *)runtime_mapassign_faststr(&g_8af4e0, *(uint64_t*)v10, &g_8f4049, 3) /* arguments inferred */;
                            *v76 = (uint64_t)&g_8a0de0;
                            if (g_d840a0 != 0) {
                                runtime_gcWriteBarrierCX(v76) /* arguments inferred */;
                            } else {
                                v76[1] = (uint64_t)&g_a26d90;
                            }
                            main___wsClient__send(*(uint64_t*)v25, *(uint64_t*)v10) /* arguments inferred */;
                        }
                    }
                }
            } else if (v55 != 3) {
                if (v55 == 4) {
                    if (*v54 != 0x74616863) {
                        if (*v54 == 0x6c6c6568) {
                            uint64_t *v77 = *(uint64_t **)v25;
                            tx2_internal_miniclient___Session__SendGoToHell(v77[1], v55, v77) /* arguments inferred */;
                        } else if (*v54 == 0x65766f6d) {
                            uint64_t *v78 = *(uint64_t **)v25;
                            tx2_internal_miniclient___Session__SendMove(v78[1], v53->field_88, v78) /* arguments inferred */;
                        }
                    } else if (v53->field_98 != 0) {
                        tx2_internal_miniclient___Session__SendChat(*(uint64_t*)(*(uint64_t*)v25 + 8), v53->field_90, v53->field_98) /* arguments inferred */;
                    }
                }
            } else if (*(uint16_t*)v54 == 0x7962) {
                if (*(uint8_t*)((uint64_t)v54 + 2) == 0x65) {
                    *(uint8_t*)v15 = 0;
                    uint64_t v79 = *(uint64_t*)(*(uint64_t*)v11);
                    return ((uint64_t (*)())v79)(v79, v55) /* arguments inferred */;
                }
            }
        }
    }
    *(uint8_t*)v15 = 0;
    uint64_t v80 = *(uint64_t*)(*(uint64_t*)v11);
    return ((uint64_t (*)())v80)(v80) /* arguments inferred */;
}
