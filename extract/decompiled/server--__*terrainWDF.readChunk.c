struct s_b516e0_1 {
    uint32_t field_0;
    uint32_t field_4;
};
// assumes: go_internal_amd64 at 17 calls with inferred arguments
uint64_t tx2_internal_server___terrainWDF__readChunk(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint64_t g_100f8d8, g_100fba0;
    uint64_t v39;
    uint128_t v44;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint128_t v5 = xmm15;
    uint64_t v6 = rbx;
    uint64_t v7 = rcx;
    uint64_t v8 = mxcsr;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v6;
        *(uint64_t*)(v1 + 0x18) = v7;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_b51a97 + 8);
        v6 = *(uint64_t*)(unknown_rsp_b51a97 + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_b51a97 + 0x18);
        v1 = unknown_rsp_b51a97;
        v2 = unknown_r14_b51a97;
        v3 = unknown_rbp_b51a97;
        v5 = unknown_xmm15_b51a97;
        v8 = unknown_mxcsr_b51a97;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v9 = v1 + 8;
    *(uint64_t*)v9 = v4;
    uint64_t v10 = v1 - 0x20;
    *(uint128_t*)v10 = v5;
    *(uint64_t*)v10 = v6;
    *(uint64_t*)(v1 - 0x18) = v7;
    uint8_t v12;
    struct s_b516e0_1 *v11 = (struct s_b516e0_1 *)runtime_mapaccess2(&g_c57620, *(uint64_t*)(v4 + 0x18), v10, &rbx=v12) /* arguments inferred */;
    uint32_t v13 = v11->field_4;
    uint64_t v14 = v11->field_0;
    if (v12 == 0 || v13 < 0x320) return 0;
    uint64_t v15 = v1 - 0x28;
    *(uint64_t*)v15 = v14;
    uint64_t v16 = v1 - 0x34;
    *(uint32_t*)v16 = v13;
    uint64_t v17 = runtime_makeslice(&g_c42ea0, v13, v13) /* arguments inferred */;
    uint64_t v18 = v1 - 0x10;
    *(uint64_t*)v18 = v17;
    uint64_t v19 = *(uint32_t*)v16;
    uint64_t v20;
    os___File__ReadAt(*(uint64_t*)(*(uint64_t*)v9 + 0x10), v17, v19, v19, *(uint64_t*)v15, &rbx=v20) /* arguments inferred */;
    if (v20 != 0) return 0;
    uint64_t v21 = *(uint32_t*)v16;
    if (v21 <= 3) {
        runtime_panicIndex(3) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v22 = *(uint64_t*)v18;
    if (*(uint32_t*)v22 != 0x42a14e65) return 0;
    if (v21 < 8) {
        runtime_panicSliceB(8) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    if (v21 - 8 <= 3) {
        runtime_panicIndex(3, v21 - 8, v21 - 8) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint32_t v23 = *(uint32_t*)(((uint32_t)(uint64_t)((int64_t)(0 - (v21 - 8)) >> 63) & 8) + v22);
    if (v21 < 0xc) {
        runtime_panicSliceB(0xc, v23, v21) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    if (v21 - 0xc <= 3) {
        runtime_panicIndex(3, v23, v21 - 0xc) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v24 = *(uint32_t*)(((uint32_t)(uint64_t)((int64_t)(0 - (v21 - 0xc)) >> 63) & 0xc) + v22);
    if (v21 < 0x14) {
        runtime_panicSliceB(0x14, v23, v21) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    if (v21 - 0x14 <= 3) {
        runtime_panicIndex(3, v23, v21 - 0x14, v21 - 0x14, v24) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v25 = *(uint32_t*)(((uint32_t)(uint64_t)((int64_t)(0 - (v21 - 0x14)) >> 63) & 0x14) + v22);
    if (v21 < 0x18) {
        runtime_panicSliceB(0x18, v23, v21, v25, v24) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    if (v21 - 0x18 <= 3) {
        runtime_panicIndex(3, v23, v21 - 0x18, v25, v24, v21 - 0x18) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v26 = *(uint32_t*)(((uint32_t)(uint64_t)((int64_t)(0 - (v21 - 0x18)) >> 63) & 0x18) + v22);
    if ((int64_t)v23 <= 0 || (int64_t)v24 <= 0 || (int64_t)v23 > 0x1000 || (int64_t)v24 > 0x1000 || (int64_t)v25 < 0 || (int64_t)v26 < 0) return 0;
    uint64_t v27 = v26 * v25;
    uint64_t v28 = v27 + v24 * v23 * 4 + 0x104;
    if ((int64_t)v21 < (int64_t)v28 || (int64_t)v23 < 0x1a || (int64_t)v24 < 0x1a) return 0;
    uint64_t v29 = v1 - 0x30;
    *(uint64_t*)v29 = v27;
    uint64_t v30 = v1 - 0x38;
    *(uint32_t*)v30 = v23;
    uint64_t v31 = runtime_newobject(&g_c6d0c0, v23, v21, v24, v28, v27) /* arguments inferred */;
    uint128_t v32 = __result_xmm1();
    uint64_t v33 = *(uint32_t*)v16;
    uint64_t v34 = *(uint32_t*)v30;
    uint64_t v35 = *(uint64_t*)v29;
    uint64_t v36 = *(uint64_t*)v18;
    uint64_t v37 = 0;
    uint64_t v38 = 1;
    while ((int64_t)v37 < 0x1a) {
        v39 = 0;
        while ((int64_t)v39 < 0x1a) {
            uint64_t v40 = (uint32_t)v34;
            uint64_t v41 = v35 + (v34 * v37 + v39) * 4;
            if (v33 < v41 + 0x104) {
                runtime_panicSliceB(v41 + 0x104, v35, v33, v37, v36, v38, v39, v40, v41 + 0x104) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint64_t v42 = (uint32_t)v33;
            uint64_t v43 = v33 - v41 - 0x104;
            if (v43 <= 3) {
                runtime_panicIndex(3, v35, v43, v37, v36, v38, v39, v40, v41 + 0x104) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            v44 = (uint128_t)*(uint32_t*)(((uint64_t)((int64_t)(0 - v43) >> 63) & (v41 + 0x104)) + v36);
            uint128_t v45 = __x86_float_bits64_widen__xmm1(mxcsr=v8, xmm1=v32, src=(uint32_t)v44);
            flags_t v46 = __x86_float_bits64_compare_unordered__flags(mxcsr=v8, xmm1=v45, src=(uint64_t)v45);
            if (__x86_cond_ne(v46) || __x86_cond_p(v46)) {
                v44 = 0;
            } else {
                flags_t v47 = __x86_float_bits64_compare_unordered__flags(mxcsr=v8, xmm1=v45, src=(uint64_t)g_100f8d8);
                if (__x86_cond_a(v47)) {
                    v44 = 0;
                } else {
                    flags_t v48 = __x86_float_bits64_compare_unordered__flags(mxcsr=v8, xmm3=(uint128_t)g_100fba0, src=(uint64_t)v45);
                    if (!__x86_cond_be(v48)) v44 = 0;
                }
            }
            flags_t v49 = __x86_float_bits32_compare_unordered__flags(mxcsr=v8, xmm0=v44, src=(uint32_t)0);
            if (__x86_cond_ne(v49) || !__x86_cond_np(v49)) v38 = 0;
            uint64_t v50 = v37 * 0x1a + v39;
            if (v50 >= 0x2a4) {
                runtime_panicIndex(v50, v35, 0x2a4, v37, v36, v38, v39, v40, v41 + 0x104) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            *(uint32_t*)(v31 + v50 * 4) = v44;
            v39 = v39 + 1;
            v33 = v42;
            v34 = v40;
            v32 = 0;
        }
        v37 = v37 + 1;
    }
    if ((uint8_t)v38 == 0) return v31;
    return 0;
}
