// assumes: go_internal_amd64 at 3 calls with inferred arguments
uint64_t main___Sup__ensureNode_func1_1(uint64_t rax) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdx;
    uint64_t v5 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v5;
        runtime_morestack(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_5299b8 + 8);
        v1 = unknown_rsp_5299b8;
        v2 = unknown_r14_5299b8;
        v3 = unknown_rbp_5299b8;
        v4 = unknown_rdx_5299b8;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v6 = *(uint64_t*)(v4 + 8);
    if (*(uint8_t*)v5 != 0x34) return;
    uint64_t v7 = v1 - 0x10;
    *(uint64_t*)v7 = v6;
    uint32_t v10;
    uint32_t v8;
    uint8_t v11;
    uint8_t v12;
    uint64_t v9 = tx2_internal_cluster___Envelop__AsProbeAck(v5, &rbx=v10, &rcx=v8, &rdi=v11, &rsi=v12) /* arguments inferred */;
    uint64_t v13 = v1 - 0x20;
    *(uint32_t*)v13 = v9;
    uint64_t v14 = v1 - 0x1c;
    *(uint32_t*)v14 = v10;
    uint64_t v15 = v1 - 0x18;
    *(uint32_t*)v15 = v8;
    uint64_t v16 = v1 - 0x14;
    *(uint8_t*)v16 = v11;
    if (v12 == 0) return v9;
    uint64_t v17 = *(uint64_t*)(*(uint64_t*)v7 + 0x158);
    *(uint32_t*)v13 = v9;
    *(uint32_t*)v14 = v10;
    *(uint32_t*)v15 = v8;
    *(uint8_t*)v16 = v11;
    return runtime_selectnbsend(v17, v13) /* arguments inferred */;
}
