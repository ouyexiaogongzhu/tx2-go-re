struct s_77cae0_1 {
    uint64_t field_0;
    uint8_t pad_8[0x30];
    uint64_t field_38;
    uint64_t field_40;
};
struct s_77cae0_2 {
    uint32_t field_0;
    uint8_t pad_4[4];
    uint64_t field_8;
    uint64_t field_10;
    uint8_t pad_18[8];
    uint64_t field_20;
    uint8_t pad_28[0x40];
    uint8_t field_68;
};
// assumes: go_internal_amd64 at 4 calls with inferred arguments
uint64_t main___app__pickEnt(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint64_t g_aa9bb8, g_aa99e0, g_aa9648, g_aa9c38;
    uint64_t v21;
    uint128_t v43;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    uint64_t v6 = rcx;
    uint64_t v7 = mxcsr;
    while (v1 - 0x10 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_77ccf7 + 8);
        v5 = *(uint64_t*)(unknown_rsp_77ccf7 + 0x10);
        v6 = *(uint64_t*)(unknown_rsp_77ccf7 + 0x18);
        v1 = unknown_rsp_77ccf7;
        v2 = unknown_r14_77ccf7;
        v3 = unknown_rbp_77ccf7;
        v7 = unknown_mxcsr_77ccf7;
    }
    uint64_t v8 = v1 - 8;
    *(uint64_t*)v8 = v3;
    uint64_t v9 = v1 + 8;
    *(uint64_t*)v9 = v4;
    uint64_t v10 = v1 + 0x10;
    *(uint64_t*)v10 = v5;
    uint64_t v11 = v1 + 0x18;
    *(uint64_t*)v11 = v6;
    uint64_t v12 = v1 - 0x68;
    uint64_t v13 = *(uint64_t*)(*(uint64_t*)v4 + 0xe0);
    *(uint64_t*)(v1 - 0xa0) = v8;
    uint64_t v14;
    sub_462aeb(v4, v5, v6, v1 - 0x88, &rdi=v14) /* arguments inferred */;
    runtime_mapiterinit(&g_7cdc00, v13, v12, /*?*/ v14) /* arguments inferred */;
    uint64_t v15 = *(uint64_t*)v11;
    struct s_77cae0_1 *v16 = (struct s_77cae0_1 *)*(uint64_t*)v9;
    uint64_t v17 = *(uint64_t*)v10;
    uint128_t v18 = (uint128_t)g_aa9bb8;
    uint64_t v19 = 0;
    while (*(uint64_t*)v12 != 0) {
        struct s_77cae0_2 *v20 = (struct s_77cae0_2 *)*(uint64_t*)(*(uint64_t*)(v1 - 0x60));
        v21 = v20->field_8;
        if (v21 == 0x5a || v21 == 0x2b) {
            if (v20->field_68 != 0) {
                v21 = v16->field_0;
                uint128_t v22 = __x86_float_bits64_integer_bits64_from_signed__xmm3(mxcsr=v7, xmm3=0, src=v17);
                uint128_t v23 = __x86_float_bits64_subtract__xmm1(mxcsr=v7, xmm1=(uint128_t)v20->field_10, src=*(uint64_t*)(v21 + 0xb8));
                uint128_t v24 = (uint128_t)g_aa99e0;
                uint128_t v25 = __x86_float_bits64_multiply__xmm1(mxcsr=v7, xmm1=v23, src=(uint64_t)v24);
                uint128_t v26 = __x86_float_bits64_integer_bits64_from_signed__xmm5(mxcsr=v7, xmm5=0, src=v16->field_38);
                uint128_t v27 = (uint128_t)g_aa9648;
                uint128_t v28 = __x86_float_bits64_multiply__xmm5(mxcsr=v7, xmm5=v26, src=(uint64_t)v27);
                uint128_t v29 = __x86_float_bits64_add__xmm1(mxcsr=v7, xmm1=v25, src=(uint64_t)v28);
                uint128_t v30 = __x86_float_bits64_subtract__xmm3(mxcsr=v7, xmm3=v22, src=(uint64_t)v29);
                uint128_t v31 = __x86_float_bits64_integer_bits64_from_signed__xmm1(mxcsr=v7, xmm1=0, src=v15);
                uint128_t v32 = __x86_float_bits64_subtract__xmm2(mxcsr=v7, xmm2=(uint128_t)v20->field_20, src=*(uint64_t*)(v21 + 0xc8));
                uint128_t v33 = __x86_float_bits64_multiply__xmm2(mxcsr=v7, xmm2=v32, src=(uint64_t)v24);
                uint128_t v34 = __x86_float_bits64_integer_bits64_from_signed__xmm5(mxcsr=v7, xmm5=0, src=v16->field_40);
                uint128_t v35 = __x86_float_bits64_multiply__xmm5(mxcsr=v7, xmm5=v34, src=(uint64_t)v27);
                uint128_t v36 = __x86_float_bits64_add__xmm5(mxcsr=v7, xmm5=v35, src=(uint64_t)g_aa9c38);
                uint128_t v37 = __x86_float_bits64_add__xmm5(mxcsr=v7, xmm5=v36, src=(uint64_t)v33);
                uint128_t v38 = __x86_float_bits64_subtract__xmm1(mxcsr=v7, xmm1=v31, src=(uint64_t)v37);
                uint128_t v39 = __x86_float_bits64_multiply__xmm3(mxcsr=v7, xmm3=v30, src=(uint64_t)v30);
                uint128_t v40 = __x86_float_bits64_multiply__xmm1(mxcsr=v7, xmm1=v38, src=(uint64_t)v38);
                uint128_t v41 = __x86_float_bits64_add__xmm1(mxcsr=v7, xmm1=v40, src=(uint64_t)v39);
                flags_t v42 = __x86_float_bits64_compare_unordered__flags(mxcsr=v7, xmm2=0, src=(uint64_t)v41);
                if (__x86_cond_ae(v42)) {
                    v43 = 0;
                } else {
                    v21 = 0;
                    v43 = v41;
                    while ((int64_t)v21 < 0x18) {
                        v21 = v21 + 1;
                        uint128_t v44 = __x86_float_bits64_divide__xmm3(mxcsr=v7, xmm3=v41, src=(uint64_t)v43);
                        uint128_t v45 = __x86_float_bits64_add__xmm1(mxcsr=v7, xmm1=v43, src=(uint64_t)v44);
                        v43 = __x86_float_bits64_multiply__xmm1(mxcsr=v7, xmm1=v45, src=(uint64_t)v27);
                    }
                }
                flags_t v46 = __x86_float_bits64_compare_unordered__flags(mxcsr=v7, xmm0=v18, src=(uint64_t)v43);
                if (__x86_cond_be(v46)) {
                    v43 = v18;
                } else {
                    v19 = v20->field_0;
                }
                v18 = v43;
            }
        }
        uint64_t v47 = v1 - 0x70;
        *(uint64_t*)v47 = v18;
        uint64_t v48 = v1 - 0x74;
        *(uint32_t*)v48 = v19;
        runtime_mapiternext(v12, v21, v20) /* arguments inferred */;
        v15 = *(uint64_t*)v11;
        v17 = *(uint64_t*)v10;
        v18 = (uint128_t)*(uint64_t*)v47;
        v16 = (struct s_77cae0_1 *)*(uint64_t*)v9;
        v19 = *(uint32_t*)v48;
    }
    return v19;
}
