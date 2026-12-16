struct s_780280_1 {
    uint64_t field_0;
    uint8_t pad_8[0x38];
    uint64_t field_40;
    uint8_t pad_48[0xe0];
    uint64_t field_128;
};
// assumes: go_internal_amd64 at 2 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main___app__drawNoviceStage(struct s_780280_1 *rax, uint64_t rbx, uint64_t rcx) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    struct s_780280_1 *v4 = rax;
    uint64_t v5 = rbx;
    uint64_t v6 = rcx;
    uint128_t v7 = xmm2;
    uint128_t v8 = xmm1;
    uint128_t v9 = xmm0;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = (uint64_t)v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v9;
        *(uint64_t*)(v1 + 0x20) = v6;
        *(uint64_t*)(v1 + 0x28) = v8;
        *(uint64_t*)(v1 + 0x30) = v7;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = (struct s_780280_1 *)*(uint64_t*)(unknown_rsp_780307 + 8);
        v5 = *(uint64_t*)(unknown_rsp_780307 + 0x10);
        v9 = (uint128_t)*(uint64_t*)(unknown_rsp_780307 + 0x18);
        v6 = *(uint64_t*)(unknown_rsp_780307 + 0x20);
        v8 = (uint128_t)*(uint64_t*)(unknown_rsp_780307 + 0x28);
        v7 = (uint128_t)*(uint64_t*)(unknown_rsp_780307 + 0x30);
        v1 = unknown_rsp_780307;
        v2 = unknown_r14_780307;
        v3 = unknown_rbp_780307;
    }
    *(uint64_t*)(v1 - 8) = v3;
    main___app__drawNoviceSpriteH(v4, v6, *(uint64_t*)(v4->field_0 + 0x1e8), v4->field_128, v4->field_40) /* arguments inferred */;
}
