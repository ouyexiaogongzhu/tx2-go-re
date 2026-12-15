struct s_a09860_1 {
    uint8_t pad_0[0x40];
    uint64_t field_40;
    uint64_t field_48;
};
struct s_a09860_2 {
    uint8_t pad_0[0x38];
    uint64_t field_38;
    uint8_t pad_40[0x30];
    uint8_t field_70;
    uint8_t pad_71[7];
    uint64_t field_78;
    uint64_t field_80;
};
struct s_a09860_3 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint8_t pad_28[0x48];
    uint8_t field_70;
    uint8_t pad_71[7];
    uint64_t field_78;
    uint64_t field_80;
};
struct s_a09860_4 {
    uint8_t pad_0[0x48];
    uint64_t field_48;
    uint64_t field_50;
};
struct s_a09860_5 {
    uint8_t pad_0[0x58];
    uint8_t field_58;
    uint8_t pad_59[7];
    uint64_t field_60;
};
struct s_a09860_6 {
    uint32_t field_0;
    uint8_t pad_4[0x24];
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint8_t field_58;
    uint8_t pad_59[7];
    uint64_t field_60;
    uint8_t pad_68[8];
    uint8_t field_70;
    uint8_t pad_71[7];
    uint64_t field_78;
    uint64_t field_80;
};
// assumes: go_internal_amd64 at 66 calls with inferred arguments
uint64_t tx2_internal_server___Server__gmMux_func23(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint32_t g_19d7cc0;
    extern uint64_t g_100f128, g_100f220, g_100eea8, g_1015e00, g_1015d98;
    uint32_t v222;
    uint64_t v69, v70, v71, v72, v134, v135, v136, v137, v175, v184, v186, v218, v219;
    uint128_t v142, v147, v150, v153, v159, v164, v171;
    int64_t v155;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    uint64_t v6 = rdx;
    uint64_t v7 = rcx;
    uint64_t v8 = mxcsr;
    uint128_t v9 = xmm15;
    while (v1 - 0x458 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v7;
        runtime_morestack(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_a0aa8f + 8);
        v5 = *(uint64_t*)(unknown_rsp_a0aa8f + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_a0aa8f + 0x18);
        v1 = unknown_rsp_a0aa8f;
        v2 = unknown_r14_a0aa8f;
        v3 = unknown_rbp_a0aa8f;
        v6 = unknown_rdx_a0aa8f;
        v8 = unknown_mxcsr_a0aa8f;
        v9 = unknown_xmm15_a0aa8f;
    }
    uint64_t v10 = v1 - 0x4d8;
    uint64_t v11 = v1 - 8;
    *(uint64_t*)v11 = v3;
    *(uint64_t*)(v1 + 8) = v4;
    uint64_t v12 = v1 + 0x10;
    *(uint64_t*)v12 = v5;
    uint64_t v13 = v1 - 0x300;
    *(uint64_t*)v13 = v4;
    uint64_t v14 = *(uint64_t*)(v6 + 0x10);
    uint64_t v15 = v1 - 0x350;
    *(uint64_t*)v15 = *(uint64_t*)(v6 + 8);
    uint32_t *v16 = *(uint32_t **)v7;
    if (*(uint64_t*)(v7 + 8) != 4 || *v16 != 0x54534f50) {
        *(uint128_t*)(v1 - 0x120) = v9;
        *(uint64_t*)(v1 - 0x4e8) = v11;
        sub_46562b(v4, v5, v7, v1 - 0x138, v14, v16) /* arguments inferred */;
        *(uint64_t*)(v1 - 0x118) = 0xcdc200;
        *(uint64_t*)(v1 - 0x110) = 0xe;
        uint64_t v17 = runtime_convT(0xcac620, v1 - 0x120, 0xcdc200) /* arguments inferred */;
        uint64_t v18 = *(uint64_t*)(*(uint64_t*)v15);
        return ((uint64_t (*)())v18)(*(uint64_t*)v13, *(uint64_t*)v12, 0x195, 0xcac620, v17, v18) /* arguments inferred */;
    }
    uint64_t v19 = v1 + 0x18;
    *(uint64_t*)v19 = v7;
    uint64_t v20 = v1 - 0x348;
    *(uint64_t*)v20 = v14;
    uint64_t v21 = runtime_newobject(&g_cb9740, v5, v7) /* arguments inferred */;
    uint64_t v22 = v1 - 0x2f0;
    *(uint64_t*)v22 = v21;
    struct s_a09860_1 *v23 = (struct s_a09860_1 *)*(uint64_t*)v19;
    uint64_t v24 = v1 - 0x340;
    *(uint64_t*)v24 = v23->field_48;
    uint64_t v25 = v1 - 0x3f0;
    *(uint64_t*)v25 = v23->field_40;
    uint64_t *v26 = (uint64_t *)runtime_newobject(&g_c970e0) /* arguments inferred */;
    *v26 = *(uint64_t*)v13;
    if (g_19d7cc0 != 0) {
        v26 = (uint64_t *)runtime_gcWriteBarrierDX(v26) /* arguments inferred */;
    } else {
        v26[1] = *(uint64_t*)v12;
    }
    v26[2] = *(uint64_t*)v25;
    if (g_19d7cc0 != 0) {
        v26 = (uint64_t *)runtime_gcWriteBarrierSI(v26) /* arguments inferred */;
    } else {
        v26[3] = *(uint64_t*)v24;
    }
    uint64_t v27 = v1 - 0x308;
    *(uint64_t*)v27 = (uint64_t)v26;
    v26[4] = 0x10000;
    uint64_t v29;
    uint64_t v28 = runtime_convI2I(&g_c65060, &g_1013338, &rbx=v29) /* arguments inferred */;
    uint64_t v30 = v1 - 0x310;
    *(uint64_t*)v30 = v28;
    uint64_t v31 = runtime_newobject(&g_caeaa0, /*?*/ v29) /* arguments inferred */;
    *(uint64_t*)v31 = *(uint64_t*)v30;
    if (g_19d7cc0 != 0) {
        v31 = runtime_gcWriteBarrierDX(v31) /* arguments inferred */;
    } else {
        *(uint64_t*)(v31 + 8) = *(uint64_t*)v27;
    }
    uint64_t v32 = encoding_json___Decoder__Decode(v31, &g_c36840, *(uint64_t*)v22) /* arguments inferred */;
    if (v32 != 0) {
        uint64_t v33 = g_1015d98;
        uint64_t v34 = v1 - 0x120;
        *(uint64_t*)v34 = v33;
        *(uint64_t*)(v1 - 0x4e8) = v11;
        sub_46598c(v32) /* arguments inferred */;
        uint64_t v35 = runtime_convT(0xcac620, v34, v33) /* arguments inferred */;
        uint64_t v36 = *(uint64_t*)(*(uint64_t*)v15);
        return ((uint64_t (*)())v36)(*(uint64_t*)v13, *(uint64_t*)v12, 0x190, 0xcac620, v35, v36) /* arguments inferred */;
    }
    struct s_a09860_2 *v37 = (struct s_a09860_2 *)*(uint64_t*)v22;
    if (v37->field_38 - 1 > 0xc7) {
        uint64_t v38 = v1 - 0x2d0;
        *(uint128_t*)v38 = unknown_xmm15_a09aa0;
        uint64_t v39 = v1 - 0x2c0;
        *(uint128_t*)v39 = unknown_xmm15_a09aa0;
        *(uint64_t*)v38 = 0xc42360;
        *(uint64_t*)(v1 - 0x2c8) = 0x100ffb8;
        uint64_t v40 = runtime_convT64(v37->field_38, 0x100ffb8, 0xc42360) /* arguments inferred */;
        *(uint64_t*)v39 = 0xc42360;
        *(uint64_t*)(v1 - 0x2b8) = v40;
        uint64_t v41 = fmt_Sprintf(0xd04f76, 0x27, v38, 2, 2) /* arguments inferred */;
        uint64_t v42 = v1 - 0x120;
        *(uint128_t*)v42 = unknown_xmm15_a0a108;
        *(uint64_t*)(v1 - 0x4e8) = v11;
        uint64_t v44;
        uint64_t v43 = sub_46562b(v41, &rbx=v44) /* arguments inferred */;
        *(uint64_t*)(v1 - 0x118) = v43;
        *(uint64_t*)(v1 - 0x110) = v44;
        uint64_t v45 = runtime_convT(0xcac620, v42) /* arguments inferred */;
        uint64_t v46 = *(uint64_t*)(*(uint64_t*)v15);
        return ((uint64_t (*)())v46)(*(uint64_t*)v13, *(uint64_t*)v12, 0x190, 0xcac620, v45, v46) /* arguments inferred */;
    }
    uint64_t v48;
    uint64_t v47 = tx2_internal_server_restWindowCheck(v37->field_70, v37->field_78, v37->field_80, &rcx=v48) /* arguments inferred */;
    if (v48 != 0) {
        uint64_t v49 = ((uint64_t (*)())*(uint64_t*)(v48 + 0x18))(/* unknown arguments */);
        uint64_t v50 = v1 - 0x120;
        *(uint128_t*)v50 = unknown_xmm15_a0a00e;
        *(uint64_t*)(v1 - 0x4e8) = v11;
        uint64_t v52;
        uint64_t v51 = sub_46562b(v49, &rbx=v52) /* arguments inferred */;
        *(uint64_t*)(v1 - 0x118) = v51;
        *(uint64_t*)(v1 - 0x110) = v52;
        uint64_t v53 = runtime_convT(0xcac620, v50) /* arguments inferred */;
        uint64_t v54 = *(uint64_t*)(*(uint64_t*)v15);
        return ((uint64_t (*)())v54)(*(uint64_t*)v13, *(uint64_t*)v12, 0x190, 0xcac620, v53, v54) /* arguments inferred */;
    }
    struct s_a09860_3 *v55 = (struct s_a09860_3 *)*(uint64_t*)v22;
    uint128_t v56 = (uint128_t)v55->field_8;
    uint128_t v57 = (uint128_t)v55->field_18;
    flags_t v58 = __x86_float_bits64_compare_unordered__flags(mxcsr=v8, xmm0=v56, src=(uint64_t)v57);
    if (!__x86_cond_a(v58)) {
        uint128_t v59 = v57;
        uint128_t v60 = v56;
        v56 = v59;
        v57 = v60;
    }
    uint128_t v61 = (uint128_t)v55->field_10;
    uint128_t v62 = (uint128_t)v55->field_20;
    flags_t v63 = __x86_float_bits64_compare_unordered__flags(mxcsr=v8, xmm2=v61, src=(uint64_t)v62);
    if (!__x86_cond_a(v63)) {
        uint128_t v64 = v62;
        uint128_t v65 = v61;
        v61 = v64;
        v62 = v65;
    }
    uint128_t v66 = __x86_float_bits64_subtract__xmm0(mxcsr=v8, xmm0=v56, src=(uint64_t)v57);
    uint128_t v67 = (uint128_t)g_100f128;
    flags_t v68 = __x86_float_bits64_compare_unordered__flags(mxcsr=v8, xmm5=v67, src=(uint64_t)v66);
    if (__x86_cond_a(v68)) {
        v69 = g_1015e00;
        v70 = v1 - 0x120;
        *(uint64_t*)v70 = v69;
        *(uint64_t*)(v1 - 0x4e8) = v11;
        sub_46598c(v47) /* arguments inferred */;
        v71 = runtime_convT(0xcac620, v70, v69) /* arguments inferred */;
        v72 = *(uint64_t*)(*(uint64_t*)v15);
        return ((uint64_t (*)())v72)(*(uint64_t*)v13, *(uint64_t*)v12, 0x190, 0xcac620, v71, v72) /* arguments inferred */;
    }
    uint128_t v73 = __x86_float_bits64_subtract__xmm2(mxcsr=v8, xmm2=v61, src=(uint64_t)v62);
    flags_t v74 = __x86_float_bits64_compare_unordered__flags(mxcsr=v8, xmm5=v67, src=(uint64_t)v73);
    if (__x86_cond_a(v74)) {
        v69 = g_1015e00;
        v70 = v1 - 0x120;
        *(uint64_t*)v70 = v69;
        *(uint64_t*)(v1 - 0x4e8) = v11;
        sub_46598c(v47) /* arguments inferred */;
        v71 = runtime_convT(0xcac620, v70, v69) /* arguments inferred */;
        v72 = *(uint64_t*)(*(uint64_t*)v15);
        return ((uint64_t (*)())v72)(*(uint64_t*)v13, *(uint64_t*)v12, 0x190, 0xcac620, v71, v72) /* arguments inferred */;
    }
    uint64_t v75 = v1 - 0x358;
    *(uint64_t*)v75 = v66;
    uint64_t v76 = v1 - 0x360;
    *(uint64_t*)v76 = v73;
    uint64_t v77 = v1 - 0x368;
    *(uint64_t*)v77 = v61;
    uint64_t v78 = v1 - 0x408;
    *(uint64_t*)v78 = v62;
    uint64_t v79 = v1 - 0x400;
    *(uint64_t*)v79 = v57;
    uint64_t v80 = v1 - 0x370;
    *(uint64_t*)v80 = v56;
    uint64_t v82;
    uint64_t v81 = tx2_internal_server_restWindowDesc(v55->field_70, v55->field_78, v55->field_80, &rbx=v82) /* arguments inferred */;
    uint64_t v83 = v1 - 0x318;
    *(uint64_t*)v83 = v81;
    uint64_t v84 = v1 - 0x378;
    *(uint64_t*)v84 = v82;
    uint64_t v85 = v1 - 0xb8;
    uint64_t v86 = v1 - 0x4e8;
    *(uint64_t*)v86 = v11;
    sub_46560f(v81) /* arguments inferred */;
    uint64_t v87 = *(uint64_t*)v86;
    uint64_t v88 = runtime_convT32(*(uint32_t*)(*(uint64_t*)v22)) /* arguments inferred */;
    *(uint64_t*)v85 = (uint64_t)&g_c42e20;
    *(uint64_t*)(v1 - 0xb0) = v88;
    uint64_t v89 = runtime_convT64(*(uint64_t*)v79) /* arguments inferred */;
    *(uint64_t*)(v1 - 0xa8) = (uint64_t)&g_c415a0;
    *(uint64_t*)(v1 - 0xa0) = v89;
    uint64_t v90 = runtime_convT64(*(uint64_t*)v78) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x98) = (uint64_t)&g_c415a0;
    *(uint64_t*)(v1 - 0x90) = v90;
    uint64_t v91 = runtime_convT64(*(uint64_t*)v80) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x88) = (uint64_t)&g_c415a0;
    *(uint64_t*)(v1 - 0x80) = v91;
    uint64_t v92 = runtime_convT64(*(uint64_t*)v77) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x78) = (uint64_t)&g_c415a0;
    *(uint64_t*)(v1 - 0x70) = v92;
    uint64_t v93 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v22 + 0x38)) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x68) = (uint64_t)&g_c42360;
    *(uint64_t*)(v1 - 0x60) = v93;
    uint64_t v94 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v22 + 0x40)) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x58) = (uint64_t)&g_c42360;
    *(uint64_t*)(v1 - 0x50) = v94;
    struct s_a09860_4 *v95 = (struct s_a09860_4 *)*(uint64_t*)v22;
    uint64_t v96 = runtime_convTstring(v95->field_48, v95->field_50) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x48) = (uint64_t)&g_c42c20;
    *(uint64_t*)(v1 - 0x40) = v96;
    struct s_a09860_5 *v97 = (struct s_a09860_5 *)*(uint64_t*)v22;
    uint64_t v98 = v97->field_58;
    *(uint64_t*)(v1 - 0x38) = (uint64_t)&g_c40d60;
    *(uint64_t*)(v1 - 0x30) = v98 * 8 + 0x1401900;
    uint64_t v99 = runtime_convT64(v97->field_60) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x28) = (uint64_t)&g_c415a0;
    *(uint64_t*)(v1 - 0x20) = v99;
    uint64_t v100 = runtime_convTstring(*(uint64_t*)v83, *(uint64_t*)v84) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x18) = (uint64_t)&g_c42c20;
    *(uint64_t*)(v1 - 0x10) = v100;
    uint64_t v101 = fmt_Sprintf(&g_d47a10, 0x7a, v85, 0xb, 0xb) /* arguments inferred */;
    uint64_t v103;
    uint64_t v102 = tx2_internal_server___Server__gmNoteWrite(*(uint64_t*)v20, v101, &rbx=v103) /* arguments inferred */;
    uint128_t v104 = (uint128_t)*(uint64_t*)(*(uint64_t*)v22 + 0x68);
    flags_t v105 = __x86_float_bits64_compare_unordered__flags(mxcsr=v8, xmm1=0, src=(uint64_t)v104);
    if (!__x86_cond_b(v105)) v104 = (uint128_t)g_100f220;
    uint64_t v106 = v1 - 0x3c8;
    *(uint64_t*)v106 = v104;
    uint64_t v108;
    uint64_t v109;
    uint64_t v107 = time_Now(v102, /*?*/ v103, &rbx=v108, &rcx=v109) /* arguments inferred */;
    uint64_t v110 = v1 - 0x2e8;
    *(uint64_t*)v110 = v107;
    *(uint64_t*)(v1 - 0x2e0) = v108;
    *(uint64_t*)(v1 - 0x2d8) = v109;
    uint64_t v111 = v1 - 0x380;
    *(uint64_t*)v111 = *(uint64_t*)v110;
    if (!!((*(uint64_t*)v110 >> 63) & 1)) v108 = ((*(uint64_t*)v110 << 1) >> 0x1f) + 0xdd7b17f80;
    uint64_t v112 = v1 - 0x410;
    *(uint64_t*)v112 = v108;
    uint64_t v113 = runtime_newobject(&g_c810e0) /* arguments inferred */;
    uint64_t v114 = v1 - 0x2f8;
    *(uint64_t*)v114 = v113;
    uint64_t v115 = *(uint64_t*)v112 * 0x3b9aca00 + (uint64_t)(int32_t)((uint32_t)*(uint64_t*)v111 & 0x3fffffff);
    math_rand___rngSource__Seed(v113, v115 - 0x5e4dfc14c2e60000, v115) /* arguments inferred */;
    uint64_t v117;
    uint64_t v116 = runtime_assertI2I2(&g_c6b6c0, &g_1012ed8, *(uint64_t*)v114, &rbx=v117) /* arguments inferred */;
    uint64_t v118 = v1 - 0x2b0;
    *(uint128_t*)v118 = unknown_xmm15_a09eb1;
    uint64_t v119 = v1 - 0x2a0;
    *(uint128_t*)v119 = unknown_xmm15_a09eb1;
    *(uint128_t*)(v1 - 0x290) = unknown_xmm15_a09eb1;
    *(uint64_t*)v118 = (uint64_t)&g_1012ed8;
    uint64_t v120 = v1 - 0x2a8;
    *(uint64_t*)v120 = *(uint64_t*)v114;
    *(uint64_t*)v119 = v116;
    *(uint64_t*)(v1 - 0x298) = v117;
    uint64_t v121 = runtime_makeslice(&g_c415a0, 0, *(uint64_t*)(*(uint64_t*)v22 + 0x38)) /* arguments inferred */;
    uint64_t v122 = v1 - 0x320;
    *(uint64_t*)v122 = v121;
    uint64_t v123 = *(uint64_t*)(*(uint64_t*)v22 + 0x38);
    uint64_t v124 = v1 - 0x3d0;
    *(uint64_t*)v124 = v123;
    uint64_t v125 = runtime_makeslice(&g_c415a0, 0, v123) /* arguments inferred */;
    uint64_t *v126 = *(uint64_t **)v22;
    uint64_t v127 = v126[7];
    uint64_t v128 = *(uint64_t*)v124;
    uint64_t v129 = *(uint64_t*)v122;
    uint64_t v130 = 0;
    uint64_t v131 = 0;
    uint64_t v132 = 0;
    while (true) {
        uint64_t v133 = v1 - 0x338;
        *(uint64_t*)v133 = v125;
        v134 = v1 - 0x330;
        *(uint64_t*)v134 = v129;
        v135 = v1 - 0x3d8;
        *(uint64_t*)v135 = v130;
        v136 = v1 - 0x3e8;
        *(uint64_t*)v136 = v132;
        v137 = v126[7];
        if ((int64_t)v131 >= (int64_t)v137) break;
        *(uint64_t*)v124 = v128;
        uint64_t v138 = v1 - 0x3b8;
        *(uint64_t*)v138 = v131;
        uint64_t v139 = v1 - 0x3e0;
        *(uint64_t*)v139 = v127;
        while (true) {
            uint64_t v140 = ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v118 + 0x18))(*(uint64_t*)v120) /* arguments inferred */;
            uint128_t v141 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v8, xmm0=0, src=v140);
            v142 = __x86_float_bits64_multiply__xmm0(mxcsr=v8, xmm0=v141, src=(uint64_t)g_100eea8);
            flags_t v143 = __x86_float_bits64_compare_unordered__flags(mxcsr=v8, xmm0=v142, src=(uint64_t)g_100f128);
            if (__x86_cond_ne(v143) || !__x86_cond_np(v143)) break;
        }
        uint64_t v144 = v1 - 0x3a8;
        *(uint64_t*)v144 = v142;
        while (true) {
            uint64_t v145 = ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v118 + 0x18))(*(uint64_t*)v120) /* arguments inferred */;
            uint128_t v146 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v8, xmm0=0, src=v145);
            v147 = __x86_float_bits64_multiply__xmm0(mxcsr=v8, xmm0=v146, src=(uint64_t)g_100eea8);
            flags_t v148 = __x86_float_bits64_compare_unordered__flags(mxcsr=v8, xmm0=v147, src=(uint64_t)g_100f128);
            if (__x86_cond_ne(v148) || !__x86_cond_np(v148)) break;
        }
        uint128_t v149 = __x86_float_bits64_multiply__xmm3(mxcsr=v8, xmm3=(uint128_t)*(uint64_t*)v144, src=(uint64_t)*(uint64_t*)v75);
        v150 = __x86_float_bits64_add__xmm3(mxcsr=v8, xmm3=v149, src=(uint64_t)*(uint64_t*)v79);
        uint64_t v151 = v1 - 0x398;
        *(uint64_t*)v151 = v150;
        uint128_t v152 = __x86_float_bits64_multiply__xmm0(mxcsr=v8, xmm0=v147, src=(uint64_t)*(uint64_t*)v76);
        v153 = __x86_float_bits64_add__xmm0(mxcsr=v8, xmm0=v152, src=(uint64_t)*(uint64_t*)v78);
        uint64_t v154 = v1 - 0x3a0;
        *(uint64_t*)v154 = v153;
        v155 = 0;
    L_a0a900:
        while (v155 < 0x18) {
            uint64_t v156 = v1 - 0x3f8;
            *(uint64_t*)v156 = v155;
            while (true) {
                uint64_t v157 = ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v118 + 0x18))(*(uint64_t*)v120) /* arguments inferred */;
                uint128_t v158 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v8, xmm0=0, src=v157);
                v159 = __x86_float_bits64_multiply__xmm0(mxcsr=v8, xmm0=v158, src=(uint64_t)g_100eea8);
                flags_t v160 = __x86_float_bits64_compare_unordered__flags(mxcsr=v8, xmm0=v159, src=(uint64_t)g_100f128);
                if (__x86_cond_ne(v160) || !__x86_cond_np(v160)) break;
            }
            uint64_t v161 = v1 - 0x3b0;
            *(uint64_t*)v161 = v159;
            while (true) {
                uint64_t v162 = ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v118 + 0x18))(*(uint64_t*)v120) /* arguments inferred */;
                uint128_t v163 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v8, xmm0=0, src=v162);
                v164 = __x86_float_bits64_multiply__xmm0(mxcsr=v8, xmm0=v163, src=(uint64_t)g_100eea8);
                flags_t v165 = __x86_float_bits64_compare_unordered__flags(mxcsr=v8, xmm0=v164, src=(uint64_t)g_100f128);
                if (__x86_cond_ne(v165) || !__x86_cond_np(v165)) break;
            }
            uint128_t v166 = __x86_float_bits64_multiply__xmm3(mxcsr=v8, xmm3=(uint128_t)*(uint64_t*)v161, src=(uint64_t)*(uint64_t*)v75);
            uint128_t v167 = __x86_float_bits64_add__xmm3(mxcsr=v8, xmm3=v166, src=(uint64_t)*(uint64_t*)v79);
            uint128_t v168 = __x86_float_bits64_multiply__xmm0(mxcsr=v8, xmm0=v164, src=(uint64_t)*(uint64_t*)v76);
            uint128_t v169 = __x86_float_bits64_add__xmm0(mxcsr=v8, xmm0=v168, src=(uint64_t)*(uint64_t*)v78);
            int64_t v170 = *(uint64_t*)v135;
            v171 = (uint128_t)*(uint64_t*)v106;
            uint64_t v172 = *(uint64_t*)v136;
            uint64_t v173 = *(uint64_t*)v133;
            uint64_t v174 = *(uint64_t*)v134;
            v175 = 0;
            while (true) {
                if (v170 <= (int64_t)v175) {
                    v153 = v169;
                    v150 = v167;
                    break;
                }
                uint64_t v176 = v175 * 8;
                uint128_t v177 = __x86_float_bits64_subtract__xmm3(mxcsr=v8, xmm3=v167, src=(uint64_t)*(uint64_t*)(v174 + v176));
                if (v172 <= v175) {
                    runtime_panicIndex(v175, v173, v172) /* arguments inferred */;
                    __no_fallthrough(); /* inferred after call */
                }
                uint128_t v178 = __x86_float_bits64_subtract__xmm0(mxcsr=v8, xmm0=v169, src=(uint64_t)*(uint64_t*)(v173 + v176));
                uint128_t v179 = __x86_float_bits64_multiply__xmm3(mxcsr=v8, xmm3=v177, src=(uint64_t)v177);
                uint128_t v180 = __x86_float_bits64_multiply__xmm0(mxcsr=v8, xmm0=v178, src=(uint64_t)v178);
                uint128_t v181 = __x86_float_bits64_add__xmm3(mxcsr=v8, xmm3=v179, src=(uint64_t)v180);
                uint128_t v182 = __x86_float_bits64_multiply__xmm8(mxcsr=v8, xmm8=v171, src=(uint64_t)v171);
                flags_t v183 = __x86_float_bits64_compare_unordered__flags(mxcsr=v8, xmm8=v182, src=(uint64_t)v181);
                if (!__x86_cond_be(v183)) {
                    v155 = *(uint64_t*)v156 + 1;
                    v153 = (uint128_t)*(uint64_t*)v154;
                    v150 = (uint128_t)*(uint64_t*)v151;
                    goto L_a0a900;
                }
                v175 = v175 + 1;
                v171 = (uint128_t)*(uint64_t*)v106;
            }
            break;
        }
        *(uint64_t*)v154 = v153;
        v184 = *(uint64_t*)v135;
        v130 = v184 + 1;
        v128 = *(uint64_t*)v124;
        if (v128 < v130) {
            *(uint64_t*)v151 = v150;
            uint64_t v185;
            v129 = runtime_growslice(&g_c415a0, *(uint64_t*)v134, v184, v128, v130, &rbx=v185, &rcx=v128) /* arguments inferred */;
            v130 = v185 + 1;
            v153 = (uint128_t)*(uint64_t*)v154;
            v150 = (uint128_t)*(uint64_t*)v151;
            v184 = *(uint64_t*)v135;
        } else {
            v129 = *(uint64_t*)v134;
        }
        *(uint64_t*)(v129 + v184 * 8) = v150;
        v186 = *(uint64_t*)v136;
        v132 = v186 + 1;
        v127 = *(uint64_t*)v139;
        if (v127 < v132) {
            uint64_t v187 = v1 - 0x328;
            *(uint64_t*)v187 = v129;
            uint64_t v188 = v1 - 0x388;
            *(uint64_t*)v188 = v130;
            uint64_t v189 = v1 - 0x390;
            *(uint64_t*)v189 = v128;
            uint64_t v190;
            v125 = runtime_growslice(&g_c415a0, *(uint64_t*)v133, v186, v127, v132, v127, &rbx=v190, &rcx=v127) /* arguments inferred */;
            v132 = v190 + 1;
            v130 = *(uint64_t*)v188;
            v128 = *(uint64_t*)v189;
            v153 = (uint128_t)*(uint64_t*)v154;
            v129 = *(uint64_t*)v187;
            v186 = *(uint64_t*)v136;
        } else {
            v125 = *(uint64_t*)v133;
        }
        *(uint64_t*)(v125 + v186 * 8) = v153;
        v131 = *(uint64_t*)v138 + 1;
        v126 = *(uint64_t **)v22;
    }
    uint64_t v191 = runtime_makeslice(&g_c423e0, 0, v137, v131, v129, v130, v132, v137) /* arguments inferred */;
    struct s_a09860_6 *v192 = (struct s_a09860_6 *)*(uint64_t*)v22;
    uint64_t v193 = v1 - 0x280;
    uint64_t v194 = v192->field_38;
    *(uint128_t*)v193 = unknown_xmm15_a0a480;
    uint64_t v195 = v1 - 0x278;
    *(uint128_t*)v195 = unknown_xmm15_a0a480;
    uint64_t v196 = v1 - 0x268;
    *(uint128_t*)v196 = unknown_xmm15_a0a480;
    uint64_t v197 = v1 - 0x258;
    *(uint128_t*)v197 = unknown_xmm15_a0a480;
    uint64_t v198 = v1 - 0x248;
    *(uint128_t*)v198 = unknown_xmm15_a0a480;
    *(uint8_t*)v193 = 1;
    uint64_t v199 = v1 - 0x250;
    *(uint64_t*)v199 = v191;
    uint64_t v200 = v1 - 0x240;
    *(uint64_t*)v200 = v194;
    uint64_t v201 = *(uint64_t*)v20;
    uint64_t v202 = *(uint64_t*)v136;
    uint64_t v203 = *(uint64_t*)v134;
    uint64_t v204 = *(uint64_t*)v135;
    uint64_t v205 = 0;
    while ((int64_t)v192->field_38 > (int64_t)v205) {
        if (v204 <= v205) {
            runtime_panicIndex(v205) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        if (v202 <= v205) {
            runtime_panicIndex(v205) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v206 = v1 - 0x3c0;
        *(uint64_t*)v206 = v205;
        uint64_t v207 = v192->field_40;
        uint64_t v208 = v192->field_30;
        uint64_t v210;
        uint64_t v211;
        uint64_t v212;
        uint64_t v209 = tx2_internal_server___Server__gmSpawnMonsterAtYaw(v201, v192->field_0, v192->field_28, v207, v192->field_48, v192->field_50, v192->field_58, v208, v207, &r8=v210, &r9=v211, &r10=v212) /* arguments inferred */;
        uint64_t v213 = v1 - 0x188;
        *(uint64_t*)v213 = *(uint64_t*)v10;
        uint64_t v214 = v1 - 0x180;
        *(uint64_t*)v86 = v87;
        sub_46598c(v209) /* arguments inferred */;
        v87 = *(uint64_t*)v86;
        if (*(uint8_t*)v213 == 0) {
            uint64_t v215 = v1 - 0x260;
            *(uint64_t*)v215 = *(uint64_t*)v215 + 1;
            uint64_t v216 = v1 - 0x270;
            if (*(uint64_t*)v216 == 0) {
                uint64_t v217 = *(uint64_t*)(v1 - 0x178);
                if (v217 != 0) {
                    *(uint64_t*)v195 = *(uint64_t*)v214;
                    *(uint64_t*)v216 = v217;
                }
            }
            v192 = (struct s_a09860_6 *)*(uint64_t*)v22;
        } else {
            *(uint64_t*)v196 = *(uint64_t*)v196 + 1;
            v218 = *(uint64_t*)v198;
            v219 = *(uint64_t*)v199;
            uint64_t v220 = v218 + 1;
            uint64_t v221 = v1 - 0x170;
            v222 = *(uint32_t*)v221;
            if (*(uint64_t*)v200 < v220) {
                uint64_t v223 = v1 - 0x414;
                *(uint32_t*)v223 = *(uint32_t*)v221;
                uint64_t v224;
                v219 = runtime_growslice(0xc423e0, v219, v218, *(uint64_t*)v200, v220, /*?*/ v210, /*?*/ v211, /*?*/ v212, &rbx=v218, &rcx=v224) /* arguments inferred */;
                *(uint64_t*)v200 = v224;
                *(uint64_t*)v199 = v219;
                v222 = *(uint32_t*)v223;
            }
            *(uint64_t*)v198 = v218 + 1;
            *(uint32_t*)(v219 + v218 * 4) = v222;
            v192 = (struct s_a09860_6 *)*(uint64_t*)v22;
            if (v192->field_70 != 0) {
                uint64_t v225 = tx2_internal_server___Server__gmSetSpawnedRest(*(uint64_t*)v20, *(uint32_t*)v221, 1, v192->field_78, v192->field_80) /* arguments inferred */;
                uint64_t v226 = v1 - 0x1f0;
                *(uint64_t*)v226 = *(uint64_t*)v10;
                *(uint64_t*)v86 = v87;
                sub_46598c(v225) /* arguments inferred */;
                v87 = *(uint64_t*)v86;
                if (*(uint8_t*)v226 == 0) *(uint64_t*)v197 = *(uint64_t*)v197 + 1;
                v192 = (struct s_a09860_6 *)*(uint64_t*)v22;
            }
        }
        v205 = *(uint64_t*)v206 + 1;
        v201 = *(uint64_t*)v20;
        v202 = *(uint64_t*)v136;
        v203 = *(uint64_t*)v134;
        v204 = *(uint64_t*)v135;
    }
    uint64_t v227 = v1 - 0x270;
    uint64_t v229;
    uint64_t v228 = tx2_internal_server_areaSpawnMsg(*(uint64_t*)v196, *(uint64_t*)(v1 - 0x260), *(uint64_t*)v197, *(uint64_t*)v195, *(uint64_t*)v227, v202, v203, v204, &rbx=v229) /* arguments inferred */;
    *(uint64_t*)v195 = v228;
    *(uint64_t*)v227 = v229;
    *(uint64_t*)v111 = *(uint64_t*)v196;
    uint64_t v230 = v1 - 0x238;
    *(uint64_t*)v230 = *(uint64_t*)v193;
    *(uint128_t*)(v1 - 0x230) = *(uint128_t*)v195;
    *(uint128_t*)(v1 - 0x220) = *(uint128_t*)v196;
    *(uint128_t*)(v1 - 0x210) = *(uint128_t*)v197;
    *(uint128_t*)(v1 - 0x200) = *(uint128_t*)v198;
    uint64_t v231 = runtime_convT(0xca5d60, v230) /* arguments inferred */;
    uint64_t v232 = *(uint64_t*)(*(uint64_t*)v15);
    return ((uint64_t (*)())v232)(*(uint64_t*)v13, *(uint64_t*)v12, (uint64_t)(*(uint64_t*)v111 == 0 ? 0x190 : 0xc8), 0xca5d60, v231, v232) /* arguments inferred */;
}
