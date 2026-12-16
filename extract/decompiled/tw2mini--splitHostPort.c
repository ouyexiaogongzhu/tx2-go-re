// assumes: go_internal_amd64 at 7 calls with inferred arguments
uint64_t main_splitHostPort(uint64_t rax, uint64_t rbx) {
    extern uint32_t g_d840a0;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_87ff20 + 8);
        v4 = *(uint64_t*)(unknown_rsp_87ff20 + 0x10);
        v1 = unknown_rsp_87ff20;
        v2 = unknown_r14_87ff20;
        v3 = unknown_rbp_87ff20;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v6 = v1 + 0x10;
    *(uint64_t*)v6 = v4;
    uint64_t v7 = v1 + 8;
    *(uint64_t*)v7 = v5;
    int64_t v8 = strings_LastIndex(v5, v4, &g_8f3b56, 1) /* arguments inferred */;
    if (v8 < 0) return *(uint64_t*)v7;
    uint64_t v9 = v1 - 0x28;
    *(uint64_t*)v9 = v8;
    uint64_t v10 = runtime_newobject(&g_8a0560) /* arguments inferred */;
    uint64_t v11 = v1 - 0x20;
    *(uint64_t*)v11 = v10;
    *(uint64_t*)v10 = 0x7dc8;
    uint64_t v12 = runtime_newobject(&g_8a0de0) /* arguments inferred */;
    uint64_t v13 = *(uint64_t*)v9;
    uint64_t v14 = *(uint64_t*)v6;
    if (v14 < v13 + 1) {
        runtime_panicSliceB(v13 + 1, v14, v14) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v15 = v1 - 0x18;
    *(uint128_t*)v15 = unknown_xmm15_87fe40;
    *(uint64_t*)v15 = (uint64_t)&g_8988e0;
    *(uint64_t*)(v1 - 0x10) = *(uint64_t*)v11;
    uint64_t v16 = v14 - v13;
    *(uint64_t*)(v12 + 8) = v16 - 1;
    uint64_t v17 = ((v13 + 1) & (uint64_t)((int64_t)(0 - (v16 - 1)) >> 63)) + *(uint64_t*)v7;
    if (g_d840a0 != 0) {
        v12 = runtime_gcWriteBarrierDX(v12, v16, v13, v12) /* arguments inferred */;
    } else {
        *(uint64_t*)v12 = v17;
    }
    fmt_Fscanf(&g_a27d20, v12, &g_8f3b77, 2, v15, 1, 1) /* arguments inferred */;
    return *(uint64_t*)v7;
}
