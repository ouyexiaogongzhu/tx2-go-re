struct s_7a7ca0_1 {
    uint64_t field_0;
    uint8_t pad_8[0x28];
    uint64_t field_30;
    uint8_t pad_38[8];
    uint64_t field_40;
    uint8_t pad_48[0x78];
    uint64_t field_c0;
    uint64_t field_c8;
    uint64_t field_d0;
    uint64_t field_d8;
    uint64_t field_e0;
    uint64_t field_e8;
};
// assumes: go_internal_amd64 at 16 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main___app__drawCharStage(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8, uint64_t r9) {
    extern uint64_t g_aa9da8, g_aa9fc8, g_18dae18, g_aa9988, g_18e3d20, g_aaa180, g_aa9838, g_aa9a58;
    extern uint64_t *g_18dae10;
    uint8_t v62;
    uint64_t v14, v35, v53, v54, v57, v65, v86;
    uint128_t v42;
    uint64_t *v56;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint128_t v5 = xmm0;
    uint128_t v6 = xmm1;
    uint64_t v7 = rbx;
    uint64_t v8 = rcx;
    uint64_t v9 = rdi;
    uint64_t v10 = rsi;
    uint64_t v11 = r8;
    uint64_t v12 = r9;
    uint64_t v13 = mxcsr;
    while (true) {
        v14 = v1 - 0x1a0;
        if (v14 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v7;
        *(uint64_t*)(v1 + 0x18) = v8;
        *(uint64_t*)(v1 + 0x20) = v9;
        *(uint64_t*)(v1 + 0x28) = v10;
        *(uint64_t*)(v1 + 0x30) = v11;
        *(uint64_t*)(v1 + 0x38) = v12;
        *(uint64_t*)(v1 + 0x40) = v5;
        *(uint64_t*)(v1 + 0x48) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_7a84b4 + 8);
        v7 = *(uint64_t*)(unknown_rsp_7a84b4 + 0x10);
        v8 = *(uint64_t*)(unknown_rsp_7a84b4 + 0x18);
        v9 = *(uint64_t*)(unknown_rsp_7a84b4 + 0x20);
        v10 = *(uint64_t*)(unknown_rsp_7a84b4 + 0x28);
        v11 = *(uint64_t*)(unknown_rsp_7a84b4 + 0x30);
        v12 = *(uint64_t*)(unknown_rsp_7a84b4 + 0x38);
        v5 = (uint128_t)*(uint64_t*)(unknown_rsp_7a84b4 + 0x40);
        v6 = (uint128_t)*(uint64_t*)(unknown_rsp_7a84b4 + 0x48);
        v1 = unknown_rsp_7a84b4;
        v2 = unknown_r14_7a84b4;
        v3 = unknown_rbp_7a84b4;
        v13 = unknown_mxcsr_7a84b4;
    }
    uint64_t v15 = v1 - 0x220;
    uint64_t v16 = v1 - 8;
    *(uint64_t*)v16 = v3;
    uint64_t v17 = v1 + 8;
    *(uint64_t*)v17 = v4;
    *(uint64_t*)(v1 - 0x180) = v5;
    uint64_t v18 = v1 + 0x48;
    *(uint64_t*)v18 = v6;
    uint64_t v19 = v1 + 0x10;
    *(uint64_t*)v19 = v7;
    uint64_t v20 = v1 + 0x18;
    *(uint64_t*)v20 = v8;
    uint64_t v21 = v1 + 0x20;
    *(uint64_t*)v21 = v9;
    uint64_t v22 = v1 + 0x28;
    *(uint64_t*)v22 = v10;
    uint64_t v23 = v1 + 0x30;
    *(uint64_t*)v23 = v11;
    *(uint64_t*)(v1 + 0x38) = v12;
    uint64_t v24 = *(uint64_t*)(v4 + 0x30);
    uint128_t v25 = __x86_float_bits64_subtract__xmm1(mxcsr=v13, xmm1=v6, src=(uint64_t)g_aa9da8);
    uint64_t v26 = v1 - 0x188;
    *(uint64_t*)v26 = v25;
    uint64_t v27;
    uint64_t v28;
    uint64_t v29;
    uint64_t v30;
    main___canvas__inkBlot(v24, 0xfcf8ef, v24, v9, v10, v11, v12, &rdi=v27, &rsi=v28, &r8=v29, &r9=v30) /* arguments inferred */;
    uint64_t *v31 = *(uint64_t **)v17;
    main___canvas__inkBlot(v31[6], 0x6d746e, v31, /*?*/ v27, /*?*/ v28, /*?*/ v29, /*?*/ v30) /* arguments inferred */;
    struct s_7a7ca0_1 *v32 = (struct s_7a7ca0_1 *)*(uint64_t*)v17;
    uint64_t v33 = v32->field_e0;
    uint64_t v34 = v32->field_d8;
    v35 = (!((v34 >> 63) & 1)) ? v33 : ((v34 << 1) >> 0x1f) + 0xdd7b17f80;
    if (v35 != 0 || (v34 & 0x3fffffff) != 0) {
        uint64_t v36 = time_Time_Sub(v32->field_c0, v32->field_c8, v32->field_d0, v34, v33, v32->field_e8, v35) /* arguments inferred */;
        int64_t v37 = (uint64_t)(((__int128)(int64_t)0x44b82fa09b5a52cc * (__int128)(int64_t)(v36)) >> 64);
        uint64_t v38 = (uint64_t)(v37 >> 28) - (uint64_t)((int64_t)v36 >> 63);
        uint128_t v39 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v13, xmm0=0, src=v38);
        uint128_t v40 = __x86_float_bits64_integer_bits64_from_signed__xmm1(mxcsr=v13, xmm1=0, src=v36 - v38 * 0x3b9aca00);
        uint128_t v41 = __x86_float_bits64_divide__xmm1(mxcsr=v13, xmm1=v40, src=(uint64_t)g_aa9fc8);
        v42 = __x86_float_bits64_add__xmm1(mxcsr=v13, xmm1=v41, src=(uint64_t)v39);
        v32 = (struct s_7a7ca0_1 *)*(uint64_t*)v17;
    } else {
        v42 = 0;
    }
    uint64_t v43 = v1 - 0x198;
    *(uint64_t*)v43 = v42;
    uint64_t v44 = *(uint64_t*)v23;
    if ((int64_t)v44 < 0) {
        v44 = *(uint64_t*)runtime_mapaccess1_faststr(&g_7cd660, *(uint64_t*)(v32->field_0 + 0x210), *(uint64_t*)v19, *(uint64_t*)v20) /* arguments inferred */;
        v32 = (struct s_7a7ca0_1 *)*(uint64_t*)v17;
    }
    uint64_t v45 = v1 - 0xa0;
    *(uint128_t*)v45 = *(uint128_t*)v19;
    uint64_t v46 = v1 - 0x90;
    *(uint128_t*)v46 = *(uint128_t*)v21;
    *(uint128_t*)(v1 - 0x80) = *(uint128_t*)v23;
    uint64_t v47 = (int64_t)v44 < 0 ? 0 : v44;
    uint64_t v48 = v1 - 0x190;
    *(uint64_t*)v48 = v47;
    uint64_t v49 = *(uint64_t*)(v1 - 0x88);
    if (v49 == 0) {
        v49 = *(uint64_t*)runtime_mapaccess1_faststr(&g_7cd660, *(uint64_t*)(v32->field_0 + 0x208), *(uint64_t*)v45, *(uint64_t*)(v1 - 0x98)) /* arguments inferred */;
        v32 = (struct s_7a7ca0_1 *)*(uint64_t*)v17;
        v47 = *(uint64_t*)v48;
    }
    if (v49 == 9 || v49 > 8) {
        if ((int64_t)*(uint64_t*)v46 < 0xa) v49 = 9;
    }
    *(uint64_t*)v14 = v49;
    uint64_t v50 = v1 - 0xd0;
    *(uint128_t*)v50 = *(uint128_t*)v19;
    uint64_t v51 = v1 - 0xc0;
    *(uint128_t*)v51 = *(uint128_t*)v21;
    *(uint128_t*)(v1 - 0xb0) = *(uint128_t*)v23;
    uint64_t v52 = *(uint64_t*)(v1 - 0xb8);
    if (v52 == 0) {
        v52 = *(uint64_t*)runtime_mapaccess1_faststr(&g_7cd660, *(uint64_t*)(v32->field_0 + 0x208), *(uint64_t*)v50, *(uint64_t*)(v1 - 0xc8)) /* arguments inferred */;
        v32 = (struct s_7a7ca0_1 *)*(uint64_t*)v17;
        v47 = *(uint64_t*)v48;
        v49 = *(uint64_t*)v14;
    }
    if (v52 == 9) {
        v53 = 0x7fc68a;
        v54 = 6;
    } else {
        uint64_t v55 = g_18dae18;
        v56 = g_18dae10;
        if (v55 == 0) {
            if ((int64_t)*(uint64_t*)v51 >= 0xa) {
                v53 = 0x7ffcfc;
                v54 = 0xc;
            } else {
                v53 = 0x7fc68a;
                v54 = 6;
            }
        } else {
            v57 = 0;
            while (true) {
                uint64_t v58 = v1 - 0x70;
                *(uint64_t*)v58 = *v56;
                uint64_t v59 = v1 - 0x68;
                uint64_t v60 = v1 - 0x230;
                *(uint64_t*)v60 = v16;
                v32 = (struct s_7a7ca0_1 *)sub_462e4c(v32) /* arguments inferred */;
                v16 = *(uint64_t*)v60;
                if (*(uint64_t*)v58 == v52) {
                    v53 = *(uint64_t*)v59;
                    v54 = *(uint64_t*)(v1 - 0x60);
                    break;
                }
                v57 = v57 + 1;
                if ((int64_t)v55 <= (int64_t)v57) {
                    if ((int64_t)*(uint64_t*)v51 >= 0xa) {
                        v53 = 0x7ffcfc;
                        v54 = 0xc;
                    } else {
                        v53 = 0x7fc68a;
                        v54 = 6;
                    }
                    break;
                }
                v56 = v56 + 0xd /* 0x68 bytes */;
            }
        }
    }
    if (v54 != 6 || *(uint32_t*)v53 != 0xe6b096e6 || *(uint16_t*)(v53 + 4) != 0x8b89) {
        uint32_t v61 = main_spHasJob(v49, v47, v53) /* arguments inferred */;
        v47 = *(uint64_t*)v48;
        v49 = *(uint64_t*)v14;
        v62 = v61;
        v32 = (struct s_7a7ca0_1 *)*(uint64_t*)v17;
    } else {
        v62 = 1;
    }
    if (v62 == 0) {
        uint128_t v63 = __x86_float_bits64_add__xmm4(mxcsr=v13, xmm4=(uint128_t)g_aa9988, src=(uint64_t)*(uint64_t*)v18);
        uint64_t v64 = v32->field_30;
        *(uint64_t*)v26 = v63;
        main___canvas__ellipse(v64, 0x2a2f2a, 0x2c) /* arguments inferred */;
        main___canvas__ellipse(*(uint64_t*)(*(uint64_t*)v17 + 0x30), 0x2a2f2a, 0x28) /* arguments inferred */;
        v65 = *(uint64_t*)v22;
        if (v65 == 0) {
            uint64_t *v66 = *(uint64_t **)(*(uint64_t*)v17);
            v65 = *(uint64_t*)runtime_mapaccess1_faststr(&g_7cd660, v66[0x41], *(uint64_t*)v19, *(uint64_t*)v20, v66) /* arguments inferred */;
        }
        uint64_t v67 = v1 - 0x178;
        *(uint128_t*)v67 = unknown_xmm15_7a8191;
        uint64_t v68 = v1 - 0x170;
        *(uint128_t*)v68 = unknown_xmm15_7a8191;
        uint64_t v69 = v1 - 0x160;
        *(uint128_t*)v69 = unknown_xmm15_7a8191;
        uint64_t v70 = v1 - 0x150;
        *(uint128_t*)v70 = unknown_xmm15_7a8191;
        uint8_t v72;
        uint64_t v71 = runtime_mapaccess2_fast64(&g_7cce20, g_18e3d20, (v65 - 1 > 7 ? 8 : v65), &rbx=v72) /* arguments inferred */;
        uint64_t v73 = v1 - 0x108;
        *(uint64_t*)v73 = *(uint64_t*)v71;
        uint64_t v74 = v1 - 0x100;
        *(uint128_t*)v74 = *(uint128_t*)(v71 + 8);
        uint64_t v75 = v1 - 0xf0;
        *(uint128_t*)v75 = *(uint128_t*)(v71 + 0x18);
        uint64_t v76 = v1 - 0xe0;
        *(uint128_t*)v76 = *(uint128_t*)(v71 + 0x28);
        uint64_t v77 = v1 - 0x140;
        *(uint64_t*)v77 = *(uint64_t*)v73;
        uint64_t v78 = v1 - 0x138;
        *(uint128_t*)v78 = *(uint128_t*)v74;
        uint64_t v79 = v1 - 0x128;
        *(uint128_t*)v79 = *(uint128_t*)v75;
        uint64_t v80 = v1 - 0x118;
        *(uint128_t*)v80 = *(uint128_t*)v76;
        if (v72 == 0) {
            uint64_t v81 = runtime_mapaccess1_fast64(&g_7cce20, g_18e3d20, 1) /* arguments inferred */;
            *(uint64_t*)v67 = *(uint64_t*)v81;
            *(uint128_t*)v68 = *(uint128_t*)(v81 + 8);
            *(uint128_t*)v69 = *(uint128_t*)(v81 + 0x18);
            *(uint128_t*)v70 = *(uint128_t*)(v81 + 0x28);
        } else {
            *(uint64_t*)v67 = *(uint64_t*)v77;
            *(uint128_t*)v68 = *(uint128_t*)v78;
            *(uint128_t*)v69 = *(uint128_t*)v79;
            *(uint128_t*)v70 = *(uint128_t*)v80;
        }
        uint64_t v82 = *(uint64_t*)(*(uint64_t*)v17 + 0x30);
        *(uint128_t*)v15 = unknown_xmm15_7a8220;
        uint64_t v83 = v1 - 0x210;
        *(uint128_t*)v83 = unknown_xmm15_7a8220;
        uint64_t v84 = v1 - 0x200;
        *(uint128_t*)v84 = unknown_xmm15_7a8220;
        *(uint64_t*)v15 = *(uint64_t*)v43;
        *(uint64_t*)v83 = g_aaa180;
        *(uint64_t*)(v1 - 0x208) = g_aa9838;
        *(uint64_t*)v84 = g_aa9a58;
        uint64_t v85 = *(uint8_t*)(v1 - 0x158);
        main_drawAvatar(v82, *(uint32_t*)v67, *(uint32_t*)(v1 - 0x174), *(uint32_t*)v68, *(uint32_t*)(v1 - 0x16c), *(uint64_t*)(v1 - 0x168), *(uint64_t*)v69, v85) /* arguments inferred */;
        return;
    }
    if (v49 != 8) {
        v86 = (v47 == 1) ? 0x7fb5e1 : 0x7fb5e5;
    } else if (v47 == 1) {
        v86 = 0x7fb5e1;
    } else {
        v86 = 0x7fb6e5;
    }
    if (*(uint32_t*)v86 != 0x6d5f6a79) {
    }
    main___app__drawNoviceSpriteH(v32) /* arguments inferred */;
}
