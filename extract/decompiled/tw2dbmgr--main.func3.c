// assumes: go_internal_amd64 at 7 calls with inferred arguments
void main_main_func3(uint64_t rax) {
    extern uint32_t g_b52420;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdx;
    uint64_t v5 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v5;
        runtime_morestack(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_77eeca + 8);
        v1 = unknown_rsp_77eeca;
        v2 = unknown_r14_77eeca;
        v3 = unknown_rbp_77eeca;
        v4 = unknown_rdx_77eeca;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v6 = *(uint64_t*)(v4 + 8);
    if (*(uint8_t*)v5 != 0x30) return;
    uint64_t v7 = v1 - 0x18;
    *(uint64_t*)v7 = v6;
    uint64_t v8 = tx2_internal_cluster___Envelop__AsShutdown(v5) /* arguments inferred */;
    uint64_t v12;
    uint64_t v9;
    uint64_t v11;
    uint64_t v10 = runtime_concatstring2(0, &g_7d9610, 0x15, v8, &rbx=v12, &rcx=v9, &rdi=v11) /* arguments inferred */;
    uint64_t v13 = v1 - 0x10;
    *(uint64_t*)v13 = v10;
    uint64_t v14 = v1 - 0x20;
    *(uint64_t*)v14 = v12;
    uint64_t *v15 = (uint64_t *)runtime_newobject(&g_7adda0, /*?*/ v12, /*?*/ v9, /*?*/ v11) /* arguments inferred */;
    *v15 = (uint64_t)main_main_func3_1 /* 0x77eee0 */;
    if (g_b52420 != 0) {
        v15 = (uint64_t *)runtime_gcWriteBarrierCX(v15) /* arguments inferred */;
    } else {
        v15[1] = *(uint64_t*)v7;
    }
    v15[3] = *(uint64_t*)v14;
    if (g_b52420 != 0) {
        v15 = (uint64_t *)runtime_gcWriteBarrierCX(v15) /* arguments inferred */;
    } else {
        v15[2] = *(uint64_t*)v13;
    }
    runtime_newproc(v15) /* arguments inferred */;
}
