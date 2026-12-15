struct s_9ffa80_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
// assumes: go_internal_amd64 at 7 calls with inferred arguments
uint64_t tx2_internal_server_gmMapImgHandler_func1(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint32_t g_19d7cc0;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    uint64_t v6 = rcx;
    uint64_t v7 = rdx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v6;
        runtime_morestack(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_9ffb8d + 8);
        v5 = *(uint64_t*)(unknown_rsp_9ffb8d + 0x10);
        v6 = *(uint64_t*)(unknown_rsp_9ffb8d + 0x18);
        v1 = unknown_rsp_9ffb8d;
        v2 = unknown_r14_9ffb8d;
        v3 = unknown_rbp_9ffb8d;
        v7 = unknown_rdx_9ffb8d;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v8 = v1 + 8;
    *(uint64_t*)v8 = v4;
    uint64_t v9 = v1 + 0x10;
    *(uint64_t*)v9 = v5;
    uint64_t v10 = v1 - 0x10;
    *(uint64_t*)v10 = v6;
    uint64_t v11 = *(uint64_t*)(v7 + 8);
    uint64_t v12 = v1 - 0x40;
    *(uint64_t*)v12 = v11;
    uint64_t v13 = v1 - 0x30;
    *(uint64_t*)v13 = *(uint64_t*)(v7 + 0x10);
    uint64_t v14 = *(uint64_t*)(v4 + 0x18);
    uint64_t v15 = ((uint64_t (*)())v14)(v5, v5, v6, v14, v11) /* arguments inferred */;
    uint64_t v16 = v1 - 0x18;
    *(uint64_t*)v16 = v15;
    uint64_t v18;
    uint64_t v17 = net_textproto_CanonicalMIMEHeaderKey(&g_cd9e77, 0xd, &rbx=v18) /* arguments inferred */;
    uint64_t v19 = v1 - 0x20;
    *(uint64_t*)v19 = v17;
    uint64_t v20 = v1 - 0x38;
    *(uint64_t*)v20 = v18;
    uint64_t v21 = runtime_newobject(&g_c44e20) /* arguments inferred */;
    uint64_t v22 = v1 - 0x28;
    *(uint64_t*)v22 = v21;
    *(uint64_t*)(v21 + 8) = 8;
    *(uint64_t*)v21 = (uint64_t)&g_cd4b8e;
    struct s_9ffa80_1 *v23 = (struct s_9ffa80_1 *)runtime_mapassign_faststr(&g_c94b60, *(uint64_t*)v16, *(uint64_t*)v19, *(uint64_t*)v20) /* arguments inferred */;
    v23->field_8 = v23->field_10 = 1;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierDX(v23) /* arguments inferred */;
    } else {
        v23->field_0 = *(uint64_t*)v22;
    }
    return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v12 + 0x18))(*(uint64_t*)v13, *(uint64_t*)v8, *(uint64_t*)v9, *(uint64_t*)v10) /* arguments inferred */;
}
