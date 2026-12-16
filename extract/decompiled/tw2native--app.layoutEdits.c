struct s_779600_1 {
    uint32_t field_0;
    uint8_t field_4;
};
struct s_779600_2 {
    uint32_t field_0;
    uint16_t field_4;
};
// assumes: go_internal_amd64 at 5 calls with inferred arguments
uint64_t main___app__layoutEdits(uint64_t rax) {
    uint32_t v7, v16;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_7796c6 + 8);
        v1 = unknown_rsp_7796c6;
        v2 = unknown_r14_7796c6;
        v3 = unknown_rbp_7796c6;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t *v5 = *(uint64_t **)v4;
    struct s_779600_1 *v6 = (struct s_779600_1 *)v5[4];
    v7 = (v5[5] != 5 || v6->field_0 != 0x69676f6c) ? 0 : ((uint64_t)v5 & 0xffffffffffffff00) | (v6->field_4 == 0x6e);
    uint64_t v8 = v1 - 9;
    *(uint8_t*)v8 = v7;
    uint64_t v9 = v1 + 8;
    *(uint64_t*)v9 = v4;
    main___app__showCtl(v4, *(uint64_t*)(v4 + 0x58), v4 + 0x78, v7, v6) /* arguments inferred */;
    uint64_t v10 = *(uint64_t*)v9;
    main___app__showCtl(v10, *(uint64_t*)(v10 + 0x60), v10 + 0x79, *(uint8_t*)v8) /* arguments inferred */;
    uint64_t v11 = *(uint64_t*)v9;
    main___app__showCtl(v11, *(uint64_t*)(v11 + 0x68), v11 + 0x7a, *(uint8_t*)v8) /* arguments inferred */;
    uint64_t *v12 = *(uint64_t **)v9;
    uint64_t *v13 = *(uint64_t **)v12;
    uint64_t v14 = v12[0xe];
    struct s_779600_2 *v15 = (struct s_779600_2 *)v13[4];
    v16 = (v13[5] != 6 || v15->field_0 != 0x61657263) ? 0 : ((uint64_t)v13 & 0xffffffffffffff00) | (v15->field_4 == 0x6574);
    return main___app__showCtl(v12, v14, (uint64_t)v12 + 0x7b, v16, v15) /* arguments inferred */;
}
