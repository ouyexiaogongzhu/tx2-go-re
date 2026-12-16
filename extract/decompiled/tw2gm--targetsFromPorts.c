// assumes: go_internal_amd64 at 12 calls with inferred arguments
uint64_t main_targetsFromPorts() {
    extern uint32_t g_e0ff30;
    extern uint64_t g_db8a68, g_e0f958;
    extern uint64_t *g_db8a60;
    uint64_t v4, v8, v9, v11, v12, v13, v34;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    while (true) {
        v4 = v1 - 0xa0;
        if (v4 > *(uint64_t*)(v2 + 0x10)) break;
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_8b4e65;
        v2 = unknown_r14_8b4e65;
        v3 = unknown_rbp_8b4e65;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = runtime_makeslice(&g_91d4c0, 0, 8) /* arguments inferred */;
    uint64_t v6 = g_db8a68;
    uint64_t *v7 = g_db8a60;
    if (v6 == 0) {
        v8 = 8;
        v9 = 0;
    } else {
        uint64_t v10 = v1 - 0xd8;
        *(uint64_t*)v10 = v6;
        v9 = 0;
        v11 = 0;
        v8 = 8;
        while (true) {
            v12 = v7[2];
            v13 = v7[1];
            uint32_t v14 = *(uint32_t*)v7;
            if (v14 != 0) {
                uint64_t v15 = v1 - 0xa8;
                *(uint64_t*)v15 = v11;
                uint64_t v16 = v1 - 0x88;
                *(uint64_t*)v16 = (uint64_t)v7;
                uint64_t v17 = v1 - 0xd0;
                *(uint64_t*)v17 = v9;
                uint64_t v18 = v1 - 0xc8;
                *(uint64_t*)v18 = v8;
                *(uint64_t*)v4 = v5;
                uint64_t v19 = v1 - 0xdc;
                *(uint32_t*)v19 = v14;
                if (v12 == 0) {
                    uint64_t v20 = v1 - 0x80;
                    *(uint128_t*)v20 = unknown_xmm15_8b4b37;
                    uint64_t v21 = runtime_convT32(v14, v9, v11) /* arguments inferred */;
                    *(uint64_t*)v20 = (uint64_t)&g_8ec4c0;
                    *(uint64_t*)(v1 - 0x78) = v21;
                    v5 = fmt_Sprintf(&g_94d2ee, 5, v20, 1, 1, &rbx=v12) /* arguments inferred */;
                    v13 = v5;
                }
                uint64_t v22 = v1 - 0xc0;
                *(uint64_t*)v22 = v12;
                uint64_t v23 = v1 - 0x98;
                *(uint64_t*)v23 = v13;
                uint64_t v24 = main_gmHost(v5) /* arguments inferred */;
                uint64_t v25 = v1 - 0x70;
                *(uint128_t*)v25 = unknown_xmm15_8b4cb0;
                uint64_t v26 = v1 - 0x60;
                *(uint128_t*)v26 = unknown_xmm15_8b4cb0;
                uint64_t v27 = runtime_convTstring(v24) /* arguments inferred */;
                *(uint64_t*)v25 = (uint64_t)&g_8ec380;
                *(uint64_t*)(v1 - 0x68) = v27;
                uint64_t v28 = runtime_convT64(g_e0f958 + *(uint32_t*)v19) /* arguments inferred */;
                *(uint64_t*)v26 = (uint64_t)&g_8eba80;
                *(uint64_t*)(v1 - 0x58) = v28;
                uint64_t v30;
                uint64_t v29 = fmt_Sprintf(&g_9516ea, 0xc, v25, 2, 2, &rbx=v30) /* arguments inferred */;
                uint64_t v31 = v1 - 0x30;
                *(uint128_t*)v31 = unknown_xmm15_8b4d29;
                uint64_t v32 = v1 - 0x28;
                *(uint128_t*)v32 = unknown_xmm15_8b4d29;
                uint64_t v33 = v1 - 0x18;
                *(uint128_t*)v33 = unknown_xmm15_8b4d29;
                *(uint32_t*)v31 = *(uint32_t*)v19;
                *(uint64_t*)v32 = *(uint64_t*)v23;
                *(uint64_t*)(v1 - 0x20) = *(uint64_t*)v22;
                *(uint64_t*)v33 = v29;
                *(uint64_t*)(v1 - 0x10) = v30;
                v34 = *(uint64_t*)v17;
                v9 = v34 + 1;
                v8 = *(uint64_t*)v18;
                if (v8 < v9) {
                    uint64_t v35;
                    v5 = runtime_growslice(&g_91d4c0, *(uint64_t*)v4, v34, v8, v9, &rbx=v35, &rcx=v8) /* arguments inferred */;
                    v9 = v35 + 1;
                    v34 = *(uint64_t*)v17;
                } else {
                    v5 = *(uint64_t*)v4;
                }
                uint64_t v36 = v5 + (v34 + v34 * 4) * 8;
                if (g_e0ff30 != 0) {
                    uint64_t v37 = v1 - 0x90;
                    *(uint64_t*)v37 = v5;
                    uint64_t v38 = v1 - 0xb0;
                    *(uint64_t*)v38 = v9;
                    uint64_t v39 = v1 - 0xb8;
                    *(uint64_t*)v39 = v8;
                    runtime_typedmemmove(&g_91d4c0, v36, v31) /* arguments inferred */;
                    v5 = *(uint64_t*)v37;
                    v9 = *(uint64_t*)v38;
                    v8 = *(uint64_t*)v39;
                } else {
                    *(uint64_t*)v36 = *(uint64_t*)v31;
                    *(uint128_t*)(v36 + 8) = *(uint128_t*)v32;
                    *(uint128_t*)(v36 + 0x18) = *(uint128_t*)v33;
                }
                v11 = *(uint64_t*)v15;
                v6 = *(uint64_t*)v10;
                v7 = *(uint64_t **)v16;
            }
            v11 = v11 + 1;
            if ((int64_t)v6 <= (int64_t)v11) break;
            v7 = v7 + 4 /* 0x20 bytes */;
        }
    }
    *(uint64_t*)v4 = v5;
    uint64_t v40 = v1 - 0xc8;
    *(uint64_t*)v40 = v8;
    uint64_t v41 = v1 - 0xd0;
    *(uint64_t*)v41 = v9;
    uint64_t v42 = runtime_convTslice(v5, v9) /* arguments inferred */;
    uint64_t v43 = v1 - 0x50;
    *(uint128_t*)v43 = unknown_xmm15_8b4b81;
    uint64_t v44 = v1 - 0x40;
    *(uint128_t*)v44 = unknown_xmm15_8b4b81;
    *(uint64_t*)v43 = (uint64_t)main_targetsFromPorts_func1 /* 0x8b4e80 */;
    *(uint64_t*)(v1 - 0x48) = *(uint64_t*)v4;
    *(uint64_t*)v44 = *(uint64_t*)v41;
    *(uint64_t*)(v1 - 0x38) = *(uint64_t*)v40;
    sort_Slice(&g_8e8640, v42, v43, *(uint64_t*)v40, *(uint64_t*)v41) /* arguments inferred */;
    return *(uint64_t*)v4;
}
