struct s_b52180_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_b52180_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_b52180_3 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_b52180_4 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_b52180_5 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_b52180_6 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_b52180_7 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_b52180_8 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_b52180_9 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_b52180_10 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_b52180_11 {
    uint16_t field_0;
    uint8_t field_2;
};
// assumes: go_internal_amd64 at 50 calls with inferred arguments
uint64_t tx2_internal_server_R564TerrainProbeForTest() {
    extern uint32_t g_19d7cc0, g_19d7fc0;
    extern uint64_t g_100f410, g_100fc50, g_197e540, g_100f168;
    uint64_t v5, v26, v27, v28, v45, v51, v52, v53, v69, v71, v72, v81, v92;
    uint128_t v82;
    uint64_t *v68;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = mxcsr;
    while (true) {
        v5 = v1 - 0x200;
        if (v5 > *(uint64_t*)(v2 + 0x10)) break;
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_b52bf9;
        v2 = unknown_r14_b52bf9;
        v3 = unknown_rbp_b52bf9;
        v4 = unknown_mxcsr_b52bf9;
    }
    uint64_t v6 = v1 - 0x280;
    uint64_t v7 = v1 - 8;
    *(uint64_t*)v7 = v3;
    uint64_t v8;
    uint64_t v9 = tx2_internal_server_terrainResDir(/* unknown arguments */&rbx=v8);
    if (v8 == 0) return 1;
    uint64_t v10 = v1 - 0x158;
    *(uint128_t*)v10 = unknown_xmm15_b521a9;
    uint64_t v11 = v1 - 0x148;
    *(uint128_t*)v11 = unknown_xmm15_b521a9;
    *(uint128_t*)(v1 - 0x138) = unknown_xmm15_b521a9;
    uint64_t v12 = v1 - 0xb8;
    uint64_t v13 = v1 - 0xc8;
    *(uint64_t*)(v1 - 0x290) = v7;
    sub_46560f(v9) /* arguments inferred */;
    *(uint64_t*)v11 = v12;
    *(uint32_t*)(v1 - 0x14c) = runtime_fastrand(v12) /* arguments inferred */;
    struct s_b52180_1 *v14 = (struct s_b52180_1 *)runtime_mapassign_fast32(&g_c5c420, v10, 1) /* arguments inferred */;
    v14->field_8 = 6;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierDX(v14) /* arguments inferred */;
    } else {
        v14->field_0 = (uint64_t)&g_cd328d;
    }
    struct s_b52180_2 *v15 = (struct s_b52180_2 *)runtime_mapassign_fast32(&g_c5c420, v10, 2) /* arguments inferred */;
    v15->field_8 = 6;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierDX(v15) /* arguments inferred */;
    } else {
        v15->field_0 = (uint64_t)&g_cd2de3;
    }
    struct s_b52180_3 *v16 = (struct s_b52180_3 *)runtime_mapassign_fast32(&g_c5c420, v10, 3) /* arguments inferred */;
    v16->field_8 = 6;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierDX(v16) /* arguments inferred */;
    } else {
        v16->field_0 = (uint64_t)&g_cd3347;
    }
    struct s_b52180_4 *v17 = (struct s_b52180_4 *)runtime_mapassign_fast32(&g_c5c420, v10, 4) /* arguments inferred */;
    v17->field_8 = 6;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierDX(v17) /* arguments inferred */;
    } else {
        v17->field_0 = (uint64_t)&g_cd30b3;
    }
    struct s_b52180_5 *v18 = (struct s_b52180_5 *)runtime_mapassign_fast32(&g_c5c420, v10, 5) /* arguments inferred */;
    v18->field_8 = 6;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierDX(v18) /* arguments inferred */;
    } else {
        v18->field_0 = (uint64_t)&g_cd35cf;
    }
    struct s_b52180_6 *v19 = (struct s_b52180_6 *)runtime_mapassign_fast32(&g_c5c420, v10, 6) /* arguments inferred */;
    v19->field_8 = 6;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierCX(v19) /* arguments inferred */;
    } else {
        v19->field_0 = (uint64_t)&g_cd2e07;
    }
    uint64_t v20 = v1 - 0x1f0;
    *(uint128_t*)v20 = unknown_xmm15_b52380;
    uint64_t v21 = v1 - 0x1e8;
    *(uint128_t*)v21 = unknown_xmm15_b52380;
    *(uint64_t*)v20 = 0x200000001;
    *(uint64_t*)v21 = 0x400000003;
    *(uint64_t*)(v1 - 0x1e0) = 0x600000005;
    uint64_t v22 = 0;
    uint64_t v23 = 0;
    uint64_t v24 = 0;
    uint64_t v25 = 0;
    while (true) {
        v26 = v1 - 0x1d0;
        *(uint64_t*)v26 = v22;
        v27 = v1 - 0x220;
        *(uint64_t*)v27 = v23;
        v28 = v1 - 0x228;
        *(uint64_t*)v28 = v24;
        if ((int64_t)v25 >= 6) break;
        uint64_t v29 = v1 - 0x1f8;
        *(uint64_t*)v29 = v25;
        uint32_t v30 = *(uint32_t*)(v6 + v25 * 4 + 0x90);
        uint64_t v31 = v1 - 0x23c;
        *(uint32_t*)v31 = v30;
        uint64_t v32;
        uint64_t v33;
        uint64_t v34 = tx2_internal_server_terrainOpenWDF(v30, v22, v30, &rbx=v32, &rcx=v33) /* arguments inferred */;
        if (v34 == 0) {
            uint64_t v35;
            tx2_internal_server_terrainWDFStats(v34, /*?*/ v32, /*?*/ v33, &rcx=v35) /* arguments inferred */;
            uint64_t v36 = v1 - 0x1d8;
            *(uint64_t*)v36 = v35;
            uint64_t v37 = v1 - 0x128;
            *(uint128_t*)v37 = unknown_xmm15_b525c0;
            uint64_t v38 = v1 - 0x118;
            *(uint128_t*)v38 = unknown_xmm15_b525c0;
            uint64_t v39 = v1 - 0x108;
            *(uint128_t*)v39 = unknown_xmm15_b525c0;
            uint64_t v40 = runtime_convT32(*(uint32_t*)v31) /* arguments inferred */;
            *(uint64_t*)v37 = (uint64_t)&g_c42e20;
            *(uint64_t*)(v1 - 0x120) = v40;
            struct s_b52180_8 *v41 = (struct s_b52180_8 *)runtime_mapaccess1_fast32(&g_c5c420, v10, *(uint32_t*)v31) /* arguments inferred */;
            uint64_t v42 = runtime_convTstring(v41->field_0, v41->field_8, v41->field_0) /* arguments inferred */;
            *(uint64_t*)v38 = (uint64_t)&g_c42c20;
            *(uint64_t*)(v1 - 0x110) = v42;
            struct s_b52180_9 *v43 = (struct s_b52180_9 *)runtime_mapaccess1_fast32(&g_c5c420, *(uint64_t*)v36, *(uint32_t*)v31) /* arguments inferred */;
            uint64_t v44 = runtime_convTstring(v43->field_0, v43->field_8, v43->field_0) /* arguments inferred */;
            *(uint64_t*)v39 = (uint64_t)&g_c42c20;
            *(uint64_t*)(v1 - 0x100) = v44;
            fmt_Sprintf(&g_d09943, 0x2b, v37, 3, 3) /* arguments inferred */;
            return 0;
        }
        v45 = (*(uint64_t*)(v34 + 0x18) == 0) ? 0 : *(uint64_t*)(*(uint64_t*)(v34 + 0x18));
        *(uint64_t*)v5 = v45;
        uint64_t v46 = v1 - 0x1a0;
        *(uint128_t*)v46 = unknown_xmm15_b5246c;
        uint64_t v47 = v1 - 0x190;
        *(uint128_t*)v47 = unknown_xmm15_b5246c;
        struct s_b52180_7 *v48 = (struct s_b52180_7 *)runtime_mapaccess1_fast32(&g_c5c420, v10, *(uint32_t*)v31) /* arguments inferred */;
        uint64_t v49 = runtime_convTstring(v48->field_0, v48->field_8) /* arguments inferred */;
        *(uint64_t*)v46 = (uint64_t)&g_c42c20;
        *(uint64_t*)(v1 - 0x198) = v49;
        uint64_t v50 = runtime_convT64(*(uint64_t*)v5) /* arguments inferred */;
        *(uint64_t*)v47 = (uint64_t)&g_c42360;
        *(uint64_t*)(v1 - 0x188) = v50;
        v52 = fmt_Sprintf(&g_cd4276, 8, v46, 2, 2, &rbx=v51) /* arguments inferred */;
        v53 = *(uint64_t*)v28;
        v24 = v53 + 1;
        v23 = *(uint64_t*)v27;
        if (v23 < v24) {
            *(uint64_t*)v5 = v51;
            uint64_t v54 = v1 - 0x1b8;
            *(uint64_t*)v54 = v52;
            uint64_t v55;
            v22 = runtime_growslice(&g_c42c20, *(uint64_t*)v26, v53, v23, v24, &rbx=v55, &rcx=v23) /* arguments inferred */;
            v24 = v55 + 1;
            v51 = *(uint64_t*)v5;
            v52 = *(uint64_t*)v54;
            v53 = *(uint64_t*)v28;
        } else {
            v22 = *(uint64_t*)v26;
        }
        uint64_t v56 = v22 + (v53 << 4);
        *(uint64_t*)(v56 + 8) = v51;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrier(v52, v56) /* arguments inferred */;
        } else {
            *(uint64_t*)v56 = v52;
        }
        v25 = *(uint64_t*)v29 + 1;
    }
    uint64_t v57 = tx2_internal_server_terrainWDFYAt(4, v22) /* arguments inferred */;
    uint128_t v58 = __result_xmm0();
    if ((uint8_t)v57 == 0) return 0;
    uint128_t v59 = __x86_float_bits64_subtract__xmm0(mxcsr=v4, xmm0=v58, src=(uint64_t)g_100f410);
    flags_t v60 = __x86_float_bits64_compare_unordered__flags(mxcsr=v4, xmm0=(uint128_t)((uint64_t)v59 & 0x7fffffffffffffff), src=(uint64_t)g_100fc50);
    if (__x86_cond_a(v60)) {
        uint64_t v61 = v1 - 0x1b0;
        *(uint128_t*)v61 = unknown_xmm15_b526e0;
        uint64_t v62 = runtime_convT64(v58) /* arguments inferred */;
        *(uint64_t*)v61 = (uint64_t)&g_c415a0;
        *(uint64_t*)(v1 - 0x1a8) = v62;
        fmt_Sprintf(&g_d0eddc, 0x30, v61, 1, 1) /* arguments inferred */;
        return 0;
    }
    uint64_t v63 = v1 - 0x208;
    *(uint64_t*)v63 = v58;
    tx2_internal_server_terrainInit(v57) /* arguments inferred */;
    int32_t v64 = g_19d7fc0 + 1;
    g_19d7fc0 = v64;
    if (v64 < 0) sync_runtime_SemacquireMutex(&g_19d7fbc, 0, 0) /* arguments inferred */;
    struct s_b52180_10 *v65 = (struct s_b52180_10 *)runtime_mapaccess1_fast32(&g_c5c120, g_197e540, 4) /* arguments inferred */;
    uint64_t v66 = v65->field_8;
    uint64_t v67 = v65->field_0;
    if (v66 == 0) {
        v68 = 0;
        v69 = 0;
    } else {
        uint64_t v70 = v1 - 0x1f8;
        *(uint64_t*)v70 = v66;
        v71 = 0;
        v68 = 0;
        v69 = 0;
        v72 = 0;
        while (true) {
            *(uint64_t*)(v1 - 0x180) = *(uint64_t*)v67;
            *(uint128_t*)(v1 - 0x178) = *(uint128_t*)(v67 + 8);
            uint64_t v73 = v1 - 0x168;
            *(uint128_t*)v73 = *(uint128_t*)(v67 + 0x18);
            struct s_b52180_11 *v74 = (struct s_b52180_11 *)*(uint64_t*)v73;
            if (*(uint64_t*)(v1 - 0x160) == 3 && v74->field_0 == 0x706e && v74->field_2 == 0x63) {
                uint64_t v75 = v1 - 0x218;
                *(uint64_t*)v75 = v69;
                uint64_t v76 = v1 - 0x1c8;
                *(uint64_t*)v76 = (uint64_t)v68;
                uint64_t v77 = v1 - 0x210;
                *(uint64_t*)v77 = v71;
                *(uint64_t*)v5 = v72;
                uint64_t v78 = v1 - 0x1c0;
                *(uint64_t*)v78 = v67;
                uint8_t v79 = tx2_internal_server_terrainWDFYAt(4) /* arguments inferred */;
                uint128_t v80 = __result_xmm0();
                if (v79 == 0) {
                    v71 = *(uint64_t*)v77;
                    v69 = *(uint64_t*)v75;
                    v68 = *(uint64_t **)v76;
                } else {
                    v81 = *(uint64_t*)v75;
                    v69 = v81 + 1;
                    v82 = __x86_float_bits64_subtract__xmm0(mxcsr=v4, xmm0=v80, src=*(uint64_t*)(v6 + 0x108));
                    v71 = *(uint64_t*)v77;
                    if (v71 < v69) {
                        uint64_t v83 = v1 - 0x238;
                        *(uint64_t*)v83 = v82;
                        uint64_t v84;
                        v68 = (uint64_t *)runtime_growslice(&g_c415a0, *(uint64_t*)v76, v81, v71, v69, &rbx=v84, &rcx=v71) /* arguments inferred */;
                        v69 = v84 + 1;
                        v82 = (uint128_t)*(uint64_t*)v83;
                        v81 = *(uint64_t*)v75;
                    } else {
                        v68 = *(uint64_t **)v76;
                    }
                    v68[v81] = v82 & 0x7fffffffffffffff;
                }
                v66 = *(uint64_t*)v70;
                v67 = *(uint64_t*)v78;
                v72 = *(uint64_t*)v5;
            }
            v72 = v72 + 1;
            if ((int64_t)v66 <= (int64_t)v72) break;
            v67 = v67 + 0x28;
        }
    }
    uint64_t v85 = v1 - 0x218;
    *(uint64_t*)v85 = v69;
    uint32_t v86 = g_19d7fc0;
    g_19d7fc0 = v86 - 1;
    uint32_t v87 = v86 - 1;
    if ((int32_t)v87 < 0) {
        uint64_t v88 = v1 - 0x1c8;
        *(uint64_t*)v88 = (uint64_t)v68;
        sync___RWMutex__rUnlockSlow(&g_19d7fb0, v87, v68) /* arguments inferred */;
        v69 = *(uint64_t*)v85;
        v68 = *(uint64_t **)v88;
    }
    if ((int64_t)v69 < 0x14) {
        uint64_t v89 = v1 - 0x1b0;
        *(uint128_t*)v89 = unknown_xmm15_b52760;
        uint64_t v90 = runtime_convT64(v69) /* arguments inferred */;
        *(uint64_t*)v89 = (uint64_t)&g_c42360;
        *(uint64_t*)(v1 - 0x1a8) = v90;
        fmt_Sprintf(&g_d0b8d1, 0x2d, v89, 1, 1) /* arguments inferred */;
        return 0;
    }
    uint64_t v91 = 1;
    while ((int64_t)v91 < (int64_t)v69) {
        v92 = v91;
        while ((int64_t)v92 > 0) {
            uint64_t *v93 = v68 + v92;
            uint64_t v94 = *v93;
            flags_t v95 = __x86_float_bits64_compare_unordered__flags(mxcsr=v4, xmm1=(uint128_t)v93[-1], src=(uint64_t)v94);
            if (!__x86_cond_a(v95)) break;
            *v93 = v93[-1];
            v93[-1] = v94;
            v92 = v92 - 1;
        }
        v91 = v91 + 1;
    }
    uint64_t v96 = v69 >> 1;
    if (v69 <= v96) {
        runtime_panicIndex(v96) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v97 = v68[v96];
    flags_t v98 = __x86_float_bits64_compare_unordered__flags(mxcsr=v4, xmm0=(uint128_t)v97, src=(uint64_t)g_100f168);
    if (__x86_cond_be(v98)) {
        uint64_t v99 = v1 - 0x230;
        *(uint64_t*)v99 = v97;
        uint64_t v100 = strings_Join(*(uint64_t*)v26, *(uint64_t*)v28, *(uint64_t*)v27, &g_100fd20, 1) /* arguments inferred */;
        uint64_t v101 = v1 - 0xf8;
        *(uint128_t*)v101 = unknown_xmm15_b52985;
        uint64_t v102 = v1 - 0xe8;
        *(uint128_t*)v102 = unknown_xmm15_b52985;
        uint64_t v103 = v1 - 0xd8;
        *(uint128_t*)v103 = unknown_xmm15_b52985;
        *(uint128_t*)v13 = unknown_xmm15_b52985;
        uint64_t v104 = runtime_convTstring(v100) /* arguments inferred */;
        *(uint64_t*)v101 = (uint64_t)&g_c42c20;
        *(uint64_t*)(v1 - 0xf0) = v104;
        uint64_t v105 = runtime_convT64(*(uint64_t*)v63) /* arguments inferred */;
        *(uint64_t*)v102 = (uint64_t)&g_c415a0;
        *(uint64_t*)(v1 - 0xe0) = v105;
        uint64_t v106 = runtime_convT64(*(uint64_t*)v85) /* arguments inferred */;
        *(uint64_t*)v103 = (uint64_t)&g_c42360;
        *(uint64_t*)(v1 - 0xd0) = v106;
        uint64_t v107 = runtime_convT64(*(uint64_t*)v99) /* arguments inferred */;
        *(uint64_t*)v13 = (uint64_t)&g_c415a0;
        *(uint64_t*)(v1 - 0xc0) = v107;
        fmt_Sprintf(&g_d167ce, 0x39, v101, 4, 4) /* arguments inferred */;
        return 1;
    }
    uint64_t v108 = v1 - 0x1b0;
    *(uint128_t*)v108 = unknown_xmm15_b52760;
    uint64_t v109 = runtime_convT64(v97) /* arguments inferred */;
    *(uint64_t*)v108 = (uint64_t)&g_c415a0;
    *(uint64_t*)(v1 - 0x1a8) = v109;
    fmt_Sprintf(&g_d0a857, 0x2c, v108, 1, 1) /* arguments inferred */;
    return 0;
}
