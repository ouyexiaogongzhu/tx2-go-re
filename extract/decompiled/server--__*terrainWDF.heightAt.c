// assumes: go_internal_amd64 at 10 calls with inferred arguments
uint64_t tx2_internal_server___terrainWDF__heightAt(uint64_t rax) {
    extern uint8_t g_19d6b33;
    extern uint64_t g_100f430, g_100f300;
    uint128_t v22;
    flags_t v18, v41;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = mxcsr;
    uint128_t v6 = xmm0;
    uint128_t v7 = xmm1;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v6;
        *(uint64_t*)(v1 + 0x18) = v7;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_b51e51 + 8);
        v6 = (uint128_t)*(uint64_t*)(unknown_rsp_b51e51 + 0x10);
        v7 = (uint128_t)*(uint64_t*)(unknown_rsp_b51e51 + 0x18);
        v1 = unknown_rsp_b51e51;
        v2 = unknown_r14_b51e51;
        v3 = unknown_rbp_b51e51;
        v5 = unknown_mxcsr_b51e51;
    }
    *(uint64_t*)(v1 - 8) = v3;
    if (v4 == 0) return 0;
    flags_t v8 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm0=v6, src=(uint64_t)v6);
    if (__x86_cond_ne(v8) || __x86_cond_p(v8)) return 0;
    flags_t v9 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm1=v7, src=(uint64_t)v7);
    if (__x86_cond_ne(v9) || __x86_cond_p(v9)) return 0;
    uint64_t v10 = v1 + 8;
    *(uint64_t*)v10 = v4;
    uint128_t v11 = (uint128_t)g_100f430;
    uint128_t v12 = __x86_float_bits64_divide__xmm0(mxcsr=v5, xmm0=v6, src=(uint64_t)v11);
    uint64_t v13 = v1 - 0x18;
    *(uint64_t*)v13 = v12;
    uint8_t v14 = g_19d6b33;
    flags_t v15 = __flags_x86_logic_and32((uint32_t)v14, (uint32_t)v14);
    if (v14 == 0) {
        uint64_t v16 = v1 + 0x18;
        *(uint64_t*)v16 = v7;
        math_Floor(v4) /* arguments inferred */;
        uint32_t v17 = g_19d6b33;
        v4 = *(uint64_t*)v10;
        v7 = (uint128_t)*(uint64_t*)v16;
        v11 = (uint128_t)g_100f430;
        v18 = __flags_x86_logic_and32(v17, v17);
    } else {
        __opaque("instruction semantics are not implemented");
        v18 = v15;
    }
    uint128_t v19 = __x86_float_bits64_divide__xmm1(mxcsr=v5, xmm1=v7, src=(uint64_t)v11);
    uint64_t v20 = v1 - 0x20;
    *(uint64_t*)v20 = v19;
    if (__x86_cond_e(v18)) {
        uint64_t v21 = v1 - 0x28;
        *(uint64_t*)v21 = (uint64_t)unknown_xmm3_b51b2f;
        math_Floor(v4) /* arguments inferred */;
        v4 = *(uint64_t*)v10;
        v22 = (uint128_t)*(uint64_t*)v21;
    } else {
        __opaque("instruction semantics are not implemented");
        v22 = unknown_xmm3_b51b2f;
    }
    uint64_t v23 = __x86_float_bits64_integer_bits64_to_signed_truncate__rbx(mxcsr=v5, src=(uint64_t)v22);
    uint64_t v24 = v1 - 0x30;
    *(uint64_t*)v24 = v23;
    uint64_t v25 = __x86_float_bits64_integer_bits64_to_signed_truncate__rcx(mxcsr=v5, src=(uint64_t)unknown_xmm2_b51b82);
    uint64_t v26 = v1 - 0x38;
    *(uint64_t*)v26 = v25;
    uint64_t v28;
    uint64_t v29;
    uint64_t v27 = tx2_internal_server___terrainWDF__chunk(v4, v23, v25, &rbx=v28, &rcx=v29) /* arguments inferred */;
    if (v27 == 0) return 0;
    uint64_t v30 = v1 - 0x10;
    *(uint64_t*)v30 = v27;
    uint128_t v31 = __x86_float_bits64_integer_bits64_from_signed__xmm1(mxcsr=v5, xmm1=0, src=*(uint64_t*)v24);
    uint128_t v32 = __x86_float_bits64_subtract__xmm0(mxcsr=v5, xmm0=(uint128_t)*(uint64_t*)v13, src=(uint64_t)v31);
    uint128_t v33 = (uint128_t)g_100f300;
    uint128_t v34 = __x86_float_bits64_multiply__xmm0(mxcsr=v5, xmm0=v32, src=(uint64_t)v33);
    uint64_t v35 = v1 - 0x40;
    *(uint64_t*)v35 = v34;
    uint128_t v36 = __x86_float_bits64_integer_bits64_from_signed__xmm2(mxcsr=v5, xmm2=0, src=*(uint64_t*)v26);
    uint128_t v37 = __x86_float_bits64_subtract__xmm3(mxcsr=v5, xmm3=(uint128_t)*(uint64_t*)v20, src=(uint64_t)v36);
    uint32_t v38 = g_19d6b33;
    if (g_19d6b33 == 0) {
        *(uint64_t*)v13 = v37;
        math_Floor(v27, /*?*/ v28, /*?*/ v29) /* arguments inferred */;
        v27 = *(uint64_t*)v30;
        v38 = g_19d6b33;
        v33 = (uint128_t)g_100f300;
        v37 = (uint128_t)*(uint64_t*)v13;
        v34 = (uint128_t)*(uint64_t*)v35;
    } else {
        __opaque("instruction semantics are not implemented");
    }
    uint64_t v39 = __x86_float_bits64_integer_bits64_to_signed_truncate__rbx(mxcsr=v5, src=(uint64_t)unknown_xmm2_b51c1a);
    if ((int64_t)v39 >= 0) {
        if ((int64_t)v39 <= 0x19) {
            uint32_t v40 = v38;
            v41 = __flags_x86_logic_and32(v40, v40);
        } else {
            uint32_t v42 = v38;
            v41 = __flags_x86_logic_and32(v42, v42);
            v39 = 0x19;
        }
    } else {
        uint32_t v43 = v38;
        v41 = __flags_x86_logic_and32(v43, v43);
        v39 = 0;
    }
    uint128_t v44 = __x86_float_bits64_multiply__xmm3(mxcsr=v5, xmm3=v37, src=(uint64_t)v33);
    if (__x86_cond_e(v41)) {
        uint64_t v45 = v1 - 0x48;
        *(uint64_t*)v45 = v44;
        uint64_t v46 = v1 - 0x50;
        *(uint64_t*)v46 = v39;
        math_Floor(v27, v39) /* arguments inferred */;
        v39 = *(uint64_t*)v46;
        v44 = (uint128_t)*(uint64_t*)v45;
        v34 = (uint128_t)*(uint64_t*)v35;
    } else {
        __opaque("instruction semantics are not implemented");
    }
    uint64_t v47 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v5, src=(uint64_t)unknown_xmm1_b51c7b);
    if ((int64_t)v47 >= 0) {
        if ((int64_t)v47 > 0x19) v47 = 0x19;
    } else {
        v47 = 0;
    }
    uint64_t v48 = v39 + 1;
    if ((int64_t)v48 >= 0) {
        if ((int64_t)v48 > 0x19) v48 = 0x19;
    } else {
        v48 = 0;
    }
    uint64_t v49 = v47 + 1;
    if ((int64_t)v49 >= 0) {
        if ((int64_t)v49 > 0x19) v49 = 0x19;
    } else {
        v49 = 0;
    }
    uint128_t v50 = __x86_float_bits64_integer_bits64_from_signed__xmm1(mxcsr=v5, xmm1=0, src=v39);
    uint128_t v51 = __x86_float_bits64_subtract__xmm0(mxcsr=v5, xmm0=v34, src=(uint64_t)v50);
    uint128_t v52 = __x86_float_bits64_integer_bits64_from_signed__xmm1(mxcsr=v5, xmm1=0, src=v47);
    uint128_t v53 = __x86_float_bits64_subtract__xmm3(mxcsr=v5, xmm3=v44, src=(uint64_t)v52);
    flags_t v54 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm1=0, src=(uint64_t)v51);
    flags_t v55 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm1=0, src=(uint64_t)v53);
    uint64_t v56 = v47 * 0x1a;
    uint64_t v57 = v56 + v39;
    if (v57 >= 0x2a4) {
        runtime_panicIndex(v57, v39, 0x2a4, v49, v48, v57) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v58 = v56 + v48;
    if (v58 >= 0x2a4) {
        runtime_panicIndex(v58, v39, 0x2a4, v49, v48, v57) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v59 = v49 * 0x1a;
    uint64_t v60 = v39 + v59;
    if (v60 >= 0x2a4) {
        runtime_panicIndex(v60, v60, 0x2a4, v49, v48, v57) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v61 = v59 + v48;
    if (v61 >= 0x2a4) {
        runtime_panicIndex(v61, v60, 0x2a4, v49, v48, v57) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    return 1;
}
