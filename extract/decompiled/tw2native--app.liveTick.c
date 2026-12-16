struct s_77a7a0_1 {
    uint8_t pad_0[0x20];
    struct s_77a7a0_2 *field_20;
    uint64_t field_28;
    uint8_t pad_30[0x48];
    uint64_t field_78;
};
struct s_77a7a0_2 {
    uint32_t field_0;
    uint8_t field_4;
};
struct s_77a7a0_3 {
    uint64_t field_0;
    uint8_t pad_8[0x30];
    uint64_t field_38;
    uint64_t field_40;
};
struct s_77a7a0_4 {
    uint32_t field_0;
    uint8_t pad_4[4];
    uint64_t field_8;
    uint64_t field_10;
    uint8_t pad_18[8];
    uint64_t field_20;
    uint8_t pad_28[0x40];
    uint8_t field_68;
};
struct s_77a7a0_5 {
    uint64_t field_0;
    uint8_t pad_8[0x30];
    uint64_t field_38;
    uint64_t field_40;
};
struct s_77a7a0_6 {
    uint8_t pad_0[0x204];
    uint32_t field_204;
    uint64_t field_208;
};
struct s_77a7a0_7 {
    uint8_t pad_0[0xa0];
    uint64_t field_a0;
    uint64_t field_a8;
    uint64_t field_b0;
};
struct s_77a7a0_8 {
    uint8_t pad_0[0x38];
    uint64_t field_38;
    uint64_t field_40;
};
struct s_77a7a0_9 {
    uint8_t pad_0[0x90];
    uint64_t field_90;
    uint64_t field_98;
    uint8_t pad_a0[0x58];
    uint64_t field_f8;
    uint8_t pad_100[0x178];
    uint8_t field_278;
};
struct s_77a7a0_10 {
    uint64_t field_0;
    uint8_t pad_8[0x158];
    uint64_t field_160;
    uint8_t pad_168[0x58];
    uint64_t field_1c0;
};
struct s_77a7a0_11 {
    uint8_t pad_0[0x20];
    uint64_t field_20;
    uint64_t field_28;
};
struct s_77a7a0_12 {
    uint8_t pad_0[0x10];
    uint64_t field_10;
    uint8_t pad_18[8];
    uint64_t field_20;
};
struct s_77a7a0_13 {
    uint8_t pad_0[0xa0];
    uint64_t field_a0;
    uint8_t pad_a8[8];
    uint64_t field_b0;
};
struct s_77a7a0_14 {
    uint64_t field_0;
    uint8_t pad_8[0x160];
    uint64_t field_168;
    uint64_t field_170;
    uint8_t pad_178[0x68];
    uint8_t field_1e0;
    uint8_t pad_1e1[7];
    uint64_t field_1e8;
    uint8_t pad_1f0[0x10];
    uint8_t field_200;
    uint8_t pad_201[1];
    uint8_t field_202;
    uint8_t pad_203[1];
    uint32_t field_204;
};
struct s_77a7a0_15 {
    uint8_t pad_0[0x168];
    uint64_t field_168;
    uint64_t field_170;
};
struct s_77a7a0_16 {
    uint8_t pad_0[0x60];
    uint64_t field_60;
    uint8_t pad_68[0x120];
    uint64_t field_188;
    uint64_t field_190;
};
struct s_77a7a0_17 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 123 calls with inferred arguments
void main___app__liveTick(uint64_t *rax) {
    extern uint32_t g_193bc50;
    extern uint64_t g_aa9fc8, g_aa99e0, g_aa9648, g_aa9c38, g_aa9b60, g_aa9c18, g_aa9d28, g_aa9a98, g_18e3e50;
    uint64_t v6, v18, v19, v65, v79, v188, v222, v224;
    uint128_t v221, v250;
    struct s_77a7a0_14 *v89;
    struct s_77a7a0_3 *v220;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t *v4 = rax;
    uint64_t v5 = mxcsr;
    while (true) {
        v6 = v1 - 0x690;
        if (v6 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = (uint64_t)v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t **)(unknown_rsp_77c0c0 + 8);
        v1 = unknown_rsp_77c0c0;
        v2 = unknown_r14_77c0c0;
        v3 = unknown_rbp_77c0c0;
        v5 = unknown_mxcsr_77c0c0;
    }
    uint64_t v7 = v1 - 0x710;
    uint64_t v8 = v1 - 8;
    *(uint64_t*)v8 = v3;
    if ((int64_t)v4[0x2c] <= 0) return;
    uint64_t v9 = v1 + 8;
    *(uint64_t*)v9 = (uint64_t)v4;
    uint64_t *v10 = v4 + 0x38 /* 0x1c0 bytes */;
    int64_t v11 = *v10;
    if (v11 <= 1) {
        if (v11 == 0) {
            *v10 = 1;
            uint64_t v12 = v4[0x30];
            uint64_t v13 = v4[0x2f];
            if (v12 == 0) return;
            main_setText(v4[0xb], v13, v12) /* arguments inferred */;
            struct s_77a7a0_16 *v14 = (struct s_77a7a0_16 *)*(uint64_t*)v9;
            main_setText(v14->field_60, v14->field_188, v14->field_190) /* arguments inferred */;
            main___app__doLogin(*(uint64_t*)v9, 0) /* arguments inferred */;
            return;
        }
        if (v11 != 1) return;
        uint64_t *v15 = *(uint64_t **)v4;
        uint64_t *v16 = *(uint64_t **)(v15 + 4 /* 0x20 bytes */);
        if (v15[5] != 8 || *v16 != 0x7473696c72616863) return;
        struct s_77a7a0_17 *v17 = (struct s_77a7a0_17 *)v15[0x37];
        if (v15[0x38] == 0) return;
        v18 = v4[0x34];
        v19 = v4[0x33];
        if (v18 == 0) {
            v18 = v17->field_8;
            v19 = v17->field_0;
        }
        if (v4[0x45] != 0) {
            v15[0x40] = v18;
            if (g_193bc50 != 0) {
                v4 = (uint64_t *)runtime_gcWriteBarrierR9(v4) /* arguments inferred */;
            } else {
                v15[0x3f] = v19;
            }
            tx2_internal_miniclient___Session__SendSelect(v4[0x45]) /* arguments inferred */;
            v4 = *(uint64_t **)v9;
        }
        v4[0x38] = 2;
        uint64_t v22;
        uint64_t v21;
        uint64_t v20 = time_Now(v4, &rbx=v22, &rcx=v21) /* arguments inferred */;
        uint64_t *v23 = *(uint64_t **)v9;
        v23[0x35] = v20;
        v23[0x36] = v22;
        if (g_193bc50 != 0) {
            runtime_gcWriteBarrierCX(v20) /* arguments inferred */;
            return;
        }
        v23[0x37] = v21;
        return;
    }
    if (v11 != 2) {
        if (v11 != 3) return;
        if (*(uint8_t*)((uint64_t)v4 + 0x202) != 0) {
            struct s_77a7a0_9 *v24 = (struct s_77a7a0_9 *)*v4;
            if (v24->field_278 == 0 || v24->field_90 != 0 || v24->field_98 == 0xe) {
                if (v24->field_98 == 0xe && v24->field_f8 == 0) {
                    main___game__nearestStone(v24) /* arguments inferred */;
                    uint128_t v25 = __result_xmm2();
                    flags_t v26 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm2=v25, src=(uint64_t)g_aa9a98);
                    if (!__x86_cond_be(v26)) {
                        uint64_t v27 = __x86_float_bits64_integer_bits64_to_signed_truncate__rax(mxcsr=v5, src=(uint64_t)v25);
                        uint64_t v28 = strconv_FormatInt(v27, 0xa) /* arguments inferred */;
                        uint64_t v30;
                        uint64_t v29 = runtime_concatstring3(v1 - 0x578, &g_80ee0c, 0x1a, v28, &rbx=v30) /* arguments inferred */;
                        uint64_t v31 = v1 - 0x460;
                        *(uint64_t*)v31 = v29;
                        uint64_t v32 = v1 - 0x5a0;
                        *(uint64_t*)v32 = v30;
                        runtime_printlock(v29) /* arguments inferred */;
                        uint64_t v33 = runtime_printstring(*(uint64_t*)v31, *(uint64_t*)v32) /* arguments inferred */;
                        uint64_t v34 = runtime_printnl(v33) /* arguments inferred */;
                        runtime_printunlock(v34) /* arguments inferred */;
                        main___app__onHit(*(uint64_t*)v9, &g_7fb4f9, 4) /* arguments inferred */;
                    }
                    v4 = *(uint64_t **)v9;
                }
            } else {
                runtime_printlock(v4) /* arguments inferred */;
                uint64_t v35 = runtime_printstring(&g_81111f, 0x1d) /* arguments inferred */;
                runtime_printunlock(v35) /* arguments inferred */;
                main___app__onHit(*(uint64_t*)v9, &g_7fb4e9, 4) /* arguments inferred */;
                v4 = *(uint64_t **)v9;
            }
        }
        if (*(uint8_t*)(v4 + 0x40 /* 0x200 bytes */) != 0 && *(uint32_t*)(*v4 + 0xf0) == 0) {
            main___app__livePickFight(v4) /* arguments inferred */;
            v4 = *(uint64_t **)v9;
        }
        uint64_t v36 = time_Since(v4[0x35], v4[0x36], v4[0x37]) /* arguments inferred */;
        struct s_77a7a0_10 *v37 = (struct s_77a7a0_10 *)*(uint64_t*)v9;
        if ((int64_t)v36 <= (int64_t)(v37->field_160 * 0x3b9aca00)) return;
        v37->field_1c0 = 4;
        uint64_t *v38 = v37->field_0;
        uint64_t v40;
        uint64_t v39 = strconv_FormatInt(v38[0xe], 0xa, v38, &rbx=v40) /* arguments inferred */;
        uint64_t v41 = v1 - 0x4a0;
        *(uint64_t*)v41 = v39;
        uint64_t v42 = v1 - 0x618;
        *(uint64_t*)v42 = v40;
        uint64_t *v43 = *(uint64_t **)v9;
        uint64_t v45;
        uint64_t v44 = strconv_FormatInt(*(uint64_t*)(*v43 + 0x78), 0xa, v43, &rbx=v45) /* arguments inferred */;
        uint64_t v46 = v1 - 0x4a8;
        *(uint64_t*)v46 = v44;
        uint64_t v47 = v1 - 0x620;
        *(uint64_t*)v47 = v45;
        uint64_t *v48 = *(uint64_t **)v9;
        uint64_t v50;
        uint64_t v49 = strconv_FormatInt(*(uint64_t*)(*v48 + 0x68), 0xa, v48, &rbx=v50) /* arguments inferred */;
        uint64_t v51 = v1 - 0x4b0;
        *(uint64_t*)v51 = v49;
        uint64_t v52 = v1 - 0x628;
        *(uint64_t*)v52 = v50;
        uint64_t *v53 = *(uint64_t **)v9;
        uint64_t v55;
        uint64_t v54 = strconv_FormatInt(*(uint64_t*)(*v53 + 0x90), 0xa, v53, &rbx=v55) /* arguments inferred */;
        uint64_t v56 = v1 - 0x4b8;
        *(uint64_t*)v56 = v54;
        uint64_t v57 = v1 - 0x630;
        *(uint64_t*)v57 = v55;
        uint64_t *v58 = *(uint64_t **)v9;
        uint64_t v60;
        uint64_t v59 = strconv_FormatInt(*(uint32_t*)(*v58 + 0x50), 0xa, v58, &rbx=v60) /* arguments inferred */;
        uint64_t v61 = v1 - 0x4c0;
        *(uint64_t*)v61 = v59;
        uint64_t v62 = v1 - 0x638;
        *(uint64_t*)v62 = v60;
        uint64_t *v63 = *(uint64_t **)v9;
        uint64_t *v64 = *(uint64_t **)(*v63 + 0xe0);
        v65 = (v64 == 0) ? 0 : *v64;
        uint64_t v67;
        uint64_t v66 = strconv_FormatInt(v65, 0xa, v63, &rbx=v67) /* arguments inferred */;
        uint64_t v68 = v1 - 0x4c8;
        *(uint64_t*)v68 = v66;
        uint64_t v69 = v1 - 0x640;
        *(uint64_t*)v69 = v67;
        uint64_t *v70 = *(uint64_t **)v9;
        uint64_t v72;
        uint64_t v71 = strconv_FormatInt(*(uint64_t*)(*v70 + 0x98), 0xa, v70, &rbx=v72) /* arguments inferred */;
        uint64_t v73 = v1 - 0x4d0;
        *(uint64_t*)v73 = v71;
        uint64_t v74 = v1 - 0x648;
        *(uint64_t*)v74 = v72;
        uint64_t v75 = main___game__typStat(*(uint64_t*)(*(uint64_t*)v9)) /* arguments inferred */;
        uint64_t v76 = v1 - 0x720;
        *(uint64_t*)v76 = v8;
        uint64_t v78;
        uint64_t v77 = sub_462d96(v75, &rbx=v78) /* arguments inferred */;
        v79 = *(uint64_t*)v76;
        struct s_77a7a0_11 *v80 = (struct s_77a7a0_11 *)*(uint64_t*)(*(uint64_t*)v9);
        uint64_t v81 = v80->field_20;
        uint64_t v82 = v80->field_28;
        *(uint64_t*)(v1 - 0x128) = v81;
        *(uint64_t*)(v1 - 0x120) = v82;
        *(uint64_t*)(v1 - 0x108) = *(uint64_t*)v41;
        *(uint64_t*)(v1 - 0x100) = *(uint64_t*)v42;
        *(uint64_t*)(v1 - 0xe8) = *(uint64_t*)v46;
        *(uint64_t*)(v1 - 0xe0) = *(uint64_t*)v47;
        *(uint64_t*)(v1 - 0xc8) = *(uint64_t*)v51;
        *(uint64_t*)(v1 - 0xc0) = *(uint64_t*)v52;
        *(uint64_t*)(v1 - 0xa8) = *(uint64_t*)v56;
        *(uint64_t*)(v1 - 0xa0) = *(uint64_t*)v57;
        *(uint64_t*)(v1 - 0x88) = *(uint64_t*)v61;
        *(uint64_t*)(v1 - 0x80) = *(uint64_t*)v62;
        *(uint64_t*)(v1 - 0x68) = *(uint64_t*)v68;
        *(uint64_t*)(v1 - 0x60) = *(uint64_t*)v69;
        *(uint64_t*)(v1 - 0x48) = *(uint64_t*)v73;
        *(uint64_t*)(v1 - 0x40) = *(uint64_t*)v74;
        *(uint64_t*)(v1 - 0x28) = v77;
        *(uint64_t*)(v1 - 0x20) = v78;
        uint64_t v84;
        uint64_t v83 = runtime_concatstrings(0, v1 - 0x138, 0x13, 0x13, v81, &rbx=v84) /* arguments inferred */;
        uint64_t v85 = v1 - 0x460;
        *(uint64_t*)v85 = v83;
        uint64_t v86 = v1 - 0x5a0;
        *(uint64_t*)v86 = v84;
        runtime_printlock(v83) /* arguments inferred */;
        uint64_t v87 = runtime_printstring(*(uint64_t*)v85, *(uint64_t*)v86) /* arguments inferred */;
        uint64_t v88 = runtime_printnl(v87) /* arguments inferred */;
        runtime_printunlock(v88) /* arguments inferred */;
        v89 = (struct s_77a7a0_14 *)*(uint64_t*)v9;
        if (v89->field_200 != 0) {
            uint64_t v90 = runtime_mapaccess1_fast32(0x7cdc00, *(uint64_t*)(v89->field_0 + 0xe0), v89->field_204) /* arguments inferred */;
            if (*(uint64_t*)v90 == 0) {
                uint32_t *v91 = *(uint32_t **)v9;
                uint64_t v92 = strconv_FormatInt(v91[0x81], 0xa, v91) /* arguments inferred */;
                uint64_t v94;
                uint64_t v93 = runtime_concatstring2(v1 - 0x598, 0x811a03, 0x1e, v92, &rbx=v94) /* arguments inferred */;
                *(uint64_t*)v85 = v93;
                *(uint64_t*)v86 = v94;
                runtime_printlock(v93) /* arguments inferred */;
                uint64_t v95 = runtime_printstring(*(uint64_t*)v85, *(uint64_t*)v86) /* arguments inferred */;
                uint64_t v96 = runtime_printnl(v95) /* arguments inferred */;
                runtime_printunlock(v96) /* arguments inferred */;
            } else {
                uint64_t v97 = v1 - 0x470;
                *(uint64_t*)v97 = *(uint64_t*)v90;
                uint32_t *v98 = *(uint32_t **)v9;
                uint64_t v100;
                uint64_t v99 = strconv_FormatInt(v98[0x81], 0xa, v98, &rbx=v100) /* arguments inferred */;
                uint64_t v101 = v1 - 0x4d8;
                *(uint64_t*)v101 = v99;
                uint64_t v102 = v1 - 0x650;
                *(uint64_t*)v102 = v100;
                uint64_t *v103 = *(uint64_t **)v9;
                uint64_t v105;
                uint64_t v104 = strconv_FormatInt(v103[0x41], 0xa, v103, &rbx=v105) /* arguments inferred */;
                uint64_t v106 = v1 - 0x4e0;
                *(uint64_t*)v106 = v104;
                uint64_t v107 = v1 - 0x658;
                *(uint64_t*)v107 = v105;
                uint64_t *v108 = *(uint64_t **)v97;
                uint64_t v110;
                uint64_t v109 = strconv_FormatInt(v108[6], 0xa, v108, &rbx=v110) /* arguments inferred */;
                uint64_t v111 = v1 - 0x4e8;
                *(uint64_t*)v111 = v109;
                uint64_t v112 = v1 - 0x660;
                *(uint64_t*)v112 = v110;
                uint64_t *v113 = *(uint64_t **)v97;
                uint64_t v115;
                uint64_t v114 = strconv_FormatInt(v113[7], 0xa, v113, &rbx=v115) /* arguments inferred */;
                uint64_t v116 = v1 - 0x4f0;
                *(uint64_t*)v116 = v114;
                uint64_t v117 = v1 - 0x668;
                *(uint64_t*)v117 = v115;
                uint8_t *v118 = *(uint8_t **)v97;
                uint64_t v120;
                uint64_t v119 = strconv_FormatInt(v118[0x68], 0xa, v118, &rbx=v120) /* arguments inferred */;
                uint64_t v121 = v1 - 0x4f8;
                *(uint64_t*)v121 = v119;
                uint64_t v122 = v1 - 0x670;
                *(uint64_t*)v122 = v120;
                uint64_t *v123 = *(uint64_t **)v9;
                uint64_t v125;
                uint64_t v124 = strconv_FormatInt(*(uint64_t*)(*v123 + 0x1b0), 0xa, v123, &rbx=v125) /* arguments inferred */;
                uint64_t v126 = v1 - 0x500;
                *(uint64_t*)v126 = v124;
                uint64_t v127 = v1 - 0x678;
                *(uint64_t*)v127 = v125;
                uint64_t v128 = *(uint64_t*)(*(uint64_t*)v9);
                struct s_77a7a0_12 *v129 = (struct s_77a7a0_12 *)*(uint64_t*)v97;
                uint128_t v130 = __x86_float_bits64_subtract__xmm0(mxcsr=v5, xmm0=(uint128_t)v129->field_10, src=*(uint64_t*)(v128 + 0xa0));
                uint128_t v131 = __x86_float_bits64_subtract__xmm1(mxcsr=v5, xmm1=(uint128_t)v129->field_20, src=*(uint64_t*)(v128 + 0xb0));
                *(uint64_t*)v7 = v130;
                *(uint64_t*)(v1 - 0x708) = v131;
                math_archHypot(v124) /* arguments inferred */;
                uint64_t v132 = strconv_FormatFloat(0x66, 1, 0x40) /* arguments inferred */;
                uint64_t v133 = v1 - 0x228;
                *(uint64_t*)v76 = v79;
                uint64_t v135;
                uint64_t v134 = sub_462ab8(v132, &rbx=v135) /* arguments inferred */;
                v79 = *(uint64_t*)v76;
                *(uint64_t*)v133 = 0x80646a;
                *(uint64_t*)(v1 - 0x220) = 0x13;
                *(uint64_t*)(v1 - 0x218) = *(uint64_t*)v101;
                *(uint64_t*)(v1 - 0x210) = *(uint64_t*)v102;
                *(uint64_t*)(v1 - 0x208) = 0x7fb1e1;
                *(uint64_t*)(v1 - 0x200) = 4;
                *(uint64_t*)(v1 - 0x1f8) = *(uint64_t*)v106;
                *(uint64_t*)(v1 - 0x1f0) = *(uint64_t*)v107;
                *(uint64_t*)(v1 - 0x1e8) = 0x7fb738;
                *(uint64_t*)(v1 - 0x1e0) = 5;
                *(uint64_t*)(v1 - 0x1d8) = *(uint64_t*)v111;
                *(uint64_t*)(v1 - 0x1d0) = *(uint64_t*)v112;
                *(uint64_t*)(v1 - 0x1c8) = 0x7fab70;
                *(uint64_t*)(v1 - 0x1c0) = 1;
                *(uint64_t*)(v1 - 0x1b8) = *(uint64_t*)v116;
                *(uint64_t*)(v1 - 0x1b0) = *(uint64_t*)v117;
                *(uint64_t*)(v1 - 0x1a8) = 0x7fc78a;
                *(uint64_t*)(v1 - 0x1a0) = 7;
                *(uint64_t*)(v1 - 0x198) = *(uint64_t*)v121;
                *(uint64_t*)(v1 - 0x190) = *(uint64_t*)v122;
                *(uint64_t*)(v1 - 0x188) = 0x7fcfc6;
                *(uint64_t*)(v1 - 0x180) = 8;
                *(uint64_t*)(v1 - 0x178) = *(uint64_t*)v126;
                *(uint64_t*)(v1 - 0x170) = *(uint64_t*)v127;
                *(uint64_t*)(v1 - 0x168) = 0x7fd7be;
                *(uint64_t*)(v1 - 0x160) = 8;
                *(uint64_t*)(v1 - 0x158) = v134;
                *(uint64_t*)(v1 - 0x150) = v135;
                *(uint64_t*)(v1 - 0x148) = 0x7fab82;
                *(uint64_t*)(v1 - 0x140) = 1;
                uint64_t v137;
                uint64_t v136 = runtime_concatstrings(0, v133, 0xf, 0xf, &rbx=v137) /* arguments inferred */;
                *(uint64_t*)v85 = v136;
                *(uint64_t*)v86 = v137;
                runtime_printlock(v136) /* arguments inferred */;
                uint64_t v138 = runtime_printstring(*(uint64_t*)v85, *(uint64_t*)v86) /* arguments inferred */;
                uint64_t v139 = runtime_printnl(v138) /* arguments inferred */;
                runtime_printunlock(v139) /* arguments inferred */;
            }
            v89 = (struct s_77a7a0_14 *)*(uint64_t*)v9;
        }
        if (v89->field_202 != 0) {
            uint64_t v140 = *(uint64_t*)(v89->field_0 + 0x98);
            uint64_t v142;
            uint64_t v141 = strconv_FormatInt(v140, 0xa, v140, &rbx=v142) /* arguments inferred */;
            uint64_t v143 = v1 - 0x508;
            *(uint64_t*)v143 = v141;
            uint64_t v144 = v1 - 0x680;
            *(uint64_t*)v144 = v142;
            uint64_t *v145 = *(uint64_t **)v9;
            uint64_t v147;
            uint64_t v146 = strconv_FormatInt(*(uint64_t*)(*v145 + 0x90), 0xa, v145, &rbx=v147) /* arguments inferred */;
            uint64_t v148 = v1 - 0x510;
            *(uint64_t*)v148 = v146;
            uint64_t v149 = v1 - 0x688;
            *(uint64_t*)v149 = v147;
            main___game__nearestStone(*(uint64_t*)(*(uint64_t*)v9)) /* arguments inferred */;
            uint64_t v151;
            uint64_t v150 = strconv_FormatFloat(0x66, 1, 0x40, &rbx=v151) /* arguments inferred */;
            uint64_t v152 = v1 - 0x518;
            *(uint64_t*)v152 = v150;
            *(uint64_t*)v6 = v151;
            uint64_t *v153 = *(uint64_t **)v9;
            uint64_t v154 = strconv_FormatInt(*(uint8_t*)(*v153 + 0x279), 0xa, v153) /* arguments inferred */;
            uint64_t v155 = v1 - 0x3f8;
            *(uint64_t*)v76 = v79;
            uint64_t v157;
            uint64_t v156 = sub_462ae2(v154, &rbx=v157) /* arguments inferred */;
            v79 = *(uint64_t*)v76;
            *(uint64_t*)v155 = 0x80908c;
            *(uint64_t*)(v1 - 0x3f0) = 0x15;
            *(uint64_t*)(v1 - 0x3e8) = *(uint64_t*)v143;
            *(uint64_t*)(v1 - 0x3e0) = *(uint64_t*)v144;
            *(uint64_t*)(v1 - 0x3d8) = 0x7fc78a;
            *(uint64_t*)(v1 - 0x3d0) = 7;
            *(uint64_t*)(v1 - 0x3c8) = *(uint64_t*)v148;
            *(uint64_t*)(v1 - 0x3c0) = *(uint64_t*)v149;
            *(uint64_t*)(v1 - 0x3b8) = 0x8007ff;
            *(uint64_t*)(v1 - 0x3b0) = 0xe;
            *(uint64_t*)(v1 - 0x3a8) = *(uint64_t*)v152;
            *(uint64_t*)(v1 - 0x3a0) = *(uint64_t*)v6;
            *(uint64_t*)(v1 - 0x398) = 0x7fde50;
            *(uint64_t*)(v1 - 0x390) = 9;
            *(uint64_t*)(v1 - 0x388) = v156;
            *(uint64_t*)(v1 - 0x380) = v157;
            uint64_t v159;
            uint64_t v158 = runtime_concatstrings(0, v155, 8, 8, &rbx=v159) /* arguments inferred */;
            *(uint64_t*)v85 = v158;
            *(uint64_t*)v86 = v159;
            runtime_printlock(v158) /* arguments inferred */;
            uint64_t v160 = runtime_printstring(*(uint64_t*)v85, *(uint64_t*)v86) /* arguments inferred */;
            uint64_t v161 = runtime_printnl(v160) /* arguments inferred */;
            runtime_printunlock(v161) /* arguments inferred */;
            v89 = (struct s_77a7a0_14 *)*(uint64_t*)v9;
        }
        if (v89->field_1e0 != 0) {
            struct s_77a7a0_13 *v162 = (struct s_77a7a0_13 *)v89->field_0;
            uint64_t v163 = v1 - 0x5a8;
            *(uint64_t*)v163 = v162->field_a0;
            uint128_t v164 = __x86_float_bits64_subtract__xmm2(mxcsr=v5, xmm2=(uint128_t)v162->field_b0, src=*(uint64_t*)((uint64_t)v89 + 0x1f8));
            uint64_t v165 = v1 - 0x5c0;
            *(uint64_t*)v165 = v164;
            uint64_t v166 = v1 - 0x5e0;
            *(uint64_t*)v166 = v89->field_1e8;
            uint64_t v168;
            uint64_t v167 = strconv_FormatFloat(0x66, 1, 0x40, &rbx=v168) /* arguments inferred */;
            uint64_t v169 = v1 - 0x520;
            *(uint64_t*)v169 = v167;
            uint64_t v170 = v1 - 0x698;
            *(uint64_t*)v170 = v168;
            uint64_t v172;
            uint64_t v171 = strconv_FormatFloat(0x66, 1, 0x40, &rbx=v172) /* arguments inferred */;
            uint64_t v173 = v1 - 0x528;
            *(uint64_t*)v173 = v171;
            uint64_t v174 = v1 - 0x6a0;
            *(uint64_t*)v174 = v172;
            uint64_t v176;
            uint64_t v175 = strconv_FormatFloat(0x66, 1, 0x40, &rbx=v176) /* arguments inferred */;
            uint64_t v177 = v1 - 0x530;
            *(uint64_t*)v177 = v175;
            uint64_t v178 = v1 - 0x6a8;
            *(uint64_t*)v178 = v176;
            uint64_t v180;
            uint64_t v179 = strconv_FormatFloat(0x66, 1, 0x40, &rbx=v180) /* arguments inferred */;
            uint64_t v181 = v1 - 0x538;
            *(uint64_t*)v181 = v179;
            uint64_t v182 = v1 - 0x6b0;
            *(uint64_t*)v182 = v180;
            uint128_t v183 = __x86_float_bits64_subtract__xmm1(mxcsr=v5, xmm1=(uint128_t)*(uint64_t*)v163, src=(uint64_t)*(uint64_t*)v166);
            uint128_t v184 = __x86_float_bits64_multiply__xmm1(mxcsr=v5, xmm1=v183, src=(uint64_t)v183);
            uint128_t v185 = __x86_float_bits64_multiply__xmm2(mxcsr=v5, xmm2=(uint128_t)*(uint64_t*)v165, src=(uint64_t)*(uint64_t*)v165);
            uint128_t v186 = __x86_float_bits64_add__xmm2(mxcsr=v5, xmm2=v185, src=(uint64_t)v184);
            flags_t v187 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm1=0, src=(uint64_t)v186);
            if (!__x86_cond_ae(v187)) {
                v188 = 0;
                while ((int64_t)v188 < 0x18) {
                    v188 = v188 + 1;
                }
            }
            uint64_t v189 = strconv_FormatFloat(0x66, 1, 0x40) /* arguments inferred */;
            uint64_t v190 = v1 - 0x2d8;
            *(uint64_t*)v76 = v79;
            uint64_t v192;
            uint64_t v191 = sub_462acf(v189, &rbx=v192) /* arguments inferred */;
            *(uint64_t*)v190 = 0x802cf7;
            *(uint64_t*)(v1 - 0x2d0) = 0x10;
            *(uint64_t*)(v1 - 0x2c8) = *(uint64_t*)v169;
            *(uint64_t*)(v1 - 0x2c0) = *(uint64_t*)v170;
            *(uint64_t*)(v1 - 0x2b8) = 0x7fab6d;
            *(uint64_t*)(v1 - 0x2b0) = 1;
            *(uint64_t*)(v1 - 0x2a8) = *(uint64_t*)v173;
            *(uint64_t*)(v1 - 0x2a0) = *(uint64_t*)v174;
            *(uint64_t*)(v1 - 0x298) = 0x7fc7e5;
            *(uint64_t*)(v1 - 0x290) = 7;
            *(uint64_t*)(v1 - 0x288) = *(uint64_t*)v177;
            *(uint64_t*)(v1 - 0x280) = *(uint64_t*)v178;
            *(uint64_t*)(v1 - 0x278) = 0x7fab6d;
            *(uint64_t*)(v1 - 0x270) = 1;
            *(uint64_t*)(v1 - 0x268) = *(uint64_t*)v181;
            *(uint64_t*)(v1 - 0x260) = *(uint64_t*)v182;
            *(uint64_t*)(v1 - 0x258) = 0x7fd883;
            *(uint64_t*)(v1 - 0x250) = 9;
            *(uint64_t*)(v1 - 0x248) = v191;
            *(uint64_t*)(v1 - 0x240) = v192;
            *(uint64_t*)(v1 - 0x238) = 0x7fab82;
            *(uint64_t*)(v1 - 0x230) = 1;
            uint64_t v194;
            uint64_t v193 = runtime_concatstrings(0, v190, 0xb, 0xb, *(uint64_t*)v178, &rbx=v194) /* arguments inferred */;
            *(uint64_t*)v85 = v193;
            *(uint64_t*)v86 = v194;
            runtime_printlock(v193) /* arguments inferred */;
            uint64_t v195 = runtime_printstring(*(uint64_t*)v85, *(uint64_t*)v86) /* arguments inferred */;
            uint64_t v196 = runtime_printnl(v195) /* arguments inferred */;
            runtime_printunlock(v196) /* arguments inferred */;
            v89 = (struct s_77a7a0_14 *)*(uint64_t*)v9;
        }
        uint64_t v197 = v89->field_170;
        uint64_t v198 = v89->field_168;
        if (v197 != 0) {
            uint64_t v199 = main___app__capture(v89, v198, v197) /* arguments inferred */;
            if (v199 == 0) {
                struct s_77a7a0_15 *v200 = (struct s_77a7a0_15 *)*(uint64_t*)v9;
                *(uint64_t*)v85 = v200->field_168;
                uint64_t v201 = v200->field_170;
                *(uint64_t*)v86 = v201;
                runtime_printlock(v201) /* arguments inferred */;
                runtime_printstring(0x8050a4, 0x12) /* arguments inferred */;
                uint64_t v202 = runtime_printstring(*(uint64_t*)v85, *(uint64_t*)v86) /* arguments inferred */;
                uint64_t v203 = runtime_printnl(v202) /* arguments inferred */;
                runtime_printunlock(v203) /* arguments inferred */;
            } else {
                uint64_t v205;
                uint64_t v204 = ((uint64_t (*)())*(uint64_t*)(v199 + 0x18))(/* unknown arguments */&rbx=v205);
                *(uint64_t*)v85 = v204;
                *(uint64_t*)v86 = v205;
                runtime_printlock(v204) /* arguments inferred */;
                runtime_printstring(0x80904d, 0x15) /* arguments inferred */;
                uint64_t v206 = runtime_printstring(*(uint64_t*)v85, *(uint64_t*)v86) /* arguments inferred */;
                uint64_t v207 = runtime_printnl(v206) /* arguments inferred */;
                runtime_printunlock(v207) /* arguments inferred */;
            }
        }
        uint64_t v208 = runtime_newobject(0x7c4960) /* arguments inferred */;
        syscall___LazyProc__Call(g_18e3e50, v208, 1, 1) /* arguments inferred */;
        return;
    }
    struct s_77a7a0_1 *v209 = (struct s_77a7a0_1 *)*v4;
    struct s_77a7a0_2 *v210 = v209->field_20;
    if (v209->field_28 != 5 || v210->field_0 != 0x6c726f77 || v210->field_4 != 0x64 || (int64_t)v209->field_78 <= 0) return;
    *v10 = 3;
    uint64_t v213;
    uint64_t v212;
    uint64_t v211 = time_Now(v4, &rbx=v213, &rcx=v212) /* arguments inferred */;
    uint64_t v214 = *(uint64_t*)v9;
    *(uint64_t*)(v214 + 0x1a8) = v211;
    *(uint64_t*)(v214 + 0x1b0) = v213;
    if (g_193bc50 != 0) {
        v211 = runtime_gcWriteBarrierCX(v211) /* arguments inferred */;
        v214 = unknown_rdx_77a874;
    } else {
        *(uint64_t*)(v214 + 0x1b8) = v212;
    }
    if (*(uint8_t*)(v214 + 0x201) != 0) {
        v211 = main___app__onHit(/* unknown arguments */);
        v214 = *(uint64_t*)v9;
    }
    if (*(uint8_t*)(v214 + 0x200) != 0) {
        uint64_t v215 = v1 - 0x458;
        uint64_t v216 = v1 - 0x478;
        uint64_t v217 = v1 - 0x720;
        uint64_t v218 = *(uint64_t*)(*(uint64_t*)v214 + 0xe0);
        *(uint64_t*)v217 = v8;
        sub_462aeb(v211, v218) /* arguments inferred */;
        uint64_t v219 = *(uint64_t*)v217;
        runtime_mapiterinit(&g_7cdc00) /* arguments inferred */;
        v220 = (struct s_77a7a0_3 *)*(uint64_t*)v9;
        v221 = (uint128_t)g_aa9fc8;
        v222 = 0;
        while (*(uint64_t*)v215 != 0) {
            struct s_77a7a0_4 *v223 = (struct s_77a7a0_4 *)*(uint64_t*)(*(uint64_t*)(v1 - 0x450));
            v224 = v223->field_8;
            if (v224 == 0x5a || v224 == 0x2b) {
                if (v223->field_68 != 0) {
                    v224 = v220->field_0;
                    uint128_t v225 = __x86_float_bits64_subtract__xmm1(mxcsr=v5, xmm1=(uint128_t)v223->field_10, src=*(uint64_t*)(v224 + 0xb8));
                    uint128_t v226 = (uint128_t)g_aa99e0;
                    uint128_t v227 = __x86_float_bits64_multiply__xmm1(mxcsr=v5, xmm1=v225, src=(uint64_t)v226);
                    uint128_t v228 = __x86_float_bits64_integer_bits64_from_signed__xmm4(mxcsr=v5, xmm4=0, src=v220->field_38);
                    uint128_t v229 = __x86_float_bits64_multiply__xmm5(mxcsr=v5, xmm5=(uint128_t)g_aa9648, src=(uint64_t)v228);
                    uint128_t v230 = __x86_float_bits64_add__xmm1(mxcsr=v5, xmm1=v227, src=(uint64_t)v229);
                    uint128_t v231 = __x86_float_bits64_subtract__xmm2(mxcsr=v5, xmm2=(uint128_t)v223->field_20, src=*(uint64_t*)(v224 + 0xc8));
                    uint128_t v232 = __x86_float_bits64_multiply__xmm2(mxcsr=v5, xmm2=v231, src=(uint64_t)v226);
                    uint128_t v233 = __x86_float_bits64_integer_bits64_from_signed__xmm6(mxcsr=v5, xmm6=0, src=v220->field_40);
                    uint128_t v234 = __x86_float_bits64_multiply__xmm7(mxcsr=v5, xmm7=(uint128_t)g_aa9648, src=(uint64_t)v233);
                    uint128_t v235 = __x86_float_bits64_add__xmm8(mxcsr=v5, xmm8=(uint128_t)g_aa9c38, src=(uint64_t)v234);
                    uint128_t v236 = __x86_float_bits64_add__xmm2(mxcsr=v5, xmm2=v232, src=(uint64_t)v235);
                    uint128_t v237 = (uint128_t)g_aa9b60;
                    flags_t v238 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm8=v237, src=(uint64_t)v230);
                    if (!__x86_cond_a(v238)) {
                        uint128_t v239 = __x86_float_bits64_subtract__xmm4(mxcsr=v5, xmm4=v228, src=(uint64_t)v237);
                        flags_t v240 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm1=v230, src=(uint64_t)v239);
                        if (!__x86_cond_a(v240)) {
                            flags_t v241 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm4=(uint128_t)g_aa9c18, src=(uint64_t)v236);
                            if (!__x86_cond_a(v241)) {
                                uint128_t v242 = __x86_float_bits64_subtract__xmm6(mxcsr=v5, xmm6=v233, src=(uint64_t)g_aa9d28);
                                flags_t v243 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm2=v236, src=(uint64_t)v242);
                                if (!__x86_cond_a(v243)) {
                                    uint128_t v244 = __x86_float_bits64_subtract__xmm1(mxcsr=v5, xmm1=v230, src=(uint64_t)v229);
                                    uint128_t v245 = __x86_float_bits64_multiply__xmm1(mxcsr=v5, xmm1=v244, src=(uint64_t)v244);
                                    uint128_t v246 = __x86_float_bits64_subtract__xmm2(mxcsr=v5, xmm2=v236, src=(uint64_t)v234);
                                    uint128_t v247 = __x86_float_bits64_multiply__xmm2(mxcsr=v5, xmm2=v246, src=(uint64_t)v246);
                                    uint128_t v248 = __x86_float_bits64_add__xmm2(mxcsr=v5, xmm2=v247, src=(uint64_t)v245);
                                    flags_t v249 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm1=0, src=(uint64_t)v248);
                                    if (__x86_cond_ae(v249)) {
                                        v250 = 0;
                                    } else {
                                        v224 = 0;
                                        v250 = v248;
                                        while ((int64_t)v224 < 0x18) {
                                            v224 = v224 + 1;
                                            uint128_t v251 = __x86_float_bits64_divide__xmm5(mxcsr=v5, xmm5=v248, src=(uint64_t)v250);
                                            uint128_t v252 = __x86_float_bits64_add__xmm2(mxcsr=v5, xmm2=v250, src=(uint64_t)v251);
                                            v250 = __x86_float_bits64_multiply__xmm2(mxcsr=v5, xmm2=v252, src=(uint64_t)g_aa9648);
                                        }
                                    }
                                    flags_t v253 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm0=v221, src=(uint64_t)v250);
                                    if (__x86_cond_be(v253)) {
                                        v250 = v221;
                                    } else {
                                        v222 = v223->field_0;
                                    }
                                    v221 = v250;
                                }
                            }
                        }
                    }
                }
            }
            uint64_t v254 = v1 - 0x5b8;
            *(uint64_t*)v254 = v221;
            uint64_t v255 = v1 - 0x6b4;
            *(uint32_t*)v255 = v222;
            runtime_mapiternext(v215, v224, v223) /* arguments inferred */;
            v220 = (struct s_77a7a0_3 *)*(uint64_t*)v9;
            v221 = (uint128_t)*(uint64_t*)v254;
            v222 = *(uint32_t*)v255;
        }
        uint32_t v256 = v222;
        if (v256 == 0) {
            runtime_printlock(v222) /* arguments inferred */;
            uint64_t v258;
            uint64_t v257 = runtime_printstring(&g_80ee26, 0x1a, &rbx=v258) /* arguments inferred */;
            runtime_printunlock(v257, /*?*/ v258) /* arguments inferred */;
        } else {
            uint64_t v259 = v1 - 0x6b8;
            *(uint32_t*)v259 = v256;
            uint64_t *v260 = *(uint64_t **)runtime_mapaccess1_fast32(&g_7cdc00, *(uint64_t*)(v220->field_0 + 0xe0), v256) /* arguments inferred */;
            uint64_t v261 = v1 - 0x468;
            *(uint64_t*)v261 = (uint64_t)v260;
            struct s_77a7a0_5 *v262 = (struct s_77a7a0_5 *)*(uint64_t*)v9;
            uint64_t v263 = v262->field_0;
            uint64_t v264 = v1 - 0x5e8;
            uint128_t v265 = (uint128_t)v260[2];
            uint128_t v266 = (uint128_t)v260[4];
            *(uint64_t*)v264 = v262->field_38;
            uint64_t v267 = v1 - 0x5c8;
            *(uint64_t*)v267 = v262->field_40;
            uint128_t v268 = __x86_float_bits64_subtract__xmm0(mxcsr=v5, xmm0=v265, src=*(uint64_t*)(v263 + 0xb8));
            uint64_t v269 = v1 - 0x5a8;
            *(uint64_t*)v269 = v268;
            uint128_t v270 = __x86_float_bits64_subtract__xmm1(mxcsr=v5, xmm1=v266, src=*(uint64_t*)(v263 + 0xc8));
            uint64_t v271 = v1 - 0x5b0;
            *(uint64_t*)v271 = v270;
            uint64_t v273;
            uint64_t v272 = strconv_FormatInt(*(uint32_t*)v259, 0xa, &rbx=v273) /* arguments inferred */;
            *(uint64_t*)v216 = v272;
            uint64_t v274 = v1 - 0x5f0;
            *(uint64_t*)v274 = v273;
            uint128_t v275 = __x86_float_bits64_multiply__xmm0(mxcsr=v5, xmm0=(uint128_t)*(uint64_t*)v269, src=(uint64_t)g_aa99e0);
            uint128_t v276 = __x86_float_bits64_integer_bits64_from_signed__xmm2(mxcsr=v5, xmm2=0, src=*(uint64_t*)v264);
            uint128_t v277 = __x86_float_bits64_multiply__xmm2(mxcsr=v5, xmm2=v276, src=(uint64_t)g_aa9648);
            uint128_t v278 = __x86_float_bits64_add__xmm0(mxcsr=v5, xmm0=v275, src=(uint64_t)v277);
            uint64_t v279 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v5, src=(uint64_t)v278);
            uint64_t v280 = v1 - 0x5d0;
            *(uint64_t*)v280 = v279;
            uint64_t v282;
            uint64_t v281 = strconv_FormatInt(v279, 0xa, &rbx=v282) /* arguments inferred */;
            uint64_t v283 = v1 - 0x480;
            *(uint64_t*)v283 = v281;
            uint64_t v284 = v1 - 0x5f8;
            *(uint64_t*)v284 = v282;
            uint128_t v285 = __x86_float_bits64_multiply__xmm0(mxcsr=v5, xmm0=(uint128_t)*(uint64_t*)v271, src=(uint64_t)g_aa99e0);
            uint128_t v286 = __x86_float_bits64_integer_bits64_from_signed__xmm1(mxcsr=v5, xmm1=0, src=*(uint64_t*)v267);
            uint128_t v287 = __x86_float_bits64_multiply__xmm2(mxcsr=v5, xmm2=(uint128_t)g_aa9648, src=(uint64_t)v286);
            uint128_t v288 = __x86_float_bits64_add__xmm2(mxcsr=v5, xmm2=v287, src=(uint64_t)g_aa9c38);
            uint128_t v289 = __x86_float_bits64_add__xmm0(mxcsr=v5, xmm0=v285, src=(uint64_t)v288);
            uint64_t v290 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v5, src=(uint64_t)v289);
            uint64_t v291 = v1 - 0x5d8;
            *(uint64_t*)v291 = v290;
            uint64_t v293;
            uint64_t v292 = strconv_FormatInt(v290, 0xa, &rbx=v293) /* arguments inferred */;
            uint64_t v294 = v1 - 0x488;
            *(uint64_t*)v294 = v292;
            uint64_t v295 = v1 - 0x600;
            *(uint64_t*)v295 = v293;
            uint64_t v297;
            uint64_t v296 = strconv_FormatInt(*(uint64_t*)(*(uint64_t*)v261 + 0x30), 0xa, &rbx=v297) /* arguments inferred */;
            uint64_t v298 = v1 - 0x490;
            *(uint64_t*)v298 = v296;
            uint64_t v299 = v1 - 0x608;
            *(uint64_t*)v299 = v297;
            uint64_t v300 = strconv_FormatInt(*(uint64_t*)(*(uint64_t*)v261 + 0x38), 0xa) /* arguments inferred */;
            uint64_t v301 = v1 - 0x378;
            *(uint64_t*)v217 = v219;
            uint64_t v303;
            uint64_t v302 = sub_462ad4(v300, &rbx=v303) /* arguments inferred */;
            *(uint64_t*)v301 = (uint64_t)&g_809062;
            *(uint64_t*)(v1 - 0x370) = 0x15;
            *(uint64_t*)(v1 - 0x368) = *(uint64_t*)v216;
            *(uint64_t*)(v1 - 0x360) = *(uint64_t*)v274;
            *(uint64_t*)(v1 - 0x358) = (uint64_t)&g_7fb73d;
            *(uint64_t*)(v1 - 0x350) = 5;
            *(uint64_t*)(v1 - 0x348) = *(uint64_t*)v283;
            *(uint64_t*)(v1 - 0x340) = *(uint64_t*)v284;
            *(uint64_t*)(v1 - 0x338) = (uint64_t)&g_7fab6d;
            *(uint64_t*)(v1 - 0x330) = 1;
            *(uint64_t*)(v1 - 0x328) = *(uint64_t*)v294;
            *(uint64_t*)(v1 - 0x320) = *(uint64_t*)v295;
            *(uint64_t*)(v1 - 0x318) = (uint64_t)&g_7fb747;
            *(uint64_t*)(v1 - 0x310) = 5;
            *(uint64_t*)(v1 - 0x308) = *(uint64_t*)v298;
            *(uint64_t*)(v1 - 0x300) = *(uint64_t*)v299;
            *(uint64_t*)(v1 - 0x2f8) = (uint64_t)&g_7fab70;
            *(uint64_t*)(v1 - 0x2f0) = 1;
            *(uint64_t*)(v1 - 0x2e8) = v302;
            *(uint64_t*)(v1 - 0x2e0) = v303;
            uint64_t v305;
            uint64_t v304 = runtime_concatstrings(0, v301, 0xa, 0xa, (uint64_t)&g_7fab70, &rbx=v305) /* arguments inferred */;
            uint64_t v306 = v1 - 0x460;
            *(uint64_t*)v306 = v304;
            uint64_t v307 = v1 - 0x5a0;
            *(uint64_t*)v307 = v305;
            runtime_printlock(v304) /* arguments inferred */;
            uint64_t v308 = runtime_printstring(*(uint64_t*)v306, *(uint64_t*)v307) /* arguments inferred */;
            uint64_t v309 = runtime_printnl(v308) /* arguments inferred */;
            runtime_printunlock(v309) /* arguments inferred */;
            struct s_77a7a0_6 *v310 = (struct s_77a7a0_6 *)*(uint64_t*)v9;
            uint64_t v311 = *(uint64_t*)(*(uint64_t*)v261 + 0x30);
            v310->field_204 = *(uint32_t*)v259;
            v310->field_208 = v311;
            main___app__onClick(v310, *(uint64_t*)v280, *(uint64_t*)v291) /* arguments inferred */;
        }
        v214 = *(uint64_t*)v9;
    }
    if (*(uint8_t*)(v214 + 0x1e0) == 0) return;
    struct s_77a7a0_7 *v312 = (struct s_77a7a0_7 *)*(uint64_t*)v214;
    uint64_t v313 = v312->field_a8;
    uint64_t v314 = v312->field_b0;
    *(uint64_t*)(v214 + 0x1e8) = v312->field_a0;
    *(uint64_t*)(v214 + 0x1f0) = v313;
    *(uint64_t*)(v214 + 0x1f8) = v314;
    uint64_t v315 = *(uint64_t*)(v214 + 0x38);
    uint64_t v316 = v315 + v315 * 2;
    uint64_t v317 = (uint64_t)((int64_t)v316 >> 63) >> 0x3e;
    uint64_t v319;
    uint64_t v318 = strconv_FormatInt((uint64_t)((int64_t)(v316 + v317) >> 2), 0xa, v317, &rbx=v319) /* arguments inferred */;
    uint64_t v320 = v1 - 0x498;
    *(uint64_t*)v320 = v318;
    uint64_t v321 = v1 - 0x610;
    *(uint64_t*)v321 = v319;
    uint64_t *v322 = *(uint64_t **)v9;
    uint64_t v323 = v322[8] * 0x3e;
    uint64_t v324 = (uint64_t)(((__int128)(int64_t)0xa3d70a3d70a3d70b * (__int128)(int64_t)(v323)) >> 64);
    uint64_t v325 = (uint64_t)((int64_t)v323 >> 63);
    uint64_t v326 = strconv_FormatInt((uint64_t)((int64_t)(v324 + v323) >> 6) - v325, 0xa, v322, v325) /* arguments inferred */;
    *(uint64_t*)v7 = (uint64_t)&g_7fab6b;
    *(uint64_t*)(v1 - 0x708) = 1;
    uint64_t v328;
    uint64_t v327 = runtime_concatstring5(v1 - 0x558, &g_803ddf, 0x11, *(uint64_t*)v320, *(uint64_t*)v321, &g_7fab6d, 1, v326, &rbx=v328) /* arguments inferred */;
    uint64_t v329 = v1 - 0x460;
    *(uint64_t*)v329 = v327;
    uint64_t v330 = v1 - 0x5a0;
    *(uint64_t*)v330 = v328;
    runtime_printlock(v327) /* arguments inferred */;
    uint64_t v331 = runtime_printstring(*(uint64_t*)v329, *(uint64_t*)v330) /* arguments inferred */;
    uint64_t v332 = runtime_printnl(v331) /* arguments inferred */;
    runtime_printunlock(v332) /* arguments inferred */;
    struct s_77a7a0_8 *v333 = (struct s_77a7a0_8 *)*(uint64_t*)v9;
    uint64_t v334 = v333->field_38 + v333->field_38 * 2;
    uint64_t v335 = v333->field_40 * 0x3e;
    uint64_t v336 = (uint64_t)(((__int128)(int64_t)0xa3d70a3d70a3d70b * (__int128)(int64_t)(v335)) >> 64);
    main___app__onClick(v333, (uint64_t)((int64_t)(v334 + ((uint64_t)((int64_t)v334 >> 63) >> 0x3e)) >> 2), (uint64_t)((int64_t)(v336 + v335) >> 6) - (uint64_t)((int64_t)v335 >> 63)) /* arguments inferred */;
}
