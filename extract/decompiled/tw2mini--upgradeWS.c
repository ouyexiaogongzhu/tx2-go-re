struct s_8810a0_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8810a0_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8810a0_3 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 25 calls with inferred arguments
uint64_t main_upgradeWS(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint32_t g_d840a0;
    extern uint64_t g_d2b150;
    uint64_t v7;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rcx;
    uint64_t v5 = rbx;
    uint64_t v6 = rax;
    while (true) {
        v7 = v1 - 0x18;
        if (v7 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v6;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v6 = *(uint64_t*)(unknown_rsp_881499 + 8);
        v5 = *(uint64_t*)(unknown_rsp_881499 + 0x10);
        v4 = *(uint64_t*)(unknown_rsp_881499 + 0x18);
        v1 = unknown_rsp_881499;
        v2 = unknown_r14_881499;
        v3 = unknown_rbp_881499;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v8 = v1 + 0x18;
    *(uint64_t*)v8 = v4;
    uint64_t v9 = v1 + 0x10;
    *(uint64_t*)v9 = v5;
    uint64_t v10 = v1 + 8;
    *(uint64_t*)v10 = v6;
    uint64_t v11 = net_textproto_MIMEHeader_Get(*(uint64_t*)(v4 + 0x38), &g_8f5b03, 7) /* arguments inferred */;
    if ((uint8_t)strings_EqualFold(v11) /* arguments inferred */ == 0) {
        net_http_Error(*(uint64_t*)v10, *(uint64_t*)v9, &g_9093b3, 0x1a, 0x190) /* arguments inferred */;
        struct s_8810a0_3 *v12 = (struct s_8810a0_3 *)runtime_newobject(&g_8bb120) /* arguments inferred */;
        v12->field_8 = 0xd;
        v12->field_0 = (uint64_t)&g_8f9b11;
        return 0;
    }
    uint64_t v13;
    uint64_t v14 = net_textproto_MIMEHeader_Get(*(uint64_t*)(*(uint64_t*)v8 + 0x38), &g_8fd34f, 0x11, &rbx=v13) /* arguments inferred */;
    if (v13 == 0) {
        net_http_Error(*(uint64_t*)v10, *(uint64_t*)v9, &g_9084b4, 0x19, 0x190) /* arguments inferred */;
        struct s_8810a0_2 *v15 = (struct s_8810a0_2 *)runtime_newobject(&g_8bb120) /* arguments inferred */;
        v15->field_8 = 6;
        v15->field_0 = (uint64_t)&g_8f544a;
        return 0;
    }
    uint64_t v16 = v1 - 0x48;
    *(uint64_t*)v16 = v14;
    uint64_t v17 = v1 - 0x60;
    *(uint64_t*)v17 = v13;
    uint64_t v18 = runtime_newobject(&g_8d42c0) /* arguments inferred */;
    uint64_t v19 = v1 - 0x30;
    *(uint64_t*)v19 = v18;
    *(uint64_t*)v18 = 0xefcdab8967452301;
    *(uint64_t*)(v18 + 8) = 0x1032547698badcfe;
    *(uint32_t*)(v18 + 0x10) = 0xc3d2e1f0;
    *(uint128_t*)(v18 + 0x58) = unknown_xmm15_881147;
    uint64_t v20 = runtime_convI2I(&g_8b6660, &g_a2a3e0, 0x1032547698badcfe) /* arguments inferred */;
    uint64_t v21 = v1 - 0x10;
    *(uint64_t*)v21 = v20;
    uint64_t v22 = runtime_concatstring2(0, *(uint64_t*)v16, *(uint64_t*)v17, &g_90f968, 0x24) /* arguments inferred */;
    io_WriteString(*(uint64_t*)v21, *(uint64_t*)v19, v22) /* arguments inferred */;
    uint64_t v23 = crypto_sha1___digest__Sum(*(uint64_t*)v19, 0, 0, 0) /* arguments inferred */;
    uint64_t v24;
    uint64_t v25 = encoding_base64___Encoding__EncodeToString(g_d2b150, v23, &rbx=v24) /* arguments inferred */;
    uint64_t v26 = v1 - 0x20;
    *(uint64_t*)v26 = v25;
    uint64_t v27 = v1 - 0x50;
    *(uint64_t*)v27 = v24;
    uint64_t v28 = runtime_assertI2I2(&g_8b6ae0, *(uint64_t*)v10, *(uint64_t*)v9) /* arguments inferred */;
    if (v28 == 0) {
        net_http_Error(*(uint64_t*)v10, *(uint64_t*)v9, &g_8fed85, 0x12, 0x1f4) /* arguments inferred */;
        struct s_8810a0_1 *v29 = (struct s_8810a0_1 *)runtime_newobject(&g_8bb120) /* arguments inferred */;
        v29->field_8 = 0xb;
        v29->field_0 = (uint64_t)&g_8f84f8;
        return 0;
    }
    uint64_t v31;
    uint64_t v30;
    uint64_t v33;
    uint64_t v32 = ((uint64_t (*)())*(uint64_t*)(v28 + 0x18))(/* unknown arguments */&rbx=v31, &rcx=v30, &rdi=v33);
    if (v33 != 0) return 0;
    uint64_t v34 = v1 - 0x28;
    *(uint64_t*)v34 = v31;
    *(uint64_t*)v7 = v32;
    uint64_t v35 = v1 - 0x40;
    *(uint64_t*)v35 = v30;
    uint64_t v36 = runtime_concatstring3(0, &g_9189a8, 0x61, *(uint64_t*)v26, *(uint64_t*)v27, &g_8f43e2, 4) /* arguments inferred */;
    uint64_t v37 = runtime_stringtoslicebyte(0, v36) /* arguments inferred */;
    uint64_t v39;
    uint64_t v38;
    ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v7 + 0x50))(*(uint64_t*)v34, v37, &rbx=v39, &rcx=v38) /* arguments inferred */;
    if (v39 != 0) {
        *(uint64_t*)(v1 - 0x38) = v38;
        *(uint64_t*)(v1 - 0x58) = v39;
        ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v7 + 0x18))(*(uint64_t*)v34) /* arguments inferred */;
        return 0;
    }
    uint64_t v40 = runtime_newobject(&g_8d5100, /*?*/ v39) /* arguments inferred */;
    *(uint64_t*)v40 = *(uint64_t*)v7;
    if (g_d840a0 != 0) {
        v40 = runtime_gcWriteBarrierDX(v40) /* arguments inferred */;
    } else {
        *(uint64_t*)(v40 + 8) = *(uint64_t*)v34;
    }
    uint64_t v41 = *(uint64_t*)(*(uint64_t*)v35);
    if (g_d840a0 != 0) {
        return runtime_gcWriteBarrierDX(v40) /* arguments inferred */;
    }
    *(uint64_t*)(v40 + 0x10) = v41;
    return v40;
}
