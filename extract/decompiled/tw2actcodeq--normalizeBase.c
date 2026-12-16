struct s_628060_1 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 13 calls with inferred arguments
uint64_t main_normalizeBase(uint64_t rax, uint64_t rbx) {
    uint8_t v12, v13, v17;
    uint64_t v18, v22;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_6282d0 + 8);
        v5 = *(uint64_t*)(unknown_rsp_6282d0 + 0x10);
        v1 = unknown_rsp_6282d0;
        v2 = unknown_r14_6282d0;
        v3 = unknown_rbp_6282d0;
    }
    uint64_t v6 = v1 - 0x68;
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 8) = v4;
    uint64_t v8;
    uint64_t v7 = strings_TrimSpace(v4, v5, &rbx=v8) /* arguments inferred */;
    if ((int64_t)v8 >= 7) {
        uint64_t v9 = v1 - 0x10;
        *(uint64_t*)v9 = v7;
        uint64_t v10 = v1 - 0x20;
        *(uint64_t*)v10 = v8;
        uint32_t v11 = runtime_memequal(v7, &g_6976fe, 7) /* arguments inferred */;
        v8 = *(uint64_t*)v10;
        v12 = v11;
        v7 = *(uint64_t*)v9;
    } else {
        v12 = 0;
    }
    if (v12 != 0) {
        if (v8 < 7) {
            runtime_panicSliceB(7) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        v8 = v8 - 7;
        v7 = v7 + ((uint32_t)(uint64_t)((int64_t)(0 - v8) >> 63) & 7);
    }
    v13 = ((int64_t)v8 < 8) ? 0 : (0x2f2f3a7370747468 & 0xffffffffffffff00) | (*(uint64_t*)v7 == 0x2f2f3a7370747468);
    if (v13 != 0) {
        if (v8 < 8) {
            runtime_panicSliceB(8) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        v8 = v8 - 8;
        v7 = v7 + ((uint32_t)(uint64_t)((int64_t)(0 - v8) >> 63) & 8);
    }
    uint64_t v14 = v1 - 0x10;
    *(uint64_t*)v14 = v7;
    if ((int64_t)v8 >= 1) {
        uint64_t v15 = v1 - 0x18;
        *(uint64_t*)v15 = v8;
        uint32_t v16 = runtime_memequal(v8 + v7 - 1, &g_696952, 1) /* arguments inferred */;
        v8 = *(uint64_t*)v15;
        v17 = v16;
        v7 = *(uint64_t*)v14;
    } else {
        v17 = 0;
    }
    if (v17 == 0) {
        v18 = v8;
    } else {
        v18 = v8 - 1;
        if (v8 < v18) {
            runtime_panicSliceAlen(v7) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
    }
    if (v18 == 0) {
        struct s_628060_1 *v19 = (struct s_628060_1 *)runtime_newobject(&g_663c80) /* arguments inferred */;
        v19->field_8 = 0xf;
        v19->field_0 = (uint64_t)&g_699d86;
        return 0;
    }
    uint64_t v20 = v1 - 0x20;
    *(uint64_t*)v20 = v18;
    uint64_t v21;
    net_SplitHostPort(v7, &rsi=v21) /* arguments inferred */;
    if (v21 != 0) {
        *(uint64_t*)v6 = *(uint64_t*)v14;
        *(uint64_t*)(v1 - 0x60) = *(uint64_t*)v20;
        *(uint8_t*)(v1 - 0x58) = 0x3a;
        internal_bytealg_IndexByteString(*(uint64_t*)v14) /* arguments inferred */;
        if ((int64_t)*(uint64_t*)(v1 - 0x50) < 0) {
            v22 = runtime_concatstring3(0, *(uint64_t*)v14, *(uint64_t*)v20, &g_696957, 1, &g_696c81, 4) /* arguments inferred */;
        } else {
            v22 = runtime_concatstring4(0, &g_70fcf8, 1, *(uint64_t*)v14, *(uint64_t*)v20, &g_696a08, 2, &g_696c81, 4) /* arguments inferred */;
        }
    } else {
        v22 = *(uint64_t*)v14;
    }
    return runtime_concatstring2(0, &g_6976fe, 7, v22) /* arguments inferred */;
}
