struct s_99d6a0_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_99d6a0_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_99d6a0_3 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 2 calls with inferred arguments; saves of rbp not shown
uint64_t tx2_internal_server_botSkillsFor_func1(uint64_t rax, uint64_t rbx) {
    struct s_99d6a0_1 *v1 = (struct s_99d6a0_1 *)*(uint64_t*)(rdx + 8);
    uint64_t v2 = v1->field_8;
    if (rax >= v2) {
        runtime_panicIndex(rax, rbx, v2) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    struct s_99d6a0_2 *v3 = (struct s_99d6a0_2 *)(v1->field_0 + (rax << 4));
    if (rbx >= v2) {
        runtime_panicIndex(rbx, rbx, v2) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    struct s_99d6a0_3 *v4 = (struct s_99d6a0_3 *)(v1->field_0 + (rbx << 4));
    if (v4->field_8 == v3->field_8) return ((rax << 4) & 0xffffffffffffff00) | ((int64_t)v4->field_0 > (int64_t)v3->field_0);
    return ((rax << 4) & 0xffffffffffffff00) | ((int64_t)v4->field_8 < (int64_t)v3->field_8);
}
