struct s_78d380_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_78d380_2 {
    uint64_t field_0;
    uint8_t pad_8[0x18];
    uint64_t field_20;
    uint8_t pad_28[0x20];
    uint64_t field_48;
    uint64_t field_50;
};
struct s_78d380_3 {
    uint8_t pad_0[0x10];
    uint64_t field_10;
    uint64_t field_18;
};
struct s_78d380_4 {
    uint8_t field_0;
    uint8_t field_1;
    uint8_t field_2;
};
// assumes: go_internal_amd64 at 6 calls with inferred arguments
uint64_t main___scrollBG__occludeFront(struct s_78d380_2 *rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8) {
    uint64_t v19, v20, v28, v30;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    struct s_78d380_2 *v4 = rax;
    uint64_t v5 = rcx;
    uint64_t v6 = rdi;
    uint64_t v7 = rbx;
    uint64_t v8 = mxcsr;
    uint64_t v9 = r8;
    uint64_t v10 = rsi;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = (uint64_t)v4;
        *(uint64_t*)(v1 + 0x10) = v7;
        *(uint64_t*)(v1 + 0x18) = v5;
        *(uint64_t*)(v1 + 0x20) = v6;
        *(uint64_t*)(v1 + 0x28) = v10;
        *(uint64_t*)(v1 + 0x30) = v9;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = (struct s_78d380_2 *)*(uint64_t*)(unknown_rsp_78d594 + 8);
        v7 = *(uint64_t*)(unknown_rsp_78d594 + 0x10);
        v5 = *(uint64_t*)(unknown_rsp_78d594 + 0x18);
        v6 = *(uint64_t*)(unknown_rsp_78d594 + 0x20);
        v10 = *(uint64_t*)(unknown_rsp_78d594 + 0x28);
        v9 = *(uint64_t*)(unknown_rsp_78d594 + 0x30);
        v1 = unknown_rsp_78d594;
        v2 = unknown_r14_78d594;
        v3 = unknown_rbp_78d594;
        v8 = unknown_mxcsr_78d594;
    }
    *(uint64_t*)(v1 - 8) = v3;
    if (v4->field_50 == 0) return;
    struct s_78d380_1 *v11 = (struct s_78d380_1 *)v4->field_0;
    if (v11 == 0) return;
    uint64_t v12 = v11->field_0;
    uint64_t v13 = v11->field_8;
    if (v12 == 0) return;
    if ((int64_t)v5 < 0) v5 = 0;
    if ((int64_t)v6 < 0) v6 = 0;
    uint64_t v14 = v1 + 8;
    *(uint64_t*)v14 = (uint64_t)v4;
    uint64_t v15 = v1 - 0x38;
    *(uint64_t*)v15 = v12;
    uint64_t v16 = v1 + 0x10;
    *(uint64_t*)v16 = v7;
    uint64_t v17 = v1 - 0x40;
    *(uint64_t*)v17 = v5;
    uint64_t v18 = __x86_float_bits64_integer_bits64_to_signed_truncate__r10(mxcsr=v8, src=(uint64_t)v4->field_20);
    if (v12 == 0xffffffffffffffff) {
        v19 = 0 - v18;
        v20 = 0;
    } else {
        __x86_divide_bits64_signed__rax__rdx(rax=v18, rdx=(uint64_t)((int64_t)v18 >> 63), src=v12, &v19, &v20);
    }
    uint64_t v21 = v1 - 0x28;
    *(uint64_t*)v21 = v20;
    uint64_t v22 = (int64_t)v9 > (int64_t)v13 ? v13 : v9;
    uint64_t v23 = v1 - 0x10;
    *(uint64_t*)v23 = v22;
    uint64_t v24 = *(uint64_t*)v7;
    uint64_t v25 = (int64_t)v10 > (int64_t)v24 ? v24 : v10;
    uint64_t v26 = v1 - 0x18;
    *(uint64_t*)v26 = v25;
    while ((int64_t)v6 < (int64_t)v22) {
        uint64_t v27 = v1 - 0x48;
        *(uint64_t*)v27 = v6;
        v28 = v6 * v12;
        uint64_t v29 = v1 - 0x30;
        *(uint64_t*)v29 = v28;
        v19 = v5;
        while ((int64_t)v5 < (int64_t)v25) {
            v30 = v5 + v20;
            if ((int64_t)v12 <= (int64_t)v30) v30 = v30 - v12;
            uint64_t v31 = v4->field_50;
            uint64_t v32 = v4->field_48;
            uint64_t v33 = v30 + v28;
            if (v31 <= v33) {
                runtime_panicIndex(v33, v7, v31, v28, v25, v22, v12, v6, v4) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint8_t v34 = *(uint8_t*)(v32 + v33);
            if (v34 != 0) {
                uint64_t v35 = v1 - 0x20;
                *(uint64_t*)v35 = v33;
                struct s_78d380_3 *v36 = (struct s_78d380_3 *)v4->field_0;
                uint64_t v37 = v36->field_18;
                uint64_t v38 = (v33 << 2) + 2;
                if (v37 <= v38) {
                    runtime_panicIndex(v38, v7, v37, v28, v25, v37, v12, v6, v38) /* arguments inferred */;
                    __no_fallthrough(); /* inferred after call */
                }
                uint64_t v39 = *(uint64_t*)v35;
                struct s_78d380_4 *v40 = (struct s_78d380_4 *)(v36->field_10 + v39 * 4);
                uint8_t v41 = v40->field_2;
                uint64_t v42 = (v33 << 2) + 1;
                if (v37 <= v42) {
                    runtime_panicIndex(v42, v7, v37, v28, v25, v37, v41, v6, v39) /* arguments inferred */;
                    __no_fallthrough(); /* inferred after call */
                }
                uint32_t v43 = ((uint32_t)v41 << 0x10) | ((uint32_t)v40->field_1 << 8);
                if (v37 <= (v33 << 2)) {
                    runtime_panicIndex(v33 << 2, v7, v37, v28, v25, v37, v43, v6, v39) /* arguments inferred */;
                    __no_fallthrough(); /* inferred after call */
                }
                *(uint64_t*)v35 = v5;
                main___canvas__blend(v7, v5, v6, v40->field_0 | v43, v34, v37, v43, v6, v39) /* arguments inferred */;
                v19 = *(uint64_t*)v17;
                v5 = *(uint64_t*)v35;
                v20 = *(uint64_t*)v21;
                v7 = *(uint64_t*)v16;
                v25 = *(uint64_t*)v26;
                v28 = *(uint64_t*)v29;
                v22 = *(uint64_t*)v23;
                v12 = *(uint64_t*)v15;
                v6 = *(uint64_t*)v27;
                v4 = (struct s_78d380_2 *)*(uint64_t*)v14;
            }
            v5 = v5 + 1;
        }
        v6 = v6 + 1;
        v5 = v19;
    }
    return v19;
}
