// assumes: go_internal_amd64 at 2 calls with inferred arguments
uint64_t tx2_internal_server_GMUIHTML() {
    extern uint64_t g_1964460;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_9facf6;
        v2 = unknown_r14_9facf6;
        v3 = unknown_rbp_9facf6;
    }
    *(uint64_t*)(v1 - 8) = v3;
    return embed_FS_ReadFile(g_1964460, &g_cd6b12, 0xa) /* arguments inferred */;
}
