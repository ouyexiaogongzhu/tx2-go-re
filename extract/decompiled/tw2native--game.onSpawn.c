struct s_79cc00_1 {
    uint64_t field_0;
    struct s_79cc00_2 *field_8;
};
struct s_79cc00_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_79cc00_3 {
    uint8_t pad_0[0x50];
    uint64_t field_50;
    uint64_t field_58;
};
// assumes: go_internal_amd64 at 28 calls with inferred arguments
uint64_t main___game__onSpawn(uint64_t rax, uint64_t rbx) {
    extern uint32_t g_193bc50;
    uint64_t v7, v29, v30, v40, v48, v71, v74;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    uint64_t v6 = mxcsr;
    while (true) {
        v7 = v1 - 0xb8;
        if (v7 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_79d1cf + 8);
        v5 = *(uint64_t*)(unknown_rsp_79d1cf + 0x10);
        v1 = unknown_rsp_79d1cf;
        v2 = unknown_r14_79d1cf;
        v3 = unknown_rbp_79d1cf;
        v6 = unknown_mxcsr_79d1cf;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v8 = v1 + 8;
    *(uint64_t*)v8 = v4;
    uint64_t v9 = v1 - 0x50;
    *(uint64_t*)v9 = v5;
    uint64_t v10 = main_evF(v5, &g_7faf87, 3) /* arguments inferred */;
    uint128_t v11 = __result_xmm0();
    if ((uint8_t)v10 == 0) return v10;
    uint64_t v12 = v1 - 0xd8;
    *(uint64_t*)v12 = v11;
    main_evF(*(uint64_t*)v9, &g_7fb06b, 3) /* arguments inferred */;
    uint128_t v13 = __result_xmm0();
    uint64_t v14 = v1 - 0xd0;
    *(uint64_t*)v14 = v13;
    main_evF(*(uint64_t*)v9, &g_7fab86, 1) /* arguments inferred */;
    uint128_t v15 = __result_xmm0();
    uint64_t v16 = v1 - 0xe0;
    *(uint64_t*)v16 = v15;
    main_evF(*(uint64_t*)v9, &g_7fab87, 1) /* arguments inferred */;
    uint128_t v17 = __result_xmm0();
    uint64_t v18 = v1 - 0xe8;
    *(uint64_t*)v18 = v17;
    main_evF(*(uint64_t*)v9, &g_7fab88, 1) /* arguments inferred */;
    uint128_t v19 = __result_xmm0();
    uint64_t v20 = v1 - 0xf0;
    *(uint64_t*)v20 = v19;
    main_evF(*(uint64_t*)v9, &g_7fac34, 2) /* arguments inferred */;
    uint128_t v21 = __result_xmm0();
    *(uint64_t*)v7 = v21;
    main_evF(*(uint64_t*)v9, &g_7fafe1, 3) /* arguments inferred */;
    uint128_t v22 = __result_xmm0();
    uint64_t v23 = v1 - 0xc8;
    *(uint64_t*)v23 = v22;
    main_evF(*(uint64_t*)v9, &g_7fac46, 2) /* arguments inferred */;
    uint128_t v24 = __result_xmm0();
    uint64_t v25 = v1 - 0xc0;
    *(uint64_t*)v25 = v24;
    uint8_t v27;
    struct s_79cc00_1 *v26 = (struct s_79cc00_1 *)runtime_mapaccess2_faststr(&g_7d1840, *(uint64_t*)v9, &g_7fb579, 4, &rbx=v27) /* arguments inferred */;
    struct s_79cc00_2 *v28 = v26->field_8;
    if (v27 == 0 || v26->field_0 != (uint64_t)&g_7c3440) {
        v29 = 0;
        v30 = 0;
    } else {
        v30 = v28->field_0;
        v29 = v28->field_8;
    }
    uint64_t v31 = v1 - 0x78;
    *(uint64_t*)v31 = v30;
    uint64_t v32 = v1 - 0xf8;
    *(uint64_t*)v32 = v29;
    uint64_t v33 = __x86_float_bits64_integer_bits64_to_signed_truncate__rcx(mxcsr=v6, src=(uint64_t)*(uint64_t*)v12);
    uint64_t v34 = v1 - 0xa0;
    *(uint64_t*)v34 = v33;
    uint64_t *v35 = *(uint64_t **)v8;
    uint64_t v37;
    uint64_t v38;
    uint64_t v36 = runtime_mapaccess2_fast32(&g_7cdc00, v35[0x1c], v33, v35, v30, &rbx=v37, &rcx=v38) /* arguments inferred */;
    uint64_t *v39 = *(uint64_t **)v36;
    if ((uint8_t)v37 != 0) {
        v39[2] = *(uint64_t*)v16;
        v39[3] = *(uint64_t*)v18;
        v39[4] = *(uint64_t*)v20;
        v40 = *(uint64_t*)v32;
        if (v40 != 0) {
            v39[0xb] = v40;
            if (g_193bc50 != 0) {
                v40 = *(uint64_t*)v31;
                runtime_gcWriteBarrier(v40) /* arguments inferred */;
            } else {
                v40 = *(uint64_t*)v31;
                v39[0xa] = v40;
            }
        }
        uint128_t v41 = (uint128_t)*(uint64_t*)v25;
        flags_t v42 = __x86_float_bits64_compare_unordered__flags(mxcsr=v6, xmm0=v41, src=(uint64_t)0);
        if (!__x86_cond_be(v42)) {
            v40 = __x86_float_bits64_integer_bits64_to_signed_truncate__rax(mxcsr=v6, src=(uint64_t)v41);
            v39[0xc] = v40;
        }
        uint128_t v43 = (uint128_t)*(uint64_t*)v7;
        flags_t v44 = __x86_float_bits64_compare_unordered__flags(mxcsr=v6, xmm0=v43, src=(uint64_t)0);
        if (!__x86_cond_be(v44)) {
            v40 = __x86_float_bits64_integer_bits64_to_signed_truncate__rax(mxcsr=v6, src=(uint64_t)v43);
            v39[6] = v40;
        }
        uint64_t v45 = v1 - 0x70;
        *(uint64_t*)v45 = (uint64_t)v39;
        uint128_t v46 = (uint128_t)*(uint64_t*)v23;
        flags_t v47 = __x86_float_bits64_compare_unordered__flags(mxcsr=v6, xmm0=v46, src=(uint64_t)0);
        if (!__x86_cond_be(v47)) {
            v40 = __x86_float_bits64_integer_bits64_to_signed_truncate__rax(mxcsr=v6, src=(uint64_t)v46);
            v39[7] = v40;
        }
        uint64_t v49;
        uint64_t v50;
        v48 = time_Now(v40, /*?*/ v37, /*?*/ v38, &rbx=v49, &rcx=v50) /* arguments inferred */;
        uint64_t *v51 = *(uint64_t **)v45;
        v51[0xe] = v48;
        v51[0xf] = v49;
        if (g_193bc50 != 0) {
            return runtime_gcWriteBarrierCX(v48) /* arguments inferred */;
        }
        v51[0x10] = v50;
        return v48;
    }
    uint64_t v53;
    uint64_t v54;
    uint64_t v52 = time_Now(v36, /*?*/ v37, /*?*/ v38, &rbx=v53, &rcx=v54) /* arguments inferred */;
    uint64_t v55 = v1 - 0xa8;
    *(uint64_t*)v55 = v52;
    uint64_t v56 = v1 - 0xb0;
    *(uint64_t*)v56 = v53;
    uint64_t v57 = v1 - 0x58;
    *(uint64_t*)v57 = v54;
    uint64_t v58 = runtime_newobject(&g_7f1000) /* arguments inferred */;
    *(uint32_t*)v58 = *(uint64_t*)v34;
    *(uint64_t*)(v58 + 8) = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v6, src=(uint64_t)*(uint64_t*)v14);
    *(uint64_t*)(v58 + 0x10) = *(uint64_t*)v16;
    *(uint64_t*)(v58 + 0x18) = *(uint64_t*)v18;
    *(uint64_t*)(v58 + 0x20) = *(uint64_t*)v20;
    *(uint64_t*)(v58 + 0x30) = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v6, src=(uint64_t)*(uint64_t*)v7);
    *(uint64_t*)(v58 + 0x38) = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v6, src=(uint64_t)*(uint64_t*)v23);
    *(uint64_t*)(v58 + 0x58) = *(uint64_t*)v32;
    uint64_t v59 = v58 + 0x50;
    if (g_193bc50 != 0) {
        v58 = runtime_gcWriteBarrierDX(v58, &rdi=v59) /* arguments inferred */;
    } else {
        *(uint64_t*)v59 = *(uint64_t*)v31;
    }
    uint64_t v60 = v1 - 0x68;
    *(uint64_t*)v60 = v58;
    *(uint64_t*)(v1 - 0x60) = v59;
    *(uint64_t*)(v58 + 0x60) = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v6, src=(uint64_t)*(uint64_t*)v25);
    *(uint8_t*)(v58 + 0x68) = 1;
    *(uint64_t*)(v58 + 0x70) = *(uint64_t*)v55;
    *(uint64_t*)(v58 + 0x78) = *(uint64_t*)v56;
    if (g_193bc50 != 0) {
        runtime_gcWriteBarrierSI(v58) /* arguments inferred */;
    } else {
        *(uint64_t*)(v58 + 0x80) = *(uint64_t*)v57;
    }
    uint64_t v61 = v1 - 0x28;
    *(uint128_t*)v61 = unknown_xmm15_79ced9;
    uint64_t v62 = v1 - 0x18;
    *(uint128_t*)v62 = unknown_xmm15_79ced9;
    uint8_t v64;
    uint64_t v63 = runtime_mapaccess2_fast32(&g_7cdc60, *(uint64_t*)(*(uint64_t*)v8 + 0xe8), &rbx=v64) /* arguments inferred */;
    uint64_t v65 = v1 - 0xf9;
    *(uint8_t*)v65 = v64;
    uint64_t v66 = runtime_typedmemmove(&g_7c50e0, v61, v63) /* arguments inferred */;
    uint64_t v67 = v1 - 0x48;
    *(uint128_t*)v67 = *(uint128_t*)v61;
    *(uint128_t*)(v1 - 0x38) = *(uint128_t*)v62;
    if (*(uint8_t*)v65 != 0) {
        struct s_79cc00_3 *v68 = (struct s_79cc00_3 *)*(uint64_t*)v60;
        if (v68->field_58 == 0) {
            uint64_t v69 = *(uint64_t*)v67;
            v68->field_58 = *(uint64_t*)(v1 - 0x40);
            if (g_193bc50 != 0) {
                runtime_gcWriteBarrierSI(v66) /* arguments inferred */;
            } else {
                v68->field_50 = v69;
            }
        }
        runtime_mapdelete_fast32(&g_7cdc60, *(uint64_t*)(*(uint64_t*)v8 + 0xe8), *(uint64_t*)v34) /* arguments inferred */;
    }
    uint64_t v70 = runtime_mapassign_fast32(&g_7cdc00, *(uint64_t*)(*(uint64_t*)v8 + 0xe0), *(uint64_t*)v34) /* arguments inferred */;
    if (g_193bc50 != 0) {
        v70 = runtime_gcWriteBarrierDX(v70) /* arguments inferred */;
        v71 = unknown_rdx_79d0fa;
    } else {
        v71 = *(uint64_t*)v60;
        *(uint64_t*)v70 = v71;
    }
    if (*(uint64_t*)(v71 + 8) != 4 || *(uint64_t*)(v71 + 0x58) == 0) return v70;
    uint64_t v72 = *(uint64_t*)(v71 + 0x60);
    if ((int64_t)v72 > 0) {
        uint64_t v73 = strconv_FormatInt(v72, 0xa) /* arguments inferred */;
        v74 = runtime_concatstring3(v1 - 0x98, &g_7fc768, 6, v73) /* arguments inferred */;
        v71 = *(uint64_t*)v60;
    } else {
        v74 = 0;
    }
    uint64_t v75 = runtime_concatstring3(0, *(uint64_t*)(v71 + 0x50), *(uint64_t*)(v71 + 0x58), v74) /* arguments inferred */;
    return main___game__logf(*(uint64_t*)v8, v75) /* arguments inferred */;
}
