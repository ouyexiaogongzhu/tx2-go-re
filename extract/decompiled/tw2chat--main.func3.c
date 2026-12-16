// assumes: go_internal_amd64 at 6 calls with inferred arguments
void main_main_func3(uint64_t rax) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdx;
    uint8_t v5 = rax;
    uint128_t v6 = xmm15;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint8_t*)(v1 + 0x58) = v5;
        runtime_morestack(/* unknown arguments */);
        v5 = *(uint8_t*)(unknown_rsp_4ffa33 + 0x58);
        v1 = unknown_rsp_4ffa33;
        v2 = unknown_r14_4ffa33;
        v3 = unknown_rbp_4ffa33;
        v4 = unknown_rdx_4ffa33;
        v6 = unknown_xmm15_4ffa33;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v7 = *(uint64_t*)(v4 + 8);
    if (*(uint8_t*)(v1 + 0xc) == 2) {
        uint64_t v8 = v1 + 0x58;
        *(uint8_t*)v8 = v5;
        uint64_t v9 = v1 - 0x40;
        *(uint64_t*)v9 = v7;
        uint64_t v10 = v1 - 0x38;
        *(uint128_t*)v10 = v6;
        uint64_t v11 = v1 - 0x28;
        *(uint128_t*)v11 = v6;
        uint64_t v12 = v1 - 0x18;
        *(uint128_t*)v12 = v6;
        uint64_t v13 = runtime_convTstring(*(uint64_t*)(v1 + 0x10), *(uint64_t*)(v1 + 0x18), v7) /* arguments inferred */;
        *(uint64_t*)v10 = (uint64_t)&g_50e5c0;
        *(uint64_t*)(v1 - 0x30) = v13;
        uint64_t v14 = runtime_convTstring((uint64_t)(*(uint8_t*)v8 != 0 ? (uint64_t)&g_5317d5 : (uint64_t)&g_5317db), 6, (uint64_t)&g_50e5c0) /* arguments inferred */;
        *(uint64_t*)v11 = (uint64_t)&g_50e5c0;
        *(uint64_t*)(v1 - 0x20) = v14;
        uint64_t v15 = runtime_convTslice(*(uint64_t*)(v1 + 0x30), *(uint64_t*)(v1 + 0x38), *(uint64_t*)(v1 + 0x40)) /* arguments inferred */;
        *(uint64_t*)v12 = (uint64_t)&g_50ce80;
        *(uint64_t*)(v1 - 0x10) = v15;
        uint64_t v16 = fmt_Sprintf(&g_53c95a, 0x26, v10, 3, 3) /* arguments inferred */;
        tx2_internal_logg___Logger__Info(*(uint64_t*)v9, v16) /* arguments inferred */;
    }
}
