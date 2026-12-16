struct s_7a4e20_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
};
struct s_7a4e20_2 {
    uint64_t field_0;
    uint8_t pad_8[0x14];
    uint32_t field_1c;
    uint64_t field_20;
    uint64_t field_28;
    uint8_t pad_30[0x10];
    uint64_t field_40;
    uint64_t field_48;
};
struct s_7a4e20_3 {
    uint64_t field_0;
    uint64_t field_8;
    uint8_t pad_10[0x18];
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};
struct s_7a4e20_4 {
    uint64_t field_0;
    uint8_t pad_8[0x10];
    uint32_t field_18;
};
struct s_7a4e20_5 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
};
// assumes: go_internal_amd64 at 5 calls with inferred arguments
uint64_t main___poemPen__glyph(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8) {
    extern uint64_t g_aa9838, g_aa93e0;
    uint64_t v11;
    uint128_t v31;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rsi;
    uint64_t v5 = rax;
    uint64_t v6 = rbx;
    uint64_t v7 = rcx;
    uint64_t v8 = r8;
    uint64_t v9 = rdi;
    uint64_t v10 = mxcsr;
    while (true) {
        v11 = v1 - 8;
        if (v11 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v6;
        *(uint64_t*)(v1 + 0x18) = v7;
        *(uint64_t*)(v1 + 0x20) = v9;
        *(uint64_t*)(v1 + 0x28) = v4;
        *(uint64_t*)(v1 + 0x30) = v8;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_7a5042 + 8);
        v6 = *(uint64_t*)(unknown_rsp_7a5042 + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_7a5042 + 0x18);
        v9 = *(uint64_t*)(unknown_rsp_7a5042 + 0x20);
        v4 = *(uint64_t*)(unknown_rsp_7a5042 + 0x28);
        v8 = *(uint64_t*)(unknown_rsp_7a5042 + 0x30);
        v1 = unknown_rsp_7a5042;
        v2 = unknown_r14_7a5042;
        v3 = unknown_rbp_7a5042;
        v10 = unknown_mxcsr_7a5042;
    }
    *(uint64_t*)v11 = v3;
    *(uint64_t*)(v1 + 0x28) = v4;
    uint64_t v12 = v1 + 8;
    *(uint64_t*)v12 = v5;
    uint64_t v13 = v1 + 0x10;
    *(uint64_t*)v13 = v6;
    uint64_t v14 = v1 + 0x18;
    *(uint64_t*)v14 = v7;
    uint64_t v15 = *(uint64_t*)(v5 + 0x10);
    struct s_7a4e20_1 *v16 = (struct s_7a4e20_1 *)main_inkGlyphOf(v4, v8, v9, *(uint64_t*)(v5 + 8), v15, 1, 0, v15) /* arguments inferred */;
    if (v16 == 0) return 0;
    uint64_t v17 = v1 - 0x10;
    *(uint64_t*)v17 = (uint64_t)v16;
    uint64_t v19;
    uint64_t v20;
    uint64_t v21;
    uint64_t v18 = main_inkTrim(v16->field_10, v16->field_18, v16->field_20, v16->field_0, v16->field_8, &rbx=v19, &rcx=v20, &rdi=v21) /* arguments inferred */;
    if (v20 == 0 && v21 == 0) return 0;
    struct s_7a4e20_2 *v22 = (struct s_7a4e20_2 *)*(uint64_t*)v12;
    uint128_t v23 = __x86_float_bits64_subtract__xmm1(mxcsr=v10, xmm1=(uint128_t)v22->field_28, src=*(uint64_t*)((uint64_t)v22 + 0x30));
    uint64_t v24 = v22->field_48;
    uint128_t v25 = __x86_float_bits64_integer_bits64_from_signed__xmm2(mxcsr=v10, xmm2=0, src=v24);
    uint128_t v26 = __x86_float_bits64_multiply__xmm2(mxcsr=v10, xmm2=v25, src=*(uint64_t*)((uint64_t)v22 + 0x38));
    uint128_t v27 = __x86_float_bits64_subtract__xmm1(mxcsr=v10, xmm1=v23, src=(uint64_t)v26);
    flags_t v28 = __x86_float_bits64_compare_unordered__flags(mxcsr=v10, xmm2=0, src=(uint64_t)v27);
    if (__x86_cond_b(v28)) {
        uint128_t v29 = (uint128_t)v22->field_40;
        flags_t v30 = __x86_float_bits64_compare_unordered__flags(mxcsr=v10, xmm1=v27, src=(uint64_t)v29);
        if (__x86_cond_b(v30)) {
            v31 = __x86_float_bits64_divide__xmm1(mxcsr=v10, xmm1=v27, src=(uint64_t)v29);
        } else {
            v31 = (uint128_t)g_aa9838;
        }
    } else {
        v31 = 0;
    }
    v22->field_48 = v24 + 1;
    flags_t v32 = __x86_float_bits64_compare_unordered__flags(mxcsr=v10, xmm1=v31, src=(uint64_t)g_aa93e0);
    if (__x86_cond_be(v32)) return v21 - v19;
    uint64_t v33 = v1 - 0x28;
    *(uint64_t*)v33 = v19;
    uint64_t v34 = v1 - 0x30;
    *(uint64_t*)v34 = v21;
    *(uint64_t*)(v1 - 0x38) = v31;
    uint64_t v35 = v20 - v18;
    uint64_t v36 = *(uint64_t*)v13 - (uint64_t)((int64_t)(v35 + (v35 >> 0x3f)) >> 1) - v18;
    uint64_t v37 = v1 - 0x18;
    *(uint64_t*)v37 = v36;
    uint64_t v38 = *(uint64_t*)v14 - v19;
    uint64_t v39 = v1 - 0x20;
    *(uint64_t*)v39 = v38;
    struct s_7a4e20_3 *v40 = (struct s_7a4e20_3 *)*(uint64_t*)v17;
    uint64_t v41 = v22->field_1c;
    main_paintMaskSolid(v22->field_0, v36, v38, v40->field_28, v40->field_30, v40->field_38, v40->field_0, v40->field_8, v41) /* arguments inferred */;
    struct s_7a4e20_4 *v42 = (struct s_7a4e20_4 *)*(uint64_t*)v12;
    struct s_7a4e20_5 *v43 = (struct s_7a4e20_5 *)*(uint64_t*)v17;
    uint64_t v44 = v43->field_8;
    uint64_t v45 = v42->field_18;
    main_paintMaskSolid(v42->field_0, *(uint64_t*)v37, *(uint64_t*)v39, v43->field_10, v43->field_18, v43->field_20, v43->field_0, v44, v45) /* arguments inferred */;
    v19 = *(uint64_t*)v33;
    return (*(uint64_t*)v34) - v19;
}
