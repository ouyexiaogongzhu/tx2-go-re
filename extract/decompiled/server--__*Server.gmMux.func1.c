struct s_a02500_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
struct s_a02500_2 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
// assumes: go_internal_amd64 at 14 calls with inferred arguments
uint64_t tx2_internal_server___Server__gmMux_func1(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi) {
    extern uint32_t g_19d7cc0;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdi;
    uint64_t v5 = rsi;
    uint64_t v6 = rax;
    uint64_t v7 = rbx;
    uint64_t v8 = rcx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v6;
        *(uint64_t*)(v1 + 0x10) = v7;
        *(uint64_t*)(v1 + 0x18) = v8;
        *(uint64_t*)(v1 + 0x20) = v4;
        *(uint64_t*)(v1 + 0x28) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v6 = *(uint64_t*)(unknown_rsp_a0270d + 8);
        v7 = *(uint64_t*)(unknown_rsp_a0270d + 0x10);
        v8 = *(uint64_t*)(unknown_rsp_a0270d + 0x18);
        v4 = *(uint64_t*)(unknown_rsp_a0270d + 0x20);
        v5 = *(uint64_t*)(unknown_rsp_a0270d + 0x28);
        v1 = unknown_rsp_a0270d;
        v2 = unknown_r14_a0270d;
        v3 = unknown_rbp_a0270d;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 0x20) = v4;
    *(uint64_t*)(v1 + 0x28) = v5;
    uint64_t v9 = v1 + 8;
    *(uint64_t*)v9 = v6;
    uint64_t v10 = v1 + 0x10;
    *(uint64_t*)v10 = v7;
    uint64_t v11 = v1 - 0x40;
    *(uint64_t*)v11 = v8;
    uint64_t v13;
    uint64_t v14;
    uint64_t v12 = encoding_json_Marshal(v4, v5, v8, v4, v5, &rbx=v13, &rcx=v14) /* arguments inferred */;
    uint64_t v15 = v1 - 0x28;
    *(uint64_t*)v15 = v12;
    uint64_t v16 = v1 - 0x58;
    *(uint64_t*)v16 = v13;
    uint64_t v17 = v1 - 0x50;
    *(uint64_t*)v17 = v14;
    uint64_t v18 = ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v9 + 0x18))(*(uint64_t*)v10) /* arguments inferred */;
    uint64_t v19 = v1 - 0x30;
    *(uint64_t*)v19 = v18;
    uint64_t v21;
    uint64_t v20 = net_textproto_CanonicalMIMEHeaderKey(&g_cd8503, 0xc, &rbx=v21) /* arguments inferred */;
    uint64_t v22 = v1 - 0x10;
    *(uint64_t*)v22 = v20;
    uint64_t v23 = v1 - 0x48;
    *(uint64_t*)v23 = v21;
    uint64_t v24 = runtime_newobject(&g_c44e20) /* arguments inferred */;
    uint64_t v25 = v1 - 0x18;
    *(uint64_t*)v25 = v24;
    *(uint64_t*)(v24 + 8) = 0x1f;
    *(uint64_t*)v24 = (uint64_t)&g_cf9efc;
    struct s_a02500_1 *v26 = (struct s_a02500_1 *)runtime_mapassign_faststr(&g_c94b60, *(uint64_t*)v19, *(uint64_t*)v22, *(uint64_t*)v23) /* arguments inferred */;
    v26->field_8 = v26->field_10 = 1;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierCX(v26) /* arguments inferred */;
    } else {
        v26->field_0 = *(uint64_t*)v25;
    }
    uint64_t v27 = ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v9 + 0x18))(*(uint64_t*)v10) /* arguments inferred */;
    uint64_t v28 = v1 - 0x38;
    *(uint64_t*)v28 = v27;
    uint64_t v30;
    uint64_t v29 = net_textproto_CanonicalMIMEHeaderKey(&g_cd9e77, 0xd, &rbx=v30) /* arguments inferred */;
    *(uint64_t*)v22 = v29;
    *(uint64_t*)v23 = v30;
    uint64_t v31 = runtime_newobject(&g_c44e20) /* arguments inferred */;
    uint64_t v32 = v1 - 0x20;
    *(uint64_t*)v32 = v31;
    *(uint64_t*)(v31 + 8) = 8;
    *(uint64_t*)v31 = (uint64_t)&g_cd4b96;
    struct s_a02500_2 *v33 = (struct s_a02500_2 *)runtime_mapassign_faststr(&g_c94b60, *(uint64_t*)v28, *(uint64_t*)v22, *(uint64_t*)v23) /* arguments inferred */;
    v33->field_8 = v33->field_10 = 1;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierCX(v33) /* arguments inferred */;
    } else {
        v33->field_0 = *(uint64_t*)v32;
    }
    uint64_t *v34 = *(uint64_t **)v9;
    ((uint64_t (*)())v34[5])(*(uint64_t*)v10, *(uint64_t*)v11, v34) /* arguments inferred */;
    return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v9 + 0x20))(*(uint64_t*)v10, *(uint64_t*)v15, *(uint64_t*)v16, *(uint64_t*)v17) /* arguments inferred */;
}
