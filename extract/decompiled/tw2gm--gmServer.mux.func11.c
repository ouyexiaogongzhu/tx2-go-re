struct s_8c5f40_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c5f40_2 {
    uint8_t pad_0[0x10];
    uint64_t field_10;
    uint64_t field_18;
};
// assumes: go_internal_amd64 at 12 calls with inferred arguments
uint64_t main___gmServer__mux_func11(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    uint64_t v8, v33, v49, v50, v51;
    uint64_t *v48;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rcx;
    uint64_t v6 = rbx;
    uint64_t v7 = rdx;
    while (true) {
        v8 = v1 - 0xd0;
        if (v8 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v6;
        *(uint64_t*)(v1 + 0x18) = v5;
        runtime_morestack(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_8c6320 + 8);
        v6 = *(uint64_t*)(unknown_rsp_8c6320 + 0x10);
        v5 = *(uint64_t*)(unknown_rsp_8c6320 + 0x18);
        v1 = unknown_rsp_8c6320;
        v2 = unknown_r14_8c6320;
        v3 = unknown_rbp_8c6320;
        v7 = unknown_rdx_8c6320;
    }
    uint64_t v9 = v1 - 0x150;
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v10 = v1 + 8;
    *(uint64_t*)v10 = v4;
    uint64_t v11 = v1 - 0xc8;
    *(uint64_t*)v11 = v5;
    uint64_t v12 = v1 + 0x10;
    *(uint64_t*)v12 = v6;
    uint64_t v13 = *(uint64_t*)(v7 + 0x10);
    uint64_t v14 = v1 - 0xd8;
    *(uint64_t*)v14 = v13;
    uint64_t v15 = *(uint64_t*)(v7 + 0x18);
    uint64_t v16 = v1 - 0xe8;
    *(uint64_t*)v16 = v15;
    uint64_t v17 = *(uint64_t*)(v7 + 0x20);
    uint64_t v18 = v1 - 0xe0;
    *(uint64_t*)v18 = v17;
    uint64_t v19 = *(uint64_t*)(*(uint64_t*)(v7 + 8));
    uint64_t v22;
    uint64_t v21;
    uint8_t v23;
    uint64_t v20 = ((uint64_t (*)())v19)(v5, v6, v5, v15, v13, v17, v19, &rbx=v22, &rcx=v21, &rdi=v23) /* arguments inferred */;
    if (v23 == 0) {
        uint64_t v24 = fmt_Errorf(&g_95cd70, 0x15, 0, 0, 0) /* arguments inferred */;
        return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v14))(*(uint64_t*)v10, *(uint64_t*)v12, v24) /* arguments inferred */;
    }
    *(uint64_t*)v8 = v20;
    uint64_t v25 = v1 - 0xf0;
    *(uint64_t*)v25 = v21;
    uint64_t v26 = v1 - 0xf8;
    *(uint64_t*)v26 = v22;
    uint64_t v27 = runtime_newobject(&g_90eb80) /* arguments inferred */;
    uint64_t v28 = v1 - 0xc0;
    *(uint64_t*)v28 = v27;
    encoding_json_Unmarshal(*(uint64_t*)v8, *(uint64_t*)v26, *(uint64_t*)v25, &g_8e5c40, v27) /* arguments inferred */;
    uint64_t v29 = v1 - 0x58;
    *(uint128_t*)v29 = unknown_xmm15_8c5ff4;
    uint64_t v30 = v1 - 0x50;
    *(uint128_t*)v30 = unknown_xmm15_8c5ff4;
    uint64_t v31 = v1 - 0x40;
    *(uint128_t*)v31 = unknown_xmm15_8c5ff4;
    struct s_8c5f40_1 *v32 = (struct s_8c5f40_1 *)*(uint64_t*)v28;
    if (v32->field_0 == 0) {
        if (v32->field_8 == 0) {
            v33 = fmt_Errorf(&g_97235b, 0x49, 0, 0, 0) /* arguments inferred */;
        } else {
            uint64_t v36;
            uint64_t v35;
            uint64_t v38;
            uint64_t v37;
            uint32_t v34 = main___gmServer__findByEID(*(uint64_t*)v16, &rbx=v36, &rcx=v35, &rdi=v38, &rsi=v37, &r8=v33) /* arguments inferred */;
            uint64_t v39 = v1 - 0x30;
            *(uint32_t*)v39 = v34;
            uint64_t v40 = v1 - 0x28;
            *(uint64_t*)v40 = v36;
            *(uint64_t*)(v1 - 0x20) = v35;
            uint64_t v41 = v1 - 0x18;
            *(uint64_t*)v41 = v38;
            *(uint64_t*)(v1 - 0x10) = v37;
            *(uint64_t*)v29 = *(uint64_t*)v39;
            *(uint128_t*)v30 = *(uint128_t*)v40;
            *(uint128_t*)v31 = *(uint128_t*)v41;
        }
    } else {
        uint32_t v42 = *(uint32_t*)(v32->field_0);
        uint64_t v43 = v1 - 0xa8;
        *(uint128_t*)v43 = unknown_xmm15_8c5ff4;
        uint64_t v44 = v1 - 0xa0;
        *(uint128_t*)v44 = unknown_xmm15_8c5ff4;
        uint64_t v45 = v1 - 0x90;
        *(uint128_t*)v45 = unknown_xmm15_8c5ff4;
        struct s_8c5f40_2 *v46 = (struct s_8c5f40_2 *)*(uint64_t*)v16;
        int64_t v47 = v46->field_18;
        v48 = v46->field_10;
        if (v47 == 0) {
            v49 = v1 - 0xb8;
            *(uint128_t*)v49 = unknown_xmm15_8c5ff4;
            v50 = runtime_convT32(v42) /* arguments inferred */;
            *(uint64_t*)v49 = (uint64_t)&g_8ec4c0;
            *(uint64_t*)(v1 - 0xb0) = v50;
            v33 = fmt_Errorf(&g_96b918, 0x29, v49, 1, 1) /* arguments inferred */;
            *(uint128_t*)v43 = unknown_xmm15_8c6238;
            *(uint128_t*)v44 = unknown_xmm15_8c6238;
            *(uint128_t*)v45 = unknown_xmm15_8c6238;
        } else {
            v51 = 0;
            while (true) {
                uint64_t v52 = v1 - 0x80;
                *(uint64_t*)v52 = *v48;
                uint64_t v53 = v1 - 0x78;
                *(uint128_t*)v53 = *(uint128_t*)(v48 + 1 /* 8 bytes */);
                uint64_t v54 = v1 - 0x68;
                *(uint128_t*)v54 = *(uint128_t*)(v48 + 3 /* 0x18 bytes */);
                if (*(uint32_t*)v52 == v42) {
                    *(uint64_t*)v43 = *(uint64_t*)v52;
                    *(uint128_t*)v44 = *(uint128_t*)v53;
                    *(uint128_t*)v45 = *(uint128_t*)v54;
                    v33 = 0;
                    break;
                }
                uint64_t v55 = v51 + 1;
                if (v47 <= (int64_t)v55) {
                    v49 = v1 - 0xb8;
                    *(uint128_t*)v49 = unknown_xmm15_8c5ff4;
                    v50 = runtime_convT32(v42) /* arguments inferred */;
                    *(uint64_t*)v49 = (uint64_t)&g_8ec4c0;
                    *(uint64_t*)(v1 - 0xb0) = v50;
                    v33 = fmt_Errorf(&g_96b918, 0x29, v49, 1, 1) /* arguments inferred */;
                    *(uint128_t*)v43 = unknown_xmm15_8c6238;
                    *(uint128_t*)v44 = unknown_xmm15_8c6238;
                    *(uint128_t*)v45 = unknown_xmm15_8c6238;
                    break;
                }
                v48 = v48 + 5 /* 0x28 bytes */;
                v51 = v55;
            }
        }
        *(uint64_t*)v29 = *(uint64_t*)v43;
        *(uint128_t*)v30 = *(uint128_t*)v44;
        *(uint128_t*)v31 = *(uint128_t*)v45;
    }
    if (v33 == 0) {
        uint64_t v56 = *(uint64_t*)(*(uint64_t*)v18);
        *(uint64_t*)v9 = *(uint64_t*)v8;
        *(uint64_t*)(v1 - 0x148) = *(uint64_t*)v26;
        *(uint64_t*)(v1 - 0x140) = *(uint64_t*)v25;
        return ((uint64_t (*)())v56)(*(uint64_t*)v10, *(uint64_t*)v12, *(uint64_t*)v11, *(uint32_t*)v29, *(uint64_t*)v30, *(uint64_t*)(v1 - 0x48), *(uint64_t*)v31, *(uint64_t*)(v1 - 0x38), v56) /* arguments inferred */;
    }
    return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v14))(*(uint64_t*)v10, *(uint64_t*)v12) /* arguments inferred */;
}
