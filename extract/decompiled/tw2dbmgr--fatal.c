// assumes: go_internal_amd64 at 4 calls with inferred arguments; the return value is not shown: every call in the image (4 sites) overwrites the result registers before reading them
void main_fatal(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi) {
    extern uint64_t g_afb2c8;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rcx;
    uint64_t v6 = rdi;
    uint64_t v7 = rsi;
    uint64_t v8 = rbx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v8;
        *(uint64_t*)(v1 + 0x18) = v5;
        *(uint64_t*)(v1 + 0x20) = v6;
        *(uint64_t*)(v1 + 0x28) = v7;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_77cfc8 + 8);
        v8 = *(uint64_t*)(unknown_rsp_77cfc8 + 0x10);
        v5 = *(uint64_t*)(unknown_rsp_77cfc8 + 0x18);
        v6 = *(uint64_t*)(unknown_rsp_77cfc8 + 0x20);
        v7 = *(uint64_t*)(unknown_rsp_77cfc8 + 0x28);
        v1 = unknown_rsp_77cfc8;
        v2 = unknown_r14_77cfc8;
        v3 = unknown_rbp_77cfc8;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 8) = v4;
    *(uint64_t*)(v1 + 0x18) = v5;
    *(uint64_t*)(v1 + 0x20) = v6;
    *(uint64_t*)(v1 + 0x28) = v7;
    uint64_t v9 = runtime_concatstring3(v1 - 0x28, &g_7cad29, 4, v4, v8, &g_8af920, 1, v8) /* arguments inferred */;
    fmt_Fprintf(&g_8b06c0, g_afb2c8, v9) /* arguments inferred */;
    tx2_internal_console_Exit(2) /* arguments inferred */;
}
