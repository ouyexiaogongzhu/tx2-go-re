// assumes: go_internal_amd64 at 3 calls with inferred arguments
void tx2_internal_console_Exit(uint64_t rax) {
    extern uint64_t g_1964438;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_4e3ba0 + 8);
        v1 = unknown_rsp_4e3ba0;
        v2 = unknown_r14_4e3ba0;
        v3 = unknown_rbp_4e3ba0;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = v1 - 0x10;
    *(uint64_t*)v5 = v4;
    ((uint64_t (*)())*(uint64_t*)(g_1964438))(v4) /* arguments inferred */;
    os_Exit(*(uint64_t*)v5) /* arguments inferred */;
    __no_fallthrough(); /* inferred after call */
}
