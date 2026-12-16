struct s_77dde0_1 {
    uint64_t field_0;
    uint8_t pad_8[0x138];
    uint64_t field_140;
    uint64_t field_148;
    uint64_t field_150;
    uint64_t field_158;
};
struct s_77dde0_2 {
    uint8_t pad_0[0x1b8];
    uint64_t field_1b8;
    uint64_t field_1c0;
};
struct s_77dde0_3 {
    struct s_77dde0_2 *field_0;
    uint8_t pad_8[0x130];
    uint64_t field_138;
    uint64_t field_140;
};
struct s_77dde0_4 {
    uint8_t pad_0[0x1e8];
    uint64_t field_1e8;
    uint8_t pad_1f0[0x18];
    uint64_t field_208;
};
struct s_77dde0_5 {
    uint64_t field_0;
    uint8_t pad_8[0x120];
    uint64_t field_128;
    uint8_t pad_130[8];
    uint64_t field_138;
    uint64_t field_140;
};
struct s_77dde0_6 {
    uint64_t field_0;
    uint8_t pad_8[0x130];
    uint64_t field_138;
    uint64_t field_140;
};
// assumes: go_internal_amd64 at 13 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main___app__pollCreate(struct s_77dde0_1 *rax) {
    extern uint32_t g_193bc50;
    uint64_t v5, v19, v22;
    uint64_t *v7;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    struct s_77dde0_1 *v4 = rax;
    while (true) {
        v5 = v1 - 0x18;
        if (v5 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = (uint64_t)v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = (struct s_77dde0_1 *)*(uint64_t*)(unknown_rsp_77e15a + 8);
        v1 = unknown_rsp_77e15a;
        v2 = unknown_r14_77e15a;
        v3 = unknown_rbp_77e15a;
    }
    *(uint64_t*)(v1 - 8) = v3;
    if (*(uint64_t*)(v4->field_0 + 0x1e0) == 0 || v4->field_140 == 0) return;
    uint64_t v6 = v1 + 8;
    *(uint64_t*)v6 = (uint64_t)v4;
    if ((int64_t)time_Since(v4->field_148, v4->field_150, v4->field_158) /* arguments inferred */ > 0x1dcd65000) {
        v7 = *(uint64_t **)v6;
        uint64_t *v8 = *(uint64_t **)v7;
        v8[0x3c] = 0;
        if (g_193bc50 != 0) {
            v7 = (uint64_t *)runtime_gcWriteBarrierCX(v7) /* arguments inferred */;
        } else {
            v8[0x3b] = 0;
        }
        uint64_t *v9 = *(uint64_t **)v7;
        v9[9] = 0x2f;
        if (g_193bc50 != 0) {
            runtime_gcWriteBarrier((uint64_t)&g_816915) /* arguments inferred */;
        } else {
            v9[8] = (uint64_t)&g_816915;
        }
        return;
    }
    struct s_77dde0_3 *v10 = (struct s_77dde0_3 *)*(uint64_t*)v6;
    struct s_77dde0_2 *v11 = v10->field_0;
    uint64_t v12 = v11->field_1c0;
    uint128_t *v13 = v11->field_1b8;
    if (v12 == 0) return;
    uint64_t v14 = v1 - 0x50;
    *(uint64_t*)v14 = v12;
    uint64_t v15 = 0;
    while (true) {
        uint64_t v16 = v1 - 0x38;
        *(uint128_t*)v16 = *v13;
        *(uint128_t*)(v1 - 0x28) = v13[1];
        *(uint128_t*)v5 = v13[2];
        uint64_t v17 = *(uint64_t*)(v1 - 0x30);
        uint64_t v18 = v10->field_138;
        if (v10->field_140 != v17) {
            v19 = v15;
        } else {
            uint64_t v20 = v1 - 0x58;
            *(uint64_t*)v20 = v15;
            uint64_t v21 = v1 - 0x40;
            *(uint64_t*)v21 = (uint64_t)v13;
            v22 = runtime_memequal(*(uint64_t*)v16, v18, v17, v12, v13, *(uint64_t*)v16) /* arguments inferred */;
            if ((uint8_t)v22 != 0) break;
            v19 = *(uint64_t*)v20;
            v10 = (struct s_77dde0_3 *)*(uint64_t*)v6;
            v13 = *(uint128_t **)v21;
            v12 = *(uint64_t*)v14;
        }
        v15 = v19 + 1;
        if ((int64_t)v12 <= (int64_t)v15) return;
        v13 = v13 + 3 /* 0x30 bytes */;
    }
    uint64_t v23 = *(uint64_t*)v6;
    uint64_t *v24 = *(uint64_t **)v23;
    v24[0x3c] = 0;
    if (g_193bc50 != 0) {
        v22 = runtime_gcWriteBarrierSI(v22) /* arguments inferred */;
        v23 = unknown_rdx_77dfda;
    } else {
        v24[0x3b] = 0;
    }
    uint64_t *v25 = *(uint64_t **)v23;
    v25[9] = 0;
    if (g_193bc50 != 0) {
        runtime_gcWriteBarrierSI(v22) /* arguments inferred */;
        v23 = unknown_rdx_77e003;
    } else {
        v25[8] = 0;
    }
    struct s_77dde0_4 *v26 = (struct s_77dde0_4 *)*(uint64_t*)v23;
    uint64_t v27 = v26->field_1e8;
    uint64_t v28 = v1 - 0x60;
    *(uint64_t*)v28 = v27;
    uint64_t v29 = runtime_mapassign_faststr(&g_7cd660, v26->field_208, *(uint64_t*)(v23 + 0x138), *(uint64_t*)(v23 + 0x140), v26, v27) /* arguments inferred */;
    *(uint64_t*)v29 = *(uint64_t*)v28 - 1 > 8 ? 9 : *(uint64_t*)v28;
    struct s_77dde0_5 *v30 = (struct s_77dde0_5 *)*(uint64_t*)v6;
    uint64_t v31 = v30->field_128;
    uint64_t v32 = *(uint64_t*)(v30->field_0 + 0x210);
    uint64_t v33 = v30->field_138;
    uint64_t v34 = v30->field_140;
    *(uint64_t*)v14 = v31;
    uint64_t v35 = runtime_mapassign_faststr(&g_7cd660, v32, v33, v34, v31) /* arguments inferred */;
    *(uint64_t*)v35 = *(uint64_t*)v14;
    struct s_77dde0_6 *v36 = (struct s_77dde0_6 *)*(uint64_t*)v6;
    uint64_t v37 = v1 - 0x48;
    *(uint64_t*)v37 = v36->field_0;
    uint64_t v38 = runtime_concatstring3(0, &g_80b830, 0x16, v36->field_138, v36->field_140, &g_805b66, 0x12) /* arguments inferred */;
    main___game__logf(*(uint64_t*)v37, v38) /* arguments inferred */;
    uint64_t *v39 = *(uint64_t **)v6;
    uint64_t v40 = v39[0x45];
    if (v40 != 0) {
        tx2_internal_miniclient___Session__SendSelect(v40, v39[0x27], v39[0x28]) /* arguments inferred */;
        v39 = *(uint64_t **)v6;
    }
    v39[0x28] = 0;
    if (g_193bc50 != 0) {
        runtime_gcWriteBarrier(0) /* arguments inferred */;
    } else {
        v39[0x27] = 0;
    }
}
