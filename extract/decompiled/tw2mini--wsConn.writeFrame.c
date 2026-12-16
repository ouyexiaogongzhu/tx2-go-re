struct s_881b40_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_881b40_2 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 9 calls with inferred arguments; 1 store overwritten before any read not shown; the return value is not shown: every call in the image (4 sites) overwrites the result registers before reading them
void main___wsConn__writeFrame(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi) {
    extern uint64_t g_d2c750, g_d2c758;
    uint64_t v28, v35;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    uint64_t v6 = rcx;
    uint64_t v7 = rdi;
    uint64_t v8 = rsi;
    uint128_t v9 = xmm15;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint8_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v6;
        *(uint64_t*)(v1 + 0x20) = v7;
        *(uint64_t*)(v1 + 0x28) = v8;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_881de0 + 8);
        v5 = *(uint8_t*)(unknown_rsp_881de0 + 0x10);
        v6 = *(uint64_t*)(unknown_rsp_881de0 + 0x18);
        v7 = *(uint64_t*)(unknown_rsp_881de0 + 0x20);
        v8 = *(uint64_t*)(unknown_rsp_881de0 + 0x28);
        v1 = unknown_rsp_881de0;
        v2 = unknown_r14_881de0;
        v3 = unknown_rbp_881de0;
        v9 = unknown_xmm15_881de0;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v10 = v1 - 0x10;
    *(uint64_t*)v10 = 0;
    uint64_t v11 = v1 + 8;
    *(uint64_t*)v11 = v4;
    uint64_t v12 = v1 + 0x10;
    *(uint8_t*)v12 = v5;
    uint64_t v13 = v1 + 0x18;
    *(uint64_t*)v13 = v6;
    uint64_t v14 = v1 + 0x20;
    *(uint64_t*)v14 = v7;
    uint64_t v15 = v1 + 0x28;
    *(uint64_t*)v15 = v8;
    uint64_t v16 = v1 - 0x41;
    *(uint8_t*)v16 = 0;
    uint64_t v17 = v1 - 0x30;
    *(uint128_t*)v17 = v9;
    uint64_t v18 = v4 + 0x18;
    uint32_t v19 = *(uint32_t*)v18;
    bool v20 = v19 == 0;
    *(uint32_t*)v18 = v20 ? 1 : v19;
    if (!v20) {
        uint64_t v21 = v1 - 0x38;
        *(uint64_t*)v21 = v18;
        sync___Mutex__lockSlow(v18, v5, v6, v7, v8, v20) /* arguments inferred */;
        v18 = *(uint64_t*)v21;
        v4 = *(uint64_t*)v11;
        v5 = *(uint8_t*)v12;
        v8 = *(uint64_t*)v15;
        v7 = *(uint64_t*)v14;
        v9 = unknown_xmm15_881bb3;
    }
    uint64_t v22 = v1 - 0x20;
    *(uint128_t*)v22 = v9;
    *(uint64_t*)v22 = (uint64_t)main___wsConn__writeFrame_func1 /* 0x881e20 */;
    *(uint64_t*)(v1 - 0x18) = v18;
    *(uint64_t*)v10 = v22;
    *(uint8_t*)v16 = 1;
    if (*(uint8_t*)(v4 + 0x20) != 0) {
        uint64_t v23 = g_d2c758;
        *(uint64_t*)v17 = g_d2c750;
        *(uint64_t*)(v1 - 0x28) = v23;
        *(uint8_t*)v16 = 0;
        uint64_t v24 = *(uint64_t*)(*(uint64_t*)v10);
        ((uint64_t (*)())v24)(v24, v5, v23, v7, v8, v22) /* arguments inferred */;
        return;
    }
    uint8_t *v25 = (uint8_t *)runtime_makeslice(&g_8a0fa0, 0, 0xa, v7, v8, v22) /* arguments inferred */;
    *v25 = *(uint8_t*)v12 | 0x80;
    uint64_t v26 = *(uint64_t*)v14;
    if ((int64_t)v26 >= 0x7e) {
        if ((int64_t)v26 > 0xffff) {
            v25[1] = 0x7f;
            uint64_t v27 = v1 - 0x40;
            *(uint64_t*)v27 = __byte_swap_lane_bits64_64(v26);
            *(uint64_t*)(v25 + 2) = *(uint64_t*)v27;
            v28 = 0xa;
        } else {
            v25[1] = 0x7e;
            v25[2] = (uint64_t)((int64_t)v26 >> 8);
            v25[3] = v26;
            v28 = 4;
        }
    } else {
        v25[1] = v26;
        v28 = 2;
    }
    struct s_881b40_1 *v29 = (struct s_881b40_1 *)*(uint64_t*)v11;
    uint64_t v30 = *(uint64_t*)(v29->field_0 + 0x50);
    uint64_t v31;
    uint64_t v32;
    uint64_t v33;
    ((uint64_t (*)())v30)(v29->field_8, v25, v28, 0xa, v30, v29->field_8, &rbx=v31, &rcx=v32, &r8=v33) /* arguments inferred */;
    if (v31 != 0) {
        *(uint64_t*)v17 = v31;
        *(uint64_t*)(v1 - 0x28) = v32;
        *(uint8_t*)v16 = 0;
        uint64_t v34 = *(uint64_t*)(*(uint64_t*)v10);
        ((uint64_t (*)())v34)(v34) /* arguments inferred */;
        return;
    }
    if (*(uint64_t*)v14 == 0) {
        *(uint128_t*)v17 = unknown_xmm15_881ca8;
        *(uint8_t*)v16 = 0;
        v35 = *(uint64_t*)(*(uint64_t*)v10);
        ((uint64_t (*)())v35)(v35) /* arguments inferred */;
        return;
    }
    struct s_881b40_2 *v36 = (struct s_881b40_2 *)*(uint64_t*)v11;
    uint64_t *v37 = v36->field_0;
    uint64_t v38;
    uint64_t v39;
    ((uint64_t (*)())v37[0xa])(v36->field_8, *(uint64_t*)v13, *(uint64_t*)v14, *(uint64_t*)v15, v37, /*?*/ v33, &rbx=v38, &rcx=v39) /* arguments inferred */;
    if (v38 == 0) {
        *(uint128_t*)v17 = unknown_xmm15_881ca8;
        *(uint8_t*)v16 = 0;
        v35 = *(uint64_t*)(*(uint64_t*)v10);
        ((uint64_t (*)())v35)(v35) /* arguments inferred */;
        return;
    }
    *(uint64_t*)v17 = v38;
    *(uint64_t*)(v1 - 0x28) = v39;
    *(uint8_t*)v16 = 0;
    uint64_t v40 = *(uint64_t*)(*(uint64_t*)v10);
    ((uint64_t (*)())v40)(v40) /* arguments inferred */;
}
