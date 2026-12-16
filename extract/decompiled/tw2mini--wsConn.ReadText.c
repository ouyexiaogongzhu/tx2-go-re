struct s_8814c0_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8814c0_2 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 10 calls with inferred arguments
uint64_t main___wsConn__ReadText(uint64_t rax) {
    uint8_t v14;
    uint32_t v17;
    uint64_t v21, v24, v25;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_88176c + 8);
        v1 = unknown_rsp_88176c;
        v2 = unknown_r14_88176c;
        v3 = unknown_rbp_88176c;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = v1 - 0x20;
    *(uint64_t*)v5 = v4;
    uint8_t v6 = 1;
    uint64_t v7 = 0;
    uint64_t v8 = 0;
    uint64_t v9 = 0;
    while (true) {
        uint64_t v10 = v1 - 0x48;
        *(uint64_t*)v10 = v7;
        uint64_t v11 = v1 - 0x50;
        *(uint64_t*)v11 = v8;
        uint64_t v12 = v1 - 0x30;
        *(uint64_t*)v12 = v9;
        uint64_t v13 = v1 - 0x52;
        *(uint8_t*)v13 = v6;
        uint8_t v15;
        uint64_t v16;
        v14 = main___wsConn__readFrame(v4, &rbx=v15, &rcx=v9, &rdi=v8, &rsi=v7, &r8=v16) /* arguments inferred */;
        if (v16 != 0) break;
        if (v15 > 2) {
            if (v15 == 8) {
                main___wsConn__writeFrame(*(uint64_t*)v5, 8, 0, 0, 0) /* arguments inferred */;
                return 0;
            }
            if (v15 == 9) {
                main___wsConn__writeFrame(*(uint64_t*)v5, 0xa) /* arguments inferred */;
                v17 = *(uint8_t*)v13;
                v7 = *(uint64_t*)v10;
                v8 = *(uint64_t*)v11;
                v9 = *(uint64_t*)v12;
            } else {
                if (v15 != 0xa) {
                    uint64_t v18 = v1 - 0x18;
                    *(uint128_t*)v18 = unknown_xmm15_88150d;
                    *(uint64_t*)v18 = (uint64_t)&g_8a0fa0;
                    *(uint64_t*)(v1 - 0x10) = (uint64_t)v15 * 8 + 0xcdc400;
                    fmt_Errorf(&g_906cbd, 0x17, v18, 1, 1, 0xcdc400) /* arguments inferred */;
                    return 0;
                }
                v17 = *(uint8_t*)v13;
                v7 = *(uint64_t*)v10;
                v8 = *(uint64_t*)v11;
                v9 = *(uint64_t*)v12;
            }
        } else {
            if (v15 == 0) {
                if (*(uint8_t*)v13 != 0) {
                    struct s_8814c0_2 *v19 = (struct s_8814c0_2 *)runtime_newobject(&g_8bb120) /* arguments inferred */;
                    v19->field_8 = 0x1d;
                    v19->field_0 = (uint64_t)&g_90c41c;
                    return 0;
                }
                uint64_t v20 = v1 - 0x51;
                *(uint8_t*)v20 = v14;
                v21 = *(uint64_t*)v11;
                uint64_t v22 = v21 + v8;
                uint64_t v23 = v1 - 0x38;
                *(uint64_t*)v23 = v22;
                v24 = *(uint64_t*)v10;
                if (v24 < v22) {
                    *(uint64_t*)(v1 - 0x40) = v8;
                    *(uint64_t*)(v1 - 0x28) = v9;
                    v25 = runtime_growslice(&g_8a0fa0, *(uint64_t*)v12, v21, v24, v22, v24, &rcx=v24) /* arguments inferred */;
                    v21 = *(uint64_t*)v11;
                } else {
                    v25 = *(uint64_t*)v12;
                }
                *(uint64_t*)v12 = v25;
                *(uint64_t*)v10 = v24;
                runtime_memmove(v25 + v21) /* arguments inferred */;
                v14 = *(uint8_t*)v20;
                v8 = *(uint64_t*)v23;
                v9 = *(uint64_t*)v12;
                v7 = *(uint64_t*)v10;
            } else if (*(uint8_t*)v13 == 0) {
                struct s_8814c0_1 *v26 = (struct s_8814c0_1 *)runtime_newobject(&g_8bb120) /* arguments inferred */;
                v26->field_8 = 0x2e;
                v26->field_0 = (uint64_t)&g_9135dc;
                return 0;
            }
            if (v14 != 0) {
                return runtime_slicebytetostring(0) /* arguments inferred */;
            }
            v17 = 0;
        }
        v6 = v17;
        v4 = *(uint64_t*)v5;
    }
    return 0;
}
