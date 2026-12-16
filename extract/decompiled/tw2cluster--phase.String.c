// assumes: go_internal_amd64 at 1 call with inferred arguments; a callee given a frame address touches only the object there
uint64_t main___phase__String(uint64_t *rax) {
    uint64_t local_8;
    local_8 = rbp;
    uint64_t *v1 = *(uint64_t **)(r14 + 0x20);
    if (v1 != 0 && *v1 == rsp + 8) *v1 = (uint64_t)&local_8;
    if (rax == 0) {
        runtime_panicwrap(/* unknown arguments */);
        __no_fallthrough(); /* inferred after call */
    }
    int64_t v2 = *rax;
    if (v2 <= 1) {
        if (v2 == 0) return (uint64_t)&g_563339;
        if (v2 != 1) return (uint64_t)&g_562f7a;
        return (uint64_t)&g_563e64;
    }
    if (v2 == 2) return (uint64_t)&g_56303c;
    if (v2 == 3) return (uint64_t)&g_564232;
    if (v2 != 4) return (uint64_t)&g_562f7a;
    return (uint64_t)&g_56346d;
}
