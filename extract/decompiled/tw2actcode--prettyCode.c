// assumes: go_internal_amd64 at 5 calls with inferred arguments
uint64_t main_prettyCode(uint64_t rax, uint64_t rbx) {
    uint32_t v13;
    uint64_t v15, v18, v21;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    uint128_t v6 = xmm15;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_8c1d17 + 8);
        v4 = *(uint64_t*)(unknown_rsp_8c1d17 + 0x10);
        v1 = unknown_rsp_8c1d17;
        v2 = unknown_r14_8c1d17;
        v3 = unknown_rbp_8c1d17;
        v6 = unknown_xmm15_8c1d17;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v7 = v1 + 0x10;
    *(uint64_t*)v7 = v4;
    uint64_t v8 = v1 + 8;
    *(uint64_t*)v8 = v5;
    uint64_t v9 = v1 - 0x28;
    *(uint128_t*)v9 = v6;
    uint64_t v10 = v1 - 0x18;
    *(uint128_t*)v10 = v6;
    uint64_t v11 = 0;
    while ((int64_t)v4 > (int64_t)v11) {
        uint8_t v12 = *(uint8_t*)(v5 + v11);
        v13 = v12;
        if (v12 >= 0x80) {
            uint64_t v14 = v1 - 0x38;
            *(uint64_t*)v14 = v11;
            uint32_t v16 = runtime_decoderune(v5, v4, v11, &rbx=v15) /* arguments inferred */;
            v11 = *(uint64_t*)v14;
            v13 = v16;
        } else {
            v15 = v11 + 1;
        }
        uint64_t v17 = v1 - 0x30;
        *(uint64_t*)v17 = v15;
        if ((int64_t)v11 > 0 && (v11 & 3) == 0) {
            if (*(uint64_t*)v9 == 0) {
                *(uint64_t*)v9 = v9;
            } else if (*(uint64_t*)v9 != v9) {
                runtime_gopanic(&g_8e9340, &g_a7d010, v11) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            v18 = *(uint64_t*)v10;
            uint64_t v19 = v18 + 1;
            uint64_t v20 = v1 - 0x20;
            v21 = *(uint64_t*)v20;
            uint64_t v22 = v1 - 0x10;
            if (*(uint64_t*)v22 < v19) {
                uint64_t v23 = v1 - 0x3c;
                *(uint32_t*)v23 = v13;
                uint64_t v24;
                v21 = runtime_growslice(&g_8e9500, v21, v18, *(uint64_t*)v22, v19, &rbx=v18, &rcx=v24) /* arguments inferred */;
                *(uint64_t*)v22 = v24;
                *(uint64_t*)v20 = v21;
                v13 = *(uint32_t*)v23;
            }
            *(uint64_t*)v10 = v18 + 1;
            *(uint8_t*)(v21 + v18) = 0x20;
        }
        strings___Builder__WriteRune(v9, v13) /* arguments inferred */;
        v5 = *(uint64_t*)v8;
        v4 = *(uint64_t*)v7;
        v11 = *(uint64_t*)v17;
    }
    return *(uint64_t*)(v1 - 0x20);
}
