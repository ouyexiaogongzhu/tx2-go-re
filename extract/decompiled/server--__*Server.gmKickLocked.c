struct s_a13240_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_a13240_2 {
    uint8_t pad_0[0x48];
    uint64_t field_48;
    uint64_t field_50;
    uint8_t pad_58[0x60];
    uint64_t field_b8;
    uint8_t pad_c0[0x10];
    uint64_t field_d0;
};
// assumes: go_internal_amd64 at 21 calls with inferred arguments
uint64_t tx2_internal_server___Server__gmKickLocked(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    extern uint32_t g_19d7cc0;
    uint64_t v8, v32, v33, v34, v35, v36, v51, v52, v53, v54, v65, v67, v71, v72;
    struct s_a13240_2 *v63;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rcx;
    uint64_t v5 = rax;
    uint64_t v6 = rbx;
    uint64_t v7 = rdi;
    while (true) {
        v8 = v1 - 0x1f8;
        if (v8 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v6;
        *(uint64_t*)(v1 + 0x18) = v4;
        *(uint64_t*)(v1 + 0x20) = v7;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_a13984 + 8);
        v6 = *(uint64_t*)(unknown_rsp_a13984 + 0x10);
        v4 = *(uint64_t*)(unknown_rsp_a13984 + 0x18);
        v7 = *(uint64_t*)(unknown_rsp_a13984 + 0x20);
        v1 = unknown_rsp_a13984;
        v2 = unknown_r14_a13984;
        v3 = unknown_rbp_a13984;
    }
    uint64_t v9 = v1 - 8;
    *(uint64_t*)v9 = v3;
    uint64_t v10 = v1 + 0x18;
    *(uint64_t*)v10 = v4;
    if (v5 == 0 || v6 == 0) return 0;
    uint64_t v11 = v1 + 0x10;
    *(uint64_t*)v11 = v6;
    uint64_t v12 = v1 + 0x20;
    *(uint64_t*)v12 = v7;
    uint64_t v13 = v1 + 8;
    *(uint64_t*)v13 = v5;
    *(uint64_t*)v10 = v4;
    uint64_t v14 = runtime_makeslice(&g_ca1660, 0, 8, v7) /* arguments inferred */;
    uint64_t v15 = v1 - 0x128;
    *(uint64_t*)v15 = v14;
    uint64_t v16 = v1 - 0x120;
    *(uint64_t*)v16 = 0;
    uint64_t v17 = v1 - 0x118;
    *(uint64_t*)v17 = 8;
    *(uint128_t*)v8 = unknown_xmm15_a132b7;
    *(uint128_t*)(v1 - 0x1e8) = unknown_xmm15_a132b7;
    *(uint128_t*)(v1 - 0x1d8) = unknown_xmm15_a132b7;
    *(uint128_t*)(v1 - 0x1c8) = unknown_xmm15_a132b7;
    uint64_t v18 = v1 - 0x110;
    *(uint128_t*)v18 = unknown_xmm15_a132b7;
    uint64_t v19 = v1 - 0x100;
    *(uint128_t*)v19 = unknown_xmm15_a132b7;
    *(uint128_t*)(v1 - 0xf0) = unknown_xmm15_a132b7;
    uint64_t v20 = v1 - 0x1b8;
    *(uint128_t*)v20 = unknown_xmm15_a132b7;
    uint64_t v21 = v1 - 0x288;
    *(uint64_t*)v21 = v9;
    uint64_t v22 = sub_465630(v14) /* arguments inferred */;
    *(uint64_t*)v19 = v20;
    uint64_t v23 = *(uint64_t*)v21;
    uint64_t v24 = runtime_fastrand(v22) /* arguments inferred */;
    *(uint32_t*)(v1 - 0x104) = v24;
    uint64_t v25 = v1 - 0xa8;
    *(uint128_t*)v25 = unknown_xmm15_a13363;
    *(uint128_t*)(v1 - 0x98) = unknown_xmm15_a13363;
    *(uint128_t*)(v1 - 0x88) = unknown_xmm15_a13363;
    *(uint128_t*)(v1 - 0x78) = unknown_xmm15_a13363;
    uint64_t v26 = v1 - 0x68;
    uint64_t v27 = *(uint64_t*)(*(uint64_t*)v13 + 0xa8);
    *(uint64_t*)v21 = v23;
    sub_46562b(v24, v27) /* arguments inferred */;
    runtime_mapiterinit(&g_c59f60) /* arguments inferred */;
    uint64_t v28 = 8;
    uint64_t v29 = 0;
    uint64_t v30 = 0;
    uint64_t v31 = 8;
    while (true) {
        v32 = v1 - 0x210;
        *(uint64_t*)v32 = v28;
        v33 = v1 - 0x218;
        *(uint64_t*)v33 = v29;
        v34 = v1 - 0x140;
        *(uint64_t*)v34 = v8;
        v35 = v1 - 0x238;
        *(uint64_t*)v35 = v30;
        v36 = v1 - 0x160;
        *(uint64_t*)v36 = v25;
        struct s_a13240_1 *v37 = (struct s_a13240_1 *)*(uint64_t*)v26;
        if (v37 == 0) break;
        uint64_t v38 = *(uint64_t*)(*(uint64_t*)(v1 - 0x60));
        uint64_t v39 = v37->field_0;
        uint64_t v40 = v37->field_8;
        if (v38 != 0 && *(uint8_t*)(v38 + 0xd8) == 0 && (int64_t)*(uint64_t*)(v38 + 0xd0) > 0) {
            uint64_t v41 = v1 - 0x148;
            *(uint64_t*)v41 = v38;
            uint64_t v42 = v1 - 0x228;
            *(uint64_t*)v42 = v40;
            uint64_t v43 = v1 - 0x230;
            *(uint64_t*)v43 = v31;
            uint64_t v44 = v1 - 0x158;
            *(uint64_t*)v44 = v39;
            uint64_t v45 = *(uint64_t*)(*(uint64_t*)v11);
            uint64_t v47;
            uint64_t v48;
            uint64_t v49;
            uint64_t v50;
            uint8_t v46 = ((uint64_t (*)())v45)(v38, v30, v45, v25, v31, v38, v39, v40, v37, &r8=v47, &r9=v48, &r10=v49, &r11=v50) /* arguments inferred */;
            if (v46 == 0) {
                v29 = *(uint64_t*)v33;
                v28 = *(uint64_t*)v32;
                v8 = *(uint64_t*)v34;
                v31 = *(uint64_t*)v43;
                v30 = *(uint64_t*)v35;
                v25 = *(uint64_t*)v36;
            } else {
                v51 = *(uint64_t*)v35;
                v52 = v51 + 1;
                v53 = *(uint64_t*)v43;
                if (v53 < v52) {
                    uint64_t v55;
                    v54 = runtime_growslice(&g_c94560, *(uint64_t*)v36, v51, v53, v52, /*?*/ v47, /*?*/ v48, /*?*/ v49, /*?*/ v50, &rbx=v55, &rcx=v53) /* arguments inferred */;
                    v52 = v55 + 1;
                    v51 = *(uint64_t*)v35;
                } else {
                    v54 = *(uint64_t*)v36;
                }
                *(uint64_t*)v36 = v54;
                *(uint64_t*)v35 = v52;
                uint64_t v56 = v1 - 0x200;
                *(uint64_t*)v56 = v53;
                uint64_t v57 = v54 + v51 * 8;
                if (g_19d7cc0 != 0) {
                    runtime_gcWriteBarrierR8(v54) /* arguments inferred */;
                } else {
                    *(uint64_t*)v57 = *(uint64_t*)v41;
                }
                uint8_t v58 = tx2_internal_server___Server__worldHas(*(uint64_t*)v13, *(uint64_t*)v44, *(uint64_t*)v42) /* arguments inferred */;
                uint64_t v59 = v1 - 0xe0;
                *(uint128_t*)v59 = unknown_xmm15_a135a7;
                uint64_t v60 = v1 - 0xd8;
                *(uint128_t*)v60 = unknown_xmm15_a135a7;
                uint64_t v61 = v1 - 0xc8;
                *(uint128_t*)v61 = unknown_xmm15_a135a7;
                uint64_t v62 = v1 - 0xb8;
                *(uint128_t*)v62 = unknown_xmm15_a135a7;
                v63 = (struct s_a13240_2 *)*(uint64_t*)v41;
                uint64_t v64 = v63->field_50;
                *(uint64_t*)v59 = v63->field_48;
                *(uint64_t*)v60 = v64;
                *(uint64_t*)(v1 - 0xd0) = v63->field_d0;
                *(uint64_t*)v61 = v63->field_b8;
                *(uint8_t*)(v1 - 0xc0) = v58;
                *(uint64_t*)v62 = *(uint64_t*)v44;
                *(uint64_t*)(v1 - 0xb0) = *(uint64_t*)v42;
                v65 = *(uint64_t*)v16;
                uint64_t v66 = v65 + 1;
                v67 = *(uint64_t*)v15;
                if (*(uint64_t*)v17 < v66) {
                    uint64_t v68;
                    v67 = runtime_growslice(&g_ca1660, v67, v65, *(uint64_t*)v17, v66, &rbx=v65, &rcx=v68) /* arguments inferred */;
                    *(uint64_t*)v17 = v68;
                    *(uint64_t*)v15 = v67;
                    v63 = (struct s_a13240_2 *)*(uint64_t*)v41;
                }
                *(uint64_t*)v16 = v65 + 1;
                uint64_t v69 = v65 * 0x38;
                uint64_t v70 = v67 + v69;
                if (g_19d7cc0 != 0) {
                    runtime_typedmemmove(&g_ca1660, v70, v59, v70, v69) /* arguments inferred */;
                    v63 = (struct s_a13240_2 *)*(uint64_t*)v41;
                } else {
                    *(uint64_t*)v70 = *(uint64_t*)v59;
                    *(uint128_t*)(v70 + 8) = *(uint128_t*)v60;
                    *(uint128_t*)(v70 + 0x18) = *(uint128_t*)v61;
                    *(uint128_t*)(v70 + 0x28) = *(uint128_t*)v62;
                }
                if (*(uint8_t*)runtime_mapaccess1_fast64(&g_c582e0, v18, v63->field_d0) /* arguments inferred */ == 0) {
                    *(uint8_t*)runtime_mapassign_fast64(&g_c582e0, v18, *(uint64_t*)(*(uint64_t*)v41 + 0xd0)) /* arguments inferred */ = 1;
                    v71 = *(uint64_t*)v33;
                    v29 = v71 + 1;
                    v72 = *(uint64_t*)(*(uint64_t*)v41 + 0xd0);
                    v28 = *(uint64_t*)v32;
                    if (v28 < v29) {
                        uint64_t v73 = v1 - 0x208;
                        *(uint64_t*)v73 = v72;
                        uint64_t v74;
                        v8 = runtime_growslice(&g_c42420, *(uint64_t*)v34, v71, v28, v29, &rbx=v74, &rcx=v28) /* arguments inferred */;
                        v29 = v74 + 1;
                        v72 = *(uint64_t*)v73;
                        v71 = *(uint64_t*)v33;
                    } else {
                        v8 = *(uint64_t*)v34;
                    }
                    *(uint64_t*)(v8 + v71 * 8) = v72;
                } else {
                    v28 = *(uint64_t*)v32;
                    v29 = *(uint64_t*)v33;
                    v8 = *(uint64_t*)v34;
                }
                v30 = *(uint64_t*)v35;
                v25 = *(uint64_t*)v36;
                v31 = *(uint64_t*)v56;
            }
        }
        uint64_t v75 = v1 - 0x200;
        *(uint64_t*)v75 = v31;
        *(uint64_t*)v35 = v30;
        *(uint64_t*)v36 = v25;
        *(uint64_t*)v34 = v8;
        *(uint64_t*)v33 = v29;
        *(uint64_t*)v32 = v28;
        runtime_mapiternext(v26, v30) /* arguments inferred */;
        v29 = *(uint64_t*)v33;
        v28 = *(uint64_t*)v32;
        v8 = *(uint64_t*)v34;
        v30 = *(uint64_t*)v35;
        v31 = *(uint64_t*)v75;
        v25 = *(uint64_t*)v36;
    }
    if (v29 == 0) return 0;
    uint64_t v76 = 0;
    while ((int64_t)v30 > (int64_t)v76) {
        uint64_t v77 = v1 - 0x200;
        *(uint64_t*)v77 = v76;
        uint64_t *v78 = *(uint64_t **)(v25 + v76 * 8);
        uint64_t v79 = v1 - 0x150;
        *(uint64_t*)v79 = (uint64_t)v78;
        uint64_t v80;
        uint64_t v81;
        uint64_t v83;
        uint64_t v82;
        tx2_internal_server___Server__teamForget(*(uint64_t*)v13, v78, v78[9], v78[0xa], *(uint64_t*)v10, *(uint64_t*)v12, &rcx=v80, &rdi=v81, &rsi=v83, &r8=v82) /* arguments inferred */;
        tx2_internal_server___Server__sendAccountDisconnectLocked(*(uint64_t*)v13, *(uint64_t*)v79, /*?*/ v80, /*?*/ v81, /*?*/ v83, /*?*/ v82) /* arguments inferred */;
        v76 = *(uint64_t*)v77 + 1;
        v29 = *(uint64_t*)v33;
        v28 = *(uint64_t*)v32;
        v8 = *(uint64_t*)v34;
        v30 = *(uint64_t*)v35;
        v25 = *(uint64_t*)v36;
    }
    uint64_t v84;
    tx2_internal_server___Server__kickCharsLocked(*(uint64_t*)v13, v8, v29, v28, 0, 0, *(uint64_t*)v10, *(uint64_t*)v12, &rbx=v84) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x220) = v84;
    uint64_t v85 = runtime_convTslice(*(uint64_t*)v15, *(uint64_t*)v16, *(uint64_t*)v17) /* arguments inferred */;
    uint64_t v86 = v1 - 0x138;
    *(uint128_t*)v86 = unknown_xmm15_a138e5;
    *(uint64_t*)v86 = (uint64_t)tx2_internal_server___Server__gmKickLocked_func1 /* 0xa139c0 */;
    *(uint64_t*)(v1 - 0x130) = v15;
    sort_Slice(&g_c3f380, v85, v86) /* arguments inferred */;
    if ((int64_t)*(uint64_t*)v16 > 0xc8) *(uint64_t*)v16 = 0xc8;
    return *(uint64_t*)v15;
}
