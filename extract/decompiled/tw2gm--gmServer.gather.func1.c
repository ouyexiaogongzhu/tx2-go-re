struct s_8b5700_1 {
    uint8_t pad_0[0x10];
    uint64_t field_10;
    uint64_t field_18;
};
// assumes: go_internal_amd64 at 6 calls with inferred arguments
uint64_t main___gmServer__gather_func1(uint64_t rax) {
    extern uint32_t g_e0ff30;
    uint64_t v7;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdx;
    uint128_t v5 = xmm15;
    uint64_t v6 = rax;
    while (true) {
        v7 = v1 - 0x20;
        if (v7 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v6;
        runtime_morestack(/* unknown arguments */);
        v6 = *(uint64_t*)(unknown_rsp_8b5873 + 8);
        v1 = unknown_rsp_8b5873;
        v2 = unknown_r14_8b5873;
        v3 = unknown_rbp_8b5873;
        v4 = unknown_rdx_8b5873;
        v5 = unknown_xmm15_8b5873;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v8 = v1 - 0x10;
    *(uint64_t*)v8 = 0;
    uint64_t v9 = v1 - 0x59;
    *(uint8_t*)v9 = 0;
    struct s_8b5700_1 *v10 = (struct s_8b5700_1 *)*(uint64_t*)(v4 + 0x10);
    uint64_t v11 = *(uint64_t*)(v4 + 0x28);
    uint64_t v12 = *(uint64_t*)(v4 + 0x30);
    uint64_t v13 = *(uint64_t*)(v4 + 0x18);
    uint64_t v14 = *(uint64_t*)(v4 + 0x20);
    uint64_t v15 = v1 - 0x48;
    uint64_t v16 = *(uint64_t*)(v4 + 8);
    *(uint128_t*)v15 = v5;
    *(uint64_t*)v15 = (uint64_t)main___gmServer__gather_func1_1 /* 0x8b58a0 */;
    *(uint64_t*)(v1 - 0x40) = v16;
    *(uint64_t*)v8 = v15;
    *(uint8_t*)v9 = 1;
    uint64_t *v17 = v10->field_10;
    if (v6 >= v10->field_18) {
        runtime_panicIndex(v6) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v18 = v1 + 8;
    *(uint64_t*)v18 = v6;
    uint64_t v19 = v1 - 0x58;
    *(uint64_t*)v19 = v12;
    uint64_t v20 = v1 - 0x50;
    *(uint64_t*)v20 = v11;
    uint64_t *v21 = v17 + (v6 + v6 * 4);
    uint64_t v22 = v1 - 0x38;
    *(uint64_t*)v22 = *v21;
    uint64_t v23 = v1 - 0x30;
    *(uint128_t*)v23 = *(uint128_t*)(v21 + 1 /* 8 bytes */);
    *(uint128_t*)v7 = *(uint128_t*)(v21 + 3 /* 0x18 bytes */);
    uint8_t v25;
    uint64_t v24 = main___gmServer__getOne(v10, *(uint32_t*)v22, *(uint64_t*)v23, *(uint64_t*)(v1 - 0x28), *(uint64_t*)v7, *(uint64_t*)(v1 - 0x18), v13, v14, v10, &rbx=v25) /* arguments inferred */;
    if (v25 != 0) {
        uint64_t v26 = *(uint64_t*)v18;
        if (v26 >= *(uint64_t*)v19) {
            runtime_panicIndex(v26, v26, *(uint64_t*)v19) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v27 = *(uint64_t*)v20 + v26 * 8;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrier(v24, v26, *(uint64_t*)v20, v27) /* arguments inferred */;
        } else {
            *(uint64_t*)v27 = v24;
        }
    }
    *(uint8_t*)v9 = 0;
    uint64_t v28 = *(uint64_t*)(*(uint64_t*)v8);
    return ((uint64_t (*)())v28)(v28) /* arguments inferred */;
}
