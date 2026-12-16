// assumes: go_internal_amd64 at 16 calls with inferred arguments
uint64_t main_newAdminAPI(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    extern uint32_t g_de8f20;
    extern uint64_t g_de8998, g_d91640, g_d91648;
    uint8_t v21;
    uint64_t v8, v15, v22, v36;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdi;
    uint64_t v5 = rax;
    uint64_t v6 = rcx;
    uint64_t v7 = rbx;
    while (true) {
        v8 = v1 - 0x28;
        if (v8 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v7;
        *(uint64_t*)(v1 + 0x18) = v6;
        *(uint8_t*)(v1 + 0x20) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_8bc7ee + 8);
        v7 = *(uint64_t*)(unknown_rsp_8bc7ee + 0x10);
        v6 = *(uint64_t*)(unknown_rsp_8bc7ee + 0x18);
        v4 = *(uint8_t*)(unknown_rsp_8bc7ee + 0x20);
        v1 = unknown_rsp_8bc7ee;
        v2 = unknown_r14_8bc7ee;
        v3 = unknown_rbp_8bc7ee;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v9 = v1 + 0x20;
    *(uint8_t*)v9 = v4;
    uint64_t v10 = v1 + 8;
    *(uint64_t*)v10 = v5;
    *(uint64_t*)(v1 + 0x18) = v6;
    uint64_t v11 = v1 + 0x10;
    *(uint64_t*)v11 = v7;
    uint64_t v12;
    strings_TrimSpace(v7, v6, v6, v4, &rbx=v12) /* arguments inferred */;
    if (v12 == 0) {
        uint64_t v13 = v1 - 0x48;
        *(uint128_t*)v13 = unknown_xmm15_8bc58c;
        uint64_t v14 = runtime_convT64(g_de8998) /* arguments inferred */;
        *(uint64_t*)v13 = (uint64_t)&g_8e8a80;
        *(uint64_t*)(v1 - 0x40) = v14;
        v15 = fmt_Sprintf(&g_9564d3, 0x13, v13, 1, 1) /* arguments inferred */;
    } else {
        v15 = *(uint64_t*)v11;
    }
    uint64_t v17;
    uint64_t v16 = strings_TrimSpace(v15, &rbx=v17) /* arguments inferred */;
    uint64_t v18 = v1 - 0x68;
    *(uint64_t*)v18 = v16;
    if ((int64_t)v17 >= 1) {
        uint64_t v19 = v1 - 0x78;
        *(uint64_t*)v19 = v17;
        uint32_t v20 = runtime_memequal(v17 + v16 - 1, &g_94908f, 1) /* arguments inferred */;
        v17 = *(uint64_t*)v19;
        v21 = v20;
        v16 = *(uint64_t*)v18;
    } else {
        v21 = 0;
    }
    if (v21 == 0) {
        v22 = v17;
    } else {
        v22 = v17 - 1;
        if (v17 < v22) {
            runtime_panicSliceAlen(v16) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
    }
    uint64_t v23 = v1 - 0x80;
    *(uint64_t*)v23 = v22;
    uint64_t v24 = v1 - 0x38;
    *(uint128_t*)v24 = unknown_xmm15_8bc5e9;
    *(uint128_t*)v8 = unknown_xmm15_8bc5e9;
    uint64_t v25 = v1 - 0x18;
    *(uint128_t*)v25 = unknown_xmm15_8bc5e9;
    uint64_t v26 = g_d91648;
    *(uint64_t*)v24 = g_d91640;
    *(uint64_t*)(v1 - 0x30) = v26;
    *(uint64_t*)v8 = (uint64_t)&g_949560;
    *(uint64_t*)(v1 - 0x20) = 3;
    *(uint64_t*)v25 = (uint64_t)&g_95385e;
    *(uint64_t*)(v1 - 0x10) = 0x11;
    uint64_t v28;
    uint64_t v27 = path_filepath_Join(v24, 3, 3, &rbx=v28) /* arguments inferred */;
    uint64_t v29 = v1 - 0x50;
    *(uint64_t*)v29 = v27;
    uint64_t v30 = v1 - 0x70;
    *(uint64_t*)v30 = v28;
    uint64_t v31 = runtime_makemap_small(v27) /* arguments inferred */;
    uint64_t v32 = v1 - 0x58;
    *(uint64_t*)v32 = v31;
    uint64_t *v33 = (uint64_t *)runtime_newobject(&g_9318c0) /* arguments inferred */;
    if (g_de8f20 != 0) {
        v33 = (uint64_t *)runtime_gcWriteBarrierCX(v33) /* arguments inferred */;
    } else {
        *v33 = *(uint64_t*)v10;
    }
    v33[2] = *(uint64_t*)v23;
    if (g_de8f20 != 0) {
        v33 = (uint64_t *)runtime_gcWriteBarrierCX(v33) /* arguments inferred */;
    } else {
        v33[1] = *(uint64_t*)v18;
    }
    uint64_t v34 = v1 - 0x60;
    *(uint64_t*)v34 = (uint64_t)v33;
    *(uint8_t*)(v33 + 3 /* 0x18 bytes */) = *(uint8_t*)v9;
    v33[5] = *(uint64_t*)v30;
    if (g_de8f20 != 0) {
        runtime_gcWriteBarrierCX(v33) /* arguments inferred */;
    } else {
        v33[4] = *(uint64_t*)v29;
    }
    uint64_t v35 = runtime_newobject(&g_926000) /* arguments inferred */;
    *(uint64_t*)(v35 + 0x28) = 0x2540be400;
    if (g_de8f20 != 0) {
        runtime_gcWriteBarrier(v35) /* arguments inferred */;
        runtime_gcWriteBarrierDX(v35, &rcx=v36) /* arguments inferred */;
        return v36;
    }
    v36 = *(uint64_t*)v34;
    *(uint64_t*)(v36 + 0x30) = v35;
    *(uint64_t*)(v36 + 0x40) = *(uint64_t*)v32;
    return v36;
}
