// assumes: saves of rax, rbx not shown
uint64_t main_numOf() {
    if (rax == 0) return 0;
    uint32_t v1 = *(uint32_t*)(rax + 0x10);
    if (v1 > 0xbbad4102) {
        if (v1 > 0xd5b87712) {
            if (v1 == 0xecd580ce) {
                if (rax != (uint64_t)&g_7c2d00) return 0;
                return 1;
            }
            if (v1 == 0xeff20ea0) {
                if (rax != (uint64_t)&g_7c3500) return 0;
                return 1;
            }
            if (v1 != 0xf75371fa || rax != (uint64_t)&g_7c2cc0) return 0;
            return 1;
        }
        if (v1 == 0xcc06c027) {
            if (rax != (uint64_t)&g_7c2dc0) return 0;
            return 1;
        }
        if (v1 == 0xd04ae83d) {
            if (rax != (uint64_t)&g_7c3540) return 0;
            return 1;
        }
        if (v1 != 0xd5b87712 || rax != (uint64_t)&g_7c34c0) return 0;
        return 1;
    }
    if (v1 > 0x86318d2e) {
        if (v1 == 0x963f9bff) {
            if (rax != (uint64_t)&g_7c2d80) return 0;
            return 1;
        }
        if (v1 == 0xb0c23ed3) {
            if (rax != (uint64_t)&g_7c21c0) return 0;
            return 1;
        }
        if (v1 != 0xbbad4102 || rax != (uint64_t)&g_7c2d40) return 0;
        return 1;
    }
    if (v1 == 0x2ea27ffb) {
        if (rax != (uint64_t)&g_7c2200) return 0;
        return 1;
    }
    if (v1 == 0x663e425f) {
        if (rax != (uint64_t)&g_7c35c0) return 0;
        return 1;
    }
    if (v1 != 0x86318d2e || rax != (uint64_t)&g_7c3580) return 0;
    return 1;
}
