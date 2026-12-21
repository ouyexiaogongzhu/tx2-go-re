// assumes: go_internal_amd64 at 4 calls with inferred arguments; the return value is not shown: every call in the image (2 sites) overwrites the result registers before reading them
void tx2_internal_server_clearPlayerStateFx(uint64_t rax) {
    extern uint32_t g_19d7788;
    extern uint64_t g_197e518;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint32_t v4 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint32_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint32_t*)(unknown_rsp_b3cc93 + 8);
        v1 = unknown_rsp_b3cc93;
        v2 = unknown_r14_b3cc93;
        v3 = unknown_rbp_b3cc93;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint32_t v5 = v4;
    uint64_t v6 = v5;
    uint32_t v7 = g_19d7788;
    bool v8 = v7 == 0;
    g_19d7788 = v8 ? 1 : v7;
    if (!v8) {
        uint64_t v9 = v1 - 0xc;
        *(uint32_t*)v9 = v5;
        sync___Mutex__lockSlow(&g_19d7788) /* arguments inferred */;
        v6 = *(uint32_t*)v9;
    }
    runtime_mapdelete_fast32(&g_c57e60, g_197e518, v6) /* arguments inferred */;
    uint32_t v10 = g_19d7788;
    g_19d7788 = v10 - 1;
    uint32_t v11 = v10 - 1;
    if (v11 != 0) sync___Mutex__unlockSlow(&g_19d7788, v11) /* arguments inferred */;
}
