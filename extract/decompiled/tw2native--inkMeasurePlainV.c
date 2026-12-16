struct s_7a1d00_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
};
// assumes: go_internal_amd64 at 5 calls with inferred arguments
uint64_t main_inkMeasurePlainV(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8, uint64_t r9, uint64_t r10) {
    extern uint64_t g_aa96e8;
    uint32_t v27;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = r10;
    uint64_t v5 = r9;
    uint64_t v6 = r8;
    uint64_t v7 = rsi;
    uint64_t v8 = rdi;
    uint64_t v9 = rcx;
    uint64_t v10 = rbx;
    uint64_t v11 = rax;
    uint64_t v12 = mxcsr;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v11;
        *(uint64_t*)(v1 + 0x10) = v10;
        *(uint64_t*)(v1 + 0x18) = v9;
        *(uint64_t*)(v1 + 0x20) = v8;
        *(uint64_t*)(v1 + 0x28) = v7;
        *(uint8_t*)(v1 + 0x30) = v6;
        *(uint8_t*)(v1 + 0x31) = v5;
        *(uint64_t*)(v1 + 0x38) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v11 = *(uint64_t*)(unknown_rsp_7a1f8e + 8);
        v10 = *(uint64_t*)(unknown_rsp_7a1f8e + 0x10);
        v9 = *(uint64_t*)(unknown_rsp_7a1f8e + 0x18);
        v8 = *(uint64_t*)(unknown_rsp_7a1f8e + 0x20);
        v7 = *(uint64_t*)(unknown_rsp_7a1f8e + 0x28);
        v6 = *(uint8_t*)(unknown_rsp_7a1f8e + 0x30);
        v5 = *(uint8_t*)(unknown_rsp_7a1f8e + 0x31);
        v4 = *(uint64_t*)(unknown_rsp_7a1f8e + 0x38);
        v1 = unknown_rsp_7a1f8e;
        v2 = unknown_r14_7a1f8e;
        v3 = unknown_rbp_7a1f8e;
        v12 = unknown_mxcsr_7a1f8e;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v13 = v1 + 0x38;
    *(uint64_t*)v13 = v4;
    uint64_t v14 = v1 - 0x21;
    *(uint8_t*)v14 = v5;
    uint64_t v15 = v1 - 0x22;
    *(uint8_t*)v15 = v6;
    uint64_t v16 = v1 + 0x28;
    *(uint64_t*)v16 = v7;
    uint64_t v17 = v1 + 0x20;
    *(uint64_t*)v17 = v8;
    uint64_t v18 = v1 + 0x18;
    *(uint64_t*)v18 = v9;
    uint64_t v19 = v1 + 0x10;
    *(uint64_t*)v19 = v10;
    uint64_t v20 = v1 + 8;
    *(uint64_t*)v20 = v11;
    uint64_t v21 = 0;
    uint64_t v22 = 0;
    uint64_t v23 = 0;
    while ((int64_t)v10 > (int64_t)v21) {
        uint64_t v24 = v1 - 0x20;
        *(uint64_t*)v24 = v23;
        uint64_t v25 = v1 - 0x18;
        *(uint64_t*)v25 = v22;
        uint8_t v26 = *(uint8_t*)(v11 + v21);
        v27 = v26;
        if (v26 >= 0x80) {
            uint32_t v28 = runtime_decoderune(v11, v10, &rbx=v21) /* arguments inferred */;
            v9 = *(uint64_t*)v18;
            v7 = *(uint64_t*)v16;
            v8 = *(uint64_t*)v17;
            v6 = *(uint8_t*)v15;
            v5 = *(uint8_t*)v14;
            v4 = *(uint64_t*)v13;
            v22 = *(uint64_t*)v25;
            v23 = *(uint64_t*)v24;
            v27 = v28;
            v11 = *(uint64_t*)v20;
            v10 = *(uint64_t*)v19;
        } else {
            v21 = v21 + 1;
        }
        uint32_t v29 = v27;
        if (v29 != 0x3007) {
            uint64_t v30 = v1 - 0x10;
            *(uint64_t*)v30 = v21;
            uint64_t v31 = runtime_intstring(0, (int32_t)v29, v9, v8, v7, v6, v5, v4, v22) /* arguments inferred */;
            struct s_7a1d00_1 *v32 = (struct s_7a1d00_1 *)main_inkGlyphOf(v31) /* arguments inferred */;
            if (v32 != 0) {
                uint64_t v35;
                uint64_t v34;
                uint64_t v33;
                uint64_t v36 = main_inkTrim(v32->field_10, v32->field_18, v32->field_20, v32->field_0, v32->field_8, &rbx=v35, &rcx=v34, &rdi=v33) /* arguments inferred */;
                if (v34 != 0 || v33 != 0) {
                    uint64_t v37 = v34 - v36;
                    v22 = (int64_t)*(uint64_t*)v25 < (int64_t)v37 ? v37 : *(uint64_t*)v25;
                    v23 = *(uint64_t*)v13 + (v33 - v35) + *(uint64_t*)v24;
                    v11 = *(uint64_t*)v20;
                    v9 = *(uint64_t*)v18;
                    v21 = *(uint64_t*)v30;
                    v10 = *(uint64_t*)v19;
                    v7 = *(uint64_t*)v16;
                    v8 = *(uint64_t*)v17;
                    v6 = *(uint8_t*)v15;
                    v5 = *(uint8_t*)v14;
                    v4 = *(uint64_t*)v13;
                } else {
                    v11 = *(uint64_t*)v20;
                    v9 = *(uint64_t*)v18;
                    v21 = *(uint64_t*)v30;
                    v10 = *(uint64_t*)v19;
                    v7 = *(uint64_t*)v16;
                    v8 = *(uint64_t*)v17;
                    v6 = *(uint8_t*)v15;
                    v5 = *(uint8_t*)v14;
                    v4 = *(uint64_t*)v13;
                    v22 = *(uint64_t*)v25;
                    v23 = *(uint64_t*)v24;
                }
            } else {
                v11 = *(uint64_t*)v20;
                v9 = *(uint64_t*)v18;
                v21 = *(uint64_t*)v30;
                v10 = *(uint64_t*)v19;
                v7 = *(uint64_t*)v16;
                v8 = *(uint64_t*)v17;
                v6 = *(uint8_t*)v15;
                v5 = *(uint8_t*)v14;
                v4 = *(uint64_t*)v13;
                v22 = *(uint64_t*)v25;
                v23 = *(uint64_t*)v24;
            }
        } else {
            uint128_t v38 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v12, xmm0=0, src=v9);
            uint128_t v39 = __x86_float_bits64_multiply__xmm0(mxcsr=v12, xmm0=v38, src=(uint64_t)g_aa96e8);
            uint64_t v40 = __x86_float_bits64_integer_bits64_to_signed_truncate__r13(mxcsr=v12, src=(uint64_t)v39);
            v22 = (int64_t)v22 < (int64_t)v40 ? v40 : v22;
            v23 = v23 + (v40 + v4);
        }
    }
    return v22;
}
