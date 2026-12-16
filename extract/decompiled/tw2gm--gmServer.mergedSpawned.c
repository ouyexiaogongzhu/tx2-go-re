struct s_8b67a0_1 {
    uint8_t pad_0[0x10];
    uint64_t field_10;
    uint64_t field_18;
};
struct s_8b67a0_2 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
};
struct s_8b67a0_3 {
    uint64_t field_0;
    struct s_8b67a0_4 *field_8;
};
struct s_8b67a0_4 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8b67a0_5 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8b67a0_6 {
    uint8_t pad_0[0x10];
    uint64_t field_10;
    uint64_t field_18;
};
// assumes: go_internal_amd64 at 16 calls with inferred arguments
uint64_t main___gmServer__mergedSpawned(uint64_t rax) {
    extern uint32_t g_e0ff30;
    uint64_t v7, v28, v29, v34, v44, v47, v49, v63, v64, v65;
    uint128_t v41;
    int64_t v31;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint128_t v5 = xmm15;
    uint64_t v6 = mxcsr;
    while (true) {
        v7 = v1 - 0x78;
        if (v7 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_8b6c6e + 8);
        v1 = unknown_rsp_8b6c6e;
        v2 = unknown_r14_8b6c6e;
        v3 = unknown_rbp_8b6c6e;
        v5 = unknown_xmm15_8b6c6e;
        v6 = unknown_mxcsr_8b6c6e;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v8 = v1 + 8;
    *(uint64_t*)v8 = v4;
    uint64_t v9 = v1 - 0x40;
    *(uint64_t*)v9 = 0;
    uint64_t v10 = v1 - 0x38;
    *(uint128_t*)v10 = v5;
    uint64_t v12;
    uint64_t v11 = main___gmServer__gather(v4, &g_9534b5, 0xf, &rbx=v12) /* arguments inferred */;
    *(uint64_t*)v7 = v11;
    uint64_t v13 = v1 - 0xb0;
    *(uint64_t*)v13 = v12;
    uint64_t *v14 = *(uint64_t **)v8;
    uint64_t v15 = 0;
    uint64_t v16 = 0;
    uint64_t v17 = 0;
    uint64_t v18 = 0;
    uint64_t v19 = 0;
    while (true) {
        uint64_t v20 = v1 - 0x80;
        *(uint64_t*)v20 = v16;
        uint64_t v21 = v1 - 0x88;
        *(uint64_t*)v21 = v17;
        uint64_t v22 = v1 - 0x58;
        *(uint64_t*)v22 = v18;
        uint64_t v23 = v1 - 0x90;
        *(uint64_t*)v23 = v19;
        if ((int64_t)v12 <= (int64_t)v15) break;
        uint64_t v24 = v1 - 0xa8;
        *(uint64_t*)v24 = v15;
        uint64_t v25 = *(uint64_t*)(v11 + v15 * 8);
        if (v25 != 0) {
            struct s_8b67a0_3 *v26 = (struct s_8b67a0_3 *)runtime_mapaccess1_faststr(&g_8fd7e0, v25, &g_94e46b, 7) /* arguments inferred */;
            struct s_8b67a0_4 *v27 = v26->field_8;
            if (v26->field_0 != (uint64_t)&g_8e84c0) {
                v28 = 0;
                v29 = 0;
            } else {
                v29 = v27->field_0;
                v28 = v27->field_8;
            }
            if (v28 != 0) {
                uint64_t v30 = v1 - 0xb8;
                *(uint64_t*)v30 = v28;
                v31 = 0;
                while (true) {
                    uint64_t v32 = v1 - 0x98;
                    *(uint64_t*)v32 = v31;
                    uint64_t v33 = v1 - 0x68;
                    *(uint64_t*)v33 = v29;
                    v34 = *(uint64_t*)(v29 + 8);
                    uint64_t v35 = v1 - 0x70;
                    *(uint64_t*)v35 = v34;
                    uint64_t v36 = *(uint64_t*)v29;
                    uint64_t v37 = v1 - 0xa0;
                    *(uint64_t*)v37 = v36;
                    if (v36 != (uint64_t)&g_8fd7e0) v34 = 0;
                    uint64_t v39;
                    struct s_8b67a0_5 *v38 = (struct s_8b67a0_5 *)runtime_mapaccess1_faststr((uint64_t)&g_8fd7e0, v34, &g_94d221, 5, (uint64_t)&g_8e84c0, v29, v34, v36, (uint64_t)&g_8fd7e0, &r11=v39) /* arguments inferred */;
                    uint64_t *v40 = v38->field_8;
                    v41 = (v38->field_0 != (uint64_t)&g_8eab00) ? 0 : (uint128_t)*v40;
                    struct s_8b67a0_6 *v42 = (struct s_8b67a0_6 *)*(uint64_t*)v8;
                    uint64_t v43 = v42->field_10;
                    v44 = *(uint64_t*)v24;
                    if (v44 >= v42->field_18) {
                        runtime_panicIndex(v44) /* arguments inferred */;
                        __no_fallthrough(); /* inferred after call */
                    }
                    uint64_t v45 = __x86_float_bits64_integer_bits64_to_signed_truncate__r9(mxcsr=v6, src=(uint64_t)v41);
                    uint64_t v46 = v44 + v44 * 4;
                    if (*(uint32_t*)(v43 + v46 * 8) == (uint32_t)v45) {
                        v47 = *(uint64_t*)v10;
                        uint64_t v48 = v47 + 1;
                        v49 = *(uint64_t*)v9;
                        uint64_t v50 = v1 - 0x30;
                        if (*(uint64_t*)v50 < v48) {
                            uint64_t v51;
                            v49 = runtime_growslice(&g_8f6560, v49, v47, *(uint64_t*)v50, v48, v48, v45, v46, /*?*/ v39, &rbx=v47, &rcx=v51) /* arguments inferred */;
                            *(uint64_t*)v50 = v51;
                            *(uint64_t*)v9 = v49;
                            v44 = *(uint64_t*)v24;
                        }
                        *(uint64_t*)v10 = v47 + 1;
                        uint64_t v52 = v47 << 4;
                        uint64_t *v53 = (uint64_t *)(v49 + v52);
                        *v53 = *(uint64_t*)v37;
                        if (g_e0ff30 != 0) {
                            runtime_gcWriteBarrierR8(v44, v49, v52, v53 + 1 /* 8 bytes */, (uint64_t)&g_8eab00, *(uint64_t*)v35) /* arguments inferred */;
                        } else {
                            v53[1] = *(uint64_t*)v35;
                        }
                    }
                    v31 = *(uint64_t*)v32 + 1;
                    if ((int64_t)*(uint64_t*)v30 <= v31) break;
                    v29 = *(uint64_t*)v33 + 0x10;
                }
            }
            v19 = *(uint64_t*)v23 + 1;
            v16 = *(uint64_t*)v20;
            v17 = *(uint64_t*)v21;
            v18 = *(uint64_t*)v22;
        } else {
            uint64_t v54 = v1 - 0x28;
            *(uint128_t*)v54 = unknown_xmm15_8b67ef;
            uint64_t v55 = v1 - 0x18;
            *(uint128_t*)v55 = unknown_xmm15_8b67ef;
            uint64_t v56 = v14[2];
            if (v15 >= v14[3]) {
                runtime_panicIndex(v15) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint64_t v57 = v15 + v15 * 4;
            uint64_t v58 = v1 - 0x98;
            *(uint64_t*)v58 = v57;
            uint64_t v59 = runtime_convT32(*(uint32_t*)(v56 + v57 * 8)) /* arguments inferred */;
            *(uint64_t*)v54 = (uint64_t)&g_8ec4c0;
            *(uint64_t*)(v1 - 0x20) = v59;
            struct s_8b67a0_1 *v60 = (struct s_8b67a0_1 *)*(uint64_t*)v8;
            if (*(uint64_t*)v24 >= v60->field_18) {
                runtime_panicIndex(*(uint64_t*)v24, v60->field_10, v60->field_18) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            struct s_8b67a0_2 *v61 = (struct s_8b67a0_2 *)(v60->field_10 + *(uint64_t*)v58 * 8);
            uint64_t v62 = runtime_convTstring(v61->field_8, v61->field_10, *(uint64_t*)v58) /* arguments inferred */;
            *(uint64_t*)v55 = (uint64_t)&g_8ec380;
            *(uint64_t*)(v1 - 0x10) = v62;
            v63 = fmt_Sprintf(&g_94ef57, 8, v54, 2, 2, &rbx=v64) /* arguments inferred */;
            v65 = *(uint64_t*)v21;
            v17 = v65 + 1;
            v16 = *(uint64_t*)v20;
            if (v16 < v17) {
                uint64_t v66 = v1 - 0x60;
                *(uint64_t*)v66 = v63;
                *(uint64_t*)v20 = v64;
                uint64_t v67;
                v18 = runtime_growslice(&g_8ec380, *(uint64_t*)v22, v65, v16, v17, &rbx=v67, &rcx=v16) /* arguments inferred */;
                v17 = v67 + 1;
                v64 = *(uint64_t*)v20;
                v63 = *(uint64_t*)v66;
                v65 = *(uint64_t*)v21;
            } else {
                v18 = *(uint64_t*)v22;
            }
            uint64_t v68 = v18 + (v65 << 4);
            *(uint64_t*)(v68 + 8) = v64;
            if (g_e0ff30 != 0) {
                runtime_gcWriteBarrier(v63) /* arguments inferred */;
            } else {
                *(uint64_t*)v68 = v63;
            }
            v19 = *(uint64_t*)v23;
        }
        v15 = *(uint64_t*)v24 + 1;
        v11 = *(uint64_t*)v7;
        v12 = *(uint64_t*)v13;
        v14 = *(uint64_t **)v8;
    }
    uint64_t v69 = runtime_convTslice(*(uint64_t*)v9, *(uint64_t*)v10, *(uint64_t*)(v1 - 0x30), v17) /* arguments inferred */;
    uint64_t v70 = v1 - 0x50;
    *(uint128_t*)v70 = unknown_xmm15_8b6a62;
    *(uint64_t*)v70 = (uint64_t)main___gmServer__mergedSpawned_func1 /* 0x8b6c80 */;
    *(uint64_t*)(v1 - 0x48) = v9;
    sort_SliceStable(&g_8e84c0, v69, v70) /* arguments inferred */;
    return *(uint64_t*)v9;
}
