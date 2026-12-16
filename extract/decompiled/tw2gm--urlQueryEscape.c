struct s_8c7b20_1 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint8_t pad_10[8];
    uint64_t field_18;
};
// assumes: go_internal_amd64 at 7 calls with inferred arguments
uint64_t main_urlQueryEscape(uint64_t rax, uint64_t rbx) {
    extern uint32_t g_e0ff30;
    uint64_t v17, v19, v21;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_8c7d38 + 8);
        v5 = *(uint64_t*)(unknown_rsp_8c7d38 + 0x10);
        v1 = unknown_rsp_8c7d38;
        v2 = unknown_r14_8c7d38;
        v3 = unknown_rbp_8c7d38;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v6 = v1 + 8;
    *(uint64_t*)v6 = v4;
    uint64_t v7 = v1 + 0x10;
    *(uint64_t*)v7 = v5;
    uint64_t *v8 = (uint64_t *)runtime_newobject(&g_916740, v5) /* arguments inferred */;
    uint64_t v9 = v1 - 0x20;
    *(uint64_t*)v9 = (uint64_t)v8;
    uint64_t *v10 = v8 + 1 /* 8 bytes */;
    *v10 = 0;
    uint64_t v11 = v1 - 0x28;
    *(uint64_t*)v11 = (uint64_t)v10;
    uint64_t v12 = *(uint64_t*)v7;
    uint64_t v13 = *(uint64_t*)v6;
    uint64_t v14 = 0;
    while ((int64_t)v12 > (int64_t)v14) {
        uint64_t v15 = v1 - 0x30;
        *(uint64_t*)v15 = v14;
        uint8_t v16 = *(uint8_t*)(v13 + v14);
        v17 = v16;
        if ((uint8_t)(v17 - 0x61) <= 0x19) {
        L_8c7bd0:
            uint64_t v18 = *v8;
            if (v18 == 0) {
                if (g_e0ff30 != 0) {
                    runtime_gcWriteBarrier(v8, v13, v10, v8, v14) /* arguments inferred */;
                } else {
                    *v8 = (uint64_t)v8;
                }
            } else if ((uint64_t)v8 != v18) {
                runtime_gopanic(&g_8ec380, &g_aaad00, v10) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            v19 = v8[2];
            uint64_t v20 = v19 + 1;
            v21 = v8[1];
            uint64_t v22 = v8[3];
            if (v22 < v20) {
                uint64_t v23 = v1 - 0x31;
                *(uint8_t*)v23 = v16;
                uint64_t v24;
                v21 = runtime_growslice(&g_8ec540, v21, v19, v22, v20, &rbx=v19, &rcx=v24) /* arguments inferred */;
                struct s_8c7b20_1 *v25 = (struct s_8c7b20_1 *)*(uint64_t*)v9;
                v25->field_18 = v24;
                if (g_e0ff30 != 0) {
                    v10 = *(uint64_t **)v11;
                    runtime_gcWriteBarrier(v21) /* arguments inferred */;
                } else {
                    v25->field_8 = v21;
                    v10 = *(uint64_t **)v11;
                }
                v12 = *(uint64_t*)v7;
                v14 = *(uint64_t*)v15;
                v17 = *(uint8_t*)v23;
                v8 = *(uint64_t **)v9;
                v13 = *(uint64_t*)v6;
            }
            v8[2] = v19 + 1;
            *(uint8_t*)(v21 + v19) = v17;
        } else if ((uint8_t)(v17 - 0x41) <= 0x19) {
            goto L_8c7bd0;
        } else if ((uint8_t)(v17 - 0x30) <= 9) {
            goto L_8c7bd0;
        } else if (v16 == 0x2d) {
            goto L_8c7bd0;
        } else if (v16 == 0x5f) {
            goto L_8c7bd0;
        } else if (v16 == 0x2e) {
            goto L_8c7bd0;
        } else if (v16 != 0x7e) {
            uint64_t v26 = v1 - 0x18;
            *(uint128_t*)v26 = unknown_xmm15_8c7b4f;
            *(uint64_t*)v26 = (uint64_t)&g_8ec540;
            uint64_t v27 = v17 * 8 + 0xd81120;
            *(uint64_t*)(v1 - 0x10) = v27;
            fmt_Fprintf(&g_aac280, v8, &g_94d371, 6, v26, 1, 1, v27, 0xd81120) /* arguments inferred */;
            v8 = *(uint64_t **)v9;
            v10 = *(uint64_t **)v11;
            v12 = *(uint64_t*)v7;
            v13 = *(uint64_t*)v6;
            v14 = *(uint64_t*)v15;
        } else {
            goto L_8c7bd0;
        }
        v14 = v14 + 1;
    }
    return v8[1];
}
