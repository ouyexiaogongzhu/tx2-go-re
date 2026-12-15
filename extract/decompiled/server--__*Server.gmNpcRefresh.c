struct s_a17000_1 {
    uint8_t pad_0[0x160];
    uint64_t field_160;
    uint64_t field_168;
};
struct s_a17000_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_a17000_3 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_a17000_4 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 19 calls with inferred arguments
uint64_t tx2_internal_server___Server__gmNpcRefresh(uint64_t rax, uint64_t rbx) {
    extern uint8_t g_1974430;
    extern uint64_t g_197e348;
    bool v40;
    uint32_t v29, v41;
    uint64_t v6, v21, v22, v28, v39;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    while (true) {
        v6 = v1 - 0xe8;
        if (v6 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_a174cf + 8);
        v5 = *(uint64_t*)(unknown_rsp_a174cf + 0x10);
        v1 = unknown_rsp_a174cf;
        v2 = unknown_r14_a174cf;
        v3 = unknown_rbp_a174cf;
    }
    uint64_t v7 = v1 - 8;
    *(uint64_t*)v7 = v3;
    uint64_t v8 = v1 + 8;
    *(uint64_t*)v8 = v4;
    uint64_t v9 = v1 + 0x10;
    *(uint64_t*)v9 = v5;
    uint64_t v11;
    uint64_t v10 = tx2_internal_guidenpc_ByPlaceID(v5, v5, &rbx=v11) /* arguments inferred */;
    if (v10 == 0) return 0;
    uint64_t v12 = v1 - 0xf0;
    *(uint64_t*)v12 = v10;
    uint64_t v14;
    uint64_t v13 = tx2_internal_server___Server__worldValues(*(uint64_t*)v8, /*?*/ v11, &rbx=v14) /* arguments inferred */;
    *(uint64_t*)v6 = v13;
    uint64_t v15 = v1 - 0x100;
    *(uint64_t*)v15 = v14;
    uint64_t v16 = *(uint64_t*)v9 + 0x210000;
    uint64_t v17 = v1 - 0x108;
    *(uint64_t*)v17 = v16;
    uint64_t v18 = 0;
    uint64_t v19 = 0;
    uint64_t v20 = 0;
    while (true) {
        v21 = v1 - 0x110;
        *(uint64_t*)v21 = v20;
        v22 = v1 - 0x128;
        *(uint64_t*)v22 = v19;
        if ((int64_t)v14 <= (int64_t)v18) break;
        uint64_t v23 = *(uint64_t*)(v13 + v18 * 8);
        uint64_t *v24 = *(uint64_t **)(v23 + 0x10);
        if (v24 != 0 && v24[5] != 0) {
            uint64_t v25 = v1 - 0x118;
            *(uint64_t*)v25 = v18;
            uint64_t v26 = v1 - 0xf8;
            *(uint64_t*)v26 = v23;
            struct s_a17000_1 *v27 = (struct s_a17000_1 *)*(uint64_t*)v8;
            if (v27 == 0 || g_1974430 == 0 || v27->field_168 != 1 || (v29 = *(uint32_t*)(v27->field_160), v28 = v29, v29 == 0)) v28 = *(uint32_t*)(v23 + 0x94);
            uint64_t v30 = v1 - 0x134;
            *(uint32_t*)v30 = v28;
            uint64_t v31 = v1 - 0xb0;
            *(uint128_t*)v31 = unknown_xmm15_a17058;
            uint64_t v32 = v1 - 0xa8;
            *(uint128_t*)v32 = unknown_xmm15_a17058;
            uint64_t v33 = v1 - 0x98;
            *(uint128_t*)v33 = unknown_xmm15_a17058;
            uint64_t v34 = v1 - 0x88;
            *(uint128_t*)v34 = unknown_xmm15_a17058;
            uint64_t v35 = v1 - 0x78;
            *(uint128_t*)v35 = unknown_xmm15_a17058;
            uint64_t v36 = v1 - 0x68;
            uint64_t v37 = v1 - 0x178;
            uint64_t v38 = g_197e348;
            *(uint64_t*)v37 = v7;
            sub_46562b(v13, v38, v16, v34, v19, v23, v27, v28) /* arguments inferred */;
            v7 = *(uint64_t*)v37;
            runtime_mapiterinit(&g_c590c0) /* arguments inferred */;
            v39 = *(uint32_t*)v30;
            while (true) {
                v40 = *(uint64_t*)v36 == 0;
                if (v40) {
                    v41 = 0;
                    break;
                }
                uint64_t *v42 = *(uint64_t **)(v1 - 0x60);
                *(uint64_t*)v31 = *v42;
                *(uint128_t*)v32 = *(uint128_t*)(v42 + 1 /* 8 bytes */);
                *(uint128_t*)v33 = *(uint128_t*)(v42 + 3 /* 0x18 bytes */);
                *(uint128_t*)v34 = *(uint128_t*)(v42 + 5 /* 0x28 bytes */);
                *(uint128_t*)v35 = *(uint128_t*)(v42 + 7 /* 0x38 bytes */);
                if (*(uint64_t*)v35 == v39) {
                    v41 = *(uint64_t*)(v1 - 0x70);
                    break;
                }
                runtime_mapiternext(v36) /* arguments inferred */;
                v39 = *(uint32_t*)v30;
            }
            if (v40 || *(uint64_t*)(*(uint64_t*)v12 + 0x38) != v41) {
                v13 = *(uint64_t*)v6;
                v16 = *(uint64_t*)v17;
                v18 = *(uint64_t*)v25;
                v14 = *(uint64_t*)v15;
                v19 = *(uint64_t*)v22;
                v20 = *(uint64_t*)v21;
            } else {
                struct s_a17000_2 *v43 = (struct s_a17000_2 *)*(uint64_t*)v26;
                uint64_t v44 = tx2_internal_server___Server__npcSeenBegin(*(uint64_t*)v8, v43->field_0, v43->field_8) /* arguments inferred */;
                uint8_t v46;
                uint64_t v45 = runtime_mapaccess2_fast32(&g_c57fe0, v44, *(uint64_t*)v17, &rbx=v46) /* arguments inferred */;
                uint32_t v47 = *(uint32_t*)v45;
                if (v46 != 0 && (int32_t)v47 > 0) {
                    uint64_t v48 = v1 - 0x12c;
                    *(uint32_t*)v48 = v47;
                    uint64_t *v49 = *(uint64_t **)v26;
                    uint64_t v50;
                    uint64_t v52;
                    uint64_t v51;
                    uint64_t v53;
                    uint64_t v54;
                    tx2_internal_server___Server__sendLeaveAoI(*(uint64_t*)v8, v49[2], (int32_t)v47, &g_d17329, 0x39, 0xffffffffffffffff, v49, &rcx=v50, &rdi=v52, &rsi=v51, &r8=v53, &r9=v54) /* arguments inferred */;
                    tx2_internal_server___Server__npcAliasDrop(*(uint64_t*)v8, *(uint32_t*)v48, /*?*/ v50, /*?*/ v52, /*?*/ v51, /*?*/ v53, /*?*/ v54) /* arguments inferred */;
                }
                struct s_a17000_3 *v55 = (struct s_a17000_3 *)*(uint64_t*)v26;
                uint32_t v56 = tx2_internal_server___Server__npcRefreshEID(*(uint64_t*)v8, v55->field_0, v55->field_8, *(uint64_t*)v17, 0x210000) /* arguments inferred */;
                uint64_t *v57 = *(uint64_t **)v26;
                uint64_t v58 = tx2_internal_server___Server__guideNpcPushEx(*(uint64_t*)v8, v57[2], *(uint64_t*)v12, *(uint32_t*)v30, v57 + 0x13 /* 0x98 bytes */, v56) /* arguments inferred */;
                v19 = *(uint64_t*)v22 + 1;
                if ((int32_t)v58 > 0) {
                    uint64_t v59 = v1 - 0x120;
                    *(uint64_t*)v59 = v19;
                    uint64_t v60 = v1 - 0xe0;
                    *(uint128_t*)v60 = unknown_xmm15_a173ac;
                    if ((uint32_t)*(uint64_t*)v17 != 0) {
                        uint64_t v61 = v1 - 0x130;
                        *(uint32_t*)v61 = v58;
                        *(uint64_t*)v60 = runtime_makemap_small(v58) /* arguments inferred */;
                        uint64_t v62 = *(uint64_t*)(v1 - 0xd8);
                        if (v62 != 0) runtime_mapdelete_fast32(&g_c57ec0, v62, *(uint64_t*)v17) /* arguments inferred */;
                        uint64_t v63 = runtime_mapassign_fast32(&g_c57fe0, *(uint64_t*)v60, *(uint64_t*)v17) /* arguments inferred */;
                        *(uint32_t*)v63 = *(uint32_t*)v61;
                    }
                    struct s_a17000_4 *v64 = (struct s_a17000_4 *)*(uint64_t*)v26;
                    tx2_internal_server___Server__npcSeenCommit(*(uint64_t*)v8, v64->field_0, v64->field_8, v60) /* arguments inferred */;
                    v20 = *(uint64_t*)v21 + 1;
                    v13 = *(uint64_t*)v6;
                    v16 = *(uint64_t*)v17;
                    v18 = *(uint64_t*)v25;
                    v14 = *(uint64_t*)v15;
                    v19 = *(uint64_t*)v59;
                } else {
                    v13 = *(uint64_t*)v6;
                    v16 = *(uint64_t*)v17;
                    v14 = *(uint64_t*)v15;
                    v20 = *(uint64_t*)v21;
                    v18 = *(uint64_t*)v25;
                }
            }
        }
        v18 = v18 + 1;
    }
    if (v19 == 0) return 0;
    uint64_t v65 = v1 - 0xd0;
    *(uint128_t*)v65 = unknown_xmm15_a17058;
    uint64_t v66 = v1 - 0xc0;
    *(uint128_t*)v66 = unknown_xmm15_a17058;
    uint64_t v67 = runtime_convT64(v20) /* arguments inferred */;
    *(uint64_t*)v65 = (uint64_t)&g_c42360;
    *(uint64_t*)(v1 - 0xc8) = v67;
    uint64_t v68 = runtime_convT64(*(uint64_t*)v22) /* arguments inferred */;
    *(uint64_t*)v66 = (uint64_t)&g_c42360;
    *(uint64_t*)(v1 - 0xb8) = v68;
    fmt_Sprintf(&g_d06574, 0x28, v65, 2, 2) /* arguments inferred */;
    return *(uint64_t*)v21;
}
