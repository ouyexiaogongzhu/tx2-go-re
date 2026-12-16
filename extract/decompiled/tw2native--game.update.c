struct s_79dd60_1 {
    uint32_t field_0;
    uint8_t field_4;
};
struct s_79dd60_2 {
    uint8_t pad_0[0x10];
    uint64_t field_10;
    uint8_t pad_18[8];
    uint64_t field_20;
    uint8_t pad_28[8];
    uint64_t field_30;
    uint64_t field_38;
    uint8_t pad_40[0x28];
    uint8_t field_68;
};
struct s_79dd60_3 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
struct s_79dd60_4 {
    uint8_t pad_0[0x10];
    uint64_t field_10;
    uint8_t pad_18[8];
    uint64_t field_20;
};
struct s_79dd60_5 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
struct s_79dd60_6 {
    uint64_t field_0;
    uint8_t pad_8[8];
    uint64_t field_10;
};
struct s_79dd60_7 {
    uint8_t pad_0[0xd0];
    uint64_t field_d0;
    uint8_t field_d8;
    uint8_t pad_d9[0x3f];
    uint64_t field_118;
    uint64_t field_120;
    uint64_t field_128;
};
struct s_79dd60_8 {
    uint8_t pad_0[0xa0];
    uint64_t field_a0;
    uint8_t pad_a8[0x10];
    uint64_t field_b8;
};
// assumes: go_internal_amd64 at 30 calls with inferred arguments
uint64_t main___game__update(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    extern uint32_t g_193bc50;
    extern uint64_t g_aa9970, g_aa9ee0, g_aaa4e0, g_aa95d8, g_aa9ab0, g_aa9838, g_aa9ac8;
    uint8_t v63;
    uint64_t v10, v27, v31, v59, v101;
    uint128_t v43;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdi;
    uint64_t v5 = rax;
    uint128_t v6 = xmm0;
    uint64_t v7 = rcx;
    uint64_t v8 = rbx;
    uint64_t v9 = mxcsr;
    while (true) {
        v10 = v1 - 0x90;
        if (v10 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v6;
        *(uint64_t*)(v1 + 0x18) = v8;
        *(uint64_t*)(v1 + 0x20) = v7;
        *(uint64_t*)(v1 + 0x28) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_79e931 + 8);
        v6 = (uint128_t)*(uint64_t*)(unknown_rsp_79e931 + 0x10);
        v8 = *(uint64_t*)(unknown_rsp_79e931 + 0x18);
        v7 = *(uint64_t*)(unknown_rsp_79e931 + 0x20);
        v4 = *(uint64_t*)(unknown_rsp_79e931 + 0x28);
        v1 = unknown_rsp_79e931;
        v2 = unknown_r14_79e931;
        v3 = unknown_rbp_79e931;
        v9 = unknown_mxcsr_79e931;
    }
    uint64_t v11 = v1 - 0x110;
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 0x28) = v4;
    struct s_79dd60_1 *v12 = (struct s_79dd60_1 *)*(uint64_t*)(v5 + 0x20);
    if (*(uint64_t*)(v5 + 0x28) != 5 || v12->field_0 != 0x6c726f77 || v12->field_4 != 0x64) return;
    uint64_t v13 = v1 + 0x10;
    *(uint64_t*)v13 = v6;
    uint64_t v14 = v1 - 0x58;
    *(uint64_t*)v14 = v4;
    uint64_t v15 = v1 + 8;
    *(uint64_t*)v15 = v5;
    uint64_t v16 = v1 - 0x80;
    *(uint64_t*)v16 = v7;
    uint64_t v17 = v1 - 0x88;
    *(uint64_t*)v17 = v8;
    uint32_t v18 = *(uint32_t*)(v5 + 0xf0);
    if (v18 != 0) {
        struct s_79dd60_2 *v19 = (struct s_79dd60_2 *)*(uint64_t*)runtime_mapaccess1_fast32(&g_7cdc00, *(uint64_t*)(v5 + 0xe0), v18, v4) /* arguments inferred */;
        if (v19 == 0 || v19->field_68 == 0) {
            v5 = *(uint64_t*)v15;
            *(uint32_t*)(v5 + 0xf0) = 0;
            v8 = *(uint64_t*)v17;
            v7 = *(uint64_t*)v16;
        } else {
            if ((int64_t)v19->field_38 <= 0 || (int64_t)v19->field_30 > 0) {
                uint64_t v20 = v1 - 0x70;
                *(uint64_t*)v20 = (uint64_t)v19;
                uint128_t v21 = __x86_float_bits64_subtract__xmm0(mxcsr=v9, xmm0=(uint128_t)v19->field_10, src=*(uint64_t*)(*(uint64_t*)v15 + 0xa0));
                uint128_t v22 = __x86_float_bits64_subtract__xmm1(mxcsr=v9, xmm1=(uint128_t)v19->field_20, src=*(uint64_t*)(*(uint64_t*)v15 + 0xb0));
                *(uint64_t*)v11 = v21;
                *(uint64_t*)(v1 - 0x108) = v22;
                uint64_t v23 = math_archHypot(*(uint64_t*)v15) /* arguments inferred */;
                flags_t v24 = __x86_float_bits64_compare_unordered__flags(mxcsr=v9, xmm0=(uint128_t)*(uint64_t*)(v1 - 0x100), src=(uint64_t)g_aa9970);
                if (__x86_cond_a(v24)) {
                    struct s_79dd60_3 *v25 = (struct s_79dd60_3 *)runtime_newobject(&g_7ddac0) /* arguments inferred */;
                    struct s_79dd60_4 *v26 = (struct s_79dd60_4 *)*(uint64_t*)v20;
                    v25->field_0 = v26->field_10;
                    v25->field_8 = 0;
                    v25->field_10 = v26->field_20;
                    if (g_193bc50 != 0) {
                        v5 = *(uint64_t*)v15;
                        runtime_gcWriteBarrier(v25) /* arguments inferred */;
                    } else {
                        v5 = *(uint64_t*)v15;
                        *(uint64_t*)(v5 + 0xf8) = (uint64_t)v25;
                    }
                    v8 = *(uint64_t*)v17;
                    v7 = *(uint64_t*)v16;
                } else {
                    if (g_193bc50 != 0) {
                        runtime_gcWriteBarrierR9(v23) /* arguments inferred */;
                        v27 = unknown_rdx_79dec6;
                    } else {
                        v27 = *(uint64_t*)v15;
                        *(uint64_t*)(v27 + 0xf8) = 0;
                    }
                    uint64_t v30;
                    uint64_t v29;
                    int64_t v28 = time_Time_Sub(*(uint64_t*)v17, *(uint64_t*)v16, *(uint64_t*)v14, *(uint64_t*)(v27 + 0x100), *(uint64_t*)(v27 + 0x108), *(uint64_t*)(v27 + 0x110), &rsi=v30, &r8=v29) /* arguments inferred */;
                    if (v28 <= 0x4190ab00) {
                        v5 = *(uint64_t*)v15;
                        v8 = *(uint64_t*)v17;
                        v7 = *(uint64_t*)v16;
                    } else {
                        v5 = *(uint64_t*)v15;
                        if (*(uint64_t*)(v5 + 0x90) != 1) {
                            v8 = *(uint64_t*)v17;
                            v7 = *(uint64_t*)v16;
                        } else {
                            v8 = *(uint64_t*)v17;
                            *(uint64_t*)(v5 + 0x100) = v8;
                            v7 = *(uint64_t*)v16;
                            *(uint64_t*)(v5 + 0x108) = v7;
                            if (g_193bc50 != 0) {
                                v5 = runtime_gcWriteBarrierCX(v5, v7, *(uint64_t*)v14, v5 + 0x110, /*?*/ v30, /*?*/ v29, &rbx=v7, &rcx=v31) /* arguments inferred */;
                                v8 = unknown_rdx_79df6d;
                            } else {
                                v31 = *(uint64_t*)v14;
                                *(uint64_t*)(v5 + 0x110) = v31;
                            }
                            *(uint64_t*)(v5 + 0x130) = v8;
                            *(uint64_t*)(v5 + 0x138) = v7;
                            if (g_193bc50 != 0) {
                                v5 = runtime_gcWriteBarrierCX(v5, &rbx=v7) /* arguments inferred */;
                                v8 = unknown_rdx_79df99;
                            } else {
                                *(uint64_t*)(v5 + 0x140) = v31;
                            }
                            uint64_t v32 = *(uint64_t*)v5;
                            if (v32 != 0) {
                                tx2_internal_miniclient___Session__SendAttack(v32, *(uint32_t*)(v5 + 0xf0)) /* arguments inferred */;
                                v5 = *(uint64_t*)v15;
                                uint64_t v33 = v5 + 0x1b0;
                                *(uint64_t*)v33 = *(uint64_t*)v33 + 1;
                                v8 = *(uint64_t*)v17;
                                v7 = *(uint64_t*)v16;
                            }
                        }
                    }
                }
            } else {
                v5 = *(uint64_t*)v15;
                *(uint32_t*)(v5 + 0xf0) = 0;
                v8 = *(uint64_t*)v17;
                v7 = *(uint64_t*)v16;
            }
        }
        v4 = *(uint64_t*)v14;
        v6 = (uint128_t)*(uint64_t*)v13;
    }
    if (*(uint8_t*)(v5 + 0x27a) != 0) {
        if (main___game__nearestBeast(v5) /* arguments inferred */ == 0) {
            v5 = *(uint64_t*)v15;
            if (*(uint64_t*)(v5 + 0x98) == 1) {
                struct s_79dd60_5 *v34 = (struct s_79dd60_5 *)runtime_newobject(&g_7ddac0) /* arguments inferred */;
                v34->field_0 = g_aa9ee0;
                v34->field_8 = 0;
                v34->field_10 = g_aaa4e0;
                if (g_193bc50 != 0) {
                    v5 = *(uint64_t*)v15;
                    runtime_gcWriteBarrier(v34) /* arguments inferred */;
                } else {
                    v5 = *(uint64_t*)v15;
                    *(uint64_t*)(v5 + 0xf8) = (uint64_t)v34;
                }
            } else {
                *(uint8_t*)(v5 + 0x27a) = 0;
            }
        } else {
            v5 = *(uint64_t*)v15;
            *(uint8_t*)(v5 + 0x27a) = 0;
        }
        v7 = *(uint64_t*)v16;
        v8 = *(uint64_t*)v17;
        v4 = *(uint64_t*)v14;
        v6 = (uint128_t)*(uint64_t*)v13;
    }
    *(uint8_t*)(v5 + 0xd8) = 0;
    struct s_79dd60_6 *v35 = (struct s_79dd60_6 *)*(uint64_t*)(v5 + 0xf8);
    if (v35 != 0 && *(uint64_t*)(v5 + 0x90) != 0) {
        uint128_t v36 = __x86_float_bits64_subtract__xmm0(mxcsr=v9, xmm0=(uint128_t)v35->field_0, src=*(uint64_t*)(v5 + 0xa0));
        uint64_t v37 = v1 - 0xb0;
        *(uint64_t*)v37 = v36;
        uint128_t v38 = __x86_float_bits64_subtract__xmm1(mxcsr=v9, xmm1=(uint128_t)v35->field_10, src=*(uint64_t*)(v5 + 0xb0));
        uint64_t v39 = v1 - 0xb8;
        *(uint64_t*)v39 = v38;
        *(uint64_t*)v11 = v36;
        *(uint64_t*)(v1 - 0x108) = v38;
        uint64_t v40 = math_archHypot(v5) /* arguments inferred */;
        uint128_t v41 = (uint128_t)*(uint64_t*)(v1 - 0x100);
        flags_t v42 = __x86_float_bits64_compare_unordered__flags(mxcsr=v9, xmm1=(uint128_t)g_aa95d8, src=(uint64_t)v41);
        if (__x86_cond_be(v42)) {
            v43 = __x86_float_bits64_multiply__xmm2(mxcsr=v9, xmm2=(uint128_t)g_aa9ab0, src=(uint64_t)*(uint64_t*)v13);
            flags_t v44 = __x86_float_bits64_compare_unordered__flags(mxcsr=v9, xmm2=v43, src=(uint64_t)v41);
            if (!__x86_cond_be(v44)) v43 = v41;
            uint128_t v45 = __x86_float_bits64_divide__xmm2(mxcsr=v9, xmm2=(uint128_t)*(uint64_t*)v37, src=(uint64_t)v41);
            uint128_t v46 = __x86_float_bits64_multiply__xmm2(mxcsr=v9, xmm2=v45, src=(uint64_t)v43);
            uint64_t v47 = *(uint64_t*)v15;
            uint128_t v48 = __x86_float_bits64_add__xmm2(mxcsr=v9, xmm2=v46, src=*(uint64_t*)(v47 + 0xa0));
            *(uint64_t*)(v47 + 0xa0) = v48;
            uint128_t v49 = __x86_float_bits64_divide__xmm2(mxcsr=v9, xmm2=(uint128_t)*(uint64_t*)v39, src=(uint64_t)v41);
            uint128_t v50 = __x86_float_bits64_multiply__xmm2(mxcsr=v9, xmm2=v49, src=(uint64_t)v43);
            uint128_t v51 = __x86_float_bits64_add__xmm2(mxcsr=v9, xmm2=v50, src=*(uint64_t*)(v47 + 0xb0));
            *(uint64_t*)(v47 + 0xb0) = v51;
            math_atan2(v47) /* arguments inferred */;
            uint128_t v52 = __result_xmm0();
            struct s_79dd60_7 *v53 = (struct s_79dd60_7 *)*(uint64_t*)v15;
            v53->field_d0 = v52;
            v53->field_d8 = 1;
            uint64_t v56;
            uint64_t v55;
            int64_t v54 = time_Time_Sub(*(uint64_t*)v17, *(uint64_t*)v16, *(uint64_t*)v14, v53->field_118, v53->field_120, v53->field_128, &rsi=v56, &r8=v55) /* arguments inferred */;
            if (v54 <= 0x4c4b400) {
                v5 = *(uint64_t*)v15;
                v7 = *(uint64_t*)v16;
            } else {
                uint64_t v57 = *(uint64_t*)v17;
                v5 = *(uint64_t*)v15;
                *(uint64_t*)(v5 + 0x118) = v57;
                v7 = *(uint64_t*)v16;
                *(uint64_t*)(v5 + 0x120) = v7;
                if (g_193bc50 != 0) {
                    runtime_gcWriteBarrierCX(v57, v7, *(uint64_t*)v14, v5 + 0x128, /*?*/ v56, /*?*/ v55, &rbx=v7) /* arguments inferred */;
                    v5 = unknown_rdx_79e389;
                } else {
                    *(uint64_t*)(v5 + 0x128) = *(uint64_t*)v14;
                }
                uint64_t v58 = *(uint64_t*)v5;
                if (v58 != 0) {
                    tx2_internal_miniclient___Session__SendMove(v58, 1) /* arguments inferred */;
                    v5 = *(uint64_t*)v15;
                    v7 = *(uint64_t*)v16;
                }
            }
        } else {
            if (g_193bc50 != 0) {
                runtime_gcWriteBarrierR9(v40) /* arguments inferred */;
                v5 = unknown_rdx_79e245;
            } else {
                v5 = *(uint64_t*)v15;
                *(uint64_t*)(v5 + 0xf8) = 0;
            }
            v7 = *(uint64_t*)v16;
        }
        v8 = *(uint64_t*)v17;
        v4 = *(uint64_t*)v14;
        v6 = (uint128_t)*(uint64_t*)v13;
    }
    if (*(uint8_t*)(v5 + 0xd8) != 0 || *(uint8_t*)(v5 + 0x1a8) == 0) {
        v59 = v5;
    } else {
        uint64_t v60 = *(uint64_t*)v5;
        if (v60 != 0) {
            tx2_internal_miniclient___Session__SendMove(v60, 0) /* arguments inferred */;
            v5 = *(uint64_t*)v15;
            v7 = *(uint64_t*)v16;
            v8 = *(uint64_t*)v17;
            v4 = *(uint64_t*)v14;
            v6 = (uint128_t)*(uint64_t*)v13;
        }
        *(uint64_t*)(v5 + 0x118) = v8;
        *(uint64_t*)(v5 + 0x120) = v7;
        if (g_193bc50 != 0) {
            v59 = runtime_gcWriteBarrierSI(/* unknown arguments */&rbx=v8, &rcx=v7, &rsi=v4);
            v6 = (uint128_t)*(uint64_t*)v13;
        } else {
            *(uint64_t*)(v5 + 0x128) = v4;
            v59 = v5;
        }
    }
    uint64_t v61 = v59 + 0xd8;
    *(uint8_t*)(v59 + 0x1a8) = *(uint8_t*)v61;
    if (*(uint8_t*)v61 == 0) {
        int64_t v62 = time_Time_Sub(/* unknown arguments */);
        v63 = (unknown_rdx_79e520 & 0xffffffffffffff00) | (v62 > 0x3b9aca00);
        v59 = *(uint64_t*)v15;
        v7 = *(uint64_t*)v16;
        v8 = *(uint64_t*)v17;
        v4 = *(uint64_t*)v14;
        v6 = (uint128_t)*(uint64_t*)v13;
    } else {
        v63 = 0;
    }
    if (v63 != 0 && *(uint32_t*)(v59 + 0x50) != 0) {
        *(uint64_t*)(v59 + 0x118) = v8;
        *(uint64_t*)(v59 + 0x120) = v7;
        if (g_193bc50 != 0) {
            v59 = runtime_gcWriteBarrierSI(/* unknown arguments */);
            v6 = (uint128_t)*(uint64_t*)v13;
        } else {
            *(uint64_t*)(v59 + 0x128) = v4;
        }
        uint64_t v64 = *(uint64_t*)v59;
        if (v64 != 0) {
            tx2_internal_miniclient___Session__SendMove(v64, 0) /* arguments inferred */;
            v59 = *(uint64_t*)v15;
            v6 = (uint128_t)*(uint64_t*)v13;
        }
    }
    *(uint64_t*)v11 = g_aa9838;
    uint128_t v65 = __x86_float_bits64_multiply__xmm2(mxcsr=v9, xmm2=(uint128_t)g_aa9ac8, src=(uint64_t)v6);
    uint64_t v66 = v1 - 0xd0;
    *(uint64_t*)v66 = v65;
    uint64_t v67 = v1 - 0x108;
    *(uint64_t*)v67 = v65;
    math_archMin(v59) /* arguments inferred */;
    struct s_79dd60_8 *v68 = (struct s_79dd60_8 *)*(uint64_t*)v15;
    uint128_t v69 = (uint128_t)v68->field_b8;
    uint128_t v70 = __x86_float_bits64_subtract__xmm0(mxcsr=v9, xmm0=(uint128_t)v68->field_a0, src=(uint64_t)v69);
    uint128_t v71 = __x86_float_bits64_multiply__xmm0(mxcsr=v9, xmm0=v70, src=*(uint64_t*)(v11 + 0x10));
    uint128_t v72 = __x86_float_bits64_add__xmm1(mxcsr=v9, xmm1=v69, src=(uint64_t)v71);
    v68->field_b8 = v72;
    *(uint64_t*)v11 = g_aa9838;
    *(uint64_t*)v67 = *(uint64_t*)v66;
    math_archMin(v68) /* arguments inferred */;
    uint64_t *v73 = *(uint64_t **)v15;
    uint64_t *v74 = v73 + 0x19 /* 0xc8 bytes */;
    uint128_t v75 = (uint128_t)*v74;
    uint128_t v76 = __x86_float_bits64_subtract__xmm0(mxcsr=v9, xmm0=(uint128_t)v73[0x16], src=(uint64_t)v75);
    uint128_t v77 = __x86_float_bits64_multiply__xmm0(mxcsr=v9, xmm0=v76, src=*(uint64_t*)(v11 + 0x10));
    uint128_t v78 = __x86_float_bits64_add__xmm1(mxcsr=v9, xmm1=v75, src=(uint64_t)v77);
    *v74 = v78;
    uint64_t v79 = v73[0x4d];
    uint64_t *v80 = *(uint64_t **)(v73 + 0x4c /* 0x260 bytes */);
    uint64_t v81 = v73[0x4e];
    if (v79 == 0) return (uint64_t)v73;
    *(uint64_t*)v10 = v79;
    uint64_t v82 = 0;
    v73 = v80;
    uint64_t v83 = 0;
    while (true) {
        uint64_t v84 = v1 - 0xc0;
        *(uint64_t*)v84 = v81;
        uint64_t v85 = v1 - 0xc8;
        *(uint64_t*)v85 = v82;
        uint64_t v86 = v1 - 0x78;
        *(uint64_t*)v86 = (uint64_t)v73;
        uint64_t v87 = v1 - 0x98;
        *(uint64_t*)v87 = v83;
        uint64_t v88 = v1 - 0x60;
        *(uint64_t*)v88 = (uint64_t)v80;
        uint64_t v89 = v1 - 0x50;
        *(uint64_t*)v89 = *v80;
        uint64_t v90 = v1 - 0x48;
        *(uint128_t*)v90 = *(uint128_t*)(v80 + 1 /* 8 bytes */);
        uint64_t v91 = v1 - 0x38;
        *(uint128_t*)v91 = *(uint128_t*)(v80 + 3 /* 0x18 bytes */);
        uint64_t v92 = v1 - 0x28;
        *(uint128_t*)v92 = *(uint128_t*)(v80 + 5 /* 0x28 bytes */);
        uint64_t v93 = v1 - 0x18;
        *(uint128_t*)v93 = *(uint128_t*)(v80 + 7 /* 0x38 bytes */);
        uint64_t v94 = *(uint64_t*)(v1 - 0x20);
        uint64_t v95 = *(uint64_t*)(v1 - 0x10);
        uint64_t v97;
        uint64_t v98;
        uint64_t v99;
        uint64_t v100;
        int64_t v96 = time_Time_Sub(*(uint64_t*)v17, *(uint64_t*)v16, *(uint64_t*)v14, v94, *(uint64_t*)v93, v95, v94, *(uint64_t*)v93, v95, &r8=v97, &r9=v98, &r10=v99, &r11=v100) /* arguments inferred */;
        if (v96 >= 0x47868c00) {
            v73 = *(uint64_t **)v86;
            v81 = *(uint64_t*)v84;
            v82 = *(uint64_t*)v85;
        } else {
            v101 = *(uint64_t*)v85;
            v82 = v101 + 1;
            v81 = *(uint64_t*)v84;
            if (v81 < v82) {
                uint64_t v102;
                v73 = (uint64_t *)runtime_growslice(&g_7eb9a0, *(uint64_t*)v86, v101, v81, v82, /*?*/ v97, /*?*/ v98, /*?*/ v99, /*?*/ v100, &rbx=v102, &rcx=v81) /* arguments inferred */;
                v82 = v102 + 1;
                v101 = *(uint64_t*)v85;
            } else {
                v73 = *(uint64_t **)v86;
            }
            uint64_t *v103 = v73 + (v101 + v101 * 8);
            if (g_193bc50 != 0) {
                uint64_t v104 = v1 - 0x68;
                *(uint64_t*)v104 = (uint64_t)v73;
                uint64_t v105 = v1 - 0xa0;
                *(uint64_t*)v105 = v82;
                uint64_t v106 = v1 - 0xa8;
                *(uint64_t*)v106 = v81;
                runtime_typedmemmove(&g_7eb9a0, v103, v89) /* arguments inferred */;
                v73 = *(uint64_t **)v104;
                v82 = *(uint64_t*)v105;
                v81 = *(uint64_t*)v106;
            } else {
                *v103 = *(uint64_t*)v89;
                *(uint128_t*)(v103 + 1 /* 8 bytes */) = *(uint128_t*)v90;
                *(uint128_t*)(v103 + 3 /* 0x18 bytes */) = *(uint128_t*)v91;
                *(uint128_t*)(v103 + 5 /* 0x28 bytes */) = *(uint128_t*)v92;
                *(uint128_t*)(v103 + 7 /* 0x38 bytes */) = *(uint128_t*)v93;
            }
        }
        v83 = *(uint64_t*)v87 + 1;
        if ((int64_t)*(uint64_t*)v10 <= (int64_t)v83) break;
        v80 = (uint64_t *)(*(uint64_t*)v88 + 0x48);
    }
    uint64_t *v107 = *(uint64_t **)v15;
    v107[0x4d] = v82;
    v107[0x4e] = v81;
    if (g_193bc50 != 0) {
        runtime_gcWriteBarrier(v73) /* arguments inferred */;
        return (uint64_t)v73;
    }
    v107[0x4c] = (uint64_t)v73;
    return (uint64_t)v73;
}
