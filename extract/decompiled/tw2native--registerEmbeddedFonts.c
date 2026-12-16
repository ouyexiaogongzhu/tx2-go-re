struct s_79ed60_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
// assumes: go_internal_amd64 at 11 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main_registerEmbeddedFonts() {
    extern uint8_t g_193afa6;
    extern uint32_t g_193bc50;
    extern uint64_t g_18dadd0, g_18dadd8, g_18dade0, g_18dadf0, g_18dadf8, g_18dae00, g_18e58e8, g_18e58f0, g_18e3d30, g_18e4428;
    extern uint64_t *g_18e58e0;
    uint64_t v5, v14, v15, v16, v20;
    uint64_t *v22;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint128_t v4 = xmm15;
    while (true) {
        v5 = v1 - 0x90;
        if (v5 > *(uint64_t*)(v2 + 0x10)) break;
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_79f0a4;
        v2 = unknown_r14_79f0a4;
        v3 = unknown_rbp_79f0a4;
        v4 = unknown_xmm15_79f0a4;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v6 = v1 - 0x38;
    *(uint128_t*)v6 = v4;
    uint64_t v7 = v1 - 0x28;
    *(uint128_t*)v7 = v4;
    uint64_t v8 = v1 - 0x18;
    *(uint128_t*)v8 = v4;
    uint64_t v9 = g_18dadd8;
    uint64_t v10 = g_18dade0;
    *(uint64_t*)v6 = g_18dadd0;
    *(uint64_t*)(v1 - 0x30) = v9;
    *(uint64_t*)v7 = v10;
    uint64_t v11 = g_18dadf8;
    uint64_t v12 = g_18dae00;
    *(uint64_t*)(v1 - 0x20) = g_18dadf0;
    *(uint64_t*)v8 = v11;
    *(uint64_t*)(v1 - 0x10) = v12;
    uint64_t v13 = 0;
    while (true) {
        v14 = *(uint64_t*)(v6 + 8);
        v15 = *(uint64_t*)v6;
        v16 = *(uint64_t*)(v6 + 0x10);
        if ((int64_t)v14 >= 0x400) {
            *(uint64_t*)v5 = v15;
            uint64_t v17 = v1 - 0xb8;
            *(uint64_t*)v17 = v13;
            uint64_t v18 = v1 - 0x78;
            *(uint64_t*)v18 = v6;
            uint64_t v19 = v1 - 0xc8;
            *(uint64_t*)v19 = v14;
            v20 = g_18e58e8;
            uint64_t v21 = v20 + 1;
            v22 = g_18e58e0;
            uint64_t v23 = g_18e58f0;
            if (v23 < v21) {
                uint64_t v24 = v1 - 0xc0;
                *(uint64_t*)v24 = v16;
                uint64_t v25;
                v22 = (uint64_t *)runtime_growslice(&g_7c1780, v22, v20, v23, v21, v15, v16, v20, &rbx=v20, &rcx=v25) /* arguments inferred */;
                g_18e58f0 = v25;
                if (g_193bc50 != 0) {
                    runtime_gcWriteBarrier(v22) /* arguments inferred */;
                } else {
                    g_18e58e0 = v22;
                }
                v13 = *(uint64_t*)v17;
                v14 = *(uint64_t*)v19;
                v15 = *(uint64_t*)v5;
                v16 = *(uint64_t*)v24;
                v6 = *(uint64_t*)v18;
            }
            g_18e58e8 = v20 + 1;
            uint64_t v26 = v20 + v20 * 2;
            uint64_t *v27 = v22 + v26;
            v27[1] = v14;
            v27[2] = v16;
            if (g_193bc50 != 0) {
                runtime_gcWriteBarrierR8(v6, v22, v13, v27, v26, v15, v16) /* arguments inferred */;
            } else {
                *v27 = v15;
            }
            uint64_t v28 = runtime_newobject(&g_7c3540) /* arguments inferred */;
            uint64_t v29 = v1 - 0x70;
            *(uint64_t*)v29 = v28;
            uint64_t v30 = v1 - 0x80;
            *(uint64_t*)v30 = *(uint64_t*)v5;
            uint64_t v31 = v1 - 0x88;
            *(uint64_t*)v31 = v28;
            struct s_79ed60_1 *v32 = (struct s_79ed60_1 *)runtime_newobject(&g_7c5c20) /* arguments inferred */;
            v32->field_0 = *(uint64_t*)v30;
            v32->field_8 = *(uint64_t*)v19;
            v32->field_10 = 0;
            v32->field_18 = *(uint64_t*)v31;
            uint64_t v33 = syscall___LazyProc__Call(g_18e3d30, v32, 4, 4) /* arguments inferred */;
            uint64_t v34 = v1 - 0xd0;
            *(uint64_t*)v34 = v33;
            uint64_t v35 = v1 - 0x68;
            *(uint128_t*)v35 = unknown_xmm15_79ef6e;
            uint64_t v36 = v1 - 0x58;
            *(uint128_t*)v36 = unknown_xmm15_79ef6e;
            uint64_t v37 = v1 - 0x48;
            *(uint128_t*)v37 = unknown_xmm15_79ef6e;
            uint64_t v38 = runtime_convT64(*(uint64_t*)v19) /* arguments inferred */;
            *(uint64_t*)v35 = (uint64_t)&g_7c2cc0;
            *(uint64_t*)(v1 - 0x60) = v38;
            *(uint64_t*)v36 = (uint64_t)&g_7c1c40;
            *(uint64_t*)(v1 - 0x50) = (uint64_t)(*(uint64_t*)v34 != 0) * 8 + 0xce1040;
            uint32_t *v39 = *(uint32_t **)v29;
            uint64_t v40 = runtime_convT32(*v39, v39, (uint64_t)&g_7c2cc0) /* arguments inferred */;
            *(uint64_t*)v37 = (uint64_t)&g_7c3540;
            *(uint64_t*)(v1 - 0x40) = v40;
            if (g_193afa6 != 0) {
                uint64_t v41 = runtime_concatstring3(v1 - 0xb0, &g_7fc0a2, 6, &g_816af4, 0x30, &g_aaa5a0, 1) /* arguments inferred */;
                fmt_Fprintf(&g_aab880, g_18e4428, v41) /* arguments inferred */;
            }
            v6 = *(uint64_t*)v18;
            v13 = *(uint64_t*)v17;
        }
        v13 = v13 + 1;
        if ((int64_t)v13 >= 2) return;
        v6 = v6 + 0x18;
    }
}
