struct s_786540_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_786540_2 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
// assumes: go_internal_amd64 at 13 calls with inferred arguments
uint64_t main_savePNG(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    uint64_t v23, v24;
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
        v4 = *(uint64_t*)(unknown_rsp_786810 + 8);
        v6 = *(uint64_t*)(unknown_rsp_786810 + 0x10);
        v5 = *(uint64_t*)(unknown_rsp_786810 + 0x18);
        v1 = unknown_rsp_786810;
        v2 = unknown_r14_786810;
        v3 = unknown_rbp_786810;
        v7 = unknown_xmm15_786810;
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
    uint64_t v12 = v1 - 0x41;
    *(uint8_t*)v12 = 0;
    uint64_t v13 = v1 - 0x30;
    *(uint128_t*)v13 = v7;
    uint64_t v14 = *(uint64_t*)v4;
    uint64_t v15 = *(uint64_t*)(v4 + 8);
    bool v16 = (int64_t)v14 < 0;
    uint64_t v17 = v16 ? v14 : 0;
    bool v18 = (int64_t)v15 < 0;
    uint64_t v19 = v18 ? v15 : 0;
    struct s_786540_1 *v20 = (struct s_786540_1 *)image_NewRGBA(v17, v19, (v16 ? 0 : v14), (v18 ? 0 : v15), v17, v19, 0) /* arguments inferred */;
    struct s_786540_2 *v21 = (struct s_786540_2 *)*(uint64_t*)v9;
    uint64_t v22 = 0;
    while (true) {
        v23 = v21->field_8;
        v24 = v21->field_0 * v23;
        if ((int64_t)v22 >= (int64_t)v24) break;
        uint64_t v25 = v22 << 2;
        if (v21->field_18 <= v25 + 2) {
            runtime_panicIndex(v25 + 2) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v26 = v20->field_0;
        uint64_t v27 = v22 * 4;
        uint8_t v28 = *(uint8_t*)(v21->field_10 + v27 + 2);
        if (v20->field_8 <= v25) {
            runtime_panicIndex(v25) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        *(uint8_t*)(v26 + v27) = v28;
        if (v21->field_18 <= v25 + 1) {
            runtime_panicIndex(v25 + 1) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint8_t v29 = *(uint8_t*)(v21->field_10 + v27 + 1);
        if (v20->field_8 <= v25 + 1) {
            runtime_panicIndex(v25 + 1) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        *(uint8_t*)(v20->field_0 + v27 + 1) = v29;
        uint64_t v30 = v21->field_10;
        if (v21->field_18 <= v25) {
            runtime_panicIndex(v25) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        if (v20->field_8 <= v25 + 2) {
            runtime_panicIndex(v25 + 2) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        *(uint8_t*)(v20->field_0 + v27 + 2) = *(uint8_t*)(v30 + v27);
        if (v20->field_8 <= v25 + 3) {
            runtime_panicIndex(v25 + 3) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        *(uint8_t*)(v20->field_0 + v27 + 3) = 0xff;
        v22 = v22 + 1;
    }
    uint64_t v31 = v1 - 0x40;
    *(uint64_t*)v31 = (uint64_t)v20;
    uint64_t v34;
    uint64_t v33;
    uint64_t v32 = os_OpenFile(*(uint64_t*)v11, *(uint64_t*)v10, 0x242, 0x1b6, v24, v23, &rbx=v34, &rcx=v33) /* arguments inferred */;
    if (v34 == 0) {
        uint64_t v35 = v1 - 0x38;
        *(uint64_t*)v35 = v32;
        uint64_t v36 = v1 - 0x20;
        *(uint128_t*)v36 = unknown_xmm15_7866ee;
        *(uint64_t*)v36 = (uint64_t)main_savePNG_func1 /* 0x786840 */;
        *(uint64_t*)(v1 - 0x18) = v32;
        *(uint64_t*)v8 = v36;
        *(uint8_t*)v12 = 1;
        uint64_t v37 = runtime_newobject(&g_7d7c80) /* arguments inferred */;
        *(uint128_t*)(v37 + 8) = unknown_xmm15_786746;
        uint64_t v39;
        uint64_t v38 = image_png___Encoder__Encode(v37, &g_aab880, *(uint64_t*)v35, &g_aac468, *(uint64_t*)v31, &rbx=v39) /* arguments inferred */;
        *(uint64_t*)v13 = v38;
        *(uint64_t*)(v1 - 0x28) = v39;
        *(uint8_t*)v12 = 0;
        ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v8))(v38) /* arguments inferred */;
        return *(uint64_t*)v13;
    }
    *(uint64_t*)v13 = v34;
    *(uint64_t*)(v1 - 0x28) = v33;
    return *(uint64_t*)v13;
}
