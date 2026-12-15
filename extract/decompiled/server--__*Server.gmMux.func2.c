struct s_a02740_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
struct s_a02740_2 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
// assumes: go_internal_amd64 at 15 calls with inferred arguments
uint64_t tx2_internal_server___Server__gmMux_func2(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint32_t g_19d7cc0;
    extern uint64_t g_1964460;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    uint64_t v6 = rcx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_a02978 + 8);
        v5 = *(uint64_t*)(unknown_rsp_a02978 + 0x10);
        v6 = *(uint64_t*)(unknown_rsp_a02978 + 0x18);
        v1 = unknown_rsp_a02978;
        v2 = unknown_r14_a02978;
        v3 = unknown_rbp_a02978;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v7 = v1 + 8;
    *(uint64_t*)v7 = v4;
    uint64_t v8 = v1 + 0x10;
    *(uint64_t*)v8 = v5;
    uint64_t v10;
    uint64_t v11;
    uint64_t v12;
    uint64_t v9 = embed_FS_ReadFile(g_1964460, &g_cd6b12, 0xa, &rbx=v10, &rcx=v11, &rdi=v12) /* arguments inferred */;
    if (v12 != 0) {
        return net_http_Error(*(uint64_t*)v7, *(uint64_t*)v8, &g_cd6edc, 0xa, 0x1f4) /* arguments inferred */;
    }
    uint64_t v13 = v1 - 0x48;
    *(uint64_t*)v13 = v11;
    uint64_t v14 = v1 - 0x50;
    *(uint64_t*)v14 = v10;
    uint64_t v15 = v1 - 0x28;
    *(uint64_t*)v15 = v9;
    uint64_t v16 = ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v7 + 0x18))(*(uint64_t*)v8) /* arguments inferred */;
    uint64_t v17 = v1 - 0x30;
    *(uint64_t*)v17 = v16;
    uint64_t v19;
    uint64_t v18 = net_textproto_CanonicalMIMEHeaderKey(&g_cd8503, 0xc, &rbx=v19) /* arguments inferred */;
    uint64_t v20 = v1 - 0x10;
    *(uint64_t*)v20 = v18;
    uint64_t v21 = v1 - 0x40;
    *(uint64_t*)v21 = v19;
    uint64_t v22 = runtime_newobject(&g_c44e20) /* arguments inferred */;
    uint64_t v23 = v1 - 0x18;
    *(uint64_t*)v23 = v22;
    *(uint64_t*)(v22 + 8) = 0x18;
    *(uint64_t*)v22 = (uint64_t)&g_cef4bc;
    struct s_a02740_1 *v24 = (struct s_a02740_1 *)runtime_mapassign_faststr(&g_c94b60, *(uint64_t*)v17, *(uint64_t*)v20, *(uint64_t*)v21) /* arguments inferred */;
    v24->field_8 = v24->field_10 = 1;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierCX(v24) /* arguments inferred */;
    } else {
        v24->field_0 = *(uint64_t*)v23;
    }
    uint64_t v25 = ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v7 + 0x18))(*(uint64_t*)v8) /* arguments inferred */;
    uint64_t v26 = v1 - 0x38;
    *(uint64_t*)v26 = v25;
    uint64_t v28;
    uint64_t v27 = net_textproto_CanonicalMIMEHeaderKey(&g_cd9e77, 0xd, &rbx=v28) /* arguments inferred */;
    *(uint64_t*)v20 = v27;
    *(uint64_t*)v21 = v28;
    uint64_t v29 = runtime_newobject(&g_c44e20) /* arguments inferred */;
    uint64_t v30 = v1 - 0x20;
    *(uint64_t*)v30 = v29;
    *(uint64_t*)(v29 + 8) = 8;
    *(uint64_t*)v29 = (uint64_t)&g_cd4b96;
    struct s_a02740_2 *v31 = (struct s_a02740_2 *)runtime_mapassign_faststr(&g_c94b60, *(uint64_t*)v26, *(uint64_t*)v20, *(uint64_t*)v21) /* arguments inferred */;
    v31->field_8 = v31->field_10 = 1;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierCX(v31) /* arguments inferred */;
    } else {
        v31->field_0 = *(uint64_t*)v30;
    }
    uint64_t *v32 = *(uint64_t **)v7;
    ((uint64_t (*)())v32[5])(*(uint64_t*)v8, 0xc8, v32) /* arguments inferred */;
    return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v7 + 0x20))(*(uint64_t*)v8, *(uint64_t*)v15, *(uint64_t*)v14, *(uint64_t*)v13) /* arguments inferred */;
}
