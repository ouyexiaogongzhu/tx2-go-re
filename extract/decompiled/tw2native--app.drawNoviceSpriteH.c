// assumes: go_internal_amd64 at 17 calls with inferred arguments
uint64_t main___app__drawNoviceSpriteH(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    extern uint64_t g_aa9a98, g_aa9e88, g_aa95e0, g_aa97f8, g_aa96e8, g_aa97b0, g_aa95a8, g_aa9838, g_aa9778, g_aa9688, g_aa9b60, g_aa9c38;
    uint32_t v30;
    uint64_t v14, v20;
    uint128_t v29, v57, v58;
    flags_t v59;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    uint128_t v6 = xmm4;
    uint128_t v7 = xmm3;
    uint128_t v8 = xmm2;
    uint128_t v9 = xmm1;
    uint128_t v10 = xmm0;
    uint64_t v11 = rcx;
    uint64_t v12 = rdi;
    uint64_t v13 = mxcsr;
    while (true) {
        v14 = v1 - 0xd8;
        if (v14 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v10;
        *(uint64_t*)(v1 + 0x18) = v9;
        *(uint64_t*)(v1 + 0x20) = v5;
        *(uint64_t*)(v1 + 0x28) = v8;
        *(uint64_t*)(v1 + 0x30) = v7;
        *(uint64_t*)(v1 + 0x38) = v11;
        *(uint64_t*)(v1 + 0x40) = v12;
        *(uint64_t*)(v1 + 0x48) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_79a959 + 8);
        v10 = (uint128_t)*(uint64_t*)(unknown_rsp_79a959 + 0x10);
        v9 = (uint128_t)*(uint64_t*)(unknown_rsp_79a959 + 0x18);
        v5 = *(uint64_t*)(unknown_rsp_79a959 + 0x20);
        v8 = (uint128_t)*(uint64_t*)(unknown_rsp_79a959 + 0x28);
        v7 = (uint128_t)*(uint64_t*)(unknown_rsp_79a959 + 0x30);
        v11 = *(uint64_t*)(unknown_rsp_79a959 + 0x38);
        v12 = *(uint64_t*)(unknown_rsp_79a959 + 0x40);
        v6 = (uint128_t)*(uint64_t*)(unknown_rsp_79a959 + 0x48);
        v1 = unknown_rsp_79a959;
        v2 = unknown_r14_79a959;
        v3 = unknown_rbp_79a959;
        v13 = unknown_mxcsr_79a959;
    }
    uint64_t v15 = v1 - 8;
    *(uint64_t*)v15 = v3;
    uint64_t v16 = v1 + 8;
    *(uint64_t*)v16 = v4;
    uint64_t v17 = v1 + 0x20;
    *(uint64_t*)v17 = v5;
    uint64_t v18 = v1 + 0x48;
    *(uint64_t*)v18 = v6;
    *(uint64_t*)v14 = v7;
    *(uint64_t*)(v1 - 0xe0) = v8;
    *(uint64_t*)(v1 + 0x18) = v9;
    *(uint64_t*)(v1 - 0xe8) = v10;
    uint64_t v19 = main_spLoadFor(v11, v12, v11, v12) /* arguments inferred */;
    if (v19 == 0) return v19;
    v20 = (*(uint64_t*)v17 <= 3) ? *(uint64_t*)v17 : 0;
    uint64_t v21 = *(uint64_t*)(v19 + 0x80);
    if (v20 >= 4) {
        runtime_panicIndex(v20, v21, 4) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v22 = v1 - 0xc8;
    *(uint64_t*)v22 = v19;
    uint64_t v23 = v1 - 0xf8;
    *(uint64_t*)v23 = v20;
    uint64_t *v24 = (uint64_t *)(v20 << 4);
    uint64_t v26;
    uint64_t v27;
    uint64_t v25 = runtime_mapaccess1_faststr(&g_7cd360, v21, v24[0x31be50], v24[0x31be51], 0x18df280, v24[0x31be50], &rsi=v26, &r8=v27) /* arguments inferred */;
    uint64_t v28 = *(uint64_t*)v25;
    if (v28 == 0) {
        v28 = *(uint64_t*)runtime_mapaccess1_faststr(&g_7cd360, *(uint64_t*)(*(uint64_t*)v22 + 0x80), &g_7fb501, 4, /*?*/ v26, /*?*/ v27) /* arguments inferred */;
    }
    if (v28 == 0) {
        v29 = 0;
        v30 = 0;
        v28 = 0;
    } else {
        v29 = (uint128_t)*(uint64_t*)(v28 + 0x10);
        v30 = *(uint8_t*)(*(uint64_t*)v23 + 0xccb498);
    }
    uint64_t v31 = v1 - 0xd0;
    *(uint64_t*)v31 = v28;
    uint64_t v32 = v1 - 0x120;
    *(uint64_t*)v32 = v29;
    main_spTime(v30) /* arguments inferred */;
    uint128_t v33 = __result_xmm0();
    uint64_t v34 = v1 - 0x118;
    *(uint64_t*)v34 = v33;
    uint64_t v35 = *(uint64_t*)(*(uint64_t*)v22 + 0x10);
    uint64_t v36 = v1 - 0xf0;
    *(uint64_t*)v36 = v35;
    uint64_t v37 = runtime_makeslice(&g_7c2200, v35, v35) /* arguments inferred */;
    uint64_t v38 = v1 - 0xa0;
    *(uint64_t*)v38 = v37;
    uint64_t v39 = runtime_makeslice(&g_7c2200, *(uint64_t*)v36, *(uint64_t*)v36) /* arguments inferred */;
    uint64_t v40 = v1 - 0xa8;
    *(uint64_t*)v40 = v39;
    uint64_t v41 = runtime_makeslice(&g_7c2200, *(uint64_t*)v36, *(uint64_t*)v36) /* arguments inferred */;
    uint64_t v42 = v1 - 0xb0;
    *(uint64_t*)v42 = v41;
    uint64_t v43 = runtime_makeslice(&g_7c2200, *(uint64_t*)v36, *(uint64_t*)v36) /* arguments inferred */;
    uint64_t v44 = v1 - 0xb8;
    *(uint64_t*)v44 = v43;
    uint64_t v45 = runtime_makeslice(&g_7c2200, *(uint64_t*)v36, *(uint64_t*)v36) /* arguments inferred */;
    uint64_t v46 = v1 - 0xc0;
    *(uint64_t*)v46 = v45;
    uint64_t v47 = runtime_makeslice(&g_7c2200, *(uint64_t*)v36, *(uint64_t*)v36) /* arguments inferred */;
    uint64_t v48 = v1 - 0x98;
    *(uint64_t*)(v1 - 0x168) = v15;
    uint64_t v49 = sub_462ad9(v47) /* arguments inferred */;
    *(uint64_t*)v48 = *(uint64_t*)v38;
    uint64_t v50 = *(uint64_t*)v36;
    *(uint64_t*)(v1 - 0x90) = v50;
    *(uint64_t*)(v1 - 0x88) = v50;
    *(uint64_t*)(v1 - 0x80) = *(uint64_t*)v40;
    *(uint64_t*)(v1 - 0x78) = v50;
    *(uint64_t*)(v1 - 0x70) = v50;
    *(uint64_t*)(v1 - 0x68) = *(uint64_t*)v42;
    *(uint64_t*)(v1 - 0x60) = v50;
    *(uint64_t*)(v1 - 0x58) = v50;
    *(uint64_t*)(v1 - 0x50) = *(uint64_t*)v44;
    *(uint64_t*)(v1 - 0x48) = v50;
    *(uint64_t*)(v1 - 0x40) = v50;
    *(uint64_t*)(v1 - 0x38) = *(uint64_t*)v46;
    *(uint64_t*)(v1 - 0x30) = v50;
    *(uint64_t*)(v1 - 0x28) = v50;
    *(uint64_t*)(v1 - 0x20) = v49;
    *(uint64_t*)(v1 - 0x18) = v50;
    *(uint64_t*)(v1 - 0x10) = v50;
    main___spSkel__apply(*(uint64_t*)v22, v48, *(uint64_t*)v31) /* arguments inferred */;
    uint128_t v51 = (uint128_t)*(uint64_t*)(*(uint64_t*)v22);
    flags_t v52 = __x86_float_bits64_compare_unordered__flags(mxcsr=v13, xmm4=(uint128_t)g_aa9a98, src=(uint64_t)v51);
    if (!__x86_cond_be(v52)) v51 = (uint128_t)g_aa9e88;
    uint128_t v53 = (uint128_t)*(uint64_t*)v18;
    uint128_t v54 = __x86_float_bits64_divide__xmm1(mxcsr=v13, xmm1=v53, src=(uint64_t)v51);
    uint64_t v55 = *(uint64_t*)v17;
    if (v55 != 2) {
        flags_t v56 = __flags_x86_subtract_subtract64(v55, 3);
        if (v55 != 3) {
            v57 = __x86_float_bits64_multiply__xmm5(mxcsr=v13, xmm5=(uint128_t)g_aa95a8, src=(uint64_t)v53);
            v58 = (uint128_t)g_aa9838;
        } else {
            v57 = __x86_float_bits64_multiply__xmm5(mxcsr=v13, xmm5=(uint128_t)g_aa96e8, src=(uint64_t)v53);
            v58 = (uint128_t)g_aa97b0;
        }
        v59 = v56;
    } else {
        v57 = __x86_float_bits64_multiply__xmm5(mxcsr=v13, xmm5=(uint128_t)g_aa95e0, src=(uint64_t)v53);
        v58 = (uint128_t)g_aa97f8;
        v59 = __flags_x86_subtract_subtract64(v55, 3);
    }
    *(uint64_t*)(v1 - 0x108) = v54;
    if (!__x86_cond_ne(v59)) {
        uint128_t v60 = (uint128_t)*(uint64_t*)v32;
        flags_t v61 = __x86_float_bits64_compare_unordered__flags(mxcsr=v13, xmm6=v60, src=(uint64_t)0);
        if (!__x86_cond_be(v61)) {
            uint128_t v62 = __x86_float_bits64_multiply__xmm7(mxcsr=v13, xmm7=(uint128_t)g_aa96e8, src=(uint64_t)v60);
            flags_t v63 = __x86_float_bits64_compare_unordered__flags(mxcsr=v13, xmm6=(uint128_t)*(uint64_t*)v34, src=(uint64_t)v62);
            if (!__x86_cond_be(v63)) {
                v57 = __x86_float_bits64_multiply__xmm5(mxcsr=v13, xmm5=(uint128_t)g_aa9778, src=(uint64_t)v53);
                v58 = (uint128_t)g_aa9688;
            }
        }
    }
    *(uint64_t*)(v1 - 0x110) = v57;
    uint64_t v64 = v1 - 0x100;
    *(uint64_t*)v64 = v58;
    uint128_t v65 = __x86_float_bits64_multiply__xmm7(mxcsr=v13, xmm7=(uint128_t)g_aa9b60, src=(uint64_t)v58);
    uint64_t v66 = __x86_float_bits64_integer_bits32_to_signed_truncate__rcx(mxcsr=v13, src=(uint64_t)v65);
    main___canvas__ellipse(*(uint64_t*)(*(uint64_t*)v16 + 0x30), 0x2e2a22, v66) /* arguments inferred */;
    uint128_t v67 = __x86_float_bits64_multiply__xmm5(mxcsr=v13, xmm5=(uint128_t)g_aa9c38, src=(uint64_t)*(uint64_t*)v64);
    uint64_t v68 = __x86_float_bits64_integer_bits32_to_signed_truncate__rcx(mxcsr=v13, src=(uint64_t)v67);
    main___canvas__ellipse(*(uint64_t*)(*(uint64_t*)v16 + 0x30), 0x241f18, v68) /* arguments inferred */;
    return main___canvas__drawSpine(*(uint64_t*)(*(uint64_t*)v16 + 0x30), *(uint64_t*)v22, v48) /* arguments inferred */;
}
