// assumes: go_internal_amd64 at 2 calls with inferred arguments
uint64_t main___app__birthScene(uint64_t rax, uint64_t rbx) {
    extern uint64_t g_18dad30, g_18dad38, g_18dad40, g_18dacf0, g_18dacf8, g_18dad00, g_18dad10, g_18dad18, g_18dad20;
    uint64_t v7, v8, v9;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_77f29a + 8);
        v4 = *(uint64_t*)(unknown_rsp_77f29a + 0x10);
        v1 = unknown_rsp_77f29a;
        v2 = unknown_r14_77f29a;
        v3 = unknown_rbp_77f29a;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v6 = v4 - 1 > 2 ? 1 : v4;
    if (v6 == 2) {
        v7 = g_18dad30;
        v8 = g_18dad38;
        v9 = g_18dad40;
    } else if (v6 != 3) {
        v7 = g_18dad10;
        v8 = g_18dad18;
        v9 = g_18dad20;
    } else {
        v7 = g_18dacf0;
        v8 = g_18dacf8;
        v9 = g_18dad00;
    }
    return main___app__sceneCover(v5, v6, v7, v8, v9, v8, v9) /* arguments inferred */;
}
