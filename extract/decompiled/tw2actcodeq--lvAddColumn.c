struct s_62fba0_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
// assumes: go_internal_amd64 at 7 calls with inferred arguments; the return value is not shown: every call in the image (20 sites) overwrites the result registers before reading them
void main_lvAddColumn(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8) {
    extern uint32_t g_bf69a0;
    extern uint64_t g_b9f1b0;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rcx;
    uint64_t v5 = r8;
    uint64_t v6 = rax;
    uint64_t v7 = rbx;
    uint64_t v8 = rsi;
    uint64_t v9 = rdi;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v6;
        *(uint64_t*)(v1 + 0x10) = v7;
        *(uint64_t*)(v1 + 0x18) = v4;
        *(uint64_t*)(v1 + 0x20) = v9;
        *(uint32_t*)(v1 + 0x28) = v8;
        *(uint8_t*)(v1 + 0x2c) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v6 = *(uint64_t*)(unknown_rsp_62fd2f + 8);
        v7 = *(uint64_t*)(unknown_rsp_62fd2f + 0x10);
        v4 = *(uint64_t*)(unknown_rsp_62fd2f + 0x18);
        v9 = *(uint64_t*)(unknown_rsp_62fd2f + 0x20);
        v8 = *(uint32_t*)(unknown_rsp_62fd2f + 0x28);
        v5 = *(uint8_t*)(unknown_rsp_62fd2f + 0x2c);
        v1 = unknown_rsp_62fd2f;
        v2 = unknown_r14_62fd2f;
        v3 = unknown_rbp_62fd2f;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 0x18) = v4;
    uint64_t v10 = v1 + 0x2c;
    *(uint8_t*)v10 = v5;
    uint64_t v11 = v1 + 8;
    *(uint64_t*)v11 = v6;
    uint64_t v12 = v1 + 0x10;
    *(uint64_t*)v12 = v7;
    uint64_t v13 = v1 + 0x28;
    *(uint32_t*)v13 = v8;
    uint64_t v17;
    uint64_t v14;
    uint64_t v19;
    uint64_t v18;
    uint64_t v15;
    uint64_t v16 = syscall_UTF16FromString(v4, v9, v4, v9, v8, v5, &rbx=v17, &rcx=v14, &rdi=v19, &rsi=v18, &r8=v15) /* arguments inferred */;
    if (v19 == 0) {
        if (v17 == 0) {
            runtime_panicIndex(0) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
    } else {
        v16 = 0;
    }
    uint64_t v20 = v1 - 0x58;
    *(uint64_t*)v20 = v16;
    uint64_t v21 = runtime_newobject(&g_689180, /*?*/ v17, /*?*/ v14, /*?*/ v19, /*?*/ v18, /*?*/ v15) /* arguments inferred */;
    uint64_t v22 = v1 - 0x40;
    *(uint64_t*)v22 = 7;
    uint64_t v23 = v1 - 0x38;
    *(uint128_t*)v23 = unknown_xmm15_62fc08;
    uint64_t v24 = v1 - 0x28;
    *(uint128_t*)v24 = unknown_xmm15_62fc08;
    uint64_t v25 = v1 - 0x18;
    *(uint128_t*)v25 = unknown_xmm15_62fc08;
    *(uint32_t*)(v1 - 0x3c) = *(uint8_t*)v10;
    *(uint32_t*)v23 = *(uint32_t*)v13;
    *(uint64_t*)(v1 - 0x30) = *(uint64_t*)v20;
    *(uint32_t*)(v1 - 0x24) = *(uint64_t*)v12;
    if (g_bf69a0 != 0) {
        uint64_t v26 = v1 - 0x48;
        *(uint64_t*)v26 = v21;
        runtime_typedmemmove(&g_689180, v21, v22) /* arguments inferred */;
        v21 = *(uint64_t*)v26;
    } else {
        *(uint64_t*)v21 = *(uint64_t*)v22;
        *(uint128_t*)(v21 + 8) = *(uint128_t*)v23;
        *(uint128_t*)(v21 + 0x18) = *(uint128_t*)v24;
        *(uint128_t*)(v21 + 0x28) = *(uint128_t*)v25;
    }
    uint64_t v27 = v1 - 0x50;
    *(uint64_t*)v27 = v21;
    struct s_62fba0_1 *v28 = (struct s_62fba0_1 *)runtime_newobject(&g_64faa0) /* arguments inferred */;
    v28->field_0 = *(uint64_t*)v11;
    v28->field_8 = 0x1061;
    v28->field_10 = *(uint64_t*)v12;
    v28->field_18 = *(uint64_t*)v27;
    syscall___LazyProc__Call(g_b9f1b0, v28, 4, 4) /* arguments inferred */;
}
