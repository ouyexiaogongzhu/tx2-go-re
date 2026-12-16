struct s_77c0e0_1 {
    uint64_t field_0;
    uint8_t pad_8[0x30];
    uint64_t field_38;
    uint64_t field_40;
};
struct s_77c0e0_2 {
    uint32_t field_0;
    uint8_t pad_4[4];
    uint64_t field_8;
    uint64_t field_10;
    uint8_t pad_18[8];
    uint64_t field_20;
    uint8_t pad_28[0x40];
    uint8_t field_68;
};
struct s_77c0e0_3 {
    uint64_t field_0;
    uint8_t pad_8[0x30];
    uint64_t field_38;
    uint64_t field_40;
};
struct s_77c0e0_4 {
    uint8_t pad_0[0x204];
    uint32_t field_204;
    uint64_t field_208;
};
// assumes: go_internal_amd64 at 17 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main___app__livePickFight(uint64_t rax) {
    extern uint64_t g_aa9fc8, g_aa99e0, g_aa9648, g_aa9c38, g_aa9b60, g_aa9c18, g_aa9d28;
    uint64_t v6, v18;
    uint128_t v44;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = mxcsr;
    while (true) {
        v6 = v1 - 0x140;
        if (v6 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_77c68d + 8);
        v1 = unknown_rsp_77c68d;
        v2 = unknown_r14_77c68d;
        v3 = unknown_rbp_77c68d;
        v5 = unknown_mxcsr_77c68d;
    }
    uint64_t v7 = v1 - 8;
    *(uint64_t*)v7 = v3;
    uint64_t v8 = v1 + 8;
    *(uint64_t*)v8 = v4;
    uint64_t v9 = v1 - 0x108;
    uint64_t v10 = v1 - 0x128;
    uint64_t v11 = v1 - 0x1d0;
    uint64_t v12 = *(uint64_t*)(*(uint64_t*)v4 + 0xe0);
    *(uint64_t*)v11 = v7;
    sub_462aeb(v4, v12) /* arguments inferred */;
    uint64_t v13 = *(uint64_t*)v11;
    runtime_mapiterinit(&g_7cdc00) /* arguments inferred */;
    struct s_77c0e0_1 *v14 = (struct s_77c0e0_1 *)*(uint64_t*)v8;
    uint128_t v15 = (uint128_t)g_aa9fc8;
    uint32_t v16 = 0;
    while (*(uint64_t*)v9 != 0) {
        struct s_77c0e0_2 *v17 = (struct s_77c0e0_2 *)*(uint64_t*)(*(uint64_t*)(v1 - 0x100));
        v18 = v17->field_8;
        if (v18 == 0x5a || v18 == 0x2b) {
            if (v17->field_68 != 0) {
                v18 = v14->field_0;
                uint128_t v19 = __x86_float_bits64_subtract__xmm1(mxcsr=v5, xmm1=(uint128_t)v17->field_10, src=*(uint64_t*)(v18 + 0xb8));
                uint128_t v20 = (uint128_t)g_aa99e0;
                uint128_t v21 = __x86_float_bits64_multiply__xmm1(mxcsr=v5, xmm1=v19, src=(uint64_t)v20);
                uint128_t v22 = __x86_float_bits64_integer_bits64_from_signed__xmm4(mxcsr=v5, xmm4=0, src=v14->field_38);
                uint128_t v23 = __x86_float_bits64_multiply__xmm5(mxcsr=v5, xmm5=(uint128_t)g_aa9648, src=(uint64_t)v22);
                uint128_t v24 = __x86_float_bits64_add__xmm1(mxcsr=v5, xmm1=v21, src=(uint64_t)v23);
                uint128_t v25 = __x86_float_bits64_subtract__xmm2(mxcsr=v5, xmm2=(uint128_t)v17->field_20, src=*(uint64_t*)(v18 + 0xc8));
                uint128_t v26 = __x86_float_bits64_multiply__xmm2(mxcsr=v5, xmm2=v25, src=(uint64_t)v20);
                uint128_t v27 = __x86_float_bits64_integer_bits64_from_signed__xmm6(mxcsr=v5, xmm6=0, src=v14->field_40);
                uint128_t v28 = __x86_float_bits64_multiply__xmm7(mxcsr=v5, xmm7=(uint128_t)g_aa9648, src=(uint64_t)v27);
                uint128_t v29 = __x86_float_bits64_add__xmm8(mxcsr=v5, xmm8=(uint128_t)g_aa9c38, src=(uint64_t)v28);
                uint128_t v30 = __x86_float_bits64_add__xmm2(mxcsr=v5, xmm2=v26, src=(uint64_t)v29);
                uint128_t v31 = (uint128_t)g_aa9b60;
                flags_t v32 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm8=v31, src=(uint64_t)v24);
                if (!__x86_cond_a(v32)) {
                    uint128_t v33 = __x86_float_bits64_subtract__xmm4(mxcsr=v5, xmm4=v22, src=(uint64_t)v31);
                    flags_t v34 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm1=v24, src=(uint64_t)v33);
                    if (!__x86_cond_a(v34)) {
                        flags_t v35 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm4=(uint128_t)g_aa9c18, src=(uint64_t)v30);
                        if (!__x86_cond_a(v35)) {
                            uint128_t v36 = __x86_float_bits64_subtract__xmm6(mxcsr=v5, xmm6=v27, src=(uint64_t)g_aa9d28);
                            flags_t v37 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm2=v30, src=(uint64_t)v36);
                            if (!__x86_cond_a(v37)) {
                                uint128_t v38 = __x86_float_bits64_subtract__xmm1(mxcsr=v5, xmm1=v24, src=(uint64_t)v23);
                                uint128_t v39 = __x86_float_bits64_multiply__xmm1(mxcsr=v5, xmm1=v38, src=(uint64_t)v38);
                                uint128_t v40 = __x86_float_bits64_subtract__xmm2(mxcsr=v5, xmm2=v30, src=(uint64_t)v28);
                                uint128_t v41 = __x86_float_bits64_multiply__xmm2(mxcsr=v5, xmm2=v40, src=(uint64_t)v40);
                                uint128_t v42 = __x86_float_bits64_add__xmm2(mxcsr=v5, xmm2=v41, src=(uint64_t)v39);
                                flags_t v43 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm1=0, src=(uint64_t)v42);
                                if (__x86_cond_ae(v43)) {
                                    v44 = 0;
                                } else {
                                    v18 = 0;
                                    v44 = v42;
                                    while ((int64_t)v18 < 0x18) {
                                        v18 = v18 + 1;
                                        uint128_t v45 = __x86_float_bits64_divide__xmm5(mxcsr=v5, xmm5=v42, src=(uint64_t)v44);
                                        uint128_t v46 = __x86_float_bits64_add__xmm2(mxcsr=v5, xmm2=v44, src=(uint64_t)v45);
                                        v44 = __x86_float_bits64_multiply__xmm2(mxcsr=v5, xmm2=v46, src=(uint64_t)g_aa9648);
                                    }
                                }
                                flags_t v47 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm0=v15, src=(uint64_t)v44);
                                if (__x86_cond_be(v47)) {
                                    v44 = v15;
                                } else {
                                    v16 = v17->field_0;
                                }
                                v15 = v44;
                            }
                        }
                    }
                }
            }
        }
        uint64_t v48 = v1 - 0x158;
        *(uint64_t*)v48 = v15;
        uint64_t v49 = v1 - 0x19c;
        *(uint32_t*)v49 = v16;
        runtime_mapiternext(v9, v18, v17) /* arguments inferred */;
        v14 = (struct s_77c0e0_1 *)*(uint64_t*)v8;
        v15 = (uint128_t)*(uint64_t*)v48;
        v16 = *(uint32_t*)v49;
    }
    uint32_t v50 = v16;
    if (v50 == 0) return;
    uint64_t v51 = v1 - 0x1a0;
    *(uint32_t*)v51 = v50;
    uint64_t *v52 = *(uint64_t **)runtime_mapaccess1_fast32(&g_7cdc00, *(uint64_t*)(v14->field_0 + 0xe0), v50) /* arguments inferred */;
    uint64_t v53 = v1 - 0x118;
    *(uint64_t*)v53 = (uint64_t)v52;
    struct s_77c0e0_3 *v54 = (struct s_77c0e0_3 *)*(uint64_t*)v8;
    uint64_t v55 = v54->field_0;
    uint64_t v56 = v1 - 0x178;
    uint128_t v57 = (uint128_t)v52[2];
    uint128_t v58 = (uint128_t)v52[4];
    *(uint64_t*)v56 = v54->field_38;
    uint64_t v59 = v1 - 0x160;
    *(uint64_t*)v59 = v54->field_40;
    uint128_t v60 = __x86_float_bits64_subtract__xmm0(mxcsr=v5, xmm0=v57, src=*(uint64_t*)(v55 + 0xb8));
    *(uint64_t*)v6 = v60;
    uint128_t v61 = __x86_float_bits64_subtract__xmm1(mxcsr=v5, xmm1=v58, src=*(uint64_t*)(v55 + 0xc8));
    uint64_t v62 = v1 - 0x148;
    *(uint64_t*)v62 = v61;
    uint64_t v64;
    uint64_t v63 = strconv_FormatInt(*(uint32_t*)v51, 0xa, &rbx=v64) /* arguments inferred */;
    uint64_t v65 = v1 - 0x120;
    *(uint64_t*)v65 = v63;
    uint64_t v66 = v1 - 0x180;
    *(uint64_t*)v66 = v64;
    uint128_t v67 = __x86_float_bits64_multiply__xmm0(mxcsr=v5, xmm0=(uint128_t)*(uint64_t*)v6, src=(uint64_t)g_aa99e0);
    uint128_t v68 = __x86_float_bits64_integer_bits64_from_signed__xmm2(mxcsr=v5, xmm2=0, src=*(uint64_t*)v56);
    uint128_t v69 = __x86_float_bits64_multiply__xmm2(mxcsr=v5, xmm2=v68, src=(uint64_t)g_aa9648);
    uint128_t v70 = __x86_float_bits64_add__xmm0(mxcsr=v5, xmm0=v67, src=(uint64_t)v69);
    uint64_t v71 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v5, src=(uint64_t)v70);
    uint64_t v72 = v1 - 0x168;
    *(uint64_t*)v72 = v71;
    uint64_t v74;
    uint64_t v73 = strconv_FormatInt(v71, 0xa, &rbx=v74) /* arguments inferred */;
    *(uint64_t*)v10 = v73;
    uint64_t v75 = v1 - 0x188;
    *(uint64_t*)v75 = v74;
    uint128_t v76 = __x86_float_bits64_multiply__xmm0(mxcsr=v5, xmm0=(uint128_t)*(uint64_t*)v62, src=(uint64_t)g_aa99e0);
    uint128_t v77 = __x86_float_bits64_integer_bits64_from_signed__xmm1(mxcsr=v5, xmm1=0, src=*(uint64_t*)v59);
    uint128_t v78 = __x86_float_bits64_multiply__xmm2(mxcsr=v5, xmm2=(uint128_t)g_aa9648, src=(uint64_t)v77);
    uint128_t v79 = __x86_float_bits64_add__xmm2(mxcsr=v5, xmm2=v78, src=(uint64_t)g_aa9c38);
    uint128_t v80 = __x86_float_bits64_add__xmm0(mxcsr=v5, xmm0=v76, src=(uint64_t)v79);
    uint64_t v81 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v5, src=(uint64_t)v80);
    uint64_t v82 = v1 - 0x170;
    *(uint64_t*)v82 = v81;
    uint64_t v84;
    uint64_t v83 = strconv_FormatInt(v81, 0xa, &rbx=v84) /* arguments inferred */;
    uint64_t v85 = v1 - 0x130;
    *(uint64_t*)v85 = v83;
    uint64_t v86 = v1 - 0x190;
    *(uint64_t*)v86 = v84;
    uint64_t v88;
    uint64_t v87 = strconv_FormatInt(*(uint64_t*)(*(uint64_t*)v53 + 0x30), 0xa, &rbx=v88) /* arguments inferred */;
    uint64_t v89 = v1 - 0x138;
    *(uint64_t*)v89 = v87;
    uint64_t v90 = v1 - 0x198;
    *(uint64_t*)v90 = v88;
    uint64_t v91 = strconv_FormatInt(*(uint64_t*)(*(uint64_t*)v53 + 0x38), 0xa) /* arguments inferred */;
    uint64_t v92 = v1 - 0xa8;
    *(uint64_t*)v11 = v13;
    uint64_t v94;
    uint64_t v93 = sub_462ad4(v91, &rbx=v94) /* arguments inferred */;
    *(uint64_t*)v92 = (uint64_t)&g_809062;
    *(uint64_t*)(v1 - 0xa0) = 0x15;
    *(uint64_t*)(v1 - 0x98) = *(uint64_t*)v65;
    *(uint64_t*)(v1 - 0x90) = *(uint64_t*)v66;
    *(uint64_t*)(v1 - 0x88) = (uint64_t)&g_7fb73d;
    *(uint64_t*)(v1 - 0x80) = 5;
    *(uint64_t*)(v1 - 0x78) = *(uint64_t*)v10;
    *(uint64_t*)(v1 - 0x70) = *(uint64_t*)v75;
    *(uint64_t*)(v1 - 0x68) = (uint64_t)&g_7fab6d;
    *(uint64_t*)(v1 - 0x60) = 1;
    *(uint64_t*)(v1 - 0x58) = *(uint64_t*)v85;
    *(uint64_t*)(v1 - 0x50) = *(uint64_t*)v86;
    *(uint64_t*)(v1 - 0x48) = (uint64_t)&g_7fb747;
    *(uint64_t*)(v1 - 0x40) = 5;
    *(uint64_t*)(v1 - 0x38) = *(uint64_t*)v89;
    *(uint64_t*)(v1 - 0x30) = *(uint64_t*)v90;
    *(uint64_t*)(v1 - 0x28) = (uint64_t)&g_7fab70;
    *(uint64_t*)(v1 - 0x20) = 1;
    *(uint64_t*)(v1 - 0x18) = v93;
    *(uint64_t*)(v1 - 0x10) = v94;
    uint64_t v96;
    uint64_t v95 = runtime_concatstrings(0, v92, 0xa, 0xa, &rbx=v96) /* arguments inferred */;
    uint64_t v97 = v1 - 0x110;
    *(uint64_t*)v97 = v95;
    uint64_t v98 = v1 - 0x150;
    *(uint64_t*)v98 = v96;
    runtime_printlock(v95) /* arguments inferred */;
    uint64_t v99 = runtime_printstring(*(uint64_t*)v97, *(uint64_t*)v98) /* arguments inferred */;
    uint64_t v100 = runtime_printnl(v99) /* arguments inferred */;
    runtime_printunlock(v100) /* arguments inferred */;
    struct s_77c0e0_4 *v101 = (struct s_77c0e0_4 *)*(uint64_t*)v8;
    uint64_t v102 = *(uint64_t*)(*(uint64_t*)v53 + 0x30);
    v101->field_204 = *(uint32_t*)v51;
    v101->field_208 = v102;
    main___app__onClick(v101, *(uint64_t*)v72, *(uint64_t*)v82) /* arguments inferred */;
}
