// assumes: go_internal_amd64 at 2 calls with inferred arguments
void main_main_func1(uint64_t rax, uint64_t rbx) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rdx;
    uint128_t v6 = xmm15;
    uint64_t v7 = rbx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v7;
        runtime_morestack(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_517760 + 8);
        v7 = *(uint64_t*)(unknown_rsp_517760 + 0x10);
        v1 = unknown_rsp_517760;
        v2 = unknown_r14_517760;
        v3 = unknown_rbp_517760;
        v5 = unknown_rdx_517760;
        v6 = unknown_xmm15_517760;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 8) = v4;
    uint64_t v8 = *(uint64_t*)(v5 + 0x18);
    uint32_t *v9 = *(uint32_t **)(v5 + 8);
    uint64_t v10 = v1 - 0x30;
    uint64_t v11 = *(uint64_t*)(v5 + 0x10);
    *(uint128_t*)v10 = v6;
    uint64_t v12 = v1 - 0x28;
    *(uint128_t*)v12 = v6;
    uint64_t v13 = v1 - 0x18;
    *(uint128_t*)v13 = v6;
    *(uint64_t*)v10 = (uint64_t)main_main_func1_1 /* 0x517780 */;
    *(uint64_t*)v12 = v11;
    *(uint64_t*)(v1 - 0x20) = v4;
    *(uint64_t*)v13 = v7;
    *(uint64_t*)(v1 - 0x10) = v8;
    uint32_t v14 = *v9;
    if (v14 == 0) sync___Once__doSlow(v9, v10, v14, (uint64_t)main_main_func1_1 /* 0x517780 */, v8) /* arguments inferred */;
}
