struct s_528080_1 {
    uint8_t pad_0[0x18];
    uint64_t field_18;
    uint64_t field_20;
    uint8_t field_28;
};
// assumes: go_internal_amd64 at 19 calls with inferred arguments
uint64_t main_probeAll(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi) {
    extern uint32_t g_6c06f0;
    extern uint64_t g_66b158;
    uint64_t v9, v21, v22, v23, v48, v56, v65, v77, v78, v79;
    int64_t v24;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    uint64_t v6 = rsi;
    uint64_t v7 = rcx;
    uint64_t v8 = rdi;
    while (true) {
        v9 = v1 - 0x198;
        if (v9 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v7;
        *(uint64_t*)(v1 + 0x20) = v8;
        *(uint64_t*)(v1 + 0x28) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_528730 + 8);
        v4 = *(uint64_t*)(unknown_rsp_528730 + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_528730 + 0x18);
        v8 = *(uint64_t*)(unknown_rsp_528730 + 0x20);
        v6 = *(uint64_t*)(unknown_rsp_528730 + 0x28);
        v1 = unknown_rsp_528730;
        v2 = unknown_r14_528730;
        v3 = unknown_rbp_528730;
    }
    uint64_t v10 = v1 - 8;
    *(uint64_t*)v10 = v3;
    uint64_t v11 = v1 + 0x10;
    *(uint64_t*)v11 = v4;
    if (v5 == 0) return 0;
    *(uint64_t*)v11 = v4;
    uint64_t v12 = v1 - 0x170;
    *(uint64_t*)v12 = v6;
    uint64_t v13 = v1 + 8;
    *(uint64_t*)v13 = v5;
    uint64_t v14 = v1 + 0x18;
    *(uint64_t*)v14 = v7;
    uint64_t v15 = runtime_makeslice(&g_556f40, 0, v7, v8, v6) /* arguments inferred */;
    uint64_t v16 = v1 - 0xa0;
    *(uint64_t*)v16 = v15;
    *(uint128_t*)(v1 - 0x78) = unknown_xmm15_5280e3;
    uint64_t v17 = v1 - 0x68;
    *(uint128_t*)v17 = unknown_xmm15_5280e3;
    *(uint128_t*)(v1 - 0x58) = unknown_xmm15_5280e3;
    if ((int64_t)*(uint64_t*)v14 <= 8) {
        *(uint64_t*)(v1 - 0x228) = v10;
        sub_462806(v15, *(uint64_t*)v14) /* arguments inferred */;
        *(uint64_t*)v17 = v1 - 0x150;
    }
    uint64_t v18 = runtime_makemap(&g_542060) /* arguments inferred */;
    uint64_t v19 = v1 - 0xd8;
    *(uint64_t*)v19 = v18;
    uint64_t v20 = *(uint64_t*)v14;
    if (v20 == 0) {
        v21 = *(uint64_t*)v16;
        v22 = 0;
    } else {
        v23 = *(uint64_t*)v11;
        v21 = *(uint64_t*)v16;
        v24 = 0;
        v22 = 0;
        while (true) {
            uint64_t v25 = v1 - 0x188;
            *(uint64_t*)v25 = v24;
            uint64_t v26 = v1 - 0xb0;
            *(uint64_t*)v26 = v23;
            uint64_t v27 = v1 - 0xd0;
            *(uint64_t*)v27 = v21;
            uint64_t v28 = v1 - 0x1c8;
            *(uint64_t*)v28 = v22;
            uint64_t v29 = v1 - 0x1c0;
            *(uint64_t*)v29 = v20;
            uint64_t v30 = *(uint64_t*)v23;
            uint64_t v31 = v1 - 0xb8;
            *(uint64_t*)v31 = v30;
            uint64_t v32 = *(uint64_t*)(v23 + 8);
            uint64_t v33 = v1 - 0x190;
            *(uint64_t*)v33 = v32;
            uint64_t v34 = *(uint32_t*)(v23 + 0x10);
            uint64_t v35;
            uint64_t v38;
            uint64_t v39;
            uint64_t v37;
            uint64_t v40;
            uint64_t v41;
            uint64_t v42;
            uint32_t v36 = tx2_internal_cluster___Node__Probe(*(uint64_t*)v13, v34, v23, v21, v22, v30, v32, v34, &rbx=v35, &rcx=v38, &rdi=v39, &rsi=v37, &r8=v40, &r9=v41, &r10=v42) /* arguments inferred */;
            uint64_t v43 = v1 - 0x48;
            *(uint128_t*)v43 = unknown_xmm15_5284ce;
            uint64_t v44 = v1 - 0x38;
            *(uint128_t*)v44 = unknown_xmm15_5284ce;
            uint64_t v45 = v1 - 0x28;
            *(uint128_t*)v45 = unknown_xmm15_5284ce;
            uint64_t v46 = v1 - 0x18;
            *(uint128_t*)v46 = unknown_xmm15_5284ce;
            *(uint64_t*)v43 = *(uint64_t*)v31;
            *(uint64_t*)(v1 - 0x40) = *(uint64_t*)v33;
            if (v35 == 0) {
                uint64_t v47 = runtime_mapassign_fast32(&g_542060, *(uint64_t*)v19, v36, /*?*/ v39, /*?*/ v37, /*?*/ v40, /*?*/ v41, /*?*/ v42) /* arguments inferred */;
                v48 = *(uint64_t*)v28;
                *(uint64_t*)v47 = v48;
                v22 = v48 + 1;
                v20 = *(uint64_t*)v29;
                if (v20 < v22) {
                    uint64_t v49;
                    v21 = runtime_growslice(&g_556f40, *(uint64_t*)v27, v48, v20, v22, &rbx=v49, &rcx=v20) /* arguments inferred */;
                    v22 = v49 + 1;
                    v48 = *(uint64_t*)v28;
                } else {
                    v21 = *(uint64_t*)v27;
                }
                uint64_t v50 = v21 + (v48 << 6);
                if (g_6c06f0 != 0) {
                    uint64_t v51 = v1 - 0xc8;
                    *(uint64_t*)v51 = v21;
                    uint64_t v52 = v1 - 0x1a8;
                    *(uint64_t*)v52 = v22;
                    uint64_t v53 = v1 - 0x1b0;
                    *(uint64_t*)v53 = v20;
                    runtime_typedmemmove(&g_556f40, v50, v43) /* arguments inferred */;
                    v21 = *(uint64_t*)v51;
                    v22 = *(uint64_t*)v52;
                    v20 = *(uint64_t*)v53;
                } else {
                    *(uint128_t*)v50 = *(uint128_t*)v43;
                    *(uint128_t*)(v50 + 0x10) = *(uint128_t*)v44;
                    *(uint128_t*)(v50 + 0x20) = *(uint128_t*)v45;
                    *(uint128_t*)(v50 + 0x30) = *(uint128_t*)v46;
                }
            } else {
                uint64_t v54;
                uint64_t v55 = ((uint64_t (*)())*(uint64_t*)(v35 + 0x18))(/*?*/ v38, /*?*/ v35, /*?*/ v38, /*?*/ v39, /*?*/ v37, /*?*/ v40, /*?*/ v41, /*?*/ v42, &rbx=v54) /* arguments inferred */;
                *(uint64_t*)v46 = v55;
                *(uint64_t*)(v1 - 0x10) = v54;
                v56 = *(uint64_t*)v28;
                v22 = v56 + 1;
                v20 = *(uint64_t*)v29;
                if (v20 < v22) {
                    uint64_t v57;
                    v21 = runtime_growslice(&g_556f40, *(uint64_t*)v27, v56, v20, v22, &rbx=v57, &rcx=v20) /* arguments inferred */;
                    v22 = v57 + 1;
                    v56 = *(uint64_t*)v28;
                } else {
                    v21 = *(uint64_t*)v27;
                }
                uint64_t v58 = v21 + (v56 << 6);
                if (g_6c06f0 != 0) {
                    uint64_t v59 = v1 - 0xc0;
                    *(uint64_t*)v59 = v21;
                    *(uint64_t*)v9 = v22;
                    uint64_t v60 = v1 - 0x1a0;
                    *(uint64_t*)v60 = v20;
                    runtime_typedmemmove(&g_556f40, v58, v43) /* arguments inferred */;
                    v21 = *(uint64_t*)v59;
                    v22 = *(uint64_t*)v9;
                    v20 = *(uint64_t*)v60;
                } else {
                    *(uint128_t*)v58 = *(uint128_t*)v43;
                    *(uint128_t*)(v58 + 0x10) = *(uint128_t*)v44;
                    *(uint128_t*)(v58 + 0x20) = *(uint128_t*)v45;
                    *(uint128_t*)(v58 + 0x30) = *(uint128_t*)v46;
                }
            }
            v24 = *(uint64_t*)v25 + 1;
            if ((int64_t)*(uint64_t*)v14 <= v24) break;
            v23 = *(uint64_t*)v26 + 0x18;
        }
    }
    *(uint64_t*)(v1 - 0x1c0) = v20;
    uint64_t v61 = v1 - 0x1c8;
    *(uint64_t*)v61 = v22;
    uint64_t v62 = v1 - 0xd0;
    *(uint64_t*)v62 = v21;
    uint64_t v63 = time_NewTimer(*(uint64_t*)v12, v22, v21) /* arguments inferred */;
    uint64_t v64 = v1 - 0xe0;
    *(uint64_t*)v64 = *(uint64_t*)v63;
    v65 = (*(uint64_t*)v19 == 0) ? 0 : *(uint64_t*)(*(uint64_t*)v19);
    uint64_t v66 = v1 - 0x1d0;
    *(uint64_t*)v66 = v65;
    uint64_t v67;
    uint64_t v69;
    uint64_t v68 = time_Now(v65, &rbx=v67, &rcx=v69) /* arguments inferred */;
    uint64_t v70 = v1 - 0x178;
    *(uint64_t*)v70 = v68;
    uint64_t v71 = v1 - 0x180;
    *(uint64_t*)v71 = v67;
    uint64_t v72 = v1 - 0xa8;
    *(uint64_t*)v72 = v69;
    int64_t v73 = *(uint64_t*)v66;
L_52822d:
    while (v73 > 0) {
        *(uint64_t*)v66 = v73;
        uint64_t v74 = v1 - 0x98;
        uint64_t v75 = g_66b158;
        *(uint128_t*)v74 = unknown_xmm15_5281f1;
        uint64_t v76 = v1 - 0x88;
        *(uint128_t*)v76 = unknown_xmm15_5281f1;
        *(uint64_t*)v76 = v75;
        *(uint64_t*)(v1 - 0x80) = v1 - 0x160;
        *(uint64_t*)v74 = *(uint64_t*)v64;
        v78 = runtime_selectgo(v74, v1 - 0x168, 0, 0, 2, 1, &rbx=v77) /* arguments inferred */;
        if (v78 == 0) {
            v77 = *(uint64_t*)v61;
            v78 = *(uint64_t*)v62;
            v79 = 0;
            goto L_528410;
        }
        if (v78 != 1) {
            v79 = unknown_rdx_5282a0;
            goto L_52840c;
        }
        uint32_t v80 = *(uint32_t*)(v1 - 0x15c);
        uint64_t v81 = v1 - 0x1d4;
        *(uint32_t*)v81 = v80;
        uint64_t v82 = v1 - 0x188;
        *(uint64_t*)v82 = *(uint32_t*)(v1 - 0x158);
        uint64_t v83 = v1 - 0x1d5;
        *(uint8_t*)v83 = *(uint8_t*)(v1 - 0x154);
        uint8_t v84;
        uint64_t v85 = runtime_mapaccess2_fast32(&g_542060, *(uint64_t*)v19, v80, &rbx=v84) /* arguments inferred */;
        if (v84 != 0) {
            uint64_t v86 = v1 - 0x1b8;
            *(uint64_t*)v86 = *(uint64_t*)v85;
            runtime_mapdelete_fast32(&g_542060, *(uint64_t*)v19, *(uint32_t*)v81) /* arguments inferred */;
            uint64_t v87 = *(uint64_t*)v86;
            if (*(uint64_t*)v61 <= v87) {
                runtime_panicIndex(v87) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint64_t v88 = v1 - 0x190;
            *(uint64_t*)v88 = v87 << 6;
            *(uint8_t*)(*(uint64_t*)v62 + (v87 << 6) + 0x10) = 1;
            uint64_t v89 = time_Since(*(uint64_t*)v70, *(uint64_t*)v71, *(uint64_t*)v72) /* arguments inferred */;
            int64_t v90 = (uint64_t)(((__int128)(int64_t)0x431bde82d7b634db * (__int128)(int64_t)(v89)) >> 64);
            struct s_528080_1 *v91 = (struct s_528080_1 *)(*(uint64_t*)v62 + *(uint64_t*)v88);
            v91->field_18 = (uint64_t)(v90 >> 18) - (uint64_t)((int64_t)v89 >> 63);
            v91->field_20 = *(uint64_t*)v82;
            v91->field_28 = (*(uint8_t*)v83 & 1) != 0;
            v73 = *(uint64_t*)v66 - 1;
        } else {
            v73 = *(uint64_t*)v66;
        }
    }
    return *(uint64_t*)v62;
L_52840c:
    v79 = v79 + 1;
    goto L_528410;
L_528410:
    if ((int64_t)v79 < (int64_t)v77) {
        uint64_t v92 = v78 + (v79 << 6);
        if (*(uint8_t*)(v92 + 0x10) == 0 && *(uint64_t*)(v92 + 0x38) == 0) {
            *(uint64_t*)(v92 + 0x38) = 0xf;
            if (g_6c06f0 != 0) {
                v78 = runtime_gcWriteBarrierR9(v78, &rbx=v77) /* arguments inferred */;
                v79 = unknown_rdx_528460;
            } else {
                *(uint64_t*)(v92 + 0x30) = (uint64_t)&g_5659b7;
            }
        }
        goto L_52840c;
    }
    v73 = 0;
    goto L_52822d;
}
