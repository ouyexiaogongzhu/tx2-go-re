struct s_8bdbe0_1 {
    uint16_t field_0;
    uint8_t field_2;
};
// assumes: go_internal_amd64 at 8 calls with inferred arguments
uint64_t main___gmServer__mux_func17(uint64_t rax, uint64_t rbx, uint64_t *rcx) {
    extern uint32_t g_e0ff30;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    uint64_t v6 = rdx;
    uint64_t *v7 = rcx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = (uint64_t)v7;
        runtime_morestack(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_8bdd2e + 8);
        v4 = *(uint64_t*)(unknown_rsp_8bdd2e + 0x10);
        v7 = *(uint64_t **)(unknown_rsp_8bdd2e + 0x18);
        v1 = unknown_rsp_8bdd2e;
        v2 = unknown_r14_8bdd2e;
        v3 = unknown_rbp_8bdd2e;
        v6 = unknown_rdx_8bdd2e;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v8 = v1 + 0x10;
    *(uint64_t*)v8 = v4;
    uint64_t v9 = v1 + 8;
    *(uint64_t*)v9 = v5;
    uint64_t v10 = *(uint64_t*)(v6 + 8);
    uint64_t v11 = v1 - 0x18;
    *(uint64_t*)v11 = v10;
    struct s_8bdbe0_1 *v12 = (struct s_8bdbe0_1 *)*v7;
    if (v7[1] == 3 && v12->field_0 == 0x4547 && v12->field_2 == 0x54) {
        return main___gmServer__firstLive(v10, v5, v4, &g_956f45, 0x12, v12) /* arguments inferred */;
    }
    uint64_t v13 = runtime_makemap_small(v5, v4, v7) /* arguments inferred */;
    uint64_t v14 = v1 - 0x10;
    *(uint64_t*)v14 = v13;
    uint64_t *v15 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, v13, &g_94c153, 2) /* arguments inferred */;
    *v15 = (uint64_t)&g_8ea1c0;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v15) /* arguments inferred */;
    } else {
        v15[1] = (uint64_t)&g_d81120;
    }
    uint64_t *v16 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v14, &g_94c540, 3) /* arguments inferred */;
    *v16 = (uint64_t)&g_8ec380;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v16) /* arguments inferred */;
    } else {
        v16[1] = (uint64_t)&g_aaacb0;
    }
    return main___gmServer__writeJSON(*(uint64_t*)v11, *(uint64_t*)v9, *(uint64_t*)v8, 0x195, &g_8fd7e0, *(uint64_t*)v14) /* arguments inferred */;
}
