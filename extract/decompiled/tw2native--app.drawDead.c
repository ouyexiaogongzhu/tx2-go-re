struct s_7a97a0_1 {
    uint8_t pad_0[0x38];
    uint64_t field_38;
    uint8_t pad_40[0x68];
    uint64_t field_a8;
    uint64_t field_b0;
    uint64_t field_b8;
};
// assumes: go_internal_amd64 at 12 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main___app__drawDead(uint64_t rax) {
    extern uint32_t g_193bc50;
    uint64_t v30;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    while (v1 - 0x88 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_7a9a89 + 8);
        v1 = unknown_rsp_7a9a89;
        v2 = unknown_r14_7a9a89;
        v3 = unknown_rbp_7a9a89;
    }
    uint64_t v5 = v1 - 0x108;
    uint64_t v6 = v1 - 8;
    *(uint64_t*)v6 = v3;
    uint64_t v7 = v1 + 8;
    *(uint64_t*)v7 = v4;
    uint64_t v8 = *(uint64_t*)(v4 + 0x38);
    uint64_t v9 = *(uint64_t*)(v4 + 0x40);
    uint64_t v10 = (uint64_t)((int64_t)((v9 >> 0x3f) + v9) >> 1);
    uint64_t v11 = v1 - 0xb8;
    *(uint64_t*)v11 = v10;
    uint64_t v12 = main___app__panel(v4, (uint64_t)((int64_t)((v8 >> 0x3f) + v8) >> 1) - 0xc8, v10 - 0x82, 0x190, 0xb4, v9) /* arguments inferred */;
    uint64_t v13 = v1 - 0x58;
    uint64_t v14 = v1 - 0x118;
    *(uint64_t*)v14 = v6;
    sub_462e5a(v12) /* arguments inferred */;
    uint64_t *v15 = *(uint64_t **)v7;
    *(uint64_t*)(v1 - 0x48) = (uint64_t)((int64_t)((v15[7] >> 0x3f) + v15[7]) >> 1);
    uint64_t v16 = *(uint64_t*)v11;
    *(uint64_t*)(v1 - 0x40) = v16 - 0x6e;
    uint64_t v17 = v1 - 0xa8;
    *(uint64_t*)v14 = *(uint64_t*)v14;
    struct s_7a97a0_1 *v18 = (struct s_7a97a0_1 *)sub_462e5a(v15) /* arguments inferred */;
    uint64_t v19 = *(uint64_t*)v14;
    uint64_t v20 = v18->field_38;
    *(uint64_t*)(v1 - 0x98) = (uint64_t)((int64_t)((v20 >> 0x3f) + v20) >> 1);
    uint64_t v21 = v16 - 0x44;
    *(uint64_t*)(v1 - 0x90) = v21;
    uint64_t v22 = v18->field_b0;
    uint64_t v23 = v22 + 2;
    uint64_t v24 = v18->field_a8;
    uint64_t v25 = v18->field_b8;
    if (v25 < v23) {
        uint64_t v26;
        v24 = runtime_growslice(&g_7ef1e0, v24, v22, v25, v23, v21, v20, &rbx=v22, &rcx=v26) /* arguments inferred */;
        uint64_t *v27 = *(uint64_t **)v7;
        v27[0x17] = v26;
        if (g_193bc50 != 0) {
            runtime_gcWriteBarrier(v24) /* arguments inferred */;
        } else {
            v27[0x15] = v24;
        }
        v16 = *(uint64_t*)v11;
        v18 = (struct s_7a97a0_1 *)*(uint64_t*)v7;
    }
    v18->field_b0 = v22 + 2;
    uint64_t v28 = v24 + ((v22 + v22 * 4) << 4);
    if (g_193bc50 != 0) {
        uint64_t v29 = v1 - 0xb0;
        *(uint64_t*)v29 = v28 + 0x50;
        runtime_typedmemmove(&g_7ef1e0, v28, v13, v28) /* arguments inferred */;
        runtime_typedmemmove(&g_7ef1e0, *(uint64_t*)v29, v17) /* arguments inferred */;
        v30 = *(uint64_t*)v7;
        v16 = *(uint64_t*)v11;
    } else {
        *(uint64_t*)v14 = v19;
        uint64_t v31 = sub_462e5a(v18, v24) /* arguments inferred */;
        *(uint64_t*)v14 = *(uint64_t*)v14;
        v30 = sub_462e5a(v31) /* arguments inferred */;
    }
    uint64_t v32 = *(uint64_t*)(v30 + 0x38);
    *(uint8_t*)v5 = 1;
    uint64_t v33 = v16 - 0x16;
    *(uint64_t*)v11 = v33;
    main___app__button(v30, &g_7fb4e9, 4, &g_8024e8, 0xf, (uint64_t)((int64_t)((v32 >> 0x3f) + v32) >> 1) - 0xb6, v33, 0xaa, 0x2a) /* arguments inferred */;
    uint64_t *v34 = *(uint64_t **)v7;
    uint64_t v35 = v34[7];
    *(uint8_t*)v5 = 0;
    main___app__button(v34, &g_7fb6d1, 4, &g_80248e, 0xf, (uint64_t)((int64_t)((v35 >> 0x3f) + v35) >> 1) + 0xc, *(uint64_t*)v11, 0xaa, 0x2a) /* arguments inferred */;
}
