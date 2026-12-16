struct s_77cd20_1 {
    uint8_t pad_0[0x20];
    uint64_t field_20;
    uint64_t field_28;
};
struct s_77cd20_2 {
    uint32_t field_0;
    uint16_t field_4;
};
struct s_77cd20_3 {
    uint64_t field_0;
    uint8_t pad_8[0x220];
    uint64_t field_228;
};
struct s_77cd20_4 {
    uint8_t pad_0[0x98];
    uint64_t field_98;
    uint8_t pad_a0[0x1da];
    uint8_t field_27a;
};
struct s_77cd20_5 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
struct s_77cd20_6 {
    uint8_t pad_0[0x1f8];
    uint64_t field_1f8;
    uint64_t field_200;
};
// assumes: go_internal_amd64 at 41 calls with inferred arguments
uint64_t main___app__onHit(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint32_t g_193bc50;
    extern uint64_t g_18e3e50, g_18dae18, g_18dae10, g_18dad58, g_18dad50;
    uint64_t v8, v17, v49, v50, v56, v58, v68, v69, v71;
    flags_t v55, v67;
    struct s_77cd20_3 *v38;
    uint64_t *v43;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rcx;
    uint64_t v5 = rbx;
    uint64_t v6 = rax;
    uint64_t v7 = mxcsr;
    while (true) {
        v8 = v1 - 0xd0;
        if (v8 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v6;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v6 = *(uint64_t*)(unknown_rsp_77d7d6 + 8);
        v5 = *(uint64_t*)(unknown_rsp_77d7d6 + 0x10);
        v4 = *(uint64_t*)(unknown_rsp_77d7d6 + 0x18);
        v1 = unknown_rsp_77d7d6;
        v2 = unknown_r14_77d7d6;
        v3 = unknown_rbp_77d7d6;
        v7 = unknown_mxcsr_77d7d6;
    }
    uint64_t v9 = v1 - 8;
    *(uint64_t*)v9 = v3;
    uint64_t v10 = v1 + 0x18;
    *(uint64_t*)v10 = v4;
    uint64_t v11 = v1 + 0x10;
    *(uint64_t*)v11 = v5;
    uint64_t v12 = v1 + 8;
    *(uint64_t*)v12 = v6;
    if ((int64_t)v4 > 4) {
        if (v4 != 5) {
            if (v4 != 6) {
                if (v4 == 7 && *(uint32_t*)v5 == 0x6f6c6572 && *(uint16_t*)(v5 + 4) == 0x6967 && *(uint8_t*)(v5 + 6) == 0x6e) {
                    uint64_t *v13 = *(uint64_t **)v6;
                    v13[5] = 5;
                    if (g_193bc50 != 0) {
                        v6 = runtime_gcWriteBarrierDX(v6, v5, v4, v13 + 4 /* 0x20 bytes */, &rbx=v5, &rcx=v4) /* arguments inferred */;
                    } else {
                        v13[4] = (uint64_t)&g_7fbb25;
                    }
                    uint64_t *v14 = *(uint64_t **)v6;
                    v14[9] = 0;
                    if (g_193bc50 != 0) {
                        v6 = runtime_gcWriteBarrierDX(v6, &rbx=v5, &rcx=v4) /* arguments inferred */;
                    } else {
                        v14[8] = 0;
                    }
                }
            } else if (*(uint32_t*)v5 == 0x61657263) {
                if (*(uint16_t*)(v5 + 4) == 0x6574) {
                    main___app__doCreate(v6, v5, v4) /* arguments inferred */;
                    v6 = *(uint64_t*)v12;
                    v4 = *(uint64_t*)v10;
                    v5 = *(uint64_t*)v11;
                }
            }
        } else {
            if (*(uint32_t*)v5 != 0x65746e65 || *(uint8_t*)(v5 + 4) != 0x72) {
                if (*(uint32_t*)v5 == 0x69676f6c && *(uint8_t*)(v5 + 4) == 0x6e) {
                    main___app__doLogin(v6, 0, v4) /* arguments inferred */;
                    v6 = *(uint64_t*)v12;
                    v4 = *(uint64_t*)v10;
                    v5 = *(uint64_t*)v11;
                }
            } else {
                struct s_77cd20_6 *v15 = (struct s_77cd20_6 *)*(uint64_t*)v6;
                if (v15->field_200 == 0) {
                    return main___app__noteOn(v6, &g_811fdf, 0x1e) /* arguments inferred */;
                }
                uint64_t v16 = v6 + 0x228;
                if (*(uint64_t*)v16 != 0) {
                    tx2_internal_miniclient___Session__SendSelect(*(uint64_t*)v16, v15->field_1f8, v15->field_200) /* arguments inferred */;
                    v6 = *(uint64_t*)v12;
                    v4 = *(uint64_t*)v10;
                    v5 = *(uint64_t*)v11;
                }
            }
        }
    } else if (v4 != 3) {
        if (v4 == 4) {
            v17 = runtime_cmpstring(v5, v4, &g_7fb4e9, 4) /* arguments inferred */;
            if ((int64_t)v17 > 0) {
                v5 = *(uint64_t*)v11;
                if (*(uint32_t*)v5 != 0x746e7568) {
                    if (*(uint32_t*)v5 == 0x74697571) {
                        uint64_t v18 = runtime_newobject(&g_7c4960) /* arguments inferred */;
                        syscall___LazyProc__Call(g_18e3e50, v18, 1, 1) /* arguments inferred */;
                        v6 = *(uint64_t*)v12;
                        v4 = *(uint64_t*)v10;
                        v5 = *(uint64_t*)v11;
                    } else if (*(uint32_t*)v5 == 0x74696177) {
                        uint64_t *v19 = *(uint64_t **)v12;
                        uint8_t *v20 = *(uint8_t **)v19;
                        v20[0x278] = 0;
                        main___game__logf(*v19, &g_8150ce, 0x27, 0x8d6420, v20) /* arguments inferred */;
                        v6 = *(uint64_t*)v12;
                        v4 = *(uint64_t*)v10;
                        v5 = *(uint64_t*)v11;
                    } else {
                        v6 = *(uint64_t*)v12;
                        v4 = *(uint64_t*)v10;
                    }
                } else {
                    v6 = *(uint64_t*)v12;
                    struct s_77cd20_4 *v21 = (struct s_77cd20_4 *)*(uint64_t*)v6;
                    uint64_t v22 = v21->field_98;
                    if (v22 == 0xe) {
                        main___game__nearestStone(v21) /* arguments inferred */;
                        uint128_t v23 = __result_xmm0();
                        uint128_t v24 = __result_xmm1();
                        uint128_t v25 = __result_xmm2();
                        uint64_t v26 = v1 - 0xf8;
                        *(uint64_t*)v26 = v23;
                        uint64_t v27 = v1 - 0x100;
                        *(uint64_t*)v27 = v24;
                        uint64_t v28 = v1 - 0x108;
                        *(uint64_t*)v28 = v25;
                        struct s_77cd20_5 *v29 = (struct s_77cd20_5 *)runtime_newobject(&g_7ddac0) /* arguments inferred */;
                        v29->field_0 = *(uint64_t*)v26;
                        v29->field_8 = 0;
                        v29->field_10 = *(uint64_t*)v27;
                        uint64_t *v30 = *(uint64_t **)v12;
                        uint64_t v31 = *v30;
                        if (g_193bc50 != 0) {
                            runtime_gcWriteBarrier(v29) /* arguments inferred */;
                        } else {
                            *(uint64_t*)(v31 + 0xf8) = (uint64_t)v29;
                        }
                        uint64_t v32 = __x86_float_bits64_integer_bits64_to_signed_truncate__rax(mxcsr=v7, src=(uint64_t)*(uint64_t*)v28);
                        uint64_t v33 = strconv_FormatInt(v32, 0xa, v30) /* arguments inferred */;
                        uint64_t v34 = v1 - 0xa0;
                        *(uint64_t*)v34 = *(uint64_t*)(*(uint64_t*)v12);
                        uint64_t v35 = runtime_concatstring3(0, &g_80a0ca, 0x15, v33) /* arguments inferred */;
                        return main___game__logf(*(uint64_t*)v34, v35) /* arguments inferred */;
                    }
                    if (v22 == 1) {
                        v21->field_27a = 1;
                        *(uint32_t*)(*(uint64_t*)v6 + 0xf0) = 0;
                        uint64_t v36 = v1 - 0xa0;
                        *(uint64_t*)v36 = *(uint64_t*)v6;
                        uint64_t v37 = runtime_concatstring3(0, &g_7ffca8, 0xc, &g_7fe099, 9, &g_810fc3, 0x1d, v6, v22) /* arguments inferred */;
                        main___game__logf(*(uint64_t*)v36, v37) /* arguments inferred */;
                        v5 = *(uint64_t*)v11;
                        v6 = *(uint64_t*)v12;
                    }
                    v4 = *(uint64_t*)v10;
                }
            } else {
                v5 = *(uint64_t*)v11;
                if (*(uint32_t*)v5 != 0x6b636162) {
                    if (*(uint32_t*)v5 != 0x6c6c6568) {
                        v6 = *(uint64_t*)v12;
                        v4 = *(uint64_t*)v10;
                    } else {
                        v38 = (struct s_77cd20_3 *)*(uint64_t*)v12;
                        *(uint8_t*)(v38->field_0 + 0x278) = 0;
                        uint64_t v39 = v38->field_228;
                        if (v39 != 0) {
                            tx2_internal_miniclient___Session__SendGoToHell(v39) /* arguments inferred */;
                            v38 = (struct s_77cd20_3 *)*(uint64_t*)v12;
                        }
                        main___game__logf(v38->field_0, &g_81441c, 0x24, 0xb44a30, v38) /* arguments inferred */;
                        v6 = *(uint64_t*)v12;
                        v4 = *(uint64_t*)v10;
                        v5 = *(uint64_t*)v11;
                    }
                } else {
                    v6 = *(uint64_t*)v12;
                    struct s_77cd20_1 *v40 = (struct s_77cd20_1 *)*(uint64_t*)v6;
                    struct s_77cd20_2 *v41 = (struct s_77cd20_2 *)v40->field_20;
                    if (v40->field_28 == 6 && v41->field_0 == 0x61657263 && v41->field_4 == 0x6574) {
                        v40->field_28 = 8;
                        if (g_193bc50 != 0) {
                            runtime_gcWriteBarrier(&g_7fd47e) /* arguments inferred */;
                        } else {
                            v40->field_20 = (uint64_t)&g_7fd47e;
                        }
                        uint64_t *v42 = *(uint64_t **)v6;
                        v42[9] = 0;
                        if (g_193bc50 != 0) {
                            runtime_gcWriteBarrier(0) /* arguments inferred */;
                        } else {
                            v42[8] = 0;
                        }
                        v43 = *(uint64_t **)v6;
                        v43[0x45] = 0;
                        if (g_193bc50 != 0) {
                            runtime_gcWriteBarrier(0) /* arguments inferred */;
                            return 0;
                        }
                        v43[0x44] = 0;
                        return (uint64_t)v43;
                    }
                    v40->field_28 = 5;
                    if (g_193bc50 != 0) {
                        v17 = runtime_gcWriteBarrierR8(v17, &rcx=v6) /* arguments inferred */;
                        v5 = unknown_rdx_77cee0;
                    } else {
                        v40->field_20 = (uint64_t)&g_7fbb25;
                    }
                    uint64_t *v44 = *(uint64_t **)v6;
                    v44[0x40] = 0;
                    if (g_193bc50 != 0) {
                        v17 = runtime_gcWriteBarrierR8(v17, &rcx=v6) /* arguments inferred */;
                        v5 = unknown_rdx_77cf13;
                    } else {
                        v44[0x3f] = 0;
                    }
                    uint64_t *v45 = *(uint64_t **)v6;
                    v45[9] = 0;
                    if (g_193bc50 != 0) {
                        v17 = runtime_gcWriteBarrierR8(v17, &rcx=v6) /* arguments inferred */;
                        v5 = unknown_rdx_77cf40;
                    } else {
                        v45[8] = 0;
                    }
                    *(uint128_t*)(v6 + 0xf8) = unknown_xmm15_77cdc9;
                    if (g_193bc50 != 0) {
                        runtime_gcWriteBarrierR8(v17, &rcx=v6) /* arguments inferred */;
                        v5 = unknown_rdx_77cf6d;
                    } else {
                        *(uint64_t*)(v6 + 0x108) = 0;
                    }
                    v4 = *(uint64_t*)v10;
                }
            }
        }
    } else if (*(uint16_t*)v5 == 0x6572) {
        if (*(uint8_t*)(v5 + 2) == 0x67) {
            main___app__doLogin(v6, 1, v4) /* arguments inferred */;
            v6 = *(uint64_t*)v12;
            v4 = *(uint64_t*)v10;
            v5 = *(uint64_t*)v11;
        }
    }
    if ((int64_t)v4 > 6 && *(uint32_t*)v5 == 0x72616863 && *(uint8_t*)(v5 + 4) == 0x3a) {
        uint64_t *v46 = *(uint64_t **)v6;
        v46[0x40] = v4 - 5;
        uint64_t v47 = v5 + 5;
        if (g_193bc50 != 0) {
            v6 = runtime_gcWriteBarrierR8(/* unknown arguments */&rbx=v5, &rcx=v4);
        } else {
            v46[0x3f] = v47;
        }
        uint64_t *v48 = *(uint64_t **)v6;
        v48[9] = 0;
        if (g_193bc50 != 0) {
            v6 = runtime_gcWriteBarrierDX(/* unknown arguments */&rbx=v5, &rcx=v4);
        } else {
            v48[8] = 0;
        }
    }
    if ((int64_t)v4 <= 8 || *(uint64_t*)v5 != 0x3a7261686377656e) {
        v49 = v5;
        v50 = v6;
    } else {
        uint64_t *v51 = *(uint64_t **)v6;
        v51[5] = 6;
        if (g_193bc50 != 0) {
            v6 = runtime_gcWriteBarrierDX(/* unknown arguments */&rbx=v5, &rcx=v4);
        } else {
            v51[4] = (uint64_t)&g_7fc186;
        }
        uint64_t *v52 = *(uint64_t **)v6;
        v52[9] = 0;
        if (g_193bc50 != 0) {
            v50 = runtime_gcWriteBarrierDX(/* unknown arguments */&rbx=v5, &rcx=v4);
        } else {
            v52[8] = 0;
            v50 = v6;
        }
        uint64_t *v53 = *(uint64_t **)v50;
        v53[0x45] = 0;
        if (g_193bc50 != 0) {
            v50 = runtime_gcWriteBarrierDX(/* unknown arguments */&rbx=v5, &rcx=v4);
        } else {
            v53[0x44] = 0;
        }
        uint64_t *v54 = (uint64_t *)(*(uint64_t*)v50 + 0x1f0);
        if (*v54 - 1 > 2) *v54 = 1;
        v49 = v5;
    }
    if ((int64_t)v4 <= 5) {
        v55 = __flags_x86_subtract_subtract64(v4, 6);
    } else if (*(uint32_t*)v49 != 0x3a626f6a) {
        v55 = __flags_x86_subtract_subtract64(v4, 6);
    } else {
        v56 = g_18dae10;
        if (g_18dae18 == 0) {
            v55 = __flags_x86_subtract_subtract64(v4, 6);
        } else {
            uint64_t v57 = v1 - 0x110;
            *(uint64_t*)v57 = g_18dae18;
            v58 = 0;
            while (true) {
                uint64_t v59 = v1 - 0x118;
                *(uint64_t*)v59 = v58;
                uint64_t v60 = v1 - 0xb0;
                *(uint64_t*)v60 = v56;
                uint64_t v61 = v1 - 0x70;
                *(uint64_t*)v61 = *(uint64_t*)v56;
                uint64_t v62 = v1 - 0x160;
                *(uint64_t*)v62 = v9;
                sub_462e4c(v50) /* arguments inferred */;
                v9 = *(uint64_t*)v62;
                uint64_t v63;
                uint64_t v64 = strconv_FormatInt(*(uint64_t*)v61, 0xa, *(uint64_t*)v61, &rbx=v63) /* arguments inferred */;
                uint64_t v65;
                uint64_t v66;
                v50 = runtime_concatstring2(v8, &g_7fb521, 4, v64, /*?*/ v63, &rbx=v65, &rdi=v66) /* arguments inferred */;
                v4 = *(uint64_t*)v10;
                if (v65 == v4) {
                    v50 = runtime_memequal(v50, *(uint64_t*)v11, /*?*/ v65, /*?*/ v66) /* arguments inferred */;
                    if ((uint8_t)v50 == 0) {
                        v4 = *(uint64_t*)v10;
                    } else {
                        *(uint64_t*)(*(uint64_t*)(*(uint64_t*)v12) + 0x1e8) = *(uint64_t*)v61;
                        v4 = *(uint64_t*)v10;
                    }
                }
                v58 = *(uint64_t*)v59 + 1;
                if ((int64_t)*(uint64_t*)v57 <= (int64_t)v58) break;
                v56 = *(uint64_t*)v60 + 0x68;
            }
            v50 = *(uint64_t*)v12;
            v49 = *(uint64_t*)v11;
            v55 = __flags_x86_subtract_subtract64(v4, 6);
        }
    }
    if (__x86_cond_le(v55)) {
        v67 = __flags_x86_subtract_subtract64(v4, 4);
        v68 = v4;
    } else if (*(uint32_t*)v49 != 0x74726962) {
        v67 = __flags_x86_subtract_subtract64(v4, 4);
        v68 = v4;
    } else if (*(uint16_t*)(v49 + 4) != 0x3a68) {
        v67 = __flags_x86_subtract_subtract64(v4, 4);
        v68 = v4;
    } else {
        v69 = g_18dad50;
        if (g_18dad58 == 0) {
            v67 = __flags_x86_subtract_subtract64(v4, 4);
            v68 = v4;
        } else {
            uint64_t v70 = v1 - 0x110;
            *(uint64_t*)v70 = g_18dad58;
            v71 = 0;
            while (true) {
                uint64_t v72 = v1 - 0x118;
                *(uint64_t*)v72 = v71;
                uint64_t v73 = v1 - 0xa8;
                *(uint64_t*)v73 = v69;
                uint64_t v74 = *(uint64_t*)v69;
                uint64_t v75 = v1 - 0x98;
                *(uint64_t*)v75 = v74;
                *(uint128_t*)(v1 - 0x90) = *(uint128_t*)(v69 + 8);
                *(uint128_t*)(v1 - 0x80) = *(uint128_t*)(v69 + 0x18);
                uint64_t v76;
                uint64_t v77 = strconv_FormatInt(*(uint64_t*)v75, 0xa, v74, v71, v69, &rbx=v76) /* arguments inferred */;
                uint64_t v78;
                uint64_t v80;
                uint64_t v79 = runtime_concatstring2(v1 - 0xf0, &g_7fc144, 6, v77, /*?*/ v76, &rbx=v78, &rdi=v80) /* arguments inferred */;
                v68 = *(uint64_t*)v10;
                if (v78 == v68) {
                    if ((uint8_t)runtime_memequal(v79, *(uint64_t*)v11, /*?*/ v78, /*?*/ v80) /* arguments inferred */ == 0) {
                        v68 = *(uint64_t*)v10;
                    } else {
                        *(uint64_t*)(*(uint64_t*)(*(uint64_t*)v12) + 0x1f0) = *(uint64_t*)v75;
                        v68 = *(uint64_t*)v10;
                    }
                }
                v71 = *(uint64_t*)v72 + 1;
                if ((int64_t)*(uint64_t*)v70 <= (int64_t)v71) break;
                v69 = *(uint64_t*)v73 + 0x28;
            }
            v50 = *(uint64_t*)v12;
            v49 = *(uint64_t*)v11;
            v67 = __flags_x86_subtract_subtract64(v68, 4);
        }
    }
    if (!__x86_cond_ne(v67)) {
        if (*(uint32_t*)v49 != 0x30786573) {
            v67 = __flags_x86_subtract_subtract64(v68, 4);
        } else {
            *(uint64_t*)(v50 + 0x128) = 0;
            v67 = __flags_x86_subtract_subtract64(v68, 4);
        }
    }
    if (__x86_cond_ne(v67) || *(uint32_t*)v49 != 0x31786573) return v50;
    *(uint64_t*)(v50 + 0x128) = 1;
    return v50;
}
