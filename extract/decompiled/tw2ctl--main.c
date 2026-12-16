// assumes: go_internal_amd64 at 43 calls with inferred arguments
uint64_t main_main() {
    extern uint64_t g_666238, g_666230, g_666240, g_664f30, g_664f20;
    uint8_t v36, v40, v107, v108;
    uint64_t v4, v21, v22, v23, v24, v25, v26, v27, v29, v30, v34, v35, v74, v86, v89, v90, v91, v92, v93, v94, v95, v96, v97, v98;
    flags_t v37;
    uint32_t *v88;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    while (true) {
        v4 = v1 - 0x110;
        if (v4 > *(uint64_t*)(v2 + 0x10)) break;
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_527505;
        v2 = unknown_r14_527505;
        v3 = unknown_rbp_527505;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = v1 - 0x10;
    *(uint64_t*)v5 = 0;
    uint64_t v6 = v1 - 0x151;
    *(uint8_t*)v6 = 0;
    uint64_t v7 = tx2_internal_console_Enable(/* unknown arguments */);
    *(uint64_t*)v5 = v7;
    *(uint8_t*)v6 = 1;
    tx2_internal_console_StartDisclaimer(v7) /* arguments inferred */;
    uint64_t v8 = g_666238;
    if (v8 < 1) {
        runtime_panicSliceB(1) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v9 = ((uint32_t)(uint64_t)((int64_t)(0 - (g_666240 - 1)) >> 63) & 0x10) + g_666230;
    uint64_t v10 = v1 - 0xc0;
    *(uint64_t*)v10 = v9;
    uint64_t v11 = v8 - 1;
    uint64_t v12 = v1 - 0x118;
    *(uint64_t*)v12 = v11;
    uint64_t v13 = 0;
    uint64_t v14 = 0;
    uint64_t v15 = 0;
    uint64_t v16 = 0;
    uint64_t v17 = 0;
    uint64_t v18 = 0;
    uint64_t v19 = 0;
    uint64_t v20 = 0;
    while (true) {
        v21 = v1 - 0x150;
        *(uint64_t*)v21 = v15;
        v22 = v1 - 0x138;
        *(uint64_t*)v22 = v18;
        v23 = v1 - 0xe8;
        *(uint64_t*)v23 = v19;
        v24 = v1 - 0x100;
        *(uint64_t*)v24 = v14;
        v25 = v1 - 0x120;
        *(uint64_t*)v25 = v16;
        v26 = v1 - 0xd0;
        *(uint64_t*)v26 = v17;
        v27 = v1 - 0x152;
        *(uint8_t*)v27 = v20;
        if ((int64_t)v13 >= (int64_t)v11) break;
        if (v13 >= v11) {
            runtime_panicIndex(v13, v14, v11, v16, v15, v17, v18, v19, v20) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v28 = (v13 << 4) + v9;
        v29 = *(uint64_t*)v28;
        v30 = *(uint64_t*)(v28 + 8);
        if (v30 == 2 && *(uint16_t*)v29 == 0x682d) {
        L_526e79:
            uint64_t v31 = v1 - 0x80;
            *(uint128_t*)v31 = unknown_xmm15_526a72;
            *(uint64_t*)v31 = (uint64_t)&g_537260;
            *(uint64_t*)(v1 - 0x78) = (uint64_t)&g_596c18;
            uint64_t v32 = fmt_Fprint(&g_597538, g_664f30, v31, 1, 1, v17, v18, v19, v20) /* arguments inferred */;
            *(uint8_t*)v6 = 0;
            return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v5))(v32) /* arguments inferred */;
        }
        bool v33 = v30 != 6;
        if (!v33 && *(uint32_t*)v29 == 0x65682d2d && *(uint16_t*)(v29 + 4) == 0x706c) goto L_526e79;
        if (v30 == 4 && *(uint32_t*)v29 == 0x706c6568) goto L_526e79;
        if (v33) {
        L_526bae:
            v34 = v1 - 0x108;
            *(uint64_t*)v34 = v13;
            *(uint64_t*)v4 = v30;
            v35 = v1 - 0xb8;
            *(uint64_t*)v35 = v29;
            if ((int64_t)v30 >= 7) {
                v36 = runtime_memequal(v29, &g_55e7d2, 7, v16, v15, v17, v18, v19, v20) /* arguments inferred */;
                v11 = *(uint64_t*)v12;
                v9 = *(uint64_t*)v10;
                v14 = *(uint64_t*)v24;
                v15 = *(uint64_t*)v21;
                v16 = *(uint64_t*)v25;
                v17 = *(uint64_t*)v26;
                v18 = *(uint64_t*)v22;
                v19 = *(uint64_t*)v23;
                v20 = *(uint8_t*)v27;
                v13 = *(uint64_t*)v34;
                v29 = *(uint64_t*)v35;
                v30 = *(uint64_t*)v4;
            } else {
                v36 = 0;
            }
            if (v36 == 0) {
                if (v30 != 6) {
                    v37 = __flags_x86_subtract_subtract64(v30, 7);
                    goto L_526d2c;
                }
                if (*(uint32_t*)v29 != 0x6e6f2d2d) {
                    v37 = __flags_x86_subtract_subtract64(v30, 7);
                    goto L_526d2c;
                }
                if (*(uint16_t*)(v29 + 4) != 0x796c) {
                    v37 = __flags_x86_subtract_subtract64(v30, 7);
                    goto L_526d2c;
                }
                uint64_t v38 = v13 + 1;
                if ((int64_t)v38 < (int64_t)v11) {
                    if (v38 >= v11) {
                        runtime_panicIndex(v38, v14, v11, v16, v15, v17, v18, v19, v20) /* arguments inferred */;
                        __no_fallthrough(); /* inferred after call */
                    }
                    uint64_t v39 = v9 + (v38 << 4);
                    v19 = *(uint64_t*)v39;
                    v18 = *(uint64_t*)(v39 + 8);
                    v13 = v38;
                }
            } else {
                if ((int64_t)v30 >= 7) {
                    v40 = runtime_memequal(v29, &g_55e7d2, 7, v16, v15, v17, v18, v19, v20) /* arguments inferred */;
                    v11 = *(uint64_t*)v12;
                    v9 = *(uint64_t*)v10;
                    v14 = *(uint64_t*)v24;
                    v15 = *(uint64_t*)v21;
                    v18 = *(uint64_t*)v22;
                    v19 = *(uint64_t*)v23;
                    v20 = *(uint8_t*)v27;
                    v13 = *(uint64_t*)v34;
                    v29 = *(uint64_t*)v35;
                    v30 = *(uint64_t*)v4;
                } else {
                    v40 = 0;
                }
                if (v40 != 0) {
                    if (v30 < 7) {
                        runtime_panicSliceB(7, v14, v30) /* arguments inferred */;
                        __no_fallthrough(); /* inferred after call */
                    }
                    v30 = v30 - 7;
                    v29 = v29 + ((uint32_t)(uint64_t)((int64_t)(0 - v30) >> 63) & 7);
                }
                v16 = v30;
                v17 = v29;
            }
        } else if (*(uint32_t*)v29 != 0x6f632d2d) {
            goto L_526bae;
        } else if (*(uint16_t*)(v29 + 4) != 0x666e) {
            goto L_526bae;
        } else {
            uint64_t v41 = v13 + 1;
            if ((int64_t)v41 < (int64_t)v11) {
                if (v41 >= v11) {
                    runtime_panicIndex(v41, v14, v11, v16, v15, v17, v18, v19, v20) /* arguments inferred */;
                    __no_fallthrough(); /* inferred after call */
                }
                uint64_t v42 = v9 + (v41 << 4);
                v17 = *(uint64_t*)v42;
                v16 = *(uint64_t*)(v42 + 8);
                v13 = v41;
            }
        }
    L_526acc:
        v13 = v13 + 1;
    }
    if (v15 == 0) {
        uint64_t v43 = v1 - 0x90;
        *(uint128_t*)v43 = unknown_xmm15_526a72;
        *(uint64_t*)v43 = (uint64_t)&g_537260;
        *(uint64_t*)(v1 - 0x88) = (uint64_t)&g_596c18;
        uint64_t v45;
        uint64_t v44;
        uint64_t v47;
        uint64_t v46;
        uint64_t v48;
        uint64_t v49;
        uint64_t v50;
        uint64_t v51;
        fmt_Fprint(&g_597538, g_664f30, v43, 1, 1, (uint64_t)&g_596c18, v18, v19, v20, &rbx=v45, &rcx=v44, &rdi=v47, &rsi=v46, &r8=v48, &r9=v49, &r10=v50, &r11=v51) /* arguments inferred */;
        tx2_internal_console_Exit(2, /*?*/ v45, /*?*/ v44, /*?*/ v47, /*?*/ v46, /*?*/ v48, /*?*/ v49, /*?*/ v50, /*?*/ v51) /* arguments inferred */;
        v16 = *(uint64_t*)v25;
        v17 = *(uint64_t*)v26;
    }
    uint64_t v53;
    uint64_t v52 = main_resolveRoot(v17, v16, &rbx=v53) /* arguments inferred */;
    uint64_t v54 = v1 - 0xf8;
    *(uint64_t*)v54 = v52;
    uint64_t v55 = v1 - 0x148;
    *(uint64_t*)v55 = v53;
    uint64_t v56 = v1 - 0x40;
    *(uint128_t*)v56 = unknown_xmm15_526f58;
    uint64_t v57 = v1 - 0x30;
    *(uint128_t*)v57 = unknown_xmm15_526f58;
    uint64_t v58 = v1 - 0x20;
    *(uint128_t*)v58 = unknown_xmm15_526f58;
    *(uint64_t*)v56 = v52;
    uint64_t v59 = v1 - 0x38;
    *(uint64_t*)v59 = v53;
    *(uint64_t*)v57 = (uint64_t)&g_55de64;
    uint64_t v60 = v1 - 0x28;
    *(uint64_t*)v60 = 4;
    *(uint64_t*)v58 = (uint64_t)&g_55f1a2;
    uint64_t v61 = v1 - 0x18;
    *(uint64_t*)v61 = 9;
    uint64_t v64;
    uint64_t v63;
    uint64_t v62 = path_filepath_Join(v56, 3, 3, &rbx=v64, &rcx=v63) /* arguments inferred */;
    uint64_t v65 = v1 - 0xf0;
    *(uint64_t*)v65 = v62;
    uint64_t v66 = v1 - 0x140;
    *(uint64_t*)v66 = v64;
    uint64_t v68;
    uint64_t v67 = os_Stat(v62, /*?*/ v64, /*?*/ v63, &rcx=v68) /* arguments inferred */;
    if (v68 == 0) {
        v67 = ((uint64_t (*)())*(uint64_t*)(v67 + 0x18))(/* unknown arguments */);
        if ((uint8_t)v67 == 0) v67 = os_Setenv(&g_55efe9, 9, *(uint64_t*)v65, *(uint64_t*)v66) /* arguments inferred */;
    }
    uint64_t v70;
    uint64_t v69;
    tx2_internal_config_LoadPorts(v67, &rbx=v70, &rcx=v69) /* arguments inferred */;
    bool v71 = v70 == 0;
    if (!v71) {
        uint64_t v72 = v1 - 0x70;
        *(uint128_t*)v72 = unknown_xmm15_527027;
        if (!v71) v70 = *(uint64_t*)(v70 + 8);
        *(uint64_t*)v72 = v70;
        *(uint64_t*)(v1 - 0x68) = v69;
        main_fatal(&g_566ef3, 0x1a, v72, 1, 1) /* arguments inferred */;
    }
    uint64_t v73 = *(uint64_t*)v25;
    if (v73 == 0) {
        *(uint128_t*)v56 = unknown_xmm15_527027;
        *(uint128_t*)v57 = unknown_xmm15_527027;
        *(uint128_t*)v58 = unknown_xmm15_527027;
        *(uint64_t*)v56 = *(uint64_t*)v54;
        *(uint64_t*)v59 = *(uint64_t*)v55;
        *(uint64_t*)v57 = (uint64_t)&g_55de50;
        *(uint64_t*)v60 = 4;
        *(uint64_t*)v58 = (uint64_t)&g_55fa6d;
        *(uint64_t*)v61 = 0xb;
        v74 = path_filepath_Join(v56, 3, 3, (uint64_t)&g_55fa6d, *(uint64_t*)v55, &rbx=v73) /* arguments inferred */;
    } else {
        v74 = *(uint64_t*)v26;
    }
    uint64_t v75 = v1 - 0x128;
    *(uint64_t*)v75 = v73;
    uint64_t v76 = v1 - 0xd8;
    *(uint64_t*)v76 = v74;
    uint64_t v79;
    uint64_t v78;
    uint64_t v77 = main_LoadConf(*(uint64_t*)v54, *(uint64_t*)v55, v74, &rbx=v79, &rcx=v78) /* arguments inferred */;
    uint64_t v80 = v1 - 0xc8;
    *(uint64_t*)v80 = v77;
    if (v79 != 0) {
        uint64_t v81 = v1 - 0xe0;
        *(uint64_t*)v81 = v78;
        uint64_t v82 = v1 - 0x130;
        *(uint64_t*)v82 = v79;
        uint64_t v83 = v1 - 0x60;
        *(uint128_t*)v83 = unknown_xmm15_52712e;
        uint64_t v84 = v1 - 0x50;
        *(uint128_t*)v84 = unknown_xmm15_52712e;
        uint64_t v85 = runtime_convTstring(*(uint64_t*)v76, *(uint64_t*)v75) /* arguments inferred */;
        *(uint64_t*)v83 = (uint64_t)&g_537260;
        *(uint64_t*)(v1 - 0x58) = v85;
        v86 = *(uint64_t*)v82;
        if (v86 != 0) v86 = *(uint64_t*)(v86 + 8);
        *(uint64_t*)v84 = v86;
        *(uint64_t*)(v1 - 0x48) = *(uint64_t*)v81;
        main_fatal(&g_565d9f, 0x17, v83, 2, 2) /* arguments inferred */;
        v77 = *(uint64_t*)v80;
    }
    uint64_t v87 = *(uint64_t*)v21;
    if ((int64_t)v87 > 5) {
        if (v87 == 6) {
            v88 = *(uint32_t **)v24;
            if (*v88 != 0x74617473 || *(uint16_t*)(v88 + 1 /* 4 bytes */) != 0x7375) {
                v89 = v1 - 0x60;
                *(uint128_t*)v89 = unknown_xmm15_52712e;
                v90 = v1 - 0x50;
                *(uint128_t*)v90 = unknown_xmm15_52712e;
                v91 = runtime_convTstring(v88, v87) /* arguments inferred */;
                *(uint64_t*)v89 = (uint64_t)&g_537260;
                *(uint64_t*)(v1 - 0x58) = v91;
                *(uint64_t*)v90 = (uint64_t)&g_537260;
                *(uint64_t*)(v1 - 0x48) = (uint64_t)&g_596c18;
                fmt_Fprintf(&g_597538, g_664f20, &g_565d5a, 0x17, v89, 2, 2, &rbx=v93, &rcx=v92, &rdi=v95, &rsi=v94, &r8=v96, &r9=v97) /* arguments inferred */;
                tx2_internal_console_Exit(2, /*?*/ v93, /*?*/ v92, /*?*/ v95, /*?*/ v94, /*?*/ v96, /*?*/ v97) /* arguments inferred */;
            } else {
                main_cmdStatus(v77, v87, v88) /* arguments inferred */;
            }
            *(uint8_t*)v6 = 0;
            v98 = *(uint64_t*)(*(uint64_t*)v5);
            return ((uint64_t (*)())v98)(v98) /* arguments inferred */;
        }
        if (v87 != 7) {
            v88 = *(uint32_t **)v24;
        L_527413:
            v89 = v1 - 0x60;
            *(uint128_t*)v89 = unknown_xmm15_52712e;
            v90 = v1 - 0x50;
            *(uint128_t*)v90 = unknown_xmm15_52712e;
            v91 = runtime_convTstring(v88, v87) /* arguments inferred */;
            *(uint64_t*)v89 = (uint64_t)&g_537260;
            *(uint64_t*)(v1 - 0x58) = v91;
            *(uint64_t*)v90 = (uint64_t)&g_537260;
            *(uint64_t*)(v1 - 0x48) = (uint64_t)&g_596c18;
            fmt_Fprintf(&g_597538, g_664f20, &g_565d5a, 0x17, v89, 2, 2, &rbx=v93, &rcx=v92, &rdi=v95, &rsi=v94, &r8=v96, &r9=v97) /* arguments inferred */;
            tx2_internal_console_Exit(2, /*?*/ v93, /*?*/ v92, /*?*/ v95, /*?*/ v94, /*?*/ v96, /*?*/ v97) /* arguments inferred */;
        } else {
            v88 = *(uint32_t **)v24;
            if (*v88 != 0x74736572 || *(uint16_t*)(v88 + 1 /* 4 bytes */) != 0x7261 || *(uint8_t*)((uint64_t)v88 + 6) != 0x74) {
                v89 = v1 - 0x60;
                *(uint128_t*)v89 = unknown_xmm15_52712e;
                v90 = v1 - 0x50;
                *(uint128_t*)v90 = unknown_xmm15_52712e;
                v91 = runtime_convTstring(v88, v87) /* arguments inferred */;
                *(uint64_t*)v89 = (uint64_t)&g_537260;
                *(uint64_t*)(v1 - 0x58) = v91;
                *(uint64_t*)v90 = (uint64_t)&g_537260;
                *(uint64_t*)(v1 - 0x48) = (uint64_t)&g_596c18;
                fmt_Fprintf(&g_597538, g_664f20, &g_565d5a, 0x17, v89, 2, 2, &rbx=v93, &rcx=v92, &rdi=v95, &rsi=v94, &r8=v96, &r9=v97) /* arguments inferred */;
                tx2_internal_console_Exit(2, /*?*/ v93, /*?*/ v92, /*?*/ v95, /*?*/ v94, /*?*/ v96, /*?*/ v97) /* arguments inferred */;
            } else {
                main_cmdStop(v77, *(uint64_t*)v23, *(uint64_t*)v22) /* arguments inferred */;
                time_Sleep(0x1dcd6500) /* arguments inferred */;
                main_cmdStart(*(uint64_t*)v80, *(uint64_t*)v23, *(uint64_t*)v22) /* arguments inferred */;
            }
        }
        *(uint8_t*)v6 = 0;
        v98 = *(uint64_t*)(*(uint64_t*)v5);
        return ((uint64_t (*)())v98)(v98) /* arguments inferred */;
    }
    if (v87 != 4) {
        if (v87 != 5) {
            v88 = *(uint32_t **)v24;
            goto L_527413;
        }
        v88 = *(uint32_t **)v24;
        if (*v88 != 0x72617473 || *(uint8_t*)(v88 + 1 /* 4 bytes */) != 0x74) {
            v89 = v1 - 0x60;
            *(uint128_t*)v89 = unknown_xmm15_52712e;
            v90 = v1 - 0x50;
            *(uint128_t*)v90 = unknown_xmm15_52712e;
            v91 = runtime_convTstring(v88, v87) /* arguments inferred */;
            *(uint64_t*)v89 = (uint64_t)&g_537260;
            *(uint64_t*)(v1 - 0x58) = v91;
            *(uint64_t*)v90 = (uint64_t)&g_537260;
            *(uint64_t*)(v1 - 0x48) = (uint64_t)&g_596c18;
            fmt_Fprintf(&g_597538, g_664f20, &g_565d5a, 0x17, v89, 2, 2, &rbx=v93, &rcx=v92, &rdi=v95, &rsi=v94, &r8=v96, &r9=v97) /* arguments inferred */;
            tx2_internal_console_Exit(2, /*?*/ v93, /*?*/ v92, /*?*/ v95, /*?*/ v94, /*?*/ v96, /*?*/ v97) /* arguments inferred */;
        } else {
            uint64_t v99 = v1 - 0xa0;
            *(uint128_t*)v99 = unknown_xmm15_52712e;
            *(uint64_t*)v99 = (uint64_t)&g_537260;
            *(uint64_t*)(v1 - 0x98) = (uint64_t)&g_596bc8;
            uint64_t v101;
            uint64_t v100;
            fmt_Fprintln(&g_597538, g_664f30, v99, 1, 1, &rdi=v101, &rsi=v100) /* arguments inferred */;
            main_cmdStart(*(uint64_t*)v80, *(uint64_t*)v23, *(uint64_t*)v22, /*?*/ v101, /*?*/ v100) /* arguments inferred */;
        }
        *(uint8_t*)v6 = 0;
        v98 = *(uint64_t*)(*(uint64_t*)v5);
        return ((uint64_t (*)())v98)(v98) /* arguments inferred */;
    }
    v88 = *(uint32_t **)v24;
    if (*v88 != 0x7473696c) {
        if (*v88 != 0x706f7473) goto L_527413;
        uint64_t v102 = v1 - 0xb0;
        *(uint128_t*)v102 = unknown_xmm15_52712e;
        *(uint64_t*)v102 = (uint64_t)&g_537260;
        *(uint64_t*)(v1 - 0xa8) = (uint64_t)&g_596bd8;
        uint64_t v104;
        uint64_t v103;
        fmt_Fprintln(&g_597538, g_664f30, v102, 1, 1, &rdi=v104, &rsi=v103) /* arguments inferred */;
        main_cmdStop(*(uint64_t*)v80, *(uint64_t*)v23, *(uint64_t*)v22, /*?*/ v104, /*?*/ v103) /* arguments inferred */;
        *(uint8_t*)v6 = 0;
        v98 = *(uint64_t*)(*(uint64_t*)v5);
        return ((uint64_t (*)())v98)(v98) /* arguments inferred */;
    }
    uint8_t v105 = *(uint8_t*)v27;
    if (v105 != 0) {
        uint64_t v106 = main_cmdListJSON(v77, v87, v105) /* arguments inferred */;
        *(uint8_t*)v6 = 0;
        return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v5))(v106) /* arguments inferred */;
    }
    main_cmdList(v77, v87, v105) /* arguments inferred */;
    *(uint8_t*)v6 = 0;
    v98 = *(uint64_t*)(*(uint64_t*)v5);
    return ((uint64_t (*)())v98)(v98) /* arguments inferred */;
L_526d2c:
    if (__x86_cond_ge(v37)) {
        v107 = runtime_memequal(v29, &g_55e7d9, 7, v16, v15, v17, v18, v19, v20) /* arguments inferred */;
        v11 = *(uint64_t*)v12;
        v9 = *(uint64_t*)v10;
        v14 = *(uint64_t*)v24;
        v15 = *(uint64_t*)v21;
        v16 = *(uint64_t*)v25;
        v17 = *(uint64_t*)v26;
        v18 = *(uint64_t*)v22;
        v19 = *(uint64_t*)v23;
        v20 = *(uint8_t*)v27;
        v13 = *(uint64_t*)v34;
        v29 = *(uint64_t*)v35;
        v30 = *(uint64_t*)v4;
    } else {
        v107 = 0;
    }
    if (v107 == 0) {
        if (v30 != 6 || *(uint32_t*)v29 != 0x736a2d2d || *(uint16_t*)(v29 + 4) != 0x6e6f) {
            if (v15 == 0) {
                v14 = v29;
                v15 = v30;
            }
        } else {
            v20 = 1;
        }
    } else {
        if ((int64_t)v30 >= 7) {
            v108 = runtime_memequal(v29, &g_55e7d9, 7, v16, v15, v17, v18, v19, v20) /* arguments inferred */;
            v11 = *(uint64_t*)v12;
            v9 = *(uint64_t*)v10;
            v14 = *(uint64_t*)v24;
            v15 = *(uint64_t*)v21;
            v16 = *(uint64_t*)v25;
            v17 = *(uint64_t*)v26;
            v20 = *(uint8_t*)v27;
            v13 = *(uint64_t*)v34;
            v29 = *(uint64_t*)v35;
            v30 = *(uint64_t*)v4;
        } else {
            v108 = 0;
        }
        if (v108 != 0) {
            if (v30 < 7) {
                runtime_panicSliceB(7, v14, v30, v16, v15, v17) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            v30 = v30 - 7;
            v29 = v29 + ((uint32_t)(uint64_t)((int64_t)(0 - v30) >> 63) & 7);
        }
        v18 = v30;
        v19 = v29;
    }
    goto L_526acc;
}
