// assumes: go_internal_amd64 at 8 calls with inferred arguments
uint64_t tx2_internal_actcode_NewGen() {
    extern uint32_t g_19d7cc0;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_7d35d7;
        v2 = unknown_r14_7d35d7;
        v3 = unknown_rbp_7d35d7;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v4 = runtime_newobject(&g_c46620) /* arguments inferred */;
    uint64_t v5 = v1 - 0x20;
    *(uint64_t*)v5 = v4;
    uint64_t v6;
    uint64_t v7;
    crypto_rand_Read(v4, 0x20, 0x20, &rbx=v6, &rcx=v7) /* arguments inferred */;
    bool v8 = v6 == 0;
    if (!v8) {
        uint64_t v9 = v1 - 0x18;
        *(uint128_t*)v9 = unknown_xmm15_7d34d2;
        if (!v8) v6 = *(uint64_t*)(v6 + 8);
        *(uint64_t*)v9 = v6;
        *(uint64_t*)(v1 - 0x10) = v7;
        fmt_Errorf(&g_d0efbc, 0x30, v9, 1, 1) /* arguments inferred */;
        return 0;
    }
    uint64_t v11;
    uint64_t v12;
    uint64_t v13;
    uint64_t v10 = crypto_aes_NewCipher(*(uint64_t*)v5, 0x20, 0x20, &rbx=v11, &rcx=v12, &rdi=v13) /* arguments inferred */;
    bool v14 = v12 == 0;
    if (!v14) {
        uint64_t v15 = v1 - 0x18;
        *(uint128_t*)v15 = unknown_xmm15_7d352f;
        if (!v14) v12 = *(uint64_t*)(v12 + 8);
        *(uint64_t*)v15 = v12;
        *(uint64_t*)(v1 - 0x10) = v13;
        fmt_Errorf(&g_cf320d, 0x1b, v15, 1, 1) /* arguments inferred */;
        return 0;
    }
    uint64_t v16 = v1 - 0x28;
    *(uint64_t*)v16 = v10;
    uint64_t v17 = v1 - 0x30;
    *(uint64_t*)v17 = v11;
    uint64_t v18 = runtime_newobject(&g_c83720) /* arguments inferred */;
    *(uint32_t*)(v18 + 0x18) = 0;
    *(uint64_t*)(v18 + 8) = *(uint64_t*)v16;
    if (g_19d7cc0 != 0) {
        return runtime_gcWriteBarrierDX(v18) /* arguments inferred */;
    }
    *(uint64_t*)(v18 + 0x10) = *(uint64_t*)v17;
    return v18;
}
