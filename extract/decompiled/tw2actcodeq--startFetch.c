struct s_627360_1 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 19 calls with inferred arguments
uint64_t main_startFetch(uint64_t rax) {
    extern uint32_t g_bf6484, g_bf69a0;
    extern uint64_t g_bf6560, g_ba09c0, g_ba09c8, g_ba09d0, g_bf6530, g_bf6558, g_b9f1c0, g_bf6520, g_b9f110, g_70fe40, g_70fdd0;
    uint64_t v6, v9, v25;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = mxcsr;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_627668 + 8);
        v1 = unknown_rsp_627668;
        v2 = unknown_r14_627668;
        v3 = unknown_rbp_627668;
        v5 = unknown_mxcsr_627668;
    }
    *(uint64_t*)(v1 - 8) = v3;
    if (g_bf6484 == 1) {
        v6 = g_bf6560;
        if (v6 == 0) return v6;
        return main_setText(v6, &g_69e255, 0x18) /* arguments inferred */;
    }
    uint64_t v7 = g_ba09c0;
    uint64_t v8 = g_ba09c8;
    v9 = (!((v7 >> 63) & 1)) ? v8 : ((v7 << 1) >> 0x1f) + 0xdd7b17f80;
    uint64_t v10 = v1 + 8;
    *(uint64_t*)v10 = v4;
    if (v9 != 0 || (v7 & 0x3fffffff) != 0) {
        uint64_t v11 = time_Since(v7, v8, g_ba09d0) /* arguments inferred */;
        uint64_t v12 = 0xb2d05e00 - v11;
        if ((int64_t)v12 > 0) {
            uint64_t v13 = v1 - 0x18;
            *(uint128_t*)v13 = unknown_xmm15_627409;
            int64_t v14 = (uint64_t)(((__int128)(int64_t)0x44b82fa09b5a52cc * (__int128)(int64_t)(v12)) >> 64);
            uint64_t v15 = (uint64_t)(v14 >> 28);
            uint64_t v16 = v11 + v15 * 0x3b9aca00;
            uint64_t v17 = 0xb2d05e00 - v16;
            uint128_t v18 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v5, xmm0=0, src=v15);
            uint128_t v19 = __x86_float_bits64_integer_bits64_from_signed__xmm1(mxcsr=v5, xmm1=0, src=v17);
            uint128_t v20 = __x86_float_bits64_divide__xmm1(mxcsr=v5, xmm1=v19, src=(uint64_t)g_70fe40);
            uint128_t v21 = __x86_float_bits64_add__xmm1(mxcsr=v5, xmm1=v20, src=(uint64_t)v18);
            uint128_t v22 = __x86_float_bits64_add__xmm0(mxcsr=v5, xmm0=(uint128_t)g_70fdd0, src=(uint64_t)v21);
            uint64_t v23 = __x86_float_bits64_integer_bits64_to_signed_truncate__rax(mxcsr=v5, src=(uint64_t)v22);
            uint64_t v24 = runtime_convT64(v23, v17, v16) /* arguments inferred */;
            *(uint64_t*)v13 = (uint64_t)&g_64d180;
            *(uint64_t*)(v1 - 0x10) = v24;
            v25 = fmt_Sprintf(&g_6aa318, 0x48, v13, 1, 1) /* arguments inferred */;
            if (g_bf6560 != 0) v25 = main_setText(g_bf6560, v25) /* arguments inferred */;
            return v25;
        }
    }
    main_getText(g_bf6530) /* arguments inferred */;
    uint64_t v27;
    uint64_t v26 = main_getText(g_bf6558, &rbx=v27) /* arguments inferred */;
    if (v27 == 0) {
        if (g_bf6560 != 0) main_setText(g_bf6560, &g_69a164, 0xf) /* arguments inferred */;
        uint64_t v28 = runtime_newobject(&g_64ee40) /* arguments inferred */;
        *(uint64_t*)v28 = g_bf6558;
        return syscall___LazyProc__Call(g_b9f1c0, v28, 1, 1) /* arguments inferred */;
    }
    uint64_t v29 = v1 - 0x28;
    *(uint64_t*)v29 = v27;
    uint64_t v30 = v1 - 0x20;
    *(uint64_t*)v30 = v26;
    uint64_t v31 = g_bf6484;
    g_bf6484 = 1;
    uint64_t v33;
    uint64_t v34;
    uint64_t v32 = time_Now(v31, &rbx=v33, &rcx=v34) /* arguments inferred */;
    g_ba09c0 = v32;
    g_ba09c8 = v33;
    if (g_bf69a0 != 0) {
        runtime_gcWriteBarrierCX(v32) /* arguments inferred */;
    } else {
        g_ba09d0 = v34;
    }
    struct s_627360_1 *v35 = (struct s_627360_1 *)runtime_newobject(&g_64f560) /* arguments inferred */;
    v35->field_0 = g_bf6520;
    v35->field_8 = 0;
    uint64_t v36;
    syscall___LazyProc__Call(g_b9f110, v35, 2, 2, &rdi=v36) /* arguments inferred */;
    if (g_bf6560 != 0) main_setText(g_bf6560, &g_69a146, 0xf, /*?*/ v36) /* arguments inferred */;
    uint64_t *v37 = (uint64_t *)runtime_newobject(&g_677b60) /* arguments inferred */;
    *v37 = (uint64_t)main_startFetch_func1 /* 0x627680 */;
    v37[2] = 9;
    v37[1] = (uint64_t)&g_697d03;
    v37[4] = *(uint64_t*)v29;
    if (g_bf69a0 != 0) {
        v37 = (uint64_t *)runtime_gcWriteBarrierCX(v37) /* arguments inferred */;
    } else {
        v37[3] = *(uint64_t*)v30;
    }
    v37[5] = *(uint64_t*)v10;
    return runtime_newproc(v37) /* arguments inferred */;
}
