struct s_a0f440_1 {
    struct s_a0f440_2 *field_0;
    uint64_t field_8;
};
struct s_a0f440_2 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 26 calls with inferred arguments
uint64_t tx2_internal_server___Server__gmMux_func8(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint32_t g_19d7cc0;
    uint64_t v8, v17, v18;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    uint64_t v6 = rdx;
    uint64_t v7 = rcx;
    while (true) {
        v8 = v1 - 0x10;
        if (v8 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v7;
        runtime_morestack(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_a0f7d2 + 8);
        v4 = *(uint64_t*)(unknown_rsp_a0f7d2 + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_a0f7d2 + 0x18);
        v1 = unknown_rsp_a0f7d2;
        v2 = unknown_r14_a0f7d2;
        v3 = unknown_rbp_a0f7d2;
        v6 = unknown_rdx_a0f7d2;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v9 = v1 + 0x10;
    *(uint64_t*)v9 = v4;
    uint64_t v10 = v1 + 8;
    *(uint64_t*)v10 = v5;
    uint64_t v11 = v1 - 0x48;
    *(uint64_t*)v11 = *(uint64_t*)(v6 + 0x10);
    uint64_t v12 = v1 - 0x40;
    *(uint64_t*)v12 = *(uint64_t*)(v6 + 8);
    uint64_t v13 = *(uint64_t*)(v7 + 0x10);
    uint64_t v14 = net_url___URL__Query(v13, v4, v13) /* arguments inferred */;
    if (v14 != 0) {
        struct s_a0f440_1 *v15 = (struct s_a0f440_1 *)runtime_mapaccess1_faststr(&g_c9bd40, v14, &g_cd164a, 4) /* arguments inferred */;
        struct s_a0f440_2 *v16 = v15->field_0;
        if (v15->field_8 != 0) {
            v17 = v16->field_8;
            v18 = v16->field_0;
        } else {
            v18 = 0;
            v17 = 0;
        }
    } else {
        v18 = 0;
        v17 = 0;
    }
    uint64_t v19;
    uint64_t v22;
    uint64_t v23;
    uint64_t v21;
    uint64_t v24;
    uint64_t v25;
    uint64_t v20 = tx2_internal_server___Server__gmOnlineSkills(*(uint64_t*)v12, v18, v17, &rbx=v19, &rcx=v22, &rdi=v23, &rsi=v21, &r8=v24, &r9=v25) /* arguments inferred */;
    if (v24 == 0) {
        uint64_t v26 = v1 - 0x60;
        *(uint64_t*)v26 = v22;
        uint64_t v27 = v1 - 0x68;
        *(uint64_t*)v27 = v19;
        uint64_t v28 = v1 - 0x20;
        *(uint64_t*)v28 = v20;
        uint64_t v29 = v1 - 0x50;
        *(uint64_t*)v29 = v21;
        uint64_t v30 = v1 - 0x30;
        *(uint64_t*)v30 = v23;
        uint64_t v31 = runtime_makemap_small(v20) /* arguments inferred */;
        uint64_t v32 = v1 - 0x28;
        *(uint64_t*)v32 = v31;
        uint64_t *v33 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, v31, &g_cd08cc, 2) /* arguments inferred */;
        *v33 = (uint64_t)&g_c40d60;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierCX(v33) /* arguments inferred */;
        } else {
            v33[1] = (uint64_t)&g_1401908;
        }
        uint64_t v34 = runtime_convTstring(*(uint64_t*)v30, *(uint64_t*)v29) /* arguments inferred */;
        uint64_t v35 = v1 - 0x18;
        *(uint64_t*)v35 = v34;
        uint64_t *v36 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v32, &g_cd2cbd, 6) /* arguments inferred */;
        *v36 = (uint64_t)&g_c42c20;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierDX(v36) /* arguments inferred */;
        } else {
            v36[1] = *(uint64_t*)v35;
        }
        *(uint64_t*)v35 = runtime_convTslice(*(uint64_t*)v28, *(uint64_t*)v27, *(uint64_t*)v26) /* arguments inferred */;
        uint64_t *v37 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v32, &g_cd2bd9, 6) /* arguments inferred */;
        *v37 = (uint64_t)&g_c3f7c0;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierR8(v37) /* arguments inferred */;
        } else {
            v37[1] = *(uint64_t*)v35;
        }
        uint64_t v38 = *(uint64_t*)(*(uint64_t*)v11);
        return ((uint64_t (*)())v38)(*(uint64_t*)v10, *(uint64_t*)v9, 0xc8, &g_c5a920, *(uint64_t*)v32, v38) /* arguments inferred */;
    }
    uint64_t v39 = v1 - 0x58;
    *(uint64_t*)v39 = v24;
    uint64_t v40 = v1 - 0x38;
    *(uint64_t*)v40 = v25;
    uint64_t v41 = runtime_makemap_small(v20) /* arguments inferred */;
    *(uint64_t*)v8 = v41;
    uint64_t *v42 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, v41, &g_cd08cc, 2) /* arguments inferred */;
    *v42 = (uint64_t)&g_c40d60;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierCX(v42) /* arguments inferred */;
    } else {
        v42[1] = (uint64_t)&g_1401900;
    }
    uint64_t v43 = ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v39 + 0x18))(*(uint64_t*)v40) /* arguments inferred */;
    uint64_t v44 = runtime_convTstring(v43) /* arguments inferred */;
    uint64_t v45 = v1 - 0x18;
    *(uint64_t*)v45 = v44;
    uint64_t *v46 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v8, &g_cd0d42, 3) /* arguments inferred */;
    *v46 = (uint64_t)&g_c42c20;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierCX(v46) /* arguments inferred */;
    } else {
        v46[1] = *(uint64_t*)v45;
    }
    uint64_t v47 = tx2_internal_server___Server__gmOnlineNames(*(uint64_t*)v12) /* arguments inferred */;
    *(uint64_t*)v45 = runtime_convTslice(v47) /* arguments inferred */;
    uint64_t *v48 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v8, &g_cd2a71, 6) /* arguments inferred */;
    *v48 = (uint64_t)&g_c3e500;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierR8(v48) /* arguments inferred */;
    } else {
        v48[1] = *(uint64_t*)v45;
    }
    uint64_t v49 = *(uint64_t*)(*(uint64_t*)v11);
    return ((uint64_t (*)())v49)(*(uint64_t*)v10, *(uint64_t*)v9, 0x190, &g_c5a920, *(uint64_t*)v8, v49) /* arguments inferred */;
}
