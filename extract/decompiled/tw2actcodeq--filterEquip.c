// assumes: go_internal_amd64 at 7 calls with inferred arguments
void main_filterEquip(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8, uint64_t r9, uint64_t r10, uint64_t r11) {
    extern uint32_t g_bf69a0;
    uint64_t v23, v24, v30, v31, v32;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rdi;
    uint64_t v6 = r9;
    uint64_t v7 = rbx;
    uint64_t v8 = r11;
    uint64_t v9 = r10;
    uint64_t v10 = rcx;
    uint64_t v11 = rsi;
    uint64_t v12 = r8;
    while (v1 - 0x148 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 0x20) = v4;
        *(uint64_t*)(v1 + 0x28) = v7;
        *(uint64_t*)(v1 + 0x30) = v10;
        *(uint64_t*)(v1 + 0x38) = v5;
        *(uint64_t*)(v1 + 0x40) = v11;
        *(uint64_t*)(v1 + 0x48) = v12;
        *(uint64_t*)(v1 + 0x50) = v6;
        *(uint64_t*)(v1 + 0x58) = v9;
        *(uint64_t*)(v1 + 0x60) = v8;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_62c3b7 + 0x20);
        v7 = *(uint64_t*)(unknown_rsp_62c3b7 + 0x28);
        v10 = *(uint64_t*)(unknown_rsp_62c3b7 + 0x30);
        v5 = *(uint64_t*)(unknown_rsp_62c3b7 + 0x38);
        v11 = *(uint64_t*)(unknown_rsp_62c3b7 + 0x40);
        v12 = *(uint64_t*)(unknown_rsp_62c3b7 + 0x48);
        v6 = *(uint64_t*)(unknown_rsp_62c3b7 + 0x50);
        v9 = *(uint64_t*)(unknown_rsp_62c3b7 + 0x58);
        v8 = *(uint64_t*)(unknown_rsp_62c3b7 + 0x60);
        v1 = unknown_rsp_62c3b7;
        v2 = unknown_r14_62c3b7;
        v3 = unknown_rbp_62c3b7;
    }
    uint64_t v13 = v1 - 8;
    *(uint64_t*)v13 = v3;
    *(uint64_t*)(v1 + 0x20) = v4;
    *(uint64_t*)(v1 + 0x38) = v5;
    uint64_t v14 = v1 + 0x50;
    *(uint64_t*)v14 = v6;
    if (v7 == 0) return;
    uint64_t v15 = v1 + 0x60;
    *(uint64_t*)v15 = v8;
    uint64_t v16 = v1 + 0x28;
    *(uint64_t*)v16 = v7;
    *(uint64_t*)v14 = v6;
    uint64_t v17 = v1 + 0x58;
    *(uint64_t*)v17 = v9;
    uint64_t v18 = v1 + 0x18;
    uint64_t v19 = *(uint64_t*)v18;
    uint64_t v20 = 0;
    while (true) {
        uint64_t v21 = v1 - 0xb8;
        uint64_t v22 = v1 - 0x1d8;
        *(uint64_t*)v22 = v13;
        v23 = sub_463746(v4, &rbx=v24) /* arguments inferred */;
        v13 = *(uint64_t*)v22;
        if (v8 == 0 || *(uint64_t*)(v1 - 0xa0) == v8) {
            uint64_t v25 = v1 - 0xc0;
            *(uint64_t*)v25 = unknown_r12_62c175;
            uint64_t v26 = v1 - 0xd8;
            *(uint64_t*)v26 = v20;
            uint64_t v27 = v1 - 0xc8;
            *(uint64_t*)v27 = v23;
            uint64_t v28 = v1 - 0xe0;
            *(uint64_t*)v28 = v12;
            uint64_t v29 = v1 - 0xe8;
            *(uint64_t*)v29 = unknown_r13_62c175;
            if ((int64_t)v19 < 0 || *(uint64_t*)(v1 - 0x40) == v19) {
                *(uint64_t*)v22 = v13;
                sub_463746(v23) /* arguments inferred */;
                v13 = *(uint64_t*)v22;
                if ((uint8_t)main_matchKw(v6, v9, *(uint64_t*)(v1 + 8), *(uint64_t*)(v1 + 0x10)) /* arguments inferred */ == 0) {
                    v23 = *(uint64_t*)v27;
                    v20 = *(uint64_t*)v26;
                    v19 = *(uint64_t*)v18;
                    v24 = *(uint64_t*)v16;
                    v6 = *(uint64_t*)v14;
                    v9 = *(uint64_t*)v17;
                    v8 = *(uint64_t*)v15;
                    v12 = *(uint64_t*)v28;
                } else {
                    v30 = *(uint64_t*)v29;
                    v31 = v30 + 1;
                    v12 = *(uint64_t*)v28;
                    if (v12 < v31) {
                        uint64_t v33;
                        v32 = runtime_growslice(&g_68d880, *(uint64_t*)v25, v30, v12, v31, &rbx=v33, &rcx=v12) /* arguments inferred */;
                        v31 = v33 + 1;
                        v30 = *(uint64_t*)v29;
                    } else {
                        v32 = *(uint64_t*)v25;
                    }
                    uint64_t v34 = v32 + v30 * 0xb0;
                    if (g_bf69a0 != 0) {
                        *(uint64_t*)(v1 - 0xd0) = v32;
                        *(uint64_t*)(v1 - 0xf0) = v31;
                        uint64_t v35 = v1 - 0xf8;
                        *(uint64_t*)v35 = v12;
                        runtime_typedmemmove(&g_68d880, v34, v21) /* arguments inferred */;
                        v12 = *(uint64_t*)v35;
                    } else {
                        *(uint64_t*)v22 = v13;
                        sub_463746(v32, v34) /* arguments inferred */;
                        v13 = *(uint64_t*)v22;
                    }
                    v24 = *(uint64_t*)v16;
                    v6 = *(uint64_t*)v14;
                    v9 = *(uint64_t*)v17;
                    v8 = *(uint64_t*)v15;
                    v23 = *(uint64_t*)v27;
                    v20 = *(uint64_t*)v26;
                    v19 = *(uint64_t*)v18;
                }
            }
        }
        v20 = v20 + 1;
        if ((int64_t)v24 <= (int64_t)v20) return;
        v4 = v23 + 0xb0;
    }
}
