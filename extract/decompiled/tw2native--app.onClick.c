struct s_77c6a0_1 {
    uint8_t pad_0[0x20];
    struct s_77c6a0_2 *field_20;
    uint64_t field_28;
};
struct s_77c6a0_2 {
    uint32_t field_0;
    uint8_t field_4;
};
struct s_77c6a0_3 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_77c6a0_4 {
    uint64_t field_0;
    uint8_t pad_8[0x30];
    uint64_t field_38;
    uint64_t field_40;
};
struct s_77c6a0_5 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
// assumes: go_internal_amd64 at 13 calls with inferred arguments
uint64_t main___app__onClick(uint64_t *rax, uint64_t rbx, uint64_t rcx) {
    extern uint32_t g_193bc50;
    extern uint64_t g_18e3cf8, g_aa9648, g_aa99e0, g_aa9c38;
    uint64_t v8, v60, v61, v66;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t *v4 = rax;
    uint64_t v5 = rbx;
    uint64_t v6 = rcx;
    uint64_t v7 = mxcsr;
    while (true) {
        v8 = v1 - 0x50;
        if (v8 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = (uint64_t)v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t **)(unknown_rsp_77cab9 + 8);
        v5 = *(uint64_t*)(unknown_rsp_77cab9 + 0x10);
        v6 = *(uint64_t*)(unknown_rsp_77cab9 + 0x18);
        v1 = unknown_rsp_77cab9;
        v2 = unknown_r14_77cab9;
        v3 = unknown_rbp_77cab9;
        v7 = unknown_mxcsr_77cab9;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t *v9 = v4 + 0x13 /* 0x98 bytes */;
    uint64_t v10 = *v9 - 1;
    while ((int64_t)v10 >= 0) {
        uint64_t v11 = v4[0x12];
        if (v10 >= *v9) {
            runtime_panicIndex(v10, v5, *v9, *v9, v11) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v12 = v11 + ((v10 + v10 * 2) << 4);
        uint64_t v13 = v1 - 0x38;
        *(uint128_t*)v13 = *(uint128_t*)v12;
        uint64_t v14 = v1 - 0x28;
        *(uint128_t*)v14 = *(uint128_t*)(v12 + 0x10);
        uint64_t v15 = v1 - 0x18;
        *(uint128_t*)v15 = *(uint128_t*)(v12 + 0x20);
        if ((int64_t)v5 >= (int64_t)*(uint64_t*)v14 && (int64_t)v5 < (int64_t)(*(uint64_t*)v14 + *(uint64_t*)v15)) {
            uint64_t v16 = *(uint64_t*)(v1 - 0x20);
            if ((int64_t)v6 >= (int64_t)v16) {
                uint64_t v17 = *(uint64_t*)(v1 - 0x10);
                uint64_t v18 = v16 + v17;
                if ((int64_t)v6 < (int64_t)v18) {
                    return main___app__onHit(v4, *(uint64_t*)v13, *(uint64_t*)(v1 - 0x30), v17, v18, v12 + 0x10) /* arguments inferred */;
                }
            }
        }
        v10 = v10 - 1;
    }
    struct s_77c6a0_1 *v19 = (struct s_77c6a0_1 *)*v4;
    struct s_77c6a0_2 *v20 = v19->field_20;
    if (v19->field_28 != 5 || v20->field_0 != 0x6c726f77 || v20->field_4 != 0x64) return;
    uint64_t v21 = v1 + 0x18;
    *(uint64_t*)v21 = v6;
    uint64_t v22 = v1 + 8;
    *(uint64_t*)v22 = (uint64_t)v4;
    uint64_t v23 = v1 + 0x10;
    *(uint64_t*)v23 = v5;
    uint64_t v24 = main___app__pickEnt(v4, v5, v6) /* arguments inferred */;
    uint32_t v25 = v24;
    if (v25 == 0) {
        struct s_77c6a0_4 *v26 = (struct s_77c6a0_4 *)*(uint64_t*)v22;
        uint64_t v27 = v26->field_0;
        uint128_t v28 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v7, xmm0=0, src=*(uint64_t*)v23);
        uint128_t v29 = __x86_float_bits64_integer_bits64_from_signed__xmm1(mxcsr=v7, xmm1=0, src=*(uint64_t*)v21);
        uint64_t v30 = v26->field_38;
        uint128_t v31 = __x86_float_bits64_integer_bits64_from_signed__xmm2(mxcsr=v7, xmm2=0, src=v30);
        uint128_t v32 = (uint128_t)g_aa9648;
        uint128_t v33 = __x86_float_bits64_multiply__xmm2(mxcsr=v7, xmm2=v31, src=(uint64_t)v32);
        uint128_t v34 = __x86_float_bits64_subtract__xmm0(mxcsr=v7, xmm0=v28, src=(uint64_t)v33);
        uint128_t v35 = (uint128_t)g_aa99e0;
        uint128_t v36 = __x86_float_bits64_divide__xmm0(mxcsr=v7, xmm0=v34, src=(uint64_t)v35);
        uint128_t v37 = __x86_float_bits64_add__xmm0(mxcsr=v7, xmm0=v36, src=*(uint64_t*)(v27 + 0xb8));
        uint64_t v38 = v1 - 0x88;
        uint64_t v39 = v26->field_40;
        *(uint64_t*)v38 = v37;
        uint128_t v40 = __x86_float_bits64_integer_bits64_from_signed__xmm4(mxcsr=v7, xmm4=0, src=v39);
        uint128_t v41 = __x86_float_bits64_multiply__xmm4(mxcsr=v7, xmm4=v40, src=(uint64_t)v32);
        uint128_t v42 = __x86_float_bits64_add__xmm3(mxcsr=v7, xmm3=(uint128_t)g_aa9c38, src=(uint64_t)v41);
        uint128_t v43 = __x86_float_bits64_subtract__xmm1(mxcsr=v7, xmm1=v29, src=(uint64_t)v42);
        uint128_t v44 = __x86_float_bits64_divide__xmm1(mxcsr=v7, xmm1=v43, src=(uint64_t)v35);
        uint128_t v45 = __x86_float_bits64_add__xmm1(mxcsr=v7, xmm1=v44, src=*(uint64_t*)(v27 + 0xc8));
        uint64_t v46 = v1 - 0x98;
        *(uint64_t*)v46 = v45;
        struct s_77c6a0_5 *v47 = (struct s_77c6a0_5 *)runtime_newobject(&g_7ddac0, v30, v26) /* arguments inferred */;
        v47->field_0 = *(uint64_t*)v38;
        v47->field_8 = 0;
        v47->field_10 = *(uint64_t*)v46;
        uint64_t *v48 = *(uint64_t **)v22;
        uint64_t *v49 = *(uint64_t **)v48;
        if (g_193bc50 != 0) {
            runtime_gcWriteBarrier(v47) /* arguments inferred */;
        } else {
            v49[0x1f] = (uint64_t)v47;
        }
        *(uint32_t*)(*v48 + 0xf0) = 0;
        *(uint8_t*)(*v48 + 0x27a) = 0;
        return;
    }
    uint64_t v50 = *(uint64_t*)v22;
    *(uint32_t*)(*(uint64_t*)v50 + 0xf0) = v25;
    uint64_t *v51 = *(uint64_t **)v50;
    if (g_193bc50 != 0) {
        v24 = runtime_gcWriteBarrierSI(v24) /* arguments inferred */;
        v50 = unknown_rdx_77c82b;
    } else {
        v51[0x1f] = 0;
    }
    *(uint8_t*)(*(uint64_t*)v50 + 0x27a) = 0;
    uint64_t v52 = runtime_mapaccess1_fast32(&g_7cdc00, *(uint64_t*)(*(uint64_t*)v50 + 0xe0), (uint32_t)v24) /* arguments inferred */;
    uint64_t *v53 = *(uint64_t **)v52;
    if (v53 == 0) return v52;
    uint64_t v54 = v53[0xb];
    uint64_t v55 = v53[0xa];
    if (v54 != 0) {
        uint64_t v56 = v1 - 0x80;
        *(uint64_t*)v56 = v54;
        *(uint64_t*)v8 = v55;
        uint64_t v57 = v1 - 0x48;
        *(uint64_t*)v57 = (uint64_t)v53;
        uint8_t v59;
        struct s_77c6a0_3 *v58 = (struct s_77c6a0_3 *)runtime_mapaccess2_faststr(&g_7cd900, g_18e3cf8, v55, v54, &rbx=v59) /* arguments inferred */;
        v60 = v58->field_0;
        v61 = v58->field_8;
        if (v59 == 0) {
            v53 = *(uint64_t **)v57;
            v61 = *(uint64_t*)v56;
            v60 = *(uint64_t*)v8;
        } else {
            v53 = *(uint64_t **)v57;
        }
    } else {
        v60 = (uint64_t)&g_7fc672;
        v61 = 6;
    }
    uint64_t v62 = v53[0xc];
    if ((int64_t)v62 > 0) {
        uint64_t v63 = v1 - 0x90;
        *(uint64_t*)v63 = v61;
        uint64_t v64 = v1 - 0x58;
        *(uint64_t*)v64 = v60;
        uint64_t v65 = strconv_FormatInt(v62, 0xa) /* arguments inferred */;
        v66 = runtime_concatstring3(v1 - 0x78, &g_7fc768, 6, v65) /* arguments inferred */;
        v61 = *(uint64_t*)v63;
        v60 = *(uint64_t*)v64;
    } else {
        v66 = 0;
    }
    uint64_t v67 = v1 - 0x40;
    *(uint64_t*)v67 = *(uint64_t*)(*(uint64_t*)v22);
    uint64_t v68 = runtime_concatstring3(0, &g_7fcf40, 7, v60, v61, v66) /* arguments inferred */;
    return main___game__logf(*(uint64_t*)v67, v68) /* arguments inferred */;
}
