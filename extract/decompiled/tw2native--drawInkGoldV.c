struct s_7a29e0_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
};
struct s_7a29e0_2 {
    uint64_t field_0;
    uint64_t field_8;
    uint8_t pad_10[0x30];
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
};
struct s_7a29e0_3 {
    uint64_t field_0;
    uint64_t field_8;
    uint8_t pad_10[0x18];
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};
struct s_7a29e0_4 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
};
// assumes: go_internal_amd64 at 10 calls with inferred arguments
uint64_t main_drawInkGoldV(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8, uint64_t r9, uint64_t r10, uint64_t r11) {
    extern uint64_t g_aa96e8, g_aa9648, g_aa94c0;
    uint32_t v28;
    uint64_t v14, v29;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rcx;
    uint64_t v6 = r9;
    uint64_t v7 = r8;
    uint64_t v8 = rsi;
    uint64_t v9 = rdi;
    uint64_t v10 = rax;
    uint64_t v11 = r10;
    uint64_t v12 = r11;
    uint64_t v13 = mxcsr;
    while (true) {
        v14 = v1 - 0x58;
        if (v14 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 0x38) = v10;
        *(uint64_t*)(v1 + 0x40) = v4;
        *(uint64_t*)(v1 + 0x48) = v5;
        *(uint64_t*)(v1 + 0x50) = v9;
        *(uint64_t*)(v1 + 0x58) = v8;
        *(uint64_t*)(v1 + 0x60) = v7;
        *(uint64_t*)(v1 + 0x68) = v6;
        *(uint64_t*)(v1 + 0x70) = v11;
        *(uint8_t*)(v1 + 0x78) = v12;
        runtime_morestack_noctxt(/* unknown arguments */);
        v10 = *(uint64_t*)(unknown_rsp_7a2e9a + 0x38);
        v4 = *(uint64_t*)(unknown_rsp_7a2e9a + 0x40);
        v5 = *(uint64_t*)(unknown_rsp_7a2e9a + 0x48);
        v9 = *(uint64_t*)(unknown_rsp_7a2e9a + 0x50);
        v8 = *(uint64_t*)(unknown_rsp_7a2e9a + 0x58);
        v7 = *(uint64_t*)(unknown_rsp_7a2e9a + 0x60);
        v6 = *(uint64_t*)(unknown_rsp_7a2e9a + 0x68);
        v11 = *(uint64_t*)(unknown_rsp_7a2e9a + 0x70);
        v12 = *(uint8_t*)(unknown_rsp_7a2e9a + 0x78);
        v1 = unknown_rsp_7a2e9a;
        v2 = unknown_r14_7a2e9a;
        v3 = unknown_rbp_7a2e9a;
        v13 = unknown_mxcsr_7a2e9a;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v15 = v1 + 0x40;
    *(uint64_t*)v15 = v4;
    *(uint64_t*)(v1 + 0x48) = v5;
    uint64_t v16 = v1 + 0x68;
    *(uint64_t*)v16 = v6;
    uint64_t v17 = v1 + 0x60;
    *(uint64_t*)v17 = v7;
    uint64_t v18 = v1 + 0x58;
    *(uint64_t*)v18 = v8;
    uint64_t v19 = v1 + 0x50;
    *(uint64_t*)v19 = v9;
    uint64_t v20 = v1 - 0x10;
    *(uint64_t*)v20 = v10;
    uint64_t v21 = v1 + 0x70;
    *(uint64_t*)v21 = v11;
    uint64_t v22 = v1 - 0x81;
    *(uint8_t*)v22 = v12;
    uint64_t v23 = 0;
    uint64_t v24 = 0;
    while ((int64_t)v8 > (int64_t)v23) {
        uint64_t v25 = v1 - 0x68;
        *(uint64_t*)v25 = v24;
        uint64_t v26 = v1 - 0x70;
        *(uint64_t*)v26 = v5;
        uint8_t v27 = *(uint8_t*)(v9 + v23);
        v28 = v27;
        if (v27 >= 0x80) {
            uint32_t v30 = runtime_decoderune(v9, v8, v23, v9, v8, v7, v6, v11, v12, &rbx=v29) /* arguments inferred */;
            v5 = *(uint64_t*)v26;
            v8 = *(uint64_t*)v18;
            v9 = *(uint64_t*)v19;
            v7 = *(uint64_t*)v17;
            v6 = *(uint64_t*)v16;
            v11 = *(uint64_t*)v21;
            v12 = *(uint8_t*)v22;
            v28 = v30;
            v10 = *(uint64_t*)v20;
            v4 = *(uint64_t*)v15;
        } else {
            v29 = v23 + 1;
        }
        uint64_t v31 = v1 - 0x20;
        *(uint64_t*)v31 = v29;
        uint32_t v32 = v28;
        if (v32 != 0x3007) {
            uint64_t v33 = runtime_intstring(0, (int32_t)v32, v5, v9, v8, v7, v6, v11, v12) /* arguments inferred */;
            struct s_7a29e0_1 *v34 = (struct s_7a29e0_1 *)main_inkGlyphOf(v33) /* arguments inferred */;
            if (v34 != 0) {
                uint64_t v35 = v1 - 0x18;
                *(uint64_t*)v35 = (uint64_t)v34;
                uint64_t v36;
                uint64_t v37;
                uint64_t v38;
                uint64_t v39 = main_inkTrim(v34->field_10, v34->field_18, v34->field_20, v34->field_0, v34->field_8, &rbx=v36, &rcx=v37, &rdi=v38) /* arguments inferred */;
                uint64_t v40 = v1 - 0x80;
                *(uint64_t*)v40 = v38;
                if (v37 != 0 || v38 != 0) {
                    uint64_t v41 = v1 - 0x78;
                    *(uint64_t*)v41 = v36;
                    uint64_t v42 = v37 - v39;
                    uint64_t v43 = v1 - 0x48;
                    *(uint64_t*)v43 = v42;
                    uint64_t v44 = *(uint64_t*)v15 - (uint64_t)((int64_t)((v42 >> 0x3f) + v42) >> 1) - v39;
                    *(uint64_t*)v14 = v44;
                    uint64_t v45 = *(uint64_t*)v26 - v36;
                    uint64_t v46 = v1 - 0x60;
                    *(uint64_t*)v46 = v45;
                    struct s_7a29e0_2 *v47 = (struct s_7a29e0_2 *)*(uint64_t*)v35;
                    uint64_t v48 = *(uint32_t*)(v1 + 0x28);
                    main_paintMaskSolid(*(uint64_t*)v20, v44, v45, v47->field_40, v47->field_48, v47->field_50, v47->field_0, v47->field_8, v48) /* arguments inferred */;
                    struct s_7a29e0_3 *v49 = (struct s_7a29e0_3 *)*(uint64_t*)v35;
                    uint64_t v50 = v49->field_8;
                    uint64_t v51 = *(uint32_t*)(v1 + 0x2c);
                    main_paintMaskSolid(*(uint64_t*)v20, *(uint64_t*)v14, *(uint64_t*)v46, v49->field_28, v49->field_30, v49->field_38, v49->field_0, v50, v51) /* arguments inferred */;
                    struct s_7a29e0_4 *v52 = (struct s_7a29e0_4 *)*(uint64_t*)v35;
                    uint64_t v53 = v52->field_8;
                    uint64_t v54 = *(uint32_t*)(v1 + 0x30);
                    main_paintMaskSolid(*(uint64_t*)v20, *(uint64_t*)v14, *(uint64_t*)v46, v52->field_10, v52->field_18, v52->field_20, v52->field_0, v53, v54) /* arguments inferred */;
                    v24 = (int64_t)*(uint64_t*)v25 < (int64_t)*(uint64_t*)v43 ? *(uint64_t*)v43 : *(uint64_t*)v25;
                    v5 = *(uint64_t*)v26 + (*(uint64_t*)v40 - *(uint64_t*)v41 + *(uint64_t*)(v1 + 0x20));
                } else {
                    v5 = *(uint64_t*)v26;
                    v24 = *(uint64_t*)v25;
                }
            } else {
                v5 = *(uint64_t*)v26;
                v24 = *(uint64_t*)v25;
            }
        } else {
            uint128_t v55 = __x86_float_bits64_integer_bits64_from_signed__xmm1(mxcsr=v13, xmm1=0, src=v7);
            uint128_t v56 = __x86_float_bits64_multiply__xmm2(mxcsr=v13, xmm2=(uint128_t)g_aa96e8, src=(uint64_t)v55);
            uint64_t v57 = v1 - 0x50;
            *(uint64_t*)v57 = v56;
            uint128_t v58 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v13, xmm0=0, src=v4);
            *(uint64_t*)(v1 - 0x28) = v58;
            uint128_t v59 = __x86_float_bits64_integer_bits64_from_signed__xmm5(mxcsr=v13, xmm5=0, src=v5);
            uint128_t v60 = __x86_float_bits64_multiply__xmm6(mxcsr=v13, xmm6=(uint128_t)g_aa9648, src=(uint64_t)v56);
            *(uint64_t*)(v1 - 0x30) = v60;
            uint128_t v61 = __x86_float_bits64_add__xmm5(mxcsr=v13, xmm5=v59, src=(uint64_t)v60);
            *(uint64_t*)(v1 - 0x38) = v61;
            uint128_t v62 = __x86_float_bits64_multiply__xmm1(mxcsr=v13, xmm1=v55, src=(uint64_t)g_aa94c0);
            *(uint64_t*)(v1 - 0x40) = v62;
            main_inkRing(v10, *(uint32_t*)(v1 + 0x28), v5, v9, v8, v7, v6, v11, v12) /* arguments inferred */;
            main_inkRing(*(uint64_t*)v20, *(uint32_t*)(v1 + 0x30)) /* arguments inferred */;
            uint64_t v63 = __x86_float_bits64_integer_bits64_to_signed_truncate__rcx(mxcsr=v13, src=(uint64_t)*(uint64_t*)v57);
            v24 = (int64_t)*(uint64_t*)v25 < (int64_t)v63 ? v63 : *(uint64_t*)v25;
            v5 = v63 + *(uint64_t*)(v1 + 0x20) + *(uint64_t*)v26;
        }
        v10 = *(uint64_t*)v20;
        v4 = *(uint64_t*)v15;
        v8 = *(uint64_t*)v18;
        v9 = *(uint64_t*)v19;
        v7 = *(uint64_t*)v17;
        v6 = *(uint64_t*)v16;
        v11 = *(uint64_t*)v21;
        v12 = *(uint8_t*)v22;
        v23 = *(uint64_t*)v31;
    }
    return v24;
}
