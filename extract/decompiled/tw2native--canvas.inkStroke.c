// assumes: go_internal_amd64 at 11 calls with inferred arguments
uint64_t main___canvas__inkStroke(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi) {
    extern uint64_t g_aa9878, g_aa9838, g_aa97c0, g_aa94f0;
    uint64_t v12, v27, v41, v49, v51;
    uint128_t v43;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rcx;
    uint64_t v6 = mxcsr;
    uint128_t v7 = xmm0;
    uint128_t v8 = xmm1;
    uint64_t v9 = rsi;
    uint64_t v10 = rax;
    uint64_t v11 = rdi;
    while (true) {
        v12 = v1 - 0x58;
        if (v12 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v10;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v5;
        *(uint64_t*)(v1 + 0x20) = v11;
        *(uint64_t*)(v1 + 0x28) = v7;
        *(uint32_t*)(v1 + 0x30) = v9;
        *(uint64_t*)(v1 + 0x38) = v8;
        runtime_morestack_noctxt(/* unknown arguments */);
        v10 = *(uint64_t*)(unknown_rsp_78522e + 8);
        v4 = *(uint64_t*)(unknown_rsp_78522e + 0x10);
        v5 = *(uint64_t*)(unknown_rsp_78522e + 0x18);
        v11 = *(uint64_t*)(unknown_rsp_78522e + 0x20);
        v7 = (uint128_t)*(uint64_t*)(unknown_rsp_78522e + 0x28);
        v9 = *(uint32_t*)(unknown_rsp_78522e + 0x30);
        v8 = (uint128_t)*(uint64_t*)(unknown_rsp_78522e + 0x38);
        v1 = unknown_rsp_78522e;
        v2 = unknown_r14_78522e;
        v3 = unknown_rbp_78522e;
        v6 = unknown_mxcsr_78522e;
    }
    uint64_t v13 = v1 - 0xd8;
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v14 = v1 + 0x10;
    *(uint64_t*)v14 = v4;
    if ((int64_t)v5 < 2) return;
    flags_t v15 = __x86_float_bits64_compare_unordered__flags(mxcsr=v6, xmm2=0, src=(uint64_t)v7);
    if (__x86_cond_ae(v15)) return;
    *(uint64_t*)(v1 + 0x28) = v7;
    uint64_t v16 = v1 + 0x18;
    *(uint64_t*)v16 = v5;
    *(uint64_t*)v14 = v4;
    *(uint64_t*)(v1 - 0x20) = v8;
    uint64_t v17 = v1 - 0x9c;
    *(uint32_t*)v17 = v9;
    uint64_t v18 = v1 - 0x10;
    *(uint64_t*)v18 = v10;
    uint64_t v19 = v5 - 1;
    uint64_t v20 = v1 - 0x88;
    *(uint64_t*)v20 = v19;
    uint64_t v21 = runtime_makeslice(&g_7c2200, v19, v19, v11, v9) /* arguments inferred */;
    uint64_t v22 = v1 - 0x18;
    *(uint64_t*)v22 = v21;
    uint64_t v23 = *(uint64_t*)v14;
    uint64_t v24 = *(uint64_t*)v16;
    uint64_t v25 = 0;
    uint128_t v26 = 0;
    while (true) {
        v27 = v1 - 0x98;
        *(uint64_t*)v27 = v26;
        uint64_t v28 = v25 + 1;
        if ((int64_t)v24 <= (int64_t)v28) break;
        if (v24 <= v28) {
            runtime_panicIndex(v28, v28, v24) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v29 = v1 - 0x60;
        *(uint64_t*)v29 = v25;
        uint64_t v30 = v1 - 0x28;
        *(uint64_t*)v30 = v28;
        uint64_t v31 = v23 + (v28 << 4);
        uint64_t v32 = v25 << 4;
        uint64_t v33 = v23 + v32;
        uint128_t v34 = __x86_float_bits64_subtract__xmm0(mxcsr=v6, xmm0=(uint128_t)*(uint64_t*)v31, src=*(uint64_t*)(v33));
        uint128_t v35 = __x86_float_bits64_subtract__xmm1(mxcsr=v6, xmm1=(uint128_t)*(uint64_t*)(v31 + 8), src=*(uint64_t*)(v23 + v32 + 8));
        *(uint64_t*)v13 = v34;
        *(uint64_t*)(v1 - 0xd0) = v35;
        math_archHypot(v21, v28 << 4, v32, v33, v24) /* arguments inferred */;
        uint64_t v36 = *(uint64_t*)(v1 - 0xc8);
        if (*(uint64_t*)v29 >= *(uint64_t*)v20) {
            runtime_panicIndex(*(uint64_t*)v29) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        v21 = *(uint64_t*)v22;
        *(uint64_t*)(v21 + *(uint64_t*)v29 * 8) = v36;
        v26 = __x86_float_bits64_add__xmm0(mxcsr=v6, xmm0=(uint128_t)v36, src=(uint64_t)*(uint64_t*)v27);
        v23 = *(uint64_t*)v14;
        v24 = *(uint64_t*)v16;
        v25 = *(uint64_t*)v30;
    }
    flags_t v37 = __x86_float_bits64_compare_unordered__flags(mxcsr=v6, xmm1=0, src=(uint64_t)v26);
    if (__x86_cond_ae(v37)) return v21;
    uint64_t v38 = *(uint64_t*)v20;
    uint64_t v39 = 0;
    uint128_t v40 = 0;
    while (true) {
        v41 = v39 + 1;
        if ((int64_t)v24 <= (int64_t)v41) break;
        if (v39 >= v38) {
            runtime_panicIndex(v39, v39, v38, v41, v24) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v42 = *(uint64_t*)(v21 + v39 * 8);
        v43 = (uint128_t)v42;
        flags_t v44 = __x86_float_bits64_compare_unordered__flags(mxcsr=v6, xmm1=0, src=(uint64_t)v43);
        if (__x86_cond_ae(v44)) {
            v39 = v41;
        } else {
            uint64_t v45 = v1 - 0x68;
            *(uint64_t*)v45 = v39;
            uint64_t v46 = v1 - 0x30;
            *(uint64_t*)v46 = v41;
            *(uint64_t*)v12 = v42;
            uint64_t v47 = v1 - 0x80;
            *(uint64_t*)v47 = v40;
            uint128_t v48 = __x86_float_bits64_divide__xmm3(mxcsr=v6, xmm3=v43, src=(uint64_t)g_aa9878);
            v49 = __x86_float_bits64_integer_bits64_to_signed_truncate__r8(mxcsr=v6, src=(uint64_t)v48) + 1;
            uint64_t v50 = v1 - 0x78;
            *(uint64_t*)v50 = v49;
            v51 = 0;
            while ((int64_t)v51 <= (int64_t)v49) {
                uint128_t v52 = __x86_float_bits64_integer_bits64_from_signed__xmm3(mxcsr=v6, xmm3=0, src=v51);
                uint128_t v53 = __x86_float_bits64_integer_bits64_from_signed__xmm6(mxcsr=v6, xmm6=0, src=v49);
                uint128_t v54 = __x86_float_bits64_divide__xmm3(mxcsr=v6, xmm3=v52, src=(uint64_t)v53);
                if (v24 <= v39) {
                    runtime_panicIndex(v39, v39, v24, v41, v24, v49, v51) /* arguments inferred */;
                    __no_fallthrough(); /* inferred after call */
                }
                uint64_t v55 = v39 << 4;
                uint64_t *v56 = (uint64_t *)(v23 + v55);
                uint64_t v57 = *v56;
                if (v24 <= v41) {
                    runtime_panicIndex(v41, v55, v24, v41, v24, v49, v51) /* arguments inferred */;
                    __no_fallthrough(); /* inferred after call */
                }
                uint64_t v58 = v1 - 0x70;
                *(uint64_t*)v58 = v51;
                uint64_t v59 = v1 - 0x90;
                *(uint64_t*)v59 = v54;
                uint64_t v60 = v1 - 0x38;
                *(uint64_t*)v60 = v57;
                uint64_t v61 = v41 << 4;
                uint64_t *v62 = (uint64_t *)(v23 + v61);
                uint64_t v63 = v1 - 0x40;
                *(uint64_t*)v63 = *v62;
                uint64_t v64 = v1 - 0x48;
                *(uint64_t*)v64 = v56[1];
                uint64_t v65 = v1 - 0x50;
                *(uint64_t*)v65 = v62[1];
                *(uint64_t*)v13 = g_aa9838;
                uint128_t v66 = __x86_float_bits64_multiply__xmm5(mxcsr=v6, xmm5=v43, src=(uint64_t)v54);
                uint128_t v67 = __x86_float_bits64_add__xmm5(mxcsr=v6, xmm5=v66, src=(uint64_t)v40);
                uint128_t v68 = __x86_float_bits64_divide__xmm5(mxcsr=v6, xmm5=v67, src=(uint64_t)v26);
                uint128_t v69 = __x86_float_bits64_multiply__xmm5(mxcsr=v6, xmm5=v68, src=(uint64_t)g_aa97c0);
                uint128_t v70 = __x86_float_bits64_add__xmm5(mxcsr=v6, xmm5=v69, src=(uint64_t)g_aa94f0);
                *(uint64_t*)(v1 - 0xd0) = v70;
                uint64_t v71 = math_archMin(v21, v55, v38, v61, v24, v49, v51) /* arguments inferred */;
                math_sin(v71) /* arguments inferred */;
                uint128_t v72 = (uint128_t)*(uint64_t*)v60;
                uint128_t v73 = __x86_float_bits64_subtract__xmm1(mxcsr=v6, xmm1=(uint128_t)*(uint64_t*)v63, src=(uint64_t)v72);
                uint128_t v74 = (uint128_t)*(uint64_t*)v59;
                uint128_t v75 = __x86_float_bits64_multiply__xmm1(mxcsr=v6, xmm1=v73, src=(uint64_t)v74);
                uint128_t v76 = __x86_float_bits64_add__xmm1(mxcsr=v6, xmm1=v75, src=(uint64_t)v72);
                uint128_t v77 = (uint128_t)*(uint64_t*)v64;
                uint128_t v78 = __x86_float_bits64_subtract__xmm2(mxcsr=v6, xmm2=(uint128_t)*(uint64_t*)v65, src=(uint64_t)v77);
                uint128_t v79 = __x86_float_bits64_multiply__xmm2(mxcsr=v6, xmm2=v78, src=(uint64_t)v74);
                uint128_t v80 = __x86_float_bits64_add__xmm2(mxcsr=v6, xmm2=v79, src=(uint64_t)v77);
                uint64_t v81 = __x86_float_bits64_integer_bits64_to_signed_truncate__rax(mxcsr=v6, src=(uint64_t)v76);
                uint64_t v82 = __x86_float_bits64_integer_bits64_to_signed_truncate__rcx(mxcsr=v6, src=(uint64_t)v80);
                main___canvas__inkDab(*(uint64_t*)v18, *(uint32_t*)v17, (v82 << 4) + v82 + ((v81 << 5) - v81)) /* arguments inferred */;
                v51 = *(uint64_t*)v58 + 1;
                v23 = *(uint64_t*)v14;
                v39 = *(uint64_t*)v45;
                v24 = *(uint64_t*)v16;
                v26 = (uint128_t)*(uint64_t*)v27;
                v21 = *(uint64_t*)v22;
                v38 = *(uint64_t*)v20;
                v41 = *(uint64_t*)v46;
                v49 = *(uint64_t*)v50;
                v40 = (uint128_t)*(uint64_t*)v47;
                v43 = (uint128_t)*(uint64_t*)v12;
            }
            v40 = __x86_float_bits64_add__xmm2(mxcsr=v6, xmm2=v40, src=(uint64_t)v43);
            v39 = v41;
        }
    }
    return v21;
}
