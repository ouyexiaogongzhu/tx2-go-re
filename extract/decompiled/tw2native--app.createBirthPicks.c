struct s_780640_1 {
    uint8_t pad_0[0xa8];
    uint64_t field_a8;
    uint8_t pad_b0[8];
    uint64_t field_b8;
};
struct s_780640_2 {
    uint8_t pad_0[0xa8];
    uint64_t field_a8;
    uint64_t field_b0;
    uint64_t field_b8;
};
// assumes: go_internal_amd64 at 19 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main___app__createBirthPicks(uint64_t *rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8) {
    extern uint32_t g_193bc50;
    extern uint64_t g_18dad58, g_18dad50;
    uint64_t v7, v20, v40, v42, v44, v59, v61;
    struct s_780640_2 *v41;
    uint64_t *v19;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t *v5 = rax;
    uint64_t v6 = r8;
    while (true) {
        v7 = v1 - 0x100;
        if (v7 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = (uint64_t)v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t **)(unknown_rsp_780ba6 + 8);
        v4 = *(uint64_t*)(unknown_rsp_780ba6 + 0x10);
        v1 = unknown_rsp_780ba6;
        v2 = unknown_r14_780ba6;
        v3 = unknown_rbp_780ba6;
        v6 = unknown_r8_780ba6;
    }
    uint64_t v8 = v1 - 8;
    *(uint64_t*)v8 = v3;
    uint64_t v9 = v1 + 0x10;
    *(uint64_t*)v9 = v4;
    uint64_t v10 = v1 + 8;
    *(uint64_t*)v10 = (uint64_t)v5;
    uint64_t v11 = v5[0x16];
    uint64_t *v12 = v5 + 0x15 /* 0xa8 bytes */;
    uint64_t v13 = *v12;
    uint64_t v14 = v5[0x17];
    uint64_t v15 = v11 + 1;
    *(uint64_t*)(v1 - 0x108) = (uint64_t)v12;
    if (v14 < v15) {
        uint64_t v16;
        v13 = runtime_growslice(&g_7ef1e0, v13, v11, v14, v15, &rbx=v11, &rcx=v16, &r8=v6) /* arguments inferred */;
        struct s_780640_1 *v17 = (struct s_780640_1 *)*(uint64_t*)v10;
        v17->field_b8 = v16;
        if (g_193bc50 != 0) {
            runtime_gcWriteBarrier(v13) /* arguments inferred */;
        } else {
            v17->field_a8 = v13;
        }
        v5 = *(uint64_t **)v10;
        v4 = *(uint64_t*)v9;
    }
    v5[0x16] = v11 + 1;
    uint64_t v18 = v13 + ((v11 + v11 * 4) << 4);
    if (g_193bc50 != 0) {
        runtime_typedmemmove(&g_7ef1e0, v18, &g_aacf18, v18, &r8=v6) /* arguments inferred */;
        v19 = *(uint64_t **)v10;
        v20 = *(uint64_t*)v9;
    } else {
        uint64_t v21 = v1 - 0x190;
        *(uint64_t*)v21 = v8;
        v19 = (uint64_t *)sub_462e5a(v5, v4, &rbx=v20) /* arguments inferred */;
        v8 = *(uint64_t*)v21;
    }
    uint64_t v22 = g_18dad50;
    if (g_18dad58 == 0) return;
    uint64_t v23 = v1 - 0x120;
    *(uint64_t*)v23 = g_18dad58;
    uint64_t v24 = 0;
    while (true) {
        uint64_t v25 = v1 - 0x138;
        *(uint64_t*)v25 = v24;
        uint64_t v26 = v1 - 0x110;
        *(uint64_t*)v26 = v22;
        *(uint64_t*)v7 = *(uint64_t*)v22;
        uint64_t v27 = v1 - 0xf8;
        *(uint128_t*)v27 = *(uint128_t*)(v22 + 8);
        uint64_t v28 = v1 - 0xe8;
        *(uint128_t*)v28 = *(uint128_t*)(v22 + 0x18);
        uint64_t v29 = v1 - 0x128;
        *(uint64_t*)v29 = *(uint64_t*)v7;
        uint64_t v30 = v24 * 0x34;
        uint64_t v31 = v1 - 0x130;
        *(uint64_t*)v31 = v30;
        uint64_t v32 = v1 - 0x140;
        *(uint64_t*)v32 = v30 + 0x114;
        uint64_t v33 = main___app__pickCard(v19, 0x34, v30 + 0x114, 0xec, 0x2e, (v6 & 0xffffffffffffff00) | (*(uint64_t*)v7 == v20), v30, v22, v30 + 0x114) /* arguments inferred */;
        uint64_t v34 = v1 - 0x58;
        uint64_t v35 = v1 - 0x190;
        *(uint64_t*)v35 = v8;
        uint64_t v36 = sub_462e5a(v33) /* arguments inferred */;
        *(uint64_t*)v34 = *(uint64_t*)v27;
        *(uint64_t*)(v1 - 0x50) = *(uint64_t*)(v1 - 0xf0);
        uint64_t v37 = *(uint64_t*)v31;
        *(uint64_t*)(v1 - 0x40) = v37 + 0x118;
        bool v38 = *(uint64_t*)v29 == *(uint64_t*)v9;
        *(uint32_t*)(v1 - 0x30) = (uint32_t)(v38 ? 0x241708 : 0x1d2127);
        uint64_t v39 = v1 - 0xa8;
        *(uint64_t*)v35 = *(uint64_t*)v35;
        v40 = sub_462e5a(v36) /* arguments inferred */;
        v8 = *(uint64_t*)v35;
        *(uint64_t*)v39 = *(uint64_t*)v28;
        *(uint64_t*)(v1 - 0xa0) = *(uint64_t*)(v1 - 0xe0);
        *(uint64_t*)(v1 - 0x90) = v37 + 0x12e;
        *(uint32_t*)(v1 - 0x80) = (uint32_t)(v38 ? 0x3a2206 : 0x5d5a4c);
        v41 = (struct s_780640_2 *)*(uint64_t*)v10;
        v42 = v41->field_b0;
        uint64_t v43 = v42 + 2;
        v44 = v41->field_a8;
        uint64_t v45 = v41->field_b8;
        if (v45 < v43) {
            uint64_t v46;
            v44 = runtime_growslice(&g_7ef1e0, v44, v42, v45, v43, &rbx=v42, &rcx=v46) /* arguments inferred */;
            v41 = (struct s_780640_2 *)*(uint64_t*)v10;
            v41->field_b8 = v46;
            if (g_193bc50 != 0) {
                runtime_gcWriteBarrier(v44) /* arguments inferred */;
            } else {
                v41->field_a8 = v44;
            }
            v40 = v44;
        }
        v41->field_b0 = v42 + 2;
        uint64_t v47 = v44 + ((v42 + v42 * 4) << 4);
        if (g_193bc50 != 0) {
            uint64_t v48 = v1 - 0x118;
            *(uint64_t*)v48 = v47 + 0x50;
            uint64_t v49;
            runtime_typedmemmove(&g_7ef1e0, v47, v34, v47, &rdi=v49) /* arguments inferred */;
            runtime_typedmemmove(&g_7ef1e0, *(uint64_t*)v48, v39, /*?*/ v49) /* arguments inferred */;
        } else {
            *(uint64_t*)v35 = v8;
            uint64_t v50 = sub_462e5a(v40, v44) /* arguments inferred */;
            *(uint64_t*)v35 = *(uint64_t*)v35;
            sub_462e5a(v50) /* arguments inferred */;
            v8 = *(uint64_t*)v35;
        }
        uint64_t v51;
        uint64_t v52 = strconv_FormatInt(*(uint64_t*)v7, 0xa, &rbx=v51) /* arguments inferred */;
        uint64_t v53 = v1 - 0xd8;
        *(uint128_t*)v53 = unknown_xmm15_780a38;
        uint64_t v54 = v1 - 0xc8;
        *(uint64_t*)v54 = 0x34;
        uint64_t v55 = v1 - 0xc0;
        *(uint64_t*)v55 = 0;
        uint64_t v56 = v1 - 0xb8;
        *(uint64_t*)v56 = 0xec;
        *(uint64_t*)(v1 - 0xb0) = 0x2e;
        uint64_t v57;
        uint64_t v58 = runtime_concatstring2(0, &g_7fc144, 6, v52, /*?*/ v51, &rbx=v57, &r8=v6) /* arguments inferred */;
        *(uint64_t*)v53 = v58;
        *(uint64_t*)(v1 - 0xd0) = v57;
        *(uint64_t*)v55 = *(uint64_t*)v32;
        v19 = *(uint64_t **)v10;
        v59 = v19[0x13];
        uint64_t v60 = v59 + 1;
        v61 = v19[0x12];
        uint64_t v62 = v19[0x14];
        if (v62 < v60) {
            uint64_t v63;
            v61 = runtime_growslice(&g_7e7a40, v61, v59, v62, v60, &rbx=v59, &rcx=v63, &r8=v6) /* arguments inferred */;
            v19 = *(uint64_t **)v10;
            v19[0x14] = v63;
            if (g_193bc50 != 0) {
                runtime_gcWriteBarrier(v61) /* arguments inferred */;
            } else {
                v19[0x12] = v61;
            }
        }
        v19[0x13] = v59 + 1;
        uint64_t v64 = v61 + ((v59 + v59 * 2) << 4);
        if (g_193bc50 != 0) {
            runtime_typedmemmove(&g_7e7a40, v64, v53, &r8=v6) /* arguments inferred */;
            v19 = *(uint64_t **)v10;
        } else {
            *(uint128_t*)v64 = *(uint128_t*)v53;
            *(uint128_t*)(v64 + 0x10) = *(uint128_t*)v54;
            *(uint128_t*)(v64 + 0x20) = *(uint128_t*)v56;
        }
        v24 = *(uint64_t*)v25 + 1;
        if ((int64_t)*(uint64_t*)v23 <= (int64_t)v24) return;
        v22 = *(uint64_t*)v26 + 0x28;
        v20 = *(uint64_t*)v9;
    }
}
