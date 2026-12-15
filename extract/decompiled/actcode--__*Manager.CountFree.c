struct s_7d61e0_1 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
};
// assumes: go_internal_amd64 at 3 calls with inferred arguments
uint64_t tx2_internal_actcode___Manager__CountFree(uint64_t rax) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_7d624e + 8);
        v1 = unknown_rsp_7d624e;
        v2 = unknown_r14_7d624e;
        v3 = unknown_rbp_7d624e;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = v1 + 8;
    *(uint64_t*)v5 = v4;
    uint64_t v6 = *(uint64_t*)v4;
    uint64_t v8;
    uint64_t v7 = tx2_internal_store___Db__CountActCodes(v6, 1, v6, &rbx=v8) /* arguments inferred */;
    if (v8 == 0) return v7;
    struct s_7d61e0_1 *v9 = (struct s_7d61e0_1 *)*(uint64_t*)v5;
    ((uint64_t (*)())*(uint64_t*)(v9->field_8 + 0x18))(v9->field_10, &g_d010f7, 0x24) /* arguments inferred */;
    return 0;
}
