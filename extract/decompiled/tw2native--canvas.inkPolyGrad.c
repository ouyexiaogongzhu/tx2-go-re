struct s_7868a0_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_7868a0_2 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 11 calls with inferred arguments
void main___canvas__inkPolyGrad(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8) {
    extern uint64_t g_aa9898, g_aa95e8, g_aa96e8, g_aa9838;
    uint64_t v15, v29, v47, v48, v49;
    uint128_t v69;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rcx;
    uint64_t v6 = mxcsr;
    uint128_t v7 = xmm0;
    uint128_t v8 = xmm1;
    uint128_t v9 = xmm2;
    uint128_t v10 = xmm3;
    uint64_t v11 = rax;
    uint64_t v12 = r8;
    uint64_t v13 = rsi;
    uint64_t v14 = rdi;
    while (true) {
        v15 = v1 - 0x70;
        if (v15 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v11;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v5;
        *(uint64_t*)(v1 + 0x20) = v14;
        *(uint64_t*)(v1 + 0x28) = v7;
        *(uint64_t*)(v1 + 0x30) = v8;
        *(uint64_t*)(v1 + 0x38) = v9;
        *(uint32_t*)(v1 + 0x40) = v13;
        *(uint32_t*)(v1 + 0x44) = v12;
        *(uint64_t*)(v1 + 0x48) = v10;
        runtime_morestack_noctxt(/* unknown arguments */);
        v11 = *(uint64_t*)(unknown_rsp_786fab + 8);
        v4 = *(uint64_t*)(unknown_rsp_786fab + 0x10);
        v5 = *(uint64_t*)(unknown_rsp_786fab + 0x18);
        v14 = *(uint64_t*)(unknown_rsp_786fab + 0x20);
        v7 = (uint128_t)*(uint64_t*)(unknown_rsp_786fab + 0x28);
        v8 = (uint128_t)*(uint64_t*)(unknown_rsp_786fab + 0x30);
        v9 = (uint128_t)*(uint64_t*)(unknown_rsp_786fab + 0x38);
        v13 = *(uint32_t*)(unknown_rsp_786fab + 0x40);
        v12 = *(uint32_t*)(unknown_rsp_786fab + 0x44);
        v10 = (uint128_t)*(uint64_t*)(unknown_rsp_786fab + 0x48);
        v1 = unknown_rsp_786fab;
        v2 = unknown_r14_786fab;
        v3 = unknown_rbp_786fab;
        v6 = unknown_mxcsr_786fab;
    }
    uint64_t v16 = v1 - 0xf0;
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v17 = v1 + 0x10;
    *(uint64_t*)v17 = v4;
    if ((int64_t)v5 < 2) return;
    flags_t v18 = __x86_float_bits64_compare_unordered__flags(mxcsr=v6, xmm4=0, src=(uint64_t)v7);
    if (__x86_cond_ae(v18)) return;
    flags_t v19 = __x86_float_bits64_compare_unordered__flags(mxcsr=v6, xmm1=v8, src=(uint64_t)v9);
    if (__x86_cond_ae(v19)) return;
    uint64_t v20 = v1 + 0x28;
    *(uint64_t*)v20 = v7;
    uint64_t v21 = v1 + 0x30;
    *(uint64_t*)v21 = v8;
    uint64_t v22 = v1 + 0x38;
    *(uint64_t*)v22 = v9;
    uint64_t v23 = v1 + 0x18;
    *(uint64_t*)v23 = v5;
    *(uint64_t*)v17 = v4;
    *(uint64_t*)(v1 - 0x18) = v10;
    uint64_t v24 = v1 - 0x10;
    *(uint64_t*)v24 = v11;
    uint64_t v25 = v1 - 0xb4;
    *(uint32_t*)v25 = v12;
    uint64_t v26 = v1 - 0xb8;
    *(uint32_t*)v26 = v13;
    uint64_t v27 = 1;
    uint128_t v28 = 0;
    while (true) {
        v29 = v1 - 0xa8;
        *(uint64_t*)v29 = v28;
        if ((int64_t)v5 <= (int64_t)v27) break;
        uint64_t v30 = v1 - 0x68;
        *(uint64_t*)v30 = v27;
        uint64_t v31 = v4 + (v27 << 4);
        uint64_t v32 = (v27 - 1) << 4;
        uint128_t v33 = __x86_float_bits64_subtract__xmm0(mxcsr=v6, xmm0=(uint128_t)*(uint64_t*)v31, src=*(uint64_t*)(v4 + v32));
        uint128_t v34 = __x86_float_bits64_subtract__xmm1(mxcsr=v6, xmm1=(uint128_t)*(uint64_t*)(v31 + 8), src=*(uint64_t*)(v4 + v32 + 8));
        *(uint64_t*)v16 = v33;
        *(uint64_t*)(v1 - 0xe8) = v34;
        math_archHypot(v27, v4, v32) /* arguments inferred */;
        v27 = *(uint64_t*)v30 + 1;
        v28 = __x86_float_bits64_add__xmm5(mxcsr=v6, xmm5=(uint128_t)*(uint64_t*)(v1 - 0xe0), src=(uint64_t)*(uint64_t*)v29);
        v5 = *(uint64_t*)v23;
        v4 = *(uint64_t*)v17;
        v13 = *(uint32_t*)v26;
        v12 = *(uint32_t*)v25;
    }
    flags_t v35 = __x86_float_bits64_compare_unordered__flags(mxcsr=v6, xmm4=0, src=(uint64_t)v28);
    if (__x86_cond_ae(v35)) return;
    uint128_t v36 = __x86_float_bits64_divide__xmm5(mxcsr=v6, xmm5=v28, src=(uint64_t)g_aa9898);
    uint64_t v37 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v6, src=(uint64_t)v36) + 1;
    uint64_t v38 = v1 - 0x78;
    *(uint64_t*)v38 = v37;
    uint128_t v39 = 0;
    uint64_t v40 = 0;
    uint64_t v41 = 1;
    while ((int64_t)v40 <= (int64_t)v37) {
        *(uint64_t*)v15 = v40;
        uint128_t v42 = __x86_float_bits64_integer_bits64_from_signed__xmm6(mxcsr=v6, xmm6=0, src=v40);
        *(uint64_t*)(v1 - 0x20) = v42;
        uint128_t v43 = __x86_float_bits64_integer_bits64_from_signed__xmm8(mxcsr=v6, xmm8=0, src=v37);
        *(uint64_t*)(v1 - 0x28) = v43;
        uint128_t v44 = __x86_float_bits64_divide__xmm6(mxcsr=v6, xmm6=v42, src=(uint64_t)v43);
        uint128_t v45 = __x86_float_bits64_multiply__xmm6(mxcsr=v6, xmm6=v44, src=(uint64_t)v28);
        uint64_t v46 = v1 - 0x60;
        *(uint64_t*)v46 = v45;
        while (true) {
            v47 = v1 - 0x90;
            *(uint64_t*)v47 = v41;
            v48 = v1 - 0x98;
            *(uint64_t*)v48 = v39;
            v49 = v5 - 1;
            if ((int64_t)v41 >= (int64_t)v49) break;
            if (v5 <= v41) {
                runtime_panicIndex(v41, v4, v5, v40, v13, v12, v41, v49) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint64_t v50 = v41 << 4;
            uint64_t *v51 = (uint64_t *)(v4 + v50);
            uint128_t v52 = (uint128_t)*v51;
            uint64_t v53 = v41 - 1;
            if (v5 <= v53) {
                runtime_panicIndex(v53, v4, v5, v40, v13, v12, v50, v41, v53) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint64_t v54 = v4 + (v53 << 4);
            uint128_t v55 = __x86_float_bits64_subtract__xmm10(mxcsr=v6, xmm10=v52, src=*(uint64_t*)(v54));
            uint128_t v56 = __x86_float_bits64_subtract__xmm0(mxcsr=v6, xmm0=(uint128_t)v51[1], src=*(uint64_t*)(v4 + (v53 << 4) + 8));
            *(uint64_t*)v16 = v55;
            *(uint64_t*)(v1 - 0xe8) = v56;
            math_archHypot(v54, v4, v5, v40, v13, v12, v50, v41, v53 << 4) /* arguments inferred */;
            v39 = __x86_float_bits64_add__xmm0(mxcsr=v6, xmm0=(uint128_t)*(uint64_t*)(v1 - 0xe0), src=(uint64_t)*(uint64_t*)v48);
            flags_t v57 = __x86_float_bits64_compare_unordered__flags(mxcsr=v6, xmm0=v39, src=(uint64_t)*(uint64_t*)v46);
            if (!__x86_cond_b(v57)) {
                v5 = *(uint64_t*)v23;
                v4 = *(uint64_t*)v17;
                v13 = *(uint32_t*)v26;
                v40 = *(uint64_t*)v15;
                v12 = *(uint32_t*)v25;
                v49 = v41;
                v41 = *(uint64_t*)v47;
                break;
            }
            v41 = *(uint64_t*)v47 + 1;
            v5 = *(uint64_t*)v23;
            v4 = *(uint64_t*)v17;
            v13 = *(uint32_t*)v26;
            v40 = *(uint64_t*)v15;
            v12 = *(uint32_t*)v25;
        }
        if (v5 <= v41) {
            runtime_panicIndex(v41, v4, v5, v40, v13, v12, v41, v49) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v58 = v41 << 4;
        uint64_t *v59 = (uint64_t *)(v4 + v58);
        uint128_t v60 = (uint128_t)*v59;
        uint64_t v61 = v41 - 1;
        if (v5 <= v61) {
            runtime_panicIndex(v61, v4, v5, v40, v13, v12, v58, v41, v61) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v62 = v1 - 0x30;
        *(uint64_t*)v62 = v58;
        uint64_t v63 = v1 - 0x38;
        *(uint64_t*)v63 = v61 << 4;
        uint64_t v64 = v4 + (v61 << 4);
        uint128_t v65 = __x86_float_bits64_subtract__xmm10(mxcsr=v6, xmm10=v60, src=*(uint64_t*)(v64));
        uint128_t v66 = __x86_float_bits64_subtract__xmm0(mxcsr=v6, xmm0=(uint128_t)v59[1], src=*(uint64_t*)(v4 + (v61 << 4) + 8));
        *(uint64_t*)v16 = v65;
        *(uint64_t*)(v1 - 0xe8) = v66;
        math_archHypot(v64, v4, v5, v40, v13, v12, v58, v41, v61 << 4) /* arguments inferred */;
        uint128_t v67 = (uint128_t)*(uint64_t*)(v1 - 0xe0);
        flags_t v68 = __x86_float_bits64_compare_unordered__flags(mxcsr=v6, xmm0=v67, src=(uint64_t)0);
        if (__x86_cond_be(v68)) {
            v69 = 0;
        } else {
            uint128_t v70 = __x86_float_bits64_subtract__xmm2(mxcsr=v6, xmm2=(uint128_t)*(uint64_t*)v46, src=(uint64_t)*(uint64_t*)v48);
            v69 = __x86_float_bits64_divide__xmm2(mxcsr=v6, xmm2=v70, src=(uint64_t)v67);
        }
        uint64_t v71 = v1 - 0xa0;
        *(uint64_t*)v71 = v69;
        struct s_7868a0_1 *v72 = (struct s_7868a0_1 *)(*(uint64_t*)v17 + *(uint64_t*)v63);
        uint64_t v73 = v1 - 0x40;
        *(uint64_t*)v73 = v72->field_0;
        struct s_7868a0_2 *v74 = (struct s_7868a0_2 *)(*(uint64_t*)v17 + *(uint64_t*)v62);
        uint64_t v75 = v1 - 0x48;
        *(uint64_t*)v75 = v74->field_0;
        uint64_t v76 = v1 - 0x50;
        *(uint64_t*)v76 = v72->field_8;
        uint64_t v77 = v1 - 0x58;
        *(uint64_t*)v77 = v74->field_8;
        math_sin(*(uint64_t*)v63) /* arguments inferred */;
        uint128_t v78 = __result_xmm0();
        uint128_t v79 = (uint128_t)*(uint64_t*)v73;
        uint128_t v80 = __x86_float_bits64_subtract__xmm1(mxcsr=v6, xmm1=(uint128_t)*(uint64_t*)v75, src=(uint64_t)v79);
        uint128_t v81 = (uint128_t)*(uint64_t*)v71;
        uint128_t v82 = __x86_float_bits64_multiply__xmm1(mxcsr=v6, xmm1=v80, src=(uint64_t)v81);
        uint128_t v83 = __x86_float_bits64_add__xmm1(mxcsr=v6, xmm1=v82, src=(uint64_t)v79);
        uint64_t v84 = v1 - 0x80;
        *(uint64_t*)v84 = v83;
        uint128_t v85 = (uint128_t)*(uint64_t*)v76;
        uint128_t v86 = __x86_float_bits64_subtract__xmm2(mxcsr=v6, xmm2=(uint128_t)*(uint64_t*)v77, src=(uint64_t)v85);
        uint128_t v87 = __x86_float_bits64_multiply__xmm3(mxcsr=v6, xmm3=v81, src=(uint64_t)v86);
        uint128_t v88 = __x86_float_bits64_add__xmm3(mxcsr=v6, xmm3=v87, src=(uint64_t)v85);
        uint64_t v89 = v1 - 0x88;
        *(uint64_t*)v89 = v88;
        uint128_t v90 = __x86_float_bits64_multiply__xmm0(mxcsr=v6, xmm0=v78, src=(uint64_t)g_aa95e8);
        uint128_t v91 = __x86_float_bits64_add__xmm0(mxcsr=v6, xmm0=v90, src=(uint64_t)g_aa96e8);
        uint128_t v92 = __x86_float_bits64_multiply__xmm0(mxcsr=v6, xmm0=v91, src=(uint64_t)*(uint64_t*)v20);
        *(uint64_t*)(v1 - 0xb0) = v92;
        uint128_t v93 = (uint128_t)*(uint64_t*)v21;
        uint128_t v94 = __x86_float_bits64_subtract__xmm1(mxcsr=v6, xmm1=v83, src=(uint64_t)v93);
        uint128_t v95 = __x86_float_bits64_subtract__xmm8(mxcsr=v6, xmm8=(uint128_t)*(uint64_t*)v22, src=(uint64_t)v93);
        uint128_t v96 = __x86_float_bits64_divide__xmm1(mxcsr=v6, xmm1=v94, src=(uint64_t)v95);
        flags_t v97 = __x86_float_bits64_compare_unordered__flags(mxcsr=v6, xmm8=0, src=(uint64_t)v96);
        if (__x86_cond_be(v97)) {
            flags_t v98 = __x86_float_bits64_compare_unordered__flags(mxcsr=v6, xmm1=v96, src=(uint64_t)g_aa9838);
        }
        uint32_t v99 = main_mixColor(*(uint32_t*)v26, *(uint32_t*)v25) /* arguments inferred */;
        uint64_t v100 = __x86_float_bits64_integer_bits64_to_signed_truncate__rcx(mxcsr=v6, src=(uint64_t)*(uint64_t*)v84);
        uint64_t v101 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v6, src=(uint64_t)*(uint64_t*)v89);
        main___canvas__inkDab(*(uint64_t*)v24, v99, (v100 << 5) - v100 + ((v101 << 4) + v101)) /* arguments inferred */;
        v40 = *(uint64_t*)v15 + 1;
        v5 = *(uint64_t*)v23;
        v4 = *(uint64_t*)v17;
        v37 = *(uint64_t*)v38;
        v13 = *(uint32_t*)v26;
        v12 = *(uint32_t*)v25;
        v28 = (uint128_t)*(uint64_t*)v29;
        v41 = *(uint64_t*)v47;
        v39 = (uint128_t)*(uint64_t*)v48;
    }
}
