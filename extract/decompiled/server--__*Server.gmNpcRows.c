// assumes: go_internal_amd64 at 20 calls with inferred arguments
uint64_t tx2_internal_server___Server__gmNpcRows(uint64_t rax, uint64_t rbx) {
    extern uint32_t g_19d7cc0;
    extern uint64_t g_100f1e0, g_100f680, g_100f488, g_197e348, g_100f430;
    uint32_t v62, v115;
    uint64_t v7, v13, v24, v26, v27, v51, v53, v63, v79, v80, v84, v94, v95, v99, v118, v120;
    uint128_t v71;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    uint64_t v6 = mxcsr;
    while (true) {
        v7 = v1 - 0x3b0;
        if (v7 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v5;
        *(uint32_t*)(v1 + 0x10) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_a156ae + 8);
        v4 = *(uint32_t*)(unknown_rsp_a156ae + 0x10);
        v1 = unknown_rsp_a156ae;
        v2 = unknown_r14_a156ae;
        v3 = unknown_rbp_a156ae;
        v6 = unknown_mxcsr_a156ae;
    }
    uint64_t v8 = v1 - 8;
    *(uint64_t*)v8 = v3;
    uint64_t v9 = v1 + 0x10;
    *(uint32_t*)v9 = v4;
    uint64_t v10;
    uint64_t v11 = tx2_internal_guidenpc_Spaces(v5, v4, &rbx=v10) /* arguments inferred */;
    if (v10 != 0) return 0;
    uint64_t v12 = v1 - 0x348;
    *(uint64_t*)v12 = v11;
    v13 = (v11 == 0) ? 0 : *(uint64_t*)v11;
    uint64_t v14 = v1 - 0x3d0;
    *(uint64_t*)v14 = v13;
    uint64_t v15 = runtime_makeslice(&g_c42e20, 0, v13) /* arguments inferred */;
    uint64_t v16 = v1 - 0x318;
    *(uint64_t*)v16 = v15;
    uint64_t v17 = v1 - 0x260;
    uint64_t v18 = v1 - 0x280;
    uint64_t v19 = v1 - 0x440;
    *(uint64_t*)v19 = v8;
    sub_46562b(v15) /* arguments inferred */;
    uint64_t v20 = *(uint64_t*)v19;
    runtime_mapiterinit(&g_c5bfa0, *(uint64_t*)v12, v17) /* arguments inferred */;
    uint64_t v21 = *(uint64_t*)v14;
    uint64_t v22 = *(uint64_t*)v16;
    uint64_t v23 = 0;
    while (true) {
        v24 = v1 - 0x3d8;
        *(uint64_t*)v24 = v23;
        if (*(uint64_t*)v17 == 0) break;
        uint32_t v25 = *(uint32_t*)(*(uint64_t*)v17);
        v26 = v25;
        v27 = v23 + 1;
        if (v21 < v27) {
            uint64_t v28 = v1 - 0x3e4;
            *(uint32_t*)v28 = v25;
            uint64_t v29;
            v22 = runtime_growslice(&g_c42e20, v22, v23, v21, v27, v26, &rbx=v29, &rcx=v21) /* arguments inferred */;
            v27 = v29 + 1;
            v26 = *(uint32_t*)v28;
            v23 = *(uint64_t*)v24;
        }
        uint64_t v30 = v1 - 0x358;
        *(uint64_t*)v30 = v22;
        *(uint64_t*)v24 = v27;
        *(uint64_t*)v14 = v21;
        *(uint32_t*)(v22 + v23 * 4) = v26;
        runtime_mapiternext(v17) /* arguments inferred */;
        v23 = *(uint64_t*)v24;
        v21 = *(uint64_t*)v14;
        v22 = *(uint64_t*)v30;
    }
    uint64_t v31 = v1 - 0x368;
    *(uint64_t*)v31 = v21;
    uint64_t v32 = v1 - 0x320;
    *(uint64_t*)v32 = v22;
    uint64_t v33 = runtime_convTslice(v22, v23, v21) /* arguments inferred */;
    uint64_t v34 = v1 - 0x310;
    *(uint128_t*)v34 = unknown_xmm15_a14ea0;
    uint64_t v35 = v1 - 0x300;
    *(uint128_t*)v35 = unknown_xmm15_a14ea0;
    *(uint64_t*)v34 = (uint64_t)tx2_internal_server___Server__gmNpcRows_func1 /* 0xa156e0 */;
    *(uint64_t*)(v1 - 0x308) = *(uint64_t*)v32;
    *(uint64_t*)v35 = *(uint64_t*)v24;
    *(uint64_t*)(v1 - 0x2f8) = *(uint64_t*)v31;
    uint64_t v36;
    uint64_t v37;
    sort_Slice(&g_c40100, v33, v34, *(uint64_t*)v31, *(uint64_t*)v24, &rdi=v36, &rsi=v37) /* arguments inferred */;
    uint64_t v38 = runtime_makeslice(&g_cbdd60, 0, 0x200, /*?*/ v36, /*?*/ v37) /* arguments inferred */;
    uint64_t v39 = *(uint64_t*)v24;
    uint32_t *v40 = *(uint32_t **)v32;
    uint32_t v41 = *(uint32_t*)v9;
    uint64_t v42 = 0;
    uint64_t v43 = 0x200;
    uint64_t v44 = 0;
    while ((int64_t)v42 < (int64_t)v39) {
        *(uint64_t*)v7 = v43;
        *(uint64_t*)v31 = v42;
        uint64_t v45 = v1 - 0x3b8;
        *(uint64_t*)v45 = v44;
        uint64_t v46 = v1 - 0x340;
        *(uint64_t*)v46 = v38;
        uint32_t v47 = v40[v42];
        uint32_t v48 = v41;
        if (v48 == 0 || v48 == v47) {
            uint64_t v49 = v1 - 0x3e8;
            *(uint32_t*)v49 = v47;
            uint64_t v50;
            v51 = tx2_internal_guidenpc_OfSpace(v47, v39, v42, &rbx=v50) /* arguments inferred */;
            if (v50 == 0) {
                v43 = *(uint64_t*)v7;
                v44 = *(uint64_t*)v45;
                v38 = *(uint64_t*)v46;
            } else {
                uint64_t v52 = v1 - 0x370;
                *(uint64_t*)v52 = v50;
                v43 = *(uint64_t*)v7;
                v44 = *(uint64_t*)v45;
                v38 = *(uint64_t*)v46;
                v53 = 0;
                while (true) {
                    uint64_t v54 = v1 - 0x108;
                    *(uint64_t*)v19 = v20;
                    uint64_t v55 = sub_465900(v51) /* arguments inferred */;
                    uint64_t v56 = *(uint64_t*)v19;
                    uint64_t v57 = *(uint64_t*)v54;
                    uint64_t v58 = v1 - 0xc8;
                    uint64_t v59 = *(uint64_t*)v58;
                    uint64_t v60 = v1 - 0xc0;
                    int64_t v61 = *(uint64_t*)v60;
                    v62 = 0x811c9dc5;
                    v63 = 0;
                    while ((int64_t)v63 < v61) {
                        v62 = (v62 ^ *(uint8_t*)(v59 + v63)) * 0x1000193;
                        v63 = v63 + 1;
                    }
                    uint64_t v64 = v1 - 0x378;
                    *(uint64_t*)v64 = v53;
                    uint64_t v65 = v1 - 0x328;
                    *(uint64_t*)v65 = v55;
                    uint64_t v66 = v1 - 0x3c0;
                    *(uint64_t*)v66 = v57;
                    uint64_t v67 = v1 - 0x3ec;
                    *(uint32_t*)v67 = v62;
                    *(uint64_t*)v7 = v43;
                    uint64_t v68 = v1 - 0x380;
                    *(uint64_t*)v68 = v44;
                    uint64_t v69 = v1 - 0x330;
                    *(uint64_t*)v69 = v38;
                    uint8_t v70 = tx2_internal_guidenpc_DirOf(v57) /* arguments inferred */;
                    v71 = __result_xmm0();
                    uint32_t v72 = (*(uint32_t*)v67 ^ *(uint64_t*)v66) * 0x1000193;
                    uint128_t v73 = __x86_float_bits64_integer_bits64_from_signed__xmm1(mxcsr=v6, xmm1=0, src=(uint64_t)(v72 - (uint32_t)(((uint64_t)v72 * 0x91a2b3c5) >> 0x2b) * 0xe10));
                    uint128_t v74 = (uint128_t)g_100f1e0;
                    uint128_t v75 = __x86_float_bits64_multiply__xmm1(mxcsr=v6, xmm1=v73, src=(uint64_t)v74);
                    uint128_t v76 = __x86_float_bits64_divide__xmm1(mxcsr=v6, xmm1=v75, src=(uint64_t)g_100f680);
                    uint128_t v77 = __x86_float_bits64_multiply__xmm1(mxcsr=v6, xmm1=v76, src=(uint64_t)g_100f488);
                    uint128_t v78 = __x86_float_bits64_divide__xmm1(mxcsr=v6, xmm1=v77, src=(uint64_t)v74);
                    if (v70 == 0) {
                        v79 = 6;
                        v80 = (uint64_t)&g_cd2f8d;
                        v71 = v78;
                    } else {
                        v79 = 2;
                        v80 = (uint64_t)&g_cd07e4;
                    }
                    uint64_t v81 = v1 - 0x3a0;
                    *(uint64_t*)v81 = v71;
                    uint64_t v82 = v1 - 0x3c8;
                    *(uint64_t*)v82 = v79;
                    uint64_t v83 = v1 - 0x350;
                    *(uint64_t*)v83 = v80;
                    v84 = 1;
                    while (true) {
                        uint64_t v85 = v1 - 0x3a8;
                        *(uint64_t*)v85 = v84;
                        uint64_t v86 = v1 - 0x2a8;
                        *(uint128_t*)v86 = unknown_xmm15_a150ab;
                        uint64_t v87 = v1 - 0x2a0;
                        *(uint128_t*)v87 = unknown_xmm15_a150ab;
                        uint64_t v88 = v1 - 0x290;
                        *(uint128_t*)v88 = unknown_xmm15_a150ab;
                        *(uint128_t*)v18 = unknown_xmm15_a150ab;
                        uint64_t v89 = v1 - 0x270;
                        *(uint128_t*)v89 = unknown_xmm15_a150ab;
                        uint8_t v90;
                        uint64_t v91 = runtime_mapaccess2_fast64(&g_c590c0, g_197e348, v84, &rbx=v90) /* arguments inferred */;
                        *(uint64_t*)v86 = *(uint64_t*)v91;
                        *(uint128_t*)v87 = *(uint128_t*)(v91 + 8);
                        *(uint128_t*)v88 = *(uint128_t*)(v91 + 0x18);
                        *(uint128_t*)v18 = *(uint128_t*)(v91 + 0x28);
                        *(uint128_t*)v89 = *(uint128_t*)(v91 + 0x38);
                        *(uint64_t*)(v1 - 0x2f0) = *(uint64_t*)v86;
                        *(uint128_t*)(v1 - 0x2e8) = *(uint128_t*)v87;
                        uint64_t v92 = v1 - 0x2d8;
                        *(uint128_t*)v92 = *(uint128_t*)v88;
                        *(uint128_t*)(v1 - 0x2c8) = *(uint128_t*)v18;
                        uint64_t v93 = v1 - 0x2b8;
                        *(uint128_t*)v93 = *(uint128_t*)v89;
                        if (v90 == 0) {
                            v94 = 9;
                            v95 = (uint64_t)&g_cd5fcc;
                            break;
                        }
                        if ((uint32_t)*(uint64_t*)v93 == *(uint32_t*)v49) {
                            v95 = *(uint64_t*)(v1 - 0x2e0);
                            v94 = *(uint64_t*)v92;
                            break;
                        }
                        v84 = *(uint64_t*)v85 + 1;
                    }
                    uint64_t v96 = v1 - 0x3e0;
                    *(uint64_t*)v96 = v94;
                    uint64_t v97 = v1 - 0x360;
                    *(uint64_t*)v97 = v95;
                    uint128_t v98 = __x86_float_bits64_multiply__xmm0(mxcsr=v6, xmm0=(uint128_t)*(uint64_t*)v81, src=(uint64_t)g_100f430);
                    v99 = v98;
                    uint64_t v100 = (uint32_t)(v99 >> 0x34) & 0x7ff;
                    if (v100 >= 0x3ff) {
                        if (v100 < 0x433) {
                            uint64_t v101 = 0 - (uint64_t)(v100 - 0x3ff < 0x40);
                            uint64_t v102 = (uint8_t)(v100 + 1);
                            v99 = ((v101 & (0xfffffffffffffull >> (v102 & 0x3f))) ^ 0xffffffffffffffff) & (v99 + ((0x8000000000000ull >> (v102 & 0x3f)) & v101));
                        }
                    } else {
                        uint64_t v103 = v99 & 0x8000000000000000;
                        v99 = v100 == 0x3fe ? v103 | 0x3ff0000000000000 : v103;
                    }
                    uint64_t v104 = v1 - 0x398;
                    *(uint64_t*)v104 = v99;
                    uint8_t v105;
                    tx2_internal_guidenpc_OverrideOf(*(uint64_t*)v54, v94, &r9=v105) /* arguments inferred */;
                    uint64_t v106 = v1 - 0x3ed;
                    *(uint8_t*)v106 = v105;
                    uint64_t v107 = v1 - 0x78;
                    uint64_t v108 = v1 - 0x70;
                    uint64_t v110;
                    uint64_t v111;
                    uint64_t v109 = tx2_internal_guidenpc_FamilyCapsOf(*(uint64_t*)v107, *(uint64_t*)v108, &rcx=v110, &rdi=v111) /* arguments inferred */;
                    uint64_t v112 = v1 - 0x200;
                    *(uint128_t*)v112 = unknown_xmm15_a15242;
                    *(uint64_t*)v19 = v56;
                    uint8_t v113;
                    uint8_t v114 = sub_4655f8(v109, &rbx=v113) /* arguments inferred */;
                    v20 = *(uint64_t*)v19;
                    *(uint64_t*)v112 = *(uint64_t*)v54;
                    v115 = *(uint32_t*)v49;
                    *(uint32_t*)(v1 - 0x1f8) = *(uint32_t*)v49;
                    *(uint64_t*)(v1 - 0x1f0) = *(uint64_t*)v97;
                    *(uint64_t*)(v1 - 0x1e8) = *(uint64_t*)v96;
                    *(uint64_t*)(v1 - 0x1e0) = *(uint64_t*)(v1 - 0xe0);
                    *(uint64_t*)(v1 - 0x1d8) = *(uint64_t*)(v1 - 0xd8);
                    *(uint64_t*)(v1 - 0x1d0) = *(uint64_t*)(v1 - 0xf0);
                    *(uint64_t*)(v1 - 0x1c8) = *(uint64_t*)(v1 - 0xe8);
                    *(uint64_t*)(v1 - 0x1c0) = *(uint64_t*)(v1 - 0x100);
                    *(uint64_t*)(v1 - 0x1b8) = *(uint64_t*)(v1 - 0xf8);
                    *(uint64_t*)(v1 - 0x1b0) = *(uint64_t*)v58;
                    *(uint64_t*)(v1 - 0x1a8) = *(uint64_t*)v60;
                    *(uint64_t*)(v1 - 0x1a0) = *(uint64_t*)v107;
                    *(uint64_t*)(v1 - 0x198) = *(uint64_t*)v108;
                    *(uint64_t*)(v1 - 0x190) = *(uint64_t*)(v1 - 0x98);
                    *(uint64_t*)(v1 - 0x188) = *(uint64_t*)(v1 - 0x90);
                    *(uint64_t*)(v1 - 0x180) = *(uint64_t*)(v1 - 0x88);
                    *(uint64_t*)(v1 - 0x178) = *(uint64_t*)(v1 - 0x80);
                    uint64_t v116 = *(uint64_t*)(v1 - 0x58);
                    *(uint64_t*)(v1 - 0x170) = v116;
                    *(uint64_t*)(v1 - 0x168) = *(uint64_t*)(v1 - 0x50);
                    *(uint64_t*)(v1 - 0x160) = *(uint64_t*)(v1 - 0x20);
                    *(uint64_t*)(v1 - 0x158) = *(uint64_t*)(v1 - 0x18);
                    *(uint64_t*)(v1 - 0x150) = *(uint64_t*)(v1 - 0x10);
                    uint128_t v117 = __x86_float_bits64_divide__xmm0(mxcsr=v6, xmm0=(uint128_t)*(uint64_t*)v104, src=(uint64_t)g_100f430);
                    *(uint64_t*)(v1 - 0x148) = v117;
                    *(uint64_t*)(v1 - 0x140) = *(uint64_t*)v83;
                    *(uint64_t*)(v1 - 0x138) = *(uint64_t*)v82;
                    *(uint8_t*)(v1 - 0x130) = *(uint8_t*)v106;
                    *(uint8_t*)(v1 - 0x128) = v114;
                    *(uint8_t*)(v1 - 0x127) = v113;
                    *(uint64_t*)(v1 - 0x120) = v110;
                    *(uint64_t*)(v1 - 0x118) = v111;
                    v118 = *(uint64_t*)v68;
                    v44 = v118 + 1;
                    v43 = *(uint64_t*)v7;
                    if (v43 < v44) {
                        uint64_t v119;
                        v120 = runtime_growslice(&g_cbdd60, *(uint64_t*)v69, v118, v43, v44, v116, &rbx=v119, &rcx=v43) /* arguments inferred */;
                        v44 = v119 + 1;
                        v115 = *(uint32_t*)v49;
                        v118 = *(uint64_t*)v68;
                    } else {
                        v120 = *(uint64_t*)v69;
                    }
                    uint64_t v121 = v120 + v118 * 0xf8;
                    if (g_19d7cc0 != 0) {
                        uint64_t v122 = v1 - 0x338;
                        *(uint64_t*)v122 = v120;
                        uint64_t v123 = v1 - 0x388;
                        *(uint64_t*)v123 = v44;
                        uint64_t v124 = v1 - 0x390;
                        *(uint64_t*)v124 = v43;
                        runtime_typedmemmove(&g_cbdd60, v121, v112) /* arguments inferred */;
                        v38 = *(uint64_t*)v122;
                        v43 = *(uint64_t*)v124;
                        v44 = *(uint64_t*)v123;
                    } else {
                        *(uint64_t*)v121 = *(uint64_t*)v112;
                        *(uint64_t*)v19 = v20;
                        v38 = sub_46590e(v120, v115) /* arguments inferred */;
                        v20 = *(uint64_t*)v19;
                    }
                    v53 = *(uint64_t*)v64 + 1;
                    if ((int64_t)*(uint64_t*)v52 <= (int64_t)v53) break;
                    v51 = *(uint64_t*)v65 + 0x100;
                }
            }
            v39 = *(uint64_t*)v24;
            v41 = *(uint32_t*)v9;
            v42 = *(uint64_t*)v31;
            v40 = *(uint32_t **)v32;
        }
        v42 = v42 + 1;
    }
    return v38;
}
