// assumes: go_internal_amd64 at 5 calls with inferred arguments
uint64_t tx2_internal_actcode_group4(uint64_t rax, uint64_t rbx) {
    uint8_t v20;
    uint64_t v13, v16, v21, v24;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    int64_t v5 = rbx;
    uint128_t v6 = xmm15;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_7d5cc4 + 8);
        v5 = *(uint64_t*)(unknown_rsp_7d5cc4 + 0x10);
        v1 = unknown_rsp_7d5cc4;
        v2 = unknown_r14_7d5cc4;
        v3 = unknown_rbp_7d5cc4;
        v6 = unknown_xmm15_7d5cc4;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v7 = v1 + 8;
    *(uint64_t*)v7 = v4;
    uint64_t v8 = v1 + 0x10;
    *(uint64_t*)v8 = v5;
    uint64_t v9 = v1 - 0x28;
    *(uint128_t*)v9 = v6;
    uint64_t v10 = v1 - 0x18;
    *(uint128_t*)v10 = v6;
    uint64_t v11 = 0;
    while (v5 > (int64_t)v11) {
        uint64_t v12 = v1 - 0x30;
        *(uint64_t*)v12 = v11;
        if ((int64_t)v11 > 0 && (v11 & 3) == 0) {
            if (*(uint64_t*)v9 == 0) {
                *(uint64_t*)v9 = v9;
            } else if (*(uint64_t*)v9 != v9) {
                runtime_gopanic(&g_c42c20, &g_1010f20, v11) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            v13 = *(uint64_t*)v10;
            uint64_t v14 = v13 + 1;
            uint64_t v15 = v1 - 0x20;
            v16 = *(uint64_t*)v15;
            uint64_t v17 = v1 - 0x10;
            if (*(uint64_t*)v17 < v14) {
                uint64_t v18;
                v16 = runtime_growslice(&g_c42ea0, v16, v13, *(uint64_t*)v17, v14, v16, &rbx=v13, &rcx=v18) /* arguments inferred */;
                *(uint64_t*)v17 = v18;
                *(uint64_t*)v15 = v16;
                v11 = *(uint64_t*)v12;
                v4 = *(uint64_t*)v7;
                v5 = *(uint64_t*)v8;
            }
            *(uint64_t*)v10 = v13 + 1;
            *(uint8_t*)(v16 + v13) = 0x20;
        }
        uint8_t v19 = *(uint8_t*)(v4 + v11);
        v20 = v19;
        if (*(uint64_t*)v9 == 0) {
            *(uint64_t*)v9 = v9;
        } else if (*(uint64_t*)v9 != v9) {
            runtime_gopanic(&g_c42c20, &g_1010f20, v11) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        v21 = *(uint64_t*)v10;
        uint64_t v22 = v21 + 1;
        uint64_t v23 = v1 - 0x20;
        v24 = *(uint64_t*)v23;
        uint64_t v25 = v1 - 0x10;
        if (*(uint64_t*)v25 < v22) {
            uint64_t v26 = v1 - 0x31;
            *(uint8_t*)v26 = v19;
            uint64_t v27;
            v24 = runtime_growslice(&g_c42ea0, v24, v21, *(uint64_t*)v25, v22, v21, v24, &rbx=v21, &rcx=v27) /* arguments inferred */;
            *(uint64_t*)v25 = v27;
            *(uint64_t*)v23 = v24;
            v11 = *(uint64_t*)v12;
            v20 = *(uint8_t*)v26;
            v4 = *(uint64_t*)v7;
            v5 = *(uint64_t*)v8;
        }
        *(uint64_t*)v10 = v21 + 1;
        *(uint8_t*)(v24 + v21) = v20;
        v11 = v11 + 1;
    }
    return *(uint64_t*)(v1 - 0x20);
}
