// assumes: go_internal_amd64 at 3 calls with inferred arguments
uint64_t main_clusterDialQuiet_func1(uint64_t rax) {
    extern uint64_t g_66b158;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_529a62 + 8);
        v1 = unknown_rsp_529a62;
        v2 = unknown_r14_529a62;
        v3 = unknown_rbp_529a62;
    }
    *(uint64_t*)(v1 - 8) = v3;
    if (*(uint8_t*)v4 != 0x34) return;
    uint32_t v6;
    uint32_t v7;
    uint8_t v8;
    uint8_t v9;
    uint64_t v5 = tx2_internal_cluster___Envelop__AsProbeAck(v4, &rbx=v6, &rcx=v7, &rdi=v8, &rsi=v9) /* arguments inferred */;
    uint64_t v10 = v1 - 0x18;
    *(uint32_t*)v10 = v5;
    uint64_t v11 = v1 - 0x14;
    *(uint32_t*)v11 = v6;
    uint64_t v12 = v1 - 0x10;
    *(uint32_t*)v12 = v7;
    uint64_t v13 = v1 - 0xc;
    *(uint8_t*)v13 = v8;
    if (v9 == 0) return v5;
    uint64_t v14 = g_66b158;
    *(uint32_t*)v10 = v5;
    *(uint32_t*)v11 = v6;
    *(uint32_t*)v12 = v7;
    *(uint8_t*)v13 = v8;
    return runtime_selectnbsend(v14, v10) /* arguments inferred */;
}
