// assumes: go_internal_amd64 at 16 calls with inferred arguments
uint64_t tx2_internal_server___Server__gmMux_func12(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint32_t g_19d7cc0;
    uint64_t v8, v20, v21, v22, v26, v30, v37;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    uint64_t v6 = rdx;
    uint64_t v7 = rcx;
    while (true) {
        v8 = v1 - 0x110;
        if (v8 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v7;
        runtime_morestack(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_a0e50d + 8);
        v4 = *(uint64_t*)(unknown_rsp_a0e50d + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_a0e50d + 0x18);
        v1 = unknown_rsp_a0e50d;
        v2 = unknown_r14_a0e50d;
        v3 = unknown_rbp_a0e50d;
        v6 = unknown_rdx_a0e50d;
    }
    uint64_t v9 = v1 - 8;
    *(uint64_t*)v9 = v3;
    uint64_t v10 = v1 + 0x10;
    *(uint64_t*)v10 = v4;
    uint64_t v11 = v1 + 8;
    *(uint64_t*)v11 = v5;
    uint64_t v12 = *(uint64_t*)(v6 + 8);
    uint64_t v13 = v1 - 0x128;
    *(uint64_t*)v13 = v12;
    uint64_t v14;
    uint64_t v15 = tx2_internal_monsterdata_All(v5, v4, v12, &rbx=v14) /* arguments inferred */;
    uint64_t v16 = v1 - 0x118;
    *(uint64_t*)v16 = v15;
    uint64_t v17 = v1 - 0x148;
    *(uint64_t*)v17 = v14;
    uint64_t v18 = runtime_makeslice(&g_c99660, 0, /*?*/ v14) /* arguments inferred */;
    uint64_t v19 = *(uint64_t*)v17;
    if (v19 == 0) {
        v20 = 0;
    } else {
        v21 = *(uint64_t*)v16;
        v22 = 0;
        v20 = 0;
        while (true) {
            uint64_t v23 = v1 - 0x130;
            *(uint64_t*)v23 = v22;
            *(uint64_t*)v8 = v21;
            uint64_t v24 = v1 - 0xd0;
            *(uint64_t*)v24 = *(uint64_t*)v21;
            uint64_t v25 = v1 - 0x1a0;
            *(uint64_t*)v25 = v9;
            v18 = sub_465938(v18, &rbx=v26) /* arguments inferred */;
            v9 = *(uint64_t*)v25;
            uint64_t v27 = v1 - 0xf8;
            *(uint128_t*)v27 = unknown_xmm15_a0e3aa;
            uint64_t v28 = v1 - 0xf0;
            *(uint128_t*)v28 = unknown_xmm15_a0e3aa;
            uint64_t v29 = v1 - 0xe0;
            *(uint128_t*)v29 = unknown_xmm15_a0e3aa;
            *(uint64_t*)v27 = *(uint64_t*)v24;
            *(uint64_t*)v28 = *(uint64_t*)(v1 - 0xc8);
            *(uint64_t*)(v1 - 0xe8) = *(uint64_t*)(v1 - 0xc0);
            *(uint64_t*)v29 = *(uint64_t*)(v1 - 0xb8);
            *(uint64_t*)(v1 - 0xd8) = *(uint64_t*)(v1 - 0xb0);
            v30 = v20 + 1;
            if (v19 < v30) {
                uint64_t v31 = v1 - 0x138;
                *(uint64_t*)v31 = v20;
                uint64_t v32;
                v18 = runtime_growslice(&g_c99660, v18, v20, &rbx=v32, &rcx=v19) /* arguments inferred */;
                v30 = v32 + 1;
                v21 = *(uint64_t*)v8;
                v26 = *(uint64_t*)v17;
                v20 = *(uint64_t*)v31;
                v22 = *(uint64_t*)v23;
            }
            uint64_t v33 = v18 + (v20 + v20 * 4) * 8;
            if (g_19d7cc0 != 0) {
                uint64_t v34 = v1 - 0x120;
                *(uint64_t*)v34 = v18;
                uint64_t v35 = v1 - 0x150;
                *(uint64_t*)v35 = v30;
                uint64_t v36 = v1 - 0x140;
                *(uint64_t*)v36 = v19;
                runtime_typedmemmove(&g_c99660, v33, v27) /* arguments inferred */;
                v18 = *(uint64_t*)v34;
                v19 = *(uint64_t*)v36;
                v21 = *(uint64_t*)v8;
                v26 = *(uint64_t*)v17;
                v20 = *(uint64_t*)v35;
                v37 = *(uint64_t*)v23;
            } else {
                *(uint64_t*)v33 = *(uint64_t*)v27;
                *(uint128_t*)(v33 + 8) = *(uint128_t*)v28;
                *(uint128_t*)(v33 + 0x18) = *(uint128_t*)v29;
                v20 = v30;
                v37 = v22;
            }
            v22 = v37 + 1;
            if ((int64_t)v26 <= (int64_t)v22) break;
            v21 = v21 + 0xc8;
        }
    }
    *(uint64_t*)v17 = v19;
    uint64_t v38 = v1 - 0x150;
    *(uint64_t*)v38 = v20;
    uint64_t v39 = v1 - 0x120;
    *(uint64_t*)v39 = v18;
    uint64_t v40 = runtime_makemap_small(v18) /* arguments inferred */;
    uint64_t v41 = v1 - 0x100;
    *(uint64_t*)v41 = v40;
    uint64_t *v42 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, v40, &g_cd08cc, 2) /* arguments inferred */;
    *v42 = (uint64_t)&g_c40d60;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierCX(v42) /* arguments inferred */;
    } else {
        v42[1] = (uint64_t)&g_1401908;
    }
    uint64_t v43 = runtime_convT64(*(uint64_t*)v38) /* arguments inferred */;
    uint64_t v44 = v1 - 0x108;
    *(uint64_t*)v44 = v43;
    uint64_t *v45 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v41, &g_cd216b, 5) /* arguments inferred */;
    *v45 = (uint64_t)&g_c42360;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierDX(v45) /* arguments inferred */;
    } else {
        v45[1] = *(uint64_t*)v44;
    }
    *(uint64_t*)v44 = runtime_convTslice(*(uint64_t*)v39, *(uint64_t*)v38, *(uint64_t*)v17) /* arguments inferred */;
    uint64_t *v46 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v41, &g_cd4b6e, 8) /* arguments inferred */;
    *v46 = (uint64_t)&g_c3f6c0;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierR8(v46) /* arguments inferred */;
    } else {
        v46[1] = *(uint64_t*)v44;
    }
    uint64_t v47 = *(uint64_t*)(*(uint64_t*)v13);
    return ((uint64_t (*)())v47)(*(uint64_t*)v11, *(uint64_t*)v10, 0xc8, &g_c5a920, *(uint64_t*)v41, v47) /* arguments inferred */;
}
