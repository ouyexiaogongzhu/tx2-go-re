// assumes: go_internal_amd64 at 11 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main___app__buttonDim(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8, uint64_t r9, uint64_t r10, uint64_t r11) {
    extern uint32_t g_193bc50;
    uint64_t v13, v26, v41;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rsi;
    uint64_t v6 = rcx;
    uint64_t v7 = rdi;
    uint64_t v8 = r11;
    uint64_t v9 = rbx;
    uint64_t v10 = r10;
    uint64_t v11 = r9;
    uint64_t v12 = r8;
    while (true) {
        v13 = v1 - 0x48;
        if (v13 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v9;
        *(uint64_t*)(v1 + 0x18) = v6;
        *(uint64_t*)(v1 + 0x20) = v7;
        *(uint64_t*)(v1 + 0x28) = v5;
        *(uint64_t*)(v1 + 0x30) = v12;
        *(uint64_t*)(v1 + 0x38) = v11;
        *(uint64_t*)(v1 + 0x40) = v10;
        *(uint64_t*)(v1 + 0x48) = v8;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_7a4922 + 8);
        v9 = *(uint64_t*)(unknown_rsp_7a4922 + 0x10);
        v6 = *(uint64_t*)(unknown_rsp_7a4922 + 0x18);
        v7 = *(uint64_t*)(unknown_rsp_7a4922 + 0x20);
        v5 = *(uint64_t*)(unknown_rsp_7a4922 + 0x28);
        v12 = *(uint64_t*)(unknown_rsp_7a4922 + 0x30);
        v11 = *(uint64_t*)(unknown_rsp_7a4922 + 0x38);
        v10 = *(uint64_t*)(unknown_rsp_7a4922 + 0x40);
        v8 = *(uint64_t*)(unknown_rsp_7a4922 + 0x48);
        v1 = unknown_rsp_7a4922;
        v2 = unknown_r14_7a4922;
        v3 = unknown_rbp_7a4922;
    }
    uint64_t v14 = v1 - 8;
    *(uint64_t*)v14 = v3;
    uint64_t v15 = v1 + 8;
    *(uint64_t*)v15 = v4;
    uint64_t v16 = v1 + 0x28;
    *(uint64_t*)v16 = v5;
    uint64_t v17 = v1 + 0x18;
    *(uint64_t*)v17 = v6;
    uint64_t v18 = v1 + 0x20;
    *(uint64_t*)v18 = v7;
    uint64_t v19 = v1 + 0x48;
    *(uint64_t*)v19 = v8;
    uint64_t v20 = v1 + 0x10;
    *(uint64_t*)v20 = v9;
    uint64_t v21 = v1 + 0x40;
    *(uint64_t*)v21 = v10;
    uint64_t v22 = v1 + 0x38;
    *(uint64_t*)v22 = v11;
    uint64_t v23 = v1 + 0x30;
    *(uint64_t*)v23 = v12;
    main___canvas__inkWash(*(uint64_t*)(v4 + 0x30), v12, v11, v12 + v10, v11 + v8, 0xfcf8ef, v11, v10, v8) /* arguments inferred */;
    uint64_t v24 = main___canvas__inkFrame(*(uint64_t*)(*(uint64_t*)v15 + 0x30), *(uint64_t*)v23, *(uint64_t*)v22, *(uint64_t*)v21, *(uint64_t*)v19, 0x1d2127) /* arguments inferred */;
    uint64_t v25 = *(uint64_t*)v19;
    if ((int64_t)v25 < 0x20) {
        v26 = ((int64_t)v25 > 0x12) ? v25 - 0xb : 0xb;
    } else {
        v26 = 0x10;
    }
    uint64_t v27 = v1 - 0x58;
    uint64_t v28 = v1 - 0xd8;
    *(uint64_t*)v28 = v14;
    uint64_t v29 = sub_462e5a(v24) /* arguments inferred */;
    uint64_t v30 = *(uint64_t*)v28;
    *(uint64_t*)v27 = *(uint64_t*)v18;
    *(uint64_t*)(v1 - 0x50) = *(uint64_t*)v16;
    uint64_t v31 = *(uint64_t*)v21;
    uint64_t v32 = *(uint64_t*)v23;
    *(uint64_t*)v13 = (uint64_t)((int64_t)((v31 >> 0x3f) + v31) >> 1) + v32;
    uint64_t v33 = v25 - v26;
    *(uint64_t*)(v1 - 0x40) = (uint64_t)((int64_t)(v33 + ((v33 - 8) >> 0x3f) - 8) >> 1) + *(uint64_t*)v22;
    *(uint64_t*)(v1 - 0x38) = v26;
    uint64_t *v34 = *(uint64_t **)v15;
    uint64_t v35 = v34[0x16];
    uint64_t v36 = v34[0x15];
    uint64_t v37 = v34[0x17];
    uint64_t v38 = v35 + 1;
    if (v37 < v38) {
        uint64_t v39;
        v29 = runtime_growslice(&g_7ef1e0, v36, v35, v37, v38, v26, v25, v31, v32, &rbx=v35, &rcx=v39) /* arguments inferred */;
        v34 = *(uint64_t **)v15;
        v34[0x17] = v39;
        if (g_193bc50 != 0) {
            runtime_gcWriteBarrier(v29) /* arguments inferred */;
        } else {
            v34[0x15] = v29;
        }
        v25 = *(uint64_t*)v19;
        v31 = *(uint64_t*)v21;
        v32 = *(uint64_t*)v23;
        v36 = v29;
    }
    v34[0x16] = v35 + 1;
    uint64_t v40 = v36 + ((v35 + v35 * 4) << 4);
    if (g_193bc50 != 0) {
        runtime_typedmemmove(&g_7ef1e0, v40, v27, v40) /* arguments inferred */;
        v34 = *(uint64_t **)v15;
        v25 = *(uint64_t*)v19;
        v31 = *(uint64_t*)v21;
        v32 = *(uint64_t*)v23;
        v41 = *(uint64_t*)v22;
    } else {
        *(uint64_t*)v28 = v30;
        sub_462e5a(v29, v36) /* arguments inferred */;
        v41 = unknown_r12_7a47aa;
    }
    uint64_t v42 = v1 - 0x88;
    *(uint128_t*)v42 = unknown_xmm15_7a47aa;
    uint64_t v43 = v1 - 0x78;
    *(uint128_t*)v43 = unknown_xmm15_7a47aa;
    uint64_t v44 = v1 - 0x68;
    *(uint128_t*)v44 = unknown_xmm15_7a47aa;
    *(uint64_t*)v42 = *(uint64_t*)v20;
    *(uint64_t*)(v1 - 0x80) = *(uint64_t*)v17;
    *(uint64_t*)v43 = v32;
    *(uint64_t*)(v1 - 0x70) = v41;
    *(uint64_t*)v44 = v31;
    *(uint64_t*)(v1 - 0x60) = v25;
    uint64_t v45 = v34[0x13];
    uint64_t v46 = v34[0x12];
    uint64_t v47 = v34[0x14];
    uint64_t v48 = v45 + 1;
    if (v47 < v48) {
        uint64_t v49;
        v46 = runtime_growslice(&g_7e7a40, v46, v45, v47, v48, *(uint64_t*)v17, v25, v31, v32, &rbx=v45, &rcx=v49) /* arguments inferred */;
        v34 = *(uint64_t **)v15;
        v34[0x14] = v49;
        if (g_193bc50 != 0) {
            runtime_gcWriteBarrier(v46) /* arguments inferred */;
        } else {
            v34[0x12] = v46;
        }
    }
    v34[0x13] = v45 + 1;
    uint64_t v50 = v46 + ((v45 + v45 * 2) << 4);
    if (g_193bc50 != 0) {
        runtime_typedmemmove(&g_7e7a40, v50, v42) /* arguments inferred */;
    } else {
        *(uint128_t*)v50 = *(uint128_t*)v42;
        *(uint128_t*)(v50 + 0x10) = *(uint128_t*)v43;
        *(uint128_t*)(v50 + 0x20) = *(uint128_t*)v44;
    }
}
