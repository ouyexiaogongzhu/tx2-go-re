// assumes: go_internal_amd64 at 7 calls with inferred arguments
uint64_t main_parseSpaces(uint64_t rax, uint64_t rbx) {
    uint64_t v6, v27;
    int64_t v23;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    while (true) {
        v6 = v1 - 0x20;
        if (v6 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_aeeab4 + 8);
        v5 = *(uint64_t*)(unknown_rsp_aeeab4 + 0x10);
        v1 = unknown_rsp_aeeab4;
        v2 = unknown_r14_aeeab4;
        v3 = unknown_rbp_aeeab4;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 8) = v4;
    uint64_t v8;
    uint64_t v7 = strings_genSplit(v4, v5, &g_bb595c, 1, 0, 0xffffffffffffffff, &rbx=v8) /* arguments inferred */;
    if (v8 == 0) return 0;
    uint64_t v9 = v1 - 0x60;
    *(uint64_t*)v9 = v8;
    uint64_t v10 = 0;
    uint64_t v11 = 0;
    uint64_t v12 = 0;
    uint64_t v13 = 0;
    while (true) {
        uint64_t v14 = v1 - 0x38;
        *(uint64_t*)v14 = v10;
        *(uint64_t*)v6 = v7;
        uint64_t v15 = v1 - 0x48;
        *(uint64_t*)v15 = v13;
        uint64_t v16 = v1 - 0x28;
        *(uint64_t*)v16 = v11;
        uint64_t v17 = v1 - 0x50;
        *(uint64_t*)v17 = v12;
        uint64_t v18 = *(uint64_t*)v7;
        uint64_t v20;
        uint64_t v19 = strings_TrimSpace(v18, *(uint64_t*)(v7 + 8), v10, v11, v12, v18, &rbx=v20) /* arguments inferred */;
        if (v20 != 0) {
            uint64_t v21 = v1 - 0x58;
            *(uint64_t*)v21 = v20;
            uint64_t v22 = v1 - 0x30;
            *(uint64_t*)v22 = v19;
            uint64_t v24;
            v23 = strconv_Atoi(v19, /*?*/ v20, &rbx=v24) /* arguments inferred */;
            if (v24 != 0 || v23 < 0) {
                uint64_t v25 = v1 - 0x18;
                *(uint128_t*)v25 = unknown_xmm15_aee9c0;
                uint64_t v26 = runtime_convTstring(*(uint64_t*)v22, *(uint64_t*)v21) /* arguments inferred */;
                *(uint64_t*)v25 = (uint64_t)&g_b2b340;
                *(uint64_t*)(v1 - 0x10) = v26;
                fmt_Errorf(&g_bccf84, 0x16, v25, 1, 1) /* arguments inferred */;
                return 0;
            }
            v27 = *(uint64_t*)v17;
            v12 = v27 + 1;
            v13 = *(uint64_t*)v15;
            if (v13 < v12) {
                uint64_t v28 = v1 - 0x40;
                *(uint64_t*)v28 = v23;
                uint64_t v29;
                v11 = runtime_growslice(&g_b2b500, *(uint64_t*)v16, v27, v13, v12, &rbx=v29, &rcx=v13) /* arguments inferred */;
                v12 = v29 + 1;
                v23 = *(uint64_t*)v28;
                v27 = *(uint64_t*)v17;
            } else {
                v11 = *(uint64_t*)v16;
            }
            *(uint32_t*)(v11 + v27 * 4) = v23;
        } else {
            v13 = *(uint64_t*)v15;
            v12 = *(uint64_t*)v17;
            v11 = *(uint64_t*)v16;
        }
        v10 = *(uint64_t*)v14 + 1;
        if ((int64_t)*(uint64_t*)v9 <= (int64_t)v10) return v11;
        v7 = *(uint64_t*)v6 + 0x10;
    }
}
