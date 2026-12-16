struct s_62ffa0_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
// assumes: go_internal_amd64 at 9 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main_lvSetText(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi) {
    extern uint32_t g_bf69a0;
    extern uint64_t g_b9f1b0;
    uint64_t v26;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdi;
    uint64_t v5 = rcx;
    uint64_t v6 = rax;
    uint64_t v7 = rbx;
    uint64_t v8 = rsi;
    while (v1 - 0x18 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v6;
        *(uint64_t*)(v1 + 0x10) = v7;
        *(uint64_t*)(v1 + 0x18) = v5;
        *(uint64_t*)(v1 + 0x20) = v4;
        *(uint64_t*)(v1 + 0x28) = v8;
        runtime_morestack_noctxt(/* unknown arguments */);
        v6 = *(uint64_t*)(unknown_rsp_630160 + 8);
        v7 = *(uint64_t*)(unknown_rsp_630160 + 0x10);
        v5 = *(uint64_t*)(unknown_rsp_630160 + 0x18);
        v4 = *(uint64_t*)(unknown_rsp_630160 + 0x20);
        v8 = *(uint64_t*)(unknown_rsp_630160 + 0x28);
        v1 = unknown_rsp_630160;
        v2 = unknown_r14_630160;
        v3 = unknown_rbp_630160;
    }
    uint64_t v9 = v1 - 8;
    *(uint64_t*)v9 = v3;
    *(uint64_t*)(v1 + 0x20) = v4;
    uint64_t v10 = v1 + 0x18;
    *(uint64_t*)v10 = v5;
    uint64_t v11 = v1 + 8;
    *(uint64_t*)v11 = v6;
    uint64_t v12 = v1 + 0x10;
    *(uint64_t*)v12 = v7;
    uint64_t v13 = v1 + 0x28;
    *(uint64_t*)v13 = v8;
    uint64_t v16;
    uint64_t v14;
    uint64_t v15 = syscall_UTF16FromString(v4, v8, v5, v4, v8, &rbx=v16, &rdi=v14) /* arguments inferred */;
    if (v14 == 0) {
        if (v16 == 0) {
            runtime_panicIndex(0) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
    } else {
        v15 = 0;
    }
    uint64_t v17 = v1 - 0x78;
    *(uint64_t*)v17 = v15;
    uint64_t v18 = runtime_newobject(&g_68c1a0) /* arguments inferred */;
    uint64_t v19 = v1 - 0x60;
    *(uint64_t*)v19 = 1;
    uint64_t v20 = v1 - 0x58;
    uint64_t v21 = v1 - 0xa8;
    *(uint64_t*)v21 = v9;
    uint64_t v22 = sub_46379a(v18) /* arguments inferred */;
    uint64_t v23 = *(uint64_t*)v21;
    uint64_t v24 = *(uint64_t*)v12;
    *(uint32_t*)(v1 - 0x5c) = v24;
    *(uint32_t*)v20 = *(uint64_t*)v10;
    *(uint64_t*)(v1 - 0x48) = *(uint64_t*)v17;
    *(uint32_t*)(v1 - 0x40) = *(uint64_t*)v13 + 1;
    if (g_bf69a0 != 0) {
        uint64_t v25 = v1 - 0x68;
        *(uint64_t*)v25 = v22;
        runtime_typedmemmove(&g_68c1a0, v22, v19) /* arguments inferred */;
        v26 = *(uint64_t*)v25;
    } else {
        uint64_t v27 = *(uint64_t*)v19;
        *(uint64_t*)v22 = v27;
        *(uint64_t*)v21 = v23;
        v26 = sub_46379a(v22, v27, v24, v22 + 8, v20) /* arguments inferred */;
    }
    uint64_t v28 = v1 - 0x70;
    *(uint64_t*)v28 = v26;
    struct s_62ffa0_1 *v29 = (struct s_62ffa0_1 *)runtime_newobject(&g_64faa0) /* arguments inferred */;
    v29->field_0 = *(uint64_t*)v11;
    v29->field_8 = 0x1074;
    v29->field_10 = *(uint64_t*)v12;
    v29->field_18 = *(uint64_t*)v28;
    syscall___LazyProc__Call(g_b9f1b0, v29, 4, 4) /* arguments inferred */;
}
