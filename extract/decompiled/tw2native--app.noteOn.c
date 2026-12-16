// assumes: go_internal_amd64 at 5 calls with inferred arguments
uint64_t main___app__noteOn(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint32_t g_193bc50;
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
        v5 = *(uint64_t*)(unknown_rsp_77e227 + 8);
        v4 = *(uint64_t*)(unknown_rsp_77e227 + 0x10);
        v6 = *(uint64_t*)(unknown_rsp_77e227 + 0x18);
        v1 = unknown_rsp_77e227;
        v2 = unknown_r14_77e227;
        v3 = unknown_rbp_77e227;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 0x10) = v4;
    uint64_t v7 = v1 + 8;
    *(uint64_t*)v7 = v5;
    uint64_t *v8 = *(uint64_t **)v5;
    v8[0x45] = v6;
    if (g_193bc50 != 0) {
        v5 = runtime_gcWriteBarrierBX(v5, v4, v6, v8 + 0x44 /* 0x220 bytes */) /* arguments inferred */;
    } else {
        v8[0x44] = v4;
    }
    uint64_t v9 = time_Now(v5) /* arguments inferred */;
    uint64_t v10;
    uint64_t v12;
    uint64_t v11 = time_Time_Add(v9, &rbx=v10, &rcx=v12) /* arguments inferred */;
    uint64_t *v13 = *(uint64_t **)(*(uint64_t*)v7);
    v13[0x46] = v11;
    v13[0x47] = v10;
    if (g_193bc50 != 0) {
        return runtime_gcWriteBarrierCX(v11) /* arguments inferred */;
    }
    v13[0x48] = v12;
    return v11;
}
