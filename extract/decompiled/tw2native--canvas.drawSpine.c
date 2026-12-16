struct s_799380_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint8_t pad_10[8];
    uint64_t field_18;
    uint64_t field_20;
    uint8_t pad_28[8];
    uint64_t field_30;
    uint64_t field_38;
    uint8_t pad_40[8];
    uint64_t field_48;
    uint64_t field_50;
    uint8_t pad_58[8];
    uint64_t field_60;
    uint64_t field_68;
    uint8_t pad_70[8];
    uint64_t field_78;
    uint64_t field_80;
};
struct s_799380_2 {
    uint8_t pad_0[0x68];
    uint64_t field_68;
    uint64_t field_70;
};
// assumes: go_internal_amd64 at 11 calls with inferred arguments
void main___canvas__drawSpine(uint64_t rax, uint64_t *rbx, struct s_799380_1 *rcx) {
    extern uint64_t g_aa9648, g_aaa060;
    uint64_t v12, v83;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t *v4 = rbx;
    struct s_799380_1 *v5 = rcx;
    uint128_t v6 = xmm0;
    uint128_t v7 = xmm1;
    uint128_t v8 = xmm2;
    uint128_t v9 = xmm3;
    uint64_t v10 = rax;
    uint64_t v11 = mxcsr;
    while (true) {
        v12 = v1 - 0xe8;
        if (v12 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v10;
        *(uint64_t*)(v1 + 0x10) = (uint64_t)v4;
        *(uint64_t*)(v1 + 0x18) = (uint64_t)v5;
        *(uint64_t*)(v1 + 0x20) = v6;
        *(uint64_t*)(v1 + 0x28) = v7;
        *(uint64_t*)(v1 + 0x30) = v8;
        *(uint64_t*)(v1 + 0x38) = v9;
        runtime_morestack_noctxt(/* unknown arguments */);
        v10 = *(uint64_t*)(unknown_rsp_799943 + 8);
        v4 = *(uint64_t **)(unknown_rsp_799943 + 0x10);
        v5 = (struct s_799380_1 *)*(uint64_t*)(unknown_rsp_799943 + 0x18);
        v6 = (uint128_t)*(uint64_t*)(unknown_rsp_799943 + 0x20);
        v7 = (uint128_t)*(uint64_t*)(unknown_rsp_799943 + 0x28);
        v8 = (uint128_t)*(uint64_t*)(unknown_rsp_799943 + 0x30);
        v9 = (uint128_t)*(uint64_t*)(unknown_rsp_799943 + 0x38);
        v1 = unknown_rsp_799943;
        v2 = unknown_r14_799943;
        v3 = unknown_rbp_799943;
        v11 = unknown_mxcsr_799943;
    }
    uint64_t v13 = v1 - 0x168;
    *(uint64_t*)(v1 - 8) = v3;
    if (v4 == 0 || v5 == 0) return;
    uint64_t v14 = v4[8];
    uint64_t *v15 = *(uint64_t **)(v4 + 7 /* 0x38 bytes */);
    if (v14 == 0) return;
    uint64_t v16 = v1 + 0x10;
    *(uint64_t*)v16 = (uint64_t)v4;
    uint64_t v17 = v1 + 0x18;
    *(uint64_t*)v17 = (uint64_t)v5;
    uint64_t v18 = v1 + 0x20;
    *(uint64_t*)v18 = v6;
    uint64_t v19 = v1 + 0x28;
    *(uint64_t*)v19 = v7;
    uint64_t v20 = v1 + 0x30;
    *(uint64_t*)v20 = v8;
    *(uint64_t*)(v1 - 0xa8) = v9;
    uint64_t v21 = v1 - 0xb0;
    *(uint64_t*)v21 = v14;
    uint64_t v22 = v1 - 0x10;
    *(uint64_t*)v22 = v10;
    uint64_t v23 = 0;
    while (true) {
        uint64_t v24 = v15[1];
        uint64_t v25 = *v15;
        if ((int64_t)v24 >= 0) {
            uint64_t v26 = v4[0xa];
            if ((int64_t)v4[0xb] > (int64_t)v24) {
                uint64_t v27 = v24 + v24 * 8;
                uint64_t v28 = v5->field_8;
                uint64_t v29 = v5->field_0;
                if (v28 <= v25) {
                    runtime_panicIndex(v25, v4, v28, v23, v15, v24, v25, v26, v27) /* arguments inferred */;
                    __no_fallthrough(); /* inferred after call */
                }
                uint64_t v30 = v25 * 8;
                uint64_t v31 = *(uint64_t*)(v29 + v30);
                uint64_t v32 = v5->field_20;
                uint64_t v33 = v5->field_18;
                if (v32 <= v25) {
                    runtime_panicIndex(v25, v4, v32, v23, v15, v24, v25, v26, v27) /* arguments inferred */;
                    __no_fallthrough(); /* inferred after call */
                }
                uint64_t v34 = *(uint64_t*)(v33 + v30);
                uint64_t v35 = v5->field_38;
                uint64_t v36 = v5->field_30;
                if (v35 <= v25) {
                    runtime_panicIndex(v25, v4, v35, v23, v15, v24, v25, v26, v27) /* arguments inferred */;
                    __no_fallthrough(); /* inferred after call */
                }
                uint64_t v37 = *(uint64_t*)(v36 + v30);
                uint64_t v38 = v5->field_50;
                uint64_t v39 = v5->field_48;
                if (v38 <= v25) {
                    runtime_panicIndex(v25, v4, v38, v23, v15, v24, v25, v26, v27) /* arguments inferred */;
                    __no_fallthrough(); /* inferred after call */
                }
                uint64_t v40 = *(uint64_t*)(v39 + v30);
                uint64_t v41 = v5->field_68;
                uint64_t v42 = v5->field_60;
                if (v41 <= v25) {
                    runtime_panicIndex(v25, v4, v41, v23, v15, v24, v25, v26, v27) /* arguments inferred */;
                    __no_fallthrough(); /* inferred after call */
                }
                uint64_t v43 = *(uint64_t*)(v42 + v30);
                uint64_t v44 = v5->field_80;
                uint64_t v45 = v5->field_78;
                if (v44 <= v25) {
                    runtime_panicIndex(v25, v4, v44, v23, v15, v24, v25, v26, v27) /* arguments inferred */;
                    __no_fallthrough(); /* inferred after call */
                }
                uint64_t v46 = v1 - 0xb8;
                *(uint64_t*)v46 = v27;
                uint64_t v47 = v1 - 0xc0;
                *(uint64_t*)v47 = v23;
                uint64_t v48 = v1 - 0x18;
                *(uint64_t*)v48 = (uint64_t)v15;
                uint64_t v49 = v1 - 0xd8;
                *(uint64_t*)v49 = v31;
                uint64_t v50 = v1 - 0xe0;
                *(uint64_t*)v50 = v34;
                *(uint64_t*)v12 = v37;
                uint64_t v51 = v1 - 0xf0;
                *(uint64_t*)v51 = v40;
                uint64_t v52 = v1 - 0xf8;
                *(uint64_t*)v52 = v43;
                uint64_t v53 = v1 - 0x20;
                *(uint64_t*)v53 = v26;
                uint64_t v54 = v1 - 0xc8;
                *(uint64_t*)v54 = v24;
                uint64_t v55 = v1 - 0x100;
                *(uint64_t*)v55 = *(uint64_t*)(v45 + v30);
                math_cos(v10, v4, v5, v23, v15, v24, v25, v26, v27) /* arguments inferred */;
                uint128_t v56 = __result_xmm0();
                uint64_t v57 = v1 - 0x110;
                *(uint64_t*)v57 = v56;
                math_sin(*(uint64_t*)v46) /* arguments inferred */;
                uint128_t v58 = __result_xmm0();
                uint64_t v59 = *(uint64_t*)v46;
                uint64_t v60 = *(uint64_t*)v53;
                uint64_t v61 = v60 + v59 * 8;
                uint128_t v62 = (uint128_t)g_aa9648;
                uint128_t v63 = __x86_float_bits64_multiply__xmm1(mxcsr=v11, xmm1=(uint128_t)*(uint64_t*)(v61 + 0x20), src=(uint64_t)v62);
                uint128_t v64 = __x86_float_bits64_multiply__xmm1(mxcsr=v11, xmm1=v63, src=*(uint64_t*)(v60 + v59 * 8 + 0x38));
                uint128_t v65 = __x86_float_bits64_multiply__xmm3(mxcsr=v11, xmm3=(uint128_t)*(uint64_t*)(v61 + 0x28), src=(uint64_t)v62);
                uint128_t v66 = __x86_float_bits64_multiply__xmm3(mxcsr=v11, xmm3=v65, src=*(uint64_t*)(v60 + v59 * 8 + 0x40));
                uint64_t v67 = v1 - 0x80;
                *(uint128_t*)v67 = unknown_xmm15_7995c1;
                uint64_t v68 = v1 - 0x70;
                *(uint128_t*)v68 = unknown_xmm15_7995c1;
                uint64_t v69 = g_aaa060 ^ v64;
                *(uint64_t*)v67 = v69;
                *(uint64_t*)(v1 - 0x78) = v64;
                *(uint64_t*)v68 = v64;
                *(uint64_t*)(v1 - 0x68) = v69;
                uint64_t v70 = v1 - 0xa0;
                *(uint128_t*)v70 = unknown_xmm15_7995c1;
                uint64_t v71 = v1 - 0x90;
                *(uint128_t*)v71 = unknown_xmm15_7995c1;
                *(uint64_t*)v70 = v66;
                *(uint64_t*)(v1 - 0x98) = v66;
                uint64_t v72 = v66 ^ g_aaa060;
                *(uint64_t*)v71 = v72;
                *(uint64_t*)(v1 - 0x88) = v72;
                *(uint128_t*)(v1 - 0x60) = unknown_xmm15_7995c1;
                *(uint128_t*)(v1 - 0x50) = unknown_xmm15_7995c1;
                *(uint128_t*)(v1 - 0x40) = unknown_xmm15_7995c1;
                *(uint128_t*)(v1 - 0x30) = unknown_xmm15_7995c1;
                uint128_t v73 = (uint128_t)*(uint64_t*)v18;
                uint128_t v74 = (uint128_t)*(uint64_t*)v19;
                uint128_t v75 = (uint128_t)*(uint64_t*)v20;
                uint128_t v76 = (uint128_t)*(uint64_t*)v55;
                uint128_t v77 = (uint128_t)*(uint64_t*)v51;
                uint128_t v78 = (uint128_t)*(uint64_t*)v49;
                uint128_t v79 = (uint128_t)*(uint64_t*)v50;
                uint128_t v80 = (uint128_t)*(uint64_t*)v52;
                uint128_t v81 = (uint128_t)*(uint64_t*)v12;
                uint128_t v82 = (uint128_t)*(uint64_t*)v57;
                v83 = 0;
                while ((int64_t)v83 < 4) {
                    uint64_t v84 = v13 + v83 * 8;
                    uint128_t v85 = (uint128_t)*(uint64_t*)(v84 + 0xe8);
                    uint128_t v86 = __x86_float_bits64_multiply__xmm12(mxcsr=v11, xmm12=v85, src=(uint64_t)v82);
                    uint128_t v87 = __x86_float_bits64_add__xmm12(mxcsr=v11, xmm12=v86, src=*(uint64_t*)(v60 + v59 * 8 + 0x10));
                    uint64_t v88 = *(uint64_t*)(v84 + 0xc8);
                    uint64_t v89 = v1 - 0xd0;
                    *(uint64_t*)v89 = v88;
                    uint128_t v90 = __x86_float_bits64_multiply__xmm14(mxcsr=v11, xmm14=(uint128_t)v88, src=(uint64_t)v58);
                    uint128_t v91 = __x86_float_bits64_subtract__xmm12(mxcsr=v11, xmm12=v87, src=(uint64_t)v90);
                    uint128_t v92 = __x86_float_bits64_multiply__xmm13(mxcsr=v11, xmm13=v85, src=(uint64_t)v58);
                    uint128_t v93 = __x86_float_bits64_add__xmm13(mxcsr=v11, xmm13=v92, src=*(uint64_t*)(v60 + v59 * 8 + 0x18));
                    uint128_t v94 = __x86_float_bits64_multiply__xmm14(mxcsr=v11, xmm14=(uint128_t)*(uint64_t*)v89, src=(uint64_t)v82);
                    uint128_t v95 = __x86_float_bits64_add__xmm13(mxcsr=v11, xmm13=v93, src=(uint64_t)v94);
                    uint64_t v96 = v1 - 0x108;
                    *(uint64_t*)v96 = v95;
                    uint128_t v97 = __x86_float_bits64_multiply__xmm12(mxcsr=v11, xmm12=v91, src=(uint64_t)v78);
                    uint128_t v98 = __x86_float_bits64_multiply__xmm13(mxcsr=v11, xmm13=v95, src=(uint64_t)v81);
                    uint128_t v99 = __x86_float_bits64_add__xmm13(mxcsr=v11, xmm13=v98, src=(uint64_t)v97);
                    uint128_t v100 = __x86_float_bits64_add__xmm13(mxcsr=v11, xmm13=v99, src=(uint64_t)v80);
                    uint128_t v101 = __x86_float_bits64_multiply__xmm13(mxcsr=v11, xmm13=v100, src=(uint64_t)v75);
                    uint128_t v102 = __x86_float_bits64_add__xmm13(mxcsr=v11, xmm13=v101, src=(uint64_t)v73);
                    uint64_t v103 = v13 + (v83 << 4);
                    *(uint64_t*)(v103 + 0x108) = v102;
                    uint128_t v104 = __x86_float_bits64_multiply__xmm14(mxcsr=v11, xmm14=v91, src=(uint64_t)v79);
                    uint128_t v105 = __x86_float_bits64_multiply__xmm12(mxcsr=v11, xmm12=(uint128_t)*(uint64_t*)v96, src=(uint64_t)v77);
                    uint128_t v106 = __x86_float_bits64_add__xmm12(mxcsr=v11, xmm12=v105, src=(uint64_t)v104);
                    uint128_t v107 = __x86_float_bits64_add__xmm12(mxcsr=v11, xmm12=v106, src=(uint64_t)v76);
                    uint128_t v108 = __x86_float_bits64_multiply__xmm12(mxcsr=v11, xmm12=v107, src=(uint64_t)v75);
                    uint128_t v109 = __x86_float_bits64_subtract__xmm3(mxcsr=v11, xmm3=v74, src=(uint64_t)v108);
                    *(uint64_t*)(v103 + 0x110) = v109;
                    v83 = v83 + 1;
                }
                struct s_799380_2 *v110 = (struct s_799380_2 *)*(uint64_t*)v16;
                uint64_t *v111 = v110->field_68;
                if (v110->field_70 <= *(uint64_t*)v54) {
                    runtime_panicIndex(*(uint64_t*)v54) /* arguments inferred */;
                    __no_fallthrough(); /* inferred after call */
                }
                main___canvas__blitQuad(*(uint64_t*)v22, v111[*(uint64_t*)v54], v110->field_70) /* arguments inferred */;
                v10 = *(uint64_t*)v22;
                v5 = (struct s_799380_1 *)*(uint64_t*)v17;
                v14 = *(uint64_t*)v21;
                v4 = *(uint64_t **)v16;
                v15 = *(uint64_t **)v48;
                v23 = *(uint64_t*)v47;
            }
        }
        v23 = v23 + 1;
        if ((int64_t)v14 <= (int64_t)v23) return;
        v15 = v15 + 2 /* 0x10 bytes */;
    }
}
