// assumes: go_internal_amd64 at 15 calls with inferred arguments
uint64_t main_drawSpineChar(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi) {
    extern uint64_t g_aa9a98;
    uint32_t v29;
    uint64_t v15;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdi;
    uint128_t v5 = xmm4;
    uint64_t v6 = rsi;
    uint128_t v7 = xmm3;
    uint128_t v8 = xmm2;
    uint64_t v9 = rax;
    uint128_t v10 = xmm1;
    uint128_t v11 = xmm0;
    uint64_t v12 = rbx;
    uint64_t v13 = rcx;
    uint64_t v14 = mxcsr;
    while (true) {
        v15 = v1 - 0xc8;
        if (v15 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v9;
        *(uint64_t*)(v1 + 0x10) = v12;
        *(uint64_t*)(v1 + 0x18) = v13;
        *(uint64_t*)(v1 + 0x20) = v4;
        *(uint64_t*)(v1 + 0x28) = v11;
        *(uint64_t*)(v1 + 0x30) = v10;
        *(uint64_t*)(v1 + 0x38) = v8;
        *(uint64_t*)(v1 + 0x40) = v7;
        *(uint64_t*)(v1 + 0x48) = v5;
        *(uint8_t*)(v1 + 0x50) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v9 = *(uint64_t*)(unknown_rsp_799e42 + 8);
        v12 = *(uint64_t*)(unknown_rsp_799e42 + 0x10);
        v13 = *(uint64_t*)(unknown_rsp_799e42 + 0x18);
        v4 = *(uint64_t*)(unknown_rsp_799e42 + 0x20);
        v11 = (uint128_t)*(uint64_t*)(unknown_rsp_799e42 + 0x28);
        v10 = (uint128_t)*(uint64_t*)(unknown_rsp_799e42 + 0x30);
        v8 = (uint128_t)*(uint64_t*)(unknown_rsp_799e42 + 0x38);
        v7 = (uint128_t)*(uint64_t*)(unknown_rsp_799e42 + 0x40);
        v5 = (uint128_t)*(uint64_t*)(unknown_rsp_799e42 + 0x48);
        v6 = *(uint8_t*)(unknown_rsp_799e42 + 0x50);
        v1 = unknown_rsp_799e42;
        v2 = unknown_r14_799e42;
        v3 = unknown_rbp_799e42;
        v14 = unknown_mxcsr_799e42;
    }
    uint64_t v16 = v1 - 8;
    *(uint64_t*)v16 = v3;
    uint64_t v17 = v1 + 0x20;
    *(uint64_t*)v17 = v4;
    uint64_t v18 = v1 + 0x48;
    *(uint64_t*)v18 = v5;
    uint64_t v19 = v1 + 0x50;
    *(uint8_t*)v19 = v6;
    *(uint64_t*)(v1 - 0xe0) = v7;
    *(uint64_t*)(v1 - 0xe8) = v8;
    uint64_t v20 = v1 - 0xa0;
    *(uint64_t*)v20 = v9;
    *(uint64_t*)(v1 - 0xf0) = v10;
    *(uint64_t*)(v1 - 0xf8) = v11;
    uint64_t v21 = main_spLoadFor(v12, v13, v13, v4, v6) /* arguments inferred */;
    if (v21 == 0) return v21;
    flags_t v22 = __x86_float_bits64_compare_unordered__flags(mxcsr=v14, xmm0=0, src=(uint64_t)*(uint64_t*)v18);
    if (__x86_cond_ae(v22)) return v21;
    uint64_t v23 = *(uint64_t*)v17;
    if (v23 > 3) v23 = 0;
    uint64_t v24 = *(uint64_t*)(v21 + 0x80);
    if (v23 >= 4) {
        runtime_panicIndex(v23, v24, 4) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v25 = v1 - 0xd0;
    *(uint64_t*)v25 = v21;
    uint64_t v26 = v1 - 0x108;
    *(uint64_t*)v26 = v23;
    uint64_t *v27 = (uint64_t *)(v23 << 4);
    uint64_t v28 = *(uint64_t*)runtime_mapaccess1_faststr(&g_7cd360, v24, v27[0x31be50], v27[0x31be51]) /* arguments inferred */;
    if (v28 == 0) {
        v28 = *(uint64_t*)runtime_mapaccess1_faststr(&g_7cd360, *(uint64_t*)(*(uint64_t*)v25 + 0x80), &g_7fb501, 4) /* arguments inferred */;
    }
    if (v28 == 0) {
        v29 = 0;
        v28 = 0;
    } else {
        v29 = *(uint8_t*)(*(uint64_t*)v26 + 0xccb498);
    }
    uint64_t v30 = v1 - 0xd8;
    *(uint64_t*)v30 = v28;
    main_spTime(v29) /* arguments inferred */;
    uint128_t v31 = __result_xmm0();
    *(uint64_t*)(v1 - 0x110) = v31;
    uint64_t v32 = *(uint64_t*)(*(uint64_t*)v25 + 0x10);
    uint64_t v33 = v1 - 0x100;
    *(uint64_t*)v33 = v32;
    uint64_t v34 = runtime_makeslice(&g_7c2200, v32, v32) /* arguments inferred */;
    uint64_t v35 = v1 - 0xa8;
    *(uint64_t*)v35 = v34;
    uint64_t v36 = runtime_makeslice(&g_7c2200, *(uint64_t*)v33, *(uint64_t*)v33) /* arguments inferred */;
    uint64_t v37 = v1 - 0xb0;
    *(uint64_t*)v37 = v36;
    uint64_t v38 = runtime_makeslice(&g_7c2200, *(uint64_t*)v33, *(uint64_t*)v33) /* arguments inferred */;
    uint64_t v39 = v1 - 0xb8;
    *(uint64_t*)v39 = v38;
    uint64_t v40 = runtime_makeslice(&g_7c2200, *(uint64_t*)v33, *(uint64_t*)v33) /* arguments inferred */;
    uint64_t v41 = v1 - 0xc0;
    *(uint64_t*)v41 = v40;
    *(uint64_t*)v15 = runtime_makeslice(&g_7c2200, *(uint64_t*)v33, *(uint64_t*)v33) /* arguments inferred */;
    uint64_t v42 = runtime_makeslice(&g_7c2200, *(uint64_t*)v33, *(uint64_t*)v33) /* arguments inferred */;
    uint64_t v43 = v1 - 0x98;
    *(uint64_t*)(v1 - 0x158) = v16;
    uint64_t v44 = sub_462ad9(v42) /* arguments inferred */;
    *(uint64_t*)v43 = *(uint64_t*)v35;
    uint64_t v45 = *(uint64_t*)v33;
    *(uint64_t*)(v1 - 0x90) = v45;
    *(uint64_t*)(v1 - 0x88) = v45;
    *(uint64_t*)(v1 - 0x80) = *(uint64_t*)v37;
    *(uint64_t*)(v1 - 0x78) = v45;
    *(uint64_t*)(v1 - 0x70) = v45;
    *(uint64_t*)(v1 - 0x68) = *(uint64_t*)v39;
    *(uint64_t*)(v1 - 0x60) = v45;
    *(uint64_t*)(v1 - 0x58) = v45;
    *(uint64_t*)(v1 - 0x50) = *(uint64_t*)v41;
    *(uint64_t*)(v1 - 0x48) = v45;
    *(uint64_t*)(v1 - 0x40) = v45;
    *(uint64_t*)(v1 - 0x38) = *(uint64_t*)v15;
    *(uint64_t*)(v1 - 0x30) = v45;
    *(uint64_t*)(v1 - 0x28) = v45;
    *(uint64_t*)(v1 - 0x20) = v44;
    *(uint64_t*)(v1 - 0x18) = v45;
    *(uint64_t*)(v1 - 0x10) = v45;
    main___spSkel__apply(*(uint64_t*)v25, v43, *(uint64_t*)v30) /* arguments inferred */;
    uint64_t *v46 = *(uint64_t **)v25;
    flags_t v47 = __x86_float_bits64_compare_unordered__flags(mxcsr=v14, xmm4=(uint128_t)g_aa9a98, src=(uint64_t)*v46);
    return main___canvas__drawSpine(*(uint64_t*)v20, v46, v43) /* arguments inferred */;
}
