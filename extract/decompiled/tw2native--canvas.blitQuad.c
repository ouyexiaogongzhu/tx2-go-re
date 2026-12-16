// assumes: go_internal_amd64 at 26 calls with inferred arguments
uint64_t main___canvas__blitQuad(uint64_t rax, uint64_t rbx) {
    extern uint8_t g_193afc3;
    extern uint64_t g_aa93b0, g_aa9360, g_aa9838, g_aa9648, g_aa9818;
    uint64_t v16, v97, v99;
    uint128_t v68, v70, v71, v94, v96;
    flags_t v66;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = mxcsr;
    uint128_t v6 = xmm8;
    uint128_t v7 = xmm2;
    uint128_t v8 = xmm0;
    uint128_t v9 = xmm3;
    uint128_t v10 = xmm1;
    uint128_t v11 = xmm6;
    uint128_t v12 = xmm7;
    uint64_t v13 = rax;
    uint128_t v14 = xmm5;
    uint128_t v15 = xmm4;
    while (true) {
        v16 = v1 - 0x88;
        if (v16 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v13;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v8;
        *(uint64_t*)(v1 + 0x20) = v10;
        *(uint64_t*)(v1 + 0x28) = v7;
        *(uint64_t*)(v1 + 0x30) = v9;
        *(uint64_t*)(v1 + 0x38) = v15;
        *(uint64_t*)(v1 + 0x40) = v14;
        *(uint64_t*)(v1 + 0x48) = v11;
        *(uint64_t*)(v1 + 0x50) = v12;
        *(uint64_t*)(v1 + 0x58) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v13 = *(uint64_t*)(unknown_rsp_799320 + 8);
        v4 = *(uint64_t*)(unknown_rsp_799320 + 0x10);
        v8 = (uint128_t)*(uint64_t*)(unknown_rsp_799320 + 0x18);
        v10 = (uint128_t)*(uint64_t*)(unknown_rsp_799320 + 0x20);
        v7 = (uint128_t)*(uint64_t*)(unknown_rsp_799320 + 0x28);
        v9 = (uint128_t)*(uint64_t*)(unknown_rsp_799320 + 0x30);
        v15 = (uint128_t)*(uint64_t*)(unknown_rsp_799320 + 0x38);
        v14 = (uint128_t)*(uint64_t*)(unknown_rsp_799320 + 0x40);
        v11 = (uint128_t)*(uint64_t*)(unknown_rsp_799320 + 0x48);
        v12 = (uint128_t)*(uint64_t*)(unknown_rsp_799320 + 0x50);
        v6 = (uint128_t)*(uint64_t*)(unknown_rsp_799320 + 0x58);
        v1 = unknown_rsp_799320;
        v2 = unknown_r14_799320;
        v3 = unknown_rbp_799320;
        v5 = unknown_mxcsr_799320;
    }
    uint64_t v17 = v1 - 0x108;
    *(uint64_t*)(v1 - 8) = v3;
    if (v4 == 0 || (int64_t)*(uint64_t*)v4 < 2 || (int64_t)*(uint64_t*)(v4 + 8) < 2) return;
    flags_t v18 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm9=(uint128_t)g_aa93b0, src=(uint64_t)v6);
    if (__x86_cond_ae(v18)) return;
    uint128_t v19 = __x86_float_bits64_subtract__xmm2(mxcsr=v5, xmm2=v7, src=(uint64_t)v8);
    uint128_t v20 = __x86_float_bits64_subtract__xmm3(mxcsr=v5, xmm3=v9, src=(uint64_t)v10);
    uint128_t v21 = __x86_float_bits64_subtract__xmm6(mxcsr=v5, xmm6=v11, src=(uint64_t)v8);
    uint64_t v22 = v1 - 0x78;
    *(uint64_t*)v22 = v21;
    uint128_t v23 = __x86_float_bits64_subtract__xmm7(mxcsr=v5, xmm7=v12, src=(uint64_t)v10);
    uint128_t v24 = __x86_float_bits64_multiply__xmm7(mxcsr=v5, xmm7=v23, src=(uint64_t)v19);
    uint128_t v25 = __x86_float_bits64_multiply__xmm6(mxcsr=v5, xmm6=v21, src=(uint64_t)v20);
    uint128_t v26 = __x86_float_bits64_subtract__xmm7(mxcsr=v5, xmm7=v24, src=(uint64_t)v25);
    flags_t v27 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm9=(uint128_t)g_aa9360, src=(uint64_t)((uint64_t)v26 & 0x7fffffffffffffff));
    if (__x86_cond_a(v27)) return;
    uint64_t v28 = v1 + 8;
    *(uint64_t*)v28 = v13;
    uint64_t v29 = v1 + 0x58;
    *(uint64_t*)v29 = v6;
    uint64_t v30 = v1 - 0x68;
    *(uint64_t*)v30 = v19;
    uint64_t v31 = v1 - 0x70;
    *(uint64_t*)v31 = v20;
    uint64_t v32 = v1 - 0x10;
    *(uint64_t*)v32 = v23;
    uint64_t v33 = v1 - 0x60;
    *(uint64_t*)v33 = v26;
    uint64_t v34 = v1 + 0x10;
    *(uint64_t*)v34 = v4;
    uint64_t v35 = v7;
    uint64_t v36 = v1 - 0x18;
    *(uint64_t*)v36 = v35;
    uint64_t v37 = v1 - 0x20;
    *(uint64_t*)v37 = v10;
    uint64_t v38 = v1 - 0x28;
    *(uint64_t*)v38 = v12;
    uint64_t v39 = v8;
    uint64_t v40 = v1 - 0x30;
    *(uint64_t*)v40 = v39;
    uint64_t v41 = v1 - 0x38;
    *(uint64_t*)v41 = v11;
    uint64_t v42 = v1 - 0x40;
    *(uint64_t*)v42 = v9;
    uint64_t v43 = v1 - 0x48;
    *(uint64_t*)v43 = v14;
    uint64_t v44 = v1 - 0x50;
    *(uint64_t*)v44 = v15;
    *(uint64_t*)v17 = v39;
    uint64_t v45 = v1 - 0x100;
    *(uint64_t*)v45 = v35;
    uint64_t v46 = math_archMin(v13, v4, v26 & 0x7fffffffffffffff) /* arguments inferred */;
    uint64_t v47 = v1 - 0xf8;
    uint64_t v48 = v1 - 0xb8;
    *(uint64_t*)v48 = *(uint64_t*)v47;
    *(uint64_t*)v17 = *(uint64_t*)v44;
    *(uint64_t*)v45 = *(uint64_t*)v41;
    uint64_t v49 = math_archMin(v46) /* arguments inferred */;
    *(uint64_t*)v17 = *(uint64_t*)v48;
    *(uint64_t*)v45 = *(uint64_t*)v47;
    uint64_t v50 = math_archMin(v49) /* arguments inferred */;
    *(uint64_t*)(v1 - 0xc0) = *(uint64_t*)v47;
    *(uint64_t*)v17 = *(uint64_t*)v40;
    *(uint64_t*)v45 = *(uint64_t*)v36;
    uint64_t v51 = math_archMax(v50) /* arguments inferred */;
    uint64_t v52 = v1 - 0xc8;
    *(uint64_t*)v52 = *(uint64_t*)v47;
    *(uint64_t*)v17 = *(uint64_t*)v44;
    *(uint64_t*)v45 = *(uint64_t*)v41;
    uint64_t v53 = math_archMax(v51) /* arguments inferred */;
    *(uint64_t*)v17 = *(uint64_t*)v52;
    *(uint64_t*)v45 = *(uint64_t*)v47;
    uint64_t v54 = math_archMax(v53) /* arguments inferred */;
    *(uint64_t*)(v1 - 0xd0) = *(uint64_t*)v47;
    *(uint64_t*)v17 = *(uint64_t*)v37;
    *(uint64_t*)v45 = *(uint64_t*)v42;
    uint64_t v55 = math_archMin(v54) /* arguments inferred */;
    uint64_t v56 = v1 - 0xd8;
    *(uint64_t*)v56 = *(uint64_t*)v47;
    *(uint64_t*)v17 = *(uint64_t*)v43;
    *(uint64_t*)v45 = *(uint64_t*)v38;
    uint64_t v57 = math_archMin(v55) /* arguments inferred */;
    *(uint64_t*)v17 = *(uint64_t*)v56;
    *(uint64_t*)v45 = *(uint64_t*)v47;
    uint64_t v58 = math_archMin(v57) /* arguments inferred */;
    *(uint64_t*)(v1 - 0xe0) = *(uint64_t*)v47;
    *(uint64_t*)v17 = *(uint64_t*)v37;
    *(uint64_t*)v45 = *(uint64_t*)v42;
    uint64_t v59 = math_archMax(v58) /* arguments inferred */;
    uint64_t v60 = v1 - 0xe8;
    *(uint64_t*)v60 = *(uint64_t*)v47;
    *(uint64_t*)v17 = *(uint64_t*)v43;
    *(uint64_t*)v45 = *(uint64_t*)v38;
    uint64_t v61 = math_archMax(v59) /* arguments inferred */;
    *(uint64_t*)v17 = *(uint64_t*)v60;
    *(uint64_t*)v45 = *(uint64_t*)v47;
    math_archMax(v61) /* arguments inferred */;
    *(uint64_t*)(v1 - 0xf0) = *(uint64_t*)v47;
    uint8_t v62 = g_193afc3;
    uint64_t v63 = v62;
    flags_t v64 = __flags_x86_logic_and32((uint32_t)v62, (uint32_t)v62);
    if (v62 == 0) {
        math_Floor(v63) /* arguments inferred */;
        uint8_t v65 = g_193afc3;
        v63 = v65;
        v66 = __flags_x86_logic_and32((uint32_t)v65, (uint32_t)v65);
    } else {
        __opaque("instruction semantics are not implemented");
        v66 = v64;
    }
    *(uint64_t*)v36 = (uint64_t)unknown_xmm2_798cbc;
    if (__x86_cond_e(v66)) {
        math_Floor(v63) /* arguments inferred */;
        uint8_t v67 = g_193afc3;
        v63 = v67;
        v68 = (uint128_t)*(uint64_t*)v36;
        v66 = __flags_x86_logic_and32((uint32_t)v67, (uint32_t)v67);
    } else {
        __opaque("instruction semantics are not implemented");
        v68 = unknown_xmm2_798cbc;
    }
    *(uint64_t*)v38 = (uint64_t)unknown_xmm3_798cf3;
    if (__x86_cond_e(v66)) {
        math_Ceil(v63) /* arguments inferred */;
        uint8_t v69 = g_193afc3;
        v63 = v69;
        v68 = (uint128_t)*(uint64_t*)v36;
        v70 = (uint128_t)*(uint64_t*)v38;
        v66 = __flags_x86_logic_and32((uint32_t)v69, (uint32_t)v69);
    } else {
        __opaque("instruction semantics are not implemented");
        v70 = unknown_xmm3_798cf3;
    }
    if (__x86_cond_e(v66)) {
        *(uint64_t*)v41 = (uint64_t)unknown_xmm4_798d33;
        v63 = math_Ceil(v63) /* arguments inferred */;
        v68 = (uint128_t)*(uint64_t*)v36;
        v70 = (uint128_t)*(uint64_t*)v38;
        v71 = (uint128_t)*(uint64_t*)v41;
    } else {
        __opaque("instruction semantics are not implemented");
        v71 = unknown_xmm4_798d33;
    }
    uint64_t v72 = __x86_float_bits64_integer_bits64_to_signed_truncate__rcx(mxcsr=v5, src=(uint64_t)v68);
    if ((int64_t)v72 < 0) v72 = 0;
    uint64_t v73 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v5, src=(uint64_t)v70);
    if ((int64_t)v73 < 0) v73 = 0;
    uint64_t v74 = v1 - 0x98;
    *(uint64_t*)v74 = v72;
    uint64_t v75 = __x86_float_bits64_integer_bits64_to_signed_truncate__rbx(mxcsr=v5, src=(uint64_t)unknown_xmm5_798d6d);
    uint64_t *v76 = *(uint64_t **)v28;
    uint64_t v77 = v76[1];
    uint64_t v78 = (int64_t)v77 < (int64_t)v75 ? v77 : v75;
    uint64_t v79 = v1 - 0xb0;
    *(uint64_t*)v79 = v78;
    uint64_t v80 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdi(mxcsr=v5, src=(uint64_t)v71);
    uint64_t v81 = *v76;
    uint64_t v82 = (int64_t)v81 < (int64_t)v80 ? v81 : v80;
    uint64_t v83 = v1 - 0xa0;
    *(uint64_t*)v83 = v82;
    uint128_t v84 = __x86_float_bits64_divide__xmm0(mxcsr=v5, xmm0=(uint128_t)g_aa9838, src=(uint64_t)*(uint64_t*)v33);
    uint64_t v85 = v1 - 0x80;
    *(uint64_t*)v85 = v84;
    uint128_t v86 = (uint128_t)*(uint64_t*)v30;
    uint128_t v87 = (uint128_t)*(uint64_t*)v31;
    uint128_t v88 = (uint128_t)*(uint64_t*)v32;
    uint128_t v89 = (uint128_t)*(uint64_t*)v22;
    uint128_t v90 = (uint128_t)*(uint64_t*)v40;
    uint128_t v91 = (uint128_t)*(uint64_t*)v37;
    while ((int64_t)v73 < (int64_t)v78) {
        uint64_t v92 = v1 - 0xa8;
        *(uint64_t*)v92 = v73;
        uint128_t v93 = __x86_float_bits64_integer_bits64_from_signed__xmm7(mxcsr=v5, xmm7=0, src=v73);
        v94 = (uint128_t)g_aa9648;
        uint128_t v95 = __x86_float_bits64_add__xmm7(mxcsr=v5, xmm7=v93, src=(uint64_t)v94);
        v96 = __x86_float_bits64_subtract__xmm7(mxcsr=v5, xmm7=v95, src=(uint64_t)v91);
        *(uint64_t*)v16 = v96;
        v97 = (*v76 * v73) << 2;
        uint64_t v98 = v1 - 0x58;
        *(uint64_t*)v98 = v97;
        v99 = v72;
        while ((int64_t)v99 < (int64_t)v82) {
            uint128_t v100 = __x86_float_bits64_integer_bits64_from_signed__xmm9(mxcsr=v5, xmm9=0, src=v99);
            uint128_t v101 = __x86_float_bits64_add__xmm9(mxcsr=v5, xmm9=v100, src=(uint64_t)v94);
            uint128_t v102 = __x86_float_bits64_subtract__xmm9(mxcsr=v5, xmm9=v101, src=(uint64_t)v90);
            uint128_t v103 = __x86_float_bits64_multiply__xmm9(mxcsr=v5, xmm9=v102, src=(uint64_t)v88);
            uint128_t v104 = __x86_float_bits64_multiply__xmm7(mxcsr=v5, xmm7=v96, src=(uint64_t)v89);
            uint128_t v105 = __x86_float_bits64_subtract__xmm9(mxcsr=v5, xmm9=v103, src=(uint64_t)v104);
            uint128_t v106 = __x86_float_bits64_multiply__xmm9(mxcsr=v5, xmm9=v105, src=(uint64_t)v84);
            flags_t v107 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm7=0, src=(uint64_t)v106);
            if (!__x86_cond_a(v107)) {
                uint128_t v108 = (uint128_t)g_aa9838;
                flags_t v109 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm9=v106, src=(uint64_t)v108);
                if (!__x86_cond_a(v109)) {
                    uint128_t v110 = __x86_float_bits64_multiply__xmm11(mxcsr=v5, xmm11=v96, src=(uint64_t)v86);
                    uint128_t v111 = __x86_float_bits64_multiply__xmm10(mxcsr=v5, xmm10=v102, src=(uint64_t)v87);
                    uint128_t v112 = __x86_float_bits64_subtract__xmm11(mxcsr=v5, xmm11=v110, src=(uint64_t)v111);
                    uint128_t v113 = __x86_float_bits64_multiply__xmm11(mxcsr=v5, xmm11=v112, src=(uint64_t)v84);
                    flags_t v114 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm7=0, src=(uint64_t)v113);
                    if (!__x86_cond_a(v114)) {
                        flags_t v115 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm11=v113, src=(uint64_t)v108);
                        if (__x86_cond_be(v115)) {
                            uint64_t v116 = v1 - 0x90;
                            *(uint64_t*)v116 = v99;
                            main_texSample(*(uint64_t*)v34, v78, v99, v82, v76, v97) /* arguments inferred */;
                            uint128_t v117 = __result_xmm3();
                            uint128_t v118 = __result_xmm2();
                            uint128_t v119 = __result_xmm1();
                            uint128_t v120 = __result_xmm0();
                            uint128_t v121 = __x86_float_bits64_multiply__xmm3(mxcsr=v5, xmm3=v117, src=(uint64_t)*(uint64_t*)v29);
                            flags_t v122 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm5=(uint128_t)g_aa93b0, src=(uint64_t)v121);
                            if (__x86_cond_b(v122)) {
                                v99 = *(uint64_t*)v116;
                                uint64_t v123 = *(uint64_t*)v98;
                                uint64_t v124 = v123 + v99 * 4;
                                flags_t v125 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm3=v121, src=(uint64_t)g_aa9818);
                                if (__x86_cond_b(v125)) {
                                    v76 = *(uint64_t **)v28;
                                    uint64_t *v126 = v76 + 2 /* 0x10 bytes */;
                                    uint64_t *v127 = v76 + 3 /* 0x18 bytes */;
                                    if (*v127 <= v124) {
                                        runtime_panicIndex(v124, v123, *v127, *v126, v76) /* arguments inferred */;
                                        __no_fallthrough(); /* inferred after call */
                                    }
                                    uint128_t v128 = __x86_float_bits64_subtract__xmm7(mxcsr=v5, xmm7=(uint128_t)g_aa9838, src=(uint64_t)v121);
                                    uint64_t v129 = *v126 + v124;
                                    uint128_t v130 = __x86_float_bits64_integer_bits32_from_signed__xmm8(mxcsr=v5, xmm8=0, src=(uint32_t)*(uint8_t*)v129);
                                    uint128_t v131 = __x86_float_bits64_multiply__xmm8(mxcsr=v5, xmm8=v130, src=(uint64_t)v128);
                                    uint128_t v132 = __x86_float_bits64_multiply__xmm2(mxcsr=v5, xmm2=v118, src=(uint64_t)v121);
                                    uint128_t v133 = __x86_float_bits64_add__xmm2(mxcsr=v5, xmm2=v132, src=(uint64_t)v131);
                                    v94 = (uint128_t)g_aa9648;
                                    uint128_t v134 = __x86_float_bits64_add__xmm2(mxcsr=v5, xmm2=v133, src=(uint64_t)v94);
                                    *(uint8_t*)v129 = __x86_float_bits64_integer_bits32_to_signed_truncate__r8(mxcsr=v5, src=(uint64_t)v134);
                                    if (*v127 <= v124 + 1) {
                                        runtime_panicIndex(v124 + 1, v123, *v127, *v126, v76, v124 + 1) /* arguments inferred */;
                                        __no_fallthrough(); /* inferred after call */
                                    }
                                    uint8_t *v135 = (uint8_t *)(v124 + *v126 + 1);
                                    uint128_t v136 = __x86_float_bits64_integer_bits32_from_signed__xmm2(mxcsr=v5, xmm2=0, src=(uint32_t)*v135);
                                    uint128_t v137 = __x86_float_bits64_multiply__xmm2(mxcsr=v5, xmm2=v136, src=(uint64_t)v128);
                                    uint128_t v138 = __x86_float_bits64_multiply__xmm1(mxcsr=v5, xmm1=v119, src=(uint64_t)v121);
                                    uint128_t v139 = __x86_float_bits64_add__xmm1(mxcsr=v5, xmm1=v138, src=(uint64_t)v137);
                                    uint128_t v140 = __x86_float_bits64_add__xmm1(mxcsr=v5, xmm1=v139, src=(uint64_t)v94);
                                    *v135 = __x86_float_bits64_integer_bits32_to_signed_truncate__r8(mxcsr=v5, src=(uint64_t)v140);
                                    if (*v127 <= v124 + 2) {
                                        runtime_panicIndex(v124 + 2, v123, *v127, v124 + 2, v76, *v126) /* arguments inferred */;
                                        __no_fallthrough(); /* inferred after call */
                                    }
                                    uint8_t *v141 = (uint8_t *)(v124 + *v126 + 2);
                                    uint128_t v142 = __x86_float_bits64_integer_bits32_from_signed__xmm2(mxcsr=v5, xmm2=0, src=(uint32_t)*v141);
                                    uint128_t v143 = __x86_float_bits64_multiply__xmm2(mxcsr=v5, xmm2=v142, src=(uint64_t)v128);
                                    uint128_t v144 = __x86_float_bits64_multiply__xmm0(mxcsr=v5, xmm0=v120, src=(uint64_t)v121);
                                    uint128_t v145 = __x86_float_bits64_add__xmm0(mxcsr=v5, xmm0=v144, src=(uint64_t)v143);
                                    uint128_t v146 = __x86_float_bits64_add__xmm0(mxcsr=v5, xmm0=v145, src=(uint64_t)v94);
                                    *v141 = __x86_float_bits64_integer_bits32_to_signed_truncate__rdi(mxcsr=v5, src=(uint64_t)v146);
                                    if (*v127 <= v124 + 3) {
                                        runtime_panicIndex(v124 + 3, v123, *v127, *v126, v76, v124 + 3) /* arguments inferred */;
                                        __no_fallthrough(); /* inferred after call */
                                    }
                                    *(uint8_t*)(v124 + *v126 + 3) = 0xff;
                                    v72 = *(uint64_t*)v74;
                                    v73 = *(uint64_t*)v92;
                                    v78 = *(uint64_t*)v79;
                                    v82 = *(uint64_t*)v83;
                                    v97 = *(uint64_t*)v98;
                                    v84 = (uint128_t)*(uint64_t*)v85;
                                    v86 = (uint128_t)*(uint64_t*)v30;
                                    v87 = (uint128_t)*(uint64_t*)v31;
                                    v88 = (uint128_t)*(uint64_t*)v32;
                                    v89 = (uint128_t)*(uint64_t*)v22;
                                    v90 = (uint128_t)*(uint64_t*)v40;
                                    v91 = (uint128_t)*(uint64_t*)v37;
                                    v96 = (uint128_t)*(uint64_t*)v16;
                                } else {
                                    v76 = *(uint64_t **)v28;
                                    uint64_t *v147 = v76 + 3 /* 0x18 bytes */;
                                    uint64_t *v148 = v76 + 2 /* 0x10 bytes */;
                                    uint64_t v149 = *v148;
                                    if (*v147 <= v124) {
                                        runtime_panicIndex(v124, v123, *v147, v149, v76) /* arguments inferred */;
                                        __no_fallthrough(); /* inferred after call */
                                    }
                                    uint128_t v150 = (uint128_t)g_aa9648;
                                    uint128_t v151 = __x86_float_bits64_add__xmm2(mxcsr=v5, xmm2=v118, src=(uint64_t)v150);
                                    *(uint8_t*)(v149 + v124) = __x86_float_bits64_integer_bits32_to_signed_truncate__r8(mxcsr=v5, src=(uint64_t)v151);
                                    if (*v147 <= v124 + 1) {
                                        runtime_panicIndex(v124 + 1, v123, *v147, *v148, v76, v124 + 1) /* arguments inferred */;
                                        __no_fallthrough(); /* inferred after call */
                                    }
                                    uint128_t v152 = __x86_float_bits64_add__xmm1(mxcsr=v5, xmm1=v119, src=(uint64_t)v150);
                                    uint8_t v153 = __x86_float_bits64_integer_bits32_to_signed_truncate__r8(mxcsr=v5, src=(uint64_t)v152);
                                    *(uint8_t*)(v124 + *v148 + 1) = v153;
                                    if (*v147 <= v124 + 2) {
                                        runtime_panicIndex(v124 + 2, v123, *v147, *v148, v76, v124 + 2) /* arguments inferred */;
                                        __no_fallthrough(); /* inferred after call */
                                    }
                                    uint128_t v154 = __x86_float_bits64_add__xmm0(mxcsr=v5, xmm0=v120, src=(uint64_t)v150);
                                    uint8_t v155 = __x86_float_bits64_integer_bits32_to_signed_truncate__r8(mxcsr=v5, src=(uint64_t)v154);
                                    *(uint8_t*)(v124 + *v148 + 2) = v155;
                                    if (*v147 <= v124 + 3) {
                                        runtime_panicIndex(v124 + 3, v123, *v147, *v148, v76, v124 + 3) /* arguments inferred */;
                                        __no_fallthrough(); /* inferred after call */
                                    }
                                    *(uint8_t*)(v124 + *v148 + 3) = 0xff;
                                    v72 = *(uint64_t*)v74;
                                    v73 = *(uint64_t*)v92;
                                    v78 = *(uint64_t*)v79;
                                    v82 = *(uint64_t*)v83;
                                    v97 = *(uint64_t*)v98;
                                    v84 = (uint128_t)*(uint64_t*)v85;
                                    v86 = (uint128_t)*(uint64_t*)v30;
                                    v87 = (uint128_t)*(uint64_t*)v31;
                                    v88 = (uint128_t)*(uint64_t*)v32;
                                    v89 = (uint128_t)*(uint64_t*)v22;
                                    v90 = (uint128_t)*(uint64_t*)v40;
                                    v91 = (uint128_t)*(uint64_t*)v37;
                                    v94 = (uint128_t)g_aa9648;
                                    v96 = (uint128_t)*(uint64_t*)v16;
                                }
                            } else {
                                v72 = *(uint64_t*)v74;
                                v99 = *(uint64_t*)v116;
                                v73 = *(uint64_t*)v92;
                                v78 = *(uint64_t*)v79;
                                v76 = *(uint64_t **)v28;
                                v82 = *(uint64_t*)v83;
                                v97 = *(uint64_t*)v98;
                                v84 = (uint128_t)*(uint64_t*)v85;
                                v86 = (uint128_t)*(uint64_t*)v30;
                                v87 = (uint128_t)*(uint64_t*)v31;
                                v88 = (uint128_t)*(uint64_t*)v32;
                                v89 = (uint128_t)*(uint64_t*)v22;
                                v90 = (uint128_t)*(uint64_t*)v40;
                                v91 = (uint128_t)*(uint64_t*)v37;
                                v94 = (uint128_t)g_aa9648;
                                v96 = (uint128_t)*(uint64_t*)v16;
                            }
                        }
                    }
                }
            }
            v99 = v99 + 1;
        }
        v73 = v73 + 1;
        v63 = v72;
    }
    return v63;
}
