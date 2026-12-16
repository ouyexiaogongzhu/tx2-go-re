// assumes: go_internal_amd64 at 4 calls with inferred arguments
uint64_t main___gmServer__accessLog(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint32_t g_e0ff30;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    uint64_t v6 = rcx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_8c7ee8 + 8);
        v4 = *(uint64_t*)(unknown_rsp_8c7ee8 + 0x10);
        v6 = *(uint64_t*)(unknown_rsp_8c7ee8 + 0x18);
        v1 = unknown_rsp_8c7ee8;
        v2 = unknown_r14_8c7ee8;
        v3 = unknown_rbp_8c7ee8;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 0x10) = v4;
    uint64_t v7 = v1 + 8;
    *(uint64_t*)v7 = v5;
    uint64_t v8 = v1 - 0x10;
    *(uint64_t*)v8 = v4;
    uint64_t v9 = v1 + 0x18;
    *(uint64_t*)v9 = v6;
    uint64_t *v10 = (uint64_t *)runtime_newobject(&g_919b00, v4, v6) /* arguments inferred */;
    *v10 = (uint64_t)main___gmServer__accessLog_func1 /* 0x8c7f20 */;
    v10[1] = *(uint64_t*)v8;
    if (g_e0ff30 != 0) {
        uint64_t v11 = runtime_gcWriteBarrierCX(v10) /* arguments inferred */;
        runtime_gcWriteBarrierCX(v11) /* arguments inferred */;
    } else {
        v10[2] = *(uint64_t*)v9;
        v10[3] = *(uint64_t*)v7;
    }
    return (uint64_t)&g_aac720;
}
