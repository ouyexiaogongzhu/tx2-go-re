// assumes: go_internal_amd64 at 6 calls with inferred arguments
uint64_t main___app__fontInk(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint8_t v5 = rcx;
    uint64_t v6 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v6;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint8_t*)(v1 + 0x18) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v6 = *(uint64_t*)(unknown_rsp_778c80 + 8);
        v4 = *(uint64_t*)(unknown_rsp_778c80 + 0x10);
        v5 = *(uint8_t*)(unknown_rsp_778c80 + 0x18);
        v1 = unknown_rsp_778c80;
        v2 = unknown_r14_778c80;
        v3 = unknown_rbp_778c80;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v7 = v1 + 0x10;
    *(uint64_t*)v7 = v4;
    uint8_t v8 = v5;
    uint64_t v9 = v1 + 0x18;
    *(uint8_t*)v9 = v8;
    uint64_t v10 = v1 + 8;
    *(uint64_t*)v10 = v6;
    uint64_t v11 = v4 + 0x1388;
    uint64_t v12 = 0 - v11;
    uint64_t v13 = v8 != 0 ? v12 : v11;
    uint64_t v14 = v1 - 0x18;
    *(uint64_t*)v14 = v13;
    uint8_t v15;
    uint64_t v16 = runtime_mapaccess2_fast64(&g_7ccf40, *(uint64_t*)(v6 + 0x48), v13, v13, v12, &rbx=v15) /* arguments inferred */;
    if (v15 != 0) return *(uint64_t*)v16;
    uint64_t v17 = main_inkFonts(*(uint64_t*)v16) /* arguments inferred */;
    uint64_t v18;
    uint64_t v20;
    uint64_t v19 = main_createFontEx(*(uint64_t*)v7, *(uint8_t*)v9, 0, v17, &rcx=v18, &rdi=v20) /* arguments inferred */;
    if (v19 == 0) v19 = main___app__fontBold(*(uint64_t*)v10, *(uint64_t*)v7, /*?*/ v18, /*?*/ v20) /* arguments inferred */;
    uint64_t v21 = v1 - 0x10;
    *(uint64_t*)v21 = v19;
    uint64_t v22 = runtime_mapassign_fast64(&g_7ccf40, *(uint64_t*)(*(uint64_t*)v10 + 0x48), *(uint64_t*)v14) /* arguments inferred */;
    uint64_t v23 = *(uint64_t*)v21;
    *(uint64_t*)v22 = v23;
    return v23;
}
