struct s_b50ce0_1 {
    uint32_t field_0;
    uint32_t field_4;
};
struct s_b50ce0_2 {
    uint32_t field_0;
    uint32_t field_4;
};
struct s_b50ce0_3 {
    uint32_t field_0;
    uint32_t field_4;
};
struct s_b50ce0_4 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
// assumes: go_internal_amd64 at 38 calls with inferred arguments
uint64_t tx2_internal_server_openTerrainWDF(uint64_t rax, uint64_t rbx) {
    extern uint32_t g_19d7cc0;
    uint64_t v6, v75, v81, v83, v91, v98;
    flags_t v23, v50;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    while (true) {
        v6 = v1 - 0x120;
        if (v6 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_b51488 + 8);
        v4 = *(uint64_t*)(unknown_rsp_b51488 + 0x10);
        v1 = unknown_rsp_b51488;
        v2 = unknown_r14_b51488;
        v3 = unknown_rbp_b51488;
    }
    uint64_t v7 = v1 - 8;
    *(uint64_t*)v7 = v3;
    uint64_t v8 = v1 + 0x10;
    *(uint64_t*)v8 = v4;
    uint64_t v9 = v1 + 8;
    *(uint64_t*)v9 = v5;
    uint64_t v10;
    uint64_t v11 = os_OpenFile(v5, v4, 0, 0, &rbx=v10) /* arguments inferred */;
    if (v10 != 0) return 0;
    uint64_t v12 = v1 - 0x70;
    *(uint64_t*)v12 = v11;
    uint64_t v13 = v1 - 0x134;
    *(uint64_t*)v13 = 0;
    uint64_t v14 = v1 - 0x130;
    *(uint64_t*)v14 = 0;
    uint64_t v15;
    uint64_t v16;
    uint64_t v17;
    uint64_t v18;
    os___File__ReadAt(v11, v13, 0xc, 0xc, 0, &rbx=v15, &rcx=v16, &rdi=v17, &rsi=v18) /* arguments inferred */;
    flags_t v19 = __flags_x86_logic_and64(v15, v15);
    if (v15 != 0) {
        uint64_t *v20 = *(uint64_t **)v12;
        if (v20 != 0) {
            uint64_t v21 = v1 - 0x160;
            *(uint64_t*)v21 = v15;
            uint64_t v22 = v1 - 0x98;
            *(uint64_t*)v22 = v16;
            os___file__close(*v20, /*?*/ v15, /*?*/ v16, /*?*/ v17, /*?*/ v18) /* arguments inferred */;
            v16 = *(uint64_t*)v22;
            v15 = *(uint64_t*)v21;
            v23 = __flags_x86_logic_and64(*(uint64_t*)v21, *(uint64_t*)v21);
        } else {
            v23 = v19;
        }
        uint64_t v24 = v1 - 0x68;
        *(uint128_t*)v24 = unknown_xmm15_b50d57;
        if (!__x86_cond_e(v23)) v15 = *(uint64_t*)(v15 + 8);
        *(uint64_t*)v24 = v15;
        *(uint64_t*)(v1 - 0x60) = v16;
        fmt_Errorf(&g_ce7bc5, 0x14, v24, 1, 1) /* arguments inferred */;
        return 0;
    }
    if (*(uint32_t*)v13 != 0x57444650) {
        uint64_t *v25 = *(uint64_t **)v12;
        if (v25 != 0) os___file__close(*v25, /*?*/ v15, /*?*/ v16, /*?*/ v17, /*?*/ v18) /* arguments inferred */;
        uint64_t v26 = v1 - 0x68;
        *(uint128_t*)v26 = unknown_xmm15_b50d57;
        uint64_t v27 = runtime_slicebytetostring(0, v13, 4) /* arguments inferred */;
        uint64_t v28 = runtime_convTstring(v27) /* arguments inferred */;
        *(uint64_t*)v26 = (uint64_t)&g_c42c20;
        *(uint64_t*)(v1 - 0x60) = v28;
        fmt_Errorf(&g_cf7977, 0x1d, v26, 1, 1) /* arguments inferred */;
        return 0;
    }
    uint32_t v29 = *(uint32_t*)v14;
    uint64_t v30 = v29;
    uint64_t v31 = v1 - 0x16c;
    *(uint32_t*)v31 = v29;
    uint32_t v32 = *(uint32_t*)(v1 - 0x12c);
    if (v29 == 0 || v29 > 0x100000) {
        uint64_t *v33 = *(uint64_t **)v12;
        if (v33 != 0) {
            os___file__close(*v33) /* arguments inferred */;
            v30 = *(uint32_t*)v31;
        }
        uint64_t v34 = v1 - 0x68;
        *(uint128_t*)v34 = unknown_xmm15_b50d57;
        uint64_t v35 = runtime_convT32((uint32_t)v30) /* arguments inferred */;
        *(uint64_t*)v34 = (uint64_t)&g_c42e20;
        *(uint64_t*)(v1 - 0x60) = v35;
        fmt_Errorf(&g_cedeba, 0x17, v34, 1, 1) /* arguments inferred */;
        return 0;
    }
    uint64_t v36 = v1 - 0x170;
    *(uint32_t*)v36 = v32;
    uint64_t v37 = v30 << 4;
    uint64_t v38 = v1 - 0x140;
    *(uint64_t*)v38 = v37;
    uint64_t v39 = runtime_makeslice(&g_c42ea0, v37, v37) /* arguments inferred */;
    uint64_t v40 = v1 - 0x78;
    *(uint64_t*)v40 = v39;
    uint64_t v41;
    uint64_t v43;
    uint64_t v44;
    uint64_t v45;
    uint64_t v42 = os___File__ReadAt(*(uint64_t*)v12, v39, *(uint64_t*)v38, *(uint64_t*)v38, *(uint32_t*)v36, &rbx=v41, &rcx=v43, &rdi=v44, &rsi=v45) /* arguments inferred */;
    flags_t v46 = __flags_x86_logic_and64(v41, v41);
    if (v41 != 0) {
        uint64_t *v47 = *(uint64_t **)v12;
        if (v47 != 0) {
            uint64_t v48 = v1 - 0xa0;
            *(uint64_t*)v48 = v43;
            uint64_t v49 = v1 - 0x168;
            *(uint64_t*)v49 = v41;
            os___file__close(*v47, /*?*/ v41, /*?*/ v43, /*?*/ v44, /*?*/ v45) /* arguments inferred */;
            v43 = *(uint64_t*)v48;
            v41 = *(uint64_t*)v49;
            v50 = __flags_x86_logic_and64(*(uint64_t*)v49, *(uint64_t*)v49);
        } else {
            v50 = v46;
        }
        uint64_t v51 = v1 - 0x68;
        *(uint128_t*)v51 = unknown_xmm15_b50f66;
        if (!__x86_cond_e(v50)) v41 = *(uint64_t*)(v41 + 8);
        *(uint64_t*)v51 = v41;
        *(uint64_t*)(v1 - 0x60) = v43;
        fmt_Errorf(&g_ce7bed, 0x14, v51, 1, 1) /* arguments inferred */;
        return 0;
    }
    *(uint128_t*)(v1 - 0x38) = unknown_xmm15_b50f66;
    uint64_t v52 = v1 - 0x28;
    *(uint128_t*)v52 = unknown_xmm15_b50f66;
    *(uint128_t*)(v1 - 0x18) = unknown_xmm15_b50f66;
    uint32_t v53 = *(uint32_t*)v31;
    if (v53 <= 8) {
        *(uint64_t*)(v1 - 0x1b0) = v7;
        sub_465626(v42, v53) /* arguments inferred */;
        *(uint64_t*)v52 = v1 - 0x118;
    }
    uint64_t v54 = runtime_makemap(&g_c5c540) /* arguments inferred */;
    uint64_t v55 = v1 - 0xa8;
    *(uint64_t*)v55 = v54;
    uint64_t v56 = *(uint32_t*)v31;
    uint64_t v57 = *(uint64_t*)v38;
    uint64_t v58 = *(uint64_t*)v40;
    uint64_t v59 = 0;
    while ((int64_t)v59 < (int64_t)v56) {
        uint64_t v60 = v59 << 4;
        if (v60 > v57) {
            runtime_panicSliceB(v60, v56, v57, v59, v58) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v61 = v57 - v60;
        if (v61 <= 3) {
            runtime_panicIndex(3, v56, v61, v59, v58, v57, v61) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v62 = *(uint32_t*)(((uint64_t)((int64_t)(0 - v61) >> 63) & v60) + v58);
        if (v57 < v60 + 4) {
            runtime_panicSliceB(v60 + 4, v56, v57, v59, v58, v57, v61, v60 + 4) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v63 = (uint64_t)((int64_t)(0 - (v61 - 4)) >> 63);
        uint64_t v64 = (v60 + 4) & v63;
        if (v61 - 4 <= 3) {
            runtime_panicIndex(3, v56, v61 - 4, v59, v58, v57, v61, v64, v63) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint32_t v65 = *(uint32_t*)(v64 + v58);
        if (v57 < v60 + 8) {
            runtime_panicSliceB(v60 + 8, v56, v57, v59, v58, v57, v61, v65, v60 + 8) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v66 = (v60 + 8) & (uint64_t)((int64_t)(0 - (v61 - 8)) >> 63);
        if (v61 - 8 <= 3) {
            runtime_panicIndex(3, v56, v61 - 8, v59, v58, v57, v61 - 8, v65, v66) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v67 = v1 - 0x148;
        *(uint64_t*)v67 = v59;
        *(uint32_t*)v36 = v65;
        uint32_t v68 = *(uint32_t*)(v66 + v58);
        uint64_t v69 = v1 - 0x174;
        *(uint32_t*)v69 = v68;
        struct s_b50ce0_1 *v70 = (struct s_b50ce0_1 *)runtime_mapassign_fast32(&g_c5c540, v54, v62, v68, v58, v57, v61 - 8, v65, v66) /* arguments inferred */;
        v70->field_0 = *(uint32_t*)v36;
        v70->field_4 = *(uint32_t*)v69;
        v59 = *(uint64_t*)v67 + 1;
        v57 = *(uint64_t*)v38;
        v58 = *(uint64_t*)v40;
        v54 = *(uint64_t*)v55;
        v56 = *(uint32_t*)v31;
    }
    uint64_t v71 = runtime_makemap(&g_c57620, 0x40, 0) /* arguments inferred */;
    uint64_t v72 = v1 - 0x90;
    *(uint64_t*)v72 = v71;
    uint64_t v73 = 0xffffffffffffffc0;
    while ((int64_t)v73 <= 0x40) {
        uint64_t v74 = v1 - 0x150;
        *(uint64_t*)v74 = v73;
        v75 = 0xffffffffffffffc0;
        while ((int64_t)v75 <= 0x40) {
            uint64_t v76 = v1 - 0x158;
            *(uint64_t*)v76 = v75;
            uint64_t v77;
            uint64_t v79;
            uint64_t v80;
            uint64_t v78 = tx2_internal_server_terrainChunkNames(v73, v75, v73, &rbx=v77, &rcx=v79, &rdi=v80) /* arguments inferred */;
            v81 = v1 - 0x58;
            *(uint128_t*)v81 = unknown_xmm15_b51335;
            uint64_t v82 = v1 - 0x48;
            *(uint128_t*)v82 = unknown_xmm15_b51335;
            *(uint64_t*)v81 = v78;
            *(uint64_t*)(v1 - 0x50) = v77;
            *(uint64_t*)v82 = v79;
            *(uint64_t*)(v1 - 0x40) = v80;
            v83 = 0;
            while (true) {
                *(uint64_t*)v38 = v83;
                uint64_t v84 = v1 - 0x88;
                *(uint64_t*)v84 = v81;
                uint32_t v85 = tx2_internal_server_terrainString2ID(*(uint64_t*)v81, *(uint64_t*)(v81 + 8), v83) /* arguments inferred */;
                uint8_t v86;
                struct s_b50ce0_2 *v87 = (struct s_b50ce0_2 *)runtime_mapaccess2_fast32(&g_c5c540, *(uint64_t*)v55, v85, &rbx=v86) /* arguments inferred */;
                uint32_t v88 = v87->field_0;
                if (v86 != 0 && v87->field_4 >= 0x320) {
                    *(uint32_t*)v31 = v87->field_4;
                    *(uint32_t*)v36 = v88;
                    uint64_t v89 = v1 - 0x128;
                    *(uint128_t*)v89 = unknown_xmm15_b51404;
                    *(uint64_t*)v89 = *(uint64_t*)v74;
                    *(uint64_t*)v6 = *(uint64_t*)v76;
                    struct s_b50ce0_3 *v90 = (struct s_b50ce0_3 *)runtime_mapassign(&g_c57620, *(uint64_t*)v72, v89) /* arguments inferred */;
                    v90->field_0 = *(uint32_t*)v36;
                    v90->field_4 = *(uint32_t*)v31;
                    break;
                }
                v83 = *(uint64_t*)v38 + 1;
                if ((int64_t)v83 >= 2) break;
                v81 = *(uint64_t*)v84 + 0x10;
            }
            v75 = *(uint64_t*)v76 + 1;
            v71 = *(uint64_t*)v72;
            v73 = *(uint64_t*)v74;
        }
        v73 = v73 + 1;
    }
    v91 = (v71 == 0) ? 0 : *(uint64_t*)v71;
    if (v91 == 0) {
        uint64_t *v92 = *(uint64_t **)v12;
        if (v92 != 0) os___file__close(*v92) /* arguments inferred */;
        fmt_Errorf(&g_d20f8f, 0x46, 0, 0, 0) /* arguments inferred */;
        return 0;
    }
    struct s_b50ce0_4 *v93 = (struct s_b50ce0_4 *)runtime_newobject(&g_ca1d60) /* arguments inferred */;
    uint64_t v94 = v1 - 0x80;
    *(uint64_t*)v94 = (uint64_t)v93;
    v93->field_8 = *(uint64_t*)v8;
    if (g_19d7cc0 != 0) {
        uint64_t v95 = runtime_gcWriteBarrierCX(v93) /* arguments inferred */;
        uint64_t v96 = runtime_gcWriteBarrierDX(v95) /* arguments inferred */;
        v93 = (struct s_b50ce0_4 *)runtime_gcWriteBarrierCX(v96) /* arguments inferred */;
    } else {
        v93->field_0 = *(uint64_t*)v9;
        v93->field_10 = *(uint64_t*)v12;
        v93->field_18 = *(uint64_t*)v72;
    }
    uint64_t v97 = runtime_makemap_small(v93) /* arguments inferred */;
    if (g_19d7cc0 != 0) {
        v98 = *(uint64_t*)v94;
        runtime_gcWriteBarrier(v97) /* arguments inferred */;
        return v98;
    }
    v98 = *(uint64_t*)v94;
    *(uint64_t*)(v98 + 0x28) = v97;
    return v98;
}
