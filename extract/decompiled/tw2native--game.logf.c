struct s_79a9a0_1 {
    uint8_t pad_0[0x248];
    uint64_t field_248;
    uint8_t pad_250[8];
    uint64_t field_258;
};
// assumes: go_internal_amd64 at 6 calls with inferred arguments
uint64_t main___game__logf(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    extern uint32_t g_193bc50;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rdi;
    uint64_t v6 = rcx;
    uint64_t v7 = rbx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v7;
        *(uint64_t*)(v1 + 0x18) = v6;
        *(uint32_t*)(v1 + 0x20) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_79ab92 + 8);
        v7 = *(uint64_t*)(unknown_rsp_79ab92 + 0x10);
        v6 = *(uint64_t*)(unknown_rsp_79ab92 + 0x18);
        v5 = *(uint32_t*)(unknown_rsp_79ab92 + 0x20);
        v1 = unknown_rsp_79ab92;
        v2 = unknown_r14_79ab92;
        v3 = unknown_rbp_79ab92;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v8 = v1 + 8;
    *(uint64_t*)v8 = v4;
    uint64_t v9 = v1 + 0x20;
    *(uint32_t*)v9 = v5;
    uint64_t v10 = v1 + 0x18;
    *(uint64_t*)v10 = v6;
    uint64_t v11 = v1 + 0x10;
    *(uint64_t*)v11 = v7;
    uint64_t v14;
    uint64_t v13;
    uint64_t v12 = time_Now(v4, v7, v6, v5, &rbx=v14, &rcx=v13) /* arguments inferred */;
    uint64_t v15 = v1 - 0x38;
    *(uint128_t*)v15 = unknown_xmm15_79a9d7;
    uint64_t v16 = v1 - 0x28;
    *(uint128_t*)v16 = unknown_xmm15_79a9d7;
    uint64_t v17 = v1 - 0x18;
    *(uint128_t*)v17 = unknown_xmm15_79a9d7;
    *(uint64_t*)v15 = *(uint64_t*)v11;
    *(uint64_t*)(v1 - 0x30) = *(uint64_t*)v10;
    *(uint32_t*)v16 = *(uint32_t*)v9;
    *(uint64_t*)(v1 - 0x20) = v12;
    *(uint64_t*)v17 = v14;
    *(uint64_t*)(v1 - 0x10) = v13;
    uint64_t *v18 = *(uint64_t **)v8;
    uint64_t v19 = v18[0x4a];
    uint64_t *v20 = v18 + 0x49 /* 0x248 bytes */;
    uint64_t v21 = *v20;
    uint64_t *v22 = *(uint64_t **)(v18 + 0x4b /* 0x258 bytes */);
    uint64_t v23 = v19 + 1;
    uint64_t v24 = v1 - 0x40;
    *(uint64_t*)v24 = (uint64_t)v20;
    if ((uint64_t)v22 < v23) {
        uint64_t v25;
        v21 = runtime_growslice(&g_7dd7c0, v21, v19, v22, v23, &rbx=v19, &rcx=v25) /* arguments inferred */;
        struct s_79a9a0_1 *v26 = (struct s_79a9a0_1 *)*(uint64_t*)v8;
        v26->field_258 = v25;
        if (g_193bc50 != 0) {
            v22 = *(uint64_t **)v24;
            runtime_gcWriteBarrier(v21) /* arguments inferred */;
        } else {
            v26->field_248 = v21;
            v22 = *(uint64_t **)v24;
        }
        v18 = *(uint64_t **)v8;
        v20 = v22;
    }
    v18[0x4a] = v19 + 1;
    uint64_t v27 = (v19 + v19 * 2) << 4;
    uint128_t *v28 = (uint128_t *)(v21 + v27);
    if (g_193bc50 != 0) {
        runtime_typedmemmove(&g_7dd7c0, v28, v15, v22, v27, v28) /* arguments inferred */;
        v18 = *(uint64_t **)v8;
        v20 = *(uint64_t **)v24;
    } else {
        *v28 = *(uint128_t*)v15;
        v28[1] = *(uint128_t*)v16;
        v28[2] = *(uint128_t*)v17;
    }
    uint64_t *v29 = v18 + 0x4a /* 0x250 bytes */;
    uint64_t v30 = *v29;
    uint64_t *v31 = v18 + 0x49 /* 0x248 bytes */;
    uint64_t *v32 = v18 + 0x4b /* 0x258 bytes */;
    if ((int64_t)v30 <= 0xc) return (uint64_t)v18;
    *v29 = 0xc;
    uint64_t v33 = *v32 - v30 + 0xc;
    *v32 = v33;
    uint64_t v34 = (uint64_t)((int64_t)(0 - v33) >> 63);
    uint64_t v35 = ((((v30 + v30 * 2) << 4) - 0x240) & v34) + *v31;
    if (g_193bc50 != 0) {
        return runtime_gcWriteBarrierCX(v18, *v31, v35, v20, v34) /* arguments inferred */;
    }
    *v31 = v35;
    return (uint64_t)v18;
}
