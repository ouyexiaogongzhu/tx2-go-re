// assumes: go_internal_amd64 at 8 calls with inferred arguments
uint64_t main_probeVerdict() {
    extern uint64_t g_59c758;
    uint64_t v8, v9, v10, v11, v12, v15, v16, v17;
    uint128_t v13, v14;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint128_t v4 = xmm15;
    uint64_t v5 = mxcsr;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_527a41;
        v2 = unknown_r14_527a41;
        v3 = unknown_rbp_527a41;
        v4 = unknown_xmm15_527a41;
        v5 = unknown_mxcsr_527a41;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v6 = v1 + 0xc8;
    uint64_t v7 = *(uint64_t*)v6;
    if ((int64_t)v7 <= 0) {
        v8 = v1 + 0xd0;
        if ((int64_t)*(uint64_t*)v8 <= 0 || *(uint8_t*)(v1 + 0x58) == 0) return 0;
        v9 = v1 + 0x38;
        if ((int64_t)*(uint64_t*)v9 < (int64_t)v7) return 0;
        v10 = v1 - 0x38;
        *(uint128_t*)v10 = v4;
        v11 = v1 - 0x28;
        *(uint128_t*)v11 = v4;
        v12 = v1 - 0x18;
        *(uint128_t*)v12 = v4;
        v13 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v5, xmm0=0, src=*(uint64_t*)(v1 + 0x50));
        v14 = __x86_float_bits64_divide__xmm0(mxcsr=v5, xmm0=v13, src=(uint64_t)g_59c758);
        v15 = runtime_convT64(v14) /* arguments inferred */;
        *(uint64_t*)v10 = (uint64_t)&g_53a700;
        *(uint64_t*)(v1 - 0x30) = v15;
        v16 = runtime_convT64(*(uint64_t*)v9) /* arguments inferred */;
        *(uint64_t*)v11 = (uint64_t)&g_53ae00;
        *(uint64_t*)(v1 - 0x20) = v16;
        v17 = runtime_convT64(*(uint64_t*)v8) /* arguments inferred */;
        *(uint64_t*)v12 = (uint64_t)&g_53ae00;
        *(uint64_t*)(v1 - 0x10) = v17;
        fmt_Sprintf(&g_570671, 0x70, v10, 3, 3) /* arguments inferred */;
        return 1;
    }
    uint64_t v18 = v1 + 0x30;
    if ((int64_t)*(uint64_t*)v18 < (int64_t)v7) {
        v8 = v1 + 0xd0;
        if ((int64_t)*(uint64_t*)v8 <= 0 || *(uint8_t*)(v1 + 0x58) == 0) return 0;
        v9 = v1 + 0x38;
        if ((int64_t)*(uint64_t*)v9 < (int64_t)v7) return 0;
        v10 = v1 - 0x38;
        *(uint128_t*)v10 = v4;
        v11 = v1 - 0x28;
        *(uint128_t*)v11 = v4;
        v12 = v1 - 0x18;
        *(uint128_t*)v12 = v4;
        v13 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v5, xmm0=0, src=*(uint64_t*)(v1 + 0x50));
        v14 = __x86_float_bits64_divide__xmm0(mxcsr=v5, xmm0=v13, src=(uint64_t)g_59c758);
        v15 = runtime_convT64(v14) /* arguments inferred */;
        *(uint64_t*)v10 = (uint64_t)&g_53a700;
        *(uint64_t*)(v1 - 0x30) = v15;
        v16 = runtime_convT64(*(uint64_t*)v9) /* arguments inferred */;
        *(uint64_t*)v11 = (uint64_t)&g_53ae00;
        *(uint64_t*)(v1 - 0x20) = v16;
        v17 = runtime_convT64(*(uint64_t*)v8) /* arguments inferred */;
        *(uint64_t*)v12 = (uint64_t)&g_53ae00;
        *(uint64_t*)(v1 - 0x10) = v17;
        fmt_Sprintf(&g_570671, 0x70, v10, 3, 3) /* arguments inferred */;
        return 1;
    }
    uint64_t v19 = v1 - 0x58;
    *(uint128_t*)v19 = v4;
    uint64_t v20 = v1 - 0x48;
    *(uint128_t*)v20 = v4;
    uint64_t v21 = runtime_convT64(*(uint64_t*)v18) /* arguments inferred */;
    *(uint64_t*)v19 = (uint64_t)&g_53ae00;
    *(uint64_t*)(v1 - 0x50) = v21;
    uint64_t v22 = runtime_convT64(*(uint64_t*)v6) /* arguments inferred */;
    *(uint64_t*)v20 = (uint64_t)&g_53ae00;
    *(uint64_t*)(v1 - 0x40) = v22;
    fmt_Sprintf(&g_56ea8c, 0x31, v19, 2, 2) /* arguments inferred */;
    return 1;
}
