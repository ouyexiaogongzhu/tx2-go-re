// assumes: go_internal_amd64 at 5 calls with inferred arguments; 1 store overwritten before any read not shown
uint64_t main___Sup__ensureNode_func1() {
    extern uint32_t g_6c06f0;
    uint64_t v5;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdx;
    while (true) {
        v5 = v1 - 0x40;
        if (v5 > *(uint64_t*)(v2 + 0x10)) break;
        runtime_morestack(/* unknown arguments */);
        v1 = unknown_rsp_529900;
        v2 = unknown_r14_529900;
        v3 = unknown_rbp_529900;
        v4 = unknown_rdx_529900;
    }
    uint64_t v6 = v1 - 0xc0;
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v7 = *(uint64_t*)(v4 + 0x20);
    uint64_t v8 = v1 - 0x30;
    *(uint64_t*)v8 = v7;
    uint64_t v9 = *(uint64_t*)(v4 + 0x18);
    uint64_t v10 = v1 - 0x38;
    *(uint64_t*)v10 = v9;
    uint64_t v11 = v1 - 0x28;
    *(uint64_t*)v11 = *(uint64_t*)(v4 + 8);
    *(uint64_t*)v5 = *(uint64_t*)(v4 + 0x10);
    uint64_t v12 = runtime_newobject(&g_547da0, v9, v7) /* arguments inferred */;
    *(uint64_t*)v12 = (uint64_t)main___Sup__ensureNode_func1_1 /* 0x529920 */;
    if (g_6c06f0 != 0) {
        v12 = runtime_gcWriteBarrierDX(v12) /* arguments inferred */;
    } else {
        *(uint64_t*)(v12 + 8) = *(uint64_t*)v10;
    }
    *(uint128_t*)v6 = *(uint128_t*)&g_59dc98;
    *(uint128_t*)(v1 - 0xb0) = *(uint128_t*)&g_59dca8;
    *(uint128_t*)(v1 - 0xa0) = *(uint128_t*)&g_59dcb8;
    *(uint128_t*)(v1 - 0x90) = *(uint128_t*)&g_59dcc8;
    uint64_t v14;
    uint64_t v13;
    uint64_t v15 = tx2_internal_cluster_Dial(0, 0, *(uint64_t*)v11, *(uint64_t*)v5, 0, v12, 0, 0, &rbx=v14, &rcx=v13) /* arguments inferred */;
    uint64_t v16 = v1 - 0x20;
    *(uint128_t*)v16 = unknown_xmm15_5298a5;
    uint64_t v17 = v1 - 0x10;
    *(uint64_t*)v16 = v15;
    *(uint64_t*)(v1 - 0x18) = v14;
    *(uint64_t*)v17 = v13;
    return runtime_chansend1(*(uint64_t*)v8, v16) /* arguments inferred */;
}
