// assumes: go_internal_amd64 at 9 calls with inferred arguments
uint64_t main___queryServer__allow(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rsi;
    uint64_t v5 = rdi;
    uint64_t v6 = rcx;
    uint64_t v7 = rbx;
    uint64_t v8 = rax;
    uint128_t v9 = xmm15;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v8;
        *(uint64_t*)(v1 + 0x10) = v7;
        *(uint64_t*)(v1 + 0x18) = v6;
        *(uint64_t*)(v1 + 0x20) = v5;
        *(uint64_t*)(v1 + 0x28) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v8 = *(uint64_t*)(unknown_rsp_8c5176 + 8);
        v7 = *(uint64_t*)(unknown_rsp_8c5176 + 0x10);
        v6 = *(uint64_t*)(unknown_rsp_8c5176 + 0x18);
        v5 = *(uint64_t*)(unknown_rsp_8c5176 + 0x20);
        v4 = *(uint64_t*)(unknown_rsp_8c5176 + 0x28);
        v1 = unknown_rsp_8c5176;
        v2 = unknown_r14_8c5176;
        v3 = unknown_rbp_8c5176;
        v9 = unknown_xmm15_8c5176;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v10 = v1 - 0x10;
    *(uint64_t*)v10 = 0;
    uint64_t v11 = v1 + 0x28;
    *(uint64_t*)v11 = v4;
    uint64_t v12 = v1 + 0x20;
    *(uint64_t*)v12 = v5;
    uint64_t v13 = v1 + 0x18;
    *(uint64_t*)v13 = v6;
    uint64_t v14 = v1 - 0x28;
    *(uint64_t*)v14 = v7;
    uint64_t v15 = v1 - 0x39;
    *(uint8_t*)v15 = 0;
    uint64_t v16 = v1 - 0x3a;
    *(uint8_t*)v16 = 0;
    uint64_t v17 = v8 + 0x1c;
    uint32_t v18 = *(uint32_t*)v17;
    bool v19 = v18 == 0;
    *(uint32_t*)v17 = v19 ? 1 : v18;
    if (!v19) {
        uint64_t v20 = v1 - 0x38;
        *(uint64_t*)v20 = v17;
        sync___Mutex__lockSlow(v17, v7, v6, v5, v4, v19) /* arguments inferred */;
        v17 = *(uint64_t*)v20;
        v6 = *(uint64_t*)v13;
        v7 = *(uint64_t*)v14;
        v5 = *(uint64_t*)v12;
        v9 = unknown_xmm15_8c502e;
    }
    uint64_t v21 = v1 - 0x20;
    *(uint128_t*)v21 = v9;
    *(uint64_t*)v21 = (uint64_t)main___queryServer__allow_func1 /* 0x8c51a0 */;
    *(uint64_t*)(v1 - 0x18) = v17;
    *(uint64_t*)v10 = v21;
    *(uint8_t*)v15 = 1;
    uint64_t v22 = runtime_mapaccess1_faststr(&g_8f98c0, v7, v6, v5) /* arguments inferred */;
    if (*(uint64_t*)v22 == 0) {
        *(uint8_t*)v16 = 1;
        *(uint8_t*)v15 = 0;
        uint64_t v23 = *(uint64_t*)(*(uint64_t*)v10);
        ((uint64_t (*)())v23)(v23) /* arguments inferred */;
        return *(uint8_t*)v16;
    }
    uint64_t v24 = v1 - 0x30;
    *(uint64_t*)v24 = *(uint64_t*)v22;
    uint64_t v25 = time_Now(v22) /* arguments inferred */;
    if ((uint8_t)time_Time_After(v25) /* arguments inferred */ == 0) {
        *(uint8_t*)v16 = (int64_t)*(uint64_t*)(*(uint64_t*)v24) < (int64_t)*(uint64_t*)v11;
        *(uint8_t*)v15 = 0;
        uint64_t v26 = *(uint64_t*)(*(uint64_t*)v10);
        ((uint64_t (*)())v26)(v26) /* arguments inferred */;
        return *(uint8_t*)v16;
    }
    uint64_t v27 = runtime_mapdelete_faststr(&g_8f98c0, *(uint64_t*)v14, *(uint64_t*)v13, *(uint64_t*)v12) /* arguments inferred */;
    *(uint8_t*)v16 = 1;
    *(uint8_t*)v15 = 0;
    ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v10))(v27) /* arguments inferred */;
    return *(uint8_t*)v16;
}
