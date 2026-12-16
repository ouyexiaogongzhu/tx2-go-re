struct s_8c55c0_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
struct s_8c55c0_2 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
// assumes: go_internal_amd64 at 15 calls with inferred arguments; 1 store overwritten before any read not shown
uint64_t main_writeQueryJSON(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi) {
    extern uint32_t g_de8f20;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    uint64_t v6 = rcx;
    uint64_t v7 = rsi;
    uint64_t v8 = rdi;
    while (v1 - 0x30 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v6;
        *(uint64_t*)(v1 + 0x20) = v8;
        *(uint64_t*)(v1 + 0x28) = v7;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_8c57f7 + 8);
        v5 = *(uint64_t*)(unknown_rsp_8c57f7 + 0x10);
        v6 = *(uint64_t*)(unknown_rsp_8c57f7 + 0x18);
        v8 = *(uint64_t*)(unknown_rsp_8c57f7 + 0x20);
        v7 = *(uint64_t*)(unknown_rsp_8c57f7 + 0x28);
        v1 = unknown_rsp_8c57f7;
        v2 = unknown_r14_8c57f7;
        v3 = unknown_rbp_8c57f7;
    }
    uint64_t v9 = v1 - 8;
    *(uint64_t*)v9 = v3;
    uint64_t v10 = v1 + 8;
    *(uint64_t*)v10 = v4;
    uint64_t v11 = v1 + 0x10;
    *(uint64_t*)v11 = v5;
    uint64_t v12 = v1 - 0x88;
    *(uint64_t*)v12 = v6;
    uint64_t v13 = v1 + 0x28;
    *(uint64_t*)v13 = v7;
    uint64_t v14 = v1 + 0x20;
    *(uint64_t*)v14 = v8;
    uint64_t v15 = ((uint64_t (*)())*(uint64_t*)(v4 + 0x18))(v5, v5, v6, v8, v7) /* arguments inferred */;
    uint64_t v16 = v1 - 0x78;
    *(uint64_t*)v16 = v15;
    uint64_t v18;
    uint64_t v17 = net_textproto_CanonicalMIMEHeaderKey(&g_94e222, 0xc, &rbx=v18) /* arguments inferred */;
    uint64_t v19 = v1 - 0x60;
    *(uint64_t*)v19 = v17;
    uint64_t v20 = v1 - 0x90;
    *(uint64_t*)v20 = v18;
    uint64_t v21 = runtime_newobject(&g_8eaba0) /* arguments inferred */;
    uint64_t v22 = v1 - 0x68;
    *(uint64_t*)v22 = v21;
    *(uint64_t*)(v21 + 8) = 0x1f;
    *(uint64_t*)v21 = (uint64_t)&g_963986;
    struct s_8c55c0_1 *v23 = (struct s_8c55c0_1 *)runtime_mapassign_faststr(&g_924140, *(uint64_t*)v16, *(uint64_t*)v19, *(uint64_t*)v20) /* arguments inferred */;
    v23->field_8 = v23->field_10 = 1;
    if (g_de8f20 != 0) {
        runtime_gcWriteBarrierCX(v23) /* arguments inferred */;
    } else {
        v23->field_0 = *(uint64_t*)v22;
    }
    uint64_t v24 = ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v10 + 0x18))(*(uint64_t*)v11) /* arguments inferred */;
    uint64_t v25 = v1 - 0x80;
    *(uint64_t*)v25 = v24;
    uint64_t v27;
    uint64_t v26 = net_textproto_CanonicalMIMEHeaderKey(&g_94ef2c, 0xd, &rbx=v27) /* arguments inferred */;
    *(uint64_t*)v19 = v26;
    *(uint64_t*)v20 = v27;
    uint64_t v28 = runtime_newobject(&g_8eaba0) /* arguments inferred */;
    uint64_t v29 = v1 - 0x70;
    *(uint64_t*)v29 = v28;
    *(uint64_t*)(v28 + 8) = 8;
    *(uint64_t*)v28 = (uint64_t)&g_94bce4;
    struct s_8c55c0_2 *v30 = (struct s_8c55c0_2 *)runtime_mapassign_faststr(&g_924140, *(uint64_t*)v25, *(uint64_t*)v19, *(uint64_t*)v20) /* arguments inferred */;
    v30->field_8 = v30->field_10 = 1;
    if (g_de8f20 != 0) {
        runtime_gcWriteBarrierCX(v30) /* arguments inferred */;
    } else {
        v30->field_0 = *(uint64_t*)v29;
    }
    uint64_t *v31 = *(uint64_t **)v10;
    ((uint64_t (*)())v31[5])(*(uint64_t*)v11, *(uint64_t*)v12, v31) /* arguments inferred */;
    uint64_t v32 = runtime_convI2I(&g_902ac0, *(uint64_t*)v10) /* arguments inferred */;
    uint64_t v33 = v1 - 0x58;
    *(uint64_t*)(v1 - 0xc0) = v9;
    *(uint64_t*)v33 = sub_463470(v32) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x50) = *(uint64_t*)v11;
    uint64_t v34 = v1 - 0x38;
    *(uint8_t*)v34 = 0;
    return encoding_json___Encoder__Encode(v33, *(uint64_t*)v14, *(uint64_t*)v13) /* arguments inferred */;
}
