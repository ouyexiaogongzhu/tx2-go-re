struct s_8c7940_1 {
    uint8_t pad_0[0x38];
    uint64_t field_38;
    uint64_t field_40;
};
struct s_8c7940_2 {
    uint8_t pad_0[0x38];
    uint64_t field_38;
    uint64_t field_40;
};
// assumes: go_internal_amd64 at 12 calls with inferred arguments
uint64_t main___gmServer__mux_func2(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint32_t g_e0ff30;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rcx;
    uint64_t v5 = rbx;
    uint64_t v6 = rax;
    uint64_t v7 = rdx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v6;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v4;
        runtime_morestack(/* unknown arguments */);
        v6 = *(uint64_t*)(unknown_rsp_8c7af0 + 8);
        v5 = *(uint64_t*)(unknown_rsp_8c7af0 + 0x10);
        v4 = *(uint64_t*)(unknown_rsp_8c7af0 + 0x18);
        v1 = unknown_rsp_8c7af0;
        v2 = unknown_r14_8c7af0;
        v3 = unknown_rbp_8c7af0;
        v7 = unknown_rdx_8c7af0;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v8 = v1 + 0x18;
    *(uint64_t*)v8 = v4;
    uint64_t v9 = v1 + 0x10;
    *(uint64_t*)v9 = v5;
    uint64_t v10 = v1 + 8;
    *(uint64_t*)v10 = v6;
    uint64_t v11 = v1 - 0x20;
    *(uint64_t*)v11 = *(uint64_t*)(v7 + 8);
    uint64_t v12 = runtime_makemap_small(v6, v5, v4) /* arguments inferred */;
    uint64_t v13 = v1 - 0x10;
    *(uint64_t*)v13 = v12;
    uint64_t *v14 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, v12, &g_94c153, 2) /* arguments inferred */;
    *v14 = (uint64_t)&g_8ea1c0;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v14) /* arguments inferred */;
    } else {
        v14[1] = (uint64_t)&g_d81120;
    }
    struct s_8c7940_1 *v15 = (struct s_8c7940_1 *)*(uint64_t*)(*(uint64_t*)v8 + 0x10);
    uint64_t v16 = runtime_concatstring3(0, &g_963e89, 0x1b, v15->field_38, v15->field_40, &g_971e9a, 0x46, v15) /* arguments inferred */;
    uint64_t v17 = runtime_convTstring(v16) /* arguments inferred */;
    uint64_t v18 = v1 - 0x18;
    *(uint64_t*)v18 = v17;
    uint64_t *v19 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v13, &g_94c540, 3) /* arguments inferred */;
    *v19 = (uint64_t)&g_8ec380;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierCX(v19) /* arguments inferred */;
    } else {
        v19[1] = *(uint64_t*)v18;
    }
    struct s_8c7940_2 *v20 = (struct s_8c7940_2 *)*(uint64_t*)(*(uint64_t*)v8 + 0x10);
    *(uint64_t*)v18 = runtime_convTstring(v20->field_38, v20->field_40, v20) /* arguments inferred */;
    uint64_t *v21 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v13, &g_94cb2f, 4) /* arguments inferred */;
    *v21 = (uint64_t)&g_8ec380;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v21) /* arguments inferred */;
    } else {
        v21[1] = *(uint64_t*)v18;
    }
    return main___gmServer__writeJSON(*(uint64_t*)v11, *(uint64_t*)v10, *(uint64_t*)v9, 0x194, &g_8fd7e0, *(uint64_t*)v13) /* arguments inferred */;
}
