// assumes: go_internal_amd64 at 3 calls with inferred arguments
uint64_t tx2_internal_server___Server__gmNpcRowOf(uint64_t rax, uint64_t rbx) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_a16fcd + 8);
        v5 = *(uint64_t*)(unknown_rsp_a16fcd + 0x10);
        v1 = unknown_rsp_a16fcd;
        v2 = unknown_r14_a16fcd;
        v3 = unknown_rbp_a16fcd;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v6 = v1 - 0x10;
    *(uint64_t*)v6 = v4;
    uint64_t v7 = v1 + 0x10;
    *(uint64_t*)v7 = v5;
    uint64_t v8 = tx2_internal_guidenpc_ByPlaceID(v5, v5) /* arguments inferred */;
    if (v8 == 0) return 0;
    int64_t v10;
    uint64_t v9 = tx2_internal_server___Server__gmNpcRows(*(uint64_t*)v6, *(uint64_t*)(v8 + 0x38), &rbx=v10) /* arguments inferred */;
    uint64_t v11 = *(uint64_t*)v7;
    uint64_t v12 = 0;
    while (v10 > (int64_t)v12) {
        uint64_t v13 = v9 + v12 * 0xf8;
        if (*(uint64_t*)v13 == v11) return v13;
        v12 = v12 + 1;
    }
    return 0;
}
