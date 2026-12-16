struct s_8b4ee0_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
struct s_8b4ee0_2 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
// assumes: go_internal_amd64 at 14 calls with inferred arguments
uint64_t main___gmServer__writeJSON(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8) {
    extern uint32_t g_e0ff30;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rsi;
    uint64_t v5 = r8;
    uint64_t v6 = rbx;
    uint64_t v7 = rcx;
    uint64_t v8 = rdi;
    uint64_t v9 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v9;
        *(uint64_t*)(v1 + 0x10) = v6;
        *(uint64_t*)(v1 + 0x18) = v7;
        *(uint64_t*)(v1 + 0x20) = v8;
        *(uint64_t*)(v1 + 0x28) = v4;
        *(uint64_t*)(v1 + 0x30) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v9 = *(uint64_t*)(unknown_rsp_8b50f2 + 8);
        v6 = *(uint64_t*)(unknown_rsp_8b50f2 + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_8b50f2 + 0x18);
        v8 = *(uint64_t*)(unknown_rsp_8b50f2 + 0x20);
        v4 = *(uint64_t*)(unknown_rsp_8b50f2 + 0x28);
        v5 = *(uint64_t*)(unknown_rsp_8b50f2 + 0x30);
        v1 = unknown_rsp_8b50f2;
        v2 = unknown_r14_8b50f2;
        v3 = unknown_rbp_8b50f2;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 0x28) = v4;
    *(uint64_t*)(v1 + 0x30) = v5;
    uint64_t v10 = v1 + 0x10;
    *(uint64_t*)v10 = v6;
    uint64_t v11 = v1 + 0x18;
    *(uint64_t*)v11 = v7;
    uint64_t v12 = v1 - 0x40;
    *(uint64_t*)v12 = v8;
    uint64_t v13;
    uint64_t v14;
    uint64_t v15 = encoding_json_Marshal(v4, v5, v7, v8, v4, v5, &rbx=v13, &rcx=v14) /* arguments inferred */;
    uint64_t v16 = v1 - 0x28;
    *(uint64_t*)v16 = v15;
    uint64_t v17 = v1 - 0x58;
    *(uint64_t*)v17 = v13;
    uint64_t v18 = v1 - 0x50;
    *(uint64_t*)v18 = v14;
    uint64_t v19 = ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v10 + 0x18))(*(uint64_t*)v11) /* arguments inferred */;
    uint64_t v20 = v1 - 0x30;
    *(uint64_t*)v20 = v19;
    uint64_t v21;
    uint64_t v22 = net_textproto_CanonicalMIMEHeaderKey(&g_95101e, 0xc, &rbx=v21) /* arguments inferred */;
    uint64_t v23 = v1 - 0x10;
    *(uint64_t*)v23 = v22;
    uint64_t v24 = v1 - 0x48;
    *(uint64_t*)v24 = v21;
    uint64_t v25 = runtime_newobject(&g_8edd00) /* arguments inferred */;
    uint64_t v26 = v1 - 0x18;
    *(uint64_t*)v26 = v25;
    *(uint64_t*)(v25 + 8) = 0x1f;
    *(uint64_t*)v25 = (uint64_t)&g_9668c0;
    struct s_8b4ee0_1 *v27 = (struct s_8b4ee0_1 *)runtime_mapassign_faststr(&g_927ca0, *(uint64_t*)v20, *(uint64_t*)v23, *(uint64_t*)v24) /* arguments inferred */;
    v27->field_8 = v27->field_10 = 1;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierCX(v27) /* arguments inferred */;
    } else {
        v27->field_0 = *(uint64_t*)v26;
    }
    uint64_t v28 = ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v10 + 0x18))(*(uint64_t*)v11) /* arguments inferred */;
    uint64_t v29 = v1 - 0x38;
    *(uint64_t*)v29 = v28;
    uint64_t v30;
    uint64_t v31 = net_textproto_CanonicalMIMEHeaderKey(&g_951bd9, 0xd, &rbx=v30) /* arguments inferred */;
    *(uint64_t*)v23 = v31;
    *(uint64_t*)v24 = v30;
    uint64_t v32 = runtime_newobject(&g_8edd00) /* arguments inferred */;
    uint64_t v33 = v1 - 0x20;
    *(uint64_t*)v33 = v32;
    *(uint64_t*)(v32 + 8) = 8;
    *(uint64_t*)v32 = (uint64_t)&g_94ed4f;
    struct s_8b4ee0_2 *v34 = (struct s_8b4ee0_2 *)runtime_mapassign_faststr(&g_927ca0, *(uint64_t*)v29, *(uint64_t*)v23, *(uint64_t*)v24) /* arguments inferred */;
    v34->field_8 = v34->field_10 = 1;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierCX(v34) /* arguments inferred */;
    } else {
        v34->field_0 = *(uint64_t*)v33;
    }
    uint64_t *v35 = *(uint64_t **)v10;
    ((uint64_t (*)())v35[5])(*(uint64_t*)v11, *(uint64_t*)v12, v35) /* arguments inferred */;
    return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v10 + 0x20))(*(uint64_t*)v11, *(uint64_t*)v16, *(uint64_t*)v17, *(uint64_t*)v18) /* arguments inferred */;
}
