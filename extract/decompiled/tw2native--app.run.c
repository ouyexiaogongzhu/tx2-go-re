// assumes: go_internal_amd64 at 8 calls with inferred arguments; the return value is not shown: every call in the image (2 sites) overwrites the result registers before reading them
void main___app__run() {
    extern uint64_t g_18e3de0, g_18e3f00, g_18e3da0;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_7797d7;
        v2 = unknown_r14_7797d7;
        v3 = unknown_rbp_7797d7;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v4 = runtime_newobject(&g_7e9c40) /* arguments inferred */;
    uint64_t v5 = v1 - 0x10;
    *(uint64_t*)v5 = v4;
    while (true) {
        uint64_t v6 = v1 - 0x18;
        *(uint64_t*)v6 = v4;
        uint64_t *v7 = (uint64_t *)runtime_newobject(&g_7c5c20) /* arguments inferred */;
        *v7 = *(uint64_t*)v6;
        *(uint128_t*)(v7 + 1 /* 8 bytes */) = unknown_xmm15_779790;
        v7[3] = 0;
        if ((int32_t)syscall___LazyProc__Call(g_18e3de0, v7, 4, 4) /* arguments inferred */ <= 0) break;
        uint64_t v8 = v1 - 0x20;
        *(uint64_t*)v8 = *(uint64_t*)v5;
        uint64_t v9 = runtime_newobject(&g_7c4960) /* arguments inferred */;
        *(uint64_t*)v9 = *(uint64_t*)v8;
        syscall___LazyProc__Call(g_18e3f00, v9, 1, 1) /* arguments inferred */;
        uint64_t v10 = v1 - 0x28;
        *(uint64_t*)v10 = *(uint64_t*)v5;
        uint64_t v11 = runtime_newobject(&g_7c4960) /* arguments inferred */;
        *(uint64_t*)v11 = *(uint64_t*)v10;
        syscall___LazyProc__Call(g_18e3da0, v11, 1, 1) /* arguments inferred */;
        v4 = *(uint64_t*)v5;
    }
}
