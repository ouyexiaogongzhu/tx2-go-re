struct s_7820e0_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
// assumes: go_internal_amd64 at 8 calls with inferred arguments; saves of rbp not shown
uint64_t main___canvas__blend(struct s_7820e0_1 *rax, uint64_t rbx, uint64_t rcx, uint32_t rdi, uint64_t rsi) {
    if ((uint8_t)rsi == 0 || (int64_t)rbx < 0 || (int64_t)rcx < 0 || (int64_t)rbx >= (int64_t)rax->field_0 || (int64_t)rax->field_8 <= (int64_t)rcx) return;
    uint64_t v1 = rcx * rax->field_0 + rbx;
    uint64_t v2 = rdi >> 8;
    uint64_t v3 = rdi >> 0x10;
    if ((uint8_t)rsi != 0xff) {
        if (rax->field_18 <= (v1 << 2)) {
            runtime_panicIndex(v1 << 2, v1, rax->field_18, v2, rsi, v3, rdi, rax->field_10) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint8_t v4 = 0 - (rsi + 1);
        uint64_t v5 = v1 * 4;
        uint64_t v6 = rax->field_10 + v5;
        *(uint8_t*)v6 = ((uint64_t)((uint8_t)rdi * (uint32_t)(uint8_t)rsi + *(uint8_t*)v6 * (uint32_t)v4) * 0x80808081) >> 0x27;
        uint64_t v7 = (v1 << 2) + 1;
        if (rax->field_18 <= v7) {
            runtime_panicIndex(v7, v1, rax->field_18, v2, (uint8_t)rsi, v3, v7, rax->field_10, v4) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint8_t *v8 = (uint8_t *)(rax->field_10 + v5 + 1);
        uint32_t v9 = *v8 * (uint32_t)v4;
        *v8 = ((uint64_t)((uint8_t)(rdi >> 8) * (uint32_t)(uint8_t)rsi + v9) * 0x80808081) >> 0x27;
        uint64_t v10 = (v1 << 2) + 2;
        if (rax->field_18 <= v10) {
            runtime_panicIndex(v10, v1, rax->field_18, v10, (uint8_t)rsi, v3, rax->field_10, v9, v4) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint8_t *v11 = (uint8_t *)(rax->field_10 + v5 + 2);
        uint64_t v12 = *v11 * (uint32_t)v4;
        uint64_t v13 = (uint8_t)(rdi >> 0x10) * (uint32_t)(uint8_t)rsi;
        *v11 = ((uint64_t)(uint32_t)(v13 + v12) * 0x80808081) >> 0x27;
        uint64_t v14 = (v1 << 2) + 3;
        if (rax->field_18 <= v14) {
            runtime_panicIndex(v14, v1, rax->field_18, v11, rax->field_10, v13, v12, v9, v4) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v15 = rax->field_10 + v5 + 3;
        *(uint8_t*)v15 = 0xff;
        return v15;
    }
    uint64_t v16 = rax->field_18;
    uint8_t *v17 = rax->field_10;
    if (v16 <= (v1 << 2)) {
        runtime_panicIndex(v1 << 2, v1, v16, v2, v17, v3, rdi) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint8_t *v18 = v17 + v1 * 4;
    *v18 = rdi;
    uint64_t v19 = (v1 << 2) + 1;
    if (v16 <= v19) {
        runtime_panicIndex(v19, v1, v16, v2, v17, v3, rdi, v18) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    v18[1] = rdi >> 8;
    uint64_t v20 = (v1 << 2) + 2;
    if (v16 <= v20) {
        runtime_panicIndex(v20, v1, v16, v2, v17, v3, v18 + 1, v18) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    v18[2] = rdi >> 0x10;
    uint64_t v21 = (v1 << 2) + 3;
    if (v16 <= v21) {
        runtime_panicIndex(v21, v1, v16, v18 + 2, v17, v3, v18 + 1, v18) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    v18[3] = 0xff;
    return (uint64_t)(v18 + 3);
}
