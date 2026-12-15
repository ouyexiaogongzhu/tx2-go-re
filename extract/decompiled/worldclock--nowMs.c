// assumes: go_internal_amd64 at 5 calls with inferred arguments
uint64_t tx2_internal_worldclock_nowMs(uint64_t rax) {
    uint64_t v10;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_8218a6 + 8);
        v1 = unknown_rsp_8218a6;
        v2 = unknown_r14_8218a6;
        v3 = unknown_rbp_8218a6;
    }
    *(uint64_t*)(v1 - 8) = v3;
    if ((int64_t)v4 > 0) return;
    uint64_t v6;
    uint64_t v5 = os_Getenv(&g_cded33, 0x10, &rbx=v6) /* arguments inferred */;
    uint64_t v8;
    uint64_t v7 = strings_TrimSpace(v5, /*?*/ v6, &rbx=v8) /* arguments inferred */;
    if (v8 == 0) {
    L_821809:
        uint64_t v11;
        uint64_t v9 = time_Now(v7, &rbx=v10, &rcx=v11) /* arguments inferred */;
        uint64_t v12 = v1 - 0x20;
        *(uint64_t*)v12 = v9;
        *(uint64_t*)(v1 - 0x18) = v10;
        *(uint64_t*)(v1 - 0x10) = v11;
        uint64_t v13 = *(uint64_t*)v12;
        if (!!((v13 >> 63) & 1)) v10 = ((v13 << 1) >> 0x1f) + 0xdd7b17f80;
        uint64_t v14 = (int32_t)((uint32_t)v13 & 0x3fffffff);
        int64_t v15 = (uint64_t)(((__int128)(int64_t)0x431bde82d7b634db * (__int128)(int64_t)(v14)) >> 64);
        return (uint64_t)(v15 >> 18) - (uint64_t)((int64_t)v14 >> 63) + v10 * 0x3e8 - 0x3883122cd800;
    }
    uint64_t v16;
    v7 = strconv_ParseInt(v7, &rbx=v16) /* arguments inferred */;
    if (v16 != 0 || (int64_t)v7 <= 0) goto L_821809;
    return v7;
}
