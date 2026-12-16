struct s_8b7ea0_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
struct s_8b7ea0_2 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
// assumes: go_internal_amd64 at 17 calls with inferred arguments
uint64_t main___gmServer__mux_func1(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint32_t g_e0ff30;
    extern uint64_t g_da8978;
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
        v5 = *(uint64_t*)(unknown_rsp_8b80f4 + 8);
        v4 = *(uint64_t*)(unknown_rsp_8b80f4 + 0x10);
        v6 = *(uint64_t*)(unknown_rsp_8b80f4 + 0x18);
        v1 = unknown_rsp_8b80f4;
        v2 = unknown_r14_8b80f4;
        v3 = unknown_rbp_8b80f4;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v7 = v1 + 0x10;
    *(uint64_t*)v7 = v4;
    uint64_t v8 = v1 + 8;
    *(uint64_t*)v8 = v5;
    uint64_t v9;
    uint64_t v11;
    uint64_t v12;
    uint64_t v10 = embed_FS_ReadFile(g_da8978, &g_950035, 0xa, &rbx=v9, &rcx=v11, &rdi=v12) /* arguments inferred */;
    if (v12 != 0) {
        uint64_t v13 = ((uint64_t (*)())*(uint64_t*)(v12 + 0x18))(/* unknown arguments */);
        uint64_t v14 = runtime_concatstring2(0, &g_95d7e4, 0x16, v13) /* arguments inferred */;
        return net_http_Error(*(uint64_t*)v8, *(uint64_t*)v7, v14) /* arguments inferred */;
    }
    uint64_t v15 = v1 - 0x48;
    *(uint64_t*)v15 = v9;
    uint64_t v16 = v1 - 0x10;
    *(uint64_t*)v16 = v10;
    uint64_t v17 = v1 - 0x40;
    *(uint64_t*)v17 = v11;
    uint64_t v18 = ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v8 + 0x18))(*(uint64_t*)v7) /* arguments inferred */;
    uint64_t v19 = v1 - 0x30;
    *(uint64_t*)v19 = v18;
    uint64_t v20;
    uint64_t v21 = net_textproto_CanonicalMIMEHeaderKey(&g_95101e, 0xc, &rbx=v20) /* arguments inferred */;
    uint64_t v22 = v1 - 0x18;
    *(uint64_t*)v22 = v21;
    uint64_t v23 = v1 - 0x50;
    *(uint64_t*)v23 = v20;
    uint64_t v24 = runtime_newobject(&g_8edd00) /* arguments inferred */;
    uint64_t v25 = v1 - 0x20;
    *(uint64_t*)v25 = v24;
    *(uint64_t*)(v24 + 8) = 0x18;
    *(uint64_t*)v24 = (uint64_t)&g_960cda;
    struct s_8b7ea0_1 *v26 = (struct s_8b7ea0_1 *)runtime_mapassign_faststr(&g_927ca0, *(uint64_t*)v19, *(uint64_t*)v22, *(uint64_t*)v23) /* arguments inferred */;
    v26->field_8 = v26->field_10 = 1;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierCX(v26) /* arguments inferred */;
    } else {
        v26->field_0 = *(uint64_t*)v25;
    }
    uint64_t v27 = ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v8 + 0x18))(*(uint64_t*)v7) /* arguments inferred */;
    uint64_t v28 = v1 - 0x38;
    *(uint64_t*)v28 = v27;
    uint64_t v29;
    uint64_t v30 = net_textproto_CanonicalMIMEHeaderKey(&g_951bd9, 0xd, &rbx=v29) /* arguments inferred */;
    *(uint64_t*)v22 = v30;
    *(uint64_t*)v23 = v29;
    uint64_t v31 = runtime_newobject(&g_8edd00) /* arguments inferred */;
    uint64_t v32 = v1 - 0x28;
    *(uint64_t*)v32 = v31;
    *(uint64_t*)(v31 + 8) = 8;
    *(uint64_t*)v31 = (uint64_t)&g_94ed4f;
    struct s_8b7ea0_2 *v33 = (struct s_8b7ea0_2 *)runtime_mapassign_faststr(&g_927ca0, *(uint64_t*)v28, *(uint64_t*)v22, *(uint64_t*)v23) /* arguments inferred */;
    v33->field_8 = v33->field_10 = 1;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierCX(v33) /* arguments inferred */;
    } else {
        v33->field_0 = *(uint64_t*)v32;
    }
    uint64_t *v34 = *(uint64_t **)v8;
    ((uint64_t (*)())v34[5])(*(uint64_t*)v7, 0xc8, v34) /* arguments inferred */;
    return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v8 + 0x20))(*(uint64_t*)v7, *(uint64_t*)v16, *(uint64_t*)v15, *(uint64_t*)v17) /* arguments inferred */;
}
