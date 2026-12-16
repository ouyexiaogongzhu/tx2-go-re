struct s_51d380_1 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
};
struct s_51d380_2 {
    uint8_t pad_0[0x18];
    uint64_t field_18;
    uint64_t field_20;
};
// assumes: go_internal_amd64 at 14 calls with inferred arguments
uint64_t main_topoSummary(uint64_t rax) {
    extern uint32_t g_6c06f0;
    uint64_t v5, v10, v11, v13, v14, v24, v25, v26;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    while (true) {
        v5 = v1 - 0x120;
        if (v5 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_51d6a0 + 8);
        v1 = unknown_rsp_51d6a0;
        v2 = unknown_r14_51d6a0;
        v3 = unknown_rbp_51d6a0;
    }
    uint64_t v6 = v1 - 8;
    *(uint64_t*)v6 = v3;
    uint64_t v7 = v1 + 8;
    *(uint64_t*)v7 = v4;
    uint64_t v8 = *(uint64_t*)(v4 + 0x48);
    uint64_t v9 = *(uint64_t*)(v4 + 0x40);
    if (v8 == 0) {
        v10 = 0;
        v11 = 0;
    } else {
        uint64_t v12 = v1 - 0x148;
        *(uint64_t*)v12 = v8;
        v13 = 0;
        v14 = 0;
        v11 = 0;
        while (true) {
            uint64_t v15 = v1 - 0x1b0;
            *(uint64_t*)v15 = v6;
            v4 = sub_462b18(v4, &rbx=v10) /* arguments inferred */;
            v6 = *(uint64_t*)v15;
            uint64_t v16 = v1 - 0xa0;
            if (*(uint32_t*)v16 != 0) {
                uint64_t v17 = v1 - 0x150;
                *(uint64_t*)v17 = v13;
                uint64_t v18 = v1 - 0x138;
                *(uint64_t*)v18 = v9;
                uint64_t v19 = v1 - 0x160;
                *(uint64_t*)v19 = v10;
                uint64_t v20 = v1 - 0x140;
                *(uint64_t*)v20 = v11;
                uint64_t v21 = v1 - 0x158;
                *(uint64_t*)v21 = v14;
                uint64_t v22 = v1 - 0x128;
                *(uint128_t*)v22 = unknown_xmm15_51d56a;
                uint64_t v23 = runtime_convT32(*(uint32_t*)v16) /* arguments inferred */;
                *(uint64_t*)v22 = (uint64_t)&g_53b640;
                *(uint64_t*)v5 = v23;
                v24 = fmt_Sprintf(&g_562f92, 2, v22, 1, 1, &rbx=v25) /* arguments inferred */;
                v26 = *(uint64_t*)v19;
                v10 = v26 + 1;
                v14 = *(uint64_t*)v21;
                if (v14 < v10) {
                    uint64_t v27 = v1 - 0x130;
                    *(uint64_t*)v27 = v24;
                    *(uint64_t*)v21 = v25;
                    uint64_t v28;
                    v11 = runtime_growslice(&g_53b540, *(uint64_t*)v20, v26, v14, v10, &rbx=v28, &rcx=v14) /* arguments inferred */;
                    v10 = v28 + 1;
                    v25 = *(uint64_t*)v21;
                    v24 = *(uint64_t*)v27;
                    v26 = *(uint64_t*)v19;
                } else {
                    v11 = *(uint64_t*)v20;
                }
                uint64_t v29 = v11 + (v26 << 4);
                *(uint64_t*)(v29 + 8) = v25;
                if (g_6c06f0 != 0) {
                    runtime_gcWriteBarrier(v24) /* arguments inferred */;
                } else {
                    *(uint64_t*)v29 = v24;
                }
                v4 = *(uint64_t*)v7;
                v13 = *(uint64_t*)v17;
                v9 = *(uint64_t*)v18;
                v8 = *(uint64_t*)v12;
            }
            v13 = v13 + 1;
            if ((int64_t)v8 <= (int64_t)v13) break;
            v9 = v9 + 0xc0;
        }
    }
    uint64_t v30 = v1 - 0x160;
    *(uint64_t*)v30 = v10;
    uint64_t v31 = v1 - 0x148;
    *(uint64_t*)v31 = *(uint64_t*)(v4 + 0x48);
    uint64_t v33;
    uint64_t v32 = strings_Join(v11, &rbx=v33) /* arguments inferred */;
    uint64_t v34 = v1 - 0x130;
    *(uint64_t*)v34 = v32;
    uint64_t v35 = v1 - 0x150;
    *(uint64_t*)v35 = v33;
    uint64_t v36 = v1 - 0x118;
    *(uint64_t*)(v1 - 0x1b0) = v6;
    sub_462810(v32) /* arguments inferred */;
    struct s_51d380_1 *v37 = (struct s_51d380_1 *)*(uint64_t*)v7;
    uint64_t v38 = runtime_convTstring(v37->field_8, v37->field_10) /* arguments inferred */;
    *(uint64_t*)v36 = (uint64_t)&g_53b540;
    *(uint64_t*)(v1 - 0x110) = v38;
    struct s_51d380_2 *v39 = (struct s_51d380_2 *)*(uint64_t*)v7;
    uint64_t v40 = runtime_convTstring(v39->field_18, v39->field_20) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x108) = (uint64_t)&g_53b540;
    *(uint64_t*)(v1 - 0x100) = v40;
    uint64_t v41 = runtime_convT64(*(uint64_t*)v31) /* arguments inferred */;
    *(uint64_t*)(v1 - 0xf8) = (uint64_t)&g_53ae00;
    *(uint64_t*)(v1 - 0xf0) = v41;
    uint64_t v42 = runtime_convT64(*(uint64_t*)v30) /* arguments inferred */;
    *(uint64_t*)(v1 - 0xe8) = (uint64_t)&g_53ae00;
    *(uint64_t*)(v1 - 0xe0) = v42;
    uint64_t v43 = runtime_convTstring(*(uint64_t*)v34, *(uint64_t*)v35) /* arguments inferred */;
    *(uint64_t*)(v1 - 0xd8) = (uint64_t)&g_53b540;
    *(uint64_t*)(v1 - 0xd0) = v43;
    return fmt_Sprintf(&g_56f744, 0x3c, v36, 5, 5) /* arguments inferred */;
}
