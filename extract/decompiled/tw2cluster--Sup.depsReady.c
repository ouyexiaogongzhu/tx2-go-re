struct s_51f980_1 {
    uint8_t pad_0[0x90];
    uint64_t field_90;
    uint64_t field_98;
};
struct s_51f980_2 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
};
// assumes: go_internal_amd64 at 3 calls with inferred arguments
uint64_t main___Sup__depsReady(uint64_t rax, uint64_t rbx) {
    uint64_t v14, v16, v18, v20, v22;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_51fab9 + 8);
        v4 = *(uint64_t*)(unknown_rsp_51fab9 + 0x10);
        v1 = unknown_rsp_51fab9;
        v2 = unknown_r14_51fab9;
        v3 = unknown_rbp_51fab9;
    }
    *(uint64_t*)(v1 - 8) = v3;
    struct s_51f980_1 *v6 = (struct s_51f980_1 *)*(uint64_t*)v4;
    uint64_t v7 = v6->field_98;
    uint64_t *v8 = v6->field_90;
    if (v7 == 0) return 1;
    uint64_t v9 = v1 + 8;
    *(uint64_t*)v9 = v5;
    uint64_t v10 = v1 - 0x30;
    *(uint64_t*)v10 = v7;
    uint64_t v11 = 0;
    while (true) {
        uint64_t v12 = v1 - 0x38;
        *(uint64_t*)v12 = v11;
        uint64_t v13 = v1 - 0x10;
        *(uint64_t*)v13 = (uint64_t)v8;
        v14 = *v8;
        uint64_t v15 = v1 - 0x20;
        *(uint64_t*)v15 = v14;
        v16 = v8[1];
        uint64_t v17 = v1 - 0x50;
        *(uint64_t*)v17 = v16;
        v18 = *(uint64_t*)(v5 + 0x80);
        uint64_t v19 = v1 - 0x18;
        *(uint64_t*)v19 = v18;
        v20 = *(uint64_t*)(v5 + 0x88);
        uint64_t v21 = v1 - 0x40;
        *(uint64_t*)v21 = v20;
        v22 = 0;
        while ((int64_t)v22 < (int64_t)v20) {
            uint64_t v23 = *(uint64_t*)(v18 + v22 * 8);
            struct s_51f980_2 *v24 = (struct s_51f980_2 *)*(uint64_t*)v23;
            uint64_t v25 = v24->field_10;
            uint64_t v26 = v24->field_8;
            if (v25 == v16) {
                uint64_t v27 = v1 - 0x48;
                *(uint64_t*)v27 = v22;
                uint64_t v28 = v1 - 0x28;
                *(uint64_t*)v28 = v23;
                uint8_t v29 = runtime_memequal(v26, v14, v25, v16, v7, v18, v20, v22, v23) /* arguments inferred */;
                if (v29 != 0) {
                    if ((uint8_t)main___svcState__running(*(uint64_t*)v28) /* arguments inferred */ == 0) return 0;
                    v5 = *(uint64_t*)v9;
                    v11 = *(uint64_t*)v12;
                    v8 = *(uint64_t **)v13;
                    v7 = *(uint64_t*)v10;
                    break;
                }
                v5 = *(uint64_t*)v9;
                v11 = *(uint64_t*)v12;
                v8 = *(uint64_t **)v13;
                v14 = *(uint64_t*)v15;
                v7 = *(uint64_t*)v10;
                v16 = *(uint64_t*)v17;
                v18 = *(uint64_t*)v19;
                v20 = *(uint64_t*)v21;
                v22 = *(uint64_t*)v27;
            }
            v22 = v22 + 1;
        }
        v11 = v11 + 1;
        if ((int64_t)v7 <= (int64_t)v11) return 1;
        v8 = v8 + 2 /* 0x10 bytes */;
    }
}
