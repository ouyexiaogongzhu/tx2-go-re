struct s_8c3100_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c3100_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c3100_3 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 8 calls with inferred arguments
uint64_t main___gmServer__mux_func14_1(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi) {
    uint64_t v12;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint128_t v4 = xmm15;
    uint32_t v5 = rax;
    uint64_t v6 = rbx;
    uint64_t v7 = rcx;
    uint64_t v8 = rdi;
    uint64_t v9 = rsi;
    uint64_t v10 = rdx;
    uint64_t v11 = mxcsr;
    while (true) {
        v12 = v1 - 0x40;
        if (v12 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint32_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v6;
        *(uint64_t*)(v1 + 0x18) = v7;
        *(uint64_t*)(v1 + 0x20) = v8;
        *(uint64_t*)(v1 + 0x28) = v9;
        runtime_morestack(/* unknown arguments */);
        v5 = *(uint32_t*)(unknown_rsp_8c33b1 + 8);
        v6 = *(uint64_t*)(unknown_rsp_8c33b1 + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_8c33b1 + 0x18);
        v8 = *(uint64_t*)(unknown_rsp_8c33b1 + 0x20);
        v9 = *(uint64_t*)(unknown_rsp_8c33b1 + 0x28);
        v1 = unknown_rsp_8c33b1;
        v2 = unknown_r14_8c33b1;
        v3 = unknown_rbp_8c33b1;
        v4 = unknown_xmm15_8c33b1;
        v10 = unknown_rdx_8c33b1;
        v11 = unknown_mxcsr_8c33b1;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v13 = v1 - 0x18;
    *(uint128_t*)v13 = v4;
    uint64_t v14 = v1 - 0x61;
    *(uint8_t*)v14 = 0;
    uint64_t v15 = v1 + 8;
    *(uint32_t*)v15 = v5;
    uint64_t v16 = v1 + 0x10;
    *(uint64_t*)v16 = v6;
    uint64_t v17 = v1 + 0x18;
    *(uint64_t*)v17 = v7;
    uint64_t v18 = v1 + 0x20;
    *(uint64_t*)v18 = v8;
    uint64_t v19 = v1 + 0x28;
    *(uint64_t*)v19 = v9;
    uint64_t v20 = v1 - 0x58;
    *(uint64_t*)v20 = *(uint64_t*)(v10 + 0x30);
    uint64_t v21 = v1 - 0x50;
    uint64_t v22 = *(uint64_t*)(v10 + 0x10);
    uint64_t v23 = *(uint64_t*)(v10 + 0x18);
    uint64_t v24 = *(uint64_t*)(v10 + 0x20);
    uint64_t v25 = *(uint64_t*)(v10 + 0x28);
    *(uint64_t*)v21 = *(uint64_t*)(v10 + 0x38);
    *(uint64_t*)v12 = *(uint64_t*)(v10 + 0x40);
    uint64_t v26 = v1 - 0x48;
    *(uint64_t*)v26 = *(uint64_t*)(v10 + 0x48);
    uint64_t v27 = v1 - 0x28;
    uint64_t v28 = *(uint64_t*)(v10 + 8);
    *(uint128_t*)v27 = v4;
    *(uint64_t*)v27 = (uint64_t)main___gmServer__mux_func14_1_1 /* 0x8c3440 */;
    *(uint64_t*)(v1 - 0x20) = v28;
    uint64_t v29 = v1 - 0x10;
    *(uint64_t*)v29 = v27;
    *(uint8_t*)v14 = 1;
    *(uint64_t*)(v1 - 0xc0) = v23;
    *(uint64_t*)(v1 - 0xb8) = v24;
    *(uint64_t*)(v1 - 0xb0) = v25;
    uint64_t v30;
    main___gmServer__postOne(v22, *(uint32_t*)v15, *(uint64_t*)v16, *(uint64_t*)v17, *(uint64_t*)v18, *(uint64_t*)v19, &g_955a22, 0x11, *(uint64_t*)v16, &rbx=v30) /* arguments inferred */;
    uint64_t v31 = v1 - 0x60;
    *(uint64_t*)v31 = v30;
    uint32_t *v32 = *(uint32_t **)v20;
    uint32_t v33 = *v32;
    bool v34 = v33 == 0;
    *v32 = v34 ? 1 : v33;
    if (!v34) {
        sync___Mutex__lockSlow(v32) /* arguments inferred */;
        v32 = *(uint32_t **)v20;
    }
    uint64_t v35 = v1 - 0x38;
    *(uint128_t*)v35 = unknown_xmm15_8c3225;
    *(uint64_t*)v35 = (uint64_t)main___gmServer__mux_func14_1_2 /* 0x8c33e0 */;
    *(uint64_t*)(v1 - 0x30) = (uint64_t)v32;
    *(uint64_t*)v13 = v35;
    *(uint8_t*)v14 = 3;
    struct s_8c3100_1 *v36 = (struct s_8c3100_1 *)runtime_mapaccess1_faststr(&g_8fd7e0) /* arguments inferred */;
    uint8_t *v37 = v36->field_8;
    if (v36->field_0 == (uint64_t)&g_8ea1c0 && *v37 != 0) {
        uint64_t *v38 = *(uint64_t **)v21;
        *v38 = *v38 + 1;
        struct s_8c3100_2 *v39 = (struct s_8c3100_2 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v31, &g_94e17e, 7, (uint64_t)&g_8ea1c0) /* arguments inferred */;
        uint64_t *v40 = v39->field_8;
        if (v39->field_0 == (uint64_t)&g_8eab00) {
            uint64_t v41 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v11, src=(uint64_t)*v40);
            uint64_t *v42 = *(uint64_t **)v12;
            *v42 = *v42 + v41;
        }
        struct s_8c3100_3 *v43 = (struct s_8c3100_3 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v31, &g_94cf51, 5, (uint64_t)&g_8eab00) /* arguments inferred */;
        uint64_t *v44 = v43->field_8;
        if (v43->field_0 == (uint64_t)&g_8eab00) {
            uint64_t v45 = __x86_float_bits64_integer_bits64_to_signed_truncate__rax(mxcsr=v11, src=(uint64_t)*v44);
            uint64_t *v46 = *(uint64_t **)v26;
            *v46 = *v46 + v45;
        }
    }
    *(uint8_t*)v14 = 1;
    uint64_t v47 = *(uint64_t*)(*(uint64_t*)v13);
    ((uint64_t (*)())v47)(v47) /* arguments inferred */;
    *(uint8_t*)v14 = 0;
    uint64_t v48 = *(uint64_t*)(*(uint64_t*)v29);
    return ((uint64_t (*)())v48)(v48) /* arguments inferred */;
}
