// assumes: go_internal_amd64 at 6 calls with inferred arguments
void main___game__pebbles(uint64_t rax, uint64_t *rbx) {
    extern uint8_t g_193afc3;
    extern uint64_t g_aa9648, g_aa99e0, g_aa9b90, g_aa9f48, g_aa9688, g_aa9c38, g_aaa298, g_aa9a98, g_aa96c8, g_aa9bb8, g_aa9bd8, g_aa9838;
    uint128_t v20, v23, v25, v30, v72;
    flags_t v17;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint128_t v5 = xmm0;
    uint64_t *v6 = rbx;
    uint64_t v7 = mxcsr;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = (uint64_t)v6;
        *(uint64_t*)(v1 + 0x18) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_789180 + 8);
        v6 = *(uint64_t **)(unknown_rsp_789180 + 0x10);
        v5 = (uint128_t)*(uint64_t*)(unknown_rsp_789180 + 0x18);
        v1 = unknown_rsp_789180;
        v2 = unknown_r14_789180;
        v3 = unknown_rbp_789180;
        v7 = unknown_mxcsr_789180;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v8 = v1 + 8;
    *(uint64_t*)v8 = v4;
    uint64_t v9 = v1 + 0x18;
    *(uint64_t*)v9 = v5;
    uint64_t v10 = v1 + 0x10;
    *(uint64_t*)v10 = (uint64_t)v6;
    uint128_t v11 = (uint128_t)g_aa9648;
    uint128_t v12 = (uint128_t)g_aa99e0;
    uint128_t v13 = (uint128_t)g_aa9b90;
    uint8_t v14 = g_193afc3;
    flags_t v15 = __flags_x86_logic_and32((uint32_t)v14, (uint32_t)v14);
    if (v14 == 0) {
        math_Floor(v4, v6) /* arguments inferred */;
        uint32_t v16 = g_193afc3;
        v4 = *(uint64_t*)v8;
        v6 = *(uint64_t **)v10;
        v11 = (uint128_t)g_aa9648;
        v13 = (uint128_t)g_aa9b90;
        v12 = (uint128_t)g_aa99e0;
        v5 = (uint128_t)*(uint64_t*)v9;
        v17 = __flags_x86_logic_and32(v16, v16);
    } else {
        __opaque("instruction semantics are not implemented");
        v17 = v15;
    }
    uint64_t v18 = v1 - 0x20;
    *(uint64_t*)v18 = (uint64_t)unknown_xmm3_788c52;
    if (__x86_cond_e(v17)) {
        math_Floor(v4, v6) /* arguments inferred */;
        uint32_t v19 = g_193afc3;
        v4 = *(uint64_t*)v8;
        v6 = *(uint64_t **)v10;
        v11 = (uint128_t)g_aa9648;
        v20 = (uint128_t)*(uint64_t*)v18;
        v13 = (uint128_t)g_aa9b90;
        v12 = (uint128_t)g_aa99e0;
        v5 = (uint128_t)*(uint64_t*)v9;
        v17 = __flags_x86_logic_and32(v19, v19);
    } else {
        __opaque("instruction semantics are not implemented");
        v20 = unknown_xmm3_788c52;
    }
    uint64_t v21 = v1 - 0x28;
    *(uint64_t*)v21 = (uint64_t)unknown_xmm6_788ccc;
    if (__x86_cond_e(v17)) {
        math_Floor(v4, v6) /* arguments inferred */;
        uint32_t v22 = g_193afc3;
        v4 = *(uint64_t*)v8;
        v6 = *(uint64_t **)v10;
        v11 = (uint128_t)g_aa9648;
        v20 = (uint128_t)*(uint64_t*)v18;
        v13 = (uint128_t)g_aa9b90;
        v12 = (uint128_t)g_aa99e0;
        v23 = (uint128_t)*(uint64_t*)v21;
        v5 = (uint128_t)*(uint64_t*)v9;
        v17 = __flags_x86_logic_and32(v22, v22);
    } else {
        __opaque("instruction semantics are not implemented");
        v23 = unknown_xmm6_788ccc;
    }
    uint64_t v24 = v1 - 0x30;
    *(uint64_t*)v24 = (uint64_t)unknown_xmm7_788d52;
    if (__x86_cond_e(v17)) {
        math_Floor(v4, v6) /* arguments inferred */;
        v4 = *(uint64_t*)v8;
        v6 = *(uint64_t **)v10;
        v11 = (uint128_t)g_aa9648;
        v20 = (uint128_t)*(uint64_t*)v18;
        v13 = (uint128_t)g_aa9b90;
        v12 = (uint128_t)g_aa99e0;
        v23 = (uint128_t)*(uint64_t*)v21;
        v25 = (uint128_t)*(uint64_t*)v24;
        v5 = (uint128_t)*(uint64_t*)v9;
    } else {
        __opaque("instruction semantics are not implemented");
        v25 = unknown_xmm7_788d52;
    }
    uint64_t v26 = v1 - 0x38;
    *(uint64_t*)v26 = (uint64_t)unknown_xmm8_788dd6;
    uint128_t v27 = unknown_xmm8_788dd6;
    while (true) {
        flags_t v28 = __x86_float_bits64_compare_unordered__flags(mxcsr=v7, xmm6=v23, src=(uint64_t)v20);
        if (__x86_cond_b(v28)) break;
        uint64_t v29 = v1 - 0x10;
        *(uint64_t*)v29 = v20;
        v30 = v25;
        while (true) {
            flags_t v31 = __x86_float_bits64_compare_unordered__flags(mxcsr=v7, xmm8=v27, src=(uint64_t)v30);
            if (__x86_cond_b(v31)) break;
            uint64_t v32 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v7, src=(uint64_t)v20);
            uint64_t v33 = __x86_float_bits64_integer_bits64_to_signed_truncate__rsi(mxcsr=v7, src=(uint64_t)v30) * 0x27d4eb2f + v32 * 0x165667b1;
            uint32_t v34 = ((uint32_t)((int32_t)v33 >> 13) ^ v33) * 0x4bf19f61;
            uint32_t v35 = (uint32_t)((int32_t)v34 >> 16) ^ v34;
            uint128_t v36 = __x86_float_bits64_integer_bits64_from_signed__xmm9(mxcsr=v7, xmm9=0, src=(uint64_t)(v35 - (uint32_t)(((uint64_t)v35 * 0xd1b71759) >> 0x2d) * 0x2710));
            uint128_t v37 = (uint128_t)g_aa9f48;
            uint128_t v38 = __x86_float_bits64_divide__xmm9(mxcsr=v7, xmm9=v36, src=(uint64_t)v37);
            flags_t v39 = __x86_float_bits64_compare_unordered__flags(mxcsr=v7, xmm9=v38, src=(uint64_t)g_aa9688);
            if (!__x86_cond_a(v39)) {
                uint64_t v40 = v1 - 0x40;
                *(uint64_t*)v40 = v38;
                uint128_t v41 = __x86_float_bits64_multiply__xmm4(mxcsr=v7, xmm4=v13, src=(uint64_t)v20);
                uint32_t v42 = v33 + 0x24de144a;
                uint32_t v43 = (v42 ^ (uint32_t)((int32_t)v42 >> 13)) * 0x4bf19f61;
                uint32_t v44 = (uint32_t)((int32_t)v43 >> 16) ^ v43;
                uint32_t v45 = (((uint64_t)v44 * 0xd1b71759) >> 0x2d) * 0x2710;
                uint128_t v46 = __x86_float_bits64_integer_bits64_from_signed__xmm12(mxcsr=v7, xmm12=0, src=(uint64_t)(v44 - v45));
                uint128_t v47 = __x86_float_bits64_divide__xmm12(mxcsr=v7, xmm12=v46, src=(uint64_t)v37);
                uint128_t v48 = (uint128_t)g_aa9b90;
                uint128_t v49 = __x86_float_bits64_multiply__xmm12(mxcsr=v7, xmm12=v47, src=(uint64_t)v48);
                uint128_t v50 = __x86_float_bits64_add__xmm4(mxcsr=v7, xmm4=v41, src=(uint64_t)v49);
                uint128_t v51 = __x86_float_bits64_multiply__xmm13(mxcsr=v7, xmm13=v48, src=(uint64_t)v30);
                uint32_t v52 = v33 - 0x2e8ddcb0;
                uint32_t v53 = (v52 ^ (uint32_t)((int32_t)v52 >> 13)) * 0x4bf19f61;
                uint32_t v54 = (uint32_t)((int32_t)v53 >> 16) ^ v53;
                uint128_t v55 = __x86_float_bits64_integer_bits64_from_signed__xmm12(mxcsr=v7, xmm12=0, src=(uint64_t)(v54 - (uint32_t)(((uint64_t)v54 * 0xd1b71759) >> 0x2d) * 0x2710));
                uint128_t v56 = __x86_float_bits64_divide__xmm12(mxcsr=v7, xmm12=v55, src=(uint64_t)v37);
                uint128_t v57 = __x86_float_bits64_multiply__xmm12(mxcsr=v7, xmm12=v56, src=(uint64_t)g_aa9b90);
                uint128_t v58 = __x86_float_bits64_add__xmm13(mxcsr=v7, xmm13=v51, src=(uint64_t)v57);
                uint128_t v59 = __x86_float_bits64_subtract__xmm4(mxcsr=v7, xmm4=v50, src=*(uint64_t*)(v4 + 0xb8));
                uint128_t v60 = __x86_float_bits64_multiply__xmm4(mxcsr=v7, xmm4=v59, src=(uint64_t)v12);
                uint128_t v61 = __x86_float_bits64_integer_bits64_from_signed__xmm12(mxcsr=v7, xmm12=0, src=*v6);
                uint128_t v62 = __x86_float_bits64_multiply__xmm1(mxcsr=v7, xmm1=v11, src=(uint64_t)v61);
                uint128_t v63 = __x86_float_bits64_add__xmm4(mxcsr=v7, xmm4=v60, src=(uint64_t)v62);
                uint128_t v64 = __x86_float_bits64_subtract__xmm13(mxcsr=v7, xmm13=v58, src=*(uint64_t*)(v4 + 0xc8));
                uint128_t v65 = __x86_float_bits64_multiply__xmm13(mxcsr=v7, xmm13=v64, src=(uint64_t)v12);
                uint128_t v66 = __x86_float_bits64_integer_bits64_from_signed__xmm1(mxcsr=v7, xmm1=0, src=v6[1]);
                uint128_t v67 = __x86_float_bits64_multiply__xmm6(mxcsr=v7, xmm6=(uint128_t)g_aa9648, src=(uint64_t)v66);
                uint128_t v68 = __x86_float_bits64_add__xmm6(mxcsr=v7, xmm6=v67, src=(uint64_t)g_aa9c38);
                uint128_t v69 = __x86_float_bits64_add__xmm6(mxcsr=v7, xmm6=v68, src=(uint64_t)v65);
                flags_t v70 = __x86_float_bits64_compare_unordered__flags(mxcsr=v7, xmm0=v5, src=(uint64_t)v69);
                if (__x86_cond_a(v70)) {
                    v11 = (uint128_t)g_aa9648;
                    v13 = (uint128_t)g_aa9b90;
                    v23 = (uint128_t)*(uint64_t*)v21;
                } else {
                    flags_t v71 = __x86_float_bits64_compare_unordered__flags(mxcsr=v7, xmm13=(uint128_t)g_aaa298, src=(uint64_t)v63);
                    if (__x86_cond_a(v71)) {
                        v11 = (uint128_t)g_aa9648;
                        v13 = (uint128_t)g_aa9b90;
                        v23 = (uint128_t)*(uint64_t*)v21;
                    } else {
                        v72 = (uint128_t)g_aa9a98;
                        uint128_t v73 = __x86_float_bits64_add__xmm12(mxcsr=v7, xmm12=v61, src=(uint64_t)v72);
                        flags_t v74 = __x86_float_bits64_compare_unordered__flags(mxcsr=v7, xmm4=v63, src=(uint64_t)v73);
                        if (__x86_cond_a(v74)) {
                            v11 = (uint128_t)g_aa9648;
                            v13 = (uint128_t)g_aa9b90;
                            v23 = (uint128_t)*(uint64_t*)v21;
                        } else {
                            uint128_t v75 = __x86_float_bits64_add__xmm1(mxcsr=v7, xmm1=v66, src=(uint64_t)v72);
                            flags_t v76 = __x86_float_bits64_compare_unordered__flags(mxcsr=v7, xmm6=v69, src=(uint64_t)v75);
                            if (__x86_cond_be(v76)) {
                                uint64_t v77 = v1 - 0x18;
                                *(uint64_t*)v77 = v30;
                                uint32_t v78 = v33 + 0x599a2c8e;
                                uint32_t v79 = (v78 ^ (uint32_t)((int32_t)v78 >> 13)) * 0x4bf19f61;
                                uint32_t v80 = (uint32_t)((int32_t)v79 >> 16) ^ v79;
                                uint128_t v81 = __x86_float_bits64_integer_bits64_from_signed__xmm3(mxcsr=v7, xmm3=0, src=(uint64_t)(v80 - (uint32_t)(((uint64_t)v80 * 0xd1b71759) >> 0x2d) * 0x2710));
                                uint128_t v82 = __x86_float_bits64_divide__xmm3(mxcsr=v7, xmm3=v81, src=(uint64_t)v37);
                                flags_t v83 = __x86_float_bits64_compare_unordered__flags(mxcsr=v7, xmm3=v82, src=(uint64_t)g_aa96c8);
                                uint64_t v84 = (uint64_t)(uint32_t)(__x86_cond_a(v83) ? 0x6b6558 : 0x6a7566);
                                uint128_t v85 = __x86_float_bits64_multiply__xmm3(mxcsr=v7, xmm3=(uint128_t)*(uint64_t*)v40, src=(uint64_t)g_aa9bb8);
                                uint128_t v86 = __x86_float_bits64_add__xmm3(mxcsr=v7, xmm3=v85, src=(uint64_t)g_aa9bd8);
                                uint64_t v87 = __x86_float_bits64_integer_bits32_to_signed_truncate__rcx(mxcsr=v7, src=(uint64_t)v86);
                                main___canvas__disc(v6, v84, v87, 0x6b6558, v84, v33, v45) /* arguments inferred */;
                                v4 = *(uint64_t*)v8;
                                v6 = *(uint64_t **)v10;
                                v5 = (uint128_t)*(uint64_t*)v9;
                                v11 = (uint128_t)g_aa9648;
                                v25 = (uint128_t)*(uint64_t*)v24;
                                v20 = (uint128_t)*(uint64_t*)v29;
                                v13 = (uint128_t)g_aa9b90;
                                v12 = (uint128_t)g_aa99e0;
                                v23 = (uint128_t)*(uint64_t*)v21;
                                v30 = (uint128_t)*(uint64_t*)v77;
                                v27 = (uint128_t)*(uint64_t*)v26;
                            } else {
                                v11 = (uint128_t)g_aa9648;
                                v13 = (uint128_t)g_aa9b90;
                                v23 = (uint128_t)*(uint64_t*)v21;
                            }
                        }
                    }
                }
            }
            v30 = __x86_float_bits64_add__xmm7(mxcsr=v7, xmm7=v30, src=(uint64_t)g_aa9838);
        }
        v20 = __x86_float_bits64_add__xmm3(mxcsr=v7, xmm3=v20, src=(uint64_t)g_aa9838);
    }
}
