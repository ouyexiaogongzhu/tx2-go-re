struct s_781e00_1 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 4 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main___canvas__resize(struct s_781e00_1 *rax, uint64_t rbx, uint64_t rcx) {
    extern uint32_t g_193bc50;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    struct s_781e00_1 *v4 = rax;
    uint64_t v5 = rbx;
    uint64_t v6 = rcx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = (uint64_t)v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = (struct s_781e00_1 *)*(uint64_t*)(unknown_rsp_781ea6 + 8);
        v5 = *(uint64_t*)(unknown_rsp_781ea6 + 0x10);
        v6 = *(uint64_t*)(unknown_rsp_781ea6 + 0x18);
        v1 = unknown_rsp_781ea6;
        v2 = unknown_r14_781ea6;
        v3 = unknown_rbp_781ea6;
    }
    *(uint64_t*)(v1 - 8) = v3;
    if (v4->field_0 == v5 && v4->field_8 == v6) return;
    uint64_t v7 = v1 + 8;
    *(uint64_t*)v7 = (uint64_t)v4;
    v4->field_0 = v5;
    v4->field_8 = v6;
    uint64_t v8 = (v6 * v5) << 2;
    uint64_t v9 = v1 - 0x10;
    *(uint64_t*)v9 = v8;
    uint64_t v10 = runtime_makeslice(&g_7c35c0, v8, v8) /* arguments inferred */;
    uint64_t v11 = *(uint64_t*)v9;
    uint64_t *v12 = *(uint64_t **)v7;
    v12[3] = v12[4] = v11;
    if (g_193bc50 != 0) {
        runtime_gcWriteBarrier(v10) /* arguments inferred */;
    } else {
        v12[2] = v10;
    }
    main___canvas__buildPaper(v12) /* arguments inferred */;
}
