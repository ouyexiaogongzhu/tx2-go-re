struct s_a03e40_1 {
    uint8_t pad_0[0xd0];
    uint64_t field_d0;
    uint8_t field_d8;
};
// assumes: go_internal_amd64 at 6 calls with inferred arguments
uint64_t tx2_internal_server___Server__gmMux_func31() {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdx;
    while (v1 - 0x20 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack(/* unknown arguments */);
        v1 = unknown_rsp_a03f2e;
        v2 = unknown_r14_a03f2e;
        v3 = unknown_rbp_a03f2e;
        v4 = unknown_rdx_a03f2e;
    }
    uint64_t v5 = v1 - 8;
    *(uint64_t*)v5 = v3;
    uint64_t v6 = *(uint64_t*)(v4 + 8);
    uint64_t v7 = v1 - 0x78;
    *(uint64_t*)v7 = v6;
    uint64_t v8 = v1 - 0x70;
    *(uint64_t*)v8 = v6 + 0x28;
    uint64_t v9 = tx2_internal_server___tracedMutex__Lock(v6 + 0x28) /* arguments inferred */;
    uint64_t *v10 = *(uint64_t **)v7;
    uint64_t v11 = v1 - 0x68;
    uint64_t v12 = v1 - 0x88;
    uint64_t v13 = v10[0x15];
    *(uint64_t*)(v1 - 0xb0) = v5;
    sub_46562b(v9, v13, v10, v12) /* arguments inferred */;
    runtime_mapiterinit(&g_c59f60) /* arguments inferred */;
    uint64_t v14 = 0;
    while (*(uint64_t*)v11 != 0) {
        struct s_a03e40_1 *v15 = (struct s_a03e40_1 *)*(uint64_t*)(*(uint64_t*)(v1 - 0x60));
        if (v15 != 0 && v15->field_d8 == 0 && (int64_t)v15->field_d0 > 0) v14 = v14 + 1;
        uint64_t v16 = v1 - 0x80;
        *(uint64_t*)v16 = v14;
        runtime_mapiternext(v11) /* arguments inferred */;
        v14 = *(uint64_t*)v16;
    }
    *(uint64_t*)v12 = v14;
    tx2_internal_server___tracedMutex__Unlock(*(uint64_t*)v8) /* arguments inferred */;
    return *(uint64_t*)v12;
}
