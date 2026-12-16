// assumes: go_internal_amd64 at 3 calls with inferred arguments
/*double*/ uint64_t main_noise2(uint64_t rax) {
    extern uint8_t g_193afc3;
    extern uint64_t g_aa9988, g_aa9f48;
    uint128_t v16;
    flags_t v14;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint128_t v5 = xmm0;
    uint128_t v6 = xmm1;
    uint64_t v7 = mxcsr;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v6;
        *(uint64_t*)(v1 + 0x18) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = (uint128_t)*(uint64_t*)(unknown_rsp_794794 + 8);
        v6 = (uint128_t)*(uint64_t*)(unknown_rsp_794794 + 0x10);
        v4 = *(uint64_t*)(unknown_rsp_794794 + 0x18);
        v1 = unknown_rsp_794794;
        v2 = unknown_r14_794794;
        v3 = unknown_rbp_794794;
        v7 = unknown_mxcsr_794794;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v8 = v1 + 0x18;
    *(uint64_t*)v8 = v4;
    uint64_t v9 = v1 + 8;
    *(uint64_t*)v9 = v5;
    uint64_t v10 = v1 + 0x10;
    *(uint64_t*)v10 = v6;
    uint8_t v11 = g_193afc3;
    flags_t v12 = __flags_x86_logic_and32((uint32_t)v11, (uint32_t)v11);
    if (v11 == 0) {
        math_Floor(v4) /* arguments inferred */;
        uint32_t v13 = g_193afc3;
        v4 = *(uint64_t*)v8;
        v6 = (uint128_t)*(uint64_t*)v10;
        v5 = (uint128_t)*(uint64_t*)v9;
        v14 = __flags_x86_logic_and32(v13, v13);
    } else {
        __opaque("instruction semantics are not implemented");
        v14 = v12;
    }
    if (__x86_cond_e(v14)) {
        uint64_t v15 = v1 - 0x10;
        *(uint64_t*)v15 = (uint64_t)unknown_xmm2_794595;
        math_Floor(v4) /* arguments inferred */;
        v4 = *(uint64_t*)v8;
        v6 = (uint128_t)*(uint64_t*)v10;
        v16 = (uint128_t)*(uint64_t*)v15;
        v5 = (uint128_t)*(uint64_t*)v9;
    } else {
        __opaque("instruction semantics are not implemented");
        v16 = unknown_xmm2_794595;
    }
    uint128_t v17 = __x86_float_bits64_subtract__xmm0(mxcsr=v7, xmm0=v5, src=(uint64_t)v16);
    uint128_t v18 = __x86_float_bits64_subtract__xmm1(mxcsr=v7, xmm1=v6, src=(uint64_t)unknown_xmm3_7945c5);
    uint128_t v19 = __x86_float_bits64_multiply__xmm0(mxcsr=v7, xmm0=v17, src=(uint64_t)v17);
    uint128_t v20 = __x86_float_bits64_add__xmm4(mxcsr=v7, xmm4=v17, src=(uint64_t)v17);
    uint128_t v21 = __x86_float_bits64_subtract__xmm5(mxcsr=v7, xmm5=(uint128_t)g_aa9988, src=(uint64_t)v20);
    uint128_t v22 = __x86_float_bits64_multiply__xmm0(mxcsr=v7, xmm0=v19, src=(uint64_t)v21);
    uint128_t v23 = __x86_float_bits64_multiply__xmm1(mxcsr=v7, xmm1=v18, src=(uint64_t)v18);
    uint128_t v24 = __x86_float_bits64_add__xmm4(mxcsr=v7, xmm4=v18, src=(uint64_t)v18);
    uint128_t v25 = __x86_float_bits64_subtract__xmm5(mxcsr=v7, xmm5=(uint128_t)g_aa9988, src=(uint64_t)v24);
    uint128_t v26 = __x86_float_bits64_multiply__xmm5(mxcsr=v7, xmm5=v25, src=(uint64_t)v23);
    uint64_t v27 = __x86_float_bits64_integer_bits64_to_signed_truncate__rcx(mxcsr=v7, src=(uint64_t)v16);
    uint64_t v28 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v7, src=(uint64_t)unknown_xmm3_7945c5) * 0x27d4eb2f + (v4 + v27) * 0x165667b1;
    uint32_t v29 = (v28 ^ (uint32_t)((int32_t)v28 >> 13)) * 0x4bf19f61;
    uint32_t v30 = (uint32_t)((int32_t)v29 >> 16) ^ v29;
    uint128_t v31 = __x86_float_bits64_integer_bits64_from_signed__xmm1(mxcsr=v7, xmm1=0, src=(uint64_t)(v30 - (uint32_t)(((uint64_t)v30 * 0xd1b71759) >> 0x2d) * 0x2710));
    uint128_t v32 = (uint128_t)g_aa9f48;
    uint128_t v33 = __x86_float_bits64_divide__xmm1(mxcsr=v7, xmm1=v31, src=(uint64_t)v32);
    uint32_t v34 = v28 + 0x165667b1;
    uint32_t v35 = (v34 ^ (uint32_t)((int32_t)v34 >> 13)) * 0x4bf19f61;
    uint32_t v36 = (uint32_t)((int32_t)v35 >> 16) ^ v35;
    uint128_t v37 = __x86_float_bits64_integer_bits64_from_signed__xmm3(mxcsr=v7, xmm3=0, src=(uint64_t)(v36 - (uint32_t)(((uint64_t)v36 * 0xd1b71759) >> 0x2d) * 0x2710));
    uint128_t v38 = __x86_float_bits64_divide__xmm3(mxcsr=v7, xmm3=v37, src=(uint64_t)v32);
    uint32_t v39 = v28 + 0x27d4eb2f;
    uint32_t v40 = (v39 ^ (uint32_t)((int32_t)v39 >> 13)) * 0x4bf19f61;
    uint32_t v41 = (uint32_t)((int32_t)v40 >> 16) ^ v40;
    uint128_t v42 = __x86_float_bits64_integer_bits64_from_signed__xmm4(mxcsr=v7, xmm4=0, src=(uint64_t)(v41 - (uint32_t)(((uint64_t)v41 * 0xd1b71759) >> 0x2d) * 0x2710));
    uint128_t v43 = __x86_float_bits64_divide__xmm4(mxcsr=v7, xmm4=v42, src=(uint64_t)v32);
    uint32_t v44 = v28 + 0x3e2b52e0;
    uint32_t v45 = (v44 ^ (uint32_t)((int32_t)v44 >> 13)) * 0x4bf19f61;
    uint32_t v46 = (uint32_t)((int32_t)v45 >> 16) ^ v45;
    uint128_t v47 = __x86_float_bits64_integer_bits64_from_signed__xmm6(mxcsr=v7, xmm6=0, src=(uint64_t)(v46 - (uint32_t)(((uint64_t)v46 * 0xd1b71759) >> 0x2d) * 0x2710));
    uint128_t v48 = __x86_float_bits64_divide__xmm6(mxcsr=v7, xmm6=v47, src=(uint64_t)v32);
    uint128_t v49 = __x86_float_bits64_subtract__xmm3(mxcsr=v7, xmm3=v38, src=(uint64_t)v33);
    uint128_t v50 = __x86_float_bits64_multiply__xmm3(mxcsr=v7, xmm3=v49, src=(uint64_t)v22);
    uint128_t v51 = __x86_float_bits64_add__xmm1(mxcsr=v7, xmm1=v33, src=(uint64_t)v50);
    uint128_t v52 = __x86_float_bits64_subtract__xmm6(mxcsr=v7, xmm6=v48, src=(uint64_t)v43);
    uint128_t v53 = __x86_float_bits64_multiply__xmm0(mxcsr=v7, xmm0=v22, src=(uint64_t)v52);
    uint128_t v54 = __x86_float_bits64_add__xmm0(mxcsr=v7, xmm0=v53, src=(uint64_t)v43);
    uint128_t v55 = __x86_float_bits64_subtract__xmm0(mxcsr=v7, xmm0=v54, src=(uint64_t)v51);
    uint128_t v56 = __x86_float_bits64_multiply__xmm0(mxcsr=v7, xmm0=v55, src=(uint64_t)v26);
    return /*double*/ (uint64_t)__x86_float_bits64_add__xmm0(mxcsr=v7, xmm0=v56, src=(uint64_t)v51);
}
