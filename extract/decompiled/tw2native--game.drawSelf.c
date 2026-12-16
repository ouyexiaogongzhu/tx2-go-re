struct s_78a340_1 {
    uint8_t pad_0[0x58];
    uint64_t field_58;
    uint64_t field_60;
    uint8_t pad_68[0x180];
    uint64_t field_1e8;
    uint8_t pad_1f0[0x18];
    uint64_t field_208;
};
struct s_78a340_2 {
    uint8_t pad_0[0x58];
    uint64_t field_58;
    uint64_t field_60;
    uint64_t field_68;
};
struct s_78a340_3 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
// assumes: go_internal_amd64 at 16 calls with inferred arguments
uint64_t main___game__drawSelf(uint64_t *rax, uint64_t *rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8) {
    extern uint32_t g_193bc50;
    extern uint64_t g_aa99e0, g_aa9648, g_aa9c38, g_aa9838, g_aa9fc8, g_aa9608, g_aa9488;
    uint8_t v43;
    uint32_t v42;
    uint64_t v11, v32, v37, v40, v41, v69, v77, v87;
    uint128_t v38;
    flags_t v61;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rsi;
    uint64_t *v5 = rax;
    uint64_t *v6 = rbx;
    uint64_t v7 = mxcsr;
    uint64_t v8 = rcx;
    uint64_t v9 = rdi;
    uint64_t v10 = r8;
    while (true) {
        v11 = v1 - 0xc0;
        if (v11 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = (uint64_t)v5;
        *(uint64_t*)(v1 + 0x10) = (uint64_t)v6;
        *(uint64_t*)(v1 + 0x18) = v8;
        *(uint64_t*)(v1 + 0x20) = v9;
        *(uint64_t*)(v1 + 0x28) = v4;
        *(uint64_t*)(v1 + 0x30) = v10;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t **)(unknown_rsp_78aa00 + 8);
        v6 = *(uint64_t **)(unknown_rsp_78aa00 + 0x10);
        v8 = *(uint64_t*)(unknown_rsp_78aa00 + 0x18);
        v9 = *(uint64_t*)(unknown_rsp_78aa00 + 0x20);
        v4 = *(uint64_t*)(unknown_rsp_78aa00 + 0x28);
        v10 = *(uint64_t*)(unknown_rsp_78aa00 + 0x30);
        v1 = unknown_rsp_78aa00;
        v2 = unknown_r14_78aa00;
        v3 = unknown_rbp_78aa00;
        v7 = unknown_mxcsr_78aa00;
    }
    uint64_t v12 = v1 - 8;
    *(uint64_t*)v12 = v3;
    *(uint64_t*)(v1 + 0x28) = v4;
    uint128_t v13 = __x86_float_bits64_subtract__xmm0(mxcsr=v7, xmm0=(uint128_t)v5[0x14], src=*(uint64_t*)((uint64_t)v5 + 0xb8));
    uint128_t v14 = __x86_float_bits64_subtract__xmm1(mxcsr=v7, xmm1=(uint128_t)v5[0x16], src=*(uint64_t*)((uint64_t)v5 + 0xc8));
    uint64_t v15 = v5[0x12];
    flags_t v16 = __flags_x86_logic_and64(v15, v15);
    uint64_t v17 = v1 - 0x70;
    uint64_t v18 = *v6;
    uint64_t v19 = v6[1];
    *(uint64_t*)v17 = v8;
    *(uint64_t*)(v1 - 0x68) = v9;
    *(uint64_t*)(v1 - 0x60) = v4;
    uint128_t v20 = (uint128_t)g_aa99e0;
    uint128_t v21 = __x86_float_bits64_multiply__xmm0(mxcsr=v7, xmm0=v13, src=(uint64_t)v20);
    uint128_t v22 = __x86_float_bits64_integer_bits64_from_signed__xmm4(mxcsr=v7, xmm4=0, src=v18);
    uint128_t v23 = (uint128_t)g_aa9648;
    uint128_t v24 = __x86_float_bits64_multiply__xmm4(mxcsr=v7, xmm4=v22, src=(uint64_t)v23);
    uint128_t v25 = __x86_float_bits64_add__xmm0(mxcsr=v7, xmm0=v21, src=(uint64_t)v24);
    uint128_t v26 = __x86_float_bits64_multiply__xmm1(mxcsr=v7, xmm1=v14, src=(uint64_t)v20);
    uint128_t v27 = __x86_float_bits64_integer_bits64_from_signed__xmm3(mxcsr=v7, xmm3=0, src=v19);
    uint128_t v28 = __x86_float_bits64_multiply__xmm5(mxcsr=v7, xmm5=v23, src=(uint64_t)v27);
    uint128_t v29 = __x86_float_bits64_add__xmm3(mxcsr=v7, xmm3=(uint128_t)g_aa9c38, src=(uint64_t)v28);
    uint128_t v30 = __x86_float_bits64_add__xmm1(mxcsr=v7, xmm1=v26, src=(uint64_t)v29);
    uint64_t v31 = *(uint64_t*)v17;
    v32 = (!((v31 >> 63) & 1)) ? v9 : ((v31 << 1) >> 0x1f) + 0xdd7b17f80;
    uint64_t v33 = (int32_t)((uint32_t)v31 & 0x3fffffff);
    int64_t v34 = (uint64_t)(((__int128)(int64_t)0x431bde82d7b634db * (__int128)(int64_t)(v33)) >> 64);
    uint64_t v35 = (uint64_t)(v34 >> 18) - (uint64_t)((int64_t)v33 >> 63) + v32 * 0x3e8;
    bool v36 = v15 != 0;
    if (v36) {
        if (*(uint8_t*)(v5 + 0x1b /* 0xd8 bytes */) == 0) {
            v37 = 0;
            v38 = 0;
        } else {
            v37 = 1;
            v38 = 0;
        }
    } else {
        v38 = (uint128_t)g_aa9838;
        v37 = 3;
    }
    if (v36) {
        uint64_t v39 = v5[0x26];
        v40 = v5[0x27];
        if (!((v39 >> 63) & 1)) {
            v41 = v39;
        } else {
            v41 = (v39 << 1) >> 0x1f;
            v40 = v41 + 0xdd7b17f80;
        }
        v42 = (v40 != 0) ? 0 : (v41 & 0xffffffffffffff00) | ((v39 & 0x3fffffff) == 0);
        v43 = v42 ^ 1;
    } else {
        v43 = 0;
    }
    uint64_t v44 = v1 - 0x78;
    *(uint64_t*)v44 = (uint64_t)v5;
    uint64_t v45 = v1 + 0x30;
    *(uint64_t*)v45 = v10;
    uint64_t v46 = v1 - 0xe0;
    *(uint64_t*)v46 = v25;
    uint64_t v47 = v1 - 0xf0;
    *(uint64_t*)v47 = v30;
    *(uint64_t*)(v1 - 0xa0) = v35;
    uint64_t v48 = v1 + 0x10;
    *(uint64_t*)v48 = (uint64_t)v6;
    if (v43 != 0) {
        uint64_t v49 = v1 - 0xa8;
        *(uint64_t*)v49 = v15;
        uint64_t v50 = v1 - 0xd0;
        *(uint64_t*)v50 = v38;
        uint64_t v51 = v1 - 0xb8;
        *(uint64_t*)v51 = v37;
        uint64_t v52 = v5[0x26];
        uint64_t v53 = time_Time_Sub(v8, v9, v4, v52, v5[0x27], v5[0x28], v52, v15, 0xdd7b17f80) /* arguments inferred */;
        int64_t v54 = (uint64_t)(((__int128)(int64_t)0x44b82fa09b5a52cc * (__int128)(int64_t)(v53)) >> 64);
        uint64_t v55 = (uint64_t)(v54 >> 28) - (uint64_t)((int64_t)v53 >> 63);
        uint128_t v56 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v7, xmm0=0, src=v55);
        uint128_t v57 = __x86_float_bits64_integer_bits64_from_signed__xmm1(mxcsr=v7, xmm1=0, src=v53 - v55 * 0x3b9aca00);
        uint128_t v58 = __x86_float_bits64_divide__xmm1(mxcsr=v7, xmm1=v57, src=(uint64_t)g_aa9fc8);
        uint128_t v59 = __x86_float_bits64_add__xmm1(mxcsr=v7, xmm1=v58, src=(uint64_t)v56);
        flags_t v60 = __x86_float_bits64_compare_unordered__flags(mxcsr=v7, xmm1=v59, src=(uint64_t)0);
        if (__x86_cond_b(v60)) {
            v61 = __flags_x86_logic_and64(*(uint64_t*)v49, *(uint64_t*)v49);
            v37 = *(uint64_t*)v51;
            v38 = (uint128_t)*(uint64_t*)v50;
        } else {
            uint128_t v62 = (uint128_t)g_aa9608;
            flags_t v63 = __x86_float_bits64_compare_unordered__flags(mxcsr=v7, xmm3=v62, src=(uint64_t)v59);
            if (__x86_cond_be(v63)) {
                v61 = __flags_x86_logic_and64(*(uint64_t*)v49, *(uint64_t*)v49);
                v37 = *(uint64_t*)v51;
                v38 = (uint128_t)*(uint64_t*)v50;
            } else {
                v38 = __x86_float_bits64_divide__xmm1(mxcsr=v7, xmm1=v59, src=(uint64_t)v62);
                v61 = __flags_x86_logic_and64(*(uint64_t*)v49, *(uint64_t*)v49);
                v37 = 2;
            }
        }
        v6 = *(uint64_t **)v48;
        v10 = *(uint64_t*)v45;
        v5 = *(uint64_t **)v44;
    } else {
        v61 = v16;
    }
    *(uint64_t*)(v1 - 0xd0) = v38;
    uint64_t v64 = v1 - 0xb8;
    *(uint64_t*)v64 = v37;
    if (!__x86_cond_e(v61)) {
        main___canvas__glow(v6, 0x8d6420, 0x1a) /* arguments inferred */;
        v37 = *(uint64_t*)v64;
        v6 = *(uint64_t **)v48;
        v10 = *(uint64_t*)v45;
        v5 = *(uint64_t **)v44;
    }
    uint64_t v65 = v6[1];
    uint64_t v66 = v1 - 0xb0;
    *(uint64_t*)v66 = v65;
    uint64_t v67 = v5[0x42];
    if (v67 != 0) {
        uint8_t v68;
        v37 = runtime_mapaccess2_faststr(&g_7cd660, v67, v5[0xb], v5[0xc], v65, v10, v67, &rbx=v68) /* arguments inferred */;
        v69 = v68 != 0 ? *(uint64_t*)v37 : 0;
    } else {
        v69 = 0;
    }
    uint64_t v70 = v1 - 0xd8;
    *(uint64_t*)v70 = v69;
    math_cos(v37) /* arguments inferred */;
    uint128_t v71 = __result_xmm0();
    uint64_t v72 = v1 - 0xe8;
    *(uint64_t*)v72 = v71;
    struct s_78a340_1 *v73 = (struct s_78a340_1 *)*(uint64_t*)v44;
    uint64_t v74 = v73->field_208;
    if (v74 != 0) {
        uint8_t v76;
        uint64_t v75 = runtime_mapaccess2_faststr(&g_7cd660, v74, v73->field_58, v73->field_60, &rbx=v76) /* arguments inferred */;
        v77 = v76 != 0 ? *(uint64_t*)v75 : 0;
        v73 = (struct s_78a340_1 *)*(uint64_t*)v44;
    } else {
        v77 = 0;
    }
    if (v77 == 0) v77 = v73->field_1e8;
    uint64_t v78 = v1 - 0xc8;
    *(uint64_t*)v78 = v77;
    uint128_t v79 = __x86_float_bits64_integer_bits64_from_signed__xmm2(mxcsr=v7, xmm2=0, src=*(uint64_t*)v66);
    uint128_t v80 = __x86_float_bits64_multiply__xmm2(mxcsr=v7, xmm2=v79, src=(uint64_t)g_aa9488);
    *(uint64_t*)v11 = v80;
    uint64_t v81;
    main___canvas__ellipse(*(uint64_t*)v48, 0x2e2a22, 0x28, &rsi=v81) /* arguments inferred */;
    flags_t v82 = __x86_float_bits64_compare_unordered__flags(mxcsr=v7, xmm4=0, src=(uint64_t)*(uint64_t*)v72);
    uint64_t v83 = main_drawSpineChar(*(uint64_t*)v48, *(uint64_t*)v78, *(uint64_t*)v70, *(uint64_t*)v64, (v81 & 0xffffffffffffff00) | (uint8_t)__x86_cond_a(v82)) /* arguments inferred */;
    struct s_78a340_2 *v84 = (struct s_78a340_2 *)*(uint64_t*)v44;
    if (v84->field_60 == 0) return v83;
    uint64_t v85 = v84->field_68;
    if ((int64_t)v85 > 0) {
        uint64_t v86 = strconv_FormatInt(v85, 0xa) /* arguments inferred */;
        v87 = runtime_concatstring3(v1 - 0x98, &g_7fc768, 6, v86) /* arguments inferred */;
        v84 = (struct s_78a340_2 *)*(uint64_t*)v44;
    } else {
        v87 = 0;
    }
    uint64_t v88 = v1 - 0x58;
    uint64_t v89 = v1 - 0x150;
    *(uint64_t*)v89 = v12;
    uint64_t v90 = sub_462e5a(v87) /* arguments inferred */;
    uint64_t v91 = *(uint64_t*)v89;
    uint64_t v93;
    uint64_t v92 = runtime_concatstring2(0, v84->field_58, v84->field_60, v90, &rbx=v93) /* arguments inferred */;
    *(uint64_t*)v88 = v92;
    *(uint64_t*)(v1 - 0x50) = v93;
    *(uint64_t*)(v1 - 0x48) = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v7, src=(uint64_t)*(uint64_t*)v46);
    *(uint64_t*)(v1 - 0x40) = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v7, src=(uint64_t)*(uint64_t*)v47) - 0x4e;
    struct s_78a340_3 *v94 = (struct s_78a340_3 *)*(uint64_t*)v45;
    uint64_t v95 = v94->field_8;
    uint64_t v96 = v94->field_10;
    uint64_t v97 = v95 + 1;
    uint64_t v98 = v94->field_0;
    if (v96 < v97) {
        uint64_t v99;
        v92 = runtime_growslice(&g_7ef1e0, v98, v95, v96, v97, &rbx=v95, &rcx=v99) /* arguments inferred */;
        v94 = (struct s_78a340_3 *)*(uint64_t*)v45;
        v94->field_10 = v99;
        if (g_193bc50 != 0) {
            runtime_gcWriteBarrier(v92) /* arguments inferred */;
        } else {
            v94->field_0 = v92;
        }
        v98 = v92;
    }
    v94->field_8 = v95 + 1;
    uint64_t v100 = v98 + ((v95 + v95 * 4) << 4);
    if (g_193bc50 != 0) {
        return runtime_typedmemmove(&g_7ef1e0, v100, v88, v100) /* arguments inferred */;
    }
    *(uint64_t*)v89 = v91;
    return sub_462e5a(v92, v98) /* arguments inferred */;
}
