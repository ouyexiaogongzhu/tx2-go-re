struct s_7d4ba0_1 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
};
struct s_7d4ba0_2 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
};
// assumes: go_internal_amd64 at 14 calls with inferred arguments
uint64_t tx2_internal_actcode___Manager__tick(uint64_t rax) {
    uint8_t v16;
    uint64_t v17;
    struct s_7d4ba0_2 *v18;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_7d4d71 + 8);
        v1 = unknown_rsp_7d4d71;
        v2 = unknown_r14_7d4d71;
        v3 = unknown_rbp_7d4d71;
    }
    *(uint64_t*)(v1 - 8) = v3;
    if (*(uint32_t*)(v4 + 0x48) != 0) return;
    uint64_t v5 = v1 + 8;
    *(uint64_t*)v5 = v4;
    uint64_t v6 = time_Now(v4) /* arguments inferred */;
    uint64_t v8;
    uint64_t v7 = time_Time_Format(v6, &rbx=v8) /* arguments inferred */;
    uint64_t v9 = v1 - 0x38;
    *(uint64_t*)v9 = v7;
    uint64_t v10 = v1 - 0x50;
    *(uint64_t*)v10 = v8;
    uint64_t v13;
    uint64_t v12;
    uint64_t v11 = tx2_internal_store___Db__ActCodeBatchAt(*(uint64_t*)(*(uint64_t*)v5), &rbx=v13, &rcx=v12) /* arguments inferred */;
    uint64_t v14 = v1 - 0x30;
    *(uint64_t*)v14 = v11;
    uint64_t v15 = v1 - 0x40;
    *(uint64_t*)v15 = v13;
    if (v12 == 0 && *(uint64_t*)v10 == v13) {
        v16 = runtime_memequal(v11, *(uint64_t*)v9) /* arguments inferred */;
    } else {
        v16 = 0;
    }
    if (v16 == 0) {
        tx2_internal_actcode___Manager__RefreshNow(*(uint64_t*)v5, &rbx=v17) /* arguments inferred */;
        if (v17 != 0) {
            v18 = (struct s_7d4ba0_2 *)*(uint64_t*)v5;
            ((uint64_t (*)())*(uint64_t*)(v18->field_8 + 0x18))(v18->field_10, &g_d27581, 0x4d) /* arguments inferred */;
        }
        return tx2_internal_actcode___Manager__scheduleNext(*(uint64_t*)v5) /* arguments inferred */;
    }
    uint64_t *v19 = *(uint64_t **)v5;
    uint64_t v21;
    int64_t v20 = tx2_internal_store___Db__CountActCodes(*v19, 1, v19, &rbx=v21) /* arguments inferred */;
    if (v21 != 0 || v20 <= 0) {
        tx2_internal_actcode___Manager__RefreshNow(*(uint64_t*)v5, &rbx=v17) /* arguments inferred */;
        if (v17 != 0) {
            v18 = (struct s_7d4ba0_2 *)*(uint64_t*)v5;
            ((uint64_t (*)())*(uint64_t*)(v18->field_8 + 0x18))(v18->field_10, &g_d27581, 0x4d) /* arguments inferred */;
        }
        return tx2_internal_actcode___Manager__scheduleNext(*(uint64_t*)v5) /* arguments inferred */;
    }
    uint64_t v22 = v1 - 0x48;
    *(uint64_t*)v22 = v20;
    uint64_t v23 = v1 - 0x28;
    *(uint128_t*)v23 = unknown_xmm15_7d4c56;
    uint64_t v24 = v1 - 0x18;
    *(uint128_t*)v24 = unknown_xmm15_7d4c56;
    uint64_t v25 = runtime_convTstring(*(uint64_t*)v14, *(uint64_t*)v15) /* arguments inferred */;
    *(uint64_t*)v23 = (uint64_t)&g_c42c20;
    *(uint64_t*)(v1 - 0x20) = v25;
    uint64_t v26 = runtime_convT64(*(uint64_t*)v22) /* arguments inferred */;
    *(uint64_t*)v24 = (uint64_t)&g_c42360;
    *(uint64_t*)(v1 - 0x10) = v26;
    uint64_t v27 = fmt_Sprintf(&g_d5cb2f, 0xc1, v23, 2, 2) /* arguments inferred */;
    struct s_7d4ba0_1 *v28 = (struct s_7d4ba0_1 *)*(uint64_t*)v5;
    ((uint64_t (*)())*(uint64_t*)(v28->field_8 + 0x20))(v28->field_10, v27) /* arguments inferred */;
    return tx2_internal_actcode___Manager__scheduleNext(*(uint64_t*)v5) /* arguments inferred */;
}
