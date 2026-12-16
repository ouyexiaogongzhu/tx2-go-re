// assumes: go_internal_amd64 at 18 calls with inferred arguments
uint64_t main___scrollBG__overlay(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi) {
    extern uint64_t g_aa9ef0, g_aa9ed8, g_aa9b70, g_aaa418, g_aa9c18, g_aa97d8, g_aa9a00, g_aa9520, g_aa9c00, g_aa99d8, g_aa9618, g_aa9790, g_aaa4d8, g_aa9e18, g_aa9b28, g_aa9ac8, g_aa9a98;
    uint64_t v10, v35, v42;
    uint128_t v39, v41, v46, v84, v101, v111;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rsi;
    uint64_t v5 = rax;
    uint64_t v6 = mxcsr;
    uint64_t v7 = rbx;
    uint64_t v8 = rcx;
    uint64_t v9 = rdi;
    while (true) {
        v10 = v1 - 0xc8;
        if (v10 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v7;
        *(uint64_t*)(v1 + 0x18) = v8;
        *(uint64_t*)(v1 + 0x20) = v9;
        *(uint64_t*)(v1 + 0x28) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_78fd0e + 8);
        v7 = *(uint64_t*)(unknown_rsp_78fd0e + 0x10);
        v8 = *(uint64_t*)(unknown_rsp_78fd0e + 0x18);
        v9 = *(uint64_t*)(unknown_rsp_78fd0e + 0x20);
        v4 = *(uint64_t*)(unknown_rsp_78fd0e + 0x28);
        v1 = unknown_rsp_78fd0e;
        v2 = unknown_r14_78fd0e;
        v3 = unknown_rbp_78fd0e;
        v6 = unknown_mxcsr_78fd0e;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 0x28) = v4;
    uint128_t v11 = __x86_float_bits64_integer_bits64_from_signed__xmm3(mxcsr=v6, xmm3=0, src=*(uint64_t*)(v5 + 0x18));
    flags_t v12 = __x86_float_bits64_compare_unordered__flags(mxcsr=v6, xmm4=0, src=(uint64_t)v11);
    if (!__x86_cond_b(v12)) v11 = (uint128_t)g_aa9ef0;
    uint64_t v13 = v1 - 0x88;
    *(uint64_t*)v13 = v11;
    uint64_t v14 = *(uint64_t*)v7;
    uint64_t v15 = *(uint64_t*)(v7 + 8);
    uint64_t v16 = v1 - 0x20;
    *(uint64_t*)v16 = v8;
    *(uint64_t*)(v1 - 0x18) = v9;
    *(uint64_t*)(v1 - 0x10) = v4;
    uint64_t v17 = *(uint64_t*)v16;
    if (!!((v17 >> 63) & 1)) v9 = ((v17 << 1) >> 0x1f) + 0xdd7b17f80;
    uint64_t v18 = v1 + 0x10;
    *(uint64_t*)v18 = v7;
    uint64_t v19 = v1 + 8;
    *(uint64_t*)v19 = v5;
    uint128_t v20 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v6, xmm0=0, src=v14);
    uint64_t v21 = v1 - 0xe8;
    *(uint64_t*)v21 = v20;
    uint128_t v22 = __x86_float_bits64_integer_bits64_from_signed__xmm1(mxcsr=v6, xmm1=0, src=v15);
    uint64_t v23 = v1 - 0x98;
    *(uint64_t*)v23 = v22;
    uint64_t v24 = (int32_t)((uint32_t)v17 & 0x3fffffff);
    int64_t v25 = (uint64_t)(((__int128)(int64_t)0x431bde82d7b634db * (__int128)(int64_t)(v24)) >> 64);
    uint64_t v26 = (uint64_t)((int64_t)v24 >> 63);
    uint64_t v27 = v9 * 0x3e8 + ((uint64_t)(v25 >> 18) - v26) - 0x3883122cd800;
    uint128_t v28 = __x86_float_bits64_integer_bits64_from_signed__xmm2(mxcsr=v6, xmm2=0, src=v27);
    uint128_t v29 = __x86_float_bits64_divide__xmm2(mxcsr=v6, xmm2=v28, src=(uint64_t)g_aa9ed8);
    *(uint64_t*)(v1 - 0xe0) = v29;
    uint64_t v31;
    uint64_t v32;
    uint64_t v33;
    uint64_t v30 = main___scrollBG__craneFlock(v5, v7, v27, v26, v5, v15, &rbx=v31, &rcx=v32, &rdi=v33) /* arguments inferred */;
    uint8_t *v34 = *(uint8_t **)v19;
    if (*(uint64_t*)(v34 + 0x48) != 0) {
        main___scrollBG__occludeFront(v34, *(uint64_t*)v18, v30, /*?*/ v31, /*?*/ v32, /*?*/ v33) /* arguments inferred */;
        v34 = *(uint8_t **)v19;
    }
    if (v34[0x41] == 0) {
        v35 = 0;
        while ((int64_t)v35 < 3) {
            uint64_t v36 = v1 - 0x90;
            *(uint64_t*)v36 = v35;
            uint128_t v37 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v6, xmm0=0, src=v35);
            uint64_t v38 = v1 - 0x78;
            *(uint64_t*)v38 = v37;
            math_mod(v35) /* arguments inferred */;
            v39 = __result_xmm0();
            uint64_t v40 = v1 - 0x100;
            *(uint64_t*)v40 = v39;
            v41 = (uint128_t)*(uint64_t*)v13;
            v34 = *(uint8_t **)v19;
            v42 = 0;
            while ((int64_t)v42 < 3) {
                uint128_t v43 = __x86_float_bits64_integer_bits64_from_signed__xmm2(mxcsr=v6, xmm2=0, src=v42);
                uint128_t v44 = __x86_float_bits64_multiply__xmm3(mxcsr=v6, xmm3=(uint128_t)g_aa9b70, src=(uint64_t)v43);
                uint128_t v45 = __x86_float_bits64_add__xmm3(mxcsr=v6, xmm3=v44, src=(uint64_t)v39);
                v46 = __x86_float_bits64_subtract__xmm3(mxcsr=v6, xmm3=v45, src=*(uint64_t*)((uint64_t)v34 + 0x20));
                while (true) {
                    flags_t v47 = __x86_float_bits64_compare_unordered__flags(mxcsr=v6, xmm4=(uint128_t)g_aaa418, src=(uint64_t)v46);
                    if (!__x86_cond_a(v47)) break;
                    v46 = __x86_float_bits64_add__xmm3(mxcsr=v6, xmm3=v46, src=(uint64_t)v41);
                }
                uint128_t v48 = (uint128_t)*(uint64_t*)v21;
                while (true) {
                    uint128_t v49 = __x86_float_bits64_add__xmm6(mxcsr=v6, xmm6=(uint128_t)g_aa9c18, src=(uint64_t)v48);
                    flags_t v50 = __x86_float_bits64_compare_unordered__flags(mxcsr=v6, xmm3=v46, src=(uint64_t)v49);
                    if (!__x86_cond_a(v50)) break;
                    v46 = __x86_float_bits64_subtract__xmm3(mxcsr=v6, xmm3=v46, src=(uint64_t)v41);
                }
                uint64_t v51 = v1 - 0xb8;
                *(uint64_t*)v51 = v42;
                uint64_t v52 = v1 - 0x80;
                *(uint64_t*)v52 = v43;
                uint64_t v53 = v1 - 0xc0;
                *(uint64_t*)v53 = v46;
                uint64_t v54 = math_sin(v34) /* arguments inferred */;
                uint128_t v55 = __result_xmm0();
                uint64_t v56 = v1 - 0x108;
                *(uint64_t*)v56 = v55;
                math_sin(v54) /* arguments inferred */;
                uint128_t v57 = __result_xmm0();
                uint64_t v58 = v1 - 0x50;
                *(uint128_t*)v58 = unknown_xmm15_78fb4e;
                uint64_t v59 = v1 - 0x40;
                *(uint128_t*)v59 = unknown_xmm15_78fb4e;
                uint64_t v60 = v1 - 0x30;
                *(uint128_t*)v60 = unknown_xmm15_78fb4e;
                uint128_t v61 = __x86_float_bits64_multiply__xmm2(mxcsr=v6, xmm2=(uint128_t)*(uint64_t*)v52, src=(uint64_t)g_aa97d8);
                uint128_t v62 = __x86_float_bits64_add__xmm2(mxcsr=v6, xmm2=v61, src=(uint64_t)g_aa9a00);
                uint64_t v63 = *(uint64_t*)v53;
                uint128_t v64 = __x86_float_bits64_subtract__xmm4(mxcsr=v6, xmm4=(uint128_t)v63, src=(uint64_t)v62);
                *(uint64_t*)v58 = v64;
                uint128_t v65 = __x86_float_bits64_multiply__xmm4(mxcsr=v6, xmm4=(uint128_t)g_aa9520, src=(uint64_t)*(uint64_t*)v23);
                uint128_t v66 = __x86_float_bits64_multiply__xmm7(mxcsr=v6, xmm7=(uint128_t)g_aa9c00, src=(uint64_t)*(uint64_t*)v38);
                uint128_t v67 = __x86_float_bits64_add__xmm7(mxcsr=v6, xmm7=v66, src=(uint64_t)v65);
                uint128_t v68 = (uint128_t)g_aa99d8;
                uint128_t v69 = __x86_float_bits64_multiply__xmm9(mxcsr=v6, xmm9=(uint128_t)*(uint64_t*)v56, src=(uint64_t)v68);
                uint128_t v70 = __x86_float_bits64_add__xmm9(mxcsr=v6, xmm9=v69, src=(uint64_t)v67);
                uint128_t v71 = __x86_float_bits64_multiply__xmm0(mxcsr=v6, xmm0=v57, src=(uint64_t)v68);
                uint128_t v72 = __x86_float_bits64_add__xmm0(mxcsr=v6, xmm0=v71, src=(uint64_t)v70);
                *(uint64_t*)(v1 - 0x48) = v72;
                *(uint64_t*)v59 = v63;
                uint128_t v73 = __x86_float_bits64_multiply__xmm7(mxcsr=v6, xmm7=(uint128_t)g_aa9618, src=(uint64_t)v62);
                uint128_t v74 = __x86_float_bits64_subtract__xmm9(mxcsr=v6, xmm9=v70, src=(uint64_t)v73);
                *(uint64_t*)(v1 - 0x38) = v74;
                uint128_t v75 = __x86_float_bits64_add__xmm5(mxcsr=v6, xmm5=(uint128_t)v63, src=(uint64_t)v62);
                *(uint64_t*)v60 = v75;
                *(uint64_t*)(v1 - 0x28) = v72;
                main___canvas__inkStroke(*(uint64_t*)v18, v58, 3, 3, 0x4a4f52) /* arguments inferred */;
                v42 = *(uint64_t*)v51 + 1;
                v41 = (uint128_t)*(uint64_t*)v13;
                v34 = *(uint8_t **)v19;
                v39 = (uint128_t)*(uint64_t*)v40;
            }
            v35 = *(uint64_t*)v36 + 1;
        }
    }
    uint128_t v76 = __x86_float_bits64_multiply__xmm2(mxcsr=v6, xmm2=(uint128_t)g_aa9790, src=(uint64_t)*(uint64_t*)v23);
    uint64_t v77 = v1 - 0xf0;
    *(uint64_t*)v77 = v76;
    uint64_t v78 = 0;
    while ((int64_t)v78 < 4) {
        uint64_t v79 = v1 - 0xa0;
        *(uint64_t*)v79 = v78;
        uint128_t v80 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v6, xmm0=0, src=v78);
        uint64_t v81 = v1 - 0x78;
        *(uint64_t*)v81 = v80;
        math_mod(v78) /* arguments inferred */;
        uint128_t v82 = __result_xmm0();
        uint64_t v83 = *(uint64_t*)v19;
        v84 = __x86_float_bits64_subtract__xmm0(mxcsr=v6, xmm0=v82, src=*(uint64_t*)(v83 + 0x20));
        uint128_t v85 = (uint128_t)*(uint64_t*)v13;
        while (true) {
            flags_t v86 = __x86_float_bits64_compare_unordered__flags(mxcsr=v6, xmm2=(uint128_t)g_aaa4d8, src=(uint64_t)v84);
            if (!__x86_cond_a(v86)) break;
            v84 = __x86_float_bits64_add__xmm0(mxcsr=v6, xmm0=v84, src=(uint64_t)v85);
        }
        uint128_t v87 = (uint128_t)*(uint64_t*)v21;
        while (true) {
            uint128_t v88 = __x86_float_bits64_add__xmm4(mxcsr=v6, xmm4=(uint128_t)g_aa9e18, src=(uint64_t)v87);
            flags_t v89 = __x86_float_bits64_compare_unordered__flags(mxcsr=v6, xmm0=v84, src=(uint64_t)v88);
            if (!__x86_cond_a(v89)) break;
            v84 = __x86_float_bits64_subtract__xmm0(mxcsr=v6, xmm0=v84, src=(uint64_t)v85);
        }
        *(uint64_t*)v10 = v84;
        math_sin(v83) /* arguments inferred */;
        uint128_t v90 = __result_xmm0();
        uint128_t v91 = __x86_float_bits64_subtract__xmm1(mxcsr=v6, xmm1=(uint128_t)*(uint64_t*)v77, src=(uint64_t)g_aa9b28);
        uint128_t v92 = __x86_float_bits64_multiply__xmm5(mxcsr=v6, xmm5=(uint128_t)*(uint64_t*)v81, src=(uint64_t)g_aa9ac8);
        uint128_t v93 = __x86_float_bits64_subtract__xmm1(mxcsr=v6, xmm1=v91, src=(uint64_t)v92);
        uint128_t v94 = __x86_float_bits64_add__xmm0(mxcsr=v6, xmm0=v90, src=(uint64_t)v90);
        uint128_t v95 = __x86_float_bits64_add__xmm1(mxcsr=v6, xmm1=v93, src=(uint64_t)v94);
        *(uint64_t*)(v1 - 0xf8) = v95;
        main___canvas__glow(*(uint64_t*)v18, 0xfcf8ef, 0xc) /* arguments inferred */;
        main___canvas__glow(*(uint64_t*)v18, 0xfcf8ef, 8) /* arguments inferred */;
        v78 = *(uint64_t*)v79 + 1;
        v34 = *(uint8_t **)v19;
    }
    if (v34[0x41] != 0) return v78;
    uint64_t v96 = 0;
    while ((int64_t)v96 < 0x1a) {
        uint64_t v97 = v1 - 0xa8;
        *(uint64_t*)v97 = v96;
        uint128_t v98 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v6, xmm0=0, src=v96);
        *(uint64_t*)(v1 - 0x78) = v98;
        math_mod(v96) /* arguments inferred */;
        uint128_t v99 = __result_xmm0();
        uint64_t v100 = *(uint64_t*)v19;
        v101 = __x86_float_bits64_subtract__xmm0(mxcsr=v6, xmm0=v99, src=*(uint64_t*)(v100 + 0x20));
        uint128_t v102 = (uint128_t)*(uint64_t*)v13;
        while (true) {
            flags_t v103 = __x86_float_bits64_compare_unordered__flags(mxcsr=v6, xmm2=0, src=(uint64_t)v101);
            if (!__x86_cond_a(v103)) break;
            v101 = __x86_float_bits64_add__xmm0(mxcsr=v6, xmm0=v101, src=(uint64_t)v102);
        }
        uint128_t v104 = (uint128_t)*(uint64_t*)v21;
        while (true) {
            flags_t v105 = __x86_float_bits64_compare_unordered__flags(mxcsr=v6, xmm0=v101, src=(uint64_t)v104);
            if (!__x86_cond_a(v105)) break;
            v101 = __x86_float_bits64_subtract__xmm0(mxcsr=v6, xmm0=v101, src=(uint64_t)v102);
        }
        *(uint64_t*)(v1 - 0xd0) = v101;
        math_mod(v100) /* arguments inferred */;
        main___canvas__disc(*(uint64_t*)v18, 0x8d9184, 0x3c) /* arguments inferred */;
        v96 = *(uint64_t*)v97 + 1;
    }
    uint64_t v106 = 0;
    while ((int64_t)v106 < 0x12) {
        uint64_t v107 = v1 - 0xb0;
        *(uint64_t*)v107 = v106;
        uint128_t v108 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v6, xmm0=0, src=v106);
        *(uint64_t*)(v1 - 0x78) = v108;
        math_mod(v106) /* arguments inferred */;
        uint128_t v109 = __result_xmm0();
        uint64_t v110 = *(uint64_t*)v19;
        v111 = __x86_float_bits64_subtract__xmm0(mxcsr=v6, xmm0=v109, src=*(uint64_t*)(v110 + 0x20));
        uint128_t v112 = (uint128_t)*(uint64_t*)v13;
        while (true) {
            flags_t v113 = __x86_float_bits64_compare_unordered__flags(mxcsr=v6, xmm2=0, src=(uint64_t)v111);
            if (!__x86_cond_a(v113)) break;
            v111 = __x86_float_bits64_add__xmm0(mxcsr=v6, xmm0=v111, src=(uint64_t)v112);
        }
        uint128_t v114 = (uint128_t)*(uint64_t*)v21;
        while (true) {
            flags_t v115 = __x86_float_bits64_compare_unordered__flags(mxcsr=v6, xmm0=v111, src=(uint64_t)v114);
            if (!__x86_cond_a(v115)) break;
            v111 = __x86_float_bits64_subtract__xmm0(mxcsr=v6, xmm0=v111, src=(uint64_t)v112);
        }
        uint64_t v116 = v1 - 0xd8;
        *(uint64_t*)v116 = v111;
        uint64_t v117 = math_mod(v110) /* arguments inferred */;
        uint128_t v118 = __result_xmm0();
        uint64_t v119 = v1 - 0x110;
        *(uint64_t*)v119 = v118;
        math_sin(v117) /* arguments inferred */;
        uint64_t v120 = v1 - 0x70;
        *(uint128_t*)v120 = unknown_xmm15_78f8cd;
        uint64_t v121 = v1 - 0x60;
        *(uint128_t*)v121 = unknown_xmm15_78f8cd;
        *(uint64_t*)v120 = *(uint64_t*)v116;
        uint128_t v122 = __x86_float_bits64_add__xmm3(mxcsr=v6, xmm3=(uint128_t)g_aa9a98, src=(uint64_t)*(uint64_t*)v77);
        uint128_t v123 = __x86_float_bits64_add__xmm3(mxcsr=v6, xmm3=v122, src=(uint64_t)*(uint64_t*)v119);
        *(uint64_t*)(v1 - 0x68) = v123;
        uint128_t v124 = __x86_float_bits64_add__xmm2(mxcsr=v6, xmm2=(uint128_t)*(uint64_t*)v116, src=(uint64_t)g_aa9b70);
        uint64_t v125 = (uint64_t)(((__int128)(int64_t)0xaaaaaaaaaaaaaaab * (__int128)(int64_t)(*(uint64_t*)v107)) >> 64);
        uint64_t v126 = (uint64_t)((int64_t)(v125 + *(uint64_t*)v107) >> 1);
        uint128_t v127 = __x86_float_bits64_integer_bits64_from_signed__xmm6(mxcsr=v6, xmm6=0, src=*(uint64_t*)v107 - (v126 + v126 * 2));
        uint128_t v128 = __x86_float_bits64_multiply__xmm6(mxcsr=v6, xmm6=v127, src=(uint64_t)g_aa9b28);
        uint128_t v129 = __x86_float_bits64_add__xmm6(mxcsr=v6, xmm6=v128, src=(uint64_t)v124);
        *(uint64_t*)v121 = v129;
        *(uint64_t*)(v1 - 0x58) = v123;
        main___canvas__inkStroke(*(uint64_t*)v18, v120, 2, 2, 0xfcf8ef) /* arguments inferred */;
        v106 = *(uint64_t*)v107 + 1;
    }
    return v106;
}
