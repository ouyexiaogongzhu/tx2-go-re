struct s_779800_1 {
    uint8_t pad_0[0x20];
    uint64_t field_20;
    uint64_t field_28;
};
struct s_779800_2 {
    uint8_t pad_0[0x20];
    uint64_t field_20;
    uint64_t field_28;
};
struct s_779800_3 {
    uint64_t field_0;
    uint8_t pad_8[0x90];
    uint64_t field_98;
    uint8_t pad_a0[0x10];
    uint64_t field_b0;
};
struct s_779800_4 {
    uint8_t pad_0[0x20];
    uint64_t field_20;
    uint64_t field_28;
};
// assumes: go_internal_amd64 at 20 calls with inferred arguments; the return value is not shown: every call in the image (5 sites) overwrites the result registers before reading them
void main___app__render(uint64_t rax) {
    extern uint32_t g_193bc50;
    extern uint64_t g_aa9430, g_aa9fc8, g_aa94b8;
    uint64_t v21, v36;
    uint128_t v28;
    struct s_779800_2 *v35;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = mxcsr;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_779ba0 + 8);
        v1 = unknown_rsp_779ba0;
        v2 = unknown_r14_779ba0;
        v3 = unknown_rbp_779ba0;
        v5 = unknown_mxcsr_779ba0;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v6 = v1 + 8;
    *(uint64_t*)v6 = v4;
    uint64_t v8;
    uint64_t v9;
    uint64_t v7 = time_Now(v4, &rbx=v8, &rcx=v9) /* arguments inferred */;
    uint64_t v10 = *(uint64_t*)v6;
    *(uint64_t*)(v10 + 0xc0) = v7;
    *(uint64_t*)(v10 + 0xc8) = v8;
    if (g_193bc50 != 0) {
        v7 = runtime_gcWriteBarrierCX(v7, &rbx=v8, &rcx=v9) /* arguments inferred */;
        v10 = unknown_rdx_779852;
    } else {
        *(uint64_t*)(v10 + 0xd0) = v9;
    }
    uint64_t v11 = *(uint64_t*)(v10 + 0xe0);
    uint64_t v12 = *(uint64_t*)(v10 + 0xd8);
    if (!!((v12 >> 63) & 1)) v11 = ((v12 << 1) >> 0x1f) + 0xdd7b17f80;
    uint64_t v13 = v1 - 0x18;
    *(uint64_t*)v13 = v8;
    uint64_t v14 = v1 - 0x20;
    *(uint64_t*)v14 = v7;
    uint64_t v15 = v1 - 0x10;
    *(uint64_t*)v15 = v9;
    if (v11 == 0 && (v12 & 0x3fffffff) == 0) {
        uint64_t v17;
        uint64_t v18;
        uint64_t v16 = time_Time_Add(v7, &rbx=v17, &rcx=v18) /* arguments inferred */;
        v10 = *(uint64_t*)v6;
        *(uint64_t*)(v10 + 0xd8) = v16;
        *(uint64_t*)(v10 + 0xe0) = v17;
        if (g_193bc50 != 0) {
            runtime_gcWriteBarrierCX(v16) /* arguments inferred */;
            v10 = unknown_rdx_7798f2;
        } else {
            *(uint64_t*)(v10 + 0xe8) = v18;
        }
        v7 = *(uint64_t*)v14;
        v9 = *(uint64_t*)v15;
        v8 = *(uint64_t*)v13;
    }
    uint64_t v19 = *(uint64_t*)(v10 + 0x1d0);
    uint64_t v20 = *(uint64_t*)(v10 + 0x1c8);
    v21 = (!((v20 >> 63) & 1)) ? v19 : ((v20 << 1) >> 0x1f) + 0xdd7b17f80;
    if (v21 != 0 || (v20 & 0x3fffffff) != 0) {
        uint64_t v22 = time_Time_Sub(v7) /* arguments inferred */;
        int64_t v23 = (uint64_t)(((__int128)(int64_t)0x44b82fa09b5a52cc * (__int128)(int64_t)(v22)) >> 64);
        uint64_t v24 = (uint64_t)(v23 >> 28) - (uint64_t)((int64_t)v22 >> 63);
        uint128_t v25 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v5, xmm0=0, src=v24);
        uint128_t v26 = __x86_float_bits64_integer_bits64_from_signed__xmm1(mxcsr=v5, xmm1=0, src=v22 - v24 * 0x3b9aca00);
        uint128_t v27 = __x86_float_bits64_divide__xmm1(mxcsr=v5, xmm1=v26, src=(uint64_t)g_aa9fc8);
        v28 = __x86_float_bits64_add__xmm0(mxcsr=v5, xmm0=v25, src=(uint64_t)v27);
        v7 = *(uint64_t*)v14;
        v9 = *(uint64_t*)v15;
        v10 = *(uint64_t*)v6;
        v8 = *(uint64_t*)v13;
    } else {
        v28 = (uint128_t)g_aa9430;
    }
    *(uint64_t*)(v10 + 0x1c8) = v7;
    *(uint64_t*)(v10 + 0x1d0) = v8;
    if (g_193bc50 != 0) {
        uint64_t v29 = v1 - 0x28;
        *(uint64_t*)v29 = v28;
        runtime_gcWriteBarrierCX(v7) /* arguments inferred */;
        v28 = (uint128_t)*(uint64_t*)v29;
    } else {
        *(uint64_t*)(v10 + 0x1d8) = v9;
    }
    flags_t v30 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm1=0, src=(uint64_t)v28);
    if (__x86_cond_ae(v30)) {
        v28 = (uint128_t)g_aa94b8;
    } else {
        flags_t v31 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm0=v28, src=(uint64_t)g_aa94b8);
        if (!__x86_cond_be(v31)) v28 = (uint128_t)g_aa94b8;
    }
    *(uint64_t*)(v1 - 0x28) = v28;
    main___app__drainEvents(/* unknown arguments */);
    uint64_t *v32 = *(uint64_t **)v6;
    struct s_779800_1 *v33 = (struct s_779800_1 *)*v32;
    uint64_t v34 = v32[0x10];
    if (v32[0x11] != v33->field_28) {
        v35 = (struct s_779800_2 *)*v32;
        v36 = v35->field_20;
        v32[0x11] = v35->field_28;
        if (g_193bc50 != 0) {
            v32 = (uint64_t *)runtime_gcWriteBarrierDX(v32) /* arguments inferred */;
        } else {
            v32[0x10] = v36;
        }
        main___app__layoutEdits(v32) /* arguments inferred */;
    } else {
        if ((uint8_t)runtime_memequal(v33->field_20, v34, v33->field_28) /* arguments inferred */ == 0) {
            v32 = *(uint64_t **)v6;
            v35 = (struct s_779800_2 *)*v32;
            v36 = v35->field_20;
            v32[0x11] = v35->field_28;
            if (g_193bc50 != 0) {
                v32 = (uint64_t *)runtime_gcWriteBarrierDX(v32) /* arguments inferred */;
            } else {
                v32[0x10] = v36;
            }
            main___app__layoutEdits(v32) /* arguments inferred */;
        }
    }
    main___app__pollCreate(*(uint64_t*)v6) /* arguments inferred */;
    struct s_779800_3 *v37 = (struct s_779800_3 *)*(uint64_t*)v6;
    v37->field_98 = v37->field_b0 = 0;
    main___game__update(v37->field_0, *(uint64_t*)v14, *(uint64_t*)v13, *(uint64_t*)v15) /* arguments inferred */;
    uint64_t *v38 = *(uint64_t **)v6;
    uint64_t v39;
    uint64_t v40;
    uint64_t v41;
    main___game__drawScene(*v38, v38[6], *(uint64_t*)v14, *(uint64_t*)v13, *(uint64_t*)v15, v38 + 0x15 /* 0xa8 bytes */, &rdi=v39, &rsi=v40, &r8=v41) /* arguments inferred */;
    uint64_t *v42 = *(uint64_t **)v6;
    struct s_779800_4 *v43 = (struct s_779800_4 *)*v42;
    uint32_t *v44 = v43->field_20;
    uint64_t v45 = v43->field_28;
    if (v45 != 5 || *v44 != 0x6c726f77 || *(uint8_t*)(v44 + 1 /* 4 bytes */) != 0x64) {
        if (v45 != 8 || *(uint64_t*)v44 != 0x7473696c72616863) {
            if (v45 != 6 || *v44 != 0x61657263 || *(uint16_t*)(v44 + 1 /* 4 bytes */) != 0x6574) {
                main___app__drawLogin(v42) /* arguments inferred */;
            } else {
                main___app__drawCreate(v42) /* arguments inferred */;
            }
        } else {
            main___app__drawCharList(v42, 0x7473696c72616863, v45, /*?*/ v39, /*?*/ v40, /*?*/ v41) /* arguments inferred */;
        }
    } else {
        main___app__drawHUD(v42) /* arguments inferred */;
    }
    uint64_t *v46 = *(uint64_t **)v6;
    if (*(uint8_t*)(*v46 + 0x278) != 0) {
        main___app__drawDead(v46) /* arguments inferred */;
        v46 = *(uint64_t **)v6;
    }
    main___app__blit(v46) /* arguments inferred */;
}
