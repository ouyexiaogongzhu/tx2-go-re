struct s_b451e0_1 {
    uint8_t pad_0[0x50];
    uint64_t field_50;
    uint64_t field_58;
};
struct s_b451e0_2 {
    uint8_t pad_0[0x50];
    uint64_t field_50;
    uint64_t field_58;
};
// assumes: go_internal_amd64 at 12 calls with inferred arguments; the return value is not shown: every call in the image (4 sites) overwrites the result registers before reading them
void tx2_internal_server___Server__stoneBackCoolRefund(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8) {
    extern uint8_t g_19d6bf4;
    uint64_t v10;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rsi;
    uint64_t v5 = rcx;
    uint64_t v6 = rdi;
    uint64_t v7 = rax;
    uint64_t v8 = r8;
    uint64_t v9 = rbx;
    while (true) {
        v10 = v1 - 0x30;
        if (v10 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v7;
        *(uint64_t*)(v1 + 0x10) = v9;
        *(uint64_t*)(v1 + 0x18) = v5;
        *(uint64_t*)(v1 + 0x20) = v6;
        *(uint64_t*)(v1 + 0x28) = v4;
        *(uint64_t*)(v1 + 0x30) = v8;
        runtime_morestack_noctxt(/* unknown arguments */);
        v7 = *(uint64_t*)(unknown_rsp_b454d6 + 8);
        v9 = *(uint64_t*)(unknown_rsp_b454d6 + 0x10);
        v5 = *(uint64_t*)(unknown_rsp_b454d6 + 0x18);
        v6 = *(uint64_t*)(unknown_rsp_b454d6 + 0x20);
        v4 = *(uint64_t*)(unknown_rsp_b454d6 + 0x28);
        v8 = *(uint64_t*)(unknown_rsp_b454d6 + 0x30);
        v1 = unknown_rsp_b454d6;
        v2 = unknown_r14_b454d6;
        v3 = unknown_rbp_b454d6;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v11 = v1 + 0x28;
    *(uint64_t*)v11 = v4;
    if (v5 == 0 || g_19d6bf4 == 0) return;
    uint64_t v12 = v5 + 0x1c1;
    if (*(uint8_t*)v12 == 0) return;
    if (v6 != 0 && *(uint64_t*)(v5 + 0x1c8) != v6) return;
    uint64_t v13 = v1 + 0x18;
    *(uint64_t*)v13 = v5;
    uint64_t v14 = v1 + 0x30;
    *(uint64_t*)v14 = v8;
    *(uint64_t*)v11 = v4;
    uint64_t v15 = v1 + 8;
    *(uint64_t*)v15 = v7;
    uint64_t v16 = v5 + 0x128;
    uint64_t v17 = v1 - 0x70;
    *(uint64_t*)v17 = *(uint64_t*)v16;
    uint64_t v18 = *(uint64_t*)(v5 + 0x1d0);
    uint64_t v19 = v1 - 0x78;
    *(uint64_t*)v19 = v18;
    *(uint8_t*)v12 = 0;
    *(uint64_t*)v16 = v18;
    if (v9 != 0) {
        uint64_t v20 = *(uint64_t*)(v9 + 0xd0);
        if ((int64_t)v20 > 0) {
            uint64_t *v21 = *(uint64_t **)(v7 + 8);
            if (v21 != 0) {
                uint64_t v22 = v1 + 0x10;
                *(uint64_t*)v22 = v9;
                uint64_t v24;
                uint64_t v23 = tx2_internal_store___Db__SaveCharacterStoneBackAt(v21[2], v20, v18, v18, v4, v8, v20, v21, &rbx=v24) /* arguments inferred */;
                if (v23 != 0) {
                    *(uint64_t*)(v1 - 0x80) = v23;
                    *(uint64_t*)(v1 - 0x60) = v24;
                    struct s_b451e0_1 *v25 = (struct s_b451e0_1 *)*(uint64_t*)v13;
                    uint64_t v26 = v1 - 0x58;
                    uint64_t v27 = v25->field_50;
                    uint64_t v28 = v25->field_58;
                    *(uint128_t*)v26 = unknown_xmm15_b452e0;
                    uint64_t v29 = runtime_convTstring(v27, v28, v25) /* arguments inferred */;
                    *(uint64_t*)v26 = (uint64_t)&g_c42c20;
                    *(uint64_t*)(v1 - 0x50) = v29;
                    uint64_t v30 = fmt_Sprintf(&g_d445bd, 0x74, v26, 1, 1) /* arguments inferred */;
                    tx2_internal_logg___Logger__Error(*(uint64_t*)(*(uint64_t*)v15), v30) /* arguments inferred */;
                }
                v7 = *(uint64_t*)v15;
                v5 = *(uint64_t*)v13;
                v9 = *(uint64_t*)v22;
            }
        }
    }
    tx2_internal_server___Server__stoneBackCoolClear(v7, v9, v5) /* arguments inferred */;
    struct s_b451e0_2 *v31 = (struct s_b451e0_2 *)*(uint64_t*)v13;
    uint64_t v32 = v1 - 0x68;
    *(uint64_t*)v32 = v31->field_50;
    uint64_t v33 = v1 - 0x88;
    *(uint64_t*)v33 = v31->field_58;
    uint64_t v34 = v1 - 0x48;
    *(uint128_t*)v34 = unknown_xmm15_b45380;
    uint64_t v35 = v1 - 0x38;
    *(uint128_t*)v35 = unknown_xmm15_b45380;
    uint64_t v36 = v1 - 0x28;
    *(uint128_t*)v36 = unknown_xmm15_b45380;
    uint64_t v37 = v1 - 0x18;
    *(uint128_t*)v37 = unknown_xmm15_b45380;
    uint64_t v38 = runtime_convTstring(*(uint64_t*)v11, *(uint64_t*)v14) /* arguments inferred */;
    *(uint64_t*)v34 = (uint64_t)&g_c42c20;
    *(uint64_t*)(v1 - 0x40) = v38;
    uint64_t v39 = runtime_convTstring(*(uint64_t*)v32, *(uint64_t*)v33) /* arguments inferred */;
    *(uint64_t*)v35 = (uint64_t)&g_c42c20;
    *(uint64_t*)v10 = v39;
    uint64_t v40 = runtime_convT64(*(uint64_t*)v17) /* arguments inferred */;
    *(uint64_t*)v36 = (uint64_t)&g_c42420;
    *(uint64_t*)(v1 - 0x20) = v40;
    uint64_t v41 = runtime_convT64(*(uint64_t*)v19) /* arguments inferred */;
    *(uint64_t*)v37 = (uint64_t)&g_c42420;
    *(uint64_t*)(v1 - 0x10) = v41;
    uint64_t v42 = fmt_Sprintf(&g_d56336, 0xa5, v34, 4, 4) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)(*(uint64_t*)v15), v42) /* arguments inferred */;
}
