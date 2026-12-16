// assumes: go_internal_amd64 at 3 calls with inferred arguments
uint64_t main___canvas__seal(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint128_t v4 = xmm0;
    uint64_t v5 = rcx;
    uint64_t v6 = rbx;
    uint64_t v7 = rax;
    uint64_t v8 = rdi;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v7;
        *(uint64_t*)(v1 + 0x10) = v6;
        *(uint64_t*)(v1 + 0x18) = v5;
        *(uint64_t*)(v1 + 0x20) = v8;
        *(uint64_t*)(v1 + 0x28) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v7 = *(uint64_t*)(unknown_rsp_786509 + 8);
        v6 = *(uint64_t*)(unknown_rsp_786509 + 0x10);
        v5 = *(uint64_t*)(unknown_rsp_786509 + 0x18);
        v8 = *(uint64_t*)(unknown_rsp_786509 + 0x20);
        v4 = (uint128_t)*(uint64_t*)(unknown_rsp_786509 + 0x28);
        v1 = unknown_rsp_786509;
        v2 = unknown_r14_786509;
        v3 = unknown_rbp_786509;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 0x28) = v4;
    uint64_t v9 = v1 + 0x18;
    *(uint64_t*)v9 = v5;
    uint64_t v10 = v1 + 0x10;
    *(uint64_t*)v10 = v6;
    uint64_t v11 = v1 - 0x10;
    *(uint64_t*)v11 = v7;
    uint64_t v12 = v1 + 0x20;
    *(uint64_t*)v12 = v8;
    main___canvas__inkWash(v7, v6, v5, v8 + v6, v8 + v5, 0xa63a24) /* arguments inferred */;
    return main___canvas__inkFrame(*(uint64_t*)v11, *(uint64_t*)v10, *(uint64_t*)v9, *(uint64_t*)v12, *(uint64_t*)v12, 0x6a1d10) /* arguments inferred */;
}
