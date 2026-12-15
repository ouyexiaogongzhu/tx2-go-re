// assumes: go_internal_amd64 at 4 calls with inferred arguments
uint64_t tx2_internal_console_disclaimerInterval() {
    uint64_t v10;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_4e3ea7;
        v2 = unknown_r14_4e3ea7;
        v3 = unknown_rbp_4e3ea7;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5;
    uint64_t v4 = os_Getenv(&g_ce057b, 0x11, &rbx=v5) /* arguments inferred */;
    uint64_t v7;
    uint64_t v6 = strings_TrimSpace(v4, /*?*/ v5, &rbx=v7) /* arguments inferred */;
    if (v7 != 0) {
        uint64_t v9;
        uint64_t v8 = strconv_Atoi(v6, &rbx=v9) /* arguments inferred */;
        v10 = v9 != 0 ? 0x2710 : v8;
        return ((int64_t)v10 < 0x3e8 ? 0x3e8 : v10) * 0xf4240;
    }
    v10 = 0x2710;
    return ((int64_t)v10 < 0x3e8 ? 0x3e8 : v10) * 0xf4240;
}
