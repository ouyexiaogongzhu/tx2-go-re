// assumes: go_internal_amd64 at 8 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main___Sup__noteRegFlip(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8) {
    extern uint32_t g_6c06f0;
    uint64_t v20;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rcx;
    uint64_t v6 = rdi;
    uint64_t v7 = rsi;
    uint64_t v8 = r8;
    uint64_t v9 = rax;
    uint128_t v10 = xmm15;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v9;
        *(uint8_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v5;
        *(uint64_t*)(v1 + 0x20) = v6;
        *(uint64_t*)(v1 + 0x28) = v7;
        *(uint64_t*)(v1 + 0x30) = v8;
        runtime_morestack_noctxt(/* unknown arguments */);
        v9 = *(uint64_t*)(unknown_rsp_521ce8 + 8);
        v4 = *(uint8_t*)(unknown_rsp_521ce8 + 0x10);
        v5 = *(uint64_t*)(unknown_rsp_521ce8 + 0x18);
        v6 = *(uint64_t*)(unknown_rsp_521ce8 + 0x20);
        v7 = *(uint64_t*)(unknown_rsp_521ce8 + 0x28);
        v8 = *(uint64_t*)(unknown_rsp_521ce8 + 0x30);
        v1 = unknown_rsp_521ce8;
        v2 = unknown_r14_521ce8;
        v3 = unknown_rbp_521ce8;
        v10 = unknown_xmm15_521ce8;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v11 = v1 + 0x10;
    *(uint8_t*)v11 = v4;
    uint64_t v12 = v1 + 0x18;
    *(uint64_t*)v12 = v5;
    uint64_t v13 = v1 + 0x20;
    *(uint64_t*)v13 = v6;
    uint64_t v14 = v1 + 0x28;
    *(uint64_t*)v14 = v7;
    *(uint64_t*)(v1 + 0x30) = v8;
    uint8_t v15 = *(uint8_t*)v11;
    if (*(uint8_t*)(v9 + 0xe0) == v15) return;
    uint64_t v16 = v1 + 8;
    *(uint64_t*)v16 = v9;
    if (v15 == 0) {
        uint64_t v17 = v1 - 0x18;
        *(uint128_t*)v17 = v10;
        uint64_t v18 = runtime_convTstring(*(uint64_t*)v12, *(uint64_t*)v13, v15, v6, v7, v8) /* arguments inferred */;
        *(uint64_t*)v17 = (uint64_t)&g_53b540;
        *(uint64_t*)(v1 - 0x10) = v18;
        uint64_t v19 = fmt_Sprintf(&g_571178, 0xf0, v17, 1, 1) /* arguments inferred */;
        tx2_internal_logg___Logger__Info(*(uint64_t*)(*(uint64_t*)v16 + 0x78), v19) /* arguments inferred */;
    } else {
        v20 = (v7 == 0) ? 0 : *(uint64_t*)v7;
        uint64_t v21 = v1 - 0x18;
        *(uint128_t*)v21 = v10;
        uint64_t v22 = runtime_convT64(v20, v4, v20, v6, v7, v8) /* arguments inferred */;
        *(uint64_t*)v21 = (uint64_t)&g_53ae00;
        *(uint64_t*)(v1 - 0x10) = v22;
        uint64_t v23 = fmt_Sprintf(&g_570400, 0x5f, v21, 1, 1) /* arguments inferred */;
        tx2_internal_logg___Logger__Info(*(uint64_t*)(*(uint64_t*)v16 + 0x78), v23) /* arguments inferred */;
    }
    if (g_6c06f0 != 0) {
        runtime_typedmemmove(&g_5533e0, *(uint64_t*)v16 + 0xe0, v11) /* arguments inferred */;
    } else {
        uint64_t *v24 = *(uint64_t **)v16;
        v24[0x1c] = *(uint64_t*)v11;
        *(uint128_t*)(v24 + 0x1d /* 0xe8 bytes */) = *(uint128_t*)v12;
        *(uint128_t*)(v24 + 0x1f /* 0xf8 bytes */) = *(uint128_t*)v14;
    }
}
