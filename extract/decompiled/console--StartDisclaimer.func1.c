struct s_4e3ec0_1 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 7 calls with inferred arguments
uint64_t tx2_internal_console_StartDisclaimer_func1() {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_4e3f40;
        v2 = unknown_r14_4e3f40;
        v3 = unknown_rbp_4e3f40;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v4 = tx2_internal_console_disclaimerEnabled(/* unknown arguments */);
    if ((uint8_t)v4 == 0) return v4;
    uint64_t v5 = tx2_internal_console_stdoutIsTerminal(v4) /* arguments inferred */;
    if ((uint8_t)v5 == 0) return v5;
    uint64_t v6 = tx2_internal_console_PrintDisclaimer(v5) /* arguments inferred */;
    uint64_t v7 = tx2_internal_console_disclaimerInterval(v6) /* arguments inferred */;
    uint64_t v8 = v1 - 0x10;
    *(uint64_t*)v8 = v7;
    struct s_4e3ec0_1 *v9 = (struct s_4e3ec0_1 *)runtime_newobject(&g_c6f1c0) /* arguments inferred */;
    v9->field_0 = (uint64_t)tx2_internal_console_StartDisclaimer_func1_1 /* 0x4e3f60 */;
    v9->field_8 = *(uint64_t*)v8;
    return runtime_newproc(v9) /* arguments inferred */;
}
