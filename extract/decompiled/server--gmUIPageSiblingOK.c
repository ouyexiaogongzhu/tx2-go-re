// assumes: go_internal_amd64 at 29 calls with inferred arguments
uint64_t tx2_internal_server_gmUIPageSiblingOK(uint64_t rax, uint64_t rbx) {
    uint64_t v6, v19, v20, v21, v38, v39, v40, v44, v45, v52, v53, v55, v56, v70, v77, v79;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    while (true) {
        v6 = v1 - 0x228;
        if (v6 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_9fe542 + 8);
        v4 = *(uint64_t*)(unknown_rsp_9fe542 + 0x10);
        v1 = unknown_rsp_9fe542;
        v2 = unknown_r14_9fe542;
        v3 = unknown_rbp_9fe542;
    }
    uint64_t v7 = v1 - 0x2a8;
    uint64_t v8 = v1 - 8;
    *(uint64_t*)v8 = v3;
    uint64_t v9 = v1 + 0x10;
    *(uint64_t*)v9 = v4;
    uint64_t v10 = v1 + 8;
    *(uint64_t*)v10 = v5;
    uint64_t v11 = strings_Index(v5, v4, &g_cd23e1, 6) /* arguments inferred */;
    if ((int64_t)v11 < 0) return 0;
    if (v11 > *(uint64_t*)v9) {
        runtime_panicSliceB(v11) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v12 = v1 - 0x248;
    *(uint64_t*)v12 = v11;
    uint64_t v13 = *(uint64_t*)v9 - v11;
    uint64_t v14 = *(uint64_t*)v10 + ((uint64_t)((int64_t)(0 - v13) >> 63) & v11);
    uint64_t v15 = strings_Index(v14, v13, &g_cd37f1, 7, *(uint64_t*)v10, v14) /* arguments inferred */;
    if ((int64_t)v15 < 0) return 0;
    uint64_t v16 = *(uint64_t*)v12;
    uint64_t v17 = v15 + v16;
    if (*(uint64_t*)v9 < v17) {
        runtime_panicSliceAlen(v15) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    if (v16 > v17) {
        runtime_panicSliceB(v16) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v18 = *(uint64_t*)v10 + ((uint64_t)((int64_t)(0 - v15) >> 63) & v16);
    while (true) {
        v19 = v1 - 0x268;
        *(uint64_t*)v19 = v15;
        v20 = v1 - 0x1f0;
        *(uint64_t*)v20 = v18;
        v21 = strings_Index(v18) /* arguments inferred */;
        if ((int64_t)v21 < 0) break;
        if (v21 > *(uint64_t*)v19) {
            runtime_panicSliceB(v21) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v22 = v1 - 0x230;
        *(uint64_t*)v22 = v21;
        uint64_t v23 = *(uint64_t*)v19 - v21;
        uint64_t v24 = *(uint64_t*)v20 + ((uint64_t)((int64_t)(0 - v23) >> 63) & v21);
        v21 = strings_Index(v24, v23, &g_cd0ac6, 3, *(uint64_t*)v20, v24) /* arguments inferred */;
        if ((int64_t)v21 < 0) break;
        uint64_t v25 = v21 + *(uint64_t*)v22;
        if (*(uint64_t*)v19 < v25 + 3) {
            runtime_panicSliceB(v25 + 3) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v26 = *(uint64_t*)v19 - v25;
        v18 = runtime_concatstring2(0, *(uint64_t*)v20, *(uint64_t*)v22, *(uint64_t*)v20 + ((v25 + 3) & (uint64_t)((int64_t)(0 - (v26 - 3)) >> 63)), v26 - 3, v26, &rbx=v15) /* arguments inferred */;
    }
    uint64_t v27 = v1 - 0x168;
    uint64_t v28 = v1 - 0x198;
    uint64_t v29 = v1 - 0x2b8;
    *(uint64_t*)v29 = v8;
    sub_465619(v21) /* arguments inferred */;
    *(uint64_t*)v27 = (uint64_t)&g_cd5942;
    *(uint64_t*)(v1 - 0x160) = 9;
    *(uint64_t*)(v1 - 0x158) = (uint64_t)&g_cd4bee;
    *(uint64_t*)(v1 - 0x150) = 8;
    *(uint64_t*)(v1 - 0x148) = (uint64_t)&g_cd5939;
    *(uint64_t*)(v1 - 0x140) = 9;
    *(uint64_t*)(v1 - 0x138) = (uint64_t)&g_cd6c8e;
    *(uint64_t*)(v1 - 0x130) = 0xa;
    *(uint64_t*)(v1 - 0x128) = (uint64_t)&g_cd4be6;
    *(uint64_t*)(v1 - 0x120) = 8;
    *(uint64_t*)(v1 - 0x118) = (uint64_t)&g_cd5954;
    *(uint64_t*)(v1 - 0x110) = 9;
    *(uint64_t*)(v1 - 0x108) = (uint64_t)&g_cd7c84;
    *(uint64_t*)(v1 - 0x100) = 0xb;
    *(uint64_t*)(v1 - 0xf8) = (uint64_t)&g_cd4bde;
    *(uint64_t*)(v1 - 0xf0) = 8;
    *(uint64_t*)(v1 - 0xe8) = (uint64_t)&g_cd594b;
    *(uint64_t*)(v1 - 0xe0) = 9;
    *(uint128_t*)v28 = unknown_xmm15_9fdf0d;
    uint64_t v30 = v1 - 0x188;
    *(uint128_t*)v30 = unknown_xmm15_9fdf0d;
    *(uint128_t*)(v1 - 0x178) = unknown_xmm15_9fdf0d;
    uint64_t v31 = v1 - 0xd8;
    *(uint64_t*)v29 = *(uint64_t*)v29;
    sub_465602((uint64_t)&g_cd594b) /* arguments inferred */;
    *(uint64_t*)v30 = v31;
    *(uint32_t*)(v1 - 0x18c) = runtime_fastrand(v31) /* arguments inferred */;
    uint64_t v32 = *(uint64_t*)v19;
    uint64_t v33 = *(uint64_t*)v20;
    uint64_t v34 = 0;
    uint64_t v35 = 0;
    while ((int64_t)v35 < (int64_t)v32) {
        if (v35 > v32) {
            runtime_panicSliceB(v35, v34, v32) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v36 = v1 - 0x260;
        *(uint64_t*)v36 = v35;
        uint64_t v37 = v1 - 0x240;
        *(uint64_t*)v37 = v34;
        v38 = v32 - v35;
        v39 = (uint64_t)((int64_t)(0 - v38) >> 63) & v35;
        v40 = v39 + v33;
        if ((int64_t)v38 >= 6) {
            uint64_t v41 = v1 - 0x220;
            *(uint64_t*)v41 = v38;
            *(uint64_t*)v6 = v39;
            uint64_t v42 = v1 - 0x1e8;
            *(uint64_t*)v42 = v40;
            uint32_t v43 = runtime_memequal(v40, &g_cd23db, 6) /* arguments inferred */;
            v33 = *(uint64_t*)v20;
            v35 = *(uint64_t*)v36;
            v34 = *(uint64_t*)v37;
            v32 = *(uint64_t*)v19;
            v38 = *(uint64_t*)v41;
            v40 = *(uint64_t*)v42;
            v44 = v43;
            v39 = *(uint64_t*)v6;
        } else {
            v44 = 0;
        }
        if ((uint8_t)v44 == 0) {
            if ((int64_t)v38 < 4) {
                v45 = 0;
            } else {
                uint32_t v46 = *(uint32_t*)(v33 + v39);
                v45 = ((uint64_t)v46 & 0xffffffffffffff00) | (v46 == 0x7669643c);
            }
            if ((uint8_t)v45 != 0) {
                *(uint64_t*)v7 = v40;
                *(uint64_t*)(v1 - 0x2a0) = v38;
                *(uint8_t*)(v1 - 0x298) = 0x3e;
                internal_bytealg_IndexByteString(v39, v34, v33, v44, v32, v38, v40, v45) /* arguments inferred */;
                uint64_t v47 = *(uint64_t*)(v1 - 0x290);
                if ((int64_t)v47 < 0) return 0;
                uint64_t v48 = *(uint64_t*)v36;
                uint64_t v49 = v47 + v48 + 1;
                if (*(uint64_t*)v19 < v49) {
                    runtime_panicSliceAlen(v47) /* arguments inferred */;
                    __no_fallthrough(); /* inferred after call */
                }
                if (v48 > v49) {
                    runtime_panicSliceB(v48) /* arguments inferred */;
                    __no_fallthrough(); /* inferred after call */
                }
                uint64_t v50 = v1 - 0x220;
                *(uint64_t*)v50 = v49;
                uint64_t v51 = v1 - 0x270;
                *(uint64_t*)v51 = v47 + 1;
                v52 = *(uint64_t*)v20;
                v53 = ((uint64_t)((int64_t)(0 - (v47 + 1)) >> 63) & v48) + v52;
                uint64_t v54 = v1 - 0x1f8;
                *(uint64_t*)v54 = v53;
                v55 = 0;
                v56 = v27;
                while (true) {
                    *(uint64_t*)v6 = v55;
                    uint64_t v57 = v1 - 0x1d0;
                    *(uint64_t*)v57 = v56;
                    uint64_t v58 = *(uint64_t*)v56;
                    uint64_t v59 = v1 - 0x1d8;
                    *(uint64_t*)v59 = v58;
                    uint64_t v60 = *(uint64_t*)(v56 + 8);
                    uint64_t v61 = v1 - 0x250;
                    *(uint64_t*)v61 = v60;
                    uint64_t v62;
                    uint64_t v64;
                    uint64_t v65;
                    uint64_t v66;
                    uint64_t v67;
                    uint64_t v68;
                    uint64_t v63 = runtime_concatstring3(v1 - 0x218, &g_cd15c6, 4, v58, v60, &g_100feb8, 1, v52, v53, &rbx=v62, &rsi=v64, &r8=v65, &r9=v66, &r10=v67, &r11=v68) /* arguments inferred */;
                    if ((int64_t)strings_Index(*(uint64_t*)v54, *(uint64_t*)v51, v63, /*?*/ v62, /*?*/ v64, /*?*/ v65, /*?*/ v66, /*?*/ v67, /*?*/ v68) /* arguments inferred */ >= 0) {
                        uint64_t v69 = runtime_mapassign_faststr(&g_c5a800, v28, *(uint64_t*)v59, *(uint64_t*)v61) /* arguments inferred */;
                        v70 = *(uint64_t*)v37;
                        *(uint64_t*)v69 = v70;
                    } else {
                        v70 = *(uint64_t*)v37;
                    }
                    v55 = *(uint64_t*)v6 + 1;
                    if ((int64_t)v55 >= 9) break;
                    v53 = *(uint64_t*)v57;
                    v56 = v53 + 0x10;
                    v52 = v55;
                }
                v34 = v70 + 1;
                v33 = *(uint64_t*)v20;
                v32 = *(uint64_t*)v19;
                v35 = *(uint64_t*)v50;
            } else {
                v35 = v35 + 1;
            }
        } else {
            v34 = v34 - 1;
            if ((int64_t)v34 < 0) return 0;
            v35 = v35 + 6;
        }
    }
    if (v34 != 0) {
        uint64_t v71 = v1 - 0x1c8;
        *(uint128_t*)v71 = unknown_xmm15_9fe063;
        uint64_t v72 = runtime_convT64(v34, v34, v33) /* arguments inferred */;
        *(uint64_t*)v71 = (uint64_t)&g_c42360;
        *(uint64_t*)(v1 - 0x1c0) = v72;
        fmt_Sprintf(&g_d4a4d4, 0x7f, v71, 1, 1) /* arguments inferred */;
        return 0;
    }
    int64_t v73 = 0;
    while (true) {
        uint64_t v74 = v1 - 0x220;
        *(uint64_t*)v74 = v73;
        uint64_t v75 = v1 - 0x1d0;
        *(uint64_t*)v75 = v27;
        uint64_t v76 = *(uint64_t*)v27;
        v77 = v1 - 0x1e0;
        *(uint64_t*)v77 = v76;
        uint64_t v78 = *(uint64_t*)(v27 + 8);
        v79 = v1 - 0x258;
        *(uint64_t*)v79 = v78;
        uint8_t v80;
        uint64_t v81 = runtime_mapaccess2_faststr(&g_c5a800, v28, v76, v78, &rbx=v80) /* arguments inferred */;
        if (v80 == 0) break;
        if (*(uint64_t*)v81 != 0) {
            uint64_t v82 = v1 - 0x238;
            *(uint64_t*)v82 = *(uint64_t*)v81;
            uint64_t v83 = v1 - 0x1b8;
            *(uint128_t*)v83 = unknown_xmm15_9fe322;
            uint64_t v84 = v1 - 0x1a8;
            *(uint128_t*)v84 = unknown_xmm15_9fe322;
            uint64_t v85 = runtime_convTstring(*(uint64_t*)v77, *(uint64_t*)v79) /* arguments inferred */;
            *(uint64_t*)v83 = (uint64_t)&g_c42c20;
            *(uint64_t*)(v1 - 0x1b0) = v85;
            uint64_t v86 = runtime_convT64(*(uint64_t*)v82) /* arguments inferred */;
            *(uint64_t*)v84 = (uint64_t)&g_c42360;
            *(uint64_t*)(v1 - 0x1a0) = v86;
            fmt_Sprintf(&g_d3fa31, 0x6c, v83, 2, 2) /* arguments inferred */;
            return 0;
        }
        v73 = *(uint64_t*)v74 + 1;
        if (v73 >= 9) return 1;
        v27 = *(uint64_t*)v75 + 0x10;
    }
    runtime_concatstring2(0, &g_d00a7f, 0x24, *(uint64_t*)v77, *(uint64_t*)v79) /* arguments inferred */;
    return 0;
}
