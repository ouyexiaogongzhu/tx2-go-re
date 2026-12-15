// assumes: go_internal_amd64 at 5 calls with inferred arguments
uint64_t tx2_internal_console_StartDisclaimer_func1_1() {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack(/* unknown arguments */);
        v1 = unknown_rsp_4e4021;
        v2 = unknown_r14_4e4021;
        v3 = unknown_rbp_4e4021;
        v4 = unknown_rdx_4e4021;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = v1 - 0x10;
    *(uint64_t*)v5 = 0;
    uint64_t v6 = v1 - 0x41;
    *(uint8_t*)v6 = 0;
    uint64_t v7 = time_NewTicker(*(uint64_t*)(v4 + 8)) /* arguments inferred */;
    uint64_t v8 = v1 - 0x38;
    *(uint128_t*)v8 = unknown_xmm15_4e3f8d;
    *(uint64_t*)v8 = (uint64_t)tx2_internal_console_StartDisclaimer_func1_1_1 /* 0x4e4040 */;
    *(uint64_t*)(v1 - 0x30) = v7;
    *(uint64_t*)v5 = v8;
    *(uint8_t*)v6 = 1;
    uint64_t v9 = *(uint64_t*)v7;
    uint64_t v10 = v1 - 0x40;
    *(uint64_t*)v10 = v9;
    uint64_t v11 = v1 - 0x28;
    *(uint128_t*)v11 = unknown_xmm15_4e3f8d;
    *(uint64_t*)(v1 - 0x18) = 0;
    while (true) {
        uint64_t v13;
        uint64_t v12 = runtime_chanrecv2(v9, v11, &rbx=v13) /* arguments inferred */;
        if ((uint8_t)v12 == 0) break;
        *(uint64_t*)v11 = 0;
        *(uint128_t*)(v1 - 0x20) = unknown_xmm15_4e3fef;
        tx2_internal_console_PrintDisclaimer(v12, /*?*/ v13) /* arguments inferred */;
        v9 = *(uint64_t*)v10;
    }
    *(uint8_t*)v6 = 0;
    uint64_t v14 = *(uint64_t*)(*(uint64_t*)v5);
    return ((uint64_t (*)())v14)(v14) /* arguments inferred */;
}
