struct s_8b6c80_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8b6c80_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8b6c80_3 {
    uint64_t field_0;
    struct s_8b6c80_4 *field_8;
};
struct s_8b6c80_4 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8b6c80_5 {
    uint64_t field_0;
    struct s_8b6c80_6 *field_8;
};
struct s_8b6c80_6 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8b6c80_7 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 11 calls with inferred arguments
uint64_t main___gmServer__mergedSpawned_func1(uint64_t rax, uint64_t rbx) {
    uint64_t v29, v30, v35, v36, v38;
    uint128_t v19, v23, v43, v47;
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
        v5 = *(uint64_t*)(unknown_rsp_8b6f10 + 8);
        v6 = *(uint64_t*)(unknown_rsp_8b6f10 + 0x10);
        v1 = unknown_rsp_8b6f10;
        v2 = unknown_r14_8b6f10;
        v3 = unknown_rbp_8b6f10;
        v4 = unknown_rdx_8b6f10;
        v7 = unknown_mxcsr_8b6f10;
    }
    *(uint64_t*)(v1 - 8) = v3;
    struct s_8b6c80_1 *v8 = (struct s_8b6c80_1 *)*(uint64_t*)(v4 + 8);
    uint64_t v9 = v8->field_0;
    uint64_t v10 = v8->field_8;
    if (v5 >= v10) {
        runtime_panicIndex(v5, v6, v10) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v11 = (v5 << 4) + v9;
    uint64_t v12 = *(uint64_t*)(v11 + 8);
    if (*(uint64_t*)v11 != (uint64_t)&g_8fd7e0) v12 = 0;
    if (v6 >= v10) {
        runtime_panicIndex(v6, v6, v10) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v13 = v9 + (v6 << 4);
    uint64_t v14 = *(uint64_t*)(v13 + 8);
    if (*(uint64_t*)v13 != (uint64_t)&g_8fd7e0) v14 = 0;
    uint64_t v15 = v1 - 0x10;
    *(uint64_t*)v15 = v12;
    uint64_t v16 = v1 - 0x18;
    *(uint64_t*)v16 = v14;
    struct s_8b6c80_2 *v17 = (struct s_8b6c80_2 *)runtime_mapaccess1_faststr((uint64_t)&g_8fd7e0, v12, &g_94d221, 5, v14, v12) /* arguments inferred */;
    uint64_t *v18 = v17->field_8;
    v19 = (v17->field_0 != (uint64_t)&g_8eab00) ? 0 : (uint128_t)*v18;
    uint64_t v20 = v1 - 0x48;
    *(uint64_t*)v20 = v19;
    uint64_t v21 = runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v16, &g_94d221, 5, (uint64_t)&g_8eab00) /* arguments inferred */;
    uint64_t *v22 = *(uint64_t **)(v21 + 8);
    v23 = (*(uint64_t*)v21 != (uint64_t)&g_8eab00) ? 0 : (uint128_t)*v22;
    uint128_t v24 = (uint128_t)*(uint64_t*)v20;
    flags_t v25 = __x86_float_bits64_compare_unordered__flags(mxcsr=v7, xmm1=v24, src=(uint64_t)v23);
    if (__x86_cond_ne(v25) || __x86_cond_p(v25)) {
        flags_t v26 = __x86_float_bits64_compare_unordered__flags(mxcsr=v7, xmm0=v23, src=(uint64_t)v24);
        return (v21 & 0xffffffffffffff00) | (uint8_t)__x86_cond_a(v26);
    }
    struct s_8b6c80_3 *v27 = (struct s_8b6c80_3 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v15, &g_94caf7, 4, (uint64_t)&g_8eab00) /* arguments inferred */;
    struct s_8b6c80_4 *v28 = v27->field_8;
    if (v27->field_0 != (uint64_t)&g_8ec380) {
        v29 = 0;
        v30 = 0;
    } else {
        v30 = v28->field_0;
        v29 = v28->field_8;
    }
    uint64_t v31 = v1 - 0x38;
    *(uint64_t*)v31 = v29;
    uint64_t v32 = v1 - 0x20;
    *(uint64_t*)v32 = v30;
    struct s_8b6c80_5 *v33 = (struct s_8b6c80_5 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v16, &g_94caf7, 4, (uint64_t)&g_8ec380, v30) /* arguments inferred */;
    struct s_8b6c80_6 *v34 = v33->field_8;
    if (v33->field_0 != (uint64_t)&g_8ec380) {
        v35 = 0;
        v36 = 0;
    } else {
        v36 = v34->field_0;
        v35 = v34->field_8;
    }
    uint64_t v37 = *(uint64_t*)v31;
    if (v35 != v37) {
        v38 = runtime_cmpstring(*(uint64_t*)v32, v37, v36, v35, v36) /* arguments inferred */;
        return (v38 & 0xffffffffffffff00) | ((int64_t)v38 < 0);
    }
    uint64_t v39 = v1 - 0x40;
    *(uint64_t*)v39 = v35;
    uint64_t v40 = v1 - 0x28;
    *(uint64_t*)v40 = v36;
    if ((uint8_t)runtime_memequal(*(uint64_t*)v32, v36, v37) /* arguments inferred */ == 0) {
        v37 = *(uint64_t*)v31;
        v35 = *(uint64_t*)v39;
        v36 = *(uint64_t*)v40;
        v38 = runtime_cmpstring(*(uint64_t*)v32, v37, v36, v35, v36) /* arguments inferred */;
        return (v38 & 0xffffffffffffff00) | ((int64_t)v38 < 0);
    }
    struct s_8b6c80_7 *v41 = (struct s_8b6c80_7 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v15, &g_94c4dd, 3) /* arguments inferred */;
    uint64_t *v42 = v41->field_8;
    v43 = (v41->field_0 != (uint64_t)&g_8eab00) ? 0 : (uint128_t)*v42;
    uint64_t v44 = v1 - 0x30;
    *(uint64_t*)v44 = v43;
    uint64_t v45 = runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v16, &g_94c4dd, 3, (uint64_t)&g_8eab00) /* arguments inferred */;
    uint64_t *v46 = *(uint64_t **)(v45 + 8);
    v47 = (*(uint64_t*)v45 != (uint64_t)&g_8eab00) ? 0 : (uint128_t)*v46;
    flags_t v48 = __x86_float_bits64_compare_unordered__flags(mxcsr=v7, xmm0=v47, src=(uint64_t)*(uint64_t*)v44);
    return (v45 & 0xffffffffffffff00) | (uint8_t)__x86_cond_a(v48);
}
