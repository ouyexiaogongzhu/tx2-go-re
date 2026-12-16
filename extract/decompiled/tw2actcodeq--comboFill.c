struct s_630340_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
// assumes: go_internal_amd64 at 9 calls with inferred arguments; the return value is not shown: every call in the image (2 sites) overwrites the result registers before reading them
void main_comboFill(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    extern uint64_t g_b9f1b0;
    uint64_t v19;
    uint64_t *v12;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rcx;
    uint64_t v5 = rbx;
    uint64_t v6 = rax;
    uint64_t v7 = rdi;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v6;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v4;
        *(uint64_t*)(v1 + 0x20) = v7;
        runtime_morestack_noctxt(/* unknown arguments */);
        v6 = *(uint64_t*)(unknown_rsp_6304c4 + 8);
        v5 = *(uint64_t*)(unknown_rsp_6304c4 + 0x10);
        v4 = *(uint64_t*)(unknown_rsp_6304c4 + 0x18);
        v7 = *(uint64_t*)(unknown_rsp_6304c4 + 0x20);
        v1 = unknown_rsp_6304c4;
        v2 = unknown_r14_6304c4;
        v3 = unknown_rbp_6304c4;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v8 = v1 + 0x18;
    *(uint64_t*)v8 = v4;
    uint64_t v9 = v1 + 0x10;
    *(uint64_t*)v9 = v5;
    uint64_t v10 = v1 + 8;
    *(uint64_t*)v10 = v6;
    uint64_t *v11 = (uint64_t *)runtime_newobject(&g_64faa0, v5, v4, v7) /* arguments inferred */;
    *v11 = *(uint64_t*)v10;
    v11[1] = 0x14b;
    *(uint128_t*)(v11 + 2 /* 0x10 bytes */) = unknown_xmm15_63036e;
    syscall___LazyProc__Call(g_b9f1b0, v11, 4, 4) /* arguments inferred */;
    if (*(uint64_t*)v8 == 0) {
        v12 = (uint64_t *)runtime_newobject(&g_64faa0) /* arguments inferred */;
        *v12 = *(uint64_t*)v10;
        v12[1] = 0x14e;
        *(uint128_t*)(v12 + 2 /* 0x10 bytes */) = unknown_xmm15_6303c0;
        syscall___LazyProc__Call(g_b9f1b0, v12, 4, 4) /* arguments inferred */;
        return;
    }
    uint64_t v13 = *(uint64_t*)v9;
    uint64_t v14 = 0;
    while (true) {
        uint64_t v15 = v1 - 0x28;
        *(uint64_t*)v15 = v14;
        uint64_t v16 = v1 - 0x10;
        *(uint64_t*)v16 = v13;
        uint64_t v17 = *(uint64_t*)v13;
        uint64_t v18;
        uint64_t v20;
        v19 = syscall_UTF16FromString(v17, *(uint64_t*)(v13 + 8), v17, &rbx=v18, &rdi=v20) /* arguments inferred */;
        if (v20 == 0) {
            if (v18 == 0) {
                runtime_panicIndex(0) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
        } else {
            v19 = 0;
        }
        *(uint64_t*)(v1 - 0x20) = v19;
        uint64_t v21 = v1 - 0x18;
        *(uint64_t*)v21 = v19;
        struct s_630340_1 *v22 = (struct s_630340_1 *)runtime_newobject(&g_64faa0) /* arguments inferred */;
        v22->field_0 = *(uint64_t*)v10;
        v22->field_8 = 0x143;
        v22->field_10 = 0;
        v22->field_18 = *(uint64_t*)v21;
        syscall___LazyProc__Call(g_b9f1b0, v22, 4, 4) /* arguments inferred */;
        v14 = *(uint64_t*)v15 + 1;
        if ((int64_t)*(uint64_t*)v8 <= (int64_t)v14) {
            v12 = (uint64_t *)runtime_newobject(&g_64faa0) /* arguments inferred */;
            *v12 = *(uint64_t*)v10;
            v12[1] = 0x14e;
            *(uint128_t*)(v12 + 2 /* 0x10 bytes */) = unknown_xmm15_6303c0;
            syscall___LazyProc__Call(g_b9f1b0, v12, 4, 4) /* arguments inferred */;
            return;
        }
        v13 = *(uint64_t*)v16 + 0x10;
    }
}
