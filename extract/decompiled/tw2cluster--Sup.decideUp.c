struct s_5208a0_1 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
};
struct s_5208a0_2 {
    uint8_t pad_0[0x90];
    uint64_t field_90;
    uint64_t field_98;
};
struct s_5208a0_3 {
    uint64_t field_0;
    uint8_t pad_8[0x128];
    uint64_t field_130;
};
// assumes: go_internal_amd64 at 70 calls with inferred arguments
uint64_t main___Sup__decideUp(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8, uint64_t r9, uint64_t r10, uint64_t r11) {
    extern uint32_t g_6c06f0;
    extern uint64_t g_59c758, g_59c778;
    uint8_t v69, v99;
    uint64_t v35, v36, v96, v97, v98, v102, v117, v118, v119, v125, v126;
    int64_t v104;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = r8;
    uint64_t v5 = r9;
    uint64_t v6 = r10;
    uint64_t v7 = rcx;
    uint64_t v8 = rbx;
    uint64_t v9 = rdi;
    uint64_t v10 = rsi;
    uint64_t v11 = rax;
    uint64_t v12 = r11;
    uint64_t v13 = mxcsr;
    while (v1 - 0x278 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 0x38) = v11;
        *(uint64_t*)(v1 + 0x40) = v8;
        *(uint64_t*)(v1 + 0x48) = v7;
        *(uint64_t*)(v1 + 0x50) = v9;
        *(uint64_t*)(v1 + 0x58) = v10;
        *(uint64_t*)(v1 + 0x60) = v4;
        *(uint64_t*)(v1 + 0x68) = v5;
        *(uint64_t*)(v1 + 0x70) = v6;
        *(uint64_t*)(v1 + 0x78) = v12;
        runtime_morestack_noctxt(/* unknown arguments */);
        v11 = *(uint64_t*)(unknown_rsp_521869 + 0x38);
        v8 = *(uint64_t*)(unknown_rsp_521869 + 0x40);
        v7 = *(uint64_t*)(unknown_rsp_521869 + 0x48);
        v9 = *(uint64_t*)(unknown_rsp_521869 + 0x50);
        v10 = *(uint64_t*)(unknown_rsp_521869 + 0x58);
        v4 = *(uint64_t*)(unknown_rsp_521869 + 0x60);
        v5 = *(uint64_t*)(unknown_rsp_521869 + 0x68);
        v6 = *(uint64_t*)(unknown_rsp_521869 + 0x70);
        v12 = *(uint64_t*)(unknown_rsp_521869 + 0x78);
        v1 = unknown_rsp_521869;
        v2 = unknown_r14_521869;
        v3 = unknown_rbp_521869;
        v13 = unknown_mxcsr_521869;
    }
    uint64_t v14 = v1 - 8;
    *(uint64_t*)v14 = v3;
    *(uint64_t*)(v1 + 0x60) = v4;
    uint64_t v15 = v1 + 0x68;
    *(uint64_t*)v15 = v5;
    if (v6 <= v7) {
        runtime_panicIndex(v7, v8, v6, v9, v10, v4, v5, v6, v12) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v16 = v1 + 0x70;
    *(uint64_t*)v16 = v6;
    uint64_t v17 = v1 + 0x40;
    *(uint64_t*)v17 = v8;
    uint64_t v18 = v1 - 0x1d8;
    *(uint64_t*)v18 = v9;
    uint64_t v19 = v1 - 0x1e0;
    *(uint64_t*)v19 = v10;
    uint64_t v20 = v1 - 0x128;
    *(uint64_t*)v20 = v4;
    uint64_t v21 = v1 + 0x38;
    *(uint64_t*)v21 = v11;
    *(uint64_t*)v15 = v5;
    uint64_t v22 = v5 + (v7 + v7 * 2) * 8;
    uint64_t v23 = *(uint64_t*)v22;
    *(uint64_t*)(v1 - 0x110) = v23;
    uint64_t v24 = v1 - 0x108;
    *(uint128_t*)v24 = *(uint128_t*)(v22 + 8);
    uint64_t v25 = v8 + 0x20;
    if (*(uint64_t*)v25 == 1) {
        if (*(uint8_t*)(v1 - 0x10e) != 0 && *(uint8_t*)(*(uint64_t*)v8 + 0xa8) != 0) *(uint8_t*)(v8 + 0x98) = 1;
        if (*(uint8_t*)(v1 - 0x10c) != 0) {
            *(uint64_t*)v25 = 2;
            *(uint64_t*)(v8 + 0x28) = v9;
            *(uint64_t*)(v8 + 0x30) = v10;
            if (g_6c06f0 != 0) {
                uint64_t v26 = v8 + 0x38;
                v11 = runtime_gcWriteBarrierR8(v11, v8, v26, v26, v10, v4, v5, v6, v23, &rbx=v8, &rsi=v10, &r8=v4) /* arguments inferred */;
                v9 = unknown_rdx_5209a3;
            } else {
                *(uint64_t*)(v8 + 0x38) = v4;
            }
            *(uint64_t*)(v8 + 0x80) = v9;
            *(uint64_t*)(v8 + 0x88) = v10;
            if (g_6c06f0 != 0) {
                runtime_gcWriteBarrierR8(v11, &rbx=v8) /* arguments inferred */;
            } else {
                *(uint64_t*)(v8 + 0x90) = v4;
            }
            *(uint64_t*)(v8 + 0x40) = 0;
            uint64_t v27 = main___Svc__label(*(uint64_t*)v8) /* arguments inferred */;
            uint64_t v28 = v1 - 0x120;
            *(uint128_t*)v28 = unknown_xmm15_5209e2;
            uint64_t v29 = runtime_convTstring(v27) /* arguments inferred */;
            *(uint64_t*)v28 = (uint64_t)&g_53b540;
            *(uint64_t*)(v1 - 0x118) = v29;
            uint64_t v30 = fmt_Sprintf(&g_56dbd9, 0x2b, v28, 1, 1) /* arguments inferred */;
            return tx2_internal_logg___Logger__Info(*(uint64_t*)(*(uint64_t*)v21 + 0x78), v30) /* arguments inferred */;
        }
        uint64_t v31 = v1 + 0x48;
        *(uint64_t*)v31 = v7;
        uint64_t v32 = *(uint64_t*)(v8 + 0x38);
        uint64_t v33 = *(uint64_t*)(v8 + 0x28);
        int64_t v34 = time_Time_Sub(v9, v10, v4, v33, *(uint64_t*)(v8 + 0x30), v32, v32, v33, v23) /* arguments inferred */;
        if (v34 < (int64_t)(*(uint64_t*)(*(uint64_t*)v21 + 8) * 0xf4240)) return v34;
        v35 = *(uint64_t*)v17;
        v36 = *(uint64_t*)v35;
        if (*(uint8_t*)(v36 + 0xa8) != 0 && *(uint8_t*)(v35 + 0x98) == 0 && *(uint8_t*)(v1 + 8) != 0) {
            uint64_t v37 = main___Svc__label(v36) /* arguments inferred */;
            uint64_t v38 = v1 - 0xd8;
            *(uint128_t*)v38 = unknown_xmm15_520ae6;
            uint64_t v39 = v1 - 0xc8;
            *(uint128_t*)v39 = unknown_xmm15_520ae6;
            uint64_t v40 = v1 - 0xb8;
            *(uint128_t*)v40 = unknown_xmm15_520ae6;
            uint64_t v41 = runtime_convTstring(v37) /* arguments inferred */;
            *(uint64_t*)v38 = (uint64_t)&g_53b540;
            *(uint64_t*)(v1 - 0xd0) = v41;
            uint64_t v42 = *(uint64_t*)(*(uint64_t*)v21 + 8);
            uint128_t v43 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v13, xmm0=0, src=v42);
            uint128_t v44 = __x86_float_bits64_divide__xmm0(mxcsr=v13, xmm0=v43, src=(uint64_t)g_59c758);
            uint64_t v45 = runtime_convT64(v44, v42, (uint64_t)&g_53b540) /* arguments inferred */;
            *(uint64_t*)v39 = (uint64_t)&g_53a700;
            *(uint64_t*)(v1 - 0xc0) = v45;
            struct s_5208a0_1 *v46 = (struct s_5208a0_1 *)*(uint64_t*)(*(uint64_t*)v17);
            uint64_t v47 = runtime_convTstring(v46->field_8, v46->field_10, (uint64_t)&g_53a700) /* arguments inferred */;
            *(uint64_t*)v40 = (uint64_t)&g_53b540;
            *(uint64_t*)(v1 - 0xb0) = v47;
            uint64_t v48 = fmt_Sprintf(&g_5713c8, 0x16d, v38, 3, 3) /* arguments inferred */;
            v36 = tx2_internal_logg___Logger__Info(*(uint64_t*)(*(uint64_t*)v21 + 0x78), v48) /* arguments inferred */;
            v35 = *(uint64_t*)v17;
        }
        *(uint64_t*)(v35 + 0x20) = 3;
        uint64_t v49 = *(uint64_t*)v18;
        *(uint64_t*)(v35 + 0x28) = v49;
        uint64_t v50 = *(uint64_t*)v19;
        *(uint64_t*)(v35 + 0x30) = v50;
        if (g_6c06f0 != 0) {
            runtime_gcWriteBarrierR8(v36, v49, v35, v35 + 0x38, v50, *(uint64_t*)v20, &rcx=v35) /* arguments inferred */;
        } else {
            *(uint64_t*)(v35 + 0x38) = *(uint64_t*)v20;
        }
        *(uint64_t*)(v35 + 0x40) = 0;
        uint64_t v51 = main___Svc__label(*(uint64_t*)v35) /* arguments inferred */;
        uint64_t v52 = v1 - 0xd8;
        *(uint128_t*)v52 = unknown_xmm15_520c39;
        uint64_t v53 = v1 - 0xc8;
        *(uint128_t*)v53 = unknown_xmm15_520c39;
        uint64_t v54 = v1 - 0xb8;
        *(uint128_t*)v54 = unknown_xmm15_520c39;
        uint64_t v55 = runtime_convTstring(v51) /* arguments inferred */;
        *(uint64_t*)v52 = (uint64_t)&g_53b540;
        *(uint64_t*)(v1 - 0xd0) = v55;
        uint64_t v56 = *(uint64_t*)(*(uint64_t*)v21 + 8);
        uint128_t v57 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v13, xmm0=0, src=v56);
        uint128_t v58 = __x86_float_bits64_divide__xmm0(mxcsr=v13, xmm0=v57, src=(uint64_t)g_59c758);
        uint64_t v59 = runtime_convT64(v58, v56, (uint64_t)&g_53b540) /* arguments inferred */;
        *(uint64_t*)v53 = (uint64_t)&g_53a700;
        *(uint64_t*)(v1 - 0xc0) = v59;
        uint64_t v60 = runtime_convTstring(*(uint64_t*)v24, *(uint64_t*)(v1 - 0x100), (uint64_t)&g_53a700) /* arguments inferred */;
        *(uint64_t*)v54 = (uint64_t)&g_53b540;
        *(uint64_t*)(v1 - 0xb0) = v60;
        uint64_t v61 = fmt_Sprintf(&g_570232, 0x5a, v52, 3, 3) /* arguments inferred */;
        tx2_internal_logg___Logger__Info(*(uint64_t*)(*(uint64_t*)v21 + 0x78), v61) /* arguments inferred */;
        v11 = *(uint64_t*)v21;
        v7 = *(uint64_t*)v31;
        v8 = *(uint64_t*)v17;
        v10 = *(uint64_t*)v19;
        v9 = *(uint64_t*)v18;
        v4 = *(uint64_t*)v20;
        v5 = *(uint64_t*)v15;
        v6 = *(uint64_t*)v16;
    }
    if (*(uint8_t*)(v1 - 0x10c) != 0) {
        uint64_t v62 = v8 + 0x20;
        if (*(uint64_t*)v62 != 2) {
            *(uint64_t*)v62 = 2;
            *(uint64_t*)(v8 + 0x28) = v9;
            *(uint64_t*)(v8 + 0x30) = v10;
            if (g_6c06f0 != 0) {
                uint64_t v63 = v8 + 0x38;
                v11 = runtime_gcWriteBarrierR8(v11, v8, v63, v63, v10, v4, v5, v6, &rbx=v8, &rsi=v10, &r8=v4) /* arguments inferred */;
                v9 = unknown_rdx_520ea0;
            } else {
                *(uint64_t*)(v8 + 0x38) = v4;
            }
            *(uint64_t*)(v8 + 0x80) = v9;
            *(uint64_t*)(v8 + 0x88) = v10;
            if (g_6c06f0 != 0) {
                runtime_gcWriteBarrierR8(v11, &rbx=v8) /* arguments inferred */;
            } else {
                *(uint64_t*)(v8 + 0x90) = v4;
            }
            *(uint64_t*)(v8 + 0x40) = 0;
            uint64_t v64 = main___Svc__label(*(uint64_t*)v8) /* arguments inferred */;
            uint64_t v65 = v1 - 0x120;
            *(uint128_t*)v65 = unknown_xmm15_520ee2;
            uint64_t v66 = runtime_convTstring(v64) /* arguments inferred */;
            *(uint64_t*)v65 = (uint64_t)&g_53b540;
            *(uint64_t*)(v1 - 0x118) = v66;
            uint64_t v67 = fmt_Sprintf(&g_56ba0f, 0x21, v65, 1, 1) /* arguments inferred */;
            tx2_internal_logg___Logger__Info(*(uint64_t*)(*(uint64_t*)v21 + 0x78), v67) /* arguments inferred */;
            v8 = *(uint64_t*)v17;
            v10 = *(uint64_t*)v19;
            v9 = *(uint64_t*)v18;
            v4 = *(uint64_t*)v20;
        }
        *(uint64_t*)(v8 + 0x40) = 0;
        if ((int64_t)*(uint64_t*)(v8 + 0x60) > 0) {
            int64_t v68 = main___svcState__uptime(v8, v9, v10, v4, v10, v4) /* arguments inferred */;
            v69 = (0xdf8475800 & 0xffffffffffffff00) | (v68 > 0xdf8475800);
            v8 = *(uint64_t*)v17;
        } else {
            v69 = 0;
        }
        if (v69 != 0) {
            uint64_t v70;
            uint64_t v71 = main___Svc__label(*(uint64_t*)v8, v8, &rbx=v70) /* arguments inferred */;
            uint64_t v72 = v1 - 0x130;
            *(uint64_t*)v72 = v71;
            uint64_t v73 = v1 - 0x1e8;
            *(uint64_t*)v73 = v70;
            uint64_t v74 = main___svcState__uptime(*(uint64_t*)v17, *(uint64_t*)v18, *(uint64_t*)v19, *(uint64_t*)v20) /* arguments inferred */;
            uint64_t v75 = v1 - 0x210;
            *(uint64_t*)v75 = v74;
            uint64_t v76 = v1 - 0xd8;
            *(uint128_t*)v76 = unknown_xmm15_521015;
            uint64_t v77 = v1 - 0xc8;
            *(uint128_t*)v77 = unknown_xmm15_521015;
            uint64_t v78 = v1 - 0xb8;
            *(uint128_t*)v78 = unknown_xmm15_521015;
            uint64_t v79 = runtime_convTstring(*(uint64_t*)v72, *(uint64_t*)v73) /* arguments inferred */;
            *(uint64_t*)v76 = (uint64_t)&g_53b540;
            *(uint64_t*)(v1 - 0xd0) = v79;
            int64_t v80 = (uint64_t)(((__int128)(int64_t)0x44b82fa09b5a52cc * (__int128)(int64_t)(*(uint64_t*)v75)) >> 64);
            uint64_t v81 = (uint64_t)(v80 >> 28) - (uint64_t)((int64_t)*(uint64_t*)v75 >> 63);
            uint64_t v82 = v81 * 0x3b9aca00;
            uint64_t v83 = *(uint64_t*)v75 - v82;
            uint128_t v84 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v13, xmm0=0, src=v81);
            uint128_t v85 = __x86_float_bits64_integer_bits64_from_signed__xmm1(mxcsr=v13, xmm1=0, src=v83);
            uint128_t v86 = __x86_float_bits64_divide__xmm1(mxcsr=v13, xmm1=v85, src=(uint64_t)g_59c778);
            uint128_t v87 = __x86_float_bits64_add__xmm0(mxcsr=v13, xmm0=v84, src=(uint64_t)v86);
            uint64_t v88 = runtime_convT64(v87, v83, v82) /* arguments inferred */;
            *(uint64_t*)v77 = (uint64_t)&g_53a700;
            *(uint64_t*)(v1 - 0xc0) = v88;
            uint64_t v89 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v17 + 0x60)) /* arguments inferred */;
            *(uint64_t*)v78 = (uint64_t)&g_53ae00;
            *(uint64_t*)(v1 - 0xb0) = v89;
            uint64_t v90 = fmt_Sprintf(&g_5702e7, 0x5c, v76, 3, 3) /* arguments inferred */;
            tx2_internal_logg___Logger__Info(*(uint64_t*)(*(uint64_t*)v21 + 0x78), v90) /* arguments inferred */;
            *(uint64_t*)(*(uint64_t*)v17 + 0x60) = 0;
        }
        return;
    }
    uint64_t v91 = v8 + 0x20;
    if (*(uint64_t*)v91 != 3) {
        *(uint64_t*)v91 = 3;
        *(uint64_t*)(v8 + 0x28) = v9;
        *(uint64_t*)(v8 + 0x30) = v10;
        if (g_6c06f0 != 0) {
            v11 = runtime_gcWriteBarrierR8(v11, v8, v7, v8 + 0x38, v10, v4, v5, v6, v9, &rbx=v8, &rcx=v7) /* arguments inferred */;
        } else {
            *(uint64_t*)(v8 + 0x38) = v4;
        }
    }
    uint64_t v92 = v8 + 0x40;
    uint64_t v93 = *(uint64_t*)v92 + 1;
    *(uint64_t*)v92 = v93;
    uint64_t v94 = *(uint64_t*)v24;
    uint64_t v95 = v1 - 0x100;
    *(uint64_t*)(v8 + 0xc0) = *(uint64_t*)v95;
    if (g_6c06f0 != 0) {
        v11 = runtime_gcWriteBarrierR9(v11, &rbx=v8, &rcx=v7) /* arguments inferred */;
        v93 = unknown_rdx_520df2;
    } else {
        *(uint64_t*)(v8 + 0xb8) = v94;
    }
    if ((int64_t)*(uint64_t*)(v11 + 0x10) > (int64_t)v93) {
        v96 = 0;
        v97 = 0;
        v98 = 0;
        v99 = 0;
    } else {
        uint64_t *v100 = *(uint64_t **)(v11 + 0x80);
        if (v7 >= *(uint64_t*)(v11 + 0x88)) {
            runtime_panicIndex(/* unknown arguments */);
            __no_fallthrough(); /* inferred after call */
        }
        struct s_5208a0_2 *v101 = (struct s_5208a0_2 *)*(uint64_t*)(v100[v7]);
        v102 = v101->field_90;
        if (v101->field_98 == 0) {
            v97 = 0;
            v98 = 0;
            v96 = 0;
        } else {
            uint64_t v103 = v1 - 0x1e8;
            *(uint64_t*)v103 = v101->field_98;
            v96 = 0;
            v104 = 0;
            v98 = 0;
            v97 = 0;
            while (true) {
                uint64_t v105 = v1 - 0x1f8;
                *(uint64_t*)v105 = v96;
                uint64_t v106 = v1 - 0x200;
                *(uint64_t*)v106 = v98;
                uint64_t v107 = v1 - 0x148;
                *(uint64_t*)v107 = v97;
                uint64_t v108 = v1 - 0x1f0;
                *(uint64_t*)v108 = v104;
                uint64_t v109 = v1 - 0x140;
                *(uint64_t*)v109 = v102;
                uint64_t v110 = *(uint64_t*)v102;
                uint64_t v111 = v1 - 0x150;
                *(uint64_t*)v111 = v110;
                uint64_t v112 = *(uint64_t*)(v102 + 8);
                uint64_t v113 = v1 - 0x218;
                *(uint64_t*)v113 = v112;
                uint8_t v114;
                uint64_t v115 = runtime_mapaccess2_faststr(&g_541be0, *(uint64_t*)(v1 + 0x30), v110, v112, v110, &rbx=v114) /* arguments inferred */;
                uint64_t v116 = *(uint64_t*)v115;
                if (v114 == 0) {
                    v96 = *(uint64_t*)v105;
                    v98 = *(uint64_t*)v106;
                    v97 = *(uint64_t*)v107;
                } else {
                    v117 = *(uint64_t*)v16;
                    if (v117 <= v116) {
                        runtime_panicIndex(v116) /* arguments inferred */;
                        __no_fallthrough(); /* inferred after call */
                    }
                    v118 = *(uint64_t*)v15;
                    if (*(uint8_t*)(v118 + (v116 + v116 * 2) * 8 + 4) == 0) {
                        v119 = *(uint64_t*)v106;
                        v98 = v119 + 1;
                        v96 = *(uint64_t*)v105;
                        if (v96 < v98) {
                            uint64_t v120;
                            v97 = runtime_growslice(&g_53b540, *(uint64_t*)v107, v119, v96, v98, &rbx=v120, &rcx=v96) /* arguments inferred */;
                            v98 = v120 + 1;
                            v119 = *(uint64_t*)v106;
                            v118 = *(uint64_t*)v15;
                            v117 = *(uint64_t*)v16;
                        } else {
                            v97 = *(uint64_t*)v107;
                        }
                        uint64_t v121 = v97 + (v119 << 4);
                        *(uint64_t*)(v121 + 8) = *(uint64_t*)v113;
                        if (g_6c06f0 != 0) {
                            v97 = runtime_gcWriteBarrierR9(v97, v118, v117, v121, v98, &rsi=v98) /* arguments inferred */;
                            v96 = unknown_rdx_521795;
                        } else {
                            *(uint64_t*)v121 = *(uint64_t*)v111;
                        }
                    } else {
                        v96 = *(uint64_t*)v105;
                        v98 = *(uint64_t*)v106;
                        v97 = *(uint64_t*)v107;
                    }
                }
                v104 = *(uint64_t*)v108 + 1;
                if ((int64_t)*(uint64_t*)v103 <= v104) break;
                v102 = *(uint64_t*)v109 + 0x10;
            }
            v8 = *(uint64_t*)v17;
            v11 = *(uint64_t*)v21;
        }
        if (v98 == 0) {
            v96 = 0;
            v97 = 0;
            v98 = 0;
            v99 = 1;
        } else {
            v99 = 0;
        }
    }
    if (v98 != 0) {
        uint64_t v122 = v1 - 0x208;
        *(uint64_t*)v122 = v96;
        uint64_t v123 = v1 - 0x228;
        *(uint64_t*)v123 = v98;
        uint64_t v124 = v1 - 0x160;
        *(uint64_t*)v124 = v97;
        v125 = time_Time_Sub(/* unknown arguments */);
        if ((int64_t)v125 <= 0x6fc23ac00) return v125;
        v126 = *(uint64_t*)v17;
        *(uint64_t*)(v126 + 0xa0) = *(uint64_t*)v18;
        *(uint64_t*)(v126 + 0xa8) = *(uint64_t*)v19;
        if (g_6c06f0 != 0) {
            runtime_gcWriteBarrierCX(v125) /* arguments inferred */;
            v126 = unknown_rdx_5214ee;
        } else {
            *(uint64_t*)(v126 + 0xb0) = *(uint64_t*)v20;
        }
        uint64_t v127 = main___Svc__label(*(uint64_t*)v126) /* arguments inferred */;
        uint64_t v128 = v1 - 0xa8;
        *(uint128_t*)v128 = unknown_xmm15_5214f6;
        uint64_t v129 = v1 - 0x98;
        *(uint128_t*)v129 = unknown_xmm15_5214f6;
        uint64_t v130 = v1 - 0x88;
        *(uint128_t*)v130 = unknown_xmm15_5214f6;
        uint64_t v131 = v1 - 0x78;
        *(uint128_t*)v131 = unknown_xmm15_5214f6;
        uint64_t v132 = runtime_convTstring(v127) /* arguments inferred */;
        *(uint64_t*)v128 = (uint64_t)&g_53b540;
        *(uint64_t*)(v1 - 0xa0) = v132;
        uint64_t v133 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v17 + 0x40)) /* arguments inferred */;
        *(uint64_t*)v129 = (uint64_t)&g_53ae00;
        *(uint64_t*)(v1 - 0x90) = v133;
        uint64_t v134 = runtime_convTstring(*(uint64_t*)v24, *(uint64_t*)v95, (uint64_t)&g_53ae00) /* arguments inferred */;
        *(uint64_t*)v130 = (uint64_t)&g_53b540;
        *(uint64_t*)(v1 - 0x80) = v134;
        uint64_t v135 = runtime_convTslice(*(uint64_t*)v124, *(uint64_t*)v123, *(uint64_t*)v122) /* arguments inferred */;
        *(uint64_t*)v131 = (uint64_t)&g_539a00;
        *(uint64_t*)(v1 - 0x70) = v135;
        uint64_t v136 = fmt_Sprintf(&g_570c88, 0xbb, v128, 4, 4) /* arguments inferred */;
        return tx2_internal_logg___Logger__Info(*(uint64_t*)(*(uint64_t*)v21 + 0x78), v136) /* arguments inferred */;
    }
    if (v99 == 0) return;
    uint64_t v137 = v1 - 0x138;
    *(uint64_t*)v137 = v8 + 0xd0;
    uint64_t v138 = v1 - 0x308;
    *(uint64_t*)v138 = v14;
    uint64_t v139 = sub_462b6c(v11) /* arguments inferred */;
    *(uint64_t*)v138 = *(uint64_t*)v138;
    uint64_t v140 = sub_462b5e(v139) /* arguments inferred */;
    *(uint64_t*)v138 = *(uint64_t*)v138;
    uint64_t v141 = sub_462b6c(v140) /* arguments inferred */;
    *(uint64_t*)v138 = *(uint64_t*)v138;
    uint64_t v142 = sub_462b5e(v141) /* arguments inferred */;
    uint64_t v143 = *(uint64_t*)v138;
    uint64_t v145;
    uint64_t v144;
    uint64_t v146 = main_probeVerdict(v142, &rbx=v145, &rcx=v144) /* arguments inferred */;
    if ((uint8_t)v146 != 0) {
        uint64_t v147 = v1 - 0x220;
        *(uint64_t*)v147 = v144;
        uint64_t v148 = v1 - 0x158;
        *(uint64_t*)v148 = v145;
        struct s_5208a0_3 *v149 = (struct s_5208a0_3 *)*(uint64_t*)v17;
        v149->field_130 = v149->field_130 + 1;
        uint64_t v150 = main___Svc__label(v149->field_0) /* arguments inferred */;
        uint64_t v151 = v1 - 0xd8;
        *(uint128_t*)v151 = unknown_xmm15_52124a;
        uint64_t v152 = v1 - 0xc8;
        *(uint128_t*)v152 = unknown_xmm15_52124a;
        uint64_t v153 = v1 - 0xb8;
        *(uint128_t*)v153 = unknown_xmm15_52124a;
        uint64_t v154 = runtime_convTstring(v150) /* arguments inferred */;
        *(uint64_t*)v151 = (uint64_t)&g_53b540;
        *(uint64_t*)(v1 - 0xd0) = v154;
        uint64_t v155 = runtime_convTstring(*(uint64_t*)v148, *(uint64_t*)v147, (uint64_t)&g_53b540) /* arguments inferred */;
        *(uint64_t*)v152 = (uint64_t)&g_53b540;
        *(uint64_t*)(v1 - 0xc0) = v155;
        uint64_t v156 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v17 + 0x130)) /* arguments inferred */;
        *(uint64_t*)v153 = (uint64_t)&g_53ae00;
        *(uint64_t*)(v1 - 0xb0) = v156;
        uint64_t v157 = fmt_Sprintf(&g_570967, 0x98, v151, 3, 3) /* arguments inferred */;
        v146 = tx2_internal_logg___Logger__Info(*(uint64_t*)(*(uint64_t*)v21 + 0x78), v157) /* arguments inferred */;
    }
    uint32_t *v158 = *(uint32_t **)v17;
    uint32_t v159 = v158[0x34];
    if (v159 != 0) {
        v146 = runtime_mapdelete_fast32(&g_541fa0, *(uint64_t*)(*(uint64_t*)v21 + 0x160), v159) /* arguments inferred */;
        v158 = *(uint32_t **)v17;
    }
    if (g_6c06f0 != 0) {
        runtime_typedmemclr(&g_55a680, *(uint64_t*)v137) /* arguments inferred */;
        v158 = *(uint32_t **)v17;
    } else {
        *(uint64_t*)v138 = v143;
        sub_46280b(v146) /* arguments inferred */;
    }
    uint64_t v160 = v1 - 0xf8;
    *(uint128_t*)v160 = unknown_xmm15_521373;
    uint64_t v161 = v1 - 0xe8;
    *(uint128_t*)v161 = unknown_xmm15_521373;
    uint64_t v162 = runtime_convT64(*(uint64_t*)(v158 + 0x10 /* 0x40 bytes */)) /* arguments inferred */;
    *(uint64_t*)v160 = (uint64_t)&g_53ae00;
    *(uint64_t*)(v1 - 0xf0) = v162;
    uint64_t v163 = runtime_convTstring(*(uint64_t*)v24, *(uint64_t*)v95, (uint64_t)&g_53ae00) /* arguments inferred */;
    *(uint64_t*)v161 = (uint64_t)&g_53b540;
    *(uint64_t*)(v1 - 0xe0) = v163;
    uint64_t v164 = fmt_Sprintf(&g_56f13d, 0x36, v160, 2, 2) /* arguments inferred */;
    main___Sup__kill(*(uint64_t*)v21, *(uint64_t*)v17, v164) /* arguments inferred */;
    return;
}
