struct s_af3260_1 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 6 calls with inferred arguments
uint64_t main_main_func6(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8, uint64_t r9, uint64_t r10, uint64_t r11) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint32_t v4 = rax;
    uint32_t v5 = rbx;
    uint64_t v6 = rcx;
    uint64_t v7 = rdi;
    uint64_t v8 = rsi;
    uint64_t v9 = r8;
    uint64_t v10 = r9;
    uint128_t v11 = xmm0;
    uint128_t v12 = xmm1;
    uint128_t v13 = xmm2;
    uint128_t v14 = xmm3;
    uint64_t v15 = r10;
    uint64_t v16 = r11;
    uint64_t v17 = rdx;
    uint128_t v18 = xmm15;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint32_t*)(v1 + 8) = v4;
        *(uint32_t*)(v1 + 0xc) = v5;
        *(uint8_t*)(v1 + 0x10) = v6;
        *(uint32_t*)(v1 + 0x14) = v7;
        *(uint64_t*)(v1 + 0x18) = v8;
        *(uint64_t*)(v1 + 0x20) = v9;
        *(uint32_t*)(v1 + 0x28) = v10;
        *(uint64_t*)(v1 + 0x30) = v11;
        *(uint64_t*)(v1 + 0x38) = v12;
        *(uint64_t*)(v1 + 0x40) = v13;
        *(uint64_t*)(v1 + 0x48) = v14;
        *(uint64_t*)(v1 + 0x50) = v15;
        *(uint64_t*)(v1 + 0x58) = v16;
        runtime_morestack(/* unknown arguments */);
        v4 = *(uint32_t*)(unknown_rsp_af3447 + 8);
        v5 = *(uint32_t*)(unknown_rsp_af3447 + 0xc);
        v6 = *(uint8_t*)(unknown_rsp_af3447 + 0x10);
        v7 = *(uint32_t*)(unknown_rsp_af3447 + 0x14);
        v8 = *(uint64_t*)(unknown_rsp_af3447 + 0x18);
        v9 = *(uint64_t*)(unknown_rsp_af3447 + 0x20);
        v10 = *(uint32_t*)(unknown_rsp_af3447 + 0x28);
        v11 = (uint128_t)*(uint64_t*)(unknown_rsp_af3447 + 0x30);
        v12 = (uint128_t)*(uint64_t*)(unknown_rsp_af3447 + 0x38);
        v13 = (uint128_t)*(uint64_t*)(unknown_rsp_af3447 + 0x40);
        v14 = (uint128_t)*(uint64_t*)(unknown_rsp_af3447 + 0x48);
        v15 = *(uint64_t*)(unknown_rsp_af3447 + 0x50);
        v16 = *(uint64_t*)(unknown_rsp_af3447 + 0x58);
        v1 = unknown_rsp_af3447;
        v2 = unknown_r14_af3447;
        v3 = unknown_rbp_af3447;
        v17 = unknown_rdx_af3447;
        v18 = unknown_xmm15_af3447;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v19 = v1 + 8;
    *(uint32_t*)v19 = v4;
    uint64_t v20 = v1 + 0xc;
    *(uint32_t*)v20 = v5;
    uint64_t v21 = v1 + 0x10;
    *(uint8_t*)v21 = v6;
    uint64_t v22 = v1 + 0x14;
    *(uint32_t*)v22 = v7;
    uint64_t v23 = v1 + 0x18;
    *(uint64_t*)v23 = v8;
    uint64_t v24 = v1 + 0x20;
    *(uint64_t*)v24 = v9;
    uint64_t v25 = v1 + 0x28;
    *(uint32_t*)v25 = v10;
    *(uint64_t*)(v1 + 0x30) = v11;
    *(uint64_t*)(v1 + 0x38) = v12;
    *(uint64_t*)(v1 + 0x40) = v13;
    *(uint64_t*)(v1 + 0x48) = v14;
    uint64_t v26 = v1 + 0x50;
    *(uint64_t*)v26 = v15;
    uint64_t v27 = v1 + 0x58;
    *(uint64_t*)v27 = v16;
    struct s_af3260_1 *v28 = (struct s_af3260_1 *)*(uint64_t*)(v17 + 8);
    uint64_t v29 = v1 - 0x18;
    *(uint128_t*)v29 = v18;
    uint64_t v30 = v28->field_0;
    if (v30 == 0) {
        *(uint128_t*)v29 = v18;
    } else if (v30 == (uint64_t)&g_17285f4) {
        v10 = (uint64_t)&g_17285f4;
        *(uint128_t*)v29 = v18;
    } else {
        uint64_t v31 = v28->field_8;
        *(uint64_t*)v29 = v30;
        *(uint64_t*)(v1 - 0x10) = v31;
        v10 = (uint64_t)&g_17285f4;
    }
    uint64_t v32 = *(uint64_t*)(v1 - 0x10);
    if (*(uint64_t*)v29 == 0) {
        return fmt_Errorf(&g_bdd1a4, 0x23, 0, 0, 0, v30, v10, v15, v16) /* arguments inferred */;
    }
    if (*(uint64_t*)v29 != (uint64_t)&g_b91a20) {
        runtime_panicdottypeE(*(uint64_t*)v29, (uint64_t)&g_b91a20, &g_b38960, v7, v8, v30, v10, v15, v16) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v33 = v1 - 0x20;
    *(uint64_t*)v33 = v32;
    uint32_t v34 = tx2_internal_cluster___Node__ID(v32, (uint64_t)&g_b91a20, v6, v7, v8, v30, v10, v15, v16) /* arguments inferred */;
    *(uint32_t*)v20 = v34;
    uint64_t v35 = *(uint64_t*)v27;
    uint64_t v36 = tx2_internal_cluster_FriendTP_Encode(*(uint32_t*)v19, v34, *(uint8_t*)v21, *(uint32_t*)v22, *(uint64_t*)v23, *(uint64_t*)v24, *(uint32_t*)v25, *(uint64_t*)v26, v35) /* arguments inferred */;
    return tx2_internal_cluster___Node__Send(*(uint64_t*)v33, v36) /* arguments inferred */;
}
