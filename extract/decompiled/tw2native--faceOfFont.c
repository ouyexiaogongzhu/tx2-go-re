struct s_7790a0_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_7790a0_2 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
struct s_7790a0_3 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 14 calls with inferred arguments; 1 store overwritten before any read not shown
uint64_t main_faceOfFont(uint64_t rax) {
    extern uint64_t g_18e3dd0, g_18e3e78, g_18e3e88, g_18e3df8;
    uint64_t v6;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint128_t v4 = xmm15;
    uint64_t v5 = rax;
    while (true) {
        v6 = v1 - 8;
        if (v6 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_779344 + 8);
        v1 = unknown_rsp_779344;
        v2 = unknown_r14_779344;
        v3 = unknown_rbp_779344;
        v4 = unknown_xmm15_779344;
    }
    *(uint64_t*)v6 = v3;
    uint64_t v7 = v1 - 0x10;
    *(uint64_t*)v7 = 0;
    uint64_t v8 = v1 - 0x61;
    *(uint8_t*)v8 = 0;
    uint64_t v9 = v1 - 0x38;
    *(uint128_t*)v9 = v4;
    if (v5 == 0) {
        *(uint128_t*)v9 = v4;
        return 0;
    }
    uint64_t v10 = v1 + 8;
    *(uint64_t*)v10 = v5;
    uint64_t v11 = runtime_newobject(&g_7c4960) /* arguments inferred */;
    uint64_t v12 = syscall___LazyProc__Call(g_18e3dd0, v11, 1, 1) /* arguments inferred */;
    if (v12 == 0) {
        *(uint128_t*)v9 = unknown_xmm15_779112;
        return 0;
    }
    uint64_t v13 = v1 - 0x50;
    *(uint64_t*)v13 = v12;
    uint64_t v14 = v1 - 0x28;
    uint64_t v15 = g_18e3e78;
    *(uint128_t*)v14 = unknown_xmm15_779112;
    uint64_t v16 = v1 - 0x18;
    *(uint64_t*)v14 = (uint64_t)main_faceOfFont_func1 /* 0x779360 */;
    *(uint64_t*)(v1 - 0x20) = v15;
    *(uint64_t*)v16 = v12;
    *(uint64_t*)v7 = v14;
    *(uint8_t*)v8 = 1;
    struct s_7790a0_1 *v17 = (struct s_7790a0_1 *)runtime_newobject(&g_7c5260) /* arguments inferred */;
    v17->field_0 = *(uint64_t*)v13;
    v17->field_8 = *(uint64_t*)v10;
    uint64_t v18 = syscall___LazyProc__Call(g_18e3e88, v17, 2, 2) /* arguments inferred */;
    uint64_t v19 = v1 - 0x60;
    *(uint64_t*)v19 = v18;
    uint64_t v20 = runtime_makeslice(&g_7c3500, 0x80, 0x80) /* arguments inferred */;
    uint64_t v21 = v1 - 0x40;
    *(uint64_t*)v21 = v20;
    uint64_t v22 = v1 - 0x48;
    *(uint64_t*)v22 = v20;
    struct s_7790a0_2 *v23 = (struct s_7790a0_2 *)runtime_newobject(&g_7c57a0) /* arguments inferred */;
    v23->field_0 = *(uint64_t*)v13;
    v23->field_8 = 0x80;
    v23->field_10 = *(uint64_t*)v22;
    uint64_t v24 = syscall___LazyProc__Call(g_18e3df8, v23, 3, 3) /* arguments inferred */;
    uint64_t v25 = v1 - 0x58;
    *(uint64_t*)v25 = v24;
    struct s_7790a0_3 *v26 = (struct s_7790a0_3 *)runtime_newobject(&g_7c5260) /* arguments inferred */;
    v26->field_0 = *(uint64_t*)v13;
    v26->field_8 = *(uint64_t*)v19;
    uint64_t v27 = syscall___LazyProc__Call(g_18e3e88, v26, 2, 2) /* arguments inferred */;
    uint64_t v28 = *(uint64_t*)v25;
    if (v28 <= 1) {
        *(uint128_t*)v9 = unknown_xmm15_779240;
        *(uint8_t*)v8 = 0;
        uint64_t v29 = *(uint64_t*)(*(uint64_t*)v7);
        ((uint64_t (*)())v29)(v29) /* arguments inferred */;
        return *(uint64_t*)v9;
    }
    if (v28 - 1 > 0x80) {
        runtime_panicSliceAcapU(v27) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v31;
    uint64_t v30 = syscall_UTF16ToString(*(uint64_t*)v21, v28 - 1, 0x80, &rbx=v31) /* arguments inferred */;
    *(uint64_t*)v9 = v30;
    *(uint64_t*)(v1 - 0x30) = v31;
    *(uint8_t*)v8 = 0;
    ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v7))(v30) /* arguments inferred */;
    return *(uint64_t*)v9;
}
