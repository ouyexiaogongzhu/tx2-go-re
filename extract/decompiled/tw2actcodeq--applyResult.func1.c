struct s_628300_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint8_t field_10;
    uint8_t pad_11[0x27];
    uint64_t field_38;
};
struct s_628300_2 {
    uint64_t field_0;
    uint64_t field_8;
    uint8_t field_10;
    uint8_t pad_11[0x27];
    uint64_t field_38;
};
// assumes: go_internal_amd64 at 4 calls with inferred arguments
uint64_t main_applyResult_func1(uint64_t rax, uint64_t rbx) {
    extern uint64_t g_ba0a60, g_ba0a68;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_6283c0 + 8);
        v5 = *(uint64_t*)(unknown_rsp_6283c0 + 0x10);
        v1 = unknown_rsp_6283c0;
        v2 = unknown_r14_6283c0;
        v3 = unknown_rbp_6283c0;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v6 = g_ba0a68;
    if (v4 >= v6) {
        runtime_panicIndex(v4, v5, v6) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v7 = v4 + v4 * 8;
    struct s_628300_1 *v8 = (struct s_628300_1 *)(g_ba0a60 + v7 * 8);
    uint8_t v9 = v8->field_10;
    if (v5 >= v6) {
        runtime_panicIndex(v5, v5, v6) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v10 = v5 + v5 * 8;
    struct s_628300_2 *v11 = (struct s_628300_2 *)(g_ba0a60 + v10 * 8);
    if (v11->field_10 != v9) return (uint32_t)v9 ^ 1;
    if (v11->field_38 != v8->field_38) return ((uint64_t)v9 & 0xffffffffffffff00) | ((int64_t)v11->field_38 > (int64_t)v8->field_38);
    uint64_t v12 = runtime_cmpstring(v8->field_0, v8->field_8, v11->field_0, v11->field_8, v7, v10, v8->field_38, v11->field_38) /* arguments inferred */;
    return (v12 & 0xffffffffffffff00) | ((int64_t)v12 < 0);
}
