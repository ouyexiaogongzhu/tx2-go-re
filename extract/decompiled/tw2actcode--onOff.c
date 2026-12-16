// assumes: go_internal_amd64 at 3 calls with inferred arguments
uint64_t main_onOff(uint64_t rax, uint64_t rbx) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_8c408b + 8);
        v5 = *(uint64_t*)(unknown_rsp_8c408b + 0x10);
        v1 = unknown_rsp_8c408b;
        v2 = unknown_r14_8c408b;
        v3 = unknown_rbp_8c408b;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 8) = v4;
    uint64_t v7;
    uint64_t v6 = strings_TrimSpace(v4, v5, &rbx=v7) /* arguments inferred */;
    int64_t v9;
    uint8_t *v8 = (uint8_t *)strings_ToLower(v6, /*?*/ v7, &rbx=v9) /* arguments inferred */;
    if (v9 <= 2) {
        if (v9 != 1) {
            if (v9 != 2) return 0;
            if (*(uint16_t*)v8 == 0x6e6f) return 1;
            return 0;
        }
        if (*v8 == 0x31 || *v8 == 0x79) return 1;
        return 0;
    }
    if (v9 != 3) {
        if (v9 != 4 || *(uint32_t*)v8 != 0x65757274) return 0;
        return 1;
    }
    if (*(uint16_t*)v8 == 0x6579 && v8[2] == 0x73) return 1;
    if (*(uint16_t*)v8 != 0xbce5) return 0;
    if (v8[2] == 0x80) return 1;
    return 0;
}
