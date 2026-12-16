// assumes: go_internal_amd64 at 13 calls with inferred arguments
uint64_t main___app__button(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8, uint64_t r9, uint64_t r10, uint64_t r11) {
    extern uint32_t g_193bc50;
    uint64_t v13, v27, v32, v47;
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
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v9;
        *(uint64_t*)(v1 + 0x20) = v6;
        *(uint64_t*)(v1 + 0x28) = v7;
        *(uint64_t*)(v1 + 0x30) = v5;
        *(uint64_t*)(v1 + 0x38) = v12;
        *(uint64_t*)(v1 + 0x40) = v11;
        *(uint64_t*)(v1 + 0x48) = v10;
        *(uint64_t*)(v1 + 0x50) = v8;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_7a4502 + 0x10);
        v9 = *(uint64_t*)(unknown_rsp_7a4502 + 0x18);
        v6 = *(uint64_t*)(unknown_rsp_7a4502 + 0x20);
        v7 = *(uint64_t*)(unknown_rsp_7a4502 + 0x28);
        v5 = *(uint64_t*)(unknown_rsp_7a4502 + 0x30);
        v12 = *(uint64_t*)(unknown_rsp_7a4502 + 0x38);
        v11 = *(uint64_t*)(unknown_rsp_7a4502 + 0x40);
        v10 = *(uint64_t*)(unknown_rsp_7a4502 + 0x48);
        v8 = *(uint64_t*)(unknown_rsp_7a4502 + 0x50);
        v1 = unknown_rsp_7a4502;
        v2 = unknown_r14_7a4502;
        v3 = unknown_rbp_7a4502;
    }
    uint64_t v14 = v1 - 8;
    *(uint64_t*)v14 = v3;
    uint64_t v15 = v1 + 0x10;
    *(uint64_t*)v15 = v4;
    uint64_t v16 = v1 + 0x30;
    *(uint64_t*)v16 = v5;
    uint64_t v17 = v1 + 0x20;
    *(uint64_t*)v17 = v6;
    uint64_t v18 = v1 + 0x28;
    *(uint64_t*)v18 = v7;
    uint64_t v19 = v1 + 0x50;
    *(uint64_t*)v19 = v8;
    uint64_t v20 = v1 + 0x18;
    *(uint64_t*)v20 = v9;
    uint64_t v21 = v1 + 0x48;
    *(uint64_t*)v21 = v10;
    uint64_t v22 = v1 + 0x40;
    *(uint64_t*)v22 = v11;
    uint64_t v23 = v1 + 0x38;
    *(uint64_t*)v23 = v12;
    if (*(uint8_t*)(v1 + 8) == 0) {
        uint64_t v26;
        uint64_t v25;
        uint64_t v24;
        main___canvas__inkWash(*(uint64_t*)(v4 + 0x30), v12, v11, v12 + v10, v11 + v8, 0xfcf8ef, v11, v10, v8, &r9=v26, &r10=v25, &r11=v24) /* arguments inferred */;
        main___canvas__inkFrame(*(uint64_t*)(*(uint64_t*)v15 + 0x30), *(uint64_t*)v23, *(uint64_t*)v22, *(uint64_t*)v21, *(uint64_t*)v19, 0x1d2127, /*?*/ v26, /*?*/ v25, /*?*/ v24) /* arguments inferred */;
        v27 = 0x1d2127;
    } else {
        uint64_t v30;
        uint64_t v29;
        uint64_t v28;
        main___canvas__inkWash(*(uint64_t*)(v4 + 0x30), v12, v11, v12 + v10, v11 + v8, 0xa63a24, v11, v10, v8, &r9=v30, &r10=v29, &r11=v28) /* arguments inferred */;
        main___canvas__inkFrame(*(uint64_t*)(*(uint64_t*)v15 + 0x30), *(uint64_t*)v23, *(uint64_t*)v22, *(uint64_t*)v21, *(uint64_t*)v19, 0x671c0f, /*?*/ v30, /*?*/ v29, /*?*/ v28) /* arguments inferred */;
        v27 = 0xfcf8ef;
    }
    uint64_t v31 = *(uint64_t*)v19;
    if ((int64_t)v31 < 0x20) {
        v32 = ((int64_t)v31 > 0x12) ? v31 - 0xb : 0xb;
    } else {
        v32 = 0x10;
    }
    uint64_t v33 = v1 - 0x58;
    uint64_t v34 = v1 - 0xd8;
    *(uint64_t*)v34 = v14;
    uint64_t v35 = sub_462e5a(v27) /* arguments inferred */;
    uint64_t v36 = *(uint64_t*)v34;
    *(uint64_t*)v33 = *(uint64_t*)v18;
    *(uint64_t*)(v1 - 0x50) = *(uint64_t*)v16;
    uint64_t v37 = *(uint64_t*)v21;
    uint64_t v38 = *(uint64_t*)v23;
    *(uint64_t*)v13 = (uint64_t)((int64_t)((v37 >> 0x3f) + v37) >> 1) + v38;
    uint64_t v39 = v31 - v32;
    *(uint64_t*)(v1 - 0x40) = (uint64_t)((int64_t)(v39 + ((v39 - 8) >> 0x3f) - 8) >> 1) + *(uint64_t*)v22;
    *(uint64_t*)(v1 - 0x38) = v32;
    *(uint32_t*)(v1 - 0x30) = v35;
    uint64_t *v40 = *(uint64_t **)v15;
    uint64_t v41 = v40[0x16];
    uint64_t v42 = v40[0x15];
    uint64_t v43 = v40[0x17];
    uint64_t v44 = v41 + 1;
    if (v43 < v44) {
        uint64_t v45;
        v35 = runtime_growslice(&g_7ef1e0, v42, v41, v43, v44, v32, v31, v37, v38, &rbx=v41, &rcx=v45) /* arguments inferred */;
        v40 = *(uint64_t **)v15;
        v40[0x17] = v45;
        if (g_193bc50 != 0) {
            runtime_gcWriteBarrier(v35) /* arguments inferred */;
        } else {
            v40[0x15] = v35;
        }
        v31 = *(uint64_t*)v19;
        v37 = *(uint64_t*)v21;
        v38 = *(uint64_t*)v23;
        v42 = v35;
    }
    v40[0x16] = v41 + 1;
    uint64_t v46 = v42 + ((v41 + v41 * 4) << 4);
    if (g_193bc50 != 0) {
        runtime_typedmemmove(&g_7ef1e0, v46, v33, v46) /* arguments inferred */;
        v40 = *(uint64_t **)v15;
        v31 = *(uint64_t*)v19;
        v37 = *(uint64_t*)v21;
        v38 = *(uint64_t*)v23;
        v47 = *(uint64_t*)v22;
    } else {
        *(uint64_t*)v34 = v36;
        sub_462e5a(v35, v42) /* arguments inferred */;
        v47 = unknown_r12_7a438a;
    }
    uint64_t v48 = v1 - 0x88;
    *(uint128_t*)v48 = unknown_xmm15_7a438a;
    uint64_t v49 = v1 - 0x78;
    *(uint128_t*)v49 = unknown_xmm15_7a438a;
    uint64_t v50 = v1 - 0x68;
    *(uint128_t*)v50 = unknown_xmm15_7a438a;
    *(uint64_t*)v48 = *(uint64_t*)v20;
    *(uint64_t*)(v1 - 0x80) = *(uint64_t*)v17;
    *(uint64_t*)v49 = v38;
    *(uint64_t*)(v1 - 0x70) = v47;
    *(uint64_t*)v50 = v37;
    *(uint64_t*)(v1 - 0x60) = v31;
    uint64_t v51 = v40[0x13];
    uint64_t v52 = v40[0x12];
    uint64_t v53 = v40[0x14];
    uint64_t v54 = v51 + 1;
    if (v53 < v54) {
        uint64_t v55;
        v52 = runtime_growslice(&g_7e7a40, v52, v51, v53, v54, *(uint64_t*)v17, v31, v37, v38, &rbx=v51, &rcx=v55) /* arguments inferred */;
        v40 = *(uint64_t **)v15;
        v40[0x14] = v55;
        if (g_193bc50 != 0) {
            runtime_gcWriteBarrier(v52) /* arguments inferred */;
        } else {
            v40[0x12] = v52;
        }
    }
    v40[0x13] = v51 + 1;
    uint64_t v56 = v52 + ((v51 + v51 * 2) << 4);
    if (g_193bc50 != 0) {
        return runtime_typedmemmove(&g_7e7a40, v56, v48) /* arguments inferred */;
    }
    *(uint128_t*)v56 = *(uint128_t*)v48;
    uint64_t v57 = v56 + 0x10;
    *(uint128_t*)v57 = *(uint128_t*)v49;
    *(uint128_t*)(v56 + 0x20) = *(uint128_t*)v50;
    return v57;
}
