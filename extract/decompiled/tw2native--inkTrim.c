// assumes: go_internal_amd64 at 1 call with inferred arguments; saves of rbp not shown
uint64_t main_inkTrim(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi) {
    uint64_t v7;
    *(uint64_t*)(rsp + 8) = rax;
    uint64_t v1 = rsi;
    uint64_t v2 = rdi;
    uint64_t v3 = 0;
    uint64_t v4 = 0xffffffffffffffff;
    uint64_t v5 = 0xffffffffffffffff;
    while ((int64_t)rsi > (int64_t)v3) {
        uint64_t v6 = v3 * rdi;
        v7 = 0;
        while ((int64_t)rdi > (int64_t)v7) {
            uint64_t v8 = v6 + v7;
            if (rbx <= v8) {
                runtime_panicIndex(v8, rbx, rbx, v2, v1, v6, v4, v5, v3) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            if (*(uint8_t*)(rax + v8) > 0x18) {
                v4 = (int64_t)v4 < (int64_t)v7 ? v7 : v4;
                v1 = (int64_t)v1 > (int64_t)v3 ? v3 : v1;
                v2 = (int64_t)v2 > (int64_t)v7 ? v7 : v2;
                v5 = (int64_t)v5 < (int64_t)v3 ? v3 : v5;
            }
            v7 = v7 + 1;
        }
        v3 = v3 + 1;
    }
    if ((int64_t)v4 >= 0) return v2;
    return 0;
}
