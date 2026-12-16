struct s_78d5c0_1 {
    uint8_t pad_0[0x10];
    uint64_t field_10;
    uint8_t pad_18[8];
    uint64_t field_20;
};
struct s_78d5c0_2 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint8_t pad_18[8];
    uint64_t field_20;
};
struct s_78d5c0_3 {
    uint8_t pad_0[0x10];
    uint64_t field_10;
    uint8_t pad_18[8];
    uint64_t field_20;
};
// assumes: go_internal_amd64 at 17 calls with inferred arguments
uint64_t main___scrollBG__draw(uint64_t *rax, uint64_t *rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi) {
    extern uint32_t g_193bc50;
    extern uint64_t g_aa9fc8, g_aa94b8;
    uint64_t v10, v17, v18, v19, v21, v35, v43, v46;
    uint128_t v22, v23, v24, v25;
    flags_t v26, v27;
    int64_t v20;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rsi;
    uint64_t *v5 = rbx;
    uint64_t v6 = rdi;
    uint64_t v7 = rcx;
    uint64_t *v8 = rax;
    uint64_t v9 = mxcsr;
    while (true) {
        v10 = v1 - 0x10;
        if (v10 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = (uint64_t)v8;
        *(uint64_t*)(v1 + 0x10) = (uint64_t)v5;
        *(uint64_t*)(v1 + 0x18) = v7;
        *(uint64_t*)(v1 + 0x20) = v6;
        *(uint64_t*)(v1 + 0x28) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v8 = *(uint64_t **)(unknown_rsp_78daa0 + 8);
        v5 = *(uint64_t **)(unknown_rsp_78daa0 + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_78daa0 + 0x18);
        v6 = *(uint64_t*)(unknown_rsp_78daa0 + 0x20);
        v4 = *(uint64_t*)(unknown_rsp_78daa0 + 0x28);
        v1 = unknown_rsp_78daa0;
        v2 = unknown_r14_78daa0;
        v3 = unknown_rbp_78daa0;
        v9 = unknown_mxcsr_78daa0;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 0x28) = v4;
    uint64_t v11 = v1 + 0x10;
    *(uint64_t*)v11 = (uint64_t)v5;
    *(uint64_t*)v10 = v4;
    uint64_t v12 = v1 - 0x18;
    *(uint64_t*)v12 = v6;
    uint64_t v13 = v1 - 0x20;
    *(uint64_t*)v13 = v7;
    uint64_t v14 = v1 + 8;
    *(uint64_t*)v14 = (uint64_t)v8;
    if (*(uint8_t*)(v8 + 8 /* 0x40 bytes */) == 0 || *v5 != v8[1] || v5[1] != v8[2]) {
        main___scrollBG__build(v8, *v5, v5[1], v6, v4) /* arguments inferred */;
        v8 = *(uint64_t **)v14;
        v7 = *(uint64_t*)v13;
        v5 = *(uint64_t **)v11;
        v4 = *(uint64_t*)v10;
        v6 = *(uint64_t*)v12;
    }
    uint64_t v15 = v8[6];
    uint64_t v16 = v8[5];
    v17 = (!((v16 >> 63) & 1)) ? v15 : ((v16 << 1) >> 0x1f) + 0xdd7b17f80;
    if (v17 != 0) {
        v18 = v16;
        v19 = time_Time_Sub(v7, v6, v4, v16, v15, v8[7], v16, v18) /* arguments inferred */;
        v20 = (uint64_t)(((__int128)(int64_t)0x44b82fa09b5a52cc * (__int128)(int64_t)(v19)) >> 64);
        v21 = (uint64_t)(v20 >> 28) - (uint64_t)((int64_t)v19 >> 63);
        v22 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v9, xmm0=0, src=v21);
        v23 = __x86_float_bits64_integer_bits64_from_signed__xmm1(mxcsr=v9, xmm1=0, src=v19 - v21 * 0x3b9aca00);
        v24 = __x86_float_bits64_divide__xmm1(mxcsr=v9, xmm1=v23, src=(uint64_t)g_aa9fc8);
        v25 = __x86_float_bits64_add__xmm1(mxcsr=v9, xmm1=v24, src=(uint64_t)v22);
        v26 = __x86_float_bits64_compare_unordered__flags(mxcsr=v9, xmm0=0, src=(uint64_t)v25);
        if (__x86_cond_be(v26)) {
            v27 = __x86_float_bits64_compare_unordered__flags(mxcsr=v9, xmm1=v25, src=(uint64_t)g_aa94b8);
            if (!__x86_cond_be(v27)) v25 = (uint128_t)g_aa94b8;
        } else {
            v25 = 0;
        }
        v8 = *(uint64_t **)v14;
        v7 = *(uint64_t*)v13;
        v5 = *(uint64_t **)v11;
        v4 = *(uint64_t*)v10;
        v6 = *(uint64_t*)v12;
    } else {
        uint32_t v28 = v16 & 0x3fffffff;
        v18 = v28;
        if (v28 != 0) {
            v19 = time_Time_Sub(v7, v6, v4, v16, v15, v8[7], v16, v18) /* arguments inferred */;
            v20 = (uint64_t)(((__int128)(int64_t)0x44b82fa09b5a52cc * (__int128)(int64_t)(v19)) >> 64);
            v21 = (uint64_t)(v20 >> 28) - (uint64_t)((int64_t)v19 >> 63);
            v22 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v9, xmm0=0, src=v21);
            v23 = __x86_float_bits64_integer_bits64_from_signed__xmm1(mxcsr=v9, xmm1=0, src=v19 - v21 * 0x3b9aca00);
            v24 = __x86_float_bits64_divide__xmm1(mxcsr=v9, xmm1=v23, src=(uint64_t)g_aa9fc8);
            v25 = __x86_float_bits64_add__xmm1(mxcsr=v9, xmm1=v24, src=(uint64_t)v22);
            v26 = __x86_float_bits64_compare_unordered__flags(mxcsr=v9, xmm0=0, src=(uint64_t)v25);
            if (__x86_cond_be(v26)) {
                v27 = __x86_float_bits64_compare_unordered__flags(mxcsr=v9, xmm1=v25, src=(uint64_t)g_aa94b8);
                if (!__x86_cond_be(v27)) v25 = (uint128_t)g_aa94b8;
            } else {
                v25 = 0;
            }
            v8 = *(uint64_t **)v14;
            v7 = *(uint64_t*)v13;
            v5 = *(uint64_t **)v11;
            v4 = *(uint64_t*)v10;
            v6 = *(uint64_t*)v12;
        } else {
            v25 = 0;
        }
    }
    v8[5] = v7;
    v8[6] = v6;
    if (g_193bc50 != 0) {
        *(uint64_t*)(v1 - 0x48) = v25;
        v8 = (uint64_t *)runtime_gcWriteBarrierSI(v8, v5, v7, v8 + 7 /* 0x38 bytes */, v4) /* arguments inferred */;
    } else {
        v8[7] = v4;
    }
    uint64_t v29 = v8[3];
    uint64_t v30 = v1 - 0x58;
    *(uint64_t*)v30 = (int64_t)v29 <= 0 ? 0x800 : v29;
    math_mod(v8) /* arguments inferred */;
    uint128_t v31 = __result_xmm0();
    uint64_t *v32 = *(uint64_t **)v14;
    v32[4] = v31;
    uint64_t v33 = *(uint64_t*)v30;
    if (v33 == 0) {
        runtime_panicdivide(v32) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v34 = __x86_float_bits64_integer_bits64_to_signed_truncate__r8(mxcsr=v9, src=(uint64_t)v31);
    if (v33 == 0xffffffffffffffff) {
        v35 = 0;
    } else {
        v35 = (uint64_t)((int64_t)v34 % (int64_t)(v33));
    }
    uint64_t v36 = v1 - 0x60;
    *(uint64_t*)v36 = v35;
    struct s_78d5c0_2 *v37 = (struct s_78d5c0_2 *)*(uint64_t*)v11;
    uint64_t v38 = 0;
    while ((int64_t)v37->field_8 > (int64_t)v38) {
        uint64_t v39 = v37->field_0;
        uint64_t v40 = v33 - v35;
        uint64_t v41 = (int64_t)v39 < (int64_t)v40 ? v39 : v40;
        uint64_t v42 = v39 * v38;
        v43 = v38 * v33;
        uint64_t v44 = v37->field_20;
        uint64_t v45 = v37->field_10;
        v46 = (v42 << 2) + v41 * 4;
        if (v44 < v46) {
            runtime_panicSliceAcap(v43, v32, v46) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        if (v46 < (v42 << 2)) {
            runtime_panicSliceB(v42 << 2, v32, v46) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v47 = v1 - 0x28;
        *(uint64_t*)v47 = v42;
        uint64_t v48 = v1 - 0x30;
        *(uint64_t*)v48 = v42 << 2;
        struct s_78d5c0_1 *v49 = (struct s_78d5c0_1 *)*v32;
        uint64_t v50 = (*(uint64_t*)v48 & (uint64_t)((int64_t)((v42 << 2) - v44) >> 63)) + v45;
        uint64_t v51 = v49->field_20;
        uint64_t v52 = v49->field_10;
        uint64_t v53 = v43 * 4;
        uint64_t v54 = (v35 << 2) + v53;
        uint64_t v55 = ((v35 + v41) << 2) + v53;
        if (v51 < v55) {
            runtime_panicSliceAcap(v43, v32, v55, v46, v38, v37, v50, v33, v54) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        if (v55 < v54) {
            runtime_panicSliceB(v54, v32, v55, v46, v38, v37, v50, v33, v54) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        *(uint64_t*)v48 = v38;
        uint64_t v56 = v1 - 0x50;
        *(uint64_t*)v56 = v41;
        uint64_t v57 = v55 - v54;
        uint64_t v58 = v52 + (v54 & (uint64_t)((int64_t)(v54 - v51) >> 63));
        if (v58 != v50) {
            uint64_t v59 = v1 - 0x38;
            *(uint64_t*)v59 = v43;
            uint64_t v60 = v1 - 0x40;
            *(uint64_t*)v60 = v46;
            runtime_memmove(v50, v58, ((int64_t)(v41 << 2) > (int64_t)v57 ? v57 : v41 << 2), v46, v38, v37, v50, v33, v58) /* arguments inferred */;
            v43 = *(uint64_t*)v59;
            v35 = *(uint64_t*)v36;
            v32 = *(uint64_t **)v14;
            v38 = *(uint64_t*)v48;
            v46 = *(uint64_t*)v60;
            v37 = (struct s_78d5c0_2 *)*(uint64_t*)v11;
            v33 = *(uint64_t*)v30;
        }
        uint64_t v61 = v37->field_0;
        if ((int64_t)v61 > (int64_t)*(uint64_t*)v56) {
            uint64_t v62 = v61 - *(uint64_t*)v56;
            uint64_t v63 = (int64_t)v33 < (int64_t)v62 ? v33 : v62;
            uint64_t v64 = v37->field_20;
            uint64_t v65 = v37->field_10;
            uint64_t v66 = (*(uint64_t*)v56 + v63) << 2;
            uint64_t v67 = v66 + *(uint64_t*)v47 * 4;
            if (v64 < v67) {
                runtime_panicSliceAcap(v43, v32, v67, v46, v38, v37, v63, v33, v66) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            if (v67 < v46) {
                runtime_panicSliceB(v46, v32, v67, v46, v38, v37, v63, v33, v66) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            struct s_78d5c0_3 *v68 = (struct s_78d5c0_3 *)*v32;
            uint64_t v69 = v67 - v46;
            uint64_t v70 = (uint64_t)((int64_t)(v46 - v64) >> 63);
            uint64_t v71 = v65 + (v46 & v70);
            uint64_t v72 = v68->field_10;
            uint64_t v73 = (v63 << 2) + v43 * 4;
            if (v68->field_20 < v73) {
                runtime_panicSliceAcap(v43, v32, v73, v70, v38, v37, v63 << 2, v33, v72) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint64_t v74 = v43 << 2;
            if (v73 < v74) {
                runtime_panicSliceB(v74, v32, v73, v70, v38, v37, v63 << 2, v33, v72) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint64_t v75 = (v74 & (uint64_t)((int64_t)(v74 - v68->field_20) >> 63)) + v72;
            if (v75 != v71) {
                runtime_memmove(v71, v75, ((int64_t)(v63 << 2) < (int64_t)v69 ? v63 << 2 : v69), v70, v38, v37, v75, v33, v72) /* arguments inferred */;
                v35 = *(uint64_t*)v36;
                v32 = *(uint64_t **)v14;
                v38 = *(uint64_t*)v48;
                v37 = (struct s_78d5c0_2 *)*(uint64_t*)v11;
                v33 = *(uint64_t*)v30;
            }
        }
        v38 = v38 + 1;
    }
    return main___scrollBG__overlay(v32, v37, *(uint64_t*)v13, *(uint64_t*)v12, *(uint64_t*)v10, v37) /* arguments inferred */;
}
