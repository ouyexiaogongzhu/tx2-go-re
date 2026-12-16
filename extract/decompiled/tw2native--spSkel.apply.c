// assumes: go_internal_amd64 at 32 calls with inferred arguments
void main___spSkel__apply(uint64_t rax, uint64_t *rbx, uint64_t rcx) {
    extern uint64_t g_aa9998, g_aa9d80, g_aaa060;
    uint64_t v9;
    uint128_t v27, v29, v30, v31, v33, v45, v51, v57, v63;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t *v5 = rbx;
    uint64_t v6 = rcx;
    uint128_t v7 = xmm0;
    uint64_t v8 = mxcsr;
    while (true) {
        v9 = v1 - 0x68;
        if (v9 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = (uint64_t)v5;
        *(uint64_t*)(v1 + 0x18) = v6;
        *(uint64_t*)(v1 + 0x20) = v7;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_79838f + 8);
        v5 = *(uint64_t **)(unknown_rsp_79838f + 0x10);
        v6 = *(uint64_t*)(unknown_rsp_79838f + 0x18);
        v7 = (uint128_t)*(uint64_t*)(unknown_rsp_79838f + 0x20);
        v1 = unknown_rsp_79838f;
        v2 = unknown_r14_79838f;
        v3 = unknown_rbp_79838f;
        v8 = unknown_mxcsr_79838f;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v10 = v1 + 8;
    *(uint64_t*)v10 = v4;
    uint64_t v11 = v1 + 0x10;
    *(uint64_t*)v11 = (uint64_t)v5;
    uint64_t v12 = v1 + 0x18;
    *(uint64_t*)v12 = v6;
    *(uint64_t*)(v1 - 0x60) = v7;
    uint64_t v13 = *(uint64_t*)(v4 + 0x20);
    uint64_t v14 = v1 - 0x50;
    *(uint64_t*)v14 = v13;
    uint64_t v15 = *(uint64_t*)(v4 + 0x28);
    *(uint64_t*)v9 = v15;
    uint64_t v16 = 0;
    while ((int64_t)v16 < (int64_t)v15) {
        uint64_t v17 = *(uint64_t*)(v13 + v16 * 8);
        uint64_t v18 = *(uint64_t*)(v4 + 8);
        uint64_t v19 = *(uint64_t*)(v4 + 0x10);
        if (v19 <= v17) {
            runtime_panicIndex(v17, v5, v19, v16, v15, v17, v18, v19) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v20 = v1 - 0x70;
        *(uint64_t*)v20 = v16;
        uint64_t v21 = v1 - 0x98;
        *(uint64_t*)v21 = v17;
        uint64_t v22 = v18 + (v17 << 6);
        *(uint128_t*)(v1 - 0x48) = *(uint128_t*)v22;
        uint64_t v23 = v1 - 0x38;
        *(uint128_t*)v23 = *(uint128_t*)(v22 + 0x10);
        uint64_t v24 = v1 - 0x28;
        *(uint128_t*)v24 = *(uint128_t*)(v22 + 0x20);
        uint64_t v25 = v1 - 0x18;
        *(uint128_t*)v25 = *(uint128_t*)(v22 + 0x30);
        uint64_t v26 = *(uint64_t*)(v1 - 0x20);
        v27 = (uint128_t)v26;
        uint64_t v28 = *(uint64_t*)(v1 - 0x30);
        v29 = (uint128_t)v28;
        v30 = (uint128_t)*(uint64_t*)v24;
        v31 = (uint128_t)*(uint64_t*)v25;
        uint64_t v32 = *(uint64_t*)(v1 - 0x10);
        v33 = (uint128_t)v32;
        if (v6 != 0) {
            uint64_t v34 = v1 - 0xa8;
            *(uint64_t*)v34 = v26;
            uint64_t v35 = v1 - 0xc0;
            *(uint64_t*)v35 = v28;
            uint64_t v36 = v1 - 0xc8;
            *(uint64_t*)v36 = *(uint64_t*)v24;
            uint64_t v37 = v1 - 0xb0;
            *(uint64_t*)v37 = *(uint64_t*)v25;
            uint64_t v38 = v1 - 0xb8;
            *(uint64_t*)v38 = v32;
            uint64_t v40;
            uint64_t v41;
            uint64_t v43;
            uint64_t v42;
            uint64_t v39 = runtime_mapaccess2_fast64(&g_7ccb80, *(uint64_t*)(v6 + 0x18), v17, v16, v15, v22 + 0x30, v18, v17, v22 + 0x20, &rbx=v40, &rcx=v41, &rdi=v43, &rsi=v42) /* arguments inferred */;
            if ((uint8_t)v40 != 0) {
                main___spTL__at(*(uint64_t*)v39, /*?*/ v40, /*?*/ v41, /*?*/ v43, /*?*/ v42) /* arguments inferred */;
                uint128_t v44 = __result_xmm0();
                v45 = __x86_float_bits64_add__xmm1(mxcsr=v8, xmm1=(uint128_t)*(uint64_t*)v34, src=(uint64_t)v44);
            } else {
                v45 = (uint128_t)*(uint64_t*)v34;
            }
            uint64_t v46 = v1 - 0x78;
            *(uint64_t*)v46 = v45;
            uint64_t v48;
            uint64_t v49;
            uint64_t v47 = runtime_mapaccess2_fast64(&g_7ccb80, *(uint64_t*)(*(uint64_t*)v12 + 0x20), *(uint64_t*)v21, &rbx=v48, &rcx=v49) /* arguments inferred */;
            if ((uint8_t)v48 != 0) {
                main___spTL__at(*(uint64_t*)v47, /*?*/ v48, /*?*/ v49) /* arguments inferred */;
                uint128_t v50 = __result_xmm0();
                v51 = __x86_float_bits64_add__xmm2(mxcsr=v8, xmm2=(uint128_t)*(uint64_t*)v35, src=(uint64_t)v50);
            } else {
                v51 = (uint128_t)*(uint64_t*)v35;
            }
            uint64_t v52 = v1 - 0x80;
            *(uint64_t*)v52 = v51;
            uint64_t v54;
            uint64_t v55;
            uint64_t v53 = runtime_mapaccess2_fast64(&g_7ccb80, *(uint64_t*)(*(uint64_t*)v12 + 0x28), *(uint64_t*)v21, &rbx=v54, &rcx=v55) /* arguments inferred */;
            if ((uint8_t)v54 != 0) {
                main___spTL__at(*(uint64_t*)v53, /*?*/ v54, /*?*/ v55) /* arguments inferred */;
                uint128_t v56 = __result_xmm0();
                v57 = __x86_float_bits64_add__xmm3(mxcsr=v8, xmm3=(uint128_t)*(uint64_t*)v36, src=(uint64_t)v56);
            } else {
                v57 = (uint128_t)*(uint64_t*)v36;
            }
            uint64_t v58 = v1 - 0x88;
            *(uint64_t*)v58 = v57;
            uint64_t v60;
            uint64_t v61;
            uint64_t v59 = runtime_mapaccess2_fast64(&g_7ccb80, *(uint64_t*)(*(uint64_t*)v12 + 0x30), *(uint64_t*)v21, &rbx=v60, &rcx=v61) /* arguments inferred */;
            if ((uint8_t)v60 != 0) {
                main___spTL__at(*(uint64_t*)v59, /*?*/ v60, /*?*/ v61) /* arguments inferred */;
                uint128_t v62 = __result_xmm0();
                v63 = __x86_float_bits64_multiply__xmm4(mxcsr=v8, xmm4=(uint128_t)*(uint64_t*)v37, src=(uint64_t)v62);
            } else {
                v63 = (uint128_t)*(uint64_t*)v37;
            }
            uint64_t v64 = v1 - 0x90;
            *(uint64_t*)v64 = v63;
            uint64_t v66;
            uint64_t v67;
            uint64_t v65 = runtime_mapaccess2_fast64(&g_7ccb80, *(uint64_t*)(*(uint64_t*)v12 + 0x38), *(uint64_t*)v21, &rbx=v66, &rcx=v67) /* arguments inferred */;
            v4 = *(uint64_t*)v65;
            if ((uint8_t)v66 != 0) {
                v4 = main___spTL__at(v4, /*?*/ v66, /*?*/ v67) /* arguments inferred */;
                uint128_t v68 = __result_xmm0();
                v33 = __x86_float_bits64_multiply__xmm5(mxcsr=v8, xmm5=(uint128_t)*(uint64_t*)v38, src=(uint64_t)v68);
            } else {
                v33 = (uint128_t)*(uint64_t*)v38;
            }
            v27 = (uint128_t)*(uint64_t*)v46;
            v31 = (uint128_t)*(uint64_t*)v64;
            v29 = (uint128_t)*(uint64_t*)v52;
            v30 = (uint128_t)*(uint64_t*)v58;
        }
        uint64_t v69 = v1 - 0x78;
        *(uint64_t*)v69 = v30;
        uint64_t v70 = v1 - 0x80;
        *(uint64_t*)v70 = v29;
        uint64_t v71 = v1 - 0x88;
        *(uint64_t*)v71 = v33;
        uint64_t v72 = v1 - 0x90;
        *(uint64_t*)v72 = v31;
        uint128_t v73 = __x86_float_bits64_multiply__xmm1(mxcsr=v8, xmm1=v27, src=(uint64_t)g_aa9998);
        uint128_t v74 = __x86_float_bits64_divide__xmm1(mxcsr=v8, xmm1=v73, src=(uint64_t)g_aa9d80);
        *(uint64_t*)(v1 - 0xa0) = v74;
        uint64_t v75 = math_cos(v4) /* arguments inferred */;
        uint128_t v76 = __result_xmm0();
        uint64_t v77 = v1 - 0xd0;
        *(uint64_t*)v77 = v76;
        math_sin(v75) /* arguments inferred */;
        uint128_t v78 = __result_xmm0();
        uint128_t v79 = (uint128_t)*(uint64_t*)v72;
        uint128_t v80 = (uint128_t)*(uint64_t*)v77;
        uint128_t v81 = __x86_float_bits64_multiply__xmm1(mxcsr=v8, xmm1=v79, src=(uint64_t)v80);
        uint128_t v82 = __x86_float_bits64_multiply__xmm3(mxcsr=v8, xmm3=v79, src=(uint64_t)v78);
        uint128_t v83 = (uint128_t)*(uint64_t*)v71;
        uint128_t v84 = __x86_float_bits64_multiply__xmm0(mxcsr=v8, xmm0=v78 ^ (uint128_t)g_aaa060, src=(uint64_t)v83);
        uint128_t v85 = __x86_float_bits64_multiply__xmm4(mxcsr=v8, xmm4=v83, src=(uint64_t)v80);
        uint64_t v86 = *(uint64_t*)v23;
        if ((int64_t)v86 >= 0) {
            v5 = *(uint64_t **)v11;
            uint64_t v87 = v5[1];
            uint64_t v88 = *v5;
            if (v87 <= v86) {
                runtime_panicIndex(v86) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint64_t v89 = v86 * 8;
            uint128_t v90 = (uint128_t)*(uint64_t*)(v88 + v89);
            uint64_t *v91 = v5 + 4 /* 0x20 bytes */;
            uint64_t *v92 = v5 + 3 /* 0x18 bytes */;
            uint64_t v93 = *v92;
            if (*v91 <= v86) {
                runtime_panicIndex(v86) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint128_t v94 = (uint128_t)*(uint64_t*)(v93 + v89);
            uint64_t *v95 = v5 + 7 /* 0x38 bytes */;
            uint64_t *v96 = v5 + 6 /* 0x30 bytes */;
            uint64_t v97 = *v96;
            if (*v95 <= v86) {
                runtime_panicIndex(v86) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint128_t v98 = (uint128_t)*(uint64_t*)(v97 + v89);
            uint64_t *v99 = v5 + 0xa /* 0x50 bytes */;
            uint64_t *v100 = v5 + 9 /* 0x48 bytes */;
            uint64_t v101 = *v100;
            if (*v99 <= v86) {
                runtime_panicIndex(v86) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint128_t v102 = (uint128_t)*(uint64_t*)(v101 + v89);
            uint64_t *v103 = v5 + 0xd /* 0x68 bytes */;
            uint64_t *v104 = v5 + 0xc /* 0x60 bytes */;
            uint64_t v105 = *v104;
            if (*v103 <= v86) {
                runtime_panicIndex(v86) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint128_t v106 = (uint128_t)*(uint64_t*)(v105 + v89);
            uint64_t *v107 = v5 + 0x10 /* 0x80 bytes */;
            uint64_t *v108 = v5 + 0xf /* 0x78 bytes */;
            uint64_t v109 = *v108;
            if (*v107 <= v86) {
                runtime_panicIndex(v86) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint128_t v110 = (uint128_t)*(uint64_t*)(v109 + v89);
            uint128_t v111 = __x86_float_bits64_multiply__xmm2(mxcsr=v8, xmm2=v90, src=(uint64_t)v81);
            uint128_t v112 = __x86_float_bits64_multiply__xmm6(mxcsr=v8, xmm6=v98, src=(uint64_t)v82);
            uint128_t v113 = __x86_float_bits64_add__xmm2(mxcsr=v8, xmm2=v111, src=(uint64_t)v112);
            uint64_t v114 = *(uint64_t*)v21;
            if (v87 <= v114) {
                runtime_panicIndex(v114) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint64_t v115 = v114 * 8;
            *(uint64_t*)(v88 + v115) = v113;
            uint64_t v116 = *v92;
            uint128_t v117 = __x86_float_bits64_multiply__xmm1(mxcsr=v8, xmm1=v81, src=(uint64_t)v94);
            uint128_t v118 = __x86_float_bits64_multiply__xmm3(mxcsr=v8, xmm3=v82, src=(uint64_t)v102);
            uint128_t v119 = __x86_float_bits64_add__xmm1(mxcsr=v8, xmm1=v117, src=(uint64_t)v118);
            if (*v91 <= v114) {
                runtime_panicIndex(v114) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            *(uint64_t*)(v116 + v115) = v119;
            uint64_t v120 = *v96;
            uint128_t v121 = __x86_float_bits64_multiply__xmm10(mxcsr=v8, xmm10=v90, src=(uint64_t)v84);
            uint128_t v122 = __x86_float_bits64_multiply__xmm11(mxcsr=v8, xmm11=v98, src=(uint64_t)v85);
            uint128_t v123 = __x86_float_bits64_add__xmm10(mxcsr=v8, xmm10=v121, src=(uint64_t)v122);
            if (*v95 <= v114) {
                runtime_panicIndex(v114) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            *(uint64_t*)(v120 + v115) = v123;
            uint64_t v124 = *v100;
            uint128_t v125 = __x86_float_bits64_multiply__xmm0(mxcsr=v8, xmm0=v84, src=(uint64_t)v94);
            uint128_t v126 = __x86_float_bits64_multiply__xmm4(mxcsr=v8, xmm4=v85, src=(uint64_t)v102);
            uint128_t v127 = __x86_float_bits64_add__xmm0(mxcsr=v8, xmm0=v125, src=(uint64_t)v126);
            if (*v99 <= v114) {
                runtime_panicIndex(v114) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            *(uint64_t*)(v124 + v115) = v127;
            uint64_t v128 = *v104;
            uint128_t v129 = (uint128_t)*(uint64_t*)v70;
            uint128_t v130 = __x86_float_bits64_multiply__xmm1(mxcsr=v8, xmm1=v90, src=(uint64_t)v129);
            uint128_t v131 = (uint128_t)*(uint64_t*)v69;
            uint128_t v132 = __x86_float_bits64_multiply__xmm2(mxcsr=v8, xmm2=v98, src=(uint64_t)v131);
            uint128_t v133 = __x86_float_bits64_add__xmm2(mxcsr=v8, xmm2=v132, src=(uint64_t)v130);
            uint128_t v134 = __x86_float_bits64_add__xmm2(mxcsr=v8, xmm2=v133, src=(uint64_t)v106);
            if (*v103 <= v114) {
                runtime_panicIndex(v114) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            *(uint64_t*)(v128 + v115) = v134;
            uint64_t v135 = *v108;
            uint128_t v136 = __x86_float_bits64_multiply__xmm5(mxcsr=v8, xmm5=v94, src=(uint64_t)v129);
            uint128_t v137 = __x86_float_bits64_multiply__xmm7(mxcsr=v8, xmm7=v102, src=(uint64_t)v131);
            uint128_t v138 = __x86_float_bits64_add__xmm7(mxcsr=v8, xmm7=v137, src=(uint64_t)v136);
            uint128_t v139 = __x86_float_bits64_add__xmm7(mxcsr=v8, xmm7=v138, src=(uint64_t)v110);
            if (*v107 <= v114) {
                runtime_panicIndex(v114) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            *(uint64_t*)(v135 + v115) = v139;
        } else {
            v5 = *(uint64_t **)v11;
            uint64_t v140 = v5[1];
            uint64_t v141 = *v5;
            uint64_t v142 = v5[4];
            uint64_t v143 = v5[3];
            uint64_t v144 = v5[7];
            uint64_t v145 = v5[6];
            uint64_t v146 = v5[0xa];
            uint64_t v147 = v5[9];
            uint64_t v148 = v5[0xd];
            uint64_t v149 = v5[0xc];
            uint64_t v150 = v5[0x10];
            uint64_t v151 = v1 - 0x58;
            *(uint64_t*)v151 = v5[0xf];
            uint64_t v152 = *(uint64_t*)v21;
            if (v140 <= v152) {
                runtime_panicIndex(v152, v5, v140, v142, v141, v143, v144, v145, v146) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint64_t v153 = v152 * 8;
            *(uint64_t*)(v141 + v153) = v81;
            if (v142 <= v152) {
                runtime_panicIndex(v152, v5, v142, v142, v141, v143, v144, v145, v146) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            *(uint64_t*)(v143 + v153) = v82;
            if (v144 <= v152) {
                runtime_panicIndex(v152, v5, v144, v142, v141, v143, v144, v145, v146) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            *(uint64_t*)(v145 + v153) = v84;
            if (v146 <= v152) {
                runtime_panicIndex(v152, v5, v146, v142, v141, v143, v144, v145, v146) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            *(uint64_t*)(v147 + v153) = v85;
            if (v148 <= v152) {
                runtime_panicIndex(v152, v5, v148, v142, v141, v143, v144, v145, v146) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            *(uint64_t*)(v149 + v153) = *(uint64_t*)v70;
            if (v150 <= v152) {
                runtime_panicIndex(v152, v5, v150, v142, v141, v143, v144, v145, v146) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            *(uint64_t*)(*(uint64_t*)v151 + v153) = *(uint64_t*)v69;
        }
        v16 = *(uint64_t*)v20 + 1;
        v15 = *(uint64_t*)v9;
        v4 = *(uint64_t*)v10;
        v6 = *(uint64_t*)v12;
        v13 = *(uint64_t*)v14;
    }
}
