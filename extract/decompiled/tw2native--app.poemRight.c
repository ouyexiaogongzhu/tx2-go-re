// assumes: go_internal_amd64 at 11 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main___app__poemRight(uint64_t rax) {
    extern uint32_t g_193bc50;
    extern uint64_t g_aa9688, g_aa9ed8, g_aa94c8, g_aa9720;
    uint64_t v6, v15;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = mxcsr;
    while (true) {
        v6 = v1 - 0xc8;
        if (v6 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_7a4e02 + 8);
        v1 = unknown_rsp_7a4e02;
        v2 = unknown_r14_7a4e02;
        v3 = unknown_rbp_7a4e02;
        v5 = unknown_mxcsr_7a4e02;
    }
    uint64_t v7 = v1 - 8;
    *(uint64_t*)v7 = v3;
    uint64_t v8 = v1 + 8;
    *(uint64_t*)v8 = v4;
    uint64_t v9 = main_inkFonts(v4) /* arguments inferred */;
    uint64_t v10 = *(uint64_t*)v8;
    uint64_t v11 = v10 + 0xf8;
    uint64_t v12 = *(uint64_t*)v11;
    uint64_t v13 = v10 + 0x100;
    uint64_t v14 = *(uint64_t*)v13;
    if (!!((v12 >> 63) & 1)) v14 = ((v12 << 1) >> 0x1f) + 0xdd7b17f80;
    if (v14 != 0 || (v12 & 0x3fffffff) != 0) {
        v15 = 0xdd7b17f80;
    } else {
        uint64_t v16 = *(uint64_t*)(v10 + 0xd0);
        *(uint64_t*)v11 = *(uint64_t*)(v10 + 0xc0);
        *(uint64_t*)v13 = *(uint64_t*)(v10 + 0xc8);
        if (g_193bc50 != 0) {
            runtime_gcWriteBarrierDX(v9, &rcx=v10, &r10=v15) /* arguments inferred */;
        } else {
            *(uint64_t*)(v10 + 0x108) = v16;
            v15 = 0xdd7b17f80;
        }
    }
    uint64_t v17 = *(uint64_t*)(v10 + 0xc8);
    uint64_t v18 = *(uint64_t*)(v10 + 0xc0);
    if (!!((v18 >> 63) & 1)) v17 = v15 + ((v18 << 1) >> 0x1f);
    uint64_t v19 = *(uint64_t*)(v10 + 0x100);
    uint64_t v20 = *(uint64_t*)(v10 + 0xf8);
    uint64_t v21 = (int32_t)((uint32_t)v18 & 0x3fffffff);
    uint64_t v22;
    int64_t v23;
    __x86_wide_multiply_bits64_signed__rax__rdx(rax=0x431bde82d7b634db, src=v21, &v22, &v23);
    uint64_t v24 = (uint64_t)(v23 >> 18) - (uint64_t)((int64_t)v21 >> 63) + v17 * 0x3e8;
    if (!!((v20 >> 63) & 1)) v19 = ((v20 << 1) >> 0x1f) + v15;
    uint64_t v25 = v1 - 0xd8;
    uint64_t v26 = v1 - 0x108;
    uint64_t v27 = v1 - 0x158;
    *(uint64_t*)v27 = v7;
    uint64_t v29;
    uint64_t v28;
    sub_462af0(v22, &rbx=v29, &rsi=v28) /* arguments inferred */;
    *(uint64_t*)v25 = *(uint64_t*)(v10 + 0x30);
    *(uint64_t*)(v1 - 0xd0) = v28;
    *(uint64_t*)v6 = v29;
    *(uint64_t*)(v1 - 0xc0) = 0xe9dcc2001d2127;
    *(uint64_t*)(v1 - 0xb8) = g_aa9688;
    uint128_t v30 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v5, xmm0=0, src=v24 - 0x3883122cd800);
    uint128_t v31 = (uint128_t)g_aa9ed8;
    uint128_t v32 = __x86_float_bits64_divide__xmm0(mxcsr=v5, xmm0=v30, src=(uint64_t)v31);
    *(uint64_t*)(v1 - 0xb0) = v32;
    uint64_t v33 = v19 * 0x3e8;
    uint64_t v34 = (uint32_t)v20 & 0x3fffffff;
    uint64_t v35 = (int32_t)v34;
    uint64_t v36;
    int64_t v37;
    __x86_wide_multiply_bits64_signed__rax__rdx(rax=0x431bde82d7b634db, src=v35, &v36, &v37);
    uint64_t v38 = (uint64_t)((int64_t)v35 >> 63);
    uint128_t v39 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v5, xmm0=0, src=(uint64_t)(v37 >> 18) - v38 + v33 - 0x3883122cd800);
    uint128_t v40 = __x86_float_bits64_divide__xmm0(mxcsr=v5, xmm0=v39, src=(uint64_t)v31);
    *(uint64_t*)(v1 - 0xa8) = v40;
    *(uint64_t*)(v1 - 0xa0) = g_aa94c8;
    *(uint64_t*)(v1 - 0x98) = g_aa9720;
    uint64_t v41 = v1 - 0x88;
    *(uint64_t*)v27 = *(uint64_t*)v27;
    sub_462ae2(v36, v33) /* arguments inferred */;
    *(uint64_t*)v41 = (uint64_t)&g_80a0f4;
    *(uint64_t*)(v1 - 0x80) = 0x15;
    *(uint64_t*)(v1 - 0x78) = (uint64_t)&g_80a109;
    *(uint64_t*)(v1 - 0x70) = 0x15;
    *(uint64_t*)(v1 - 0x68) = (uint64_t)&g_80a172;
    *(uint64_t*)(v1 - 0x60) = 0x15;
    *(uint64_t*)(v1 - 0x58) = (uint64_t)&g_80a0df;
    *(uint64_t*)(v1 - 0x50) = 0x15;
    *(uint64_t*)(v1 - 0x48) = (uint64_t)&g_80a15d;
    *(uint64_t*)(v1 - 0x40) = 0x15;
    *(uint64_t*)(v1 - 0x38) = (uint64_t)&g_80a0a0;
    *(uint64_t*)(v1 - 0x30) = 0x15;
    *(uint64_t*)(v1 - 0x28) = (uint64_t)&g_80a205;
    *(uint64_t*)(v1 - 0x20) = 0x15;
    *(uint64_t*)(v1 - 0x18) = (uint64_t)&g_80a187;
    *(uint64_t*)(v1 - 0x10) = 0x15;
    uint64_t v42 = *(uint64_t*)(v10 + 0x38);
    uint64_t v43 = v1 - 0xe8;
    *(uint64_t*)v43 = v42;
    uint64_t v44 = v1 - 0x110;
    *(uint64_t*)v44 = v42 - 0x2e;
    uint64_t v45 = main___poemPen__glyph(v25, v42 - 0x2e, 0x2e, 0x15, &g_7fb1a3, 3, v38, 0xffffc77cedd32800, v34) /* arguments inferred */;
    uint64_t v46 = v1 - 0xf0;
    *(uint64_t*)v46 = v45;
    uint64_t v47 = main___poemPen__glyph(v25, *(uint64_t*)v44, v45 + 0x2e, 0x15, &g_7fb1be, 3) /* arguments inferred */;
    uint64_t v48 = v1 - 0xf8;
    *(uint64_t*)v48 = v47;
    uint64_t v49 = main___poemPen__dot(v25, *(uint64_t*)v44, v47 + *(uint64_t*)v46 + 0x2e, 0x15) /* arguments inferred */;
    uint64_t v50 = v1 - 0x100;
    *(uint64_t*)v50 = v49;
    uint64_t v51 = *(uint64_t*)v46 + *(uint64_t*)v48;
    *(uint64_t*)v46 = v51;
    uint64_t v52 = main___poemPen__glyph(v25, *(uint64_t*)v44, v51 + v49 + 0x2e, 0x15, &g_7fb1b2, 3, *(uint64_t*)v48) /* arguments inferred */;
    main___poemPen__glyph(v25, *(uint64_t*)v44, *(uint64_t*)v46 + *(uint64_t*)v50 + v52 + 0x2e, 0x15, &g_7fb1c1, 3, *(uint64_t*)v50) /* arguments inferred */;
    uint64_t v53 = 0;
    while (true) {
        *(uint64_t*)v26 = v53;
        uint64_t v54 = v1 - 0xe0;
        *(uint64_t*)v54 = v41;
        uint64_t v55 = *(uint64_t*)v43 - v53 * 0x1c;
        main___poemPen__column(v25, v55 - 0x4a, 0x2e, *(uint64_t*)v41, *(uint64_t*)(v41 + 8), 0x12, 4, v55) /* arguments inferred */;
        v53 = *(uint64_t*)v26 + 1;
        if ((int64_t)v53 >= 8) break;
        v41 = *(uint64_t*)v54 + 0x10;
    }
}
