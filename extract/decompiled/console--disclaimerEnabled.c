// assumes: go_internal_amd64 at 3 calls with inferred arguments
uint64_t tx2_internal_console_disclaimerEnabled() {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_4e3e35;
        v2 = unknown_r14_4e3e35;
        v3 = unknown_rbp_4e3e35;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5;
    uint64_t v4 = os_Getenv(&g_cdb4e0, 0xe, &rbx=v5) /* arguments inferred */;
    int64_t v7;
    uint8_t *v6 = (uint8_t *)strings_TrimSpace(v4, /*?*/ v5, &rbx=v7) /* arguments inferred */;
    if (v7 <= 2) {
        if (v7 == 1) {
            if (*v6 == 0x30) return 0;
            return 1;
        }
        if (v7 != 2) return 1;
        if (*(uint16_t*)v6 == 0x6f6e) return 0;
        return 1;
    }
    if (v7 != 3) {
        if (v7 != 5 || *(uint32_t*)v6 != 0x736c6166 || v6[4] != 0x65) return 1;
        return 0;
    }
    if (*(uint16_t*)v6 != 0x666f) return 1;
    if (v6[2] == 0x66) return 0;
    return 1;
}
