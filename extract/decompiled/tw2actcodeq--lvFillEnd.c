struct s_630260_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
struct s_630260_2 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
// assumes: go_internal_amd64 at 5 calls with inferred arguments; the return value is not shown: every call in the image (2 sites) overwrites the result registers before reading them
void main_lvFillEnd(uint64_t rax) {
    extern uint64_t g_b9f1b0, g_b9f168;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_630314 + 8);
        v1 = unknown_rsp_630314;
        v2 = unknown_r14_630314;
        v3 = unknown_rbp_630314;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = v1 + 8;
    *(uint64_t*)v5 = v4;
    struct s_630260_1 *v6 = (struct s_630260_1 *)runtime_newobject(&g_64faa0) /* arguments inferred */;
    v6->field_0 = *(uint64_t*)v5;
    v6->field_8 = 0xb;
    v6->field_10 = 1;
    v6->field_18 = 0;
    syscall___LazyProc__Call(g_b9f1b0, v6, 4, 4) /* arguments inferred */;
    struct s_630260_2 *v7 = (struct s_630260_2 *)runtime_newobject(&g_64f8c0) /* arguments inferred */;
    v7->field_0 = *(uint64_t*)v5;
    v7->field_8 = 0;
    v7->field_10 = 1;
    syscall___LazyProc__Call(g_b9f168, v7, 3, 3) /* arguments inferred */;
}
