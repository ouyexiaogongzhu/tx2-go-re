// assumes: go_internal_amd64 at 8 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main___app__createNameBox(uint64_t rax) {
    extern uint32_t g_193bc50;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    while (v1 - 0x18 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_781440 + 8);
        v1 = unknown_rsp_781440;
        v2 = unknown_r14_781440;
        v3 = unknown_rbp_781440;
    }
    uint64_t v5 = v1 - 8;
    *(uint64_t*)v5 = v3;
    uint64_t v6 = v1 + 8;
    *(uint64_t*)v6 = v4;
    main___canvas__inkWash(*(uint64_t*)(v4 + 0x30), 0x34, 0x52, 0x120, 0x7c, 0xefe9db) /* arguments inferred */;
    uint64_t v7 = main___canvas__inkFrame(*(uint64_t*)(*(uint64_t*)v6 + 0x30), 0x34, 0x52, 0xec, 0x2a, 0x1d2127) /* arguments inferred */;
    uint64_t v8 = v1 - 0x58;
    uint64_t v9 = v1 - 0xa8;
    *(uint64_t*)v9 = v5;
    uint64_t v10 = sub_462e5a(v7) /* arguments inferred */;
    uint64_t v11 = *(uint64_t*)v9;
    *(uint64_t*)(v1 - 0x48) = 0x36;
    *(uint64_t*)(v1 - 0x40) = 0x3c;
    uint64_t *v12 = *(uint64_t **)v6;
    uint64_t v13 = v12[0x16];
    uint64_t v14 = v12[0x15];
    uint64_t v15 = v12[0x17];
    uint64_t v16 = v13 + 1;
    if (v15 < v16) {
        uint64_t v17;
        v10 = runtime_growslice(&g_7ef1e0, v14, v13, v15, v16, &rbx=v13, &rcx=v17) /* arguments inferred */;
        v12 = *(uint64_t **)v6;
        v12[0x17] = v17;
        if (g_193bc50 != 0) {
            runtime_gcWriteBarrier(v10) /* arguments inferred */;
        } else {
            v12[0x15] = v10;
        }
        v14 = v10;
    }
    v12[0x16] = v13 + 1;
    uint64_t v18 = v14 + ((v13 + v13 * 4) << 4);
    if (g_193bc50 != 0) {
        runtime_typedmemmove(&g_7ef1e0, v18, v8, v18) /* arguments inferred */;
    } else {
        *(uint64_t*)v9 = v11;
        sub_462e5a(v10, v14) /* arguments inferred */;
    }
}
