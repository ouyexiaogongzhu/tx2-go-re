struct s_77ee60_1 {
    uint8_t pad_0[0x28];
    uint64_t field_28;
    uint8_t pad_30[8];
    uint64_t field_38;
    uint64_t field_40;
};
struct s_77ee60_2 {
    uint8_t pad_0[0x38];
    uint64_t field_38;
    uint64_t field_40;
};
struct s_77ee60_3 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_77ee60_4 {
    uint8_t pad_0[0x38];
    uint64_t field_38;
    uint64_t field_40;
};
// assumes: go_internal_amd64 at 15 calls with inferred arguments
uint64_t main___app__capture(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint64_t g_18e3dc0;
    uint64_t v28, v29;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rcx;
    uint64_t v6 = rbx;
    uint128_t v7 = xmm15;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v6;
        *(uint64_t*)(v1 + 0x18) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_77f170 + 8);
        v6 = *(uint64_t*)(unknown_rsp_77f170 + 0x10);
        v5 = *(uint64_t*)(unknown_rsp_77f170 + 0x18);
        v1 = unknown_rsp_77f170;
        v2 = unknown_r14_77f170;
        v3 = unknown_rbp_77f170;
        v7 = unknown_xmm15_77f170;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v8 = v1 - 0x10;
    *(uint64_t*)v8 = 0;
    uint64_t v9 = v1 + 8;
    *(uint64_t*)v9 = v4;
    uint64_t v10 = v1 + 0x18;
    *(uint64_t*)v10 = v5;
    uint64_t v11 = v1 + 0x10;
    *(uint64_t*)v11 = v6;
    uint64_t v12 = v1 - 0x51;
    *(uint8_t*)v12 = 0;
    uint64_t v13 = v1 - 0x30;
    *(uint128_t*)v13 = v7;
    syscall___LazyProc__Call(g_18e3dc0, 0, 0, 0) /* arguments inferred */;
    struct s_77ee60_1 *v14 = (struct s_77ee60_1 *)*(uint64_t*)v9;
    uint64_t v15 = v14->field_28;
    uint64_t v16 = v1 - 0x40;
    *(uint64_t*)v16 = v15;
    uint64_t v17 = (v14->field_38 * v14->field_40) << 2;
    uint64_t v18 = v1 - 0x50;
    *(uint64_t*)v18 = v17;
    runtime_unsafeslice(&g_7c35c0, v15, v17) /* arguments inferred */;
    struct s_77ee60_2 *v19 = (struct s_77ee60_2 *)*(uint64_t*)v9;
    bool v20 = (int64_t)v19->field_38 < 0;
    bool v21 = (int64_t)v19->field_40 < 0;
    uint64_t v22 = v21 ? 0 : v19->field_40;
    struct s_77ee60_3 *v23 = (struct s_77ee60_3 *)image_NewRGBA((v20 ? v19->field_38 : 0), (v21 ? v19->field_40 : 0), (v20 ? 0 : v19->field_38), v22, 0) /* arguments inferred */;
    struct s_77ee60_4 *v24 = (struct s_77ee60_4 *)*(uint64_t*)v9;
    uint64_t v25 = *(uint64_t*)v16;
    uint64_t v26 = *(uint64_t*)v18;
    uint64_t v27 = 0;
    while (true) {
        v28 = v24->field_38;
        v29 = v24->field_40 * v28;
        if ((int64_t)v27 >= (int64_t)v29) break;
        uint64_t v30 = v27 << 2;
        if (v26 <= v30 + 2) {
            runtime_panicIndex(v30 + 2) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v31 = v23->field_0;
        uint64_t v32 = v27 * 4;
        uint8_t *v33 = (uint8_t *)(v25 + v32);
        if (v23->field_8 <= v30) {
            runtime_panicIndex(v30) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        *(uint8_t*)(v31 + v32) = v33[2];
        if (v26 <= v30 + 1) {
            runtime_panicIndex(v30 + 1) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        if (v23->field_8 <= v30 + 1) {
            runtime_panicIndex(v30 + 1) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        *(uint8_t*)(v23->field_0 + v32 + 1) = v33[1];
        if (v30 >= v26) {
            runtime_panicIndex(v30) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        if (v23->field_8 <= v30 + 2) {
            runtime_panicIndex(v30 + 2) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        *(uint8_t*)(v23->field_0 + v32 + 2) = *v33;
        if (v23->field_8 <= v30 + 3) {
            runtime_panicIndex(v30 + 3) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        *(uint8_t*)(v23->field_0 + v32 + 3) = 0xff;
        v27 = v27 + 1;
    }
    uint64_t v34 = v1 - 0x48;
    *(uint64_t*)v34 = (uint64_t)v23;
    uint64_t v37;
    uint64_t v36;
    uint64_t v35 = os_OpenFile(*(uint64_t*)v11, *(uint64_t*)v10, 0x242, 0x1b6, v25, v26, v28, v29, &rbx=v37, &rcx=v36) /* arguments inferred */;
    if (v37 == 0) {
        uint64_t v38 = v1 - 0x38;
        *(uint64_t*)v38 = v35;
        uint64_t v39 = v1 - 0x20;
        *(uint128_t*)v39 = unknown_xmm15_77f04e;
        *(uint64_t*)v39 = (uint64_t)main___app__capture_func1 /* 0x77f1a0 */;
        *(uint64_t*)(v1 - 0x18) = v35;
        *(uint64_t*)v8 = v39;
        *(uint8_t*)v12 = 1;
        uint64_t v40 = runtime_newobject(&g_7d7c80) /* arguments inferred */;
        *(uint128_t*)(v40 + 8) = unknown_xmm15_77f0a6;
        uint64_t v42;
        uint64_t v41 = image_png___Encoder__Encode(v40, &g_aab880, *(uint64_t*)v38, &g_aac468, *(uint64_t*)v34, &rbx=v42) /* arguments inferred */;
        *(uint64_t*)v13 = v41;
        *(uint64_t*)(v1 - 0x28) = v42;
        *(uint8_t*)v12 = 0;
        ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v8))(v41) /* arguments inferred */;
        return *(uint64_t*)v13;
    }
    *(uint64_t*)v13 = v37;
    *(uint64_t*)(v1 - 0x28) = v36;
    return *(uint64_t*)v13;
}
