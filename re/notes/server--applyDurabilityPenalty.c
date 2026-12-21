struct s_9d1cc0_1 {
    uint8_t pad_0[0x18];
    uint64_t field_18;
    uint8_t pad_20[0x28];
    uint8_t field_48;
};
// assumes: go_internal_amd64 at 7 calls with inferred arguments
uint64_t tx2_internal_server_applyDurabilityPenalty(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    extern uint8_t g_19d6b94;
    uint8_t v49;
    uint64_t v8, v48, v51;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    int64_t v5 = rdi;
    uint64_t v6 = rbx;
    uint64_t v7 = rcx;
    while (true) {
        v8 = v1 - 0xb8;
        if (v8 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v6;
        *(uint64_t*)(v1 + 0x18) = v7;
        *(uint64_t*)(v1 + 0x20) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_9d202c + 8);
        v6 = *(uint64_t*)(unknown_rsp_9d202c + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_9d202c + 0x18);
        v5 = *(uint64_t*)(unknown_rsp_9d202c + 0x20);
        v1 = unknown_rsp_9d202c;
        v2 = unknown_r14_9d202c;
        v3 = unknown_rbp_9d202c;
    }
    uint64_t v9 = v1 - 0x138;
    uint64_t v10 = v1 - 8;
    *(uint64_t*)v10 = v3;
    *(uint64_t*)(v1 + 8) = v4;
    if (v5 <= 0 || v6 == 0) return;
    uint64_t v11 = v1 + 0x20;
    *(uint64_t*)v11 = v5;
    uint64_t v12 = v1 + 0x10;
    *(uint64_t*)v12 = v6;
    uint64_t v14;
    uint64_t v13 = runtime_makeslicecopy(&g_caf4a0, v6, v6, v4, &rdi=v14) /* arguments inferred */;
    uint64_t v15 = v1 - 0x68;
    *(uint64_t*)v15 = v13;
    uint64_t v16 = runtime_makeslice(&g_ca1820, 0, *(uint64_t*)v12, /*?*/ v14) /* arguments inferred */;
    uint64_t v17 = *(uint64_t*)v12;
    uint64_t v18 = 0;
    uint64_t v19 = 0;
    while ((int64_t)*(uint64_t*)v12 > (int64_t)v18) {
        uint64_t v20 = v1 - 0xe0;
        *(uint64_t*)v20 = v18;
        uint64_t v21 = v1 - 0xd0;
        *(uint64_t*)v21 = v17;
        uint64_t v22 = v1 - 0xd8;
        *(uint64_t*)v22 = v19;
        uint64_t v23 = v1 - 0x70;
        *(uint64_t*)v23 = v16;
        uint64_t v24 = v18 * 0x58;
        uint64_t v25 = v1 - 0xc8;
        *(uint64_t*)v25 = v24;
        uint64_t v26 = *(uint64_t*)v15 + v24;
        uint64_t v27 = *(uint64_t*)v26;
        uint64_t v28 = v1 - 0x60;
        *(uint64_t*)v28 = v27;
        uint64_t v29 = v1 - 0x58;
        uint64_t v30 = v1 - 0x148;
        *(uint64_t*)v30 = v10;
        uint64_t v31 = sub_46599a(v24, v27, v18, v29, v26 + 8) /* arguments inferred */;
        *(uint64_t*)v9 = *(uint64_t*)v28;
        *(uint64_t*)v30 = *(uint64_t*)v30;
        uint64_t v32 = sub_46599a(v31, *(uint64_t*)v28, v18, v1 - 0x130, v29) /* arguments inferred */;
        v10 = *(uint64_t*)v30;
        uint64_t v35;
        uint64_t v36;
        uint64_t v34;
        uint64_t v37;
        uint64_t v33 = tx2_internal_server_equipDurStateOf(v32, &rbx=v35, &rcx=v36, &rdi=v34, &rsi=v37) /* arguments inferred */;
        uint64_t v38 = v1 - 0x98;
        *(uint64_t*)v38 = v33;
        uint64_t v39 = v1 - 0x90;
        *(uint64_t*)v39 = v35;
        *(uint64_t*)(v1 - 0x88) = v36;
        uint64_t v40 = v1 - 0x80;
        *(uint64_t*)v40 = v34;
        *(uint64_t*)(v1 - 0x78) = v37;
        uint64_t v41 = v1 - 0xc0;
        *(uint64_t*)v41 = *(uint64_t*)v38;
        *(uint128_t*)v8 = *(uint128_t*)v39;
        uint64_t v42 = v1 - 0xa8;
        *(uint128_t*)v42 = *(uint128_t*)v40;
        uint64_t v43 = *(uint64_t*)(v1 - 0xb0);
        if ((int64_t)v43 > 0) {
            uint64_t v44 = v43 * *(uint64_t*)v11;
            uint64_t v45 = (uint64_t)(((__int128)(int64_t)0xa3d70a3d70a3d70b * (__int128)(int64_t)(v44)) >> 64);
            uint64_t v46 = (uint64_t)((int64_t)(v45 + v44) >> 6) - (uint64_t)((int64_t)v44 >> 63);
            uint64_t v47 = *(uint64_t*)v8;
            v48 = v47 - ((int64_t)v46 < 1 ? 1 : v46);
            if ((int64_t)v48 > 0) {
                v49 = 0;
            } else {
                v49 = g_19d6b94;
                v48 = (uint8_t)(g_19d6b94 ^ 1);
            }
            if (v48 != v47 || v49 != 0) {
                struct s_9d1cc0_1 *v50 = (struct s_9d1cc0_1 *)(*(uint64_t*)v15 + *(uint64_t*)v25);
                v50->field_18 = v48;
                v50->field_48 = v49;
                *(uint64_t*)v8 = v48;
                v51 = *(uint64_t*)v22;
                v19 = v51 + 1;
                v17 = *(uint64_t*)v21;
                if (v17 < v19) {
                    uint64_t v52;
                    v16 = runtime_growslice(&g_ca1820, *(uint64_t*)v23, v51, v17, v19, &rbx=v52, &rcx=v17) /* arguments inferred */;
                    v19 = v52 + 1;
                    v51 = *(uint64_t*)v22;
                } else {
                    v16 = *(uint64_t*)v23;
                }
                uint64_t v53 = v16 + (v51 + v51 * 4) * 8;
                *(uint64_t*)v53 = *(uint64_t*)v41;
                *(uint128_t*)(v53 + 8) = *(uint128_t*)v8;
                *(uint128_t*)(v53 + 0x18) = *(uint128_t*)v42;
            } else {
                v17 = *(uint64_t*)v21;
                v19 = *(uint64_t*)v22;
                v16 = *(uint64_t*)v23;
            }
        } else {
            v17 = *(uint64_t*)v21;
            v19 = *(uint64_t*)v22;
            v16 = *(uint64_t*)v23;
        }
        v18 = *(uint64_t*)v20 + 1;
    }
    return *(uint64_t*)v15;
}
