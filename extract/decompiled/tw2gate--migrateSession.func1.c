struct s_af0940_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_af0940_2 {
    uint8_t pad_0[4];
    uint32_t field_4;
    uint64_t field_8;
    uint64_t field_10;
};
// assumes: go_internal_amd64 at 7 calls with inferred arguments
uint64_t main_migrateSession_func1(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    uint64_t v9;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rdx;
    uint128_t v6 = xmm15;
    uint8_t v7 = rax;
    uint64_t v8 = rcx;
    while (true) {
        v9 = v1 - 0x20;
        if (v9 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint8_t*)(v1 + 8) = v7;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v8;
        runtime_morestack(/* unknown arguments */);
        v7 = *(uint8_t*)(unknown_rsp_af0b14 + 8);
        v4 = *(uint64_t*)(unknown_rsp_af0b14 + 0x10);
        v8 = *(uint64_t*)(unknown_rsp_af0b14 + 0x18);
        v1 = unknown_rsp_af0b14;
        v2 = unknown_r14_af0b14;
        v3 = unknown_rbp_af0b14;
        v5 = unknown_rdx_af0b14;
        v6 = unknown_xmm15_af0b14;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 0x10) = v4;
    struct s_af0940_1 *v10 = (struct s_af0940_1 *)*(uint64_t*)(v5 + 0x10);
    uint64_t v11 = *(uint64_t*)(v5 + 0x18);
    struct s_af0940_2 *v12 = (struct s_af0940_2 *)*(uint64_t*)(v5 + 8);
    if (v12->field_4 == 0) return;
    uint64_t v13 = v1 - 0x58;
    *(uint128_t*)v13 = v6;
    if (v10->field_0 == 0 || v10->field_0 == (uint64_t)&g_17255f4) {
        *(uint128_t*)v13 = v6;
    } else {
        uint64_t v14 = v10->field_8;
        *(uint64_t*)v13 = v10->field_0;
        *(uint64_t*)(v1 - 0x50) = v14;
    }
    uint64_t v15 = *(uint64_t*)(v1 - 0x50);
    if (*(uint64_t*)v13 == 0) {
        uint64_t v16 = v1 - 0x68;
        *(uint64_t*)v16 = v11;
        uint64_t v17 = v1 - 0x48;
        *(uint128_t*)v17 = v6;
        uint64_t v18 = runtime_convT32(v12->field_4, v4, v8) /* arguments inferred */;
        *(uint64_t*)v17 = (uint64_t)&g_b279c0;
        *(uint64_t*)(v1 - 0x40) = v18;
        uint64_t v19 = fmt_Sprintf(&g_beb35d, 0x3b, v17, 1, 1) /* arguments inferred */;
        return tx2_internal_logg___Logger__Info(*(uint64_t*)v16, v19) /* arguments inferred */;
    }
    uint64_t v20 = v1 - 0x60;
    *(uint64_t*)v20 = v15;
    uint64_t v21 = v1 - 0x70;
    *(uint64_t*)v21 = *(uint64_t*)v13;
    uint64_t v22 = v1 - 0x38;
    *(uint128_t*)v22 = v6;
    uint64_t v23 = v1 - 0x28;
    *(uint128_t*)v23 = v6;
    uint64_t v24 = v1 - 0x18;
    *(uint128_t*)v24 = v6;
    *(uint32_t*)v22 = v12->field_4;
    uint64_t v25 = v12->field_10;
    uint64_t v26 = v1 - 0x30;
    *(uint64_t*)v26 = v12->field_8;
    *(uint64_t*)v23 = v25;
    *(uint8_t*)v9 = v7;
    *(uint64_t*)v24 = v4;
    *(uint64_t*)(v1 - 0x10) = v8;
    uint64_t v27 = tx2_internal_cluster_SessionMigrateAck_Encode(*(uint32_t*)v22, *(uint64_t*)v26, v25, *(uint8_t*)v9, v4, v8, v25, v11, v15) /* arguments inferred */;
    if (*(uint64_t*)v21 != (uint64_t)&g_b8eba0) {
        runtime_panicdottypeE(*(uint64_t*)v21, (uint64_t)&g_b8eba0, &g_b34f80) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    return tx2_internal_cluster___Node__Send(*(uint64_t*)v20, v27) /* arguments inferred */;
}
