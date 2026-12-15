// assumes: go_internal_amd64 at 12 calls with inferred arguments
uint64_t tx2_internal_server_terrainResDir_func1() {
    extern uint32_t g_19d7cc0;
    extern uint64_t g_197f7d0, g_197f7d8, g_197f6c0, g_197f6c8, g_197f9f8, g_197f9f0;
    uint64_t v4, v43;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    while (true) {
        v4 = v1 - 0xc8;
        if (v4 > *(uint64_t*)(v2 + 0x10)) break;
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_b50563;
        v2 = unknown_r14_b50563;
        v3 = unknown_rbp_b50563;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v6;
    uint64_t v5 = strings_TrimSpace(g_197f7d0, g_197f7d8, &rbx=v6) /* arguments inferred */;
    *(uint128_t*)v4 = unknown_xmm15_b501f7;
    *(uint64_t*)v4 = v5;
    *(uint64_t*)(v1 - 0xc0) = v6;
    uint64_t v7 = v1 - 0x48;
    *(uint128_t*)v7 = unknown_xmm15_b501f7;
    uint64_t v8 = v1 - 0x38;
    *(uint128_t*)v8 = unknown_xmm15_b501f7;
    uint64_t v9 = v1 - 0x28;
    *(uint128_t*)v9 = unknown_xmm15_b501f7;
    uint64_t v10 = v1 - 0x18;
    *(uint128_t*)v10 = unknown_xmm15_b501f7;
    uint64_t v11 = g_197f6c8;
    *(uint64_t*)v7 = g_197f6c0;
    *(uint64_t*)(v1 - 0x40) = v11;
    *(uint64_t*)v8 = (uint64_t)&g_cd0760;
    *(uint64_t*)(v1 - 0x30) = 2;
    *(uint64_t*)v9 = (uint64_t)&g_cd40e2;
    *(uint64_t*)(v1 - 0x20) = 7;
    *(uint64_t*)v10 = (uint64_t)&g_cd0d93;
    *(uint64_t*)(v1 - 0x10) = 3;
    uint64_t v13;
    uint64_t v12 = path_filepath_Join(v7, 4, 4, &rbx=v13) /* arguments inferred */;
    uint64_t v14 = v1 - 0xd0;
    *(uint64_t*)v14 = v12;
    uint64_t v15 = v1 - 0xf0;
    *(uint64_t*)v15 = v13;
    uint64_t v16 = v1 - 0x88;
    *(uint128_t*)v16 = unknown_xmm15_b502b8;
    uint64_t v17 = v1 - 0x78;
    *(uint128_t*)v17 = unknown_xmm15_b502b8;
    uint64_t v18 = v1 - 0x68;
    *(uint128_t*)v18 = unknown_xmm15_b502b8;
    uint64_t v19 = v1 - 0x58;
    *(uint128_t*)v19 = unknown_xmm15_b502b8;
    uint64_t v20 = g_197f6c8;
    *(uint64_t*)v16 = g_197f6c0;
    *(uint64_t*)(v1 - 0x80) = v20;
    *(uint64_t*)v17 = (uint64_t)&g_cd0760;
    *(uint64_t*)(v1 - 0x70) = 2;
    *(uint64_t*)v18 = (uint64_t)&g_cd27e9;
    *(uint64_t*)(v1 - 0x60) = 6;
    *(uint64_t*)v19 = (uint64_t)&g_cd0d93;
    *(uint64_t*)(v1 - 0x50) = 3;
    uint64_t v22;
    uint64_t v21 = path_filepath_Join(v16, 4, 4, &rbx=v22) /* arguments inferred */;
    uint64_t v23 = v1 - 0xd8;
    *(uint64_t*)v23 = v21;
    uint64_t v24 = v1 - 0xf8;
    *(uint64_t*)v24 = v22;
    uint64_t v26;
    uint64_t *v25 = (uint64_t *)runtime_growslice(&g_c42c20, v4, 1, 1, 4, &rbx=v26) /* arguments inferred */;
    v25[3] = 0xe;
    if (g_19d7cc0 != 0) {
        v25 = (uint64_t *)runtime_gcWriteBarrierDX(v25, &rbx=v26) /* arguments inferred */;
    } else {
        v25[2] = (uint64_t)&g_cdb198;
    }
    v25[5] = *(uint64_t*)v15;
    if (g_19d7cc0 != 0) {
        v25 = (uint64_t *)runtime_gcWriteBarrierDX(v25, &rbx=v26) /* arguments inferred */;
    } else {
        v25[4] = *(uint64_t*)v14;
    }
    v25[7] = *(uint64_t*)v24;
    if (g_19d7cc0 != 0) {
        v25 = (uint64_t *)runtime_gcWriteBarrierDX(v25, &rbx=v26) /* arguments inferred */;
    } else {
        v25[6] = *(uint64_t*)v23;
    }
    if (v26 == 0xfffffffffffffffd) return (uint64_t)v25;
    int64_t v27 = v26 + 3;
    uint64_t v28 = v1 - 0x100;
    *(uint64_t*)v28 = v27;
    uint64_t v29 = 0;
    while (true) {
        uint64_t v30 = v25[1];
        uint64_t v31 = *v25;
        if (v30 != 0) {
            uint64_t v32 = v1 - 0x108;
            *(uint64_t*)v32 = v30;
            uint64_t v33 = v1 - 0xe8;
            *(uint64_t*)v33 = v31;
            *(uint64_t*)v15 = v29;
            uint64_t v34 = v1 - 0xe0;
            *(uint64_t*)v34 = (uint64_t)v25;
            uint64_t v35 = v1 - 0xb8;
            *(uint128_t*)v35 = unknown_xmm15_b50395;
            uint64_t v36 = v1 - 0xa8;
            *(uint128_t*)v36 = unknown_xmm15_b50395;
            uint64_t v37 = v1 - 0x98;
            *(uint128_t*)v37 = unknown_xmm15_b50395;
            *(uint64_t*)v35 = v31;
            *(uint64_t*)(v1 - 0xb0) = v30;
            *(uint64_t*)v36 = (uint64_t)&g_cd5b70;
            *(uint64_t*)(v1 - 0xa0) = 9;
            *(uint64_t*)v37 = (uint64_t)&g_cd0884;
            *(uint64_t*)(v1 - 0x90) = 2;
            uint64_t v39;
            uint64_t v40;
            uint64_t v38 = path_filepath_Join(v35, 3, 3, v31, v30, (uint64_t)&g_cd0884, &rbx=v39, &rcx=v40) /* arguments inferred */;
            uint64_t v42;
            uint64_t v41 = os_Stat(v38, /*?*/ v39, /*?*/ v40, &rcx=v42) /* arguments inferred */;
            if (v42 == 0 && (uint8_t)((uint64_t (*)())*(uint64_t*)(v41 + 0x18))(/* unknown arguments */) != 0) {
                g_197f9f8 = *(uint64_t*)v32;
                if (g_19d7cc0 != 0) {
                    v43 = *(uint64_t*)v33;
                    runtime_gcWriteBarrier(v43) /* arguments inferred */;
                    return v43;
                }
                v43 = *(uint64_t*)v33;
                g_197f9f0 = v43;
                return v43;
            }
            v25 = *(uint64_t **)v34;
            v29 = *(uint64_t*)v15;
            v27 = *(uint64_t*)v28;
        }
        v29 = v29 + 1;
        if ((int64_t)v29 >= v27) return (uint64_t)v25;
        v25 = v25 + 2 /* 0x10 bytes */;
    }
}
