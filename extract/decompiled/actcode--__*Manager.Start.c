struct s_7d43e0_1 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
};
struct s_7d43e0_2 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
};
// assumes: go_internal_amd64 at 22 calls with inferred arguments
uint64_t tx2_internal_actcode___Manager__Start(uint64_t rax) {
    uint8_t v27;
    uint64_t v5;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    while (true) {
        v5 = v1 - 0x68;
        if (v5 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_7d47b6 + 8);
        v1 = unknown_rsp_7d47b6;
        v2 = unknown_r14_7d47b6;
        v3 = unknown_rbp_7d47b6;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v6 = v1 + 8;
    *(uint64_t*)v6 = v4;
    uint64_t v7 = *(uint64_t*)v4;
    uint64_t v10;
    uint64_t v9;
    uint64_t v8 = tx2_internal_store___Db__CountActCodes(v7, 1, v7, &rbx=v10, &rcx=v9) /* arguments inferred */;
    bool v11 = v10 == 0;
    if (!v11) {
        uint64_t v12 = v1 - 0x88;
        *(uint128_t*)v12 = unknown_xmm15_7d4419;
        if (!v11) v10 = *(uint64_t*)(v10 + 8);
        *(uint64_t*)v12 = v10;
        *(uint64_t*)(v1 - 0x80) = v9;
        return fmt_Errorf(&g_cf57b6, 0x1c, v12, 1, 1) /* arguments inferred */;
    }
    uint64_t v13 = v1 - 0xb0;
    *(uint64_t*)v13 = v8;
    uint64_t v16;
    uint64_t v15;
    uint64_t v17;
    uint64_t v14 = tx2_internal_store___Db__ActCodeBatchAt(*(uint64_t*)(*(uint64_t*)v6), &rbx=v16, &rcx=v15, &rdi=v17) /* arguments inferred */;
    bool v18 = v15 == 0;
    if (!v18) {
        uint64_t v19 = v1 - 0x88;
        *(uint128_t*)v19 = unknown_xmm15_7d4479;
        if (!v18) v15 = *(uint64_t*)(v15 + 8);
        *(uint64_t*)v19 = v15;
        *(uint64_t*)(v1 - 0x80) = v17;
        return fmt_Errorf(&g_cf57d2, 0x1c, v19, 1, 1) /* arguments inferred */;
    }
    uint64_t v20 = v1 - 0x90;
    *(uint64_t*)v20 = v14;
    uint64_t v21 = v1 - 0xa0;
    *(uint64_t*)v21 = v16;
    uint64_t v22 = time_Now(v14) /* arguments inferred */;
    uint64_t v24;
    uint64_t v23 = time_Time_Format(v22, &rbx=v24) /* arguments inferred */;
    uint64_t v25 = v1 - 0x98;
    *(uint64_t*)v25 = v23;
    uint64_t v26 = v1 - 0xc0;
    *(uint64_t*)v26 = v24;
    if (*(uint64_t*)v13 != 0 && v24 == *(uint64_t*)v21) {
        v27 = runtime_memequal(*(uint64_t*)v20, v23, *(uint64_t*)v21) /* arguments inferred */ ^ 1;
    } else {
        v27 = 1;
    }
    if (v27 == 0) {
        uint64_t *v28 = *(uint64_t **)v6;
        uint64_t v30;
        uint64_t v29 = tx2_internal_store___Db__CountActCodes(*v28, 0, v28, &rbx=v30) /* arguments inferred */;
        uint64_t v31 = v1 - 0xb8;
        *(uint64_t*)v31 = v29;
        uint64_t v32 = v1 - 0xa8;
        *(uint64_t*)v32 = v30;
        uint64_t v33 = v1 - 0x48;
        *(uint128_t*)v33 = unknown_xmm15_7d4676;
        uint64_t v34 = v1 - 0x38;
        *(uint128_t*)v34 = unknown_xmm15_7d4676;
        uint64_t v35 = v1 - 0x28;
        *(uint128_t*)v35 = unknown_xmm15_7d4676;
        uint64_t v36 = v1 - 0x18;
        *(uint128_t*)v36 = unknown_xmm15_7d4676;
        uint64_t v37 = runtime_convT64(*(uint64_t*)v13) /* arguments inferred */;
        *(uint64_t*)v33 = (uint64_t)&g_c42360;
        *(uint64_t*)(v1 - 0x40) = v37;
        uint64_t v38 = runtime_convT64((*(uint64_t*)v32 != 0 ? 0 : *(uint64_t*)v31)) /* arguments inferred */;
        *(uint64_t*)v34 = (uint64_t)&g_c42360;
        *(uint64_t*)(v1 - 0x30) = v38;
        uint64_t v39 = runtime_convTstring(*(uint64_t*)v20, *(uint64_t*)v21, (uint64_t)&g_c42360) /* arguments inferred */;
        *(uint64_t*)v35 = (uint64_t)&g_c42c20;
        *(uint64_t*)(v1 - 0x20) = v39;
        uint64_t v40 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v6 + 0x28)) /* arguments inferred */;
        *(uint64_t*)v36 = (uint64_t)&g_c42360;
        *(uint64_t*)(v1 - 0x10) = v40;
        uint64_t v41 = fmt_Sprintf(&g_d2e288, 0x54, v33, 4, 4) /* arguments inferred */;
        struct s_7d43e0_2 *v42 = (struct s_7d43e0_2 *)*(uint64_t*)v6;
        ((uint64_t (*)())*(uint64_t*)(v42->field_8 + 0x20))(v42->field_10, v41) /* arguments inferred */;
    } else {
        uint64_t v43;
        tx2_internal_actcode___Manager__RefreshNow(*(uint64_t*)v6, &rbx=v43) /* arguments inferred */;
        if (v43 != 0) return v43;
        uint64_t v44 = v1 - 0x78;
        *(uint128_t*)v44 = unknown_xmm15_7d4554;
        *(uint128_t*)v5 = unknown_xmm15_7d4554;
        uint64_t v45 = v1 - 0x58;
        *(uint128_t*)v45 = unknown_xmm15_7d4554;
        bool v46 = *(uint64_t*)v13 == 0;
        uint64_t v47 = runtime_convTstring((uint64_t)(v46 ? (uint64_t)&g_cfd75a : (uint64_t)&g_cddbf0), (uint64_t)(v46 ? 0x21 : 0xf), (uint64_t)&g_cfd75a) /* arguments inferred */;
        *(uint64_t*)v44 = (uint64_t)&g_c42c20;
        *(uint64_t*)(v1 - 0x70) = v47;
        uint64_t v48 = runtime_convTstring(*(uint64_t*)v20, *(uint64_t*)v21, (uint64_t)&g_c42c20) /* arguments inferred */;
        *(uint64_t*)v5 = (uint64_t)&g_c42c20;
        *(uint64_t*)(v1 - 0x60) = v48;
        uint64_t v49 = runtime_convTstring(*(uint64_t*)v25, *(uint64_t*)v26, (uint64_t)&g_c42c20) /* arguments inferred */;
        *(uint64_t*)v45 = (uint64_t)&g_c42c20;
        *(uint64_t*)(v1 - 0x50) = v49;
        uint64_t v50 = fmt_Sprintf(&g_d19659, 0x3c, v44, 3, 3) /* arguments inferred */;
        struct s_7d43e0_1 *v51 = (struct s_7d43e0_1 *)*(uint64_t*)v6;
        ((uint64_t (*)())*(uint64_t*)(v51->field_8 + 0x20))(v51->field_10, v50) /* arguments inferred */;
    }
    tx2_internal_actcode___Manager__scheduleNext(*(uint64_t*)v6) /* arguments inferred */;
    return 0;
}
