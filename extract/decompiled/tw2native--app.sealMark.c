// assumes: go_internal_amd64 at 7 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main___app__sealMark(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8) {
    extern uint32_t g_193bc50;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rdi;
    uint64_t v6 = rcx;
    uint64_t v7 = rbx;
    uint64_t v8 = r8;
    uint64_t v9 = rsi;
    while (v1 - 0x18 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v7;
        *(uint64_t*)(v1 + 0x18) = v6;
        *(uint64_t*)(v1 + 0x20) = v5;
        *(uint64_t*)(v1 + 0x28) = v9;
        *(uint64_t*)(v1 + 0x30) = v8;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_7a54f7 + 8);
        v7 = *(uint64_t*)(unknown_rsp_7a54f7 + 0x10);
        v6 = *(uint64_t*)(unknown_rsp_7a54f7 + 0x18);
        v5 = *(uint64_t*)(unknown_rsp_7a54f7 + 0x20);
        v9 = *(uint64_t*)(unknown_rsp_7a54f7 + 0x28);
        v8 = *(uint64_t*)(unknown_rsp_7a54f7 + 0x30);
        v1 = unknown_rsp_7a54f7;
        v2 = unknown_r14_7a54f7;
        v3 = unknown_rbp_7a54f7;
    }
    uint64_t v10 = v1 - 8;
    *(uint64_t*)v10 = v3;
    uint64_t v11 = v1 + 8;
    *(uint64_t*)v11 = v4;
    uint64_t v12 = v1 + 0x20;
    *(uint64_t*)v12 = v5;
    uint64_t v13 = v1 + 0x18;
    *(uint64_t*)v13 = v6;
    uint64_t v14 = v1 + 0x10;
    *(uint64_t*)v14 = v7;
    uint64_t v15 = v1 + 0x30;
    *(uint64_t*)v15 = v8;
    uint64_t v16 = v1 + 0x28;
    *(uint64_t*)v16 = v9;
    uint64_t v17 = main___canvas__seal(*(uint64_t*)(v4 + 0x30), v7, v6, v5, v9, v8) /* arguments inferred */;
    uint64_t v18 = v1 - 0x58;
    uint64_t v19 = v1 - 0xa8;
    *(uint64_t*)v19 = v10;
    uint64_t v20 = sub_462e5a(v17) /* arguments inferred */;
    uint64_t v21 = *(uint64_t*)v19;
    *(uint64_t*)v18 = *(uint64_t*)v16;
    *(uint64_t*)(v1 - 0x50) = *(uint64_t*)v15;
    uint64_t v22 = (uint64_t)((int64_t)((*(uint64_t*)v12 >> 0x3f) + *(uint64_t*)v12) >> 1);
    *(uint64_t*)(v1 - 0x48) = *(uint64_t*)v14 + v22;
    *(uint64_t*)(v1 - 0x40) = *(uint64_t*)v13 + v22 - 0xb;
    uint64_t *v23 = *(uint64_t **)v11;
    uint64_t v24 = v23[0x16];
    uint64_t v25 = v24 + 1;
    uint64_t v26 = v23[0x15];
    uint64_t v27 = v23[0x17];
    if (v27 < v25) {
        uint64_t v28;
        v20 = runtime_growslice(&g_7ef1e0, v26, v24, v27, v25, &rbx=v24, &rcx=v28) /* arguments inferred */;
        v23 = *(uint64_t **)v11;
        v23[0x17] = v28;
        if (g_193bc50 != 0) {
            runtime_gcWriteBarrier(v20) /* arguments inferred */;
        } else {
            v23[0x15] = v20;
        }
        v26 = v20;
    }
    v23[0x16] = v24 + 1;
    uint64_t v29 = v26 + ((v24 + v24 * 4) << 4);
    if (g_193bc50 != 0) {
        runtime_typedmemmove(&g_7ef1e0, v29, v18, v29) /* arguments inferred */;
    } else {
        *(uint64_t*)v19 = v21;
        sub_462e5a(v20, v26) /* arguments inferred */;
    }
}
