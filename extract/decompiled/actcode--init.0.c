// assumes: go_internal_amd64 at 15 calls with inferred arguments
uint64_t tx2_internal_actcode_init_0() {
    uint32_t v10, v22;
    uint64_t v5, v12, v24;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint128_t v4 = xmm15;
    while (true) {
        v5 = v1 - 0x38;
        if (v5 > *(uint64_t*)(v2 + 0x10)) break;
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_7d348f;
        v2 = unknown_r14_7d348f;
        v3 = unknown_rbp_7d348f;
        v4 = unknown_xmm15_7d348f;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint128_t*)v5 = v4;
    uint64_t v6 = v1 - 0x28;
    *(uint128_t*)v6 = v4;
    *(uint128_t*)(v1 - 0x18) = v4;
    uint64_t v7 = v1 - 0x80;
    *(uint128_t*)v7 = v4;
    *(uint128_t*)(v1 - 0x78) = v4;
    *(uint128_t*)(v1 - 0x68) = v4;
    *(uint128_t*)(v1 - 0x58) = v4;
    *(uint64_t*)v6 = v7;
    *(uint32_t*)(v1 - 0x2c) = runtime_fastrand(v7) /* arguments inferred */;
    uint64_t v8 = 0;
    while ((int64_t)v8 < 0x20) {
        uint8_t v9 = *(uint8_t*)(v8 + 0xcfb115);
        v10 = v9;
        if (v9 >= 0x80) {
            uint32_t v11 = runtime_decoderune(0xcfb115, 0x20, v8, &rbx=v12) /* arguments inferred */;
            v10 = v11;
        } else {
            v12 = v8 + 1;
        }
        uint32_t v13 = v10;
        uint64_t v14 = v1 - 0x90;
        *(uint32_t*)v14 = v13;
        uint64_t v15 = v1 - 0x88;
        *(uint64_t*)v15 = v12;
        if (*(uint8_t*)runtime_mapaccess1_fast32(&g_c57ec0, v5, v13) /* arguments inferred */ != 0) {
            uint64_t v16 = v1 - 0x48;
            *(uint128_t*)v16 = unknown_xmm15_7d3364;
            uint64_t v17 = runtime_convT32(*(uint32_t*)v14) /* arguments inferred */;
            *(uint64_t*)v16 = (uint64_t)&g_c423e0;
            *(uint64_t*)(v1 - 0x40) = v17;
            uint64_t v18 = fmt_Sprintf(&g_cf9edd, 0x1f, v16, 1, 1) /* arguments inferred */;
            uint64_t v19 = runtime_convTstring(v18) /* arguments inferred */;
            runtime_gopanic(&g_c42c20, v19) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        *(uint8_t*)runtime_mapassign_fast32(&g_c57ec0, v5, *(uint32_t*)v14) /* arguments inferred */ = 1;
        v8 = *(uint64_t*)v15;
    }
    uint64_t v20 = 0;
    while ((int64_t)v20 < 4) {
        uint8_t v21 = *(uint8_t*)(v20 + 0xcd136a);
        v22 = v21;
        if (v21 >= 0x80) {
            uint32_t v23 = runtime_decoderune(0xcd136a, 4, v20, &rbx=v24) /* arguments inferred */;
            v22 = v23;
        } else {
            v24 = v20 + 1;
        }
        uint32_t v25 = v22;
        uint64_t v26 = v1 - 0x8c;
        *(uint32_t*)v26 = v25;
        uint64_t v27 = v1 - 0x88;
        *(uint64_t*)v27 = v24;
        if (*(uint8_t*)runtime_mapaccess1_fast32(&g_c57ec0, v5, v25) /* arguments inferred */ != 0) {
            uint64_t v28 = v1 - 0x48;
            *(uint128_t*)v28 = unknown_xmm15_7d33ce;
            uint64_t v29 = runtime_convT32(*(uint32_t*)v26) /* arguments inferred */;
            *(uint64_t*)v28 = (uint64_t)&g_c423e0;
            *(uint64_t*)(v1 - 0x40) = v29;
            uint64_t v30 = fmt_Sprintf(&g_d191a9, 0x3c, v28, 1, 1) /* arguments inferred */;
            uint64_t v31 = runtime_convTstring(v30) /* arguments inferred */;
            runtime_gopanic(&g_c42c20, v31) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        v20 = *(uint64_t*)v27;
    }
    return v20;
}
