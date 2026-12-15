// assumes: go_internal_amd64 at 7 calls with inferred arguments
uint64_t tx2_internal_actcode_Normalize(uint64_t rax, uint64_t rbx) {
    uint64_t v17, v18, v25, v26;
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
        v5 = *(uint64_t*)(unknown_rsp_7d4007 + 8);
        v4 = *(uint64_t*)(unknown_rsp_7d4007 + 0x10);
        v1 = unknown_rsp_7d4007;
        v2 = unknown_r14_7d4007;
        v3 = unknown_rbp_7d4007;
        v6 = unknown_xmm15_7d4007;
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
    *(uint64_t*)v9 = v9;
    uint64_t v11 = *(uint64_t*)v10;
    uint64_t v12 = v1 - 0x10;
    uint64_t v13 = *(uint64_t*)v12 - v11;
    if ((int64_t)v4 > (int64_t)v13) {
        uint64_t v14 = v1 - 0x48;
        *(uint64_t*)v14 = v11;
        uint64_t v15 = v4 + *(uint64_t*)v12 * 2;
        uint64_t v16 = v1 - 0x40;
        *(uint64_t*)v16 = v15;
        v17 = runtime_makeslice(&g_c42ea0, v11, v15, v13, v11, *(uint64_t*)v12) /* arguments inferred */;
        v18 = *(uint64_t*)v14;
        uint64_t v19 = (int64_t)*(uint64_t*)v10 < (int64_t)v18 ? *(uint64_t*)v10 : v18;
        uint64_t v20 = v1 - 0x20;
        if (v17 != *(uint64_t*)v20) {
            uint64_t v21 = v1 - 0x30;
            *(uint64_t*)v21 = v17;
            runtime_memmove(v17, *(uint64_t*)v20, v19) /* arguments inferred */;
            v17 = *(uint64_t*)v21;
            v18 = *(uint64_t*)v14;
        }
        *(uint64_t*)v10 = v18;
        *(uint64_t*)v12 = *(uint64_t*)v16;
        *(uint64_t*)v20 = v17;
        v5 = *(uint64_t*)v8;
        v4 = *(uint64_t*)v7;
    }
    uint64_t v22 = v9;
    uint64_t v23 = 0;
    while ((int64_t)v4 > (int64_t)v23) {
        uint8_t v24 = *(uint8_t*)(v5 + v23);
        v25 = v24;
        if (v24 >= 0x80) {
            uint32_t v27 = runtime_decoderune(v5, v4, &rbx=v26) /* arguments inferred */;
            v25 = v27;
            v5 = *(uint64_t*)v8;
            v4 = *(uint64_t*)v7;
            v22 = v9;
        } else {
            v26 = v23 + 1;
        }
        uint64_t v28 = v1 - 0x38;
        *(uint64_t*)v28 = v26;
        if ((uint32_t)(v25 - 0x61) <= 0x19) {
            strings___Builder__WriteRune(v22, (uint32_t)(v25 - 0x20)) /* arguments inferred */;
            v5 = *(uint64_t*)v8;
            v4 = *(uint64_t*)v7;
            v23 = *(uint64_t*)v28;
            v22 = v9;
        } else if ((uint32_t)(v25 - 0x41) <= 0x19) {
            strings___Builder__WriteRune(v22, (uint32_t)v25) /* arguments inferred */;
            v5 = *(uint64_t*)v8;
            v4 = *(uint64_t*)v7;
            v23 = *(uint64_t*)v28;
            v22 = v9;
        } else if ((uint32_t)(v25 - 0x30) > 9) {
            v23 = v26;
        } else {
            strings___Builder__WriteRune(v22, (uint32_t)v25) /* arguments inferred */;
            v5 = *(uint64_t*)v8;
            v4 = *(uint64_t*)v7;
            v23 = *(uint64_t*)v28;
            v22 = v9;
        }
    }
    return *(uint64_t*)(v1 - 0x20);
}
