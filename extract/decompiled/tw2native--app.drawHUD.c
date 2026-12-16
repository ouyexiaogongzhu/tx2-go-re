struct s_7a8500_1 {
    uint8_t pad_0[0x58];
    uint64_t field_58;
    uint64_t field_60;
    uint64_t field_68;
};
struct s_7a8500_2 {
    uint8_t pad_0[0x70];
    uint64_t field_70;
    uint64_t field_78;
    struct s_7a8500_2 *field_80;
    uint64_t field_88;
};
struct s_7a8500_3 {
    uint8_t pad_0[0x30];
    uint64_t field_30;
    uint8_t pad_38[0x70];
    uint64_t field_a8;
    uint64_t field_b0;
    uint64_t field_b8;
};
struct s_7a8500_4 {
    uint8_t pad_0[0x68];
    uint64_t field_68;
    uint8_t pad_70[0x178];
    uint64_t field_1e8;
};
struct s_7a8500_5 {
    uint8_t pad_0[0x248];
    uint64_t field_248;
    uint64_t field_250;
};
struct s_7a8500_6 {
    uint8_t pad_0[0xa8];
    uint64_t field_a8;
    uint8_t pad_b0[8];
    uint64_t field_b8;
};
struct s_7a8500_7 {
    uint8_t pad_0[0xa8];
    uint64_t field_a8;
    uint64_t field_b0;
    uint64_t field_b8;
};
struct s_7a8500_8 {
    uint64_t field_0;
    uint8_t pad_8[0x30];
    uint64_t field_38;
    uint64_t field_40;
    uint8_t pad_48[0x60];
    uint64_t field_a8;
    uint64_t field_b0;
    uint64_t field_b8;
};
struct s_7a8500_9 {
    uint8_t pad_0[0x38];
    uint64_t field_38;
    uint64_t field_40;
    uint8_t pad_48[0x60];
    uint64_t field_a8;
    uint64_t field_b0;
    uint64_t field_b8;
};
// assumes: go_internal_amd64 at 68 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main___app__drawHUD(uint64_t rax) {
    extern uint32_t g_193bc50;
    extern uint64_t g_aa9838, g_aa9e00, g_18dae18, g_aa9a98;
    extern uint64_t *g_18dae10;
    uint64_t v6, v18, v20, v21, v80, v103, v105, v109, v110, v111, v117, v118, v122, v127, v129, v132, v139, v140, v146, v153, v164, v166, v169;
    uint128_t v45, v52;
    struct s_7a8500_7 *v138;
    uint128_t *v130;
    uint64_t *v108;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = mxcsr;
    while (true) {
        v6 = v1 - 0x418;
        if (v6 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_7a9778 + 8);
        v1 = unknown_rsp_7a9778;
        v2 = unknown_r14_7a9778;
        v3 = unknown_rbp_7a9778;
        v5 = unknown_mxcsr_7a9778;
    }
    uint64_t v7 = v1 - 0x498;
    uint64_t v8 = v1 - 8;
    *(uint64_t*)v8 = v3;
    uint64_t v9 = v1 + 8;
    *(uint64_t*)v9 = v4;
    main___app__panel(v4, 0x14, 0x12, 0x11e, 0x76) /* arguments inferred */;
    uint64_t *v10 = *(uint64_t **)v9;
    struct s_7a8500_1 *v11 = (struct s_7a8500_1 *)*v10;
    uint64_t v12 = v11->field_60;
    uint64_t v13 = v11->field_58;
    if (v12 == 0) {
        v12 = 6;
        v13 = (uint64_t)&g_7fc690;
    }
    uint64_t v14 = v11->field_68;
    if ((int64_t)v14 > 0) {
        uint64_t v15 = v1 - 0x438;
        *(uint64_t*)v15 = v12;
        uint64_t v16 = v1 - 0x3f0;
        *(uint64_t*)v16 = v13;
        uint64_t v17 = strconv_FormatInt(v14, 0xa) /* arguments inferred */;
        v18 = runtime_concatstring2(0, &g_7faeb8, 3, v17) /* arguments inferred */;
        v10 = *(uint64_t **)v9;
        v12 = *(uint64_t*)v15;
        v13 = *(uint64_t*)v16;
    } else {
        v18 = 0;
    }
    uint64_t v19 = *(uint64_t*)(*v10 + 0x98);
    if ((int64_t)v19 > 3) {
        if ((int64_t)v19 > 5) {
            if (v19 != 6) {
                if (v19 != 0xe) {
                    v20 = 6;
                    v21 = (uint64_t)&g_7fc636;
                } else {
                    v20 = 0xc;
                    v21 = (uint64_t)&g_7ffd5c;
                }
            } else {
                v20 = 6;
                v21 = (uint64_t)&g_7fc5e8;
            }
        } else if (v19 != 4) {
            v20 = 6;
            v21 = (uint64_t)&g_7fc73e;
        } else {
            v20 = 6;
            v21 = (uint64_t)&g_7fc66c;
        }
    } else if (v19 != 1) {
        if (v19 != 2) {
            if (v19 != 3) {
                v20 = 6;
                v21 = (uint64_t)&g_7fc636;
            } else {
                v20 = 0xe;
                v21 = (uint64_t)&g_801415;
            }
        } else {
            v20 = 0xe;
            v21 = (uint64_t)&g_801431;
        }
    } else {
        v20 = 0xe;
        v21 = (uint64_t)&g_801423;
    }
    uint64_t v22 = v1 - 0xc0;
    uint64_t v23 = v1 - 0x4a8;
    *(uint64_t*)v23 = v8;
    uint64_t v24 = sub_462e5a(v18) /* arguments inferred */;
    *(uint64_t*)v22 = v13;
    *(uint64_t*)(v1 - 0xb8) = v12;
    *(uint64_t*)(v1 - 0xb0) = 0x24;
    *(uint64_t*)(v1 - 0xa8) = 0x1e;
    uint64_t v25 = v1 - 0x110;
    *(uint64_t*)v23 = *(uint64_t*)v23;
    uint64_t v27;
    uint64_t v26 = sub_462e5a(v24, &rbx=v27) /* arguments inferred */;
    *(uint64_t*)v25 = v26;
    *(uint64_t*)(v1 - 0x108) = v27;
    *(uint64_t*)(v1 - 0x100) = 0xb2;
    *(uint64_t*)(v1 - 0xf8) = 0x21;
    uint64_t v28 = v1 - 0x160;
    *(uint64_t*)v23 = *(uint64_t*)v23;
    uint64_t v29 = sub_462e5a(v26) /* arguments inferred */;
    uint64_t v30 = *(uint64_t*)v23;
    *(uint64_t*)v28 = v21;
    *(uint64_t*)(v1 - 0x158) = v20;
    *(uint64_t*)(v1 - 0x150) = 0xe8;
    *(uint64_t*)(v1 - 0x148) = 0x21;
    uint64_t v31 = v10[0x16];
    uint64_t *v32 = v10 + 0x15 /* 0xa8 bytes */;
    uint64_t v33 = *v32;
    uint64_t v34 = v10[0x17];
    uint64_t v35 = v31 + 3;
    uint64_t v36 = v1 - 0x3c8;
    *(uint64_t*)v36 = (uint64_t)v32;
    if (v34 < v35) {
        uint64_t v37;
        v29 = runtime_growslice(&g_7ef1e0, v33, v31, v34, v35, v21, v32, v13, v19, &rbx=v31, &rcx=v37) /* arguments inferred */;
        v10 = *(uint64_t **)v9;
        v10[0x17] = v37;
        if (g_193bc50 != 0) {
            v32 = *(uint64_t **)v36;
            runtime_gcWriteBarrier(v29) /* arguments inferred */;
        } else {
            v10[0x15] = v29;
            v32 = *(uint64_t **)v36;
        }
        v33 = v29;
    }
    v10[0x16] = v31 + 3;
    uint64_t v38 = v33 + ((v31 + v31 * 4) << 4);
    if (g_193bc50 != 0) {
        uint64_t v39 = v1 - 0x3d0;
        *(uint64_t*)v39 = v38 + 0x50;
        uint64_t v40 = v1 - 0x3d8;
        *(uint64_t*)v40 = v38 + 0xa0;
        runtime_typedmemmove(&g_7ef1e0, v38, v22, v38) /* arguments inferred */;
        runtime_typedmemmove(&g_7ef1e0, *(uint64_t*)v39, v25) /* arguments inferred */;
        runtime_typedmemmove(&g_7ef1e0, *(uint64_t*)v40, v28) /* arguments inferred */;
        v10 = *(uint64_t **)v9;
        v32 = *(uint64_t **)v36;
    } else {
        *(uint64_t*)v23 = v30;
        uint64_t v41 = sub_462e5a(v29, v33) /* arguments inferred */;
        *(uint64_t*)v23 = *(uint64_t*)v23;
        uint64_t v42 = sub_462e5a(v41) /* arguments inferred */;
        *(uint64_t*)v23 = *(uint64_t*)v23;
        sub_462e5a(v42) /* arguments inferred */;
        v30 = *(uint64_t*)v23;
    }
    struct s_7a8500_2 *v43 = (struct s_7a8500_2 *)*v10;
    uint64_t v44 = v43->field_78;
    if ((int64_t)v44 <= 0) {
        v45 = 0;
    } else {
        uint128_t v46 = __x86_float_bits64_integer_bits64_from_signed__xmm1(mxcsr=v5, xmm1=0, src=v43->field_70);
        uint128_t v47 = __x86_float_bits64_integer_bits64_from_signed__xmm2(mxcsr=v5, xmm2=0, src=v44);
        v45 = __x86_float_bits64_divide__xmm1(mxcsr=v5, xmm1=v46, src=(uint64_t)v47);
        flags_t v48 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm2=0, src=(uint64_t)v45);
        if (__x86_cond_be(v48)) {
            flags_t v49 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm1=v45, src=(uint64_t)g_aa9838);
            if (!__x86_cond_be(v49)) v45 = (uint128_t)g_aa9838;
        } else {
            v45 = 0;
        }
    }
    uint64_t v50 = v1 - 0x420;
    *(uint64_t*)v50 = v45;
    uint64_t v51 = v43->field_88;
    if ((int64_t)v51 <= 0) {
        v52 = 0;
    } else {
        v43 = v43->field_80;
        uint128_t v53 = __x86_float_bits64_integer_bits64_from_signed__xmm3(mxcsr=v5, xmm3=0, src=(uint64_t)v43);
        uint128_t v54 = __x86_float_bits64_integer_bits64_from_signed__xmm4(mxcsr=v5, xmm4=0, src=v51);
        v52 = __x86_float_bits64_divide__xmm3(mxcsr=v5, xmm3=v53, src=(uint64_t)v54);
        flags_t v55 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm2=0, src=(uint64_t)v52);
        if (__x86_cond_be(v55)) {
            flags_t v56 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm3=v52, src=(uint64_t)g_aa9838);
            if (!__x86_cond_be(v56)) v52 = (uint128_t)g_aa9838;
        } else {
            v52 = 0;
        }
    }
    uint64_t v57 = v1 - 0x430;
    *(uint64_t*)v57 = v52;
    main___canvas__inkWash(v10[6], 0x24, 0x3c, 0x122, 0x4a, 0x8a8f84, v32, v43, v51) /* arguments inferred */;
    uint128_t v58 = __x86_float_bits64_multiply__xmm1(mxcsr=v5, xmm1=(uint128_t)*(uint64_t*)v50, src=(uint64_t)g_aa9e00);
    uint64_t v59 = __x86_float_bits64_integer_bits64_to_signed_truncate__r9(mxcsr=v5, src=(uint64_t)v58);
    main___canvas__inkWash(*(uint64_t*)(*(uint64_t*)v9 + 0x30), 0x24, 0x3c, v59 + 0x24, 0x4a, 0xb8452a, v59) /* arguments inferred */;
    main___canvas__inkFrame(*(uint64_t*)(*(uint64_t*)v9 + 0x30), 0x24, 0x3c, 0xfe, 0xe, 0x1d2127) /* arguments inferred */;
    uint64_t v60 = *(uint64_t*)(*(uint64_t*)(*(uint64_t*)v9) + 0x70);
    uint64_t v62;
    uint64_t v61 = strconv_FormatInt(((int64_t)v60 < 0 ? 0 : v60), 0xa, &rbx=v62) /* arguments inferred */;
    uint64_t v63 = v1 - 0x3f8;
    *(uint64_t*)v63 = v61;
    uint64_t v64 = v1 - 0x440;
    *(uint64_t*)v64 = v62;
    uint64_t v65 = strconv_FormatInt(*(uint64_t*)(*(uint64_t*)(*(uint64_t*)v9) + 0x78), 0xa) /* arguments inferred */;
    uint64_t v66 = v1 - 0x1b0;
    *(uint64_t*)v23 = v30;
    uint64_t v67 = sub_462e5a(v65) /* arguments inferred */;
    uint64_t v68 = *(uint64_t*)v23;
    uint64_t v70;
    uint64_t v71;
    uint64_t v72;
    uint64_t v73;
    uint64_t v69 = runtime_concatstring4(0, &g_7fcf08, 7, *(uint64_t*)v63, *(uint64_t*)v64, &g_7fadce, 3, v67, &rbx=v70, &r8=v71, &r9=v72, &r10=v73) /* arguments inferred */;
    *(uint64_t*)v66 = v69;
    *(uint64_t*)(v1 - 0x1a8) = v70;
    *(uint64_t*)(v1 - 0x1a0) = 0xa3;
    *(uint64_t*)(v1 - 0x198) = 0x3a;
    struct s_7a8500_3 *v74 = (struct s_7a8500_3 *)*(uint64_t*)v9;
    uint64_t v75 = v74->field_b0;
    uint64_t v76 = v74->field_a8;
    uint64_t v77 = v74->field_b8;
    uint64_t v78 = v75 + 1;
    if (v77 < v78) {
        uint64_t v79;
        v76 = runtime_growslice(&g_7ef1e0, v76, v75, v77, v78, /*?*/ v71, /*?*/ v72, /*?*/ v73, &rbx=v75, &rcx=v79) /* arguments inferred */;
        v74 = (struct s_7a8500_3 *)*(uint64_t*)v9;
        v74->field_b8 = v79;
        if (g_193bc50 != 0) {
            v80 = *(uint64_t*)v36;
            runtime_gcWriteBarrier(v76) /* arguments inferred */;
        } else {
            v74->field_a8 = v76;
            v80 = *(uint64_t*)v36;
        }
    } else {
        v80 = *(uint64_t*)v36;
    }
    v74->field_b0 = v75 + 1;
    uint64_t v81 = v76 + ((v75 + v75 * 4) << 4);
    if (g_193bc50 != 0) {
        runtime_typedmemmove(&g_7ef1e0, v81, v66, v80) /* arguments inferred */;
        v74 = (struct s_7a8500_3 *)*(uint64_t*)v9;
    } else {
        *(uint64_t*)v23 = v68;
        sub_462e5a(v76, v81) /* arguments inferred */;
        v68 = *(uint64_t*)v23;
    }
    main___canvas__inkWash(v74->field_30, 0x24, 0x52, 0x122, 0x60, 0x8a8f84) /* arguments inferred */;
    uint128_t v82 = __x86_float_bits64_multiply__xmm1(mxcsr=v5, xmm1=(uint128_t)*(uint64_t*)v57, src=(uint64_t)g_aa9e00);
    uint64_t v83 = __x86_float_bits64_integer_bits64_to_signed_truncate__r9(mxcsr=v5, src=(uint64_t)v82);
    main___canvas__inkWash(*(uint64_t*)(*(uint64_t*)v9 + 0x30), 0x24, 0x52, v83 + 0x24, 0x60, 0x35596f, v83) /* arguments inferred */;
    main___canvas__inkFrame(*(uint64_t*)(*(uint64_t*)v9 + 0x30), 0x24, 0x52, 0xfe, 0xe, 0x1d2127) /* arguments inferred */;
    uint64_t v85;
    uint64_t v84 = strconv_FormatInt(*(uint64_t*)(*(uint64_t*)(*(uint64_t*)v9) + 0x80), 0xa, &rbx=v85) /* arguments inferred */;
    uint64_t v86 = v1 - 0x400;
    *(uint64_t*)v86 = v84;
    uint64_t v87 = v1 - 0x448;
    *(uint64_t*)v87 = v85;
    uint64_t v88 = strconv_FormatInt(*(uint64_t*)(*(uint64_t*)(*(uint64_t*)v9) + 0x88), 0xa) /* arguments inferred */;
    uint64_t v89 = v1 - 0x200;
    *(uint64_t*)v23 = v68;
    uint64_t v90 = sub_462e5a(v88) /* arguments inferred */;
    uint64_t v91 = *(uint64_t*)v23;
    uint64_t v93;
    uint64_t v94;
    uint64_t v95;
    uint64_t v96;
    uint64_t v92 = runtime_concatstring4(0, &g_7fcf0f, 7, *(uint64_t*)v86, *(uint64_t*)v87, &g_7fadce, 3, v90, &rbx=v93, &r8=v94, &r9=v95, &r10=v96) /* arguments inferred */;
    *(uint64_t*)v89 = v92;
    *(uint64_t*)(v1 - 0x1f8) = v93;
    *(uint64_t*)(v1 - 0x1f0) = 0xa3;
    *(uint64_t*)(v1 - 0x1e8) = 0x50;
    struct s_7a8500_8 *v97 = (struct s_7a8500_8 *)*(uint64_t*)v9;
    uint64_t v98 = v97->field_b0;
    uint64_t v99 = v98 + 1;
    uint64_t v100 = v97->field_a8;
    uint64_t v101 = v97->field_b8;
    if (v101 < v99) {
        uint64_t v102;
        v100 = runtime_growslice(&g_7ef1e0, v100, v98, v101, v99, /*?*/ v94, /*?*/ v95, /*?*/ v96, &rbx=v98, &rcx=v102) /* arguments inferred */;
        v97 = (struct s_7a8500_8 *)*(uint64_t*)v9;
        v97->field_b8 = v102;
        if (g_193bc50 != 0) {
            v103 = *(uint64_t*)v36;
            runtime_gcWriteBarrier(v100) /* arguments inferred */;
        } else {
            v97->field_a8 = v100;
            v103 = *(uint64_t*)v36;
        }
    } else {
        v103 = *(uint64_t*)v36;
    }
    v97->field_b0 = v98 + 1;
    uint64_t v104 = v100 + ((v98 + v98 * 4) << 4);
    if (g_193bc50 != 0) {
        runtime_typedmemmove(&g_7ef1e0, v104, v89, v103) /* arguments inferred */;
        v105 = *(uint64_t*)v36;
        v97 = (struct s_7a8500_8 *)*(uint64_t*)v9;
    } else {
        *(uint64_t*)v23 = v91;
        v105 = sub_462e5a(v103, v104) /* arguments inferred */;
        v91 = *(uint64_t*)v23;
    }
    struct s_7a8500_4 *v106 = (struct s_7a8500_4 *)v97->field_0;
    if ((int64_t)v106->field_68 >= 0xa && (int64_t)v106->field_1e8 > 0) {
        uint64_t v107 = g_18dae18;
        v108 = g_18dae10;
        if (v107 == 0) {
            v109 = 0;
        } else {
            v110 = 0;
            v111 = 0;
            while (true) {
                uint64_t v112 = v1 - 0x70;
                *(uint64_t*)v112 = *v108;
                uint64_t v113 = v1 - 0x68;
                *(uint64_t*)v23 = v91;
                v105 = sub_462e4c(v105) /* arguments inferred */;
                v91 = *(uint64_t*)v23;
                v109 = (*(uint64_t*)(v97->field_0 + 0x1e8) != *(uint64_t*)v112) ? v111 : *(uint64_t*)v113;
                v110 = v110 + 1;
                if ((int64_t)v107 <= (int64_t)v110) break;
                v108 = v108 + 0xd /* 0x68 bytes */;
                v111 = v109;
            }
        }
        uint64_t v114 = v1 - 0x250;
        *(uint64_t*)v23 = v91;
        sub_462e5a(v105, v109) /* arguments inferred */;
        v91 = *(uint64_t*)v23;
        uint64_t v116;
        uint64_t v115 = runtime_concatstring3(0, &g_813fc2, 0x23, &rbx=v116) /* arguments inferred */;
        *(uint64_t*)v114 = v115;
        *(uint64_t*)(v1 - 0x248) = v116;
        *(uint64_t*)(v1 - 0x240) = 0xa3;
        *(uint64_t*)(v1 - 0x238) = 0x6a;
        v97 = (struct s_7a8500_8 *)*(uint64_t*)v9;
        v117 = v97->field_b0;
        v118 = v97->field_a8;
        uint64_t v119 = v97->field_b8;
        uint64_t v120 = v117 + 1;
        if (v119 < v120) {
            uint64_t v121;
            v118 = runtime_growslice(&g_7ef1e0, v118, v117, v119, v120, &rbx=v117, &rcx=v121) /* arguments inferred */;
            v97 = (struct s_7a8500_8 *)*(uint64_t*)v9;
            v97->field_b8 = v121;
            if (g_193bc50 != 0) {
                v122 = *(uint64_t*)v36;
                runtime_gcWriteBarrier(v118) /* arguments inferred */;
            } else {
                v97->field_a8 = v118;
                v122 = *(uint64_t*)v36;
            }
        } else {
            v122 = *(uint64_t*)v36;
        }
        v97->field_b0 = v117 + 1;
        uint64_t v123 = v118 + ((v117 + v117 * 4) << 4);
        if (g_193bc50 != 0) {
            runtime_typedmemmove(&g_7ef1e0, v123, v114, v122) /* arguments inferred */;
            v97 = (struct s_7a8500_8 *)*(uint64_t*)v9;
        } else {
            *(uint64_t*)v23 = v91;
            sub_462e5a(v122, v123) /* arguments inferred */;
            v91 = *(uint64_t*)v23;
        }
    }
    uint64_t v124 = *(uint64_t*)(v97->field_0 + 0x250);
    if (v124 != 0) {
        uint64_t v125 = (v124 + v124 * 4) << 2;
        uint64_t v126 = v97->field_40 - v125;
        *(uint64_t*)(v1 - 0x408) = v126;
        main___app__panel(v97, 0x14, v126 - 0x2c, 0x1c4, v125 + 0x10, v126, v125) /* arguments inferred */;
        v127 = *(uint64_t*)v9;
        struct s_7a8500_5 *v128 = (struct s_7a8500_5 *)*(uint64_t*)v127;
        v129 = v128->field_250;
        v130 = v128->field_248;
        if (v129 != 0) {
            uint64_t v131 = v1 - 0x410;
            *(uint64_t*)v131 = v129;
            v132 = 0;
            while (true) {
                uint64_t v133 = v1 - 0x428;
                *(uint64_t*)v133 = v132;
                uint64_t v134 = v1 - 0x3e8;
                *(uint64_t*)v134 = (uint64_t)v130;
                uint64_t v135 = v1 - 0x3c0;
                *(uint128_t*)v135 = *v130;
                uint64_t v136 = v1 - 0x3b0;
                *(uint128_t*)v136 = v130[1];
                *(uint128_t*)(v1 - 0x3a0) = v130[2];
                uint64_t v137 = v1 - 0x2a0;
                *(uint64_t*)v23 = v91;
                v138 = (struct s_7a8500_7 *)sub_462e5a(v127) /* arguments inferred */;
                v91 = *(uint64_t*)v23;
                *(uint64_t*)v137 = *(uint64_t*)v135;
                *(uint64_t*)(v1 - 0x298) = *(uint64_t*)(v1 - 0x3b8);
                *(uint64_t*)(v1 - 0x290) = 0x22;
                *(uint64_t*)(v1 - 0x288) = unknown_r12_7a940a + (v132 + v132 * 4) * 4 - 0x24;
                *(uint32_t*)(v1 - 0x278) = *(uint32_t*)v136;
                v139 = v138->field_b0;
                v140 = v138->field_a8;
                uint64_t v141 = v138->field_b8;
                uint64_t v142 = v139 + 1;
                if (v141 < v142) {
                    uint64_t v143;
                    v140 = runtime_growslice(&g_7ef1e0, v140, v139, v141, v142, v129, &rbx=v139, &rcx=v143) /* arguments inferred */;
                    struct s_7a8500_6 *v144 = (struct s_7a8500_6 *)*(uint64_t*)v9;
                    v144->field_b8 = v143;
                    if (g_193bc50 != 0) {
                        runtime_gcWriteBarrier(v140) /* arguments inferred */;
                    } else {
                        v144->field_a8 = v140;
                    }
                    v132 = *(uint64_t*)v133;
                    v130 = *(uint128_t **)v134;
                    v129 = *(uint64_t*)v131;
                    v138 = (struct s_7a8500_7 *)*(uint64_t*)v9;
                }
                v138->field_b0 = v139 + 1;
                uint64_t v145 = v140 + ((v139 + v139 * 4) << 4);
                if (g_193bc50 != 0) {
                    runtime_typedmemmove(&g_7ef1e0, v145, v137, v145) /* arguments inferred */;
                    v127 = *(uint64_t*)v9;
                    v146 = *(uint64_t*)v133;
                    v130 = *(uint128_t **)v134;
                    v129 = *(uint64_t*)v131;
                } else {
                    *(uint64_t*)v23 = v91;
                    v127 = sub_462e5a(v138, v140, v132, v145, v137, v129) /* arguments inferred */;
                    v91 = *(uint64_t*)v23;
                    v146 = v132;
                }
                v132 = v146 + 1;
                if ((int64_t)v129 <= (int64_t)v132) break;
                v130 = v130 + 3 /* 0x30 bytes */;
            }
        }
        v97 = (struct s_7a8500_8 *)*(uint64_t*)v9;
    }
    uint64_t *v147 = v97->field_0;
    if (v147[0x13] == 0xe) {
        main___game__nearestStone(v147) /* arguments inferred */;
        uint128_t v148 = __result_xmm2();
        flags_t v149 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm2=v148, src=(uint64_t)g_aa9a98);
        if (__x86_cond_ae(v149)) {
            *(uint64_t*)v6 = v148;
            uint64_t *v150 = *(uint64_t **)v9;
            main___app__panel(v150, v150[7] - 0x10c, 0x12, 0xf8, 0x3e) /* arguments inferred */;
            uint64_t v151 = *(uint64_t*)v6;
            uint64_t v152 = (uint32_t)(v151 >> 0x34) & 0x7ff;
            if (v152 >= 0x3ff) {
                if (v152 >= 0x433) {
                    v153 = v151;
                } else {
                    uint64_t v154 = 0 - (uint64_t)(v152 - 0x3ff < 0x40);
                    uint64_t v155 = (uint8_t)(v152 + 1);
                    v153 = ((v154 & (0xfffffffffffffull >> (v155 & 0x3f))) ^ 0xffffffffffffffff) & (((0x8000000000000ull >> (v155 & 0x3f)) & v154) + v151);
                }
            } else {
                v153 = v152 == 0x3fe ? (v151 & 0x8000000000000000) | 0x3ff0000000000000 : v151 & 0x8000000000000000;
            }
            uint64_t v156 = __x86_float_bits64_integer_bits64_to_signed_truncate__rax(mxcsr=v5, src=(uint64_t)v153);
            uint64_t v157 = strconv_FormatInt(v156, 0xa) /* arguments inferred */;
            uint64_t v158 = v1 - 0x2f0;
            *(uint64_t*)v23 = v91;
            uint64_t v159 = sub_462e5a(v157) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x2e0) = *(uint64_t*)(*(uint64_t*)v9 + 0x38) - 0x90;
            uint64_t v160 = v1 - 0x340;
            *(uint64_t*)v23 = *(uint64_t*)v23;
            uint64_t v161 = sub_462e5a(v159) /* arguments inferred */;
            v91 = *(uint64_t*)v23;
            uint64_t v163;
            uint64_t v162 = runtime_concatstring3(0, 0x7fcf2b, 7, v161, &rbx=v163) /* arguments inferred */;
            *(uint64_t*)v160 = v162;
            *(uint64_t*)(v1 - 0x338) = v163;
            v97 = (struct s_7a8500_8 *)*(uint64_t*)v9;
            *(uint64_t*)(v1 - 0x330) = v97->field_38 - 0x90;
            v164 = v97->field_b0;
            uint64_t v165 = v164 + 2;
            v166 = v97->field_a8;
            uint64_t v167 = v97->field_b8;
            if (v167 < v165) {
                uint64_t v168;
                v166 = runtime_growslice(0x7ef1e0, v166, v164, v167, v165, &rbx=v164, &rcx=v168) /* arguments inferred */;
                v97 = (struct s_7a8500_8 *)*(uint64_t*)v9;
                v97->field_b8 = v168;
                if (g_193bc50 != 0) {
                    v169 = *(uint64_t*)v36;
                    runtime_gcWriteBarrier(v166) /* arguments inferred */;
                } else {
                    v97->field_a8 = v166;
                    v169 = *(uint64_t*)v36;
                }
            } else {
                v169 = *(uint64_t*)v36;
            }
            v97->field_b0 = v164 + 2;
            uint64_t v170 = v166 + ((v164 + v164 * 4) << 4);
            if (g_193bc50 != 0) {
                uint64_t v171 = v1 - 0x3e0;
                *(uint64_t*)v171 = v170 + 0x50;
                runtime_typedmemmove(0x7ef1e0, v170, v158, v169) /* arguments inferred */;
                runtime_typedmemmove(0x7ef1e0, *(uint64_t*)v171, v160) /* arguments inferred */;
                v97 = (struct s_7a8500_8 *)*(uint64_t*)v9;
            } else {
                *(uint64_t*)v23 = v91;
                uint64_t v172 = sub_462e5a(v169, v170) /* arguments inferred */;
                *(uint64_t*)v23 = *(uint64_t*)v23;
                sub_462e5a(v172) /* arguments inferred */;
                v91 = *(uint64_t*)v23;
            }
        } else {
            v97 = (struct s_7a8500_8 *)*(uint64_t*)v9;
        }
    }
    uint64_t v173 = v97->field_38;
    uint64_t v174 = v97->field_40;
    uint64_t v175 = *(uint64_t*)(v97->field_0 + 0x98);
    *(uint8_t*)v7 = 0;
    bool v176 = v175 == 0xe;
    uint64_t v178;
    uint64_t v179;
    uint64_t v180;
    uint64_t v181;
    uint64_t v177 = main___app__button(v97, 0x7fb4f9, 4, (uint64_t)(v176 ? 0x8023f8 : 0x7fcefa), (uint64_t)(v176 ? 0xf : 7), v173 - 0xb0, v174 - 0x46, 0x9c, 0x2a, &r8=v178, &r9=v179, &r10=v180, &r11=v181) /* arguments inferred */;
    uint64_t v182 = v1 - 0x390;
    *(uint64_t*)v23 = v91;
    uint64_t v183 = sub_462e5a(v177) /* arguments inferred */;
    uint64_t v184 = *(uint64_t*)v23;
    struct s_7a8500_9 *v185 = (struct s_7a8500_9 *)*(uint64_t*)v9;
    *(uint64_t*)(v1 - 0x380) = v185->field_38 - 0xc4;
    *(uint64_t*)(v1 - 0x378) = v185->field_40 - 0x62;
    uint64_t v186 = v185->field_b0;
    uint64_t v187 = v186 + 1;
    uint64_t v188 = v185->field_a8;
    uint64_t v189 = v185->field_b8;
    if (v189 < v187) {
        uint64_t v190;
        v183 = runtime_growslice(0x7ef1e0, v188, v186, v189, v187, /*?*/ v178, /*?*/ v179, /*?*/ v180, /*?*/ v181, &rbx=v186, &rcx=v190) /* arguments inferred */;
        v185 = (struct s_7a8500_9 *)*(uint64_t*)v9;
        v185->field_b8 = v190;
        if (g_193bc50 != 0) {
            runtime_gcWriteBarrier(v183) /* arguments inferred */;
        } else {
            v185->field_a8 = v183;
        }
        v188 = v183;
    }
    v185->field_b0 = v186 + 1;
    uint64_t v191 = v188 + ((v186 + v186 * 4) << 4);
    if (g_193bc50 != 0) {
        runtime_typedmemmove(0x7ef1e0, v191, v182, v191) /* arguments inferred */;
    } else {
        *(uint64_t*)v23 = v184;
        sub_462e5a(v183, v188) /* arguments inferred */;
    }
}
