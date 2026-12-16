struct s_8b6f40_1 {
    uint64_t field_0;
    struct s_8b6f40_2 *field_8;
};
struct s_8b6f40_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8b6f40_3 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8b6f40_4 {
    uint8_t pad_0[0x10];
    uint64_t field_10;
    uint64_t field_18;
};
// assumes: go_internal_amd64 at 21 calls with inferred arguments
uint64_t main___gmServer__findByName(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint32_t g_e0ff30;
    uint64_t v8, v25, v32, v35, v36, v38, v39, v47, v49, v50, v51, v52, v69, v70, v71;
    uint64_t *v33;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    uint128_t v6 = xmm15;
    uint64_t v7 = rcx;
    while (true) {
        v8 = v1 - 0x138;
        if (v8 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v7;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_8b76f5 + 8);
        v4 = *(uint64_t*)(unknown_rsp_8b76f5 + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_8b76f5 + 0x18);
        v1 = unknown_rsp_8b76f5;
        v2 = unknown_r14_8b76f5;
        v3 = unknown_rbp_8b76f5;
        v6 = unknown_xmm15_8b76f5;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 0x10) = v4;
    uint64_t v9 = v1 + 8;
    *(uint64_t*)v9 = v5;
    uint64_t v10 = v1 - 0xb0;
    *(uint128_t*)v10 = v6;
    uint64_t v11 = v1 - 0xa8;
    *(uint128_t*)v11 = v6;
    uint64_t v12 = v1 - 0x98;
    *(uint128_t*)v12 = v6;
    uint64_t v13;
    uint64_t v14 = strings_TrimSpace(v4, v7, v7, &rbx=v13) /* arguments inferred */;
    if (v13 == 0) {
        fmt_Errorf(&g_960e2a, 0x18, 0, 0, 0) /* arguments inferred */;
        *(uint128_t*)v10 = unknown_xmm15_8b7000;
        *(uint128_t*)v11 = unknown_xmm15_8b7000;
        *(uint128_t*)v12 = unknown_xmm15_8b7000;
        return *(uint32_t*)v10;
    }
    uint64_t v15 = v1 - 0xe8;
    *(uint64_t*)v15 = v14;
    uint64_t v16 = v1 - 0x128;
    *(uint64_t*)v16 = v13;
    int64_t v17;
    uint64_t v18 = main___gmServer__gather(*(uint64_t*)v9, &g_952666, 0xe, &rbx=v17) /* arguments inferred */;
    uint64_t v19 = v1 - 0xf0;
    *(uint64_t*)v19 = v18;
    uint64_t v20 = v1 - 0x130;
    *(uint64_t*)v20 = v17;
    uint64_t v21 = 0;
    uint64_t v22 = 0;
    uint64_t v23 = 0;
    uint64_t v24 = 0;
    while (true) {
        v25 = v1 - 0x158;
        *(uint64_t*)v25 = v22;
        if (v17 <= (int64_t)v21) break;
        uint64_t v26 = *(uint64_t*)(v18 + v21 * 8);
        if (v26 != 0) {
            uint64_t v27 = v1 - 0x160;
            *(uint64_t*)v27 = v21;
            uint64_t v28 = v1 - 0x118;
            *(uint64_t*)v28 = v23;
            uint64_t v29 = v1 - 0x150;
            *(uint64_t*)v29 = v24;
            struct s_8b6f40_1 *v30 = (struct s_8b6f40_1 *)runtime_mapaccess1_faststr(&g_8fd7e0, v26, &g_94d9c5, 6, v23) /* arguments inferred */;
            struct s_8b6f40_2 *v31 = v30->field_8;
            if (v30->field_0 != (uint64_t)&g_8e84c0) {
                v32 = 0;
                v33 = 0;
            } else {
                v33 = v31->field_0;
                v32 = v31->field_8;
            }
            if (v32 == 0) {
                v24 = *(uint64_t*)v29;
                v22 = *(uint64_t*)v25;
                v23 = *(uint64_t*)v28;
            } else {
                uint64_t v34 = v1 - 0x178;
                *(uint64_t*)v34 = v32;
                v35 = *(uint64_t*)v16;
                v36 = 0;
                while (true) {
                    struct s_8b6f40_3 *v37 = (struct s_8b6f40_3 *)v33[1];
                    if (*v33 != (uint64_t)&g_8ec380) {
                        v38 = 0;
                        v39 = 0;
                    } else {
                        v39 = v37->field_0;
                        v38 = v37->field_8;
                    }
                    if (v35 == v38) {
                        *(uint64_t*)v8 = v36;
                        uint64_t v40 = v1 - 0x108;
                        *(uint64_t*)v40 = (uint64_t)v33;
                        if ((uint8_t)runtime_memequal(v39, *(uint64_t*)v15, v38) /* arguments inferred */ != 0) {
                            struct s_8b6f40_4 *v41 = (struct s_8b6f40_4 *)*(uint64_t*)v9;
                            uint64_t v42 = *(uint64_t*)v27;
                            if (v42 >= v41->field_18) {
                                runtime_panicIndex(v42) /* arguments inferred */;
                                __no_fallthrough(); /* inferred after call */
                            }
                            uint64_t v43 = v41->field_10 + (v42 + v42 * 4) * 8;
                            uint64_t v44 = v1 - 0x60;
                            *(uint64_t*)v44 = *(uint64_t*)v43;
                            uint64_t v45 = v1 - 0x58;
                            *(uint128_t*)v45 = *(uint128_t*)(v43 + 8);
                            uint64_t v46 = v1 - 0x48;
                            *(uint128_t*)v46 = *(uint128_t*)(v43 + 0x18);
                            v47 = *(uint64_t*)v25;
                            v22 = v47 + 1;
                            v24 = *(uint64_t*)v29;
                            if (v24 < v22) {
                                uint64_t v48;
                                v23 = runtime_growslice(&g_91d4c0, *(uint64_t*)v28, v47, v24, v22, &rbx=v48, &rcx=v24) /* arguments inferred */;
                                v22 = v48 + 1;
                                v47 = *(uint64_t*)v25;
                                v49 = v23 + (v47 + v47 * 4) * 8;
                                if (g_e0ff30 != 0) {
                                    v50 = v1 - 0x110;
                                    *(uint64_t*)v50 = v23;
                                    v51 = v1 - 0x140;
                                    *(uint64_t*)v51 = v22;
                                    v52 = v1 - 0x148;
                                    *(uint64_t*)v52 = v24;
                                    runtime_typedmemmove(&g_91d4c0, v49, v44) /* arguments inferred */;
                                    v23 = *(uint64_t*)v50;
                                    v22 = *(uint64_t*)v51;
                                    v24 = *(uint64_t*)v52;
                                } else {
                                    *(uint64_t*)v49 = *(uint64_t*)v44;
                                    *(uint128_t*)(v49 + 8) = *(uint128_t*)v45;
                                    *(uint128_t*)(v49 + 0x18) = *(uint128_t*)v46;
                                }
                                break;
                            }
                            v23 = *(uint64_t*)v28;
                            v49 = v23 + (v47 + v47 * 4) * 8;
                            if (g_e0ff30 != 0) {
                                v50 = v1 - 0x110;
                                *(uint64_t*)v50 = v23;
                                v51 = v1 - 0x140;
                                *(uint64_t*)v51 = v22;
                                v52 = v1 - 0x148;
                                *(uint64_t*)v52 = v24;
                                runtime_typedmemmove(&g_91d4c0, v49, v44) /* arguments inferred */;
                                v23 = *(uint64_t*)v50;
                                v22 = *(uint64_t*)v51;
                                v24 = *(uint64_t*)v52;
                            } else {
                                *(uint64_t*)v49 = *(uint64_t*)v44;
                                *(uint128_t*)(v49 + 8) = *(uint128_t*)v45;
                                *(uint128_t*)(v49 + 0x18) = *(uint128_t*)v46;
                            }
                            break;
                        }
                        v36 = *(uint64_t*)v8;
                        v32 = *(uint64_t*)v34;
                        v35 = *(uint64_t*)v16;
                        v33 = *(uint64_t **)v40;
                    }
                    v36 = v36 + 1;
                    if ((int64_t)v32 <= (int64_t)v36) {
                        v22 = *(uint64_t*)v25;
                        v24 = *(uint64_t*)v29;
                        v23 = *(uint64_t*)v28;
                        break;
                    }
                    v33 = v33 + 2 /* 0x10 bytes */;
                }
            }
            v17 = *(uint64_t*)v20;
            v18 = *(uint64_t*)v19;
            v21 = *(uint64_t*)v27;
        }
        v21 = v21 + 1;
    }
    if (v22 == 0) {
        uint64_t v53 = v1 - 0xe0;
        *(uint128_t*)v53 = unknown_xmm15_8b6fc9;
        uint64_t v54 = runtime_convTstring(*(uint64_t*)v15, *(uint64_t*)v16, v21) /* arguments inferred */;
        *(uint64_t*)v53 = (uint64_t)&g_8ec380;
        *(uint64_t*)(v1 - 0xd8) = v54;
        fmt_Errorf(&g_9721ef, 0x48, v53, 1, 1) /* arguments inferred */;
        *(uint128_t*)v10 = unknown_xmm15_8b71d8;
        *(uint128_t*)v11 = unknown_xmm15_8b71d8;
        *(uint128_t*)v12 = unknown_xmm15_8b71d8;
        return *(uint32_t*)v10;
    }
    if (v22 == 1) {
        *(uint64_t*)v10 = *(uint64_t*)v23;
        *(uint128_t*)v11 = *(uint128_t*)(v23 + 8);
        *(uint128_t*)v12 = *(uint128_t*)(v23 + 0x18);
        return *(uint32_t*)v10;
    }
    uint64_t v55 = 0;
    uint64_t v56 = 0;
    uint64_t v57 = 0;
    uint64_t v58 = 0;
    while (true) {
        *(uint64_t*)v20 = v56;
        uint64_t v59 = v1 - 0xf8;
        *(uint64_t*)v59 = v23;
        uint64_t v60 = v1 - 0x168;
        *(uint64_t*)v60 = v57;
        uint64_t v61 = v1 - 0x120;
        *(uint64_t*)v61 = v58;
        uint64_t v62 = v1 - 0x170;
        *(uint64_t*)v62 = v55;
        uint64_t v63 = v1 - 0x88;
        *(uint64_t*)v63 = *(uint64_t*)v23;
        uint64_t v64 = v1 - 0x80;
        *(uint128_t*)v64 = *(uint128_t*)(v23 + 8);
        *(uint128_t*)(v1 - 0x70) = *(uint128_t*)(v23 + 0x18);
        uint64_t v65 = v1 - 0xd0;
        *(uint128_t*)v65 = unknown_xmm15_8b6fc9;
        uint64_t v66 = v1 - 0xc0;
        *(uint128_t*)v66 = unknown_xmm15_8b6fc9;
        uint64_t v67 = runtime_convT32(*(uint32_t*)v63, v55) /* arguments inferred */;
        *(uint64_t*)v65 = (uint64_t)&g_8ec4c0;
        *(uint64_t*)(v1 - 0xc8) = v67;
        uint64_t v68 = runtime_convTstring(*(uint64_t*)v64, *(uint64_t*)(v1 - 0x78), (uint64_t)&g_8ec4c0) /* arguments inferred */;
        *(uint64_t*)v66 = (uint64_t)&g_8ec380;
        *(uint64_t*)(v1 - 0xb8) = v68;
        v70 = fmt_Sprintf(&g_94f86f, 9, v65, 2, 2, &rbx=v69) /* arguments inferred */;
        v71 = *(uint64_t*)v62;
        v55 = v71 + 1;
        v57 = *(uint64_t*)v60;
        if (v57 < v55) {
            uint64_t v72 = v1 - 0x100;
            *(uint64_t*)v72 = v70;
            *(uint64_t*)v8 = v69;
            uint64_t v73;
            v58 = runtime_growslice(&g_8ec380, *(uint64_t*)v61, v71, v57, v55, &rbx=v73, &rcx=v57) /* arguments inferred */;
            v55 = v73 + 1;
            v69 = *(uint64_t*)v8;
            v70 = *(uint64_t*)v72;
            v71 = *(uint64_t*)v62;
        } else {
            v58 = *(uint64_t*)v61;
        }
        uint64_t v74 = v58 + (v71 << 4);
        *(uint64_t*)(v74 + 8) = v69;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrier(v70) /* arguments inferred */;
        } else {
            *(uint64_t*)v74 = v70;
        }
        v56 = *(uint64_t*)v20 + 1;
        if ((int64_t)*(uint64_t*)v25 <= (int64_t)v56) break;
        v23 = *(uint64_t*)v59 + 0x28;
    }
    uint64_t v75;
    uint64_t v76 = strings_Join(v58, v55, &rbx=v75) /* arguments inferred */;
    uint64_t v77 = v1 - 0x100;
    *(uint64_t*)v77 = v76;
    *(uint64_t*)v20 = v75;
    uint64_t v78 = v1 - 0x38;
    *(uint128_t*)v78 = unknown_xmm15_8b73cb;
    uint64_t v79 = v1 - 0x28;
    *(uint128_t*)v79 = unknown_xmm15_8b73cb;
    uint64_t v80 = v1 - 0x18;
    *(uint128_t*)v80 = unknown_xmm15_8b73cb;
    uint64_t v81 = runtime_convT64(*(uint64_t*)v25) /* arguments inferred */;
    *(uint64_t*)v78 = (uint64_t)&g_8eba80;
    *(uint64_t*)(v1 - 0x30) = v81;
    uint64_t v82 = runtime_convTstring(*(uint64_t*)v15, *(uint64_t*)v16) /* arguments inferred */;
    *(uint64_t*)v79 = (uint64_t)&g_8ec380;
    *(uint64_t*)(v1 - 0x20) = v82;
    uint64_t v83 = runtime_convTstring(*(uint64_t*)v77, *(uint64_t*)v20) /* arguments inferred */;
    *(uint64_t*)v80 = (uint64_t)&g_8ec380;
    *(uint64_t*)(v1 - 0x10) = v83;
    fmt_Errorf(&g_9721a7, 0x48, v78, 3, 3) /* arguments inferred */;
    *(uint128_t*)v10 = unknown_xmm15_8b7490;
    *(uint128_t*)v11 = unknown_xmm15_8b7490;
    *(uint128_t*)v12 = unknown_xmm15_8b7490;
    return *(uint32_t*)v10;
}
