struct s_780bc0_1 {
    uint8_t pad_0[0xa8];
    uint64_t field_a8;
    uint8_t pad_b0[8];
    uint64_t field_b8;
};
struct s_780bc0_2 {
    uint8_t pad_0[0xa8];
    uint64_t field_a8;
    uint64_t field_b0;
    uint64_t field_b8;
};
// assumes: go_internal_amd64 at 16 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main___app__createSexPicks(uint64_t *rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8) {
    extern uint32_t g_193bc50;
    uint64_t v6, v35, v37, v38, v43, v51, v52;
    struct s_780bc0_2 *v36;
    uint64_t *v17;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t *v4 = rax;
    uint64_t v5 = r8;
    while (true) {
        v6 = v1 - 0xa8;
        if (v6 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = (uint64_t)v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t **)(unknown_rsp_781060 + 8);
        v1 = unknown_rsp_781060;
        v2 = unknown_r14_781060;
        v3 = unknown_rbp_781060;
        v5 = unknown_r8_781060;
    }
    uint64_t v7 = v1 - 8;
    *(uint64_t*)v7 = v3;
    uint64_t v8 = v1 + 8;
    *(uint64_t*)v8 = (uint64_t)v4;
    uint64_t v9 = v4[0x16];
    uint64_t *v10 = v4 + 0x15 /* 0xa8 bytes */;
    uint64_t v11 = *v10;
    uint64_t v12 = v4[0x17];
    uint64_t v13 = v9 + 1;
    *(uint64_t*)(v1 - 0xb0) = (uint64_t)v10;
    if (v12 < v13) {
        uint64_t v14;
        v11 = runtime_growslice(&g_7ef1e0, v11, v9, v12, v13, &rbx=v9, &rcx=v14, &r8=v5) /* arguments inferred */;
        struct s_780bc0_1 *v15 = (struct s_780bc0_1 *)*(uint64_t*)v8;
        v15->field_b8 = v14;
        if (g_193bc50 != 0) {
            runtime_gcWriteBarrier(v11) /* arguments inferred */;
        } else {
            v15->field_a8 = v11;
        }
        v4 = *(uint64_t **)v8;
    }
    v4[0x16] = v9 + 1;
    uint64_t v16 = v11 + ((v9 + v9 * 4) << 4);
    if (g_193bc50 != 0) {
        runtime_typedmemmove(&g_7ef1e0, v16, &g_aad008, v16, &r8=v5) /* arguments inferred */;
        v17 = *(uint64_t **)v8;
    } else {
        uint64_t v18 = v1 - 0x138;
        *(uint64_t*)v18 = v7;
        v17 = (uint64_t *)sub_462e5a(v4, v11) /* arguments inferred */;
        v7 = *(uint64_t*)v18;
    }
    *(uint128_t*)v6 = unknown_xmm15_780caa;
    uint64_t v19 = v1 - 0x98;
    *(uint128_t*)v19 = unknown_xmm15_780caa;
    *(uint64_t*)v6 = (uint64_t)&g_7fb1b8;
    *(uint64_t*)(v1 - 0xa0) = 3;
    *(uint64_t*)v19 = (uint64_t)&g_7fb1a6;
    *(uint64_t*)(v1 - 0x90) = 3;
    uint64_t v20 = 0;
    while (true) {
        uint64_t v21 = v1 - 0xd8;
        *(uint64_t*)v21 = v20;
        uint64_t v22 = v1 - 0xb8;
        *(uint64_t*)v22 = v6;
        uint64_t v23 = v17[0x25];
        uint64_t v24 = v1 - 0xc8;
        *(uint64_t*)v24 = v23;
        uint64_t v25 = *(uint64_t*)v6;
        uint64_t v26 = v1 - 0xc0;
        *(uint64_t*)v26 = v25;
        uint64_t v27 = *(uint64_t*)(v6 + 8);
        uint64_t v28 = v1 - 0xe0;
        *(uint64_t*)v28 = v27;
        uint64_t v29 = v20 * 0x7e;
        uint64_t v30 = v1 - 0xd0;
        *(uint64_t*)v30 = v29;
        uint64_t v31 = v1 - 0xe8;
        *(uint64_t*)v31 = v29 + 0x34;
        uint64_t v32 = main___app__pickCard(v17, v29 + 0x34, 0xc8, 0x6e, 0x20, (v5 & 0xffffffffffffff00) | (v23 == v20), v25, v27, v29) /* arguments inferred */;
        uint64_t v33 = v1 - 0x58;
        uint64_t v34 = v1 - 0x138;
        *(uint64_t*)v34 = v7;
        sub_462e5a(v32) /* arguments inferred */;
        v7 = *(uint64_t*)v34;
        *(uint64_t*)v33 = *(uint64_t*)v26;
        *(uint64_t*)(v1 - 0x50) = *(uint64_t*)v28;
        *(uint64_t*)(v1 - 0x48) = *(uint64_t*)v30 + 0x6b;
        v35 = *(uint64_t*)v21;
        *(uint32_t*)(v1 - 0x30) = (uint32_t)(*(uint64_t*)v24 == v35 ? 0x241708 : 0x1d2127);
        v36 = (struct s_780bc0_2 *)*(uint64_t*)v8;
        v37 = v36->field_b0;
        v38 = v36->field_a8;
        uint64_t v39 = v36->field_b8;
        uint64_t v40 = v37 + 1;
        if (v39 < v40) {
            uint64_t v41;
            v38 = runtime_growslice(&g_7ef1e0, v38, v37, v39, v40, &rbx=v37, &rcx=v41) /* arguments inferred */;
            v36 = (struct s_780bc0_2 *)*(uint64_t*)v8;
            v36->field_b8 = v41;
            if (g_193bc50 != 0) {
                runtime_gcWriteBarrier(v38) /* arguments inferred */;
            } else {
                v36->field_a8 = v38;
            }
            v35 = *(uint64_t*)v21;
        }
        v36->field_b0 = v37 + 1;
        uint64_t v42 = v38 + ((v37 + v37 * 4) << 4);
        if (g_193bc50 != 0) {
            runtime_typedmemmove(&g_7ef1e0, v42, v33, v42) /* arguments inferred */;
            v43 = *(uint64_t*)v21;
        } else {
            *(uint64_t*)v34 = v7;
            v43 = sub_462e5a(v35, v38) /* arguments inferred */;
            v7 = *(uint64_t*)v34;
        }
        uint64_t v45;
        uint64_t v44 = strconv_FormatInt(v43, 0xa, &rbx=v45) /* arguments inferred */;
        uint64_t v46 = v1 - 0x88;
        *(uint128_t*)v46 = unknown_xmm15_780ed7;
        uint64_t v47 = v1 - 0x78;
        *(uint64_t*)v47 = 0;
        *(uint64_t*)(v1 - 0x70) = 0xc8;
        uint64_t v48 = v1 - 0x68;
        *(uint64_t*)v48 = 0;
        *(uint64_t*)(v1 - 0x60) = 0x20;
        uint64_t v50;
        uint64_t v49 = runtime_concatstring2(0, &g_7fb03b, 3, v44, /*?*/ v45, &rbx=v50, &r8=v5) /* arguments inferred */;
        *(uint64_t*)v46 = v49;
        *(uint64_t*)(v1 - 0x80) = v50;
        *(uint64_t*)v47 = *(uint64_t*)v31;
        *(uint64_t*)v48 = 0x6e;
        v17 = *(uint64_t **)v8;
        v51 = v17[0x13];
        v52 = v17[0x12];
        uint64_t v53 = v17[0x14];
        uint64_t v54 = v51 + 1;
        if (v53 < v54) {
            uint64_t v55;
            v52 = runtime_growslice(&g_7e7a40, v52, v51, v53, v54, &rbx=v51, &rcx=v55, &r8=v5) /* arguments inferred */;
            v17 = *(uint64_t **)v8;
            v17[0x14] = v55;
            if (g_193bc50 != 0) {
                runtime_gcWriteBarrier(v52) /* arguments inferred */;
            } else {
                v17[0x12] = v52;
            }
        }
        v17[0x13] = v51 + 1;
        uint64_t v56 = v52 + ((v51 + v51 * 2) << 4);
        if (g_193bc50 != 0) {
            runtime_typedmemmove(&g_7e7a40, v56, v46, &r8=v5) /* arguments inferred */;
            v17 = *(uint64_t **)v8;
        } else {
            *(uint128_t*)v56 = *(uint128_t*)v46;
            *(uint128_t*)(v56 + 0x10) = *(uint128_t*)v47;
            *(uint128_t*)(v56 + 0x20) = *(uint128_t*)v48;
        }
        v20 = *(uint64_t*)v21 + 1;
        if ((int64_t)v20 >= 2) return;
        v6 = *(uint64_t*)v22 + 0x10;
    }
}
