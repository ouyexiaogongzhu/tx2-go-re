struct s_9d53a0_1 {
    uint8_t pad_0[0x240];
    uint64_t field_240;
    uint8_t pad_248[0x120];
    uint64_t field_368;
    uint64_t field_370;
    uint64_t field_378;
};
// assumes: go_internal_amd64 at 3 calls with inferred arguments; the return value is not shown: every call in the image (4 sites) overwrites the result registers before reading them
void tx2_internal_server___Server__diagSeenLens(uint64_t rax) {
    uint64_t v15, v16, v17, v18;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint128_t v5 = xmm15;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 0x28) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_9d54b9 + 0x28);
        v1 = unknown_rsp_9d54b9;
        v2 = unknown_r14_9d54b9;
        v3 = unknown_rbp_9d54b9;
        v5 = unknown_xmm15_9d54b9;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v6 = v1 - 0x10;
    *(uint64_t*)v6 = 0;
    uint64_t v7 = v1 + 0x28;
    *(uint64_t*)v7 = v4;
    uint64_t v8 = v1 - 0x29;
    *(uint8_t*)v8 = 0;
    uint64_t v9 = v1 + 8;
    *(uint128_t*)v9 = v5;
    uint64_t v10 = v1 + 0x18;
    *(uint128_t*)v10 = v5;
    uint64_t v11 = v4 + 0x28;
    uint64_t v12 = v1 - 0x28;
    *(uint64_t*)v12 = v11;
    tx2_internal_server___tracedMutex__Lock(v11) /* arguments inferred */;
    uint64_t v13 = v1 - 0x20;
    *(uint128_t*)v13 = unknown_xmm15_9d53e8;
    *(uint64_t*)v13 = (uint64_t)tx2_internal_server___Server__diagSeenLens_func1 /* 0x9d54e0 */;
    *(uint64_t*)(v1 - 0x18) = *(uint64_t*)v12;
    *(uint64_t*)v6 = v13;
    *(uint8_t*)v8 = 1;
    struct s_9d53a0_1 *v14 = (struct s_9d53a0_1 *)*(uint64_t*)v7;
    v15 = (v14->field_240 == 0) ? 0 : *(uint64_t*)(v14->field_240);
    v16 = (v14->field_368 == 0) ? 0 : *(uint64_t*)(v14->field_368);
    v17 = (v14->field_370 == 0) ? 0 : *(uint64_t*)(v14->field_370);
    v18 = (v14->field_378 == 0) ? 0 : *(uint64_t*)(v14->field_378);
    *(uint128_t*)v9 = unknown_xmm15_9d53e8;
    *(uint128_t*)v10 = unknown_xmm15_9d53e8;
    *(uint64_t*)v9 = v15;
    *(uint64_t*)(v1 + 0x10) = v16;
    *(uint64_t*)v10 = v17;
    *(uint64_t*)(v1 + 0x20) = v18;
    *(uint8_t*)v8 = 0;
    uint64_t v19 = *(uint64_t*)(*(uint64_t*)v6);
    ((uint64_t (*)())v19)(v19, v16, v18) /* arguments inferred */;
}
