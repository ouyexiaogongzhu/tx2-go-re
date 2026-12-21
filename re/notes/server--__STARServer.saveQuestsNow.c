struct s_a76760_1 {
    uint8_t pad_0[0xe0];
    uint64_t field_e0;
    uint64_t field_e8;
    uint64_t field_f0;
    uint64_t field_f8;
    uint64_t field_100;
    uint64_t field_108;
};
struct s_a76760_2 {
    uint8_t pad_0[0xc0];
    uint64_t field_c0;
    uint64_t field_c8;
};
// assumes: go_internal_amd64 at 17 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void tx2_internal_server___Server__saveQuestsNow(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi) {
    uint64_t v9;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rcx;
    uint64_t v6 = rbx;
    uint64_t v7 = rdi;
    uint64_t v8 = rsi;
    while (true) {
        v9 = v1 - 0x20;
        if (v9 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v6;
        *(uint64_t*)(v1 + 0x18) = v5;
        *(uint64_t*)(v1 + 0x20) = v7;
        *(uint64_t*)(v1 + 0x28) = v8;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_a76aa5 + 8);
        v6 = *(uint64_t*)(unknown_rsp_a76aa5 + 0x10);
        v5 = *(uint64_t*)(unknown_rsp_a76aa5 + 0x18);
        v7 = *(uint64_t*)(unknown_rsp_a76aa5 + 0x20);
        v8 = *(uint64_t*)(unknown_rsp_a76aa5 + 0x28);
        v1 = unknown_rsp_a76aa5;
        v2 = unknown_r14_a76aa5;
        v3 = unknown_rbp_a76aa5;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v10 = v1 + 8;
    *(uint64_t*)v10 = v4;
    uint64_t v11 = v1 + 0x18;
    *(uint64_t*)v11 = v5;
    uint64_t v12 = v1 + 0x10;
    *(uint64_t*)v12 = v6;
    uint64_t v13 = v1 + 0x20;
    *(uint64_t*)v13 = v7;
    uint64_t v14 = v1 + 0x28;
    *(uint64_t*)v14 = v8;
    uint64_t v17;
    uint64_t v16;
    uint8_t v15 = tx2_internal_server_roleSaveSkipReason(v6, v5, v5, v7, v8, &rbx=v17, &rcx=v16) /* arguments inferred */;
    if (v15 != 0) {
        uint64_t v18 = v1 - 0x40;
        *(uint64_t*)v18 = v17;
        uint64_t v19 = v1 - 0x60;
        *(uint64_t*)v19 = v16;
        uint64_t v20 = v1 - 0x28;
        *(uint128_t*)v20 = unknown_xmm15_a767b4;
        uint64_t v21 = v1 - 0x18;
        *(uint128_t*)v21 = unknown_xmm15_a767b4;
        uint64_t v22 = runtime_convTstring(*(uint64_t*)v13, *(uint64_t*)v14) /* arguments inferred */;
        *(uint64_t*)v20 = (uint64_t)&g_c42c20;
        *(uint64_t*)v9 = v22;
        uint64_t v23 = runtime_convTstring(*(uint64_t*)v18, *(uint64_t*)v19, (uint64_t)&g_c42c20) /* arguments inferred */;
        *(uint64_t*)v21 = (uint64_t)&g_c42c20;
        *(uint64_t*)(v1 - 0x10) = v23;
        uint64_t v24 = fmt_Sprintf(&g_d000e1, 0x23, v20, 2, 2) /* arguments inferred */;
        tx2_internal_logg___Logger__Info(*(uint64_t*)(*(uint64_t*)v10), v24) /* arguments inferred */;
        return;
    }
    uint64_t v25 = *(uint64_t*)(*(uint64_t*)v12 + 0xd0);
    uint64_t v26 = v1 - 0x48;
    *(uint64_t*)v26 = v25;
    uint64_t *v27 = *(uint64_t **)v10;
    struct s_a76760_1 *v28 = (struct s_a76760_1 *)*(uint64_t*)v11;
    uint64_t v29 = v28->field_100;
    uint64_t v30 = v28->field_108;
    uint64_t v32;
    uint64_t v31 = tx2_internal_store___Store__SaveCharacterQuests(v27[1], v25, v28->field_e0, v28->field_e8, v28->field_f0, v28->field_f8, v29, v30, v27, &rbx=v32) /* arguments inferred */;
    if (v31 != 0) {
        *(uint64_t*)(v1 - 0x50) = v31;
        *(uint64_t*)(v1 - 0x30) = v32;
        uint64_t v33 = v1 - 0x28;
        *(uint128_t*)v33 = unknown_xmm15_a76820;
        uint64_t v34 = v1 - 0x18;
        *(uint128_t*)v34 = unknown_xmm15_a76820;
        uint64_t v35 = runtime_convTstring(*(uint64_t*)v13, *(uint64_t*)v14) /* arguments inferred */;
        *(uint64_t*)v33 = (uint64_t)&g_c42c20;
        *(uint64_t*)v9 = v35;
        uint64_t v36 = runtime_convT64(*(uint64_t*)v26) /* arguments inferred */;
        *(uint64_t*)v34 = (uint64_t)&g_c42420;
        *(uint64_t*)(v1 - 0x10) = v36;
        uint64_t v37 = fmt_Sprintf(&g_d10a1a, 0x32, v33, 2, 2) /* arguments inferred */;
        tx2_internal_logg___Logger__Error(*(uint64_t*)(*(uint64_t*)v10), v37) /* arguments inferred */;
    }
    struct s_a76760_2 *v38 = (struct s_a76760_2 *)*(uint64_t*)v12;
    uint64_t v39 = tx2_internal_server_questKillsSnapshot(v38->field_c0, v38->field_c8, v38) /* arguments inferred */;
    uint64_t v41;
    uint64_t v40 = tx2_internal_store___Store__SaveCharacterQuestProgress(*(uint64_t*)(*(uint64_t*)v10 + 8), *(uint64_t*)v26, v39, &rbx=v41) /* arguments inferred */;
    if (v40 != 0) {
        *(uint64_t*)(v1 - 0x58) = v40;
        *(uint64_t*)(v1 - 0x38) = v41;
        uint64_t v42 = v1 - 0x28;
        *(uint128_t*)v42 = unknown_xmm15_a7690d;
        uint64_t v43 = v1 - 0x18;
        *(uint128_t*)v43 = unknown_xmm15_a7690d;
        uint64_t v44 = runtime_convTstring(*(uint64_t*)v13, *(uint64_t*)v14) /* arguments inferred */;
        *(uint64_t*)v42 = (uint64_t)&g_c42c20;
        *(uint64_t*)v9 = v44;
        uint64_t v45 = runtime_convT64(*(uint64_t*)v26) /* arguments inferred */;
        *(uint64_t*)v43 = (uint64_t)&g_c42420;
        *(uint64_t*)(v1 - 0x10) = v45;
        uint64_t v46 = fmt_Sprintf(&g_d162c0, 0x38, v42, 2, 2) /* arguments inferred */;
        tx2_internal_logg___Logger__Error(*(uint64_t*)(*(uint64_t*)v10), v46) /* arguments inferred */;
    }
}
