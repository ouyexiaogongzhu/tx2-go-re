struct s_77fe60_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
struct s_77fe60_2 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
struct s_77fe60_3 {
    uint8_t pad_0[0x30];
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
};
struct s_77fe60_4 {
    uint8_t pad_0[0x30];
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
};
struct s_77fe60_5 {
    uint8_t pad_0[0x30];
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
};
struct s_77fe60_6 {
    uint8_t pad_0[0xc0];
    uint64_t field_c0;
    uint64_t field_c8;
    uint64_t field_d0;
    uint64_t field_d8;
    uint64_t field_e0;
    uint64_t field_e8;
};
struct s_77fe60_7 {
    uint8_t pad_0[0x38];
    uint64_t field_38;
    uint64_t field_40;
};
struct s_77fe60_8 {
    uint8_t pad_0[0x38];
    uint64_t field_38;
    uint64_t field_40;
};
// assumes: go_internal_amd64 at 20 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main___app__drawCreate(uint64_t rax) {
    extern uint64_t g_aa95d0, g_aa97a0, g_aa97e8, g_aa97d8, g_aa97e0;
    struct s_77fe60_3 *v13;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = mxcsr;
    while (v1 - 0xb8 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_780266 + 8);
        v1 = unknown_rsp_780266;
        v2 = unknown_r14_780266;
        v3 = unknown_rbp_780266;
        v5 = unknown_mxcsr_780266;
    }
    uint64_t v6 = v1 - 0x138;
    uint64_t v7 = v1 - 8;
    *(uint64_t*)v7 = v3;
    uint64_t v8 = v1 + 8;
    *(uint64_t*)v8 = v4;
    uint64_t v9 = *(uint64_t*)(*(uint64_t*)v4 + 0x1f0);
    uint64_t v10 = v9 - 1 > 2 ? 1 : v9;
    uint64_t v11 = v1 - 0xe0;
    *(uint64_t*)v11 = v10;
    struct s_77fe60_1 *v12 = (struct s_77fe60_1 *)main___app__birthScene(v4, v10, 1) /* arguments inferred */;
    if (v12 == 0) {
        v13 = (struct s_77fe60_3 *)*(uint64_t*)v8;
    } else {
        v13 = (struct s_77fe60_3 *)*(uint64_t*)v8;
        struct s_77fe60_2 *v14 = (struct s_77fe60_2 *)v13->field_30;
        if (v14->field_0 == v12->field_0 && v14->field_8 == v12->field_8) {
            uint64_t v15 = v14->field_18;
            uint64_t v16 = v12->field_18;
            if (v14->field_10 != v12->field_10) {
                runtime_memmove(v14->field_10, v12->field_10, ((int64_t)v15 > (int64_t)v16 ? v16 : v15)) /* arguments inferred */;
                v13 = (struct s_77fe60_3 *)*(uint64_t*)v8;
            }
        }
    }
    main___canvas__inkWash(v13->field_30, 0, 0, v13->field_38, v13->field_40, 0xece6d8) /* arguments inferred */;
    struct s_77fe60_4 *v17 = (struct s_77fe60_4 *)*(uint64_t*)v8;
    uint128_t v18 = __x86_float_bits64_integer_bits64_from_signed__xmm1(mxcsr=v5, xmm1=0, src=v17->field_38);
    uint128_t v19 = __x86_float_bits64_multiply__xmm2(mxcsr=v5, xmm2=(uint128_t)g_aa95d0, src=(uint64_t)v18);
    uint64_t v20 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdi(mxcsr=v5, src=(uint64_t)v19);
    main___canvas__inkWashGradH(v17->field_30, 0, 0, v20, v17->field_40, 0xece6d8, 0xece6d8) /* arguments inferred */;
    struct s_77fe60_5 *v21 = (struct s_77fe60_5 *)*(uint64_t*)v8;
    uint128_t v22 = __x86_float_bits64_integer_bits64_from_signed__xmm1(mxcsr=v5, xmm1=0, src=v21->field_40);
    uint128_t v23 = __x86_float_bits64_multiply__xmm2(mxcsr=v5, xmm2=(uint128_t)g_aa97a0, src=(uint64_t)v22);
    uint64_t v24 = __x86_float_bits64_integer_bits64_to_signed_truncate__rcx(mxcsr=v5, src=(uint64_t)v23);
    main___canvas__inkWashGradV(v21->field_30, 0, v24, v21->field_38, v21->field_40, 0xece6d8, 0xece6d8) /* arguments inferred */;
    struct s_77fe60_6 *v25 = (struct s_77fe60_6 *)*(uint64_t*)v8;
    uint64_t v26 = v25->field_e8;
    uint64_t v27 = time_Time_Sub(v25->field_c0, v25->field_c8, v25->field_d0, v25->field_d8, v25->field_e0, v26) /* arguments inferred */;
    *(uint64_t*)(v1 - 0xe8) = v27;
    struct s_77fe60_7 *v28 = (struct s_77fe60_7 *)*(uint64_t*)v8;
    uint64_t v29 = v1 - 0xd0;
    *(uint64_t*)v29 = v28->field_38;
    *(uint64_t*)(v1 - 0xd8) = v28->field_40;
    uint64_t v30 = v1 - 0x38;
    *(uint128_t*)v30 = unknown_xmm15_77fff8;
    uint64_t v31 = v1 - 0x28;
    *(uint128_t*)v31 = unknown_xmm15_77fff8;
    *(uint128_t*)(v1 - 0x18) = unknown_xmm15_77fff8;
    *(uint64_t*)(v1 - 0x148) = v7;
    uint64_t v32 = sub_462ad9(v27) /* arguments inferred */;
    *(uint64_t*)v31 = v1 - 0xc8;
    *(uint32_t*)(v1 - 0x2c) = runtime_fastrand(v32) /* arguments inferred */;
    uint64_t v33 = runtime_mapassign_fast64(&g_7ccd60, v30, 1) /* arguments inferred */;
    *(uint64_t*)v33 = g_aa97e8;
    uint64_t v34 = runtime_mapassign_fast64(&g_7ccd60, v30, 2) /* arguments inferred */;
    *(uint64_t*)v34 = g_aa97d8;
    uint64_t v35 = runtime_mapassign_fast64(&g_7ccd60, v30, 3) /* arguments inferred */;
    *(uint64_t*)v35 = g_aa97e0;
    uint8_t v36;
    runtime_mapaccess2_fast64(&g_7ccd60, v30, *(uint64_t*)v11, &rbx=v36) /* arguments inferred */;
    uint64_t v37 = *(uint64_t*)v29;
    main___app__drawNoviceStage(*(uint64_t*)v8, (uint64_t)((int64_t)((v37 >> 0x3f) + v37) >> 1), 0) /* arguments inferred */;
    main___app__createHeader(*(uint64_t*)v8) /* arguments inferred */;
    main___app__createNameBox(*(uint64_t*)v8) /* arguments inferred */;
    main___app__createSexPicks(*(uint64_t*)v8) /* arguments inferred */;
    main___app__createBirthPicks(*(uint64_t*)v8, *(uint64_t*)v11) /* arguments inferred */;
    uint64_t *v38 = *(uint64_t **)v8;
    uint64_t v39 = v38[8];
    *(uint8_t*)v6 = 0;
    main___app__button(v38, &g_7fb3c5, 4, &g_7fcf32, 7, 0x34, v39 - 0x32, 0x42, 0x16) /* arguments inferred */;
    struct s_77fe60_8 *v40 = (struct s_77fe60_8 *)*(uint64_t*)v8;
    uint64_t v41 = v40->field_38;
    uint64_t v42 = v40->field_40;
    *(uint8_t*)v6 = 1;
    main___app__button(v40, &g_7fc186, 6, &g_80247f, 0xf, v41 - 0xa0, v42 - 0x36, 0x6c, 0x1e) /* arguments inferred */;
}
