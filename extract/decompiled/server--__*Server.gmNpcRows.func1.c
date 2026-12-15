// assumes: go_internal_amd64 at 2 calls with inferred arguments; saves of rbp not shown
uint64_t tx2_internal_server___Server__gmNpcRows_func1(uint64_t rax, uint64_t rbx) {
    uint64_t v1 = *(uint64_t*)(rdx + 0x10);
    uint32_t *v2 = *(uint32_t **)(rdx + 8);
    if (rax >= v1) {
        runtime_panicIndex(rax, rbx, v1) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint32_t v3 = v2[rax];
    if (rbx >= v1) {
        runtime_panicIndex(rbx, rbx, v1) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    return (rax & 0xffffffffffffff00) | (v2[rbx] > v3);
}
