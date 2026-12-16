// assumes: go_internal_amd64 at 4 calls with inferred arguments
/*double*/ uint64_t main___game__nearestStone(uint64_t rax) {
    extern uint64_t g_aaa338, g_aa9cf8, g_aaa390, g_aa9e20, g_aa9c88, g_aa9b50, g_aa9d38, g_aa9b48, g_aa9e28, g_aaa4d0, g_aa9c80, g_aa9dc0, g_aaa4e8, g_aa9c08, g_aaa478, g_aa9bb8, g_aa9a40, g_aaa4f0, g_aaa058;
    uint64_t v6;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = mxcsr;
    while (true) {
        v6 = v1 - 0x70;
        if (v6 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_79ed46 + 8);
        v1 = unknown_rsp_79ed46;
        v2 = unknown_r14_79ed46;
        v3 = unknown_rbp_79ed46;
        v5 = unknown_mxcsr_79ed46;
    }
    uint64_t v7 = v1 - 0xf0;
    uint64_t v8 = v1 - 8;
    *(uint64_t*)v8 = v3;
    uint64_t v9 = v1 + 8;
    *(uint64_t*)v9 = v4;
    uint64_t v10 = v1 - 0xa0;
    uint64_t v11 = v1 - 0xd0;
    *(uint64_t*)(v1 - 0x100) = v8;
    sub_462ad9(v4) /* arguments inferred */;
    *(uint64_t*)v10 = g_aaa338;
    *(uint64_t*)(v1 - 0x98) = g_aa9cf8;
    uint64_t v12 = v1 - 0x90;
    *(uint64_t*)v12 = g_aaa390;
    *(uint64_t*)(v1 - 0x88) = g_aa9e20;
    *(uint64_t*)(v1 - 0x80) = g_aa9c88;
    *(uint64_t*)(v1 - 0x78) = g_aa9b50;
    *(uint64_t*)v6 = g_aa9d38;
    *(uint64_t*)(v1 - 0x68) = g_aa9b48;
    *(uint64_t*)(v1 - 0x60) = g_aa9e28;
    *(uint64_t*)(v1 - 0x58) = g_aaa4d0;
    *(uint64_t*)(v1 - 0x50) = g_aa9c80;
    *(uint64_t*)(v1 - 0x48) = g_aa9dc0;
    *(uint64_t*)(v1 - 0x40) = g_aaa4e8;
    *(uint64_t*)(v1 - 0x38) = g_aa9c08;
    *(uint64_t*)(v1 - 0x30) = g_aaa478;
    *(uint64_t*)(v1 - 0x28) = g_aa9bb8;
    *(uint64_t*)(v1 - 0x20) = g_aa9a40;
    *(uint64_t*)(v1 - 0x18) = g_aaa4f0;
    uint128_t v13 = (uint128_t)*(uint64_t*)v10;
    uint128_t v14 = (uint128_t)*(uint64_t*)v12;
    uint128_t v15 = (uint128_t)g_aaa058;
    uint64_t v16 = 0;
    while (true) {
        uint64_t v17 = v1 - 0xc8;
        *(uint64_t*)v17 = v15;
        uint64_t v18 = v1 - 0xd8;
        *(uint64_t*)v18 = v14;
        *(uint64_t*)v11 = v13;
        uint64_t v19 = v1 - 0xc0;
        *(uint64_t*)v19 = v16;
        uint64_t v20 = v1 - 0x10;
        *(uint64_t*)v20 = v10;
        uint64_t v21 = v1 - 0xb8;
        uint64_t v24;
        uint64_t v23;
        uint64_t v22 = runtime_memmove(v21, v10, 0x18, &rbx=v24, &rcx=v23) /* arguments inferred */;
        uint128_t v25 = __x86_float_bits64_subtract__xmm0(mxcsr=v5, xmm0=(uint128_t)*(uint64_t*)v21, src=*(uint64_t*)(*(uint64_t*)v9 + 0xa0));
        uint64_t v26 = v1 - 0xa8;
        uint128_t v27 = __x86_float_bits64_subtract__xmm1(mxcsr=v5, xmm1=(uint128_t)*(uint64_t*)v26, src=*(uint64_t*)(*(uint64_t*)v9 + 0xb0));
        *(uint64_t*)v7 = v25;
        *(uint64_t*)(v1 - 0xe8) = v27;
        math_archHypot(v22, /*?*/ v24, /*?*/ v23) /* arguments inferred */;
        v15 = (uint128_t)*(uint64_t*)(v1 - 0xe0);
        flags_t v28 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm1=(uint128_t)*(uint64_t*)v17, src=(uint64_t)v15);
        if (__x86_cond_be(v28)) {
            v14 = (uint128_t)*(uint64_t*)v18;
            v13 = (uint128_t)*(uint64_t*)v11;
            v15 = (uint128_t)*(uint64_t*)v17;
        } else {
            v13 = (uint128_t)*(uint64_t*)v21;
            v14 = (uint128_t)*(uint64_t*)v26;
        }
        v16 = *(uint64_t*)v19 + 1;
        if ((int64_t)v16 >= 6) return /*double*/ (uint64_t)v13;
        v10 = *(uint64_t*)v20 + 0x18;
    }
}
