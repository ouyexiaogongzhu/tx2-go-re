// assumes: go_internal_amd64 at 3 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main___app__drainEvents(uint64_t rax) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_778080 + 8);
        v1 = unknown_rsp_778080;
        v2 = unknown_r14_778080;
        v3 = unknown_rbp_778080;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = v1 + 8;
    *(uint64_t*)v5 = v4;
    while (true) {
        uint64_t v6 = v1 - 0x10;
        uint64_t v7 = *(uint64_t*)(v4 + 0x220);
        *(uint64_t*)v6 = 0;
        if ((uint8_t)runtime_selectnbrecv(v6, v7) /* arguments inferred */ == 0) break;
        uint64_t *v8 = *(uint64_t **)v5;
        main___game__handle(*v8, *(uint64_t*)v6, v8) /* arguments inferred */;
        v4 = *(uint64_t*)v5;
    }
}
