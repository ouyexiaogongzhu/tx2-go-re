// assumes: go_internal_amd64 at 3 calls with inferred arguments
uint64_t tx2_internal_server___Server__diagRoutineLen(uint64_t rax) {
    uint64_t v13;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_9d532a + 8);
        v1 = unknown_rsp_9d532a;
        v2 = unknown_r14_9d532a;
        v3 = unknown_rbp_9d532a;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = v1 - 0x10;
    *(uint64_t*)v5 = 0;
    uint64_t v6 = v1 + 8;
    *(uint64_t*)v6 = v4;
    uint64_t v7 = v1 - 0x31;
    *(uint8_t*)v7 = 0;
    uint64_t v8 = v1 - 0x30;
    *(uint64_t*)v8 = 0;
    uint64_t v9 = v4 + 0x28;
    uint64_t v10 = v1 - 0x28;
    *(uint64_t*)v10 = v9;
    tx2_internal_server___tracedMutex__Lock(v9) /* arguments inferred */;
    uint64_t v11 = v1 - 0x20;
    *(uint128_t*)v11 = unknown_xmm15_9d52a5;
    *(uint64_t*)v11 = (uint64_t)tx2_internal_server___Server__diagRoutineLen_func1 /* 0x9d5340 */;
    *(uint64_t*)(v1 - 0x18) = *(uint64_t*)v10;
    *(uint64_t*)v5 = v11;
    *(uint8_t*)v7 = 1;
    uint64_t *v12 = *(uint64_t **)(*(uint64_t*)v6 + 0x3e8);
    v13 = (v12 == 0) ? 0 : *v12;
    *(uint64_t*)v8 = v13;
    *(uint8_t*)v7 = 0;
    uint64_t v14 = *(uint64_t*)(*(uint64_t*)v5);
    ((uint64_t (*)())v14)(v14) /* arguments inferred */;
    return *(uint64_t*)v8;
}
