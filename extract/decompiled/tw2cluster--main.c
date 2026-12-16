// assumes: go_internal_amd64 at 42 calls with inferred arguments
uint64_t main_main() {
    extern uint32_t g_6c06f0;
    extern uint64_t g_66c068, g_66c060, g_66c070, g_66b1a0, g_66b190;
    uint8_t v32, v34;
    uint64_t v4, v19, v20, v21, v22, v24, v25, v33, v59, v61, v62, v64, v69, v77, v95, v105, v106, v107, v108, v109, v110, v111, v112, v113, v114;
    flags_t v70, v96;
    uint32_t *v104;
    uint64_t *v75;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    while (true) {
        v4 = v1 - 0xd8;
        if (v4 > *(uint64_t*)(v2 + 0x10)) break;
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_522e20;
        v2 = unknown_r14_522e20;
        v3 = unknown_rbp_522e20;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = v1 - 0x10;
    *(uint64_t*)v5 = 0;
    uint64_t v6 = v1 - 0x119;
    *(uint8_t*)v6 = 0;
    uint64_t v7 = tx2_internal_console_Enable(/* unknown arguments */);
    *(uint64_t*)v5 = v7;
    *(uint8_t*)v6 = 1;
    tx2_internal_console_StartDisclaimer(v7) /* arguments inferred */;
    uint64_t v8 = g_66c068;
    if (v8 < 1) {
        runtime_panicSliceB(1) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v9 = ((uint32_t)(uint64_t)((int64_t)(0 - (g_66c070 - 1)) >> 63) & 0x10) + g_66c060;
    uint64_t v10 = v1 - 0xb8;
    *(uint64_t*)v10 = v9;
    uint64_t v11 = v8 - 1;
    uint64_t v12 = v1 - 0xf8;
    *(uint64_t*)v12 = v11;
    uint64_t v13 = 0;
    uint64_t v14 = 0;
    uint64_t v15 = 0;
    uint64_t v16 = 0;
    uint64_t v17 = 0;
    uint64_t v18 = 0;
    while (true) {
        v19 = v1 - 0xc0;
        *(uint64_t*)v19 = v18;
        v20 = v1 - 0x100;
        *(uint64_t*)v20 = v17;
        v21 = v1 - 0x110;
        *(uint64_t*)v21 = v15;
        *(uint64_t*)v4 = v14;
        v22 = v1 - 0x11a;
        *(uint8_t*)v22 = v16;
        if ((int64_t)v13 >= (int64_t)v11) break;
        if (v13 >= v11) {
            runtime_panicIndex(v13, v14, v11, v16, v15, v17, v18) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v23 = (v13 << 4) + v9;
        v24 = *(uint64_t*)v23;
        v25 = *(uint64_t*)(v23 + 8);
        if (v25 == 2 && *(uint16_t*)v24 == 0x682d) {
        L_522786:
            uint64_t v26 = v1 - 0x90;
            *(uint128_t*)v26 = unknown_xmm15_522532;
            *(uint64_t*)v26 = (uint64_t)&g_53b540;
            *(uint64_t*)(v1 - 0x88) = (uint64_t)&g_59c9b8;
            uint64_t v27 = fmt_Fprint(&g_59d468, g_66b1a0, v26, 1, 1, v17, v18, v13, v24) /* arguments inferred */;
            *(uint8_t*)v6 = 0;
            return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v5))(v27) /* arguments inferred */;
        }
        bool v28 = v25 != 6;
        if (!v28 && *(uint32_t*)v24 == 0x65682d2d && *(uint16_t*)(v24 + 4) == 0x706c) goto L_522786;
        if (v25 == 4 && *(uint32_t*)v24 == 0x706c6568) goto L_522786;
        if (v28) {
        L_52265b:
            uint64_t v29 = v1 - 0xe8;
            *(uint64_t*)v29 = v13;
            uint64_t v30 = v1 - 0xf0;
            *(uint64_t*)v30 = v25;
            uint64_t v31 = v1 - 0xa8;
            *(uint64_t*)v31 = v24;
            if ((int64_t)v25 >= 7) {
                v32 = runtime_memequal(v24, &g_5638f4, 7, v16, v15, v17, v18, v13, v24) /* arguments inferred */;
                v11 = *(uint64_t*)v12;
                v9 = *(uint64_t*)v10;
                v14 = *(uint64_t*)v4;
                v15 = *(uint64_t*)v21;
                v16 = *(uint8_t*)v22;
                v17 = *(uint64_t*)v20;
                v18 = *(uint64_t*)v19;
                v13 = *(uint64_t*)v29;
                v24 = *(uint64_t*)v31;
                v25 = *(uint64_t*)v30;
            } else {
                v32 = 0;
            }
            if (v32 == 0) {
                if (v25 != 6 || *(uint32_t*)v24 != 0x736a2d2d || *(uint16_t*)(v24 + 4) != 0x6e6f) {
                    if (v15 == 0) {
                        v14 = v24;
                        v15 = v25;
                    }
                } else {
                    v16 = 1;
                }
                v33 = v13;
            } else {
                if ((int64_t)v25 >= 7) {
                    v34 = runtime_memequal(v24, &g_5638f4, 7, v16, v15, v17, v18, v13, v24) /* arguments inferred */;
                    v11 = *(uint64_t*)v12;
                    v9 = *(uint64_t*)v10;
                    v14 = *(uint64_t*)v4;
                    v15 = *(uint64_t*)v21;
                    v16 = *(uint8_t*)v22;
                    v13 = *(uint64_t*)v29;
                    v24 = *(uint64_t*)v31;
                    v25 = *(uint64_t*)v30;
                } else {
                    v34 = 0;
                }
                if (v34 != 0) {
                    if (v25 < 7) {
                        runtime_panicSliceB(7, v14, v25, v16, v15) /* arguments inferred */;
                        __no_fallthrough(); /* inferred after call */
                    }
                    v25 = v25 - 7;
                    v24 = v24 + ((uint32_t)(uint64_t)((int64_t)(0 - v25) >> 63) & 7);
                }
                v17 = v25;
                v18 = v24;
                v33 = v13;
            }
        } else if (*(uint32_t*)v24 != 0x6f632d2d) {
            goto L_52265b;
        } else if (*(uint16_t*)(v24 + 4) != 0x666e) {
            goto L_52265b;
        } else {
            v33 = v13 + 1;
            if ((int64_t)v33 >= (int64_t)v11) {
                v33 = v13;
            } else {
                if (v33 >= v11) {
                    runtime_panicIndex(v33, v14, v11, v16, v15, v17, v18, v13, v24) /* arguments inferred */;
                    __no_fallthrough(); /* inferred after call */
                }
                uint64_t v35 = (v33 << 4) + v9;
                v18 = *(uint64_t*)v35;
                v17 = *(uint64_t*)(v35 + 8);
            }
        }
        v13 = v33 + 1;
    }
    if (v15 == 0) {
        uint64_t v36 = v1 - 0xa0;
        *(uint128_t*)v36 = unknown_xmm15_522532;
        *(uint64_t*)v36 = (uint64_t)&g_53b540;
        *(uint64_t*)(v1 - 0x98) = (uint64_t)&g_59c9b8;
        uint64_t v38;
        uint64_t v37;
        uint64_t v40;
        uint64_t v39;
        uint64_t v41;
        uint64_t v42;
        fmt_Fprint(&g_59d468, g_66b1a0, v36, 1, 1, (uint64_t)&g_59c9b8, v18, &rbx=v38, &rcx=v37, &rdi=v40, &rsi=v39, &r8=v41, &r9=v42) /* arguments inferred */;
        v13 = tx2_internal_console_Exit(2, /*?*/ v38, /*?*/ v37, /*?*/ v40, /*?*/ v39, /*?*/ v41, /*?*/ v42) /* arguments inferred */;
    }
    uint64_t v45;
    uint64_t v44;
    uint64_t v46;
    uint64_t v43 = main_findCtl(v13, &rbx=v45, &rcx=v44, &rdi=v46) /* arguments inferred */;
    uint64_t v47 = v1 - 0xc8;
    *(uint64_t*)v47 = v43;
    uint64_t v48 = v1 - 0x108;
    *(uint64_t*)v48 = v45;
    bool v49 = v44 == 0;
    if (!v49) {
        uint64_t v50 = v1 - 0x80;
        *(uint128_t*)v50 = unknown_xmm15_52284f;
        if (!v49) v44 = *(uint64_t*)(v44 + 8);
        *(uint64_t*)v50 = v44;
        *(uint64_t*)(v1 - 0x78) = v46;
        uint64_t v52;
        uint64_t v51;
        uint64_t v54;
        uint64_t v53;
        uint64_t v55;
        uint64_t v56;
        fmt_Fprintf(&g_59d468, g_66b190, &g_563b55, 7, v50, 1, 1, &rbx=v52, &rcx=v51, &rdi=v54, &rsi=v53, &r8=v55, &r9=v56) /* arguments inferred */;
        tx2_internal_console_Exit(1, /*?*/ v52, /*?*/ v51, /*?*/ v54, /*?*/ v53, /*?*/ v55, /*?*/ v56) /* arguments inferred */;
        v43 = *(uint64_t*)v47;
    }
    if (*(uint64_t*)v21 == 4 && *(uint32_t*)(*(uint64_t*)v4) == 0x7473696c && *(uint8_t*)v22 != 0) {
        uint64_t v58;
        uint64_t v57 = strings_TrimSpace(*(uint64_t*)v19, *(uint64_t*)v20, &rbx=v58) /* arguments inferred */;
        if (v58 != 0) {
            v59 = v1 - 0x70;
            *(uint128_t*)v59 = unknown_xmm15_52290b;
            uint64_t v60 = v1 - 0x60;
            *(uint128_t*)v60 = unknown_xmm15_52290b;
            *(uint64_t*)v59 = (uint64_t)&g_56362f;
            *(uint64_t*)(v1 - 0x68) = 6;
            *(uint64_t*)v60 = v57;
            *(uint64_t*)(v1 - 0x58) = v58;
            v61 = 2;
        } else {
            v61 = 0;
            v59 = 0;
        }
        v62 = v1 - 0x30;
        *(uint128_t*)v62 = unknown_xmm15_52290b;
        uint64_t v63 = v1 - 0x20;
        *(uint128_t*)v63 = unknown_xmm15_52290b;
        *(uint64_t*)v62 = (uint64_t)&g_563379;
        *(uint64_t*)(v1 - 0x28) = 4;
        *(uint64_t*)v63 = (uint64_t)&g_563635;
        *(uint64_t*)(v1 - 0x18) = 6;
        v64 = v61 + 2;
        uint64_t v65 = v1 - 0xe8;
        *(uint64_t*)v65 = v64;
        flags_t v66 = __flags_x86_subtract_subtract64(v64, 2);
        if (v64 > 2) {
            uint64_t v67 = v1 - 0x118;
            *(uint64_t*)v67 = v61;
            uint64_t v68 = v1 - 0xe0;
            *(uint64_t*)v68 = v59;
            v62 = runtime_growslice(&g_53b540, v62, 2, 2, v64, &rcx=v69) /* arguments inferred */;
            v64 = *(uint64_t*)v65;
            v61 = *(uint64_t*)v67;
            v59 = *(uint64_t*)v68;
            v70 = __flags_x86_subtract_subtract64(v64, 2);
        } else {
            v70 = v66;
            v69 = 2;
        }
        if (__x86_cond_b(v70)) {
            runtime_panicSliceB(2, v62, v64) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v71 = v1 - 0xf0;
        *(uint64_t*)v71 = v69;
        uint64_t v72 = v1 - 0xb0;
        *(uint64_t*)v72 = v62;
        uint64_t v73 = ((uint32_t)(uint64_t)((int64_t)(0 - (v69 - 2)) >> 63) & 0x20) + v62;
        uint64_t v74;
        runtime_typedslicecopy(&g_53b540, v73, v61, v59, v61, v73, &r8=v74) /* arguments inferred */;
        v75 = (uint64_t *)os_exec_Command(*(uint64_t*)v47, *(uint64_t*)v48, *(uint64_t*)v72, *(uint64_t*)v65, *(uint64_t*)v71, /*?*/ v74) /* arguments inferred */;
        uint64_t v76 = g_66b1a0;
        v75[0xc] = (uint64_t)&g_59d468;
        if (g_6c06f0 != 0) {
            v75 = (uint64_t *)runtime_gcWriteBarrierDX(v75, &r8=v77) /* arguments inferred */;
        } else {
            v75[0xd] = v76;
            v77 = (uint64_t)&g_59d468;
        }
        uint64_t v78 = g_66b190;
        v75[0xe] = v77;
        if (g_6c06f0 != 0) {
            v75 = (uint64_t *)runtime_gcWriteBarrierCX(v75) /* arguments inferred */;
        } else {
            v75[0xf] = v78;
        }
        if (os_exec___Cmd__Run(v75) /* arguments inferred */ != 0) tx2_internal_console_Exit(1) /* arguments inferred */;
        *(uint8_t*)v6 = 0;
        uint64_t v79 = *(uint64_t*)(*(uint64_t*)v5);
        return ((uint64_t (*)())v79)(v79) /* arguments inferred */;
    }
    uint64_t v82;
    uint64_t v81;
    uint64_t v80 = main_loadTopo(v43, &rbx=v82, &rcx=v81) /* arguments inferred */;
    uint64_t v83 = v1 - 0xd0;
    *(uint64_t*)v83 = v80;
    bool v84 = v82 == 0;
    if (!v84) {
        uint64_t v85 = v1 - 0x80;
        *(uint128_t*)v85 = unknown_xmm15_522b03;
        if (!v84) v82 = *(uint64_t*)(v82 + 8);
        *(uint64_t*)v85 = v82;
        *(uint64_t*)(v1 - 0x78) = v81;
        uint64_t v87;
        uint64_t v86;
        uint64_t v89;
        uint64_t v88;
        uint64_t v90;
        uint64_t v91;
        fmt_Fprintf(&g_59d468, g_66b190, &g_5692b8, 0x19, v85, 1, 1, &rbx=v87, &rcx=v86, &rdi=v89, &rsi=v88, &r8=v90, &r9=v91) /* arguments inferred */;
        tx2_internal_console_Exit(1, /*?*/ v87, /*?*/ v86, /*?*/ v89, /*?*/ v88, /*?*/ v90, /*?*/ v91) /* arguments inferred */;
        v80 = *(uint64_t*)v83;
    }
    uint64_t v93;
    uint64_t v92 = main_selfCheckTopo(v80, &rbx=v93) /* arguments inferred */;
    bool v94 = v92 == 0;
    if (v94) {
        v95 = *(uint64_t*)v21;
        v96 = __flags_x86_subtract_subtract64(v95, 4);
    } else {
        uint64_t v97 = v1 - 0x80;
        *(uint128_t*)v97 = unknown_xmm15_522b78;
        if (!v94) v92 = *(uint64_t*)(v92 + 8);
        *(uint64_t*)v97 = v92;
        *(uint64_t*)(v1 - 0x78) = v93;
        uint64_t v99;
        uint64_t v98;
        uint64_t v101;
        uint64_t v100;
        uint64_t v102;
        uint64_t v103;
        fmt_Fprintf(&g_59d468, g_66b190, &g_563b55, 7, v97, 1, 1, &rbx=v99, &rcx=v98, &rdi=v101, &rsi=v100, &r8=v102, &r9=v103) /* arguments inferred */;
        tx2_internal_console_Exit(1, /*?*/ v99, /*?*/ v98, /*?*/ v101, /*?*/ v100, /*?*/ v102, /*?*/ v103) /* arguments inferred */;
        v95 = *(uint64_t*)v21;
        v96 = __flags_x86_subtract_subtract64(v95, 4);
    }
    if (!__x86_cond_g(v96)) {
        if (v95 == 3) {
            v104 = *(uint32_t **)v4;
            if (*(uint16_t*)v104 != 0x7572 || *(uint8_t*)((uint64_t)v104 + 2) != 0x6e) {
                v105 = v1 - 0x50;
                *(uint128_t*)v105 = unknown_xmm15_522b78;
                v106 = v1 - 0x40;
                *(uint128_t*)v106 = unknown_xmm15_522b78;
                v107 = runtime_convTstring(v104, v95) /* arguments inferred */;
                *(uint64_t*)v105 = (uint64_t)&g_53b540;
                *(uint64_t*)(v1 - 0x48) = v107;
                *(uint64_t*)v106 = (uint64_t)&g_53b540;
                *(uint64_t*)(v1 - 0x38) = (uint64_t)&g_59c9b8;
                fmt_Fprintf(&g_59d468, g_66b190, &g_568769, 0x17, v105, 2, 2, &rbx=v109, &rcx=v108, &rdi=v111, &rsi=v110, &r8=v112, &r9=v113) /* arguments inferred */;
                tx2_internal_console_Exit(2, /*?*/ v109, /*?*/ v108, /*?*/ v111, /*?*/ v110, /*?*/ v112, /*?*/ v113) /* arguments inferred */;
            } else {
                main_cmdRun(*(uint64_t*)v83, v95) /* arguments inferred */;
            }
            *(uint8_t*)v6 = 0;
            v114 = *(uint64_t*)(*(uint64_t*)v5);
            return ((uint64_t (*)())v114)(v114) /* arguments inferred */;
        }
        if (v95 != 4) {
            v104 = *(uint32_t **)v4;
        L_522d32:
            v105 = v1 - 0x50;
            *(uint128_t*)v105 = unknown_xmm15_522b78;
            v106 = v1 - 0x40;
            *(uint128_t*)v106 = unknown_xmm15_522b78;
            v107 = runtime_convTstring(v104, v95) /* arguments inferred */;
            *(uint64_t*)v105 = (uint64_t)&g_53b540;
            *(uint64_t*)(v1 - 0x48) = v107;
            *(uint64_t*)v106 = (uint64_t)&g_53b540;
            *(uint64_t*)(v1 - 0x38) = (uint64_t)&g_59c9b8;
            fmt_Fprintf(&g_59d468, g_66b190, &g_568769, 0x17, v105, 2, 2, &rbx=v109, &rcx=v108, &rdi=v111, &rsi=v110, &r8=v112, &r9=v113) /* arguments inferred */;
            tx2_internal_console_Exit(2, /*?*/ v109, /*?*/ v108, /*?*/ v111, /*?*/ v110, /*?*/ v112, /*?*/ v113) /* arguments inferred */;
        } else {
            v104 = *(uint32_t **)v4;
            if (*v104 == 0x7473696c) {
                main_cmdList(*(uint64_t*)v83, v95) /* arguments inferred */;
            } else {
                if (*v104 != 0x706f7473) goto L_522d32;
                main_cmdStopAll(*(uint64_t*)v83, *(uint64_t*)v47, *(uint64_t*)v48, *(uint64_t*)v19, *(uint64_t*)v20) /* arguments inferred */;
            }
        }
    } else if (v95 != 5) {
        if (v95 != 6) {
            v104 = *(uint32_t **)v4;
            goto L_522d32;
        }
        v104 = *(uint32_t **)v4;
        if (*v104 != 0x74617473 || *(uint16_t*)(v104 + 1 /* 4 bytes */) != 0x7375) {
            v105 = v1 - 0x50;
            *(uint128_t*)v105 = unknown_xmm15_522b78;
            v106 = v1 - 0x40;
            *(uint128_t*)v106 = unknown_xmm15_522b78;
            v107 = runtime_convTstring(v104, v95) /* arguments inferred */;
            *(uint64_t*)v105 = (uint64_t)&g_53b540;
            *(uint64_t*)(v1 - 0x48) = v107;
            *(uint64_t*)v106 = (uint64_t)&g_53b540;
            *(uint64_t*)(v1 - 0x38) = (uint64_t)&g_59c9b8;
            fmt_Fprintf(&g_59d468, g_66b190, &g_568769, 0x17, v105, 2, 2, &rbx=v109, &rcx=v108, &rdi=v111, &rsi=v110, &r8=v112, &r9=v113) /* arguments inferred */;
            tx2_internal_console_Exit(2, /*?*/ v109, /*?*/ v108, /*?*/ v111, /*?*/ v110, /*?*/ v112, /*?*/ v113) /* arguments inferred */;
        } else {
            main_cmdStatus(*(uint64_t*)v83, v95) /* arguments inferred */;
        }
    } else {
        v104 = *(uint32_t **)v4;
        if (*v104 == 0x63656863 && *(uint8_t*)(v104 + 1 /* 4 bytes */) == 0x6b) {
            main_cmdCheck(*(uint64_t*)v83, v95) /* arguments inferred */;
            *(uint8_t*)v6 = 0;
            v114 = *(uint64_t*)(*(uint64_t*)v5);
            return ((uint64_t (*)())v114)(v114) /* arguments inferred */;
        }
        if (*v104 != 0x626f7270 || *(uint8_t*)(v104 + 1 /* 4 bytes */) != 0x65) {
            v105 = v1 - 0x50;
            *(uint128_t*)v105 = unknown_xmm15_522b78;
            v106 = v1 - 0x40;
            *(uint128_t*)v106 = unknown_xmm15_522b78;
            v107 = runtime_convTstring(v104, v95) /* arguments inferred */;
            *(uint64_t*)v105 = (uint64_t)&g_53b540;
            *(uint64_t*)(v1 - 0x48) = v107;
            *(uint64_t*)v106 = (uint64_t)&g_53b540;
            *(uint64_t*)(v1 - 0x38) = (uint64_t)&g_59c9b8;
            fmt_Fprintf(&g_59d468, g_66b190, &g_568769, 0x17, v105, 2, 2, &rbx=v109, &rcx=v108, &rdi=v111, &rsi=v110, &r8=v112, &r9=v113) /* arguments inferred */;
            tx2_internal_console_Exit(2, /*?*/ v109, /*?*/ v108, /*?*/ v111, /*?*/ v110, /*?*/ v112, /*?*/ v113) /* arguments inferred */;
        } else {
            main_cmdProbe(*(uint64_t*)v83, v95) /* arguments inferred */;
        }
    }
    *(uint8_t*)v6 = 0;
    v114 = *(uint64_t*)(*(uint64_t*)v5);
    return ((uint64_t (*)())v114)(v114) /* arguments inferred */;
}
