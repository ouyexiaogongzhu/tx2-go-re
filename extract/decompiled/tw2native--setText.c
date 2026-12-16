struct s_77eda0_1 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 4 calls with inferred arguments; the return value is not shown: every call in the image (8 sites) overwrites the result registers before reading them
void main_setText(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint64_t g_18e3ee0;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    uint64_t v6 = rcx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_77ee2d + 8);
        v4 = *(uint64_t*)(unknown_rsp_77ee2d + 0x10);
        v6 = *(uint64_t*)(unknown_rsp_77ee2d + 0x18);
        v1 = unknown_rsp_77ee2d;
        v2 = unknown_r14_77ee2d;
        v3 = unknown_rbp_77ee2d;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 0x10) = v4;
    if (v5 == 0) return;
    uint64_t v7 = v1 + 8;
    *(uint64_t*)v7 = v5;
    uint64_t v8 = main_mustUTF16(v4, v6, v6) /* arguments inferred */;
    uint64_t v9 = v1 - 0x10;
    *(uint64_t*)v9 = v8;
    struct s_77eda0_1 *v10 = (struct s_77eda0_1 *)runtime_newobject(&g_7c5260) /* arguments inferred */;
    v10->field_0 = *(uint64_t*)v7;
    v10->field_8 = *(uint64_t*)v9;
    syscall___LazyProc__Call(g_18e3ee0, v10, 2, 2) /* arguments inferred */;
}
