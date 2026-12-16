struct s_7983c0_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
// assumes: go_internal_amd64 at 19 calls with inferred arguments
uint64_t main_texSample(struct s_7983c0_1 *rax) {
    extern uint8_t g_193afc3;
    extern uint64_t g_aa9648;
    uint128_t v22;
    flags_t v19;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    struct s_7983c0_1 *v4 = rax;
    uint64_t v5 = mxcsr;
    uint128_t v6 = xmm0;
    uint128_t v7 = xmm1;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = (uint64_t)v4;
        *(uint64_t*)(v1 + 0x10) = v6;
        *(uint64_t*)(v1 + 0x18) = v7;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = (struct s_7983c0_1 *)*(uint64_t*)(unknown_rsp_798866 + 8);
        v6 = (uint128_t)*(uint64_t*)(unknown_rsp_798866 + 0x10);
        v7 = (uint128_t)*(uint64_t*)(unknown_rsp_798866 + 0x18);
        v1 = unknown_rsp_798866;
        v2 = unknown_r14_798866;
        v3 = unknown_rbp_798866;
        v5 = unknown_mxcsr_798866;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v8 = v1 + 8;
    *(uint64_t*)v8 = (uint64_t)v4;
    uint128_t v9 = __x86_float_bits64_integer_bits64_from_signed__xmm4(mxcsr=v5, xmm4=0, src=v4->field_0);
    uint128_t v10 = __x86_float_bits64_multiply__xmm0(mxcsr=v5, xmm0=v6, src=(uint64_t)v9);
    uint128_t v11 = (uint128_t)g_aa9648;
    uint128_t v12 = __x86_float_bits64_subtract__xmm0(mxcsr=v5, xmm0=v10, src=(uint64_t)v11);
    *(uint64_t*)(v1 - 0x18) = v12;
    uint128_t v13 = __x86_float_bits64_integer_bits64_from_signed__xmm5(mxcsr=v5, xmm5=0, src=v4->field_8);
    uint128_t v14 = __x86_float_bits64_multiply__xmm1(mxcsr=v5, xmm1=v7, src=(uint64_t)v13);
    uint8_t v15 = g_193afc3;
    flags_t v16 = __flags_x86_logic_and32((uint32_t)v15, (uint32_t)v15);
    if (v15 == 0) {
        uint64_t v17 = v1 - 0x10;
        *(uint64_t*)v17 = v14;
        math_Floor(v4) /* arguments inferred */;
        uint32_t v18 = g_193afc3;
        v4 = (struct s_7983c0_1 *)*(uint64_t*)v8;
        v14 = (uint128_t)*(uint64_t*)v17;
        v11 = (uint128_t)g_aa9648;
        v19 = __flags_x86_logic_and32(v18, v18);
    } else {
        __opaque("instruction semantics are not implemented");
        v19 = v16;
    }
    uint128_t v20 = __x86_float_bits64_subtract__xmm1(mxcsr=v5, xmm1=v14, src=(uint64_t)v11);
    if (__x86_cond_e(v19)) {
        *(uint64_t*)(v1 - 0x20) = v20;
        uint64_t v21 = v1 - 0x10;
        *(uint64_t*)v21 = (uint64_t)unknown_xmm5_79841a;
        math_Floor(v4) /* arguments inferred */;
        v4 = (struct s_7983c0_1 *)*(uint64_t*)v8;
        v22 = (uint128_t)*(uint64_t*)v21;
    } else {
        __opaque("instruction semantics are not implemented");
        v22 = unknown_xmm5_79841a;
    }
    uint64_t v23 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v5, src=(uint64_t)v22);
    uint64_t v24 = __x86_float_bits64_integer_bits64_to_signed_truncate__rbx(mxcsr=v5, src=(uint64_t)unknown_xmm4_798459);
    if ((int64_t)v23 < 0) v23 = 0;
    if ((int64_t)v24 < 0) v24 = 0;
    uint64_t v25 = v4->field_0;
    if ((int64_t)v23 >= (int64_t)(v25 - 1)) v23 = v25 - 2;
    uint64_t v26 = v4->field_8;
    if ((int64_t)v24 >= (int64_t)(v26 - 1)) v24 = v26 - 2;
    if ((int64_t)v23 < 0 || (int64_t)v24 < 0) return /*xmm0*/ 0;
    uint64_t v27 = v23 + v24 * v25;
    uint64_t v28 = (v27 << 2) + v25 * 4;
    uint64_t v29 = v4->field_18;
    uint8_t *v30 = v4->field_10;
    uint64_t v31 = (v27 << 2) + 2;
    if (v29 <= v31) {
        runtime_panicIndex(v31, v27, v29, v28, v25, v28 + 4, v30) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint8_t *v32 = v30 + v27 * 4;
    uint64_t v33 = v32[2];
    uint64_t v34 = (v27 << 2) + 6;
    if (v29 <= v34) {
        runtime_panicIndex(v34, v27, v29, v28, v25, v28 + 4, v30, v33) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v35 = v32[6];
    if (v29 <= v28 + 2) {
        runtime_panicIndex(v28 + 2, v27, v29, v28, v25, v28 + 4, v30, v35) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint8_t *v36 = (uint8_t *)(v28 + (uint64_t)v30);
    uint64_t v37 = v36[2];
    if (v29 <= v28 + 6) {
        runtime_panicIndex(v28 + 6, v27, v29, v28, v25, v28 + 4, v30, v37) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v38 = v36[6];
    uint64_t v39 = (v27 << 2) + 1;
    if (v29 <= v39) {
        runtime_panicIndex(v39, v27, v29, v28, v25, v28 + 4, v30, v38) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v40 = v32[1];
    uint64_t v41 = (v27 << 2) + 5;
    if (v29 <= v41) {
        runtime_panicIndex(v41, v27, v29, v28, v25, v28 + 4, v30, v40) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v42 = v32[5];
    if (v29 <= v28 + 1) {
        runtime_panicIndex(v28 + 1, v27, v29, v28, v25, v28 + 4, v30, v42) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v43 = v36[1];
    if (v29 <= v28 + 5) {
        runtime_panicIndex(v28 + 5, v27, v29, v28, v25, v28 + 4, v30, v43) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v44 = v36[5];
    if (v29 <= (v27 << 2)) {
        runtime_panicIndex(v27 << 2, v27, v29, v28, v25, v28 + 4, v30, v44) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v45 = (v27 << 2) + 4;
    uint64_t v46 = *v32;
    if (v29 <= v45) {
        runtime_panicIndex(v45, v27, v29, v28, v25, v28 + 4, v30, v46) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v47 = v32[4];
    if (v29 <= v28) {
        runtime_panicIndex(v28, v27, v29, v28, v25, v28 + 4, v30, v47) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v48 = *v36;
    if (v29 <= v28 + 4) {
        runtime_panicIndex(v28 + 4, v27, v29, v28, v25, v28 + 4, v30, v48) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v49 = v36[4];
    uint64_t v50 = (v27 << 2) + 3;
    if (v29 <= v50) {
        runtime_panicIndex(v50, v27, v29, v28, v25, v49, v30, v48) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v51 = v32[3];
    uint64_t v52 = (v27 << 2) + 7;
    if (v29 <= v52) {
        runtime_panicIndex(v52, v27, v29, v28, v25, v51, v30, v48) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v53 = v32[7];
    if (v29 <= v28 + 3) {
        runtime_panicIndex(v28 + 3, v53, v29, v28, v25, v51, v30, v48) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v54 = v36[3];
    if (v29 <= v28 + 7) {
        runtime_panicIndex(v28 + 7, v54, v29, v28, v25, v51, v30, v48) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    return v36[7];
}
