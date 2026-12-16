// assumes: go_internal_amd64 at 10 calls with inferred arguments
uint64_t main_main_func2(uint64_t rax) {
    uint64_t v6;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdx;
    uint64_t v5 = rax;
    while (true) {
        v6 = v1 - 0xb0;
        if (v6 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v5;
        runtime_morestack(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_4ffbcf + 8);
        v1 = unknown_rsp_4ffbcf;
        v2 = unknown_r14_4ffbcf;
        v3 = unknown_rbp_4ffbcf;
        v4 = unknown_rdx_4ffbcf;
    }
    uint64_t v7 = v1 - 8;
    *(uint64_t*)v7 = v3;
    uint64_t v8 = *(uint64_t*)(v4 + 0x20);
    uint64_t v9 = *(uint64_t*)(v4 + 0x10);
    uint64_t v10 = *(uint64_t*)(v4 + 0x18);
    uint64_t v11 = *(uint64_t*)(v4 + 8);
    uint8_t v12 = *(uint8_t*)v5;
    if (v12 != 0x20) {
        if (v12 != 0x30) return;
        uint64_t v13 = v1 - 0xc0;
        *(uint64_t*)v13 = v8;
        uint64_t v14 = tx2_internal_cluster___Envelop__AsShutdown(v5, v9, v8) /* arguments inferred */;
        uint64_t v15 = runtime_concatstring2(0, &g_537a36, 0x15, v14) /* arguments inferred */;
        ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v13))(v15) /* arguments inferred */;
        return;
    }
    uint64_t v16 = v1 - 0xb8;
    *(uint64_t*)v16 = v11;
    *(uint64_t*)v6 = v9;
    uint64_t v17 = v1 - 0xc8;
    *(uint64_t*)v17 = v10;
    uint64_t v18 = v1 - 0x140;
    *(uint64_t*)v18 = v7;
    uint64_t v19 = sub_461b50(v5, v9, v8, v1 - 0x88, v10, v12) /* arguments inferred */;
    uint64_t v20 = *(uint64_t*)v18;
    uint64_t v21 = tx2_internal_cluster___Envelop__AsChatFwd(v19) /* arguments inferred */;
    *(uint64_t*)v18 = v20;
    uint64_t v22 = sub_461eba(v21) /* arguments inferred */;
    *(uint64_t*)v18 = *(uint64_t*)v18;
    uint64_t v23 = sub_461eba(v22) /* arguments inferred */;
    if ((uint8_t)v23 == 0) return v23;
    *(uint64_t*)v18 = *(uint64_t*)v18;
    sub_461eba(v23) /* arguments inferred */;
    main_handleFwd(*(uint64_t*)v16, *(uint64_t*)v6, *(uint64_t*)v17) /* arguments inferred */;
    return;
}
