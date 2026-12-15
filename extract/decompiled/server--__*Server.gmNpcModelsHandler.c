// assumes: go_internal_amd64 at 28 calls with inferred arguments
uint64_t tx2_internal_server___Server__gmNpcModelsHandler(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    extern uint32_t g_19d7cc0;
    uint64_t v8, v47;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rcx;
    uint64_t v5 = rbx;
    uint64_t v6 = rdi;
    uint64_t v7 = rax;
    while (true) {
        v8 = v1 - 0xe0;
        if (v8 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v7;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v4;
        *(uint64_t*)(v1 + 0x20) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v7 = *(uint64_t*)(unknown_rsp_a180cf + 8);
        v5 = *(uint64_t*)(unknown_rsp_a180cf + 0x10);
        v4 = *(uint64_t*)(unknown_rsp_a180cf + 0x18);
        v6 = *(uint64_t*)(unknown_rsp_a180cf + 0x20);
        v1 = unknown_rsp_a180cf;
        v2 = unknown_r14_a180cf;
        v3 = unknown_rbp_a180cf;
    }
    uint64_t v9 = v1 - 8;
    *(uint64_t*)v9 = v3;
    uint64_t v10 = v1 + 0x18;
    *(uint64_t*)v10 = v4;
    uint64_t v11 = v1 + 0x10;
    *(uint64_t*)v11 = v5;
    uint64_t v13;
    uint64_t v12;
    uint64_t v14;
    uint64_t v16;
    uint64_t v15 = tx2_internal_guidenpc_Catalog(v7, v5, v4, v6, &rbx=v13, &rcx=v12, &rdi=v14, &rsi=v16) /* arguments inferred */;
    if (v14 != 0) {
        uint64_t v17 = v1 - 0x100;
        *(uint64_t*)v17 = v16;
        uint64_t v18 = v1 - 0x120;
        *(uint64_t*)v18 = v14;
        uint64_t v19 = runtime_makemap_small(v15) /* arguments inferred */;
        uint64_t v20 = v1 - 0xc8;
        *(uint64_t*)v20 = v19;
        uint64_t *v21 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, v19, &g_cd08cc, 2) /* arguments inferred */;
        *v21 = (uint64_t)&g_c40d60;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierCX(v21) /* arguments inferred */;
        } else {
            v21[1] = (uint64_t)&g_1401900;
        }
        uint64_t v22 = ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v18 + 0x18))(*(uint64_t*)v17) /* arguments inferred */;
        uint64_t v23 = runtime_concatstring2(0, &g_ce9b51, 0x15, v22) /* arguments inferred */;
        uint64_t v24 = runtime_convTstring(v23) /* arguments inferred */;
        uint64_t v25 = v1 - 0xd0;
        *(uint64_t*)v25 = v24;
        uint64_t *v26 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v20, &g_cd0d42, 3) /* arguments inferred */;
        *v26 = (uint64_t)&g_c42c20;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierDX(v26) /* arguments inferred */;
        } else {
            v26[1] = *(uint64_t*)v25;
        }
        return tx2_internal_server_gmWriteJSON(*(uint64_t*)v11, *(uint64_t*)v10, 0x1f4, &g_c5a920, *(uint64_t*)v20) /* arguments inferred */;
    }
    uint64_t v27 = v1 - 0xc0;
    *(uint64_t*)v27 = v15;
    uint64_t v28 = v1 - 0x128;
    *(uint64_t*)v28 = v12;
    uint64_t v29 = v1 - 0x130;
    *(uint64_t*)v29 = v13;
    uint64_t v30 = runtime_makemap_small(v15) /* arguments inferred */;
    uint64_t v31 = v1 - 0xf0;
    *(uint64_t*)v31 = v30;
    uint64_t v32 = v1 - 0xb8;
    *(uint64_t*)(v1 - 0x170) = v9;
    sub_46560f(v30) /* arguments inferred */;
    *(uint64_t*)v32 = (uint64_t)&g_cd38a0;
    *(uint64_t*)(v1 - 0xb0) = 7;
    *(uint64_t*)(v1 - 0xa8) = (uint64_t)&g_cd465e;
    *(uint64_t*)(v1 - 0xa0) = 8;
    *(uint64_t*)(v1 - 0x98) = (uint64_t)&g_cd472e;
    *(uint64_t*)(v1 - 0x90) = 8;
    *(uint64_t*)(v1 - 0x88) = (uint64_t)&g_cd5420;
    *(uint64_t*)(v1 - 0x80) = 9;
    *(uint64_t*)(v1 - 0x78) = (uint64_t)&g_cd2483;
    *(uint64_t*)(v1 - 0x70) = 6;
    *(uint64_t*)(v1 - 0x68) = (uint64_t)&g_cd87f7;
    *(uint64_t*)(v1 - 0x60) = 0xc;
    *(uint64_t*)(v1 - 0x58) = (uint64_t)&g_cd76ee;
    *(uint64_t*)(v1 - 0x50) = 0xb;
    *(uint64_t*)(v1 - 0x48) = (uint64_t)&g_cd2555;
    *(uint64_t*)(v1 - 0x40) = 6;
    *(uint64_t*)(v1 - 0x38) = (uint64_t)&g_cd8797;
    *(uint64_t*)(v1 - 0x30) = 0xc;
    *(uint64_t*)(v1 - 0x28) = (uint64_t)&g_cdb374;
    *(uint64_t*)(v1 - 0x20) = 0xe;
    *(uint64_t*)(v1 - 0x18) = (uint64_t)&g_ce03d2;
    *(uint64_t*)(v1 - 0x10) = 0x11;
    uint64_t v33 = 0;
    while (true) {
        uint64_t v34 = v1 - 0x108;
        *(uint64_t*)v34 = v33;
        uint64_t v35 = v1 - 0xd8;
        *(uint64_t*)v35 = v32;
        uint64_t v36 = *(uint64_t*)v32;
        uint64_t v37 = v1 - 0xf8;
        *(uint64_t*)v37 = v36;
        uint64_t v38 = *(uint64_t*)(v32 + 8);
        uint64_t v39 = v1 - 0x118;
        *(uint64_t*)v39 = v38;
        uint8_t v41;
        uint64_t v40;
        uint64_t v42;
        uint8_t v43 = tx2_internal_guidenpc_FamilyCapsOf(v36, v38, v32, &rbx=v41, &rcx=v40, &rdi=v42) /* arguments inferred */;
        uint64_t v44 = v1 - 0x131;
        *(uint8_t*)v44 = v43;
        uint64_t v45 = v1 - 0x132;
        *(uint8_t*)v45 = v41;
        *(uint64_t*)v8 = v40;
        uint64_t v46 = v1 - 0x110;
        *(uint64_t*)v46 = v42;
        v47 = runtime_mapassign_faststr(&g_c5b160, *(uint64_t*)v31, *(uint64_t*)v37, *(uint64_t*)v39) /* arguments inferred */;
        *(uint8_t*)v47 = *(uint8_t*)v44;
        *(uint8_t*)(v47 + 1) = *(uint8_t*)v45;
        *(uint64_t*)(v47 + 0x10) = *(uint64_t*)v46;
        if (g_19d7cc0 != 0) {
            v47 = runtime_gcWriteBarrierCX(v47) /* arguments inferred */;
        } else {
            *(uint64_t*)(v47 + 8) = *(uint64_t*)v8;
        }
        v33 = *(uint64_t*)v34 + 1;
        if ((int64_t)v33 >= 0xb) break;
        v32 = *(uint64_t*)v35 + 0x10;
    }
    uint64_t v48 = runtime_makemap_small(v47) /* arguments inferred */;
    uint64_t v49 = v1 - 0xe8;
    *(uint64_t*)v49 = v48;
    uint64_t *v50 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, v48, &g_cd08cc, 2) /* arguments inferred */;
    *v50 = (uint64_t)&g_c40d60;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierCX(v50) /* arguments inferred */;
    } else {
        v50[1] = (uint64_t)&g_1401908;
    }
    uint64_t v51 = runtime_convT64(*(uint64_t*)v29) /* arguments inferred */;
    uint64_t v52 = v1 - 0xd0;
    *(uint64_t*)v52 = v51;
    uint64_t *v53 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v49, &g_cd1db0, 5) /* arguments inferred */;
    *v53 = (uint64_t)&g_c42360;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierDX(v53) /* arguments inferred */;
    } else {
        v53[1] = *(uint64_t*)v52;
    }
    *(uint64_t*)v52 = runtime_convTslice(*(uint64_t*)v27, *(uint64_t*)v29, *(uint64_t*)v28) /* arguments inferred */;
    uint64_t *v54 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v49, &g_cd2a29, 6) /* arguments inferred */;
    *v54 = (uint64_t)&g_c3ec40;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierDX(v54) /* arguments inferred */;
    } else {
        v54[1] = *(uint64_t*)v52;
    }
    uint64_t *v55 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v49, &g_cd148e, 4) /* arguments inferred */;
    *v55 = (uint64_t)&g_c5b160;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierDX(v55) /* arguments inferred */;
    } else {
        v55[1] = *(uint64_t*)v31;
    }
    return tx2_internal_server_gmWriteJSON(*(uint64_t*)v11, *(uint64_t*)v10, 0xc8, &g_c5a920, *(uint64_t*)v49) /* arguments inferred */;
}
