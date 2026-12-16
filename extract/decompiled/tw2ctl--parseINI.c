struct s_521d20_1 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 34 calls with inferred arguments
uint64_t main_parseINI(uint64_t rax, uint64_t rbx) {
    extern uint32_t g_6bb370;
    uint8_t v36, v43, v44, v67;
    uint64_t v6, v31, v32, v37, v38, v39, v42, v81;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    while (true) {
        v6 = v1 - 0x98;
        if (v6 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_5224c3 + 8);
        v5 = *(uint64_t*)(unknown_rsp_5224c3 + 0x10);
        v1 = unknown_rsp_5224c3;
        v2 = unknown_r14_5224c3;
        v3 = unknown_rbp_5224c3;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 8) = v4;
    uint64_t v9;
    uint64_t v8;
    uint64_t v7 = os_ReadFile(v4, v5, &rbx=v9, &rdi=v8) /* arguments inferred */;
    if (v8 != 0) return 0;
    uint64_t v10 = v1 - 0xc8;
    *(uint64_t*)v10 = v9;
    uint64_t v11 = v1 - 0x70;
    *(uint64_t*)v11 = v7;
    uint64_t v12 = runtime_makemap_small(v7) /* arguments inferred */;
    uint64_t v13 = v1 - 0x78;
    *(uint64_t*)v13 = v12;
    uint64_t v14 = runtime_slicebytetostring(0, *(uint64_t*)v11, *(uint64_t*)v10) /* arguments inferred */;
    uint64_t v16;
    uint64_t v15 = strings_genSplit(v14, &rbx=v16) /* arguments inferred */;
    if (v16 == 0) return *(uint64_t*)v13;
    uint64_t v17 = v1 - 0xd8;
    *(uint64_t*)v17 = v16;
    uint64_t v18 = 0;
    uint64_t v19 = 0;
    uint64_t v20 = 0;
    uint64_t v21 = 0;
    uint64_t v22 = 0;
    uint64_t v23 = 0;
    while (true) {
        uint64_t v24 = v1 - 0xb0;
        *(uint64_t*)v24 = v19;
        uint64_t v25 = v1 - 0x40;
        *(uint64_t*)v25 = v15;
        uint64_t v26 = v1 - 0xc0;
        *(uint64_t*)v26 = v22;
        uint64_t v27 = v1 - 0x68;
        *(uint64_t*)v27 = v18;
        uint64_t v28 = v1 - 0x90;
        *(uint64_t*)v28 = v21;
        uint64_t v29 = v1 - 0x50;
        *(uint64_t*)v29 = v23;
        uint64_t v30 = v1 - 0xb8;
        *(uint64_t*)v30 = v20;
        v31 = *(uint64_t*)(v15 + 8);
        v32 = *(uint64_t*)v15;
        if ((int64_t)v31 >= 1) {
            uint64_t v33 = v1 - 0xa8;
            *(uint64_t*)v33 = v31;
            uint64_t v34 = v1 - 0x60;
            *(uint64_t*)v34 = v32;
            uint32_t v35 = runtime_memequal(v32 + v31 - 1, &g_55d7c5, 1, v18) /* arguments inferred */;
            v19 = *(uint64_t*)v24;
            v18 = *(uint64_t*)v27;
            v31 = *(uint64_t*)v33;
            v32 = *(uint64_t*)v34;
            v36 = v35;
            v15 = *(uint64_t*)v25;
        } else {
            v36 = 0;
        }
        if (v36 == 0) {
            v37 = v31;
        } else {
            v37 = v31 - 1;
            if (v31 < v37) {
                runtime_panicSliceAlen(v15) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
        }
        uint64_t v40;
        uint64_t v41;
        v38 = strings_TrimSpace(v32, v37, v19, v18, &rbx=v39, &rsi=v40, &r9=v41) /* arguments inferred */;
        v42 = (v39 != 0) ? (v41 & 0xffffffffffffff00) | (*(uint8_t*)v38 == 0x23) : 1;
        if ((uint8_t)v42 == 0) {
            v43 = ((int64_t)v39 < 1) ? 0 : (v42 & 0xffffffffffffff00) | (*(uint8_t*)v38 == 0x3b);
        } else {
            v43 = 1;
        }
        if (v43 == 0) {
            v44 = ((int64_t)v39 < 1) ? 0 : (v40 & 0xffffffffffffff00) | (*(uint8_t*)v38 == 0x5b);
            uint64_t v45 = v1 - 0x88;
            *(uint64_t*)v45 = v39;
            uint64_t v46 = v1 - 0x60;
            *(uint64_t*)v46 = v38;
            if (v44 == 0) {
                uint64_t v47 = strings_IndexAny(v38) /* arguments inferred */;
                if ((int64_t)v47 < 0) {
                    uint64_t v48 = v1 - 0x28;
                    *(uint128_t*)v48 = unknown_xmm15_52215a;
                    uint64_t v49 = v1 - 0x18;
                    *(uint128_t*)v49 = unknown_xmm15_52215a;
                    uint64_t v50 = runtime_convT64(*(uint64_t*)v24 + 1) /* arguments inferred */;
                    *(uint64_t*)v48 = (uint64_t)&g_536b20;
                    *(uint64_t*)(v1 - 0x20) = v50;
                    uint64_t v51 = runtime_convTstring(*(uint64_t*)v46, *(uint64_t*)v45, (uint64_t)&g_536b20) /* arguments inferred */;
                    *(uint64_t*)v49 = (uint64_t)&g_537260;
                    *(uint64_t*)(v1 - 0x10) = v51;
                    fmt_Errorf(&g_569d38, 0x24, v48, 2, 2) /* arguments inferred */;
                    return 0;
                }
                if (*(uint64_t*)v28 == 0) {
                    uint64_t v52 = v1 - 0x38;
                    *(uint128_t*)v52 = unknown_xmm15_52215a;
                    uint64_t v53 = runtime_convT64(*(uint64_t*)v24 + 1) /* arguments inferred */;
                    *(uint64_t*)v52 = (uint64_t)&g_536b20;
                    *(uint64_t*)(v1 - 0x30) = v53;
                    fmt_Errorf(&g_56b4bd, 0x2c, v52, 1, 1) /* arguments inferred */;
                    return 0;
                }
                if (v47 > *(uint64_t*)v45) {
                    runtime_panicSliceAlen(v47) /* arguments inferred */;
                    __no_fallthrough(); /* inferred after call */
                }
                *(uint64_t*)v6 = v47;
                uint64_t v55;
                uint64_t v54 = strings_TrimSpace(*(uint64_t*)v46, v47, &rbx=v55) /* arguments inferred */;
                uint64_t v56 = *(uint64_t*)v6;
                if (*(uint64_t*)v45 < v56 + 1) {
                    runtime_panicSliceB(v56 + 1) /* arguments inferred */;
                    __no_fallthrough(); /* inferred after call */
                }
                uint64_t v57 = v1 - 0x58;
                *(uint64_t*)v57 = v54;
                uint64_t v58 = v1 - 0xa0;
                *(uint64_t*)v58 = v55;
                uint64_t v59 = *(uint64_t*)v45 - v56 - 1;
                uint64_t v61;
                uint64_t v60 = strings_TrimSpace(((v56 + 1) & (uint64_t)((int64_t)(0 - v59) >> 63)) + *(uint64_t*)v46, v59, v59, &rbx=v61) /* arguments inferred */;
                uint64_t v62 = v1 - 0x80;
                *(uint64_t*)v62 = v60;
                uint64_t v63 = v1 - 0xd0;
                *(uint64_t*)v63 = v61;
                uint64_t v64 = runtime_mapaccess1_faststr(&g_53dc80, *(uint64_t*)v13, *(uint64_t*)v29, *(uint64_t*)v28) /* arguments inferred */;
                struct s_521d20_1 *v65 = (struct s_521d20_1 *)runtime_mapassign_faststr(&g_53dd40, *(uint64_t*)v64, *(uint64_t*)v57, *(uint64_t*)v58) /* arguments inferred */;
                v65->field_8 = *(uint64_t*)v63;
                if (g_6bb370 != 0) {
                    runtime_gcWriteBarrierR9(v65) /* arguments inferred */;
                } else {
                    v65->field_0 = *(uint64_t*)v62;
                }
                v22 = *(uint64_t*)v26;
                v20 = *(uint64_t*)v30;
                v18 = *(uint64_t*)v27;
                v21 = *(uint64_t*)v28;
                v23 = *(uint64_t*)v29;
            } else {
                if ((int64_t)v39 >= 1) {
                    uint32_t v66 = runtime_memequal(v38 + v39 - 1, &g_5967b4, 1) /* arguments inferred */;
                    v39 = *(uint64_t*)v45;
                    v67 = v66;
                    v38 = *(uint64_t*)v46;
                } else {
                    v67 = 0;
                }
                if (v67 == 0) {
                    uint64_t v68 = v1 - 0x28;
                    *(uint128_t*)v68 = unknown_xmm15_521ef4;
                    uint64_t v69 = v1 - 0x18;
                    *(uint128_t*)v69 = unknown_xmm15_521ef4;
                    uint64_t v70 = runtime_convT64(*(uint64_t*)v24 + 1) /* arguments inferred */;
                    *(uint64_t*)v68 = (uint64_t)&g_536b20;
                    *(uint64_t*)(v1 - 0x20) = v70;
                    uint64_t v71 = runtime_convTstring(*(uint64_t*)v46, *(uint64_t*)v45, (uint64_t)&g_536b20) /* arguments inferred */;
                    *(uint64_t*)v69 = (uint64_t)&g_537260;
                    *(uint64_t*)(v1 - 0x10) = v71;
                    fmt_Errorf(&g_569901, 0x23, v68, 2, 2) /* arguments inferred */;
                    return 0;
                }
                uint64_t v72 = v39 - 1;
                if (v39 < v72) {
                    runtime_panicSliceAlen(v38) /* arguments inferred */;
                    __no_fallthrough(); /* inferred after call */
                }
                if (v72 < 1) {
                    runtime_panicSliceB(1) /* arguments inferred */;
                    __no_fallthrough(); /* inferred after call */
                }
                uint64_t v73 = v39 - 2;
                uint64_t v75;
                uint64_t v74 = strings_TrimSpace(v38 + ((uint32_t)(uint64_t)((int64_t)(0 - v73) >> 63) & 1), v73, v73, &rbx=v75) /* arguments inferred */;
                *(uint64_t*)v29 = v74;
                *(uint64_t*)v28 = v75;
                uint8_t v77;
                uint64_t v76 = runtime_mapaccess2_faststr(&g_53dc80, *(uint64_t*)v13, v74, &rbx=v77) /* arguments inferred */;
                if (v77 == 0) {
                    uint64_t v78 = runtime_makemap_small(v76) /* arguments inferred */;
                    uint64_t v79 = v1 - 0x48;
                    *(uint64_t*)v79 = v78;
                    uint64_t v80 = runtime_mapassign_faststr(&g_53dc80, *(uint64_t*)v13, *(uint64_t*)v29, *(uint64_t*)v28) /* arguments inferred */;
                    if (g_6bb370 != 0) {
                        runtime_gcWriteBarrierR9(v80) /* arguments inferred */;
                    } else {
                        *(uint64_t*)v80 = *(uint64_t*)v79;
                    }
                    v81 = *(uint64_t*)v26;
                    v22 = v81 + 1;
                    v20 = *(uint64_t*)v30;
                    if (v20 < v22) {
                        uint64_t v82;
                        v18 = runtime_growslice(&g_537260, *(uint64_t*)v27, v81, v20, v22, &rbx=v82, &rcx=v20) /* arguments inferred */;
                        v22 = v82 + 1;
                        v81 = *(uint64_t*)v26;
                    } else {
                        v18 = *(uint64_t*)v27;
                    }
                    v21 = *(uint64_t*)v28;
                    uint64_t v83 = v18 + (v81 << 4);
                    *(uint64_t*)(v83 + 8) = v21;
                    if (g_6bb370 != 0) {
                        v18 = runtime_gcWriteBarrierR9(v18, &rcx=v20, &rsi=v22) /* arguments inferred */;
                        v23 = *(uint64_t*)v29;
                        v21 = unknown_rdx_522136;
                    } else {
                        v23 = *(uint64_t*)v29;
                        *(uint64_t*)v83 = v23;
                    }
                } else {
                    v21 = *(uint64_t*)v28;
                    v23 = *(uint64_t*)v29;
                    v22 = *(uint64_t*)v26;
                    v20 = *(uint64_t*)v30;
                    v18 = *(uint64_t*)v27;
                }
            }
        } else {
            v22 = *(uint64_t*)v26;
            v20 = *(uint64_t*)v30;
            v18 = *(uint64_t*)v27;
            v21 = *(uint64_t*)v28;
            v23 = *(uint64_t*)v29;
        }
        v19 = *(uint64_t*)v24 + 1;
        if ((int64_t)*(uint64_t*)v17 <= (int64_t)v19) return *(uint64_t*)v13;
        v15 = *(uint64_t*)v25 + 0x10;
    }
}
