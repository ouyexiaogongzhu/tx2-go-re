struct s_8c7f20_1 {
    uint64_t field_0;
    uint64_t field_8;
    struct s_8c7f20_2 *field_10;
};
struct s_8c7f20_2 {
    uint8_t pad_0[0x60];
    uint64_t field_60;
    uint64_t field_68;
};
struct s_8c7f20_3 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c7f20_4 {
    uint8_t pad_0[0x38];
    uint64_t field_38;
    uint64_t field_40;
};
// assumes: go_internal_amd64 at 16 calls with inferred arguments
uint64_t main___gmServer__accessLog_func1(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint32_t g_e0ff30;
    extern uint64_t g_aaa178;
    uint64_t v9, v35, v36;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    uint64_t v6 = rcx;
    uint64_t v7 = rdx;
    uint64_t v8 = mxcsr;
    while (true) {
        v9 = v1 - 0x70;
        if (v9 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v6;
        runtime_morestack(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_8c8269 + 8);
        v5 = *(uint64_t*)(unknown_rsp_8c8269 + 0x10);
        v6 = *(uint64_t*)(unknown_rsp_8c8269 + 0x18);
        v1 = unknown_rsp_8c8269;
        v2 = unknown_r14_8c8269;
        v3 = unknown_rbp_8c8269;
        v7 = unknown_rdx_8c8269;
        v8 = unknown_mxcsr_8c8269;
    }
    uint64_t v10 = v1 - 8;
    *(uint64_t*)v10 = v3;
    *(uint64_t*)(v1 + 8) = v4;
    *(uint64_t*)v9 = v4;
    uint64_t v11 = v1 + 0x10;
    *(uint64_t*)v11 = v5;
    uint64_t v12 = v1 + 0x18;
    *(uint64_t*)v12 = v6;
    uint64_t v13 = *(uint64_t*)(v7 + 8);
    uint64_t v14 = v1 - 0xb8;
    *(uint64_t*)v14 = v13;
    uint64_t v15 = *(uint64_t*)(v7 + 0x18);
    uint64_t v16 = v1 - 0x80;
    *(uint64_t*)v16 = v15;
    uint64_t v17 = v1 - 0x88;
    *(uint64_t*)v17 = *(uint64_t*)(v7 + 0x10);
    uint64_t v18 = runtime_newobject(&g_9279a0, v5, v6, v15, v13) /* arguments inferred */;
    uint64_t v19 = v1 - 0x98;
    *(uint64_t*)v19 = v18;
    *(uint64_t*)(v18 + 0x10) = 0;
    *(uint8_t*)(v18 + 0x18) = 0;
    *(uint64_t*)v18 = *(uint64_t*)v9;
    if (g_e0ff30 != 0) {
        v18 = runtime_gcWriteBarrierCX(v18) /* arguments inferred */;
    } else {
        *(uint64_t*)(v18 + 8) = *(uint64_t*)v11;
    }
    uint64_t v21;
    uint64_t v22;
    uint64_t v20 = time_Now(v18, &rbx=v21, &rcx=v22) /* arguments inferred */;
    uint64_t v23 = v1 - 0xa0;
    *(uint64_t*)v23 = v20;
    uint64_t v24 = v1 - 0xa8;
    *(uint64_t*)v24 = v21;
    uint64_t v25 = v1 - 0x78;
    *(uint64_t*)v25 = v22;
    ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v14 + 0x18))(*(uint64_t*)v17, &g_aae0b8, *(uint64_t*)v19, *(uint64_t*)v12) /* arguments inferred */;
    uint64_t v26 = v1 - 0xb0;
    *(uint64_t*)v26 = *(uint64_t*)(*(uint64_t*)v19 + 0x10);
    uint64_t v27 = time_Since(*(uint64_t*)v23, *(uint64_t*)v24, *(uint64_t*)v25) /* arguments inferred */;
    uint64_t v28 = *(uint64_t*)v26 == 0 ? 0xc8 : *(uint64_t*)v26;
    struct s_8c7f20_1 *v29 = (struct s_8c7f20_1 *)*(uint64_t*)v12;
    uint32_t *v30 = v29->field_0;
    uint64_t v31;
    int64_t v32;
    __x86_wide_multiply_bits64_signed__rax__rdx(rax=0x4189374bc6a7ef9e, src=v27, &v31, &v32);
    if (v29->field_8 != 4 || *v30 != 0x54534f50) {
        if ((int64_t)v28 < 0x190) return v31;
    }
    uint64_t v33 = v1 - 0xc8;
    *(uint64_t*)v33 = (uint64_t)(v32 >> 8) - (uint64_t)((int64_t)v27 >> 63);
    *(uint64_t*)v26 = v28;
    struct s_8c7f20_2 *v34 = v29->field_10;
    if (v34->field_68 != 0) {
        v35 = runtime_concatstring2(0, &g_94c00f, 1, v34->field_60, v34->field_68, v34->field_60, &rbx=v36) /* arguments inferred */;
        v28 = *(uint64_t*)v26;
    } else {
        v35 = 0;
        v36 = 0;
    }
    uint64_t v37 = v1 - 0x90;
    *(uint64_t*)v37 = v35;
    uint64_t v38 = v1 - 0xc0;
    *(uint64_t*)v38 = v36;
    uint64_t v39 = v1 - 0x68;
    *(uint64_t*)(v1 - 0x100) = v10;
    sub_46364b(v35) /* arguments inferred */;
    uint64_t v40 = runtime_convTstring((uint64_t)((int64_t)v28 >= 0x190 ? (uint64_t)&g_9525cd : (uint64_t)&g_9525c0), 0xd, v28) /* arguments inferred */;
    *(uint64_t*)v39 = (uint64_t)&g_8ec380;
    *(uint64_t*)(v1 - 0x60) = v40;
    struct s_8c7f20_3 *v41 = (struct s_8c7f20_3 *)*(uint64_t*)v12;
    uint64_t v42 = runtime_convTstring(v41->field_0, v41->field_8, (uint64_t)&g_8ec380) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x58) = (uint64_t)&g_8ec380;
    *(uint64_t*)(v1 - 0x50) = v42;
    struct s_8c7f20_4 *v43 = (struct s_8c7f20_4 *)*(uint64_t*)(*(uint64_t*)v12 + 0x10);
    uint64_t v44 = runtime_convTstring(v43->field_38, v43->field_40, (uint64_t)&g_8ec380) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x48) = (uint64_t)&g_8ec380;
    *(uint64_t*)(v1 - 0x40) = v44;
    uint64_t v45 = runtime_convTstring(*(uint64_t*)v37, *(uint64_t*)v38, (uint64_t)&g_8ec380) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x38) = (uint64_t)&g_8ec380;
    *(uint64_t*)(v1 - 0x30) = v45;
    uint64_t v46 = runtime_convT64(*(uint64_t*)v26) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x28) = (uint64_t)&g_8eba80;
    *(uint64_t*)(v1 - 0x20) = v46;
    uint128_t v47 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v8, xmm0=0, src=*(uint64_t*)v33);
    uint128_t v48 = __x86_float_bits64_divide__xmm0(mxcsr=v8, xmm0=v47, src=(uint64_t)g_aaa178);
    uint64_t v49 = runtime_convT64(v48) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x18) = (uint64_t)&g_8eab00;
    *(uint64_t*)(v1 - 0x10) = v49;
    uint64_t v50 = fmt_Sprintf(&g_964ea1, 0x1d, v39, 6, 6) /* arguments inferred */;
    return tx2_internal_logg___Logger__Info(*(uint64_t*)(*(uint64_t*)v16), v50) /* arguments inferred */;
}
