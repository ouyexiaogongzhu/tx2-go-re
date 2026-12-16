struct s_51e160_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
// assumes: go_internal_amd64 at 16 calls with inferred arguments
uint64_t main_snapshot(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint32_t g_6c06f0;
    uint64_t v34, v35;
    struct s_51e160_1 *v33;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rcx;
    uint64_t v5 = rbx;
    uint64_t v6 = rax;
    uint128_t v7 = xmm15;
    while (v1 - 0xb0 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v6;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v6 = *(uint64_t*)(unknown_rsp_51e5c0 + 8);
        v5 = *(uint64_t*)(unknown_rsp_51e5c0 + 0x10);
        v4 = *(uint64_t*)(unknown_rsp_51e5c0 + 0x18);
        v1 = unknown_rsp_51e5c0;
        v2 = unknown_r14_51e5c0;
        v3 = unknown_rbp_51e5c0;
        v7 = unknown_xmm15_51e5c0;
    }
    uint64_t v8 = v1 - 8;
    *(uint64_t*)v8 = v3;
    uint64_t v9 = v1 + 0x18;
    *(uint64_t*)v9 = v4;
    uint64_t v10 = v1 + 0x10;
    *(uint64_t*)v10 = v5;
    uint64_t v11 = v1 + 8;
    *(uint64_t*)v11 = v6;
    uint64_t v12 = v1 - 0xd0;
    *(uint128_t*)v12 = v7;
    uint64_t v13 = v1 - 0xc8;
    *(uint128_t*)v13 = v7;
    uint64_t v14 = v1 - 0xb8;
    *(uint128_t*)v14 = v7;
    uint64_t v15 = v1 - 0x80;
    *(uint128_t*)v15 = v7;
    uint64_t v16 = v1 - 0x78;
    *(uint128_t*)v16 = v7;
    uint64_t v17 = v1 - 0x68;
    *(uint128_t*)v17 = v7;
    uint64_t v18 = runtime_makemap_small(v6, v5, v4) /* arguments inferred */;
    *(uint64_t*)v17 = v18;
    *(uint64_t*)(v1 - 0x60) = runtime_makemap_small(v18) /* arguments inferred */;
    uint64_t v19 = v1 - 0xa8;
    *(uint64_t*)v19 = *(uint64_t*)v15;
    uint64_t v20 = v1 - 0xa0;
    *(uint128_t*)v20 = *(uint128_t*)v16;
    uint64_t v21 = v1 - 0x90;
    *(uint128_t*)v21 = *(uint128_t*)v17;
    if (*(uint64_t*)v11 == 0) {
        *(uint64_t*)v20 = (uint64_t)&g_56ba51;
        *(uint64_t*)(v1 - 0x98) = 0x21;
        *(uint64_t*)v12 = *(uint64_t*)v19;
        *(uint128_t*)v13 = *(uint128_t*)v20;
        *(uint128_t*)v14 = *(uint128_t*)v21;
        return *(uint8_t*)v12;
    }
    if ((uint32_t)tx2_internal_cluster___Node__ID(*(uint64_t*)v11) /* arguments inferred */ == 0) {
        *(uint64_t*)v20 = (uint64_t)&g_56ed1a;
        *(uint64_t*)(v1 - 0x98) = 0x33;
        *(uint64_t*)v12 = *(uint64_t*)v19;
        *(uint128_t*)v13 = *(uint128_t*)v20;
        *(uint128_t*)v14 = *(uint128_t*)v21;
        return *(uint8_t*)v12;
    }
    uint64_t v22 = tx2_internal_remotedb_Dialable(*(uint64_t*)v10, *(uint64_t*)v9) /* arguments inferred */;
    if ((uint8_t)main_probeTCP(v22) /* arguments inferred */ == 0) {
        *(uint64_t*)v20 = (uint64_t)&g_56de14;
        *(uint64_t*)(v1 - 0x98) = 0x2c;
        *(uint64_t*)v12 = *(uint64_t*)v19;
        *(uint128_t*)v13 = *(uint128_t*)v20;
        *(uint128_t*)v14 = *(uint128_t*)v21;
        return *(uint8_t*)v12;
    }
    uint64_t v23;
    uint64_t v24 = tx2_internal_cluster___Node__Services(*(uint64_t*)v11, &rbx=v23) /* arguments inferred */;
    if (v23 == 0) {
        *(uint8_t*)v19 = 1;
        *(uint64_t*)v12 = *(uint64_t*)v19;
        *(uint128_t*)v13 = *(uint128_t*)v20;
        *(uint128_t*)v14 = *(uint128_t*)v21;
        return *(uint8_t*)v12;
    }
    uint64_t v25 = v1 - 0xf0;
    *(uint64_t*)v25 = v23;
    uint64_t v26 = 0;
    while (true) {
        uint64_t v27 = v1 - 0xe8;
        *(uint64_t*)v27 = v26;
        uint64_t v28 = v1 - 0xd8;
        *(uint64_t*)v28 = v24;
        uint64_t v29 = v1 - 0x58;
        uint64_t v30 = v1 - 0x140;
        *(uint64_t*)v30 = v8;
        sub_462b7a(v24) /* arguments inferred */;
        v8 = *(uint64_t*)v30;
        uint64_t v32;
        uint64_t v31 = runtime_mapassign_faststr(&g_541e80, *(uint64_t*)v21, *(uint64_t*)(v1 - 0x50), *(uint64_t*)(v1 - 0x48), &rdi=v32) /* arguments inferred */;
        if (g_6c06f0 != 0) {
            runtime_typedmemmove(&g_558340, v31, v29, /*?*/ v32) /* arguments inferred */;
        } else {
            *(uint64_t*)v30 = v8;
            sub_462b7a(v31) /* arguments inferred */;
            v8 = *(uint64_t*)v30;
        }
        v33 = (struct s_51e160_1 *)runtime_mapassign(&g_541f40, *(uint64_t*)(v1 - 0x88), v1 - 0x54) /* arguments inferred */;
        v34 = v33->field_8;
        v35 = v33->field_0;
        uint64_t v36 = v33->field_10;
        uint64_t v37 = v34 + 1;
        if (v36 < v37) {
            uint64_t v38 = v1 - 0xe0;
            *(uint64_t*)v38 = (uint64_t)v33;
            uint64_t v39;
            v35 = runtime_growslice(&g_558340, v35, v34, v36, v37, &rbx=v34, &rcx=v39) /* arguments inferred */;
            v33 = (struct s_51e160_1 *)*(uint64_t*)v38;
            v33->field_10 = v39;
            if (g_6c06f0 != 0) {
                runtime_gcWriteBarrier(v35) /* arguments inferred */;
            } else {
                v33->field_0 = v35;
            }
        }
        v33->field_8 = v34 + 1;
        uint64_t v40 = v35 + ((v34 + v34 * 4) << 4);
        if (g_6c06f0 != 0) {
            runtime_typedmemmove(&g_558340, v40, v29, v40) /* arguments inferred */;
        } else {
            *(uint64_t*)v30 = v8;
            sub_462b7a(v33, v35) /* arguments inferred */;
            v8 = *(uint64_t*)v30;
        }
        v26 = *(uint64_t*)v27 + 1;
        if ((int64_t)*(uint64_t*)v25 <= (int64_t)v26) {
            *(uint8_t*)v19 = 1;
            *(uint64_t*)v12 = *(uint64_t*)v19;
            *(uint128_t*)v13 = *(uint128_t*)v20;
            *(uint128_t*)v14 = *(uint128_t*)v21;
            return *(uint8_t*)v12;
        }
        v24 = *(uint64_t*)v28 + 0x50;
    }
}
