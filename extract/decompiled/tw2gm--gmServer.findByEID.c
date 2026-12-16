struct s_8b7720_1 {
    uint64_t field_0;
    struct s_8b7720_2 *field_8;
};
struct s_8b7720_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8b7720_3 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8b7720_4 {
    uint8_t pad_0[0x10];
    uint64_t field_10;
    uint64_t field_18;
};
// assumes: go_internal_amd64 at 19 calls with inferred arguments
uint64_t main___gmServer__findByEID(uint64_t rax) {
    extern uint32_t g_e0ff30;
    uint64_t v8, v22, v29, v30, v34, v44, v46, v47, v48, v49, v67, v68, v69;
    uint128_t v37;
    int64_t v32;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint128_t v4 = xmm0;
    uint64_t v5 = rax;
    uint128_t v6 = xmm15;
    uint64_t v7 = mxcsr;
    while (true) {
        v8 = v1 - 0x128;
        if (v8 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_8b7e82 + 8);
        v4 = (uint128_t)*(uint64_t*)(unknown_rsp_8b7e82 + 0x10);
        v1 = unknown_rsp_8b7e82;
        v2 = unknown_r14_8b7e82;
        v3 = unknown_rbp_8b7e82;
        v6 = unknown_xmm15_8b7e82;
        v7 = unknown_mxcsr_8b7e82;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v9 = v1 + 0x10;
    *(uint64_t*)v9 = v4;
    uint64_t v10 = v1 + 8;
    *(uint64_t*)v10 = v5;
    uint64_t v11 = v1 - 0xb0;
    *(uint128_t*)v11 = v6;
    uint64_t v12 = v1 - 0xa8;
    *(uint128_t*)v12 = v6;
    uint64_t v13 = v1 - 0x98;
    *(uint128_t*)v13 = v6;
    uint64_t v15;
    uint64_t v14 = main___gmServer__gather(v5, &g_9534b5, 0xf, &rbx=v15) /* arguments inferred */;
    uint64_t v16 = v1 - 0xe8;
    *(uint64_t*)v16 = v14;
    uint64_t v17 = v1 - 0x120;
    *(uint64_t*)v17 = v15;
    uint64_t v18 = 0;
    uint64_t v19 = 0;
    uint64_t v20 = 0;
    uint64_t v21 = 0;
    while (true) {
        v22 = v1 - 0x148;
        *(uint64_t*)v22 = v19;
        if ((int64_t)v15 <= (int64_t)v18) break;
        uint64_t v23 = *(uint64_t*)(v14 + v18 * 8);
        if (v23 != 0) {
            uint64_t v24 = v1 - 0x150;
            *(uint64_t*)v24 = v18;
            uint64_t v25 = v1 - 0x110;
            *(uint64_t*)v25 = v20;
            uint64_t v26 = v1 - 0x140;
            *(uint64_t*)v26 = v21;
            struct s_8b7720_1 *v27 = (struct s_8b7720_1 *)runtime_mapaccess1_faststr(&g_8fd7e0, v23, &g_94e46b, 7, v20) /* arguments inferred */;
            struct s_8b7720_2 *v28 = v27->field_8;
            if (v27->field_0 != (uint64_t)&g_8e84c0) {
                v29 = 0;
                v30 = 0;
            } else {
                v30 = v28->field_0;
                v29 = v28->field_8;
            }
            if (v29 != 0) {
                uint64_t v31 = v1 - 0x168;
                *(uint64_t*)v31 = v29;
                v32 = 0;
                while (true) {
                    *(uint64_t*)v8 = v32;
                    uint64_t v33 = v1 - 0x100;
                    *(uint64_t*)v33 = v30;
                    v34 = *(uint64_t*)(v30 + 8);
                    if (*(uint64_t*)v30 != (uint64_t)&g_8fd7e0) v34 = 0;
                    struct s_8b7720_3 *v35 = (struct s_8b7720_3 *)runtime_mapaccess1_faststr((uint64_t)&g_8fd7e0, v34, &g_94c4dd, 3, (uint64_t)&g_8e84c0, v34, (uint64_t)&g_8fd7e0, v30) /* arguments inferred */;
                    uint64_t *v36 = v35->field_8;
                    v37 = (v35->field_0 != (uint64_t)&g_8eab00) ? 0 : (uint128_t)*v36;
                    flags_t v38 = __x86_float_bits64_compare_unordered__flags(mxcsr=v7, xmm0=v37, src=(uint64_t)*(uint64_t*)v9);
                    if (!__x86_cond_ne(v38) && __x86_cond_np(v38)) {
                        struct s_8b7720_4 *v39 = (struct s_8b7720_4 *)*(uint64_t*)v10;
                        v18 = *(uint64_t*)v24;
                        if (v18 >= v39->field_18) {
                            runtime_panicIndex(v18) /* arguments inferred */;
                            __no_fallthrough(); /* inferred after call */
                        }
                        uint64_t v40 = v39->field_10 + (v18 + v18 * 4) * 8;
                        uint64_t v41 = v1 - 0x60;
                        *(uint64_t*)v41 = *(uint64_t*)v40;
                        uint64_t v42 = v1 - 0x58;
                        *(uint128_t*)v42 = *(uint128_t*)(v40 + 8);
                        uint64_t v43 = v1 - 0x48;
                        *(uint128_t*)v43 = *(uint128_t*)(v40 + 0x18);
                        v44 = *(uint64_t*)v22;
                        v19 = v44 + 1;
                        v21 = *(uint64_t*)v26;
                        if (v21 < v19) {
                            uint64_t v45;
                            v20 = runtime_growslice(&g_91d4c0, *(uint64_t*)v25, v44, v21, v19, &rbx=v45, &rcx=v21) /* arguments inferred */;
                            v19 = v45 + 1;
                            v18 = *(uint64_t*)v24;
                            v44 = *(uint64_t*)v22;
                            v46 = v20 + (v44 + v44 * 4) * 8;
                            if (g_e0ff30 != 0) {
                                v47 = v1 - 0x108;
                                *(uint64_t*)v47 = v20;
                                v48 = v1 - 0x130;
                                *(uint64_t*)v48 = v19;
                                v49 = v1 - 0x138;
                                *(uint64_t*)v49 = v21;
                                runtime_typedmemmove(&g_91d4c0, v46, v41) /* arguments inferred */;
                                v18 = *(uint64_t*)v24;
                                v20 = *(uint64_t*)v47;
                                v21 = *(uint64_t*)v49;
                                v19 = *(uint64_t*)v48;
                            } else {
                                *(uint64_t*)v46 = *(uint64_t*)v41;
                                *(uint128_t*)(v46 + 8) = *(uint128_t*)v42;
                                *(uint128_t*)(v46 + 0x18) = *(uint128_t*)v43;
                            }
                            break;
                        }
                        v20 = *(uint64_t*)v25;
                        v46 = v20 + (v44 + v44 * 4) * 8;
                        if (g_e0ff30 != 0) {
                            v47 = v1 - 0x108;
                            *(uint64_t*)v47 = v20;
                            v48 = v1 - 0x130;
                            *(uint64_t*)v48 = v19;
                            v49 = v1 - 0x138;
                            *(uint64_t*)v49 = v21;
                            runtime_typedmemmove(&g_91d4c0, v46, v41) /* arguments inferred */;
                            v18 = *(uint64_t*)v24;
                            v20 = *(uint64_t*)v47;
                            v21 = *(uint64_t*)v49;
                            v19 = *(uint64_t*)v48;
                        } else {
                            *(uint64_t*)v46 = *(uint64_t*)v41;
                            *(uint128_t*)(v46 + 8) = *(uint128_t*)v42;
                            *(uint128_t*)(v46 + 0x18) = *(uint128_t*)v43;
                        }
                        break;
                    }
                    v32 = *(uint64_t*)v8 + 1;
                    if ((int64_t)*(uint64_t*)v31 <= v32) {
                        v18 = *(uint64_t*)v24;
                        v21 = *(uint64_t*)v26;
                        v19 = *(uint64_t*)v22;
                        v20 = *(uint64_t*)v25;
                        break;
                    }
                    v30 = *(uint64_t*)v33 + 0x10;
                }
            } else {
                v18 = *(uint64_t*)v24;
                v21 = *(uint64_t*)v26;
                v19 = *(uint64_t*)v22;
                v20 = *(uint64_t*)v25;
            }
            v14 = *(uint64_t*)v16;
            v15 = *(uint64_t*)v17;
        }
        v18 = v18 + 1;
    }
    if (v19 == 0) {
        uint64_t v50 = v1 - 0xe0;
        *(uint128_t*)v50 = unknown_xmm15_8b7781;
        uint64_t v51 = __x86_float_bits64_integer_bits64_to_signed_truncate__rax(mxcsr=v7, src=(uint64_t)*(uint64_t*)v9);
        uint64_t v52 = runtime_convT64(v51) /* arguments inferred */;
        *(uint64_t*)v50 = (uint64_t)&g_8eba80;
        *(uint64_t*)(v1 - 0xd8) = v52;
        fmt_Errorf(&g_971c29, 0x44, v50, 1, 1) /* arguments inferred */;
        *(uint128_t*)v11 = unknown_xmm15_8b7ab8;
        *(uint128_t*)v12 = unknown_xmm15_8b7ab8;
        *(uint128_t*)v13 = unknown_xmm15_8b7ab8;
        return *(uint32_t*)v11;
    }
    if (v19 == 1) {
        *(uint64_t*)v11 = *(uint64_t*)v20;
        *(uint128_t*)v12 = *(uint128_t*)(v20 + 8);
        *(uint128_t*)v13 = *(uint128_t*)(v20 + 0x18);
        return *(uint32_t*)v11;
    }
    uint64_t v53 = 0;
    uint64_t v54 = 0;
    uint64_t v55 = 0;
    uint64_t v56 = 0;
    while (true) {
        *(uint64_t*)v17 = v53;
        uint64_t v57 = v1 - 0xf0;
        *(uint64_t*)v57 = v20;
        uint64_t v58 = v1 - 0x118;
        *(uint64_t*)v58 = v56;
        uint64_t v59 = v1 - 0x160;
        *(uint64_t*)v59 = v55;
        uint64_t v60 = v1 - 0x158;
        *(uint64_t*)v60 = v54;
        uint64_t v61 = v1 - 0x88;
        *(uint64_t*)v61 = *(uint64_t*)v20;
        uint64_t v62 = v1 - 0x80;
        *(uint128_t*)v62 = *(uint128_t*)(v20 + 8);
        *(uint128_t*)(v1 - 0x70) = *(uint128_t*)(v20 + 0x18);
        uint64_t v63 = v1 - 0xd0;
        *(uint128_t*)v63 = unknown_xmm15_8b7781;
        uint64_t v64 = v1 - 0xc0;
        *(uint128_t*)v64 = unknown_xmm15_8b7781;
        uint64_t v65 = runtime_convT32(*(uint32_t*)v61) /* arguments inferred */;
        *(uint64_t*)v63 = (uint64_t)&g_8ec4c0;
        *(uint64_t*)(v1 - 0xc8) = v65;
        uint64_t v66 = runtime_convTstring(*(uint64_t*)v62, *(uint64_t*)(v1 - 0x78), (uint64_t)&g_8ec4c0) /* arguments inferred */;
        *(uint64_t*)v64 = (uint64_t)&g_8ec380;
        *(uint64_t*)(v1 - 0xb8) = v66;
        v67 = fmt_Sprintf(&g_94f86f, 9, v63, 2, 2, &rbx=v68) /* arguments inferred */;
        v69 = *(uint64_t*)v59;
        v55 = v69 + 1;
        v54 = *(uint64_t*)v60;
        if (v54 < v55) {
            uint64_t v70 = v1 - 0xf8;
            *(uint64_t*)v70 = v67;
            *(uint64_t*)v8 = v68;
            uint64_t v71;
            v56 = runtime_growslice(&g_8ec380, *(uint64_t*)v58, v69, v54, v55, &rbx=v71, &rcx=v54) /* arguments inferred */;
            v55 = v71 + 1;
            v68 = *(uint64_t*)v8;
            v67 = *(uint64_t*)v70;
            v69 = *(uint64_t*)v59;
        } else {
            v56 = *(uint64_t*)v58;
        }
        uint64_t v72 = v56 + (v69 << 4);
        *(uint64_t*)(v72 + 8) = v68;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrier(v67) /* arguments inferred */;
        } else {
            *(uint64_t*)v72 = v67;
        }
        v53 = *(uint64_t*)v17 + 1;
        if ((int64_t)*(uint64_t*)v22 <= (int64_t)v53) break;
        v20 = *(uint64_t*)v57 + 0x28;
    }
    uint64_t v74;
    uint64_t v73 = strings_Join(v56, v55, &rbx=v74) /* arguments inferred */;
    uint64_t v75 = v1 - 0xf8;
    *(uint64_t*)v75 = v73;
    *(uint64_t*)v17 = v74;
    uint64_t v76 = v1 - 0x38;
    *(uint128_t*)v76 = unknown_xmm15_8b7cab;
    uint64_t v77 = v1 - 0x28;
    *(uint128_t*)v77 = unknown_xmm15_8b7cab;
    uint64_t v78 = v1 - 0x18;
    *(uint128_t*)v78 = unknown_xmm15_8b7cab;
    uint64_t v79 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v7, src=(uint64_t)*(uint64_t*)v9);
    uint64_t v80 = runtime_convT64(v79) /* arguments inferred */;
    *(uint64_t*)v76 = (uint64_t)&g_8eba80;
    *(uint64_t*)(v1 - 0x30) = v80;
    uint64_t v81 = runtime_convT64(*(uint64_t*)v22) /* arguments inferred */;
    *(uint64_t*)v77 = (uint64_t)&g_8eba80;
    *(uint64_t*)(v1 - 0x20) = v81;
    uint64_t v82 = runtime_convTstring(*(uint64_t*)v75, *(uint64_t*)v17) /* arguments inferred */;
    *(uint64_t*)v78 = (uint64_t)&g_8ec380;
    *(uint64_t*)(v1 - 0x10) = v82;
    fmt_Errorf(&g_971f27, 0x47, v76, 3, 3) /* arguments inferred */;
    *(uint128_t*)v11 = unknown_xmm15_8b7d71;
    *(uint128_t*)v12 = unknown_xmm15_8b7d71;
    *(uint128_t*)v13 = unknown_xmm15_8b7d71;
    return *(uint32_t*)v11;
}
