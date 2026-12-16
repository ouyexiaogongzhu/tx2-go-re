struct s_8b9660_1 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 9 calls with inferred arguments
uint64_t main___gmServer__mux_func21(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    uint64_t v8;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rcx;
    uint64_t v5 = rbx;
    uint64_t v6 = rax;
    uint64_t v7 = rdx;
    while (true) {
        v8 = v1 - 0x70;
        if (v8 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v6;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v4;
        runtime_morestack(/* unknown arguments */);
        v6 = *(uint64_t*)(unknown_rsp_8b9894 + 8);
        v5 = *(uint64_t*)(unknown_rsp_8b9894 + 0x10);
        v4 = *(uint64_t*)(unknown_rsp_8b9894 + 0x18);
        v1 = unknown_rsp_8b9894;
        v2 = unknown_r14_8b9894;
        v3 = unknown_rbp_8b9894;
        v7 = unknown_rdx_8b9894;
    }
    uint64_t v9 = v1 - 0xf0;
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v10 = v1 - 0x68;
    *(uint64_t*)v10 = v4;
    uint64_t v11 = v1 + 0x10;
    *(uint64_t*)v11 = v5;
    uint64_t v12 = v1 + 8;
    *(uint64_t*)v12 = v6;
    uint64_t v13 = *(uint64_t*)(v7 + 0x10);
    uint64_t v14 = v1 - 0x78;
    *(uint64_t*)v14 = v13;
    uint64_t v15 = *(uint64_t*)(v7 + 0x20);
    uint64_t v16 = v1 - 0x80;
    *(uint64_t*)v16 = v15;
    uint64_t v17 = *(uint64_t*)(v7 + 0x18);
    uint64_t v18 = v1 - 0x88;
    *(uint64_t*)v18 = v17;
    uint64_t v19 = *(uint64_t*)(*(uint64_t*)(v7 + 8));
    uint64_t v21;
    uint64_t v20;
    uint8_t v23;
    uint64_t v22 = ((uint64_t (*)())v19)(v4, v5, v4, v15, v13, v17, v19, &rbx=v21, &rcx=v20, &rdi=v23) /* arguments inferred */;
    if (v23 == 0) {
        uint64_t v24 = fmt_Errorf(&g_95cd70, 0x15, 0, 0, 0) /* arguments inferred */;
        return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v14))(*(uint64_t*)v12, *(uint64_t*)v11, v24) /* arguments inferred */;
    }
    *(uint64_t*)v8 = v22;
    uint64_t v25 = v1 - 0x98;
    *(uint64_t*)v25 = v21;
    uint64_t v26 = v1 - 0x90;
    *(uint64_t*)v26 = v20;
    uint64_t v27 = runtime_newobject(&g_906140) /* arguments inferred */;
    uint64_t v28 = v1 - 0x60;
    *(uint64_t*)v28 = v27;
    *(uint64_t*)v27 = 0;
    uint64_t v30;
    uint64_t v29;
    encoding_json_Unmarshal(*(uint64_t*)v8, *(uint64_t*)v25, *(uint64_t*)v26, &g_8e5bc0, v27, &rdi=v30, &rsi=v29) /* arguments inferred */;
    struct s_8b9660_1 *v31 = (struct s_8b9660_1 *)*(uint64_t*)v28;
    uint64_t v33;
    uint64_t v32;
    uint64_t v36;
    uint64_t v35;
    uint64_t v37;
    uint32_t v34 = main___gmServer__findByName(*(uint64_t*)v18, v31->field_0, v31->field_8, /*?*/ v30, /*?*/ v29, &rbx=v33, &rcx=v32, &rdi=v36, &rsi=v35, &r8=v37) /* arguments inferred */;
    uint64_t v38 = v1 - 0x30;
    *(uint32_t*)v38 = v34;
    uint64_t v39 = v1 - 0x28;
    *(uint64_t*)v39 = v33;
    *(uint64_t*)(v1 - 0x20) = v32;
    uint64_t v40 = v1 - 0x18;
    *(uint64_t*)v40 = v36;
    *(uint64_t*)(v1 - 0x10) = v35;
    uint64_t v41 = v1 - 0x58;
    *(uint64_t*)v41 = *(uint64_t*)v38;
    uint64_t v42 = v1 - 0x50;
    *(uint128_t*)v42 = *(uint128_t*)v39;
    uint64_t v43 = v1 - 0x40;
    *(uint128_t*)v43 = *(uint128_t*)v40;
    if (v37 == 0) {
        uint64_t v44 = *(uint64_t*)(*(uint64_t*)v16);
        *(uint64_t*)v9 = *(uint64_t*)v8;
        *(uint64_t*)(v1 - 0xe8) = *(uint64_t*)v25;
        *(uint64_t*)(v1 - 0xe0) = *(uint64_t*)v26;
        return ((uint64_t (*)())v44)(*(uint64_t*)v12, *(uint64_t*)v11, *(uint64_t*)v10, *(uint32_t*)v41, *(uint64_t*)v42, *(uint64_t*)(v1 - 0x48), *(uint64_t*)v43, *(uint64_t*)(v1 - 0x38), v44) /* arguments inferred */;
    }
    return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v14))(*(uint64_t*)v12, *(uint64_t*)v11) /* arguments inferred */;
}
