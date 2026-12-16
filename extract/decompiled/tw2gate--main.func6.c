struct s_aee040_1 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 5 calls with inferred arguments
uint64_t main_main_func6(uint64_t rax) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdx;
    uint64_t v5 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v5;
        runtime_morestack(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_aee0ce + 8);
        v1 = unknown_rsp_aee0ce;
        v2 = unknown_r14_aee0ce;
        v3 = unknown_rbp_aee0ce;
        v4 = unknown_rdx_aee0ce;
    }
    *(uint64_t*)(v1 - 8) = v3;
    struct s_aee040_1 *v6 = (struct s_aee040_1 *)*(uint64_t*)(v4 + 0x20);
    uint64_t v7 = *(uint64_t*)(v4 + 0x10);
    uint64_t v8 = *(uint64_t*)(v4 + 0x18);
    uint64_t v9 = *(uint64_t*)(v4 + 0x28);
    uint64_t v10 = *(uint64_t*)(v4 + 8);
    uint8_t v11 = *(uint8_t*)v5;
    if (v11 == 0x30) {
        uint64_t v12 = v1 - 0x10;
        *(uint64_t*)v12 = v10;
        uint64_t v13 = tx2_internal_cluster___Envelop__AsShutdown(v5, v7, v8) /* arguments inferred */;
        uint64_t v14 = runtime_concatstring2(0, &g_bc3224, 0x12, v13) /* arguments inferred */;
        return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v12))(v14) /* arguments inferred */;
    }
    if (v11 == 0x15) main_migrateSession(v5, v7, v8, v6->field_0, v6->field_8, v9, v6, v11) /* arguments inferred */;
    return;
}
