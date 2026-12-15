// assumes: go_internal_amd64 at 5 calls with inferred arguments
uint64_t tx2_internal_worldclock_loadPersisted() {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = mxcsr;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_820f60;
        v2 = unknown_r14_820f60;
        v3 = unknown_rbp_820f60;
        v4 = unknown_mxcsr_820f60;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = tx2_internal_worldclock_ClockFile(/* unknown arguments */);
    uint64_t v8;
    uint64_t v7;
    uint64_t v6;
    uint64_t v9 = os_ReadFile(v5, &rbx=v8, &rcx=v7, &rdi=v6) /* arguments inferred */;
    if (v6 != 0) return 0;
    uint64_t v10 = v1 - 0x20;
    *(uint64_t*)v10 = v7;
    uint64_t v11 = v1 - 0x28;
    *(uint64_t*)v11 = v8;
    uint64_t v12 = v1 - 0x18;
    *(uint64_t*)v12 = v9;
    uint64_t v13 = runtime_newobject(&g_c66360) /* arguments inferred */;
    uint64_t v14 = v1 - 0x10;
    *(uint64_t*)v14 = v13;
    if (encoding_json_Unmarshal(*(uint64_t*)v12, *(uint64_t*)v11, *(uint64_t*)v10, &g_c369c0, v13) /* arguments inferred */ != 0) return 0;
    int64_t v15 = __x86_float_bits64_integer_bits64_to_signed_truncate__rax(mxcsr=v4, src=(uint64_t)*(uint64_t*)(*(uint64_t*)v14));
    if (v15 > 0) return v15;
    return 0;
}
