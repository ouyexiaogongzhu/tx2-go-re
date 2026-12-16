// assumes: go_internal_amd64 at 10 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main_inkDest(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    extern uint64_t g_aa9898, g_aa9af0, g_aa9b90, g_aa9998, g_aa9660;
    uint64_t v11, v31, v42;
    uint128_t v45, v48;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdi;
    uint128_t v5 = xmm1;
    uint128_t v6 = xmm0;
    uint64_t v7 = rax;
    uint64_t v8 = rbx;
    uint64_t v9 = rcx;
    uint64_t v10 = mxcsr;
    while (true) {
        v11 = v1 - 0x1d0;
        if (v11 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v7;
        *(uint64_t*)(v1 + 0x10) = v6;
        *(uint64_t*)(v1 + 0x18) = v5;
        *(uint64_t*)(v1 + 0x20) = v8;
        *(uint64_t*)(v1 + 0x28) = v9;
        *(uint64_t*)(v1 + 0x30) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v7 = *(uint64_t*)(unknown_rsp_78b040 + 8);
        v6 = (uint128_t)*(uint64_t*)(unknown_rsp_78b040 + 0x10);
        v5 = (uint128_t)*(uint64_t*)(unknown_rsp_78b040 + 0x18);
        v8 = *(uint64_t*)(unknown_rsp_78b040 + 0x20);
        v9 = *(uint64_t*)(unknown_rsp_78b040 + 0x28);
        v4 = *(uint64_t*)(unknown_rsp_78b040 + 0x30);
        v1 = unknown_rsp_78b040;
        v2 = unknown_r14_78b040;
        v3 = unknown_rbp_78b040;
        v10 = unknown_mxcsr_78b040;
    }
    uint64_t v12 = v1 - 8;
    *(uint64_t*)v12 = v3;
    *(uint64_t*)(v1 + 0x30) = v4;
    uint64_t v13 = v1 + 0x18;
    *(uint64_t*)v13 = v5;
    uint64_t v14 = v1 + 0x10;
    *(uint64_t*)v14 = v6;
    uint64_t v15 = v1 - 0x28;
    *(uint64_t*)v15 = v7;
    uint64_t v16 = v1 - 0x20;
    *(uint64_t*)v16 = v8;
    *(uint64_t*)(v1 - 0x18) = v9;
    *(uint64_t*)(v1 - 0x10) = v4;
    uint64_t v17 = *(uint64_t*)v16;
    if (!!((v17 >> 63) & 1)) v9 = ((v17 << 1) >> 0x1f) + 0xdd7b17f80;
    uint64_t v18 = (int32_t)((uint32_t)v17 & 0x3fffffff);
    uint64_t v19;
    int64_t v20;
    __x86_wide_multiply_bits64_signed__rax__rdx(rax=0x431bde82d7b634db, src=v18, &v19, &v20);
    uint64_t v21 = (uint64_t)((int64_t)v18 >> 63);
    uint64_t v22 = math_sin(v19, v21, v9 * 0x3e8 + ((uint64_t)(v20 >> 18) - v21) - 0x3883122cd800, v4) /* arguments inferred */;
    uint64_t v23 = v1 - 0x1f0;
    *(uint64_t*)(v1 - 0x260) = v12;
    sub_462a78(v22) /* arguments inferred */;
    uint128_t v24 = __result_xmm0();
    uint128_t v25 = __x86_float_bits64_multiply__xmm1(mxcsr=v10, xmm1=(uint128_t)g_aa9898, src=(uint64_t)v24);
    uint128_t v26 = __x86_float_bits64_add__xmm2(mxcsr=v10, xmm2=(uint128_t)g_aa9af0, src=(uint64_t)v25);
    uint64_t v27 = v1 - 0x208;
    *(uint64_t*)v27 = v26;
    uint64_t v28 = 0;
    uint64_t v29 = 0;
    uint64_t v30 = 0x1a;
    while (true) {
        v31 = v1 - 0x200;
        *(uint64_t*)v31 = v29;
        if ((int64_t)v28 >= 0x18) break;
        uint64_t v32 = v1 - 0x1f8;
        *(uint64_t*)v32 = v30;
        uint64_t v33 = v1 - 0x30;
        *(uint64_t*)v33 = v11;
        *(uint64_t*)v23 = v28;
        uint128_t v34 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v10, xmm0=0, src=v28);
        uint128_t v35 = __x86_float_bits64_divide__xmm0(mxcsr=v10, xmm0=v34, src=(uint64_t)g_aa9b90);
        uint128_t v36 = __x86_float_bits64_multiply__xmm0(mxcsr=v10, xmm0=v35, src=(uint64_t)g_aa9998);
        uint128_t v37 = __x86_float_bits64_add__xmm0(mxcsr=v10, xmm0=v36, src=(uint64_t)v36);
        *(uint64_t*)(v1 - 0x1e8) = v37;
        uint64_t v38 = math_cos(v28, v11, v29) /* arguments inferred */;
        uint128_t v39 = __result_xmm0();
        uint64_t v40 = v1 - 0x210;
        *(uint64_t*)v40 = v39;
        math_sin(v38) /* arguments inferred */;
        uint128_t v41 = __result_xmm0();
        v42 = *(uint64_t*)v31;
        v29 = v42 + 1;
        uint128_t v43 = (uint128_t)*(uint64_t*)v27;
        uint128_t v44 = __x86_float_bits64_multiply__xmm1(mxcsr=v10, xmm1=(uint128_t)*(uint64_t*)v40, src=(uint64_t)v43);
        v45 = __x86_float_bits64_add__xmm1(mxcsr=v10, xmm1=v44, src=(uint64_t)*(uint64_t*)v14);
        uint128_t v46 = __x86_float_bits64_multiply__xmm0(mxcsr=v10, xmm0=v41, src=(uint64_t)v43);
        uint128_t v47 = __x86_float_bits64_multiply__xmm0(mxcsr=v10, xmm0=v46, src=(uint64_t)g_aa9660);
        v48 = __x86_float_bits64_add__xmm0(mxcsr=v10, xmm0=v47, src=(uint64_t)*(uint64_t*)v13);
        v30 = *(uint64_t*)v32;
        if (v30 < v29) {
            uint64_t v49 = v1 - 0x1d8;
            *(uint64_t*)v49 = v45;
            uint64_t v50 = v1 - 0x1e0;
            *(uint64_t*)v50 = v48;
            uint64_t v51;
            v11 = runtime_growslice(&g_7d82c0, *(uint64_t*)v33, v42, v30, v29, &rbx=v51, &rcx=v30) /* arguments inferred */;
            v29 = v51 + 1;
            v48 = (uint128_t)*(uint64_t*)v50;
            v45 = (uint128_t)*(uint64_t*)v49;
            v42 = *(uint64_t*)v31;
        } else {
            v11 = *(uint64_t*)v33;
        }
        uint64_t v52 = v11 + (v42 << 4);
        *(uint64_t*)v52 = v45;
        *(uint64_t*)(v52 + 8) = v48;
        v28 = *(uint64_t*)v23 + 1;
    }
    if (v29 == 0) {
        runtime_panicIndex(0, v11, v29) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v53 = v29 + 1;
    uint64_t v54 = *(uint64_t*)v11;
    uint128_t v55 = (uint128_t)v54;
    uint64_t v56 = *(uint64_t*)(v11 + 8);
    uint128_t v57 = (uint128_t)v56;
    if (v30 < v53) {
        uint64_t v58 = v1 - 0x1d8;
        *(uint64_t*)v58 = v56;
        uint64_t v59 = v1 - 0x1e0;
        *(uint64_t*)v59 = v54;
        uint64_t v60;
        v11 = runtime_growslice(&g_7d82c0, v11, v29, &rbx=v60) /* arguments inferred */;
        v53 = v60 + 1;
        v55 = (uint128_t)*(uint64_t*)v59;
        v57 = (uint128_t)*(uint64_t*)v58;
        v29 = *(uint64_t*)v31;
    }
    uint64_t v61 = v11 + (v29 << 4);
    *(uint64_t*)v61 = v55;
    *(uint64_t*)(v61 + 8) = v57;
    main___canvas__inkStroke(*(uint64_t*)v15, v11, v53) /* arguments inferred */;
    main___canvas__disc(*(uint64_t*)v15, 0xa63a24, 0xffffff96) /* arguments inferred */;
}
