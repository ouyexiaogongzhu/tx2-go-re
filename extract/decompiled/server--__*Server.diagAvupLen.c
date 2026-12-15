// assumes: go_internal_amd64 at 3 calls with inferred arguments
uint64_t tx2_internal_server___Server__diagAvupLen(uint64_t rax) {
    uint64_t v16;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint128_t v5 = xmm15;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_9d576a + 8);
        v1 = unknown_rsp_9d576a;
        v2 = unknown_r14_9d576a;
        v3 = unknown_rbp_9d576a;
        v5 = unknown_xmm15_9d576a;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v6 = v1 - 0x10;
    *(uint64_t*)v6 = 0;
    uint64_t v7 = v1 - 0x39;
    *(uint8_t*)v7 = 0;
    uint64_t v8 = v1 - 0x38;
    *(uint64_t*)v8 = 0;
    uint64_t v9 = v4 + 0x508;
    uint32_t v10 = *(uint32_t*)v9;
    bool v11 = v10 == 0;
    *(uint32_t*)v9 = v11 ? 1 : v10;
    if (!v11) {
        uint64_t v12 = v1 - 0x28;
        *(uint64_t*)v12 = v4;
        uint64_t v13 = v1 - 0x30;
        *(uint64_t*)v13 = v9;
        sync___Mutex__lockSlow(v9, v11, v4) /* arguments inferred */;
        v9 = *(uint64_t*)v13;
        v4 = *(uint64_t*)v12;
        v5 = unknown_xmm15_9d56e0;
    }
    uint64_t v14 = v1 - 0x20;
    *(uint128_t*)v14 = v5;
    *(uint64_t*)v14 = (uint64_t)tx2_internal_server___Server__diagAvupLen_func1 /* 0x9d5780 */;
    *(uint64_t*)(v1 - 0x18) = v9;
    *(uint64_t*)v6 = v14;
    *(uint8_t*)v7 = 1;
    uint64_t *v15 = *(uint64_t **)(v4 + 0x510);
    v16 = (v15 == 0) ? 0 : *v15;
    *(uint64_t*)v8 = v16;
    *(uint8_t*)v7 = 0;
    uint64_t v17 = *(uint64_t*)(*(uint64_t*)v6);
    ((uint64_t (*)())v17)(v17, (uint64_t)tx2_internal_server___Server__diagAvupLen_func1 /* 0x9d5780 */, v4) /* arguments inferred */;
    return *(uint64_t*)v8;
}
