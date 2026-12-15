struct s_a08840_1 {
    uint8_t pad_0[0x40];
    uint64_t field_40;
    uint64_t field_48;
};
struct s_a08840_2 {
    uint32_t field_0;
    uint8_t field_4;
};
// assumes: go_internal_amd64 at 23 calls with inferred arguments
uint64_t tx2_internal_server___Server__gmMux_func26(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint32_t g_19d7cc0;
    uint64_t v8;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    uint64_t v6 = rdx;
    uint64_t v7 = rcx;
    while (true) {
        v8 = v1 - 0x88;
        if (v8 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v7;
        runtime_morestack(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_a08c33 + 8);
        v5 = *(uint64_t*)(unknown_rsp_a08c33 + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_a08c33 + 0x18);
        v1 = unknown_rsp_a08c33;
        v2 = unknown_r14_a08c33;
        v3 = unknown_rbp_a08c33;
        v6 = unknown_rdx_a08c33;
    }
    uint64_t v9 = v1 - 8;
    *(uint64_t*)v9 = v3;
    *(uint64_t*)(v1 + 8) = v4;
    uint64_t v10 = v1 - 0x78;
    *(uint64_t*)v10 = v4;
    uint64_t v11 = v1 + 0x10;
    *(uint64_t*)v11 = v5;
    uint64_t v12 = *(uint64_t*)(v6 + 0x10);
    uint64_t v13 = v1 - 0xa0;
    *(uint64_t*)v13 = *(uint64_t*)(v6 + 8);
    uint32_t *v14 = *(uint32_t **)v7;
    if (*(uint64_t*)(v7 + 8) != 4 || *v14 != 0x54534f50) {
        *(uint64_t*)(v1 - 0x118) = v9;
        sub_465630(v4, v5, v7, v8, v12, v14) /* arguments inferred */;
        *(uint64_t*)(v1 - 0x50) = (uint64_t)&g_cdc200;
        *(uint64_t*)(v1 - 0x48) = 0xe;
        uint64_t v15 = runtime_convT(&g_ca94a0, v1 - 0x58, (uint64_t)&g_cdc200) /* arguments inferred */;
        uint64_t v16 = *(uint64_t*)(*(uint64_t*)v13);
        return ((uint64_t (*)())v16)(*(uint64_t*)v10, *(uint64_t*)v11, 0x195, &g_ca94a0, v15, v16) /* arguments inferred */;
    }
    uint64_t v17 = v1 + 0x18;
    *(uint64_t*)v17 = v7;
    uint64_t v18 = v1 - 0x98;
    *(uint64_t*)v18 = v12;
    uint64_t v19 = runtime_newobject(&g_c6f9c0, v5, v7) /* arguments inferred */;
    uint64_t v20 = v1 - 0x70;
    *(uint64_t*)v20 = v19;
    struct s_a08840_1 *v21 = (struct s_a08840_1 *)*(uint64_t*)v17;
    uint64_t v22 = v1 - 0x90;
    *(uint64_t*)v22 = v21->field_48;
    uint64_t v23 = v1 - 0xa8;
    *(uint64_t*)v23 = v21->field_40;
    uint64_t *v24 = (uint64_t *)runtime_newobject(&g_c970e0) /* arguments inferred */;
    *v24 = *(uint64_t*)v10;
    if (g_19d7cc0 != 0) {
        v24 = (uint64_t *)runtime_gcWriteBarrierDX(v24) /* arguments inferred */;
    } else {
        v24[1] = *(uint64_t*)v11;
    }
    v24[2] = *(uint64_t*)v23;
    if (g_19d7cc0 != 0) {
        v24 = (uint64_t *)runtime_gcWriteBarrierSI(v24) /* arguments inferred */;
    } else {
        v24[3] = *(uint64_t*)v22;
    }
    uint64_t v25 = v1 - 0x80;
    *(uint64_t*)v25 = (uint64_t)v24;
    v24[4] = 0x10000;
    uint64_t v27;
    uint64_t v26 = runtime_convI2I(&g_c65060, &g_1013338, &rbx=v27) /* arguments inferred */;
    *(uint64_t*)v8 = v26;
    uint64_t v28 = runtime_newobject(&g_caeaa0, /*?*/ v27) /* arguments inferred */;
    *(uint64_t*)v28 = *(uint64_t*)v8;
    if (g_19d7cc0 != 0) {
        v28 = runtime_gcWriteBarrierDX(v28) /* arguments inferred */;
    } else {
        *(uint64_t*)(v28 + 8) = *(uint64_t*)v25;
    }
    uint64_t v29 = encoding_json___Decoder__Decode(v28, &g_c367c0, *(uint64_t*)v20) /* arguments inferred */;
    if (v29 == 0) {
        uint64_t v30 = v1 - 0x68;
        *(uint128_t*)v30 = unknown_xmm15_a08a62;
        uint64_t v31 = runtime_convT32(*(uint32_t*)(*(uint64_t*)v20)) /* arguments inferred */;
        *(uint64_t*)v30 = (uint64_t)&g_c42e20;
        *(uint64_t*)(v1 - 0x60) = v31;
        uint64_t v33;
        uint64_t v32 = fmt_Sprintf(&g_cd2fa5, 6, v30, 1, 1, &rbx=v33) /* arguments inferred */;
        bool v34 = *(uint8_t*)(*(uint64_t*)v20 + 4) != 0;
        uint64_t v35 = runtime_concatstring3(0, &g_ce9ddc, 0x15, (v34 ? (uint64_t)&g_d1740e : v32), (v34 ? 0x3a : v33), &g_cd1090, 3) /* arguments inferred */;
        tx2_internal_server___Server__gmNoteWrite(*(uint64_t*)v18, v35) /* arguments inferred */;
        struct s_a08840_2 *v36 = (struct s_a08840_2 *)*(uint64_t*)v20;
        uint64_t v37 = tx2_internal_server___Server__gmBotClear(*(uint64_t*)v18, v36->field_0, v36->field_4) /* arguments inferred */;
        *(uint64_t*)(v1 - 0x118) = v9;
        sub_46599a(v37) /* arguments inferred */;
        uint64_t v38 = runtime_convT(&g_ca94a0, v1 - 0x58) /* arguments inferred */;
        uint64_t v39 = *(uint64_t*)(*(uint64_t*)v13);
        return ((uint64_t (*)())v39)(*(uint64_t*)v10, *(uint64_t*)v11, 0xc8, &g_ca94a0, v38, v39) /* arguments inferred */;
    }
    *(uint64_t*)(v1 - 0x118) = v9;
    sub_46599a(v29) /* arguments inferred */;
    uint64_t v40 = runtime_convT(&g_ca94a0, v1 - 0x58) /* arguments inferred */;
    uint64_t v41 = *(uint64_t*)(*(uint64_t*)v13);
    return ((uint64_t (*)())v41)(*(uint64_t*)v10, *(uint64_t*)v11, 0x190, &g_ca94a0, v40, v41) /* arguments inferred */;
}
