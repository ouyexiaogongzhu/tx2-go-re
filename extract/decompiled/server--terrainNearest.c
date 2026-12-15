struct s_b4f780_1 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 7 calls with inferred arguments
uint64_t tx2_internal_server_terrainNearest(uint64_t rax) {
    extern uint32_t g_19d7fc0;
    extern uint64_t g_197e540, g_100f8e0, g_100f8d8, g_100f528;
    uint64_t v9, v44;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint128_t v4 = xmm0;
    uint128_t v5 = xmm1;
    uint64_t v6 = rax;
    uint128_t v7 = xmm15;
    uint64_t v8 = mxcsr;
    while (true) {
        v9 = v1 - 8;
        if (v9 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint32_t*)(v1 + 8) = v6;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v6 = *(uint32_t*)(unknown_rsp_b4fa32 + 8);
        v4 = (uint128_t)*(uint64_t*)(unknown_rsp_b4fa32 + 0x10);
        v5 = (uint128_t)*(uint64_t*)(unknown_rsp_b4fa32 + 0x18);
        v1 = unknown_rsp_b4fa32;
        v2 = unknown_r14_b4fa32;
        v3 = unknown_rbp_b4fa32;
        v7 = unknown_xmm15_b4fa32;
        v8 = unknown_mxcsr_b4fa32;
    }
    uint64_t v10 = v1 - 0x88;
    *(uint64_t*)v9 = v3;
    uint64_t v11 = v1 - 0x10;
    *(uint64_t*)v11 = 0;
    uint64_t v12 = v1 + 0x10;
    *(uint64_t*)v12 = v4;
    uint64_t v13 = v1 + 0x18;
    *(uint64_t*)v13 = v5;
    uint64_t v14 = v1 - 0x6c;
    *(uint32_t*)v14 = v6;
    uint64_t v15 = v1 - 0x6d;
    *(uint8_t*)v15 = 0;
    uint64_t v16 = v1 - 0x68;
    *(uint64_t*)v16 = 0;
    uint64_t v17 = v1 - 0x50;
    *(uint64_t*)v17 = 0;
    uint64_t v18 = v1 - 0x30;
    *(uint128_t*)v18 = v7;
    uint64_t v19 = v1 - 0x6e;
    *(uint8_t*)v19 = 0;
    tx2_internal_server_terrainInit(v6) /* arguments inferred */;
    int32_t v20 = g_19d7fc0 + 1;
    g_19d7fc0 = v20;
    if (v20 < 0) sync_runtime_SemacquireMutex(&g_19d7fbc, 0, 0) /* arguments inferred */;
    uint64_t v21 = v1 - 0x20;
    *(uint128_t*)v21 = unknown_xmm15_b4f7e7;
    *(uint64_t*)v21 = (uint64_t)tx2_internal_server_terrainNearest_func1 /* 0xb4fa60 */;
    *(uint64_t*)(v1 - 0x18) = (uint64_t)&g_19d7fb0;
    *(uint64_t*)v11 = v21;
    *(uint8_t*)v15 = 1;
    struct s_b4f780_1 *v22 = (struct s_b4f780_1 *)runtime_mapaccess1_fast32(&g_c5c120, g_197e540, *(uint32_t*)v14) /* arguments inferred */;
    uint64_t *v23 = v22->field_0;
    uint64_t v24 = v1 - 0x38;
    *(uint64_t*)v24 = (uint64_t)v23;
    uint64_t v25 = v22->field_8;
    uint64_t v26 = v1 - 0x60;
    *(uint64_t*)v26 = v25;
    uint128_t v27 = (uint128_t)g_100f8e0;
    uint64_t v28 = 0;
    uint128_t v29 = unknown_xmm15_b4f853;
    while ((int64_t)v28 < (int64_t)v25) {
        uint64_t v30 = v1 - 0x58;
        *(uint64_t*)v30 = v28;
        uint64_t v31 = v1 - 0x48;
        *(uint64_t*)v31 = v27;
        uint64_t v32 = v28 + v28 * 4;
        uint64_t v33 = v1 - 0x40;
        *(uint64_t*)v33 = v32;
        uint64_t *v34 = v23 + v32;
        uint128_t v35 = __x86_float_bits64_subtract__xmm0(mxcsr=v8, xmm0=(uint128_t)*v34, src=(uint64_t)*(uint64_t*)v12);
        uint128_t v36 = (uint128_t)v34[2];
        *(uint64_t*)v10 = v35;
        uint128_t v37 = __x86_float_bits64_subtract__xmm2(mxcsr=v8, xmm2=v36, src=(uint64_t)*(uint64_t*)v13);
        *(uint64_t*)(v1 - 0x80) = v37;
        math_archHypot(v28) /* arguments inferred */;
        v27 = (uint128_t)*(uint64_t*)(v1 - 0x78);
        uint128_t v38 = (uint128_t)*(uint64_t*)v31;
        flags_t v39 = __x86_float_bits64_compare_unordered__flags(mxcsr=v8, xmm1=v38, src=(uint64_t)v27);
        if (__x86_cond_be(v39)) {
            v23 = *(uint64_t **)v24;
            v27 = v38;
        } else {
            v23 = *(uint64_t **)v24;
            uint64_t *v40 = v23 + *(uint64_t*)v33;
            uint64_t v41 = v40[3];
            uint64_t v42 = v40[4];
            *(uint64_t*)v16 = v40[1];
            *(uint64_t*)v18 = v41;
            *(uint64_t*)(v1 - 0x28) = v42;
        }
        v28 = *(uint64_t*)v30 + 1;
        v25 = *(uint64_t*)v26;
        v29 = 0;
    }
    flags_t v43 = __x86_float_bits64_compare_unordered__flags(mxcsr=v8, xmm0=v27, src=(uint64_t)g_100f8d8);
    if (__x86_cond_a(v43)) {
        *(uint64_t*)v16 = 0;
        *(uint64_t*)v17 = v27;
        *(uint128_t*)v18 = v29;
        *(uint8_t*)v19 = 0;
        *(uint8_t*)v15 = 0;
        v44 = *(uint64_t*)(*(uint64_t*)v11);
        ((uint64_t (*)())v44)(v44) /* arguments inferred */;
        return *(uint64_t*)v18;
    }
    flags_t v45 = __x86_float_bits64_compare_unordered__flags(mxcsr=v8, xmm0=v27, src=(uint64_t)g_100f528);
    if (!__x86_cond_be(v45)) {
        *(uint64_t*)v16 = 0;
        *(uint64_t*)v17 = v27;
        *(uint128_t*)v18 = v29;
        *(uint8_t*)v19 = 0;
        *(uint8_t*)v15 = 0;
        v44 = *(uint64_t*)(*(uint64_t*)v11);
        ((uint64_t (*)())v44)(v44) /* arguments inferred */;
        return *(uint64_t*)v18;
    }
    *(uint64_t*)v17 = v27;
    *(uint8_t*)v19 = 1;
    *(uint8_t*)v15 = 0;
    uint64_t v46 = *(uint64_t*)(*(uint64_t*)v11);
    ((uint64_t (*)())v46)(v46) /* arguments inferred */;
    return *(uint64_t*)v18;
}
