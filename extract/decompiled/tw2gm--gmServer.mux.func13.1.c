struct s_8c43c0_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c43c0_2 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 7 calls with inferred arguments
uint64_t main___gmServer__mux_func13_1(uint64_t rax, uint64_t rbx) {
    uint128_t v18, v22, v28, v32;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdx;
    uint64_t v5 = rax;
    uint64_t v6 = rbx;
    uint64_t v7 = mxcsr;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v6;
        runtime_morestack(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_8c4570 + 8);
        v6 = *(uint64_t*)(unknown_rsp_8c4570 + 0x10);
        v1 = unknown_rsp_8c4570;
        v2 = unknown_r14_8c4570;
        v3 = unknown_rbp_8c4570;
        v4 = unknown_rdx_8c4570;
        v7 = unknown_mxcsr_8c4570;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v8 = *(uint64_t*)(v4 + 8);
    uint64_t v9 = *(uint64_t*)(v4 + 0x10);
    if (v5 >= v9) {
        runtime_panicIndex(v5, v6, v9) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v10 = (v5 << 4) + v8;
    uint64_t v11 = *(uint64_t*)(v10 + 8);
    if (*(uint64_t*)v10 != (uint64_t)&g_8fd7e0) v11 = 0;
    if (v6 >= v9) {
        runtime_panicIndex(v6, v6, v9) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v12 = (v6 << 4) + v8;
    uint64_t v13 = *(uint64_t*)(v12 + 8);
    if (*(uint64_t*)v12 != (uint64_t)&g_8fd7e0) v13 = 0;
    uint64_t v14 = v1 - 0x10;
    *(uint64_t*)v14 = v11;
    uint64_t v15 = v1 - 0x18;
    *(uint64_t*)v15 = v13;
    struct s_8c43c0_1 *v16 = (struct s_8c43c0_1 *)runtime_mapaccess1_faststr((uint64_t)&g_8fd7e0, v11, &g_94d221, 5, v13, v11) /* arguments inferred */;
    uint64_t *v17 = v16->field_8;
    v18 = (v16->field_0 != (uint64_t)&g_8eab00) ? 0 : (uint128_t)*v17;
    uint64_t v19 = v1 - 0x28;
    *(uint64_t*)v19 = v18;
    uint64_t v20 = runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v15, &g_94d221, 5, (uint64_t)&g_8eab00) /* arguments inferred */;
    uint64_t *v21 = *(uint64_t **)(v20 + 8);
    v22 = (*(uint64_t*)v20 != (uint64_t)&g_8eab00) ? 0 : (uint128_t)*v21;
    uint128_t v23 = (uint128_t)*(uint64_t*)v19;
    flags_t v24 = __x86_float_bits64_compare_unordered__flags(mxcsr=v7, xmm1=v23, src=(uint64_t)v22);
    if (__x86_cond_ne(v24) || __x86_cond_p(v24)) {
        flags_t v25 = __x86_float_bits64_compare_unordered__flags(mxcsr=v7, xmm0=v22, src=(uint64_t)v23);
        return (v20 & 0xffffffffffffff00) | (uint8_t)__x86_cond_a(v25);
    }
    struct s_8c43c0_2 *v26 = (struct s_8c43c0_2 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v14, &g_94c4dd, 3, (uint64_t)&g_8eab00) /* arguments inferred */;
    uint64_t *v27 = v26->field_8;
    v28 = (v26->field_0 != (uint64_t)&g_8eab00) ? 0 : (uint128_t)*v27;
    uint64_t v29 = v1 - 0x20;
    *(uint64_t*)v29 = v28;
    uint64_t v30 = runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v15, &g_94c4dd, 3, (uint64_t)&g_8eab00) /* arguments inferred */;
    uint64_t *v31 = *(uint64_t **)(v30 + 8);
    v32 = (*(uint64_t*)v30 != (uint64_t)&g_8eab00) ? 0 : (uint128_t)*v31;
    flags_t v33 = __x86_float_bits64_compare_unordered__flags(mxcsr=v7, xmm0=v32, src=(uint64_t)*(uint64_t*)v29);
    return (v30 & 0xffffffffffffff00) | (uint8_t)__x86_cond_a(v33);
}
