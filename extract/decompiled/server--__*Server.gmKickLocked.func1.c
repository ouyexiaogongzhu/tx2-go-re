struct s_a139c0_1 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 2 calls with inferred arguments; saves of rbp not shown
uint64_t tx2_internal_server___Server__gmKickLocked_func1(uint64_t rax, uint64_t rbx) {
    struct s_a139c0_1 *v1 = (struct s_a139c0_1 *)*(uint64_t*)(rdx + 8);
    uint64_t v2 = v1->field_8;
    if (rax >= v2) {
        runtime_panicIndex(rax, rbx, v2) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v3 = *(uint64_t*)(v1->field_0 + rax * 0x38 + 0x18);
    if (rbx >= v2) {
        runtime_panicIndex(rbx, rbx, v2) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    return (rax & 0xffffffffffffff00) | ((int64_t)*(uint64_t*)(v1->field_0 + rbx * 0x38 + 0x18) > (int64_t)v3);
}
