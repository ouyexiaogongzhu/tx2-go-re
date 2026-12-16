struct s_79d200_1 {
    uint64_t field_0;
    struct s_79d200_2 *field_8;
};
struct s_79d200_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_79d200_3 {
    uint8_t pad_0[0x10];
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
};
struct s_79d200_4 {
    uint8_t pad_0[0x30];
    uint64_t field_30;
    uint8_t pad_38[0x30];
    uint8_t field_68;
};
// assumes: go_internal_amd64 at 17 calls with inferred arguments
uint64_t main___game__onEntProp(uint64_t rax, uint64_t rbx) {
    extern uint32_t g_193bc50;
    uint64_t v7, v22, v23, v24, v32, v59, v61;
    struct s_79d200_4 *v36;
    uint64_t *v58;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    uint64_t v6 = mxcsr;
    while (true) {
        v7 = v1 - 0x90;
        if (v7 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_79d70f + 8);
        v5 = *(uint64_t*)(unknown_rsp_79d70f + 0x10);
        v1 = unknown_rsp_79d70f;
        v2 = unknown_r14_79d70f;
        v3 = unknown_rbp_79d70f;
        v6 = unknown_mxcsr_79d70f;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v8 = v1 + 8;
    *(uint64_t*)v8 = v4;
    uint64_t v9 = v1 - 0x78;
    *(uint64_t*)v9 = v5;
    uint64_t v10 = main_evF(v5, &g_7faf87, 3) /* arguments inferred */;
    uint128_t v11 = __result_xmm0();
    if ((uint8_t)v10 == 0) return v10;
    uint64_t v12 = __x86_float_bits64_integer_bits64_to_signed_truncate__rcx(mxcsr=v6, src=(uint64_t)v11);
    uint64_t v13 = v1 - 0xa0;
    *(uint64_t*)v13 = v12;
    uint8_t v15;
    uint64_t v14 = runtime_mapaccess2_fast32(&g_7cdc00, *(uint64_t*)(*(uint64_t*)v8 + 0xe0), v12, &rbx=v15) /* arguments inferred */;
    uint64_t v16 = v1 - 0xc9;
    *(uint8_t*)v16 = v15;
    uint64_t v17 = v1 - 0x88;
    *(uint64_t*)v17 = *(uint64_t*)v14;
    uint8_t v19;
    struct s_79d200_1 *v18 = (struct s_79d200_1 *)runtime_mapaccess2_faststr(&g_7d1840, *(uint64_t*)v9, &g_7fb579, 4, &rbx=v19) /* arguments inferred */;
    struct s_79d200_2 *v20 = v18->field_8;
    uint64_t v21 = v18->field_0;
    if (v19 == 0) {
        v22 = 0;
        v23 = 0;
        v24 = 0;
    } else {
        if (v21 != 0x7c3440) {
            v22 = 0;
            v24 = 0;
        } else {
            v24 = v20->field_0;
            v22 = v20->field_8;
        }
        v23 = (0x7c3440 & 0xffffffffffffff00) | (v21 == 0x7c3440);
    }
    uint64_t v25 = v1 - 0xca;
    *(uint8_t*)v25 = v23;
    *(uint64_t*)v7 = v24;
    uint64_t v26 = v1 - 0xc0;
    *(uint64_t*)v26 = v22;
    uint64_t v27 = main_evF(*(uint64_t*)v9, &g_7fac46, 2, v23, v24) /* arguments inferred */;
    uint128_t v28 = __result_xmm0();
    if (*(uint8_t*)v16 == 0) {
        if (*(uint8_t*)v25 == 0 && (uint8_t)v27 == 0) return v27;
        uint128_t *v29 = (uint128_t *)runtime_mapaccess1_fast32(&g_7cdc60, *(uint64_t*)(*(uint64_t*)v8 + 0xe8), *(uint64_t*)v13) /* arguments inferred */;
        uint64_t v30 = v1 - 0x70;
        *(uint128_t*)v30 = *v29;
        *(uint128_t*)(v1 - 0x60) = v29[1];
        if (*(uint8_t*)v25 != 0) {
            *(uint64_t*)v30 = *(uint64_t*)v7;
            *(uint64_t*)(v1 - 0x68) = *(uint64_t*)v26;
        }
        uint64_t v31 = runtime_mapassign_fast32(&g_7cdc60, *(uint64_t*)(*(uint64_t*)v8 + 0xe8), *(uint64_t*)v13) /* arguments inferred */;
        return runtime_typedmemmove(&g_7c50e0, v31, v30) /* arguments inferred */;
    }
    if (*(uint8_t*)v25 == 0) {
        v32 = *(uint64_t*)v17;
    } else {
        v32 = *(uint64_t*)v17;
        *(uint64_t*)(v32 + 0x58) = *(uint64_t*)v26;
        if (g_193bc50 != 0) {
            uint64_t v33 = v1 - 0xb8;
            *(uint64_t*)v33 = v28;
            v27 = runtime_gcWriteBarrierDX(v27, &rsi=v32) /* arguments inferred */;
            v28 = (uint128_t)*(uint64_t*)v33;
        } else {
            *(uint64_t*)(v32 + 0x50) = *(uint64_t*)v7;
        }
    }
    if ((uint8_t)v27 != 0) {
        *(uint64_t*)(v32 + 0x60) = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v6, src=(uint64_t)v28);
    }
    uint8_t v34 = main_evF(*(uint64_t*)v9, &g_7fac34, 2) /* arguments inferred */;
    uint128_t v35 = __result_xmm0();
    if (v34 != 0) {
        v36 = (struct s_79d200_4 *)*(uint64_t*)v17;
        uint64_t v37 = v36->field_30;
        if ((int64_t)v37 > 0) {
            uint64_t v38 = __x86_float_bits64_integer_bits64_to_signed_truncate__rsi(mxcsr=v6, src=(uint64_t)v35);
            if ((int64_t)v37 > (int64_t)v38 && *(uint32_t*)(*(uint64_t*)v8 + 0xf0) == (uint32_t)*(uint64_t*)v13) {
                uint64_t v39 = v1 - 0xb0;
                *(uint64_t*)v39 = v35;
                uint64_t v41;
                uint64_t v40 = strconv_FormatInt(v37 - v38, 0xa, &rbx=v41) /* arguments inferred */;
                uint64_t v42 = v1 - 0x98;
                *(uint64_t*)v42 = v40;
                uint64_t v43 = v1 - 0xc8;
                *(uint64_t*)v43 = v41;
                uint64_t v45;
                uint64_t v46;
                uint64_t v44 = time_Now(v40, /*?*/ v41, &rbx=v45, &rcx=v46) /* arguments inferred */;
                uint64_t v47 = v1 - 0xa8;
                *(uint64_t*)v47 = v44;
                *(uint64_t*)v13 = v45;
                uint64_t v48 = v1 - 0x80;
                *(uint64_t*)v48 = v46;
                uint64_t v49 = v1 - 0x50;
                *(uint64_t*)v49 = 0;
                uint64_t v50 = v1 - 0x48;
                *(uint128_t*)v50 = unknown_xmm15_79d40f;
                uint64_t v51 = v1 - 0x38;
                *(uint128_t*)v51 = unknown_xmm15_79d40f;
                uint64_t v52 = v1 - 0x28;
                *(uint64_t*)v52 = 0x8d6420;
                uint64_t v53 = v1 - 0x20;
                *(uint64_t*)v53 = 0;
                uint64_t v54 = v1 - 0x18;
                *(uint128_t*)v54 = unknown_xmm15_79d40f;
                struct s_79d200_3 *v55 = (struct s_79d200_3 *)*(uint64_t*)v17;
                *(uint64_t*)v49 = v55->field_10;
                *(uint64_t*)v50 = v55->field_18;
                *(uint64_t*)(v1 - 0x40) = v55->field_20;
                uint64_t v57;
                uint64_t v56 = runtime_concatstring2(0, &g_7fab6e, 1, *(uint64_t*)v42, *(uint64_t*)v43, &rbx=v57) /* arguments inferred */;
                *(uint64_t*)v51 = v56;
                *(uint64_t*)(v1 - 0x30) = v57;
                *(uint64_t*)v53 = *(uint64_t*)v47;
                *(uint64_t*)v54 = *(uint64_t*)v13;
                *(uint64_t*)(v1 - 0x10) = *(uint64_t*)v48;
                v58 = *(uint64_t **)v8;
                v59 = v58[0x4d];
                uint64_t v60 = v59 + 1;
                v61 = v58[0x4c];
                uint64_t v62 = v58[0x4e];
                if (v62 < v60) {
                    uint64_t v63;
                    v61 = runtime_growslice(&g_7eb9a0, v61, v59, v62, v60, &rbx=v59, &rcx=v63) /* arguments inferred */;
                    v58 = *(uint64_t **)v8;
                    v58[0x4e] = v63;
                    if (g_193bc50 != 0) {
                        runtime_gcWriteBarrier(v61) /* arguments inferred */;
                    } else {
                        v58[0x4c] = v61;
                    }
                }
                v58[0x4d] = v59 + 1;
                uint64_t v64 = v61 + (v59 + v59 * 8) * 8;
                if (g_193bc50 != 0) {
                    runtime_typedmemmove(&g_7eb9a0, v64, v49) /* arguments inferred */;
                } else {
                    *(uint64_t*)v64 = *(uint64_t*)v49;
                    *(uint128_t*)(v64 + 8) = *(uint128_t*)v50;
                    *(uint128_t*)(v64 + 0x18) = *(uint128_t*)v51;
                    *(uint128_t*)(v64 + 0x28) = *(uint128_t*)v52;
                    *(uint128_t*)(v64 + 0x38) = *(uint128_t*)v54;
                }
                v36 = (struct s_79d200_4 *)*(uint64_t*)v17;
                v35 = (uint128_t)*(uint64_t*)v39;
            }
        }
        uint64_t v65 = __x86_float_bits64_integer_bits64_to_signed_truncate__rsi(mxcsr=v6, src=(uint64_t)v35);
        v36->field_30 = v65;
        if ((int64_t)v65 <= 0) v36->field_68 = 0;
    }
    uint64_t v66 = main_evF(*(uint64_t*)v9, &g_7fafe1, 3) /* arguments inferred */;
    uint128_t v67 = __result_xmm0();
    if ((uint8_t)v66 == 0) return v66;
    v66 = __x86_float_bits64_integer_bits64_to_signed_truncate__rax(mxcsr=v6, src=(uint64_t)v67);
    *(uint64_t*)(*(uint64_t*)v17 + 0x38) = v66;
    return v66;
}
