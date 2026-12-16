// assumes: go_internal_amd64 at 4 calls with inferred arguments
uint64_t main_beastLook(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint64_t g_aa9b00, g_aa9b28, g_aa99d8, g_aa94e0;
    uint32_t v20;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rcx;
    uint64_t v5 = rbx;
    uint64_t v6 = rax;
    uint128_t v7 = xmm15;
    uint64_t v8 = mxcsr;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v6;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v6 = *(uint64_t*)(unknown_rsp_78c2ad + 8);
        v5 = *(uint64_t*)(unknown_rsp_78c2ad + 0x10);
        v4 = *(uint64_t*)(unknown_rsp_78c2ad + 0x18);
        v1 = unknown_rsp_78c2ad;
        v2 = unknown_r14_78c2ad;
        v3 = unknown_rbp_78c2ad;
        v7 = unknown_xmm15_78c2ad;
        v8 = unknown_mxcsr_78c2ad;
    }
    uint64_t v9 = v1 - 0x68;
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v10 = v1 + 0x18;
    *(uint64_t*)v10 = v4;
    uint64_t v11 = v1 + 0x10;
    *(uint64_t*)v11 = v5;
    uint64_t v12 = v1 + 8;
    *(uint64_t*)v12 = v6;
    uint64_t v13 = v1 - 0x38;
    *(uint128_t*)v13 = v7;
    uint64_t v14 = v1 - 0x28;
    *(uint128_t*)v14 = v7;
    uint64_t v15 = v1 - 0x18;
    *(uint128_t*)v15 = v7;
    *(uint64_t*)v13 = 0x39454c005f6d75;
    uint64_t v16 = g_aa9b00;
    *(uint64_t*)(v1 - 0x30) = v16;
    *(uint64_t*)v14 = 0x4c3b2c007c6551;
    *(uint64_t*)(v1 - 0x20) = g_aa9b28;
    *(uint64_t*)v15 = 0x3a4a3e005d7161;
    *(uint64_t*)(v1 - 0x10) = v16;
    uint64_t v17 = 0;
    uint64_t v18 = 0;
    while ((int64_t)v5 > (int64_t)v17) {
        uint8_t v19 = *(uint8_t*)(v6 + v17);
        v20 = v19;
        if (v19 >= 0x80) {
            uint64_t v21 = v1 - 0x48;
            *(uint64_t*)v21 = v18;
            uint32_t v22 = runtime_decoderune(v6, v5, &rbx=v17) /* arguments inferred */;
            v4 = *(uint64_t*)v10;
            v18 = *(uint64_t*)v21;
            v20 = v22;
            v6 = *(uint64_t*)v12;
            v5 = *(uint64_t*)v11;
        } else {
            v17 = v17 + 1;
        }
        v18 = (uint16_t)((uint64_t)(int32_t)v20 + v18 * 0x83);
    }
    uint64_t v23 = (uint64_t)(((__int128)(int64_t)0xaaaaaaaaaaaaaaab * (__int128)(int64_t)(v18)) >> 64);
    uint64_t v24 = (uint64_t)((int64_t)(v23 + v18) >> 1) - (uint64_t)((int64_t)v18 >> 63);
    uint64_t v25 = v18 - (v24 + v24 * 2);
    if (v25 >= 3) {
        runtime_panicIndex(v25, v5, 3) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v26 = v9 + (v25 << 4);
    uint64_t v27 = v1 - 0x4c;
    *(uint32_t*)v27 = *(uint32_t*)(v26 + 0x30);
    uint32_t v28 = *(uint32_t*)(v26 + 0x34);
    *(uint32_t*)(v1 - 0x50) = v28;
    *(uint64_t*)(v1 - 0x40) = *(uint64_t*)(v26 + 0x38);
    *(uint64_t*)v9 = g_aa99d8;
    uint128_t v29 = __x86_float_bits64_integer_bits64_from_signed__xmm1(mxcsr=v8, xmm1=0, src=v4);
    uint128_t v30 = __x86_float_bits64_multiply__xmm1(mxcsr=v8, xmm1=v29, src=(uint64_t)g_aa94e0);
    *(uint64_t*)(v1 - 0x60) = v30;
    math_archMin(v25 << 4, v28, v4) /* arguments inferred */;
    return *(uint32_t*)v27;
}
