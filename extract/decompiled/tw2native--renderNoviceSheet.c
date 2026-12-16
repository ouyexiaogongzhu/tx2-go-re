// assumes: go_internal_amd64 at 29 calls with inferred arguments
uint64_t main_renderNoviceSheet(uint64_t rax, uint64_t rbx) {
    extern uint8_t g_193afa6;
    extern uint64_t g_aa9a98, g_aa9e88, g_aa9d50, g_aa96a8, g_18e4428, g_18e4438;
    uint64_t v7, v27, v33, v34, v35, v38, v48, v67;
    uint128_t v49, v81, v84;
    flags_t v83;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    uint64_t v6 = mxcsr;
    while (true) {
        v7 = v1 - 0x278;
        if (v7 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_781de9 + 8);
        v4 = *(uint64_t*)(unknown_rsp_781de9 + 0x10);
        v1 = unknown_rsp_781de9;
        v2 = unknown_r14_781de9;
        v3 = unknown_rbp_781de9;
        v6 = unknown_mxcsr_781de9;
    }
    uint64_t v8 = v1 - 8;
    *(uint64_t*)v8 = v3;
    uint64_t v9 = v1 + 0x10;
    *(uint64_t*)v9 = v4;
    uint64_t v10 = v1 + 8;
    *(uint64_t*)v10 = v5;
    uint64_t v11 = v1 - 0xf8;
    uint64_t v12 = v1 - 0x308;
    *(uint64_t*)v12 = v8;
    uint64_t v13 = sub_462aeb(v5, v4) /* arguments inferred */;
    *(uint64_t*)v11 = (uint64_t)&g_7fcf01;
    *(uint64_t*)(v1 - 0xf0) = 7;
    *(uint64_t*)(v1 - 0xe0) = (uint64_t)&g_7fcf1d;
    *(uint64_t*)(v1 - 0xd8) = 7;
    *(uint64_t*)(v1 - 0xd0) = 1;
    *(uint64_t*)(v1 - 0xc8) = (uint64_t)&g_7fceec;
    *(uint64_t*)(v1 - 0xc0) = 7;
    *(uint64_t*)(v1 - 0xb8) = 2;
    *(uint64_t*)(v1 - 0xb0) = (uint64_t)&g_7fcede;
    *(uint64_t*)(v1 - 0xa8) = 7;
    *(uint64_t*)(v1 - 0xa0) = 3;
    uint64_t v14 = v1 - 0x158;
    uint64_t v15 = v1 - 0x178;
    *(uint64_t*)v12 = *(uint64_t*)v12;
    sub_462aeb(v13) /* arguments inferred */;
    uint64_t v16 = *(uint64_t*)v12;
    *(uint64_t*)v14 = (uint64_t)&g_7fb5e5;
    *(uint64_t*)(v1 - 0x150) = 4;
    *(uint64_t*)(v1 - 0x148) = (uint64_t)&g_7fe0ab;
    *(uint64_t*)(v1 - 0x140) = 9;
    *(uint64_t*)(v1 - 0x138) = (uint64_t)&g_7fb5e1;
    *(uint64_t*)(v1 - 0x130) = 4;
    *(uint64_t*)(v1 - 0x128) = (uint64_t)&g_7fe03f;
    *(uint64_t*)(v1 - 0x120) = 9;
    *(uint64_t*)(v1 - 0x118) = (uint64_t)&g_7fb6e5;
    *(uint64_t*)(v1 - 0x110) = 4;
    *(uint64_t*)(v1 - 0x108) = (uint64_t)&g_7fe0a2;
    *(uint64_t*)(v1 - 0x100) = 9;
    uint64_t v17 = runtime_makeslice(&g_7c35c0, 0x891c00, 0x891c00) /* arguments inferred */;
    uint64_t v18 = v1 - 0x198;
    *(uint128_t*)v18 = unknown_xmm15_781625;
    uint64_t v19 = v1 - 0x188;
    *(uint128_t*)v19 = unknown_xmm15_781625;
    *(uint128_t*)v15 = unknown_xmm15_781625;
    *(uint128_t*)(v1 - 0x168) = unknown_xmm15_781625;
    *(uint64_t*)v18 = 0x410;
    *(uint64_t*)(v1 - 0x190) = 0x870;
    *(uint64_t*)v19 = v17;
    *(uint64_t*)(v1 - 0x180) = 0x891c00;
    *(uint64_t*)v15 = 0x891c00;
    main___canvas__buildPaper(v18) /* arguments inferred */;
    main___canvas__buildPaper(v18) /* arguments inferred */;
    main___canvas__paperFill(v18, 0xf2ece0, 0xd8d0bf) /* arguments inferred */;
    uint64_t v20 = 0;
    while (true) {
        uint64_t v21 = v1 - 0x2a8;
        *(uint64_t*)v21 = v20;
        uint64_t v22 = v1 - 0x1d0;
        *(uint64_t*)v22 = v14;
        uint64_t v23 = *(uint64_t*)v14;
        uint64_t v24 = v1 - 0x1d8;
        *(uint64_t*)v24 = v23;
        uint64_t v25 = *(uint64_t*)(v14 + 8);
        uint64_t v26 = v1 - 0x260;
        *(uint64_t*)v26 = v25;
        uint64_t v28;
        v27 = main_spLoadTag(v23, v25, v20, &rcx=v28) /* arguments inferred */;
        if (v27 == 0) {
            uint64_t v29 = v1 - 0x1c8;
            *(uint128_t*)v29 = unknown_xmm15_781700;
            uint64_t v30 = runtime_convTstring(*(uint64_t*)v24, *(uint64_t*)v26, /*?*/ v28) /* arguments inferred */;
            *(uint64_t*)v29 = (uint64_t)&g_7c3440;
            *(uint64_t*)(v1 - 0x1c0) = v30;
            if (g_193afa6 != 0) {
                uint64_t v31 = runtime_concatstring3(v1 - 0x258, &g_7fc0a2, 6, &g_80674f, 0x13, &g_aaa5a0, 1) /* arguments inferred */;
                fmt_Fprintf(0xaab880, g_18e4428, v31) /* arguments inferred */;
            }
        } else {
            uint64_t v32 = v1 - 0x210;
            *(uint64_t*)v32 = v27;
            v33 = *(uint64_t*)v21;
            v34 = v11;
            v35 = 0;
            while (true) {
                uint64_t v36 = *(uint64_t*)(v34 + 0x10);
                uint64_t v37 = v35 + v33 * 4;
                v38 = (v36 <= 3) ? v36 : 0;
                uint64_t v39 = *(uint64_t*)(v27 + 0x80);
                if (v38 >= 4) {
                    runtime_panicIndex(v38, v34, 4, v38, v36, v37, v39) /* arguments inferred */;
                    __no_fallthrough(); /* inferred after call */
                }
                *(uint64_t*)v7 = v35;
                uint64_t v40 = v1 - 0x1e0;
                *(uint64_t*)v40 = v34;
                uint64_t v41 = v1 - 0x298;
                *(uint64_t*)v41 = v37;
                uint64_t v42 = v1 - 0x268;
                *(uint64_t*)v42 = v36;
                uint64_t *v43 = (uint64_t *)(v38 << 4);
                uint64_t v47;
                uint64_t v45;
                uint64_t v46;
                uint64_t v44 = runtime_mapaccess1_faststr(&g_7cd360, v39, v43[0x31be50], v43[0x31be51], v36, v37, v39, &rsi=v47, &r8=v45, &r9=v46) /* arguments inferred */;
                v48 = *(uint64_t*)v44;
                if (v48 == 0) {
                    v48 = *(uint64_t*)runtime_mapaccess1_faststr(&g_7cd360, *(uint64_t*)(*(uint64_t*)v32 + 0x80), &g_7fb501, 4, /*?*/ v47, /*?*/ v45, /*?*/ v46) /* arguments inferred */;
                }
                if (v48 == 0) {
                    v48 = 0;
                    v49 = 0;
                } else {
                    v49 = (uint128_t)*(uint64_t*)(v48 + 0x10);
                }
                uint64_t v50 = v1 - 0x218;
                *(uint64_t*)v50 = v48;
                uint64_t v51 = v1 - 0x2b8;
                *(uint64_t*)v51 = v49;
                uint64_t v52 = *(uint64_t*)(*(uint64_t*)v32 + 0x10);
                *(uint64_t*)v26 = v52;
                uint64_t v53 = runtime_makeslice(&g_7c2200, v52, v52) /* arguments inferred */;
                uint64_t v54 = v1 - 0x1e8;
                *(uint64_t*)v54 = v53;
                uint64_t v55 = runtime_makeslice(&g_7c2200, *(uint64_t*)v26, *(uint64_t*)v26) /* arguments inferred */;
                uint64_t v56 = v1 - 0x1f0;
                *(uint64_t*)v56 = v55;
                uint64_t v57 = runtime_makeslice(&g_7c2200, *(uint64_t*)v26, *(uint64_t*)v26) /* arguments inferred */;
                uint64_t v58 = v1 - 0x1f8;
                *(uint64_t*)v58 = v57;
                uint64_t v59 = runtime_makeslice(&g_7c2200, *(uint64_t*)v26, *(uint64_t*)v26) /* arguments inferred */;
                uint64_t v60 = v1 - 0x200;
                *(uint64_t*)v60 = v59;
                uint64_t v61 = runtime_makeslice(&g_7c2200, *(uint64_t*)v26, *(uint64_t*)v26) /* arguments inferred */;
                uint64_t v62 = v1 - 0x208;
                *(uint64_t*)v62 = v61;
                uint64_t v63 = runtime_makeslice(&g_7c2200, *(uint64_t*)v26, *(uint64_t*)v26) /* arguments inferred */;
                uint64_t v64 = v1 - 0x98;
                *(uint64_t*)v12 = v16;
                uint64_t v65 = sub_462ad9(v63) /* arguments inferred */;
                v16 = *(uint64_t*)v12;
                *(uint64_t*)v64 = *(uint64_t*)v54;
                uint64_t v66 = *(uint64_t*)v26;
                *(uint64_t*)(v1 - 0x90) = v66;
                *(uint64_t*)(v1 - 0x88) = v66;
                *(uint64_t*)(v1 - 0x80) = *(uint64_t*)v56;
                *(uint64_t*)(v1 - 0x78) = v66;
                *(uint64_t*)(v1 - 0x70) = v66;
                *(uint64_t*)(v1 - 0x68) = *(uint64_t*)v58;
                *(uint64_t*)(v1 - 0x60) = v66;
                *(uint64_t*)(v1 - 0x58) = v66;
                *(uint64_t*)(v1 - 0x50) = *(uint64_t*)v60;
                *(uint64_t*)(v1 - 0x48) = v66;
                *(uint64_t*)(v1 - 0x40) = v66;
                *(uint64_t*)(v1 - 0x38) = *(uint64_t*)v62;
                *(uint64_t*)(v1 - 0x30) = v66;
                *(uint64_t*)(v1 - 0x28) = v66;
                *(uint64_t*)(v1 - 0x20) = v65;
                *(uint64_t*)(v1 - 0x18) = v66;
                *(uint64_t*)(v1 - 0x10) = v66;
                v67 = 0;
                while ((int64_t)v67 < 8) {
                    uint64_t v68 = v1 - 0x290;
                    *(uint64_t*)v68 = v67;
                    uint64_t v69 = v67 << 7;
                    *(uint64_t*)v26 = v69;
                    uint64_t v70 = *(uint64_t*)v41 * 0xb4;
                    uint64_t v71 = v1 - 0x2b0;
                    *(uint64_t*)v71 = v70;
                    main___canvas__inkFrame(v18, v69 + v67 * 2 + 3, v70 + 3, 0x7c, 0xae, 0x9aa096, *(uint64_t*)v41, v70) /* arguments inferred */;
                    uint64_t v72 = v1 - 0x238;
                    *(uint128_t*)v72 = unknown_xmm15_781c91;
                    uint64_t v73 = v1 - 0x228;
                    *(uint128_t*)v73 = unknown_xmm15_781c91;
                    uint64_t v74 = *(uint64_t*)v26 + *(uint64_t*)v68 * 2;
                    uint128_t v75 = __x86_float_bits64_integer_bits64_from_signed__xmm2(mxcsr=v6, xmm2=0, src=v74 + 0xa);
                    *(uint64_t*)v72 = v75;
                    uint128_t v76 = __x86_float_bits64_integer_bits64_from_signed__xmm2(mxcsr=v6, xmm2=0, src=*(uint64_t*)v71 + 0x9e);
                    *(uint64_t*)(v1 - 0x288) = v76;
                    *(uint64_t*)(v1 - 0x230) = v76;
                    uint128_t v77 = __x86_float_bits64_integer_bits64_from_signed__xmm3(mxcsr=v6, xmm3=0, src=v74 + 0x78);
                    *(uint64_t*)v73 = v77;
                    *(uint64_t*)(v1 - 0x220) = v76;
                    main___canvas__inkStroke(v18, v72, 2, 2, 0x9aa096) /* arguments inferred */;
                    uint64_t v78 = *(uint64_t*)v68;
                    uint128_t v79 = __x86_float_bits64_integer_bits64_from_signed__xmm2(mxcsr=v6, xmm2=0, src=v78);
                    uint128_t v80 = __x86_float_bits64_multiply__xmm2(mxcsr=v6, xmm2=v79, src=(uint64_t)*(uint64_t*)v51);
                    v81 = (uint128_t)*(uint64_t*)(*(uint64_t*)v32);
                    flags_t v82 = __x86_float_bits64_compare_unordered__flags(mxcsr=v6, xmm5=(uint128_t)g_aa9a98, src=(uint64_t)v81);
                    if (__x86_cond_be(v82)) {
                        v83 = __flags_x86_subtract_subtract64(*(uint64_t*)v42, 3);
                    } else {
                        v81 = (uint128_t)g_aa9e88;
                        v83 = __flags_x86_subtract_subtract64(*(uint64_t*)v42, 3);
                    }
                    *(uint64_t*)(v1 - 0x270) = v80;
                    v84 = __x86_float_bits64_divide__xmm6(mxcsr=v6, xmm6=(uint128_t)g_aa9d50, src=(uint64_t)v81);
                    if (!__x86_cond_ne(v83)) v84 = __x86_float_bits64_multiply__xmm6(mxcsr=v6, xmm6=v84, src=(uint64_t)g_aa96a8);
                    *(uint64_t*)(v1 - 0x2a0) = v84;
                    uint128_t v85 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v6, xmm0=0, src=*(uint64_t*)v26 + v78 * 2 + 0x41);
                    *(uint64_t*)(v1 - 0x280) = v85;
                    main___canvas__ellipse(v18, 0x3a3a32, 0x2c) /* arguments inferred */;
                    main___spSkel__apply(*(uint64_t*)v32, v64, *(uint64_t*)v50) /* arguments inferred */;
                    main___canvas__drawSpine(v18, *(uint64_t*)v32, v64) /* arguments inferred */;
                    v67 = *(uint64_t*)v68 + 1;
                }
                v35 = *(uint64_t*)v7 + 1;
                if ((int64_t)v35 >= 4) break;
                v34 = *(uint64_t*)v40 + 0x18;
                v27 = *(uint64_t*)v32;
                v33 = *(uint64_t*)v21;
            }
        }
        v20 = *(uint64_t*)v21 + 1;
        if ((int64_t)v20 >= 3) {
            uint64_t v86 = main_savePNG(v18, *(uint64_t*)v10, *(uint64_t*)v9) /* arguments inferred */;
            if (v86 != 0) return v86;
            uint64_t v87 = v1 - 0x1b8;
            *(uint128_t*)v87 = unknown_xmm15_7817f6;
            uint64_t v88 = v1 - 0x1a8;
            *(uint128_t*)v88 = unknown_xmm15_7817f6;
            *(uint64_t*)v87 = 0x7c3440;
            *(uint64_t*)(v1 - 0x1b0) = 0xaaab90;
            uint64_t v89 = runtime_convTstring(*(uint64_t*)v10, *(uint64_t*)v9, 0x7c3440) /* arguments inferred */;
            *(uint64_t*)v88 = 0x7c3440;
            *(uint64_t*)(v1 - 0x1a0) = v89;
            fmt_Fprintln(0xaab880, g_18e4438, v87, 2, 2) /* arguments inferred */;
            return 0;
        }
        v14 = *(uint64_t*)v22 + 0x20;
    }
}
