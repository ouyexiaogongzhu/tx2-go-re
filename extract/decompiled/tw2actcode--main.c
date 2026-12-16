// assumes: go_internal_amd64 at 22 calls with inferred arguments
uint64_t main_main() {
    extern uint64_t g_d91cc8, g_d91cc0, g_d91cd0, g_d8ff70, g_d8ff60;
    uint8_t v50;
    uint32_t v44, v58;
    uint64_t v4, v31, v32, v33, v34, v35, v36, v37, v38, v39, v40, v43, v57;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    while (true) {
        v4 = v1 - 0x50;
        if (v4 > *(uint64_t*)(v2 + 0x10)) break;
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_8c01a5;
        v2 = unknown_r14_8c01a5;
        v3 = unknown_rbp_8c01a5;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = v1 - 0x10;
    *(uint64_t*)v5 = 0;
    uint64_t v6 = v1 - 0x91;
    *(uint8_t*)v6 = 0;
    uint64_t v7 = tx2_internal_console_Enable(/* unknown arguments */);
    *(uint64_t*)v5 = v7;
    *(uint8_t*)v6 = 1;
    tx2_internal_console_StartDisclaimer(v7) /* arguments inferred */;
    uint64_t v8 = g_d91cc8;
    uint64_t v9 = g_d91cc0;
    uint64_t v10 = g_d91cd0;
    if (v8 < 1) {
        runtime_panicSliceB(1) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v11 = (uint32_t)(uint64_t)((int64_t)(0 - (v10 - 1)) >> 63) & 0x10;
    uint64_t v12 = v9 + v11;
    uint64_t v13 = v1 - 0x70;
    *(uint64_t*)v13 = v12;
    if (v8 == 1) {
        uint64_t v14 = v1 - 0x78;
        *(uint64_t*)v14 = v11;
        uint64_t v15 = v1 - 0x68;
        *(uint64_t*)v15 = v9;
        uint64_t v16 = v1 - 0x80;
        *(uint64_t*)v16 = v10;
        uint64_t v17 = v1 - 0x88;
        *(uint64_t*)v17 = v8;
        *(uint128_t*)v4 = unknown_xmm15_8bfcec;
        *(uint64_t*)v4 = (uint64_t)&g_8e9340;
        *(uint64_t*)(v1 - 0x48) = (uint64_t)&g_a7cf80;
        uint64_t v21;
        uint64_t v18;
        uint64_t v22;
        uint64_t v23;
        uint64_t v19;
        uint64_t v20;
        fmt_Fprint(&g_a7e520, g_d8ff70, v4, 1, 1, (uint64_t)&g_a7cf80, v12, &rbx=v21, &rcx=v18, &rdi=v22, &rsi=v23, &r8=v19, &r9=v20) /* arguments inferred */;
        tx2_internal_console_Exit(2, /*?*/ v21, /*?*/ v18, /*?*/ v22, /*?*/ v23, /*?*/ v19, /*?*/ v20) /* arguments inferred */;
        v9 = *(uint64_t*)v15;
        v8 = *(uint64_t*)v17;
        v10 = *(uint64_t*)v16;
        v11 = *(uint64_t*)v14;
        v12 = *(uint64_t*)v13;
    }
    if (v8 == 1) {
        runtime_panicIndex(0) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t *v24 = (uint64_t *)(v9 + v11);
    uint32_t *v25 = *(uint32_t **)v24;
    uint64_t v26 = v24[1];
    uint64_t v27 = v10 - 2;
    uint64_t v28 = (uint32_t)(uint64_t)((int64_t)(0 - v27) >> 63) & 0x10;
    uint64_t *v29 = (uint64_t *)(v12 + v28);
    uint64_t v30 = v8 - 2;
    if ((int64_t)v26 <= 4) {
        if (v26 == 2) {
            if (*(uint16_t*)v25 == 0x682d) goto L_8bfebe;
        L_8c003d:
            v31 = v1 - 0x30;
            *(uint128_t*)v31 = unknown_xmm15_8bfcec;
            v32 = v1 - 0x20;
            *(uint128_t*)v32 = unknown_xmm15_8bfcec;
            v33 = runtime_convTstring(v25, v26, v8) /* arguments inferred */;
            *(uint64_t*)v31 = (uint64_t)&g_8e9340;
            *(uint64_t*)(v1 - 0x28) = v33;
            *(uint64_t*)v32 = (uint64_t)&g_8e9340;
            *(uint64_t*)(v1 - 0x18) = (uint64_t)&g_a7cf80;
            fmt_Fprintf(&g_a7e520, g_d8ff60, &g_95d12a, 0x17, v31, 2, 2, &rbx=v37, &rcx=v34, &rdi=v38, &rsi=v39, &r8=v35, &r9=v36) /* arguments inferred */;
            tx2_internal_console_Exit(2, /*?*/ v37, /*?*/ v34, /*?*/ v38, /*?*/ v39, /*?*/ v35, /*?*/ v36) /* arguments inferred */;
            *(uint8_t*)v6 = 0;
            v40 = *(uint64_t*)(*(uint64_t*)v5);
            return ((uint64_t (*)())v40)(v40) /* arguments inferred */;
        }
        if (v26 != 4) goto L_8c003d;
        if (*v25 == 0x706c6568) {
        L_8bfebe:
            uint64_t v41 = v1 - 0x60;
            *(uint128_t*)v41 = unknown_xmm15_8bfcec;
            *(uint64_t*)v41 = (uint64_t)&g_8e9340;
            *(uint64_t*)(v1 - 0x58) = (uint64_t)&g_a7cf80;
            uint64_t v42 = fmt_Fprint(&g_a7e520, g_d8ff70, v41, 1, 1, v27, v12, v25, v30) /* arguments inferred */;
            *(uint8_t*)v6 = 0;
            return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v5))(v42) /* arguments inferred */;
        }
        if (*v25 != 0x7473696c) goto L_8c003d;
        if (v8 == 2) {
            v43 = 0;
        } else {
            v8 = 0;
            v44 = 0;
            while (true) {
                v26 = *v29;
                uint64_t v45 = v29[1];
                if (v45 != 5 || *(uint32_t*)v26 != 0x6c612d2d || *(uint8_t*)(v26 + 4) != 0x6c) {
                    if (v45 == 2 && *(uint16_t*)v26 == 0x612d) v44 = 1;
                } else {
                    v44 = 1;
                }
                v8 = v8 + 1;
                if ((int64_t)v8 >= (int64_t)v30) break;
                v29 = v29 + 2 /* 0x10 bytes */;
            }
            v43 = v44;
        }
        main_cmdList(v43, v26, v8) /* arguments inferred */;
    } else if (v26 == 5) {
        if (*v25 == 0x6e617267 && *(uint8_t*)(v25 + 1 /* 4 bytes */) == 0x74) {
            uint64_t v46 = v1 - 0x90;
            *(uint64_t*)v46 = v30;
            uint64_t v47 = v1 - 0x78;
            *(uint64_t*)v47 = v28;
            if (v8 != 2) {
                uint64_t v49;
                uint64_t v48;
                strings_TrimSpace(*v29, v29[1], v8, &rbx=v49, &rcx=v48) /* arguments inferred */;
                v50 = (v48 & 0xffffffffffffff00) | (v49 == 0);
                v28 = *(uint64_t*)v47;
                v12 = *(uint64_t*)v13;
                v30 = *(uint64_t*)v46;
            } else {
                v50 = 1;
            }
            if (v50 != 0) {
                uint64_t v51 = v1 - 0x40;
                *(uint128_t*)v51 = unknown_xmm15_8bfcec;
                *(uint64_t*)v51 = (uint64_t)&g_8e9340;
                *(uint64_t*)(v1 - 0x38) = (uint64_t)&g_a7cf90;
                uint64_t v53;
                uint64_t v52;
                uint64_t v54;
                uint64_t v55;
                fmt_Fprintln(&g_a7e520, g_d8ff60, v51, 1, 1, &rbx=v53, &rcx=v52, &rdi=v54, &rsi=v55) /* arguments inferred */;
                tx2_internal_console_Exit(2, /*?*/ v53, /*?*/ v52, /*?*/ v54, /*?*/ v55) /* arguments inferred */;
                v28 = *(uint64_t*)v47;
                v12 = *(uint64_t*)v13;
                v30 = *(uint64_t*)v46;
            }
            if (v30 == 0) {
                runtime_panicIndex(0) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint64_t *v56 = (uint64_t *)(v12 + v28);
            main_cmdGrant(*v56, v56[1]) /* arguments inferred */;
            *(uint8_t*)v6 = 0;
            v40 = *(uint64_t*)(*(uint64_t*)v5);
            return ((uint64_t (*)())v40)(v40) /* arguments inferred */;
        }
        if (*v25 != 0x76726573 || *(uint8_t*)(v25 + 1 /* 4 bytes */) != 0x65) {
            v31 = v1 - 0x30;
            *(uint128_t*)v31 = unknown_xmm15_8bfcec;
            v32 = v1 - 0x20;
            *(uint128_t*)v32 = unknown_xmm15_8bfcec;
            v33 = runtime_convTstring(v25, v26, v8) /* arguments inferred */;
            *(uint64_t*)v31 = (uint64_t)&g_8e9340;
            *(uint64_t*)(v1 - 0x28) = v33;
            *(uint64_t*)v32 = (uint64_t)&g_8e9340;
            *(uint64_t*)(v1 - 0x18) = (uint64_t)&g_a7cf80;
            fmt_Fprintf(&g_a7e520, g_d8ff60, &g_95d12a, 0x17, v31, 2, 2, &rbx=v37, &rcx=v34, &rdi=v38, &rsi=v39, &r8=v35, &r9=v36) /* arguments inferred */;
            tx2_internal_console_Exit(2, /*?*/ v37, /*?*/ v34, /*?*/ v38, /*?*/ v39, /*?*/ v35, /*?*/ v36) /* arguments inferred */;
        } else {
            main_cmdServe(v29, v30, v27) /* arguments inferred */;
        }
    } else if (v26 == 6) {
        if (*v25 == 0x65682d2d && *(uint16_t*)(v25 + 1 /* 4 bytes */) == 0x706c) goto L_8bfebe;
        if (*v25 != 0x74617473 || *(uint16_t*)(v25 + 1 /* 4 bytes */) != 0x7375) {
            v31 = v1 - 0x30;
            *(uint128_t*)v31 = unknown_xmm15_8bfcec;
            v32 = v1 - 0x20;
            *(uint128_t*)v32 = unknown_xmm15_8bfcec;
            v33 = runtime_convTstring(v25, v26, v8) /* arguments inferred */;
            *(uint64_t*)v31 = (uint64_t)&g_8e9340;
            *(uint64_t*)(v1 - 0x28) = v33;
            *(uint64_t*)v32 = (uint64_t)&g_8e9340;
            *(uint64_t*)(v1 - 0x18) = (uint64_t)&g_a7cf80;
            fmt_Fprintf(&g_a7e520, g_d8ff60, &g_95d12a, 0x17, v31, 2, 2, &rbx=v37, &rcx=v34, &rdi=v38, &rsi=v39, &r8=v35, &r9=v36) /* arguments inferred */;
            tx2_internal_console_Exit(2, /*?*/ v37, /*?*/ v34, /*?*/ v38, /*?*/ v39, /*?*/ v35, /*?*/ v36) /* arguments inferred */;
        } else {
            main_cmdStatus(v29, v26, v8) /* arguments inferred */;
        }
    } else {
        if (v26 != 7 || *v25 != 0x72666572 || *(uint16_t*)(v25 + 1 /* 4 bytes */) != 0x7365 || *(uint8_t*)((uint64_t)v25 + 6) != 0x68) {
            v31 = v1 - 0x30;
            *(uint128_t*)v31 = unknown_xmm15_8bfcec;
            v32 = v1 - 0x20;
            *(uint128_t*)v32 = unknown_xmm15_8bfcec;
            v33 = runtime_convTstring(v25, v26, v8) /* arguments inferred */;
            *(uint64_t*)v31 = (uint64_t)&g_8e9340;
            *(uint64_t*)(v1 - 0x28) = v33;
            *(uint64_t*)v32 = (uint64_t)&g_8e9340;
            *(uint64_t*)(v1 - 0x18) = (uint64_t)&g_a7cf80;
            fmt_Fprintf(&g_a7e520, g_d8ff60, &g_95d12a, 0x17, v31, 2, 2, &rbx=v37, &rcx=v34, &rdi=v38, &rsi=v39, &r8=v35, &r9=v36) /* arguments inferred */;
            tx2_internal_console_Exit(2, /*?*/ v37, /*?*/ v34, /*?*/ v38, /*?*/ v39, /*?*/ v35, /*?*/ v36) /* arguments inferred */;
        } else {
            if (v8 == 2) {
                v57 = 0;
            } else {
                v8 = 0;
                v58 = 0;
                while (true) {
                    v26 = *v29;
                    uint64_t v59 = v29[1];
                    if (v59 != 5 || *(uint32_t*)v26 != 0x65792d2d || *(uint8_t*)(v26 + 4) != 0x73) {
                        if (v59 == 2 && *(uint16_t*)v26 == 0x792d) v58 = 1;
                    } else {
                        v58 = 1;
                    }
                    v8 = v8 + 1;
                    if ((int64_t)v8 >= (int64_t)v30) break;
                    v29 = v29 + 2 /* 0x10 bytes */;
                }
                v57 = v58;
            }
            main_cmdRefresh(v57, v26, v8) /* arguments inferred */;
        }
    }
    *(uint8_t*)v6 = 0;
    v40 = *(uint64_t*)(*(uint64_t*)v5);
    return ((uint64_t (*)())v40)(v40) /* arguments inferred */;
}
