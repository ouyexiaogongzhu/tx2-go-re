// assumes: go_internal_amd64 at 8 calls with inferred arguments; 1 store overwritten before any read not shown; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main_cmdListJSON(uint64_t rax) {
    extern uint64_t g_664f30, g_664f20;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    while (v1 - 0x100 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_5217d3 + 8);
        v1 = unknown_rsp_5217d3;
        v2 = unknown_r14_5217d3;
        v3 = unknown_rbp_5217d3;
    }
    uint64_t v5 = v1 - 8;
    *(uint64_t*)v5 = v3;
    uint64_t v6 = v1 - 0xe0;
    uint64_t v7 = v1 - 0x190;
    uint64_t v8 = g_664f30;
    *(uint64_t*)v7 = v5;
    uint64_t v9 = sub_462030(v4) /* arguments inferred */;
    *(uint64_t*)v6 = (uint64_t)&g_597538;
    *(uint64_t*)(v1 - 0xd8) = v8;
    uint64_t v10 = v1 - 0xc0;
    *(uint8_t*)v10 = 0;
    uint64_t v11 = *(uint64_t*)v7;
    uint64_t v12 = main_buildListJSON(v9) /* arguments inferred */;
    uint64_t v13 = *(uint64_t*)(v1 - 0x180);
    uint64_t v14 = v1 - 0x90;
    *(uint64_t*)v14 = v13;
    *(uint64_t*)v7 = v11;
    sub_462370(v12) /* arguments inferred */;
    uint64_t v15 = runtime_convT(&g_553740, v14, v13) /* arguments inferred */;
    uint64_t v17;
    uint64_t v16 = encoding_json___Encoder__Encode(v6, &g_553740, v15, &rbx=v17) /* arguments inferred */;
    bool v18 = v16 == 0;
    if (v18) return;
    uint64_t v19 = v1 - 0xf0;
    *(uint128_t*)v19 = unknown_xmm15_521759;
    if (!v18) v16 = *(uint64_t*)(v16 + 8);
    *(uint64_t*)v19 = v16;
    *(uint64_t*)(v1 - 0xe8) = v17;
    fmt_Fprintf(&g_597538, g_664f20, &g_5673e6, 0x1b, v19, 1, 1) /* arguments inferred */;
    tx2_internal_console_Exit(1) /* arguments inferred */;
}
