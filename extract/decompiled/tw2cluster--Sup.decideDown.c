struct s_51ff00_1 {
    uint8_t pad_0[0x28];
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};
struct s_51ff00_2 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
};
struct s_51ff00_3 {
    uint8_t pad_0[0x68];
    uint64_t field_68;
    uint64_t field_70;
    uint64_t field_78;
};
struct s_51ff00_4 {
    uint8_t pad_0[0xa0];
    uint64_t field_a0;
    uint64_t field_a8;
    uint64_t field_b0;
};
struct s_51ff00_5 {
    uint8_t pad_0[0x90];
    uint64_t field_90;
    uint64_t field_98;
};
struct s_51ff00_6 {
    uint8_t pad_0[0x80];
    uint64_t field_80;
    uint64_t field_88;
};
struct s_51ff00_7 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
};
// assumes: go_internal_amd64 at 36 calls with inferred arguments
uint64_t main___Sup__decideDown(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8, uint64_t r9) {
    extern uint32_t g_6c06f0;
    extern uint64_t g_59c778, g_59c758;
    uint8_t v94;
    uint64_t v12, v43, v66, v67, v68, v70, v76, v78, v81, v83, v85, v95;
    flags_t v86;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = r8;
    uint64_t v5 = rbx;
    uint64_t v6 = rdi;
    uint64_t v7 = rsi;
    uint64_t v8 = rcx;
    uint64_t v9 = rax;
    uint64_t v10 = r9;
    uint64_t v11 = mxcsr;
    while (true) {
        v12 = v1 - 0xd0;
        if (v12 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v9;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v8;
        *(uint64_t*)(v1 + 0x20) = v6;
        *(uint64_t*)(v1 + 0x28) = v7;
        *(uint64_t*)(v1 + 0x30) = v4;
        *(uint64_t*)(v1 + 0x38) = v10;
        runtime_morestack_noctxt(/* unknown arguments */);
        v9 = *(uint64_t*)(unknown_rsp_520868 + 8);
        v5 = *(uint64_t*)(unknown_rsp_520868 + 0x10);
        v8 = *(uint64_t*)(unknown_rsp_520868 + 0x18);
        v6 = *(uint64_t*)(unknown_rsp_520868 + 0x20);
        v7 = *(uint64_t*)(unknown_rsp_520868 + 0x28);
        v4 = *(uint64_t*)(unknown_rsp_520868 + 0x30);
        v10 = *(uint64_t*)(unknown_rsp_520868 + 0x38);
        v1 = unknown_rsp_520868;
        v2 = unknown_r14_520868;
        v3 = unknown_rbp_520868;
        v11 = unknown_mxcsr_520868;
    }
    uint64_t v13 = v1 - 8;
    *(uint64_t*)v13 = v3;
    *(uint64_t*)(v1 + 0x30) = v4;
    uint64_t v14 = v5 + 0x20;
    if (*(uint64_t*)v14 != 0 && *(uint64_t*)v14 != 4) {
        *(uint64_t*)v14 = 0;
        *(uint64_t*)(v5 + 0x28) = v6;
        *(uint64_t*)(v5 + 0x30) = v7;
        if (g_6c06f0 != 0) {
            v9 = runtime_gcWriteBarrierR8(v9, v5, v6, v5 + 0x38, v7, v4, v10, &rbx=v5, &rcx=v6, &rsi=v7, &r8=v4) /* arguments inferred */;
        } else {
            *(uint64_t*)(v5 + 0x38) = v4;
        }
    }
    uint64_t v15 = v1 + 8;
    *(uint64_t*)v15 = v9;
    uint64_t v16 = v1 + 0x10;
    *(uint64_t*)v16 = v5;
    uint64_t v17 = v1 - 0xc8;
    *(uint64_t*)v17 = v6;
    uint64_t v18 = v1 - 0x90;
    *(uint64_t*)v18 = v4;
    *(uint64_t*)v12 = v7;
    if (*(uint64_t*)(v5 + 0x20) != 0) {
        int64_t v19 = time_Time_Sub(/* unknown arguments */);
        if (v19 < (int64_t)(*(uint64_t*)(*(uint64_t*)v15 + 0x38) * 0xf4240)) return v19;
        uint64_t v20;
        uint64_t v21 = main___Svc__label(*(uint64_t*)(*(uint64_t*)v16), &rbx=v20) /* arguments inferred */;
        uint64_t v22 = v1 - 0x98;
        *(uint64_t*)v22 = v21;
        uint64_t v23 = v1 - 0xd8;
        *(uint64_t*)v23 = v20;
        struct s_51ff00_1 *v24 = (struct s_51ff00_1 *)*(uint64_t*)v16;
        uint64_t v25 = time_Time_Sub(*(uint64_t*)v17, *(uint64_t*)v12, *(uint64_t*)v18, v24->field_28, v24->field_30, v24->field_38) /* arguments inferred */;
        uint64_t v26 = v1 - 0xf8;
        *(uint64_t*)v26 = v25;
        uint64_t v27 = v1 - 0x88;
        *(uint128_t*)v27 = unknown_xmm15_520032;
        uint64_t v28 = v1 - 0x78;
        *(uint128_t*)v28 = unknown_xmm15_520032;
        uint64_t v29 = runtime_convTstring(*(uint64_t*)v22, *(uint64_t*)v23) /* arguments inferred */;
        *(uint64_t*)v27 = (uint64_t)&g_53b540;
        *(uint64_t*)(v1 - 0x80) = v29;
        int64_t v30 = (uint64_t)(((__int128)(int64_t)0x44b82fa09b5a52cc * (__int128)(int64_t)(*(uint64_t*)v26)) >> 64);
        uint64_t v31 = (uint64_t)(v30 >> 28) - (uint64_t)((int64_t)*(uint64_t*)v26 >> 63);
        uint64_t v32 = v31 * 0x3b9aca00;
        uint128_t v33 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v11, xmm0=0, src=v31);
        uint128_t v34 = __x86_float_bits64_integer_bits64_from_signed__xmm1(mxcsr=v11, xmm1=0, src=*(uint64_t*)v26 - v32);
        uint128_t v35 = __x86_float_bits64_divide__xmm1(mxcsr=v11, xmm1=v34, src=(uint64_t)g_59c778);
        uint128_t v36 = __x86_float_bits64_add__xmm0(mxcsr=v11, xmm0=v33, src=(uint64_t)v35);
        uint64_t v37 = runtime_convT64(v36, v32, (uint64_t)&g_53b540) /* arguments inferred */;
        *(uint64_t*)v28 = (uint64_t)&g_53a700;
        *(uint64_t*)(v1 - 0x70) = v37;
        uint64_t v38 = fmt_Sprintf(&g_570343, 0x5e, v27, 2, 2) /* arguments inferred */;
        tx2_internal_logg___Logger__Info(*(uint64_t*)(*(uint64_t*)v15 + 0x78), v38) /* arguments inferred */;
        uint64_t *v39 = *(uint64_t **)v16;
        v39[4] = 0;
        uint64_t v40 = *(uint64_t*)v17;
        v39[5] = v40;
        uint64_t v41 = *(uint64_t*)v12;
        v39[6] = v41;
        if (g_6c06f0 != 0) {
            runtime_gcWriteBarrierSI(v41, v39, v40, v39 + 7 /* 0x38 bytes */, *(uint64_t*)v18) /* arguments inferred */;
        } else {
            v39[7] = *(uint64_t*)v18;
        }
        v9 = *(uint64_t*)v15;
    }
    uint64_t v42 = main___Sup__breakerOpen(v9) /* arguments inferred */;
    if ((uint8_t)v42 != 0) {
        v43 = *(uint64_t*)v16;
        *(uint64_t*)(v43 + 0x20) = 4;
        *(uint64_t*)(v43 + 0x28) = *(uint64_t*)v17;
        *(uint64_t*)(v43 + 0x30) = *(uint64_t*)v12;
        if (g_6c06f0 != 0) {
            runtime_gcWriteBarrierDX(v42, &rcx=v43) /* arguments inferred */;
        } else {
            *(uint64_t*)(v43 + 0x38) = *(uint64_t*)v18;
        }
        uint64_t v44 = main___Svc__label(*(uint64_t*)v43) /* arguments inferred */;
        uint64_t v45 = v1 - 0xd8;
        *(uint64_t*)v45 = *(uint64_t*)(*(uint64_t*)v16 + 0x50);
        uint64_t v46 = v1 - 0x68;
        *(uint64_t*)(v1 - 0x160) = v13;
        uint64_t v47 = sub_46280b(v44) /* arguments inferred */;
        uint64_t v48 = runtime_convTstring(v47) /* arguments inferred */;
        *(uint64_t*)v46 = (uint64_t)&g_53b540;
        *(uint64_t*)(v1 - 0x60) = v48;
        uint64_t v49 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v15 + 0x28)) /* arguments inferred */;
        *(uint64_t*)(v1 - 0x58) = (uint64_t)&g_53ae00;
        *(uint64_t*)(v1 - 0x50) = v49;
        uint64_t v50 = runtime_convT64(*(uint64_t*)v45) /* arguments inferred */;
        *(uint64_t*)(v1 - 0x48) = (uint64_t)&g_53ae00;
        *(uint64_t*)(v1 - 0x40) = v50;
        uint64_t v51 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v15 + 0x30)) /* arguments inferred */;
        *(uint64_t*)(v1 - 0x38) = (uint64_t)&g_53ae00;
        *(uint64_t*)(v1 - 0x30) = v51;
        uint128_t v52 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v11, xmm0=0, src=*(uint64_t*)(*(uint64_t*)v15 + 0x38));
        uint128_t v53 = __x86_float_bits64_divide__xmm0(mxcsr=v11, xmm0=v52, src=(uint64_t)g_59c758);
        uint64_t v54 = runtime_convT64(v53) /* arguments inferred */;
        *(uint64_t*)(v1 - 0x28) = (uint64_t)&g_53a700;
        *(uint64_t*)(v1 - 0x20) = v54;
        struct s_51ff00_2 *v55 = (struct s_51ff00_2 *)*(uint64_t*)(*(uint64_t*)v16);
        uint64_t v56 = runtime_convTstring(v55->field_8, v55->field_10, v55) /* arguments inferred */;
        *(uint64_t*)(v1 - 0x18) = (uint64_t)&g_53b540;
        *(uint64_t*)(v1 - 0x10) = v56;
        uint64_t v57 = fmt_Sprintf(&g_571089, 0xef, v46, 6, 6) /* arguments inferred */;
        return tx2_internal_logg___Logger__Info(*(uint64_t*)(*(uint64_t*)v15 + 0x78), v57) /* arguments inferred */;
    }
    if (*(uint8_t*)(*(uint64_t*)v15 + 0x50) == 0) return v42;
    struct s_51ff00_3 *v58 = (struct s_51ff00_3 *)*(uint64_t*)v16;
    uint64_t v59 = time_Time_Before(*(uint64_t*)v17, *(uint64_t*)v12, *(uint64_t*)v18, v58->field_68, v58->field_70, v58->field_78) /* arguments inferred */;
    if ((uint8_t)v59 != 0) return v59;
    if ((uint8_t)main___Sup__depsReady(*(uint64_t*)v15, *(uint64_t*)v16) /* arguments inferred */ != 0) {
        return main___Sup__spawn(*(uint64_t*)v15, *(uint64_t*)v16, *(uint64_t*)v17, *(uint64_t*)v12, *(uint64_t*)v18) /* arguments inferred */;
    }
    struct s_51ff00_4 *v60 = (struct s_51ff00_4 *)*(uint64_t*)v16;
    uint64_t v61 = time_Time_Sub(*(uint64_t*)v17, *(uint64_t*)v12, *(uint64_t*)v18, v60->field_a0, v60->field_a8, v60->field_b0) /* arguments inferred */;
    if ((int64_t)v61 <= 0x6fc23ac00) return v61;
    uint64_t v62 = *(uint64_t*)v16;
    *(uint64_t*)(v62 + 0xa0) = *(uint64_t*)v17;
    *(uint64_t*)(v62 + 0xa8) = *(uint64_t*)v12;
    if (g_6c06f0 != 0) {
        runtime_gcWriteBarrierDX(v61, &r8=v62) /* arguments inferred */;
    } else {
        *(uint64_t*)(v62 + 0xb0) = *(uint64_t*)v18;
    }
    struct s_51ff00_5 *v63 = (struct s_51ff00_5 *)*(uint64_t*)v62;
    uint64_t v64 = v63->field_98;
    uint64_t v65 = v63->field_90;
    if (v64 == 0) {
        v66 = 0;
        v67 = 0;
        v68 = 0;
    } else {
        uint64_t v69 = v1 - 0xd8;
        *(uint64_t*)v69 = v64;
        v67 = 0;
        v66 = 0;
        v68 = 0;
        v70 = 0;
        while (true) {
            uint64_t v71 = v1 - 0x100;
            *(uint64_t*)v71 = v68;
            uint64_t v72 = v1 - 0x108;
            *(uint64_t*)v72 = v67;
            uint64_t v73 = v1 - 0xb0;
            *(uint64_t*)v73 = v66;
            uint64_t v74 = v1 - 0xe0;
            *(uint64_t*)v74 = v70;
            uint64_t v75 = v1 - 0xa0;
            *(uint64_t*)v75 = v65;
            v76 = *(uint64_t*)v65;
            uint64_t v77 = v1 - 0xb8;
            *(uint64_t*)v77 = v76;
            v78 = *(uint64_t*)(v65 + 8);
            uint64_t v79 = v1 - 0x110;
            *(uint64_t*)v79 = v78;
            struct s_51ff00_6 *v80 = (struct s_51ff00_6 *)*(uint64_t*)v15;
            v81 = v80->field_80;
            uint64_t v82 = v1 - 0xa8;
            *(uint64_t*)v82 = v81;
            v83 = v80->field_88;
            uint64_t v84 = v1 - 0xe8;
            *(uint64_t*)v84 = v83;
            v85 = 0;
            while (true) {
                if ((int64_t)v85 >= (int64_t)v83) {
                    v86 = __flags_x86_subtract_subtract64(v85, v83);
                    break;
                }
                uint64_t v87 = *(uint64_t*)(v81 + v85 * 8);
                uint64_t v88 = v1 - 0xc0;
                *(uint64_t*)v88 = v87;
                struct s_51ff00_7 *v89 = (struct s_51ff00_7 *)*(uint64_t*)v87;
                uint64_t v90 = v89->field_10;
                uint64_t v91 = v89->field_8;
                if (v90 == v78) {
                    uint64_t v92 = v1 - 0xf0;
                    *(uint64_t*)v92 = v85;
                    if ((uint8_t)runtime_memequal(v91, v76, v90, v85) /* arguments inferred */ != 0) {
                        uint32_t v93 = main___svcState__running(*(uint64_t*)v88) /* arguments inferred */;
                        v68 = *(uint64_t*)v71;
                        v65 = *(uint64_t*)v75;
                        v67 = *(uint64_t*)v72;
                        v66 = *(uint64_t*)v73;
                        v85 = *(uint64_t*)v92;
                        v64 = *(uint64_t*)v69;
                        v76 = *(uint64_t*)v77;
                        v78 = *(uint64_t*)v79;
                        v81 = *(uint64_t*)v82;
                        v83 = *(uint64_t*)v84;
                        v94 = v93;
                        v70 = *(uint64_t*)v74;
                    } else {
                        v70 = *(uint64_t*)v74;
                        v68 = *(uint64_t*)v71;
                        v65 = *(uint64_t*)v75;
                        v67 = *(uint64_t*)v72;
                        v66 = *(uint64_t*)v73;
                        v85 = *(uint64_t*)v92;
                        v64 = *(uint64_t*)v69;
                        v76 = *(uint64_t*)v77;
                        v78 = *(uint64_t*)v79;
                        v81 = *(uint64_t*)v82;
                        v83 = *(uint64_t*)v84;
                        v94 = 0;
                    }
                } else {
                    v94 = 0;
                }
                if (v94 != 0) {
                    v62 = *(uint64_t*)v16;
                    v86 = __flags_x86_subtract_subtract64(v85, v83);
                    break;
                }
                v85 = v85 + 1;
                v62 = *(uint64_t*)v16;
            }
            if (__x86_cond_ge(v86)) {
                v95 = v67 + 1;
                if (v68 < v95) {
                    uint64_t v96;
                    v66 = runtime_growslice(&g_53b540, &rbx=v96, &rcx=v68) /* arguments inferred */;
                    v95 = v96 + 1;
                    v65 = *(uint64_t*)v75;
                    v67 = *(uint64_t*)v72;
                    v62 = *(uint64_t*)v16;
                    v64 = *(uint64_t*)v69;
                    v76 = *(uint64_t*)v77;
                    v78 = *(uint64_t*)v79;
                    v70 = *(uint64_t*)v74;
                }
                uint64_t v97 = v66 + (v67 << 4);
                *(uint64_t*)(v97 + 8) = v78;
                if (g_6c06f0 != 0) {
                    v70 = runtime_gcWriteBarrierR8(v70, &rbx=v62, &rcx=v68, &rsi=v66, &r9=v64) /* arguments inferred */;
                    v65 = unknown_rdx_52070e;
                    v67 = unknown_r13_52070e;
                } else {
                    *(uint64_t*)v97 = v76;
                    v67 = v95;
                }
            }
            v70 = v70 + 1;
            if ((int64_t)v64 <= (int64_t)v70) break;
            v65 = v65 + 0x10;
        }
    }
    uint64_t v98 = v1 - 0x100;
    *(uint64_t*)v98 = v68;
    uint64_t v99 = v1 - 0x108;
    *(uint64_t*)v99 = v67;
    uint64_t v100 = v1 - 0xb0;
    *(uint64_t*)v100 = v66;
    uint64_t v101 = *(uint64_t*)v62;
    uint64_t v102 = main___Svc__label(v101, v101) /* arguments inferred */;
    uint64_t v103 = v1 - 0x88;
    *(uint128_t*)v103 = unknown_xmm15_520562;
    uint64_t v104 = v1 - 0x78;
    *(uint128_t*)v104 = unknown_xmm15_520562;
    uint64_t v105 = runtime_convTstring(v102) /* arguments inferred */;
    *(uint64_t*)v103 = (uint64_t)&g_53b540;
    *(uint64_t*)(v1 - 0x80) = v105;
    uint64_t v106 = runtime_convTslice(*(uint64_t*)v100, *(uint64_t*)v99, *(uint64_t*)v98) /* arguments inferred */;
    *(uint64_t*)v104 = (uint64_t)&g_539a00;
    *(uint64_t*)(v1 - 0x70) = v106;
    uint64_t v107 = fmt_Sprintf(&g_56fea0, 0x4d, v103, 2, 2) /* arguments inferred */;
    return tx2_internal_logg___Logger__Info(*(uint64_t*)(*(uint64_t*)v15 + 0x78), v107) /* arguments inferred */;
}
