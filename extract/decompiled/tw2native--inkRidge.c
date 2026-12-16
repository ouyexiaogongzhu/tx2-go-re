// assumes: go_internal_amd64 at 23 calls with inferred arguments; the return value is not shown: every call in the image (6 sites) overwrites the result registers before reading them
void main_inkRidge(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint64_t g_aa9f48, g_aa9988, g_aa95d0, g_aa9510, g_aa9648, g_aaa418, g_aa9d08, g_aa9a18, g_aaa458, g_aa9468, g_aaa060, g_aa9ac8, g_aa9408, g_aa9c18, g_aa95a8, g_aa9560, g_aa98d8, g_aa97c8, g_aa95e8, g_aa9a98, g_aa9bd8, g_aa99d8, g_aa98c0, g_aa9838, g_aa9b38, g_aa9958, g_aa9ad8;
    uint64_t v15, v45, v73, v94, v109, v110, v111, v153, v181, v188, v201, v215, v219, v256, v258;
    uint128_t v54, v62, v71, v103, v105, v108, v151, v152, v187, v200, v218, v242, v243, v248, v250, v253;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint128_t v4 = xmm0;
    uint128_t v5 = xmm1;
    uint128_t v6 = xmm3;
    uint128_t v7 = xmm4;
    uint64_t v8 = rbx;
    uint128_t v9 = xmm2;
    uint128_t v10 = xmm5;
    uint32_t v11 = rcx;
    uint64_t v12 = rax;
    uint128_t v13 = xmm6;
    uint64_t v14 = mxcsr;
    while (true) {
        v15 = v1 - 0xf8;
        if (v15 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v12;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v5;
        *(uint64_t*)(v1 + 0x20) = v9;
        *(uint64_t*)(v1 + 0x28) = v6;
        *(uint64_t*)(v1 + 0x30) = v7;
        *(uint64_t*)(v1 + 0x38) = v8;
        *(uint32_t*)(v1 + 0x40) = v11;
        *(uint64_t*)(v1 + 0x48) = v10;
        *(uint64_t*)(v1 + 0x50) = v13;
        runtime_morestack_noctxt(/* unknown arguments */);
        v12 = *(uint64_t*)(unknown_rsp_78c0b0 + 8);
        v4 = (uint128_t)*(uint64_t*)(unknown_rsp_78c0b0 + 0x10);
        v5 = (uint128_t)*(uint64_t*)(unknown_rsp_78c0b0 + 0x18);
        v9 = (uint128_t)*(uint64_t*)(unknown_rsp_78c0b0 + 0x20);
        v6 = (uint128_t)*(uint64_t*)(unknown_rsp_78c0b0 + 0x28);
        v7 = (uint128_t)*(uint64_t*)(unknown_rsp_78c0b0 + 0x30);
        v8 = *(uint64_t*)(unknown_rsp_78c0b0 + 0x38);
        v11 = *(uint32_t*)(unknown_rsp_78c0b0 + 0x40);
        v10 = (uint128_t)*(uint64_t*)(unknown_rsp_78c0b0 + 0x48);
        v13 = (uint128_t)*(uint64_t*)(unknown_rsp_78c0b0 + 0x50);
        v1 = unknown_rsp_78c0b0;
        v2 = unknown_r14_78c0b0;
        v3 = unknown_rbp_78c0b0;
        v14 = unknown_mxcsr_78c0b0;
    }
    uint64_t v16 = v1 - 0x178;
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v17 = v1 + 0x10;
    *(uint64_t*)v17 = v4;
    uint64_t v18 = v1 + 0x18;
    *(uint64_t*)v18 = v5;
    uint64_t v19 = v1 + 0x28;
    *(uint64_t*)v19 = v6;
    uint64_t v20 = v1 + 0x30;
    *(uint64_t*)v20 = v7;
    uint64_t v21 = v1 + 0x38;
    *(uint64_t*)v21 = v8;
    uint64_t v22 = v1 + 0x20;
    *(uint64_t*)v22 = v9;
    uint64_t v23 = v1 + 0x48;
    *(uint64_t*)v23 = v10;
    uint64_t v24 = v1 - 0x12c;
    *(uint32_t*)v24 = v11;
    uint64_t v25 = v1 + 8;
    *(uint64_t*)v25 = v12;
    *(uint64_t*)(v1 - 0x58) = v13;
    uint64_t v26 = v1 - 0x60;
    *(uint64_t*)v26 = *(uint64_t*)v12;
    uint32_t v27 = v8 * 0x165667b1 + 0x16d26e49;
    uint32_t v28 = (v27 ^ (uint32_t)((int32_t)v27 >> 13)) * 0x4bf19f61;
    uint32_t v29 = (uint32_t)((int32_t)v28 >> 16) ^ v28;
    uint128_t v30 = __x86_float_bits64_integer_bits64_from_signed__xmm7(mxcsr=v14, xmm7=0, src=(uint64_t)(v29 - (uint32_t)(((uint64_t)v29 * 0xd1b71759) >> 0x2d) * 0x2710));
    uint128_t v31 = __x86_float_bits64_divide__xmm7(mxcsr=v14, xmm7=v30, src=(uint64_t)g_aa9f48);
    uint128_t v32 = __x86_float_bits64_multiply__xmm9(mxcsr=v14, xmm9=(uint128_t)g_aa9988, src=(uint64_t)v31);
    uint64_t v33 = __x86_float_bits64_integer_bits64_to_signed_truncate__rsi(mxcsr=v14, src=(uint64_t)v32);
    uint64_t v34 = v1 - 0x68;
    *(uint64_t*)v34 = v33;
    *(uint64_t*)v15 = v33 + 5;
    uint64_t v35 = runtime_makeslice(&g_7dd880, 0, v33 + 5, 0x116d26e49, v33, v33 + 5) /* arguments inferred */;
    uint64_t v36 = *(uint64_t*)v34 + 3;
    uint64_t v37 = v1 - 0x88;
    *(uint64_t*)v37 = v36;
    uint64_t *v38 = *(uint64_t **)v25;
    uint64_t v39 = *(uint64_t*)v21;
    uint128_t v40 = (uint128_t)*(uint64_t*)v19;
    uint128_t v41 = (uint128_t)*(uint64_t*)v20;
    uint64_t v42 = *(uint64_t*)v15;
    uint64_t v43 = 0;
    uint64_t v44 = 0;
    while (true) {
        v45 = v1 - 0x100;
        *(uint64_t*)v45 = v43;
        if ((int64_t)v44 >= (int64_t)v36) break;
        uint64_t v46 = v39 + v39 * 2;
        uint128_t v47 = __x86_float_bits64_integer_bits64_from_signed__xmm2(mxcsr=v14, xmm2=0, src=*v38 + 0x78);
        uint32_t v48 = (v39 + v46 * 4 + v44) * 0x165667b1 + 0x777ec18d;
        uint32_t v49 = (v48 ^ (uint32_t)((int32_t)v48 >> 13)) * 0x4bf19f61;
        uint32_t v50 = (uint32_t)((int32_t)v49 >> 16) ^ v49;
        uint128_t v51 = __x86_float_bits64_integer_bits64_from_signed__xmm3(mxcsr=v14, xmm3=0, src=(uint64_t)(v50 - (uint32_t)(((uint64_t)v50 * 0xd1b71759) >> 0x2d) * 0x2710));
        uint128_t v52 = (uint128_t)g_aa9f48;
        uint128_t v53 = __x86_float_bits64_divide__xmm3(mxcsr=v14, xmm3=v51, src=(uint64_t)v52);
        v54 = __x86_float_bits64_multiply__xmm3(mxcsr=v14, xmm3=v53, src=(uint64_t)v47);
        uint32_t v55 = (v39 + v46 * 2 + v44) * 0x165667b1 - 0x49d9e4fb;
        uint32_t v56 = (v55 ^ (uint32_t)((int32_t)v55 >> 13)) * 0x4bf19f61;
        uint32_t v57 = (uint32_t)((int32_t)v56 >> 16) ^ v56;
        uint128_t v58 = __x86_float_bits64_integer_bits64_from_signed__xmm2(mxcsr=v14, xmm2=0, src=(uint64_t)(v57 - (uint32_t)(((uint64_t)v57 * 0xd1b71759) >> 0x2d) * 0x2710));
        uint128_t v59 = __x86_float_bits64_divide__xmm2(mxcsr=v14, xmm2=v58, src=(uint64_t)v52);
        uint128_t v60 = __x86_float_bits64_multiply__xmm2(mxcsr=v14, xmm2=v59, src=(uint64_t)g_aa95d0);
        uint128_t v61 = __x86_float_bits64_add__xmm2(mxcsr=v14, xmm2=v60, src=(uint64_t)g_aa9510);
        v62 = __x86_float_bits64_multiply__xmm2(mxcsr=v14, xmm2=v61, src=(uint64_t)v41);
        uint32_t v63 = (v39 + v39 * 4 + v44) * 0x165667b1 - 0x5adc61e1;
        uint32_t v64 = (v63 ^ (uint32_t)((int32_t)v63 >> 13)) * 0x4bf19f61;
        uint32_t v65 = (uint32_t)((int32_t)v64 >> 16) ^ v64;
        uint128_t v66 = __x86_float_bits64_integer_bits64_from_signed__xmm7(mxcsr=v14, xmm7=0, src=(uint64_t)(v65 - (uint32_t)(((uint64_t)v65 * 0xd1b71759) >> 0x2d) * 0x2710));
        uint128_t v67 = __x86_float_bits64_divide__xmm7(mxcsr=v14, xmm7=v66, src=(uint64_t)v52);
        uint128_t v68 = (uint128_t)g_aa9648;
        uint128_t v69 = __x86_float_bits64_multiply__xmm7(mxcsr=v14, xmm7=v67, src=(uint64_t)v68);
        uint128_t v70 = __x86_float_bits64_add__xmm7(mxcsr=v14, xmm7=v69, src=(uint64_t)v68);
        v71 = __x86_float_bits64_multiply__xmm7(mxcsr=v14, xmm7=v70, src=(uint64_t)v40);
        uint64_t v72 = v43 + 1;
        if (v42 >= v72) {
            v73 = v43;
            v43 = v72;
        } else {
            uint64_t v74 = v1 - 0xa8;
            *(uint64_t*)v74 = v44;
            uint64_t v75 = v1 - 0x70;
            *(uint64_t*)v75 = v54;
            uint64_t v76 = v1 - 0xa0;
            *(uint64_t*)v76 = v62;
            uint64_t v77 = v1 - 0x98;
            *(uint64_t*)v77 = v71;
            uint64_t v78;
            v35 = runtime_growslice(&g_7dd880, v35, v43, &rbx=v78, &rcx=v42) /* arguments inferred */;
            v43 = v78 + 1;
            v36 = *(uint64_t*)v37;
            v73 = *(uint64_t*)v45;
            v38 = *(uint64_t **)v25;
            v39 = *(uint64_t*)v21;
            v40 = (uint128_t)*(uint64_t*)v19;
            v41 = (uint128_t)*(uint64_t*)v20;
            v62 = (uint128_t)*(uint64_t*)v76;
            v54 = (uint128_t)*(uint64_t*)v75;
            v71 = (uint128_t)*(uint64_t*)v77;
            v44 = *(uint64_t*)v74;
        }
        uint128_t v79 = __x86_float_bits64_add__xmm3(mxcsr=v14, xmm3=v54, src=(uint64_t)g_aaa418);
        uint64_t v80 = v35 + (v73 + v73 * 2) * 8;
        *(uint64_t*)v80 = v79;
        *(uint64_t*)(v80 + 8) = v62;
        *(uint64_t*)(v80 + 0x10) = v71;
        v44 = v44 + 1;
    }
    uint64_t v81 = v1 - 0x30;
    *(uint64_t*)v81 = v35;
    uint128_t v82 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v14, xmm0=0, src=*(uint64_t*)v26);
    uint128_t v83 = __x86_float_bits64_add__xmm1(mxcsr=v14, xmm1=(uint128_t)g_aa9d08, src=(uint64_t)v82);
    uint128_t v84 = __x86_float_bits64_divide__xmm1(mxcsr=v14, xmm1=v83, src=(uint64_t)g_aa9a18);
    uint64_t v85 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v14, src=(uint64_t)v84);
    *(uint64_t*)v26 = v85;
    uint64_t v86 = v1 - 0xf0;
    *(uint64_t*)v86 = v85 + 2;
    uint64_t v89;
    uint64_t v88;
    uint64_t v87 = runtime_makeslice(&g_7c2200, v85 + 2, v85 + 2, v39, v38, &rdi=v89, &rsi=v88) /* arguments inferred */;
    uint64_t v90 = v1 - 0x10;
    *(uint64_t*)v90 = v87;
    uint64_t v91 = runtime_makeslice(&g_7c2200, *(uint64_t*)v86, *(uint64_t*)v86, /*?*/ v89, /*?*/ v88) /* arguments inferred */;
    uint64_t v92 = v1 - 0x18;
    *(uint64_t*)v92 = v91;
    uint64_t v93 = 0;
    while (true) {
        v94 = *(uint64_t*)v86;
        if ((int64_t)v93 >= (int64_t)v94) break;
        uint64_t v95 = v1 - 0xb0;
        *(uint64_t*)v95 = v93;
        uint128_t v96 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v14, xmm0=0, src=v93);
        uint128_t v97 = __x86_float_bits64_multiply__xmm0(mxcsr=v14, xmm0=v96, src=(uint64_t)g_aa9a18);
        uint128_t v98 = __x86_float_bits64_add__xmm0(mxcsr=v14, xmm0=v97, src=(uint64_t)g_aaa458);
        uint128_t v99 = __x86_float_bits64_multiply__xmm3(mxcsr=v14, xmm3=(uint128_t)g_aa9468, src=(uint64_t)*(uint64_t*)v17);
        uint128_t v100 = __x86_float_bits64_subtract__xmm0(mxcsr=v14, xmm0=v98, src=(uint64_t)v99);
        uint64_t v101 = v1 - 0x80;
        *(uint64_t*)v101 = v100;
        math_sin(*(uint64_t*)v21) /* arguments inferred */;
        uint128_t v102 = __result_xmm0();
        v103 = (uint128_t)*(uint64_t*)v19;
        uint128_t v104 = __x86_float_bits64_multiply__xmm1(mxcsr=v14, xmm1=(uint128_t)g_aa9510, src=(uint64_t)v103);
        v105 = (uint128_t)g_aa9648;
        uint128_t v106 = __x86_float_bits64_multiply__xmm0(mxcsr=v14, xmm0=v102, src=(uint64_t)v105);
        uint128_t v107 = __x86_float_bits64_add__xmm0(mxcsr=v14, xmm0=v106, src=(uint64_t)v105);
        v108 = __x86_float_bits64_multiply__xmm1(mxcsr=v14, xmm1=v104, src=(uint64_t)v107);
        v109 = *(uint64_t*)v45;
        if (v109 != 0) {
            v110 = *(uint64_t*)v81;
            v111 = 0;
            while (true) {
                *(uint64_t*)v34 = v111;
                uint64_t v112 = v1 - 0x20;
                *(uint64_t*)v112 = v110;
                uint64_t v113 = v1 - 0x78;
                *(uint64_t*)v113 = v108;
                uint64_t v114 = v1 - 0x70;
                *(uint64_t*)v114 = *(uint64_t*)(v110 + 0x10);
                uint128_t v115 = __x86_float_bits64_subtract__xmm3(mxcsr=v14, xmm3=(uint128_t)*(uint64_t*)v101, src=(uint64_t)*(uint64_t*)v110);
                uint128_t v116 = __x86_float_bits64_divide__xmm3(mxcsr=v14, xmm3=v115, src=*(uint64_t*)(v110 + 8));
                uint128_t v117 = __x86_float_bits64_multiply__xmm2(mxcsr=v14, xmm2=(uint128_t)g_aaa060 ^ v116, src=(uint64_t)v116);
                *(uint64_t*)v16 = v117;
                math_archExp(v109) /* arguments inferred */;
                v108 = __x86_float_bits64_multiply__xmm0(mxcsr=v14, xmm0=(uint128_t)*(uint64_t*)v114, src=*(uint64_t*)(v16 + 8));
                uint128_t v118 = (uint128_t)*(uint64_t*)v113;
                flags_t v119 = __x86_float_bits64_compare_unordered__flags(mxcsr=v14, xmm0=v108, src=(uint64_t)v118);
                if (!__x86_cond_a(v119)) v108 = v118;
                v111 = *(uint64_t*)v34 + 1;
                if ((int64_t)*(uint64_t*)v45 <= (int64_t)v111) break;
                v109 = *(uint64_t*)v112;
                v110 = v109 + 0x18;
            }
            v103 = (uint128_t)*(uint64_t*)v19;
            v105 = (uint128_t)g_aa9648;
        }
        uint128_t v120 = (uint128_t)*(uint64_t*)v101;
        uint128_t v121 = __x86_float_bits64_divide__xmm4(mxcsr=v14, xmm4=v120, src=(uint64_t)g_aa9ac8);
        uint64_t v122 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v14, src=(uint64_t)v121);
        uint64_t v123 = *(uint64_t*)v21;
        uint64_t v124 = v123 * 0x27d4eb2f;
        uint32_t v125 = (v122 + v123) * 0x165667b1 + v124 + 0x777ec18d;
        uint32_t v126 = ((uint32_t)((int32_t)v125 >> 13) ^ v125) * 0x4bf19f61;
        uint32_t v127 = v126 ^ (uint32_t)((int32_t)v126 >> 16);
        uint128_t v128 = __x86_float_bits64_integer_bits64_from_signed__xmm4(mxcsr=v14, xmm4=0, src=(uint64_t)(v127 - (uint32_t)(((uint64_t)v127 * 0xd1b71759) >> 0x2d) * 0x2710));
        uint128_t v129 = (uint128_t)g_aa9f48;
        uint128_t v130 = __x86_float_bits64_divide__xmm4(mxcsr=v14, xmm4=v128, src=(uint64_t)v129);
        uint128_t v131 = __x86_float_bits64_subtract__xmm4(mxcsr=v14, xmm4=v130, src=(uint64_t)v105);
        uint128_t v132 = __x86_float_bits64_multiply__xmm4(mxcsr=v14, xmm4=v131, src=(uint64_t)v103);
        uint128_t v133 = __x86_float_bits64_multiply__xmm4(mxcsr=v14, xmm4=v132, src=(uint64_t)g_aa9408);
        uint128_t v134 = __x86_float_bits64_add__xmm1(mxcsr=v14, xmm1=v108, src=(uint64_t)v133);
        uint128_t v135 = __x86_float_bits64_subtract__xmm4(mxcsr=v14, xmm4=(uint128_t)*(uint64_t*)v18, src=(uint64_t)v134);
        uint64_t v136 = *(uint64_t*)v95;
        uint64_t v137 = v136 * 8;
        *(uint64_t*)(*(uint64_t*)v90 + v137) = v135;
        uint128_t v138 = __x86_float_bits64_divide__xmm6(mxcsr=v14, xmm6=v120, src=(uint64_t)g_aa9c18);
        uint32_t v139 = v124 + (__x86_float_bits64_integer_bits64_to_signed_truncate__r9(mxcsr=v14, src=(uint64_t)v138) + v123 * 0x35) * 0x165667b1 - 0x49d9e4fb;
        uint32_t v140 = (v139 ^ (uint32_t)((int32_t)v139 >> 13)) * 0x4bf19f61;
        uint32_t v141 = (uint32_t)((int32_t)v140 >> 16) ^ v140;
        uint128_t v142 = __x86_float_bits64_integer_bits64_from_signed__xmm4(mxcsr=v14, xmm4=0, src=(uint64_t)(v141 - (uint32_t)(((uint64_t)v141 * 0xd1b71759) >> 0x2d) * 0x2710));
        uint128_t v143 = __x86_float_bits64_divide__xmm4(mxcsr=v14, xmm4=v142, src=(uint64_t)v129);
        uint128_t v144 = __x86_float_bits64_subtract__xmm4(mxcsr=v14, xmm4=v143, src=(uint64_t)v105);
        uint128_t v145 = __x86_float_bits64_multiply__xmm4(mxcsr=v14, xmm4=v144, src=(uint64_t)v103);
        uint128_t v146 = __x86_float_bits64_multiply__xmm4(mxcsr=v14, xmm4=v145, src=(uint64_t)g_aa95a8);
        uint128_t v147 = __x86_float_bits64_add__xmm4(mxcsr=v14, xmm4=v146, src=(uint64_t)*(uint64_t*)v22);
        v91 = *(uint64_t*)v92;
        *(uint64_t*)(v91 + v137) = v147;
        v93 = v136 + 1;
    }
    uint64_t v148 = *(uint64_t*)v26;
    uint64_t v149 = *(uint64_t*)v90;
    uint64_t v150 = 0;
    while ((int64_t)v150 < 2) {
        if (v94 == 0) {
            runtime_panicIndex(0) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        v151 = (uint128_t)*(uint64_t*)v149;
        v152 = (uint128_t)*(uint64_t*)v91;
        v153 = 1;
        while ((int64_t)v153 < (int64_t)(v148 + 1)) {
            if (v153 >= v94) {
                runtime_panicIndex(v153, v153, v94, v149, v148, v148 + 1) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint64_t v154 = v153 * 8;
            uint64_t *v155 = (uint64_t *)(v149 + v154);
            uint128_t v156 = (uint128_t)*v155;
            uint64_t *v157 = (uint64_t *)(v91 + v154);
            uint128_t v158 = (uint128_t)*v157;
            uint128_t v159 = (uint128_t)g_aa9560;
            uint128_t v160 = __x86_float_bits64_multiply__xmm0(mxcsr=v14, xmm0=v151, src=(uint64_t)v159);
            uint128_t v161 = __x86_float_bits64_multiply__xmm5(mxcsr=v14, xmm5=(uint128_t)g_aa9648, src=(uint64_t)v156);
            uint128_t v162 = __x86_float_bits64_add__xmm0(mxcsr=v14, xmm0=v160, src=(uint64_t)v161);
            uint64_t v163 = v153 + 1;
            if (v163 >= v94) {
                runtime_panicIndex(v163, v153, v94, v149, v148, v163) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint128_t v164 = __x86_float_bits64_multiply__xmm5(mxcsr=v14, xmm5=(uint128_t)v155[1], src=(uint64_t)v159);
            uint128_t v165 = __x86_float_bits64_add__xmm5(mxcsr=v14, xmm5=v164, src=(uint64_t)v162);
            *v155 = v165;
            uint128_t v166 = __x86_float_bits64_multiply__xmm1(mxcsr=v14, xmm1=v152, src=(uint64_t)v159);
            uint128_t v167 = __x86_float_bits64_multiply__xmm5(mxcsr=v14, xmm5=(uint128_t)g_aa9648, src=(uint64_t)v158);
            uint128_t v168 = __x86_float_bits64_add__xmm1(mxcsr=v14, xmm1=v166, src=(uint64_t)v167);
            uint128_t v169 = __x86_float_bits64_multiply__xmm5(mxcsr=v14, xmm5=(uint128_t)v157[1], src=(uint64_t)v159);
            uint128_t v170 = __x86_float_bits64_add__xmm5(mxcsr=v14, xmm5=v169, src=(uint64_t)v168);
            *v157 = v170;
            v151 = v156;
            v152 = v158;
            v153 = v163;
        }
        v150 = v150 + 1;
    }
    uint64_t v171 = v148 + v148 + 6;
    uint64_t v172 = v1 - 0x108;
    *(uint64_t*)v172 = v171;
    uint64_t v173 = runtime_makeslice(&g_7d82c0, 0, v171, v149, v148) /* arguments inferred */;
    uint64_t v174 = *(uint64_t*)v86;
    if (v174 == 0) {
        runtime_panicIndex(0) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t *v175 = *(uint64_t **)v92;
    uint64_t v176 = *v175;
    uint128_t v177 = (uint128_t)v176;
    uint64_t v178 = *(uint64_t*)v172;
    if (v178 < 1) {
        uint64_t v179 = v1 - 0x70;
        *(uint64_t*)v179 = v176;
        uint64_t v180;
        v173 = runtime_growslice(&g_7d82c0, v173, 0, v178, 1, &rbx=v180, &rcx=v178) /* arguments inferred */;
        v181 = v180 + 1;
        v177 = (uint128_t)*(uint64_t*)v179;
        v174 = *(uint64_t*)v86;
        v175 = *(uint64_t **)v92;
    } else {
        v181 = 1;
    }
    uint128_t v182 = (uint128_t)g_aaa458;
    *(uint64_t*)v173 = g_aaa458;
    *(uint64_t*)(v173 + 8) = v177;
    uint64_t *v183 = *(uint64_t **)v90;
    uint64_t v184 = 0;
    while ((int64_t)v184 < (int64_t)v174) {
        uint64_t v185 = v181 + 1;
        uint64_t v186 = v183[v184];
        v187 = (uint128_t)v186;
        if (v178 >= v185) {
            v188 = v181;
            v181 = v185;
        } else {
            uint64_t v189 = v1 - 0x110;
            *(uint64_t*)v189 = v181;
            uint64_t v190 = v1 - 0xb8;
            *(uint64_t*)v190 = v184;
            uint64_t v191 = v1 - 0x70;
            *(uint64_t*)v191 = v186;
            uint64_t v192;
            v173 = runtime_growslice(&g_7d82c0, v173, v181, &rbx=v192, &rcx=v178) /* arguments inferred */;
            v181 = v192 + 1;
            v175 = *(uint64_t **)v92;
            v188 = *(uint64_t*)v189;
            v184 = *(uint64_t*)v190;
            v183 = *(uint64_t **)v90;
            v187 = (uint128_t)*(uint64_t*)v191;
            v182 = (uint128_t)g_aaa458;
            v174 = *(uint64_t*)v86;
        }
        uint128_t v193 = __x86_float_bits64_integer_bits64_from_signed__xmm6(mxcsr=v14, xmm6=0, src=v184);
        uint128_t v194 = __x86_float_bits64_multiply__xmm6(mxcsr=v14, xmm6=v193, src=(uint64_t)g_aa9a18);
        uint128_t v195 = __x86_float_bits64_add__xmm6(mxcsr=v14, xmm6=v194, src=(uint64_t)v182);
        uint64_t v196 = v173 + (v188 << 4);
        *(uint64_t*)v196 = v195;
        *(uint64_t*)(v196 + 8) = v187;
        v184 = v184 + 1;
    }
    uint64_t v197 = *(uint64_t*)v26 + 1;
    while ((int64_t)v197 >= 0) {
        if (v197 >= v174) {
            runtime_panicIndex(v197, v181, v174) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v198 = v181 + 1;
        uint64_t v199 = v175[v197];
        v200 = (uint128_t)v199;
        if (v178 >= v198) {
            v201 = v181;
            v181 = v198;
        } else {
            uint64_t v202 = v1 - 0xc0;
            *(uint64_t*)v202 = v197;
            *(uint64_t*)(v1 - 0x70) = v199;
            uint64_t v203 = v1 - 0x110;
            *(uint64_t*)v203 = v181;
            uint64_t v204;
            v173 = runtime_growslice(&g_7d82c0, v173, v181, &rbx=v204, &rcx=v178) /* arguments inferred */;
            v181 = v204 + 1;
            v175 = *(uint64_t **)v92;
            v201 = *(uint64_t*)v203;
            v197 = *(uint64_t*)v202;
            v200 = (uint128_t)*(uint64_t*)(v1 - 0x70);
            v182 = (uint128_t)g_aaa458;
            v174 = *(uint64_t*)v86;
        }
        uint128_t v205 = __x86_float_bits64_integer_bits64_from_signed__xmm6(mxcsr=v14, xmm6=0, src=v197);
        uint128_t v206 = __x86_float_bits64_multiply__xmm6(mxcsr=v14, xmm6=v205, src=(uint64_t)g_aa9a18);
        uint128_t v207 = __x86_float_bits64_add__xmm6(mxcsr=v14, xmm6=v206, src=(uint64_t)v182);
        uint64_t v208 = v173 + (v201 << 4);
        *(uint64_t*)v208 = v207;
        *(uint64_t*)(v208 + 8) = v200;
        v197 = v197 - 1;
    }
    main___canvas__polyFade(*(uint64_t*)v25, v173, v181) /* arguments inferred */;
    uint64_t v209 = runtime_makeslice(&g_7d82c0, 0, *(uint64_t*)v86) /* arguments inferred */;
    uint64_t v210 = *(uint64_t*)v86;
    uint64_t *v211 = *(uint64_t **)v90;
    uint64_t v212 = 0;
    uint64_t v213 = v210;
    uint64_t v214 = 0;
    while (true) {
        v215 = v1 - 0xe8;
        *(uint64_t*)v215 = v214;
        if ((int64_t)v212 >= (int64_t)v210) break;
        uint64_t v216 = v214 + 1;
        uint64_t v217 = v211[v212];
        v218 = (uint128_t)v217;
        if (v213 >= v216) {
            v219 = v214;
            v214 = v216;
        } else {
            uint64_t v220 = v1 - 0xc8;
            *(uint64_t*)v220 = v212;
            *(uint64_t*)(v1 - 0x70) = v217;
            uint64_t v221;
            v209 = runtime_growslice(&g_7d82c0, v209, v214, &rbx=v221, &rcx=v213) /* arguments inferred */;
            v214 = v221 + 1;
            v212 = *(uint64_t*)v220;
            v219 = *(uint64_t*)v215;
            v211 = *(uint64_t **)v90;
            v218 = (uint128_t)*(uint64_t*)(v1 - 0x70);
            v210 = *(uint64_t*)v86;
        }
        uint128_t v222 = __x86_float_bits64_integer_bits64_from_signed__xmm2(mxcsr=v14, xmm2=0, src=v212);
        uint128_t v223 = __x86_float_bits64_multiply__xmm2(mxcsr=v14, xmm2=v222, src=(uint64_t)g_aa9a18);
        uint128_t v224 = __x86_float_bits64_add__xmm2(mxcsr=v14, xmm2=v223, src=(uint64_t)g_aaa458);
        uint64_t v225 = v209 + (v219 << 4);
        *(uint64_t*)v225 = v224;
        *(uint64_t*)(v225 + 8) = v218;
        v212 = v212 + 1;
    }
    uint64_t v226 = v1 - 0x28;
    *(uint64_t*)v226 = v209;
    uint64_t v227 = v1 - 0xe0;
    *(uint64_t*)v227 = v213;
    uint32_t v228 = main_mixColor(*(uint32_t*)v24, 0x1d2127, v210) /* arguments inferred */;
    uint128_t v229 = __x86_float_bits64_multiply__xmm1(mxcsr=v14, xmm1=(uint128_t)g_aa98d8, src=(uint64_t)*(uint64_t*)v23);
    flags_t v230 = __x86_float_bits64_compare_unordered__flags(mxcsr=v14, xmm3=0, src=(uint64_t)v229);
    if (__x86_cond_be(v230)) {
        flags_t v231 = __x86_float_bits64_compare_unordered__flags(mxcsr=v14, xmm1=v229, src=(uint64_t)g_aa97c8);
    }
    main___canvas__inkStroke(*(uint64_t*)v25, *(uint64_t*)v226, *(uint64_t*)v215, *(uint64_t*)v227, v228, v211) /* arguments inferred */;
    uint128_t v232 = (uint128_t)*(uint64_t*)v23;
    uint64_t v233 = *(uint64_t*)v90;
    uint64_t v234 = *(uint64_t*)v21;
    uint64_t v235 = *(uint64_t*)v86;
    uint64_t v236 = 6;
    while ((int64_t)(v236 + 4) < (int64_t)v235) {
        uint64_t v237 = v236 * 8;
        uint32_t v238 = (v236 + (v236 + v237) * 4 + v234) * 0x165667b1 + v234 * 0x16d26e49;
        uint32_t v239 = (v238 ^ (uint32_t)((int32_t)v238 >> 13)) * 0x4bf19f61;
        uint32_t v240 = (uint32_t)((int32_t)v239 >> 16) ^ v239;
        uint128_t v241 = __x86_float_bits64_integer_bits64_from_signed__xmm3(mxcsr=v14, xmm3=0, src=(uint64_t)(v240 - (uint32_t)(((uint64_t)v240 * 0xd1b71759) >> 0x2d) * 0x2710));
        v242 = (uint128_t)g_aa9f48;
        v243 = __x86_float_bits64_divide__xmm3(mxcsr=v14, xmm3=v241, src=(uint64_t)v242);
        flags_t v244 = __x86_float_bits64_compare_unordered__flags(mxcsr=v14, xmm3=v243, src=(uint64_t)g_aa95e8);
        if (!__x86_cond_a(v244)) {
            if (v236 >= v235) {
                runtime_panicIndex(v236) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint64_t v245 = v1 - 0xd0;
            *(uint64_t*)v245 = v236;
            uint64_t v246 = v1 - 0x128;
            *(uint64_t*)v246 = v243;
            uint128_t v247 = __x86_float_bits64_integer_bits64_from_signed__xmm6(mxcsr=v14, xmm6=0, src=v236);
            v248 = (uint128_t)g_aa9a18;
            uint128_t v249 = __x86_float_bits64_multiply__xmm6(mxcsr=v14, xmm6=v247, src=(uint64_t)v248);
            v250 = __x86_float_bits64_add__xmm6(mxcsr=v14, xmm6=v249, src=(uint64_t)g_aaa458);
            uint64_t v251 = v1 - 0x118;
            *(uint64_t*)v251 = v250;
            uint64_t v252 = *(uint64_t*)(v233 + v237);
            v253 = (uint128_t)v252;
            uint64_t v254 = v1 - 0x120;
            *(uint64_t*)v254 = v252;
            uint128_t v255 = __x86_float_bits64_multiply__xmm10(mxcsr=v14, xmm10=(uint128_t)g_aa9a98, src=(uint64_t)v243);
            v256 = __x86_float_bits64_integer_bits64_to_signed_truncate__r10(mxcsr=v14, src=(uint64_t)v255) + 1;
            uint64_t v257 = v1 - 0x90;
            *(uint64_t*)v257 = v256;
            v258 = 0;
            while ((int64_t)v258 < (int64_t)v256) {
                uint64_t v259 = v1 - 0xd8;
                *(uint64_t*)v259 = v258;
                uint64_t v260 = v236 + v236 * 4;
                uint128_t v261 = __x86_float_bits64_multiply__xmm10(mxcsr=v14, xmm10=(uint128_t)g_aa9bd8, src=(uint64_t)v243);
                uint128_t v262 = (uint128_t)g_aa99d8;
                uint128_t v263 = __x86_float_bits64_add__xmm10(mxcsr=v14, xmm10=v261, src=(uint64_t)v262);
                uint128_t v264 = __x86_float_bits64_integer_bits64_from_signed__xmm12(mxcsr=v14, xmm12=0, src=v258);
                uint128_t v265 = __x86_float_bits64_multiply__xmm12(mxcsr=v14, xmm12=v264, src=(uint64_t)v248);
                uint128_t v266 = __x86_float_bits64_add__xmm12(mxcsr=v14, xmm12=v265, src=(uint64_t)v263);
                uint128_t v267 = __x86_float_bits64_multiply__xmm10(mxcsr=v14, xmm10=(uint128_t)g_aa98c0, src=(uint64_t)v232);
                uint64_t v268 = v234 * 0x27d4eb2f;
                uint32_t v269 = (v236 + v260 * 2 + v258) * 0x165667b1 + v268;
                uint32_t v270 = ((uint32_t)((int32_t)v269 >> 13) ^ v269) * 0x4bf19f61;
                uint32_t v271 = (uint32_t)((int32_t)v270 >> 16) ^ v270;
                uint64_t v272 = v271 - (uint32_t)(((uint64_t)v271 * 0xd1b71759) >> 0x2d) * 0x2710;
                uint32_t v273 = (v260 + v258) * 0x165667b1 + v268 + 0x777ec18d;
                uint32_t v274 = ((uint32_t)((int32_t)v273 >> 13) ^ v273) * 0x4bf19f61;
                uint32_t v275 = v274 ^ (uint32_t)((int32_t)v274 >> 16);
                uint32_t v276 = (((uint64_t)v275 * 0xd1b71759) >> 0x2d) * 0x2710;
                flags_t v277 = __x86_float_bits64_compare_unordered__flags(mxcsr=v14, xmm13=0, src=(uint64_t)v267);
                if (__x86_cond_be(v277)) {
                    flags_t v278 = __x86_float_bits64_compare_unordered__flags(mxcsr=v14, xmm10=v267, src=(uint64_t)g_aa9838);
                }
                uint64_t v279 = v1 - 0x50;
                *(uint128_t*)v279 = unknown_xmm15_78bb60;
                uint64_t v280 = v1 - 0x40;
                *(uint128_t*)v280 = unknown_xmm15_78bb60;
                uint128_t v281 = __x86_float_bits64_integer_bits64_from_signed__xmm2(mxcsr=v14, xmm2=0, src=v272);
                uint128_t v282 = __x86_float_bits64_divide__xmm2(mxcsr=v14, xmm2=v281, src=(uint64_t)v242);
                uint128_t v283 = __x86_float_bits64_subtract__xmm2(mxcsr=v14, xmm2=v282, src=(uint64_t)g_aa9648);
                uint128_t v284 = __x86_float_bits64_multiply__xmm2(mxcsr=v14, xmm2=v283, src=(uint64_t)g_aa9b38);
                uint128_t v285 = __x86_float_bits64_add__xmm2(mxcsr=v14, xmm2=v284, src=(uint64_t)v250);
                *(uint64_t*)v279 = v285;
                uint128_t v286 = __x86_float_bits64_add__xmm12(mxcsr=v14, xmm12=v266, src=(uint64_t)v253);
                *(uint64_t*)(v1 - 0x48) = v286;
                uint128_t v287 = __x86_float_bits64_subtract__xmm2(mxcsr=v14, xmm2=v285, src=(uint64_t)g_aa9958);
                *(uint64_t*)v280 = v287;
                uint128_t v288 = __x86_float_bits64_integer_bits64_from_signed__xmm2(mxcsr=v14, xmm2=0, src=(uint64_t)(v275 - v276));
                uint128_t v289 = __x86_float_bits64_divide__xmm2(mxcsr=v14, xmm2=v288, src=(uint64_t)v242);
                uint128_t v290 = __x86_float_bits64_multiply__xmm2(mxcsr=v14, xmm2=v289, src=(uint64_t)g_aa9ad8);
                uint128_t v291 = __x86_float_bits64_add__xmm2(mxcsr=v14, xmm2=v290, src=(uint64_t)v262);
                uint128_t v292 = __x86_float_bits64_add__xmm12(mxcsr=v14, xmm12=v286, src=(uint64_t)v291);
                *(uint64_t*)(v1 - 0x38) = v292;
                main___canvas__inkStroke(*(uint64_t*)v25, v279, 2, 2, *(uint32_t*)v24, v234, v235, v256, v276) /* arguments inferred */;
                v258 = *(uint64_t*)v259 + 1;
                v236 = *(uint64_t*)v245;
                v233 = *(uint64_t*)v90;
                v234 = *(uint64_t*)v21;
                v235 = *(uint64_t*)v86;
                v256 = *(uint64_t*)v257;
                v232 = (uint128_t)*(uint64_t*)v23;
                v243 = (uint128_t)*(uint64_t*)v246;
                v242 = (uint128_t)g_aa9f48;
                v250 = (uint128_t)*(uint64_t*)v251;
                v248 = (uint128_t)g_aa9a18;
                v253 = (uint128_t)*(uint64_t*)v254;
            }
        }
        v236 = v236 + 7;
    }
}
