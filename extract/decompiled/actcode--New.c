// assumes: go_internal_amd64 at 9 calls with inferred arguments
uint64_t tx2_internal_actcode_New(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8, uint64_t r9, uint64_t r10) {
    extern uint32_t g_19d7cc0;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rcx;
    uint64_t v6 = r9;
    uint64_t v7 = rax;
    uint64_t v8 = rdi;
    uint64_t v9 = rsi;
    uint64_t v10 = r8;
    uint64_t v11 = r10;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v7;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v5;
        *(uint64_t*)(v1 + 0x20) = v8;
        *(uint64_t*)(v1 + 0x28) = v9;
        *(uint64_t*)(v1 + 0x30) = v10;
        *(uint64_t*)(v1 + 0x38) = v6;
        *(uint64_t*)(v1 + 0x40) = v11;
        runtime_morestack_noctxt(/* unknown arguments */);
        v7 = *(uint64_t*)(unknown_rsp_7d4395 + 8);
        v4 = *(uint64_t*)(unknown_rsp_7d4395 + 0x10);
        v5 = *(uint64_t*)(unknown_rsp_7d4395 + 0x18);
        v8 = *(uint64_t*)(unknown_rsp_7d4395 + 0x20);
        v9 = *(uint64_t*)(unknown_rsp_7d4395 + 0x28);
        v10 = *(uint64_t*)(unknown_rsp_7d4395 + 0x30);
        v6 = *(uint64_t*)(unknown_rsp_7d4395 + 0x38);
        v11 = *(uint64_t*)(unknown_rsp_7d4395 + 0x40);
        v1 = unknown_rsp_7d4395;
        v2 = unknown_r14_7d4395;
        v3 = unknown_rbp_7d4395;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 0x10) = v4;
    uint64_t v12 = v1 + 0x18;
    *(uint64_t*)v12 = v5;
    uint64_t v13 = v1 + 0x38;
    *(uint64_t*)v13 = v6;
    if (v7 == 0) {
        fmt_Errorf(&g_cee6f4, 0x18, 0, 0, 0, v10, v6, v11) /* arguments inferred */;
        return 0;
    }
    if (v4 == 0) {
        fmt_Errorf(&g_cf051f, 0x19, 0, 0, 0, v10, v6, v11) /* arguments inferred */;
        return 0;
    }
    uint64_t v14 = v1 + 0x20;
    *(uint64_t*)v14 = v8;
    uint64_t v15 = v1 + 0x28;
    *(uint64_t*)v15 = v9;
    uint64_t v16 = v1 + 0x30;
    *(uint64_t*)v16 = v10;
    uint64_t v17 = v1 + 8;
    *(uint64_t*)v17 = v7;
    *(uint64_t*)v13 = v6;
    uint64_t v18 = v1 + 0x40;
    *(uint64_t*)v18 = v11;
    *(uint64_t*)v12 = v5;
    uint64_t v19 = v1 - 0x10;
    *(uint64_t*)v19 = v4;
    uint64_t v20;
    uint64_t v21;
    uint64_t v24;
    uint64_t v25;
    uint64_t v26;
    uint64_t v22;
    uint64_t v27;
    uint64_t v23 = tx2_internal_actcode_NewGen(v7, v4, v5, v8, v9, v10, v6, v11, &rbx=v20, &rcx=v21, &rdi=v24, &rsi=v25, &r8=v26, &r9=v22, &r10=v27) /* arguments inferred */;
    if (v20 != 0) return 0;
    uint64_t v28 = v1 - 0x18;
    *(uint64_t*)v28 = v23;
    uint64_t *v29 = (uint64_t *)runtime_newobject(&g_cb3f80, /*?*/ v20, /*?*/ v21, /*?*/ v24, /*?*/ v25, /*?*/ v26, /*?*/ v22, /*?*/ v27) /* arguments inferred */;
    uint64_t v30 = (int64_t)*(uint64_t*)v14 <= 0 ? 0x1e : *(uint64_t*)v14;
    uint64_t v31 = *(uint64_t*)v15 > 0x17 ? 4 : *(uint64_t*)v15;
    uint64_t v32 = *(uint64_t*)v16 - 8 > 0x18 ? 0x10 : *(uint64_t*)v16;
    if (g_19d7cc0 != 0) {
        v29 = (uint64_t *)runtime_gcWriteBarrierSI(v29, v32, v30, v29, *(uint64_t*)v17, &rbx=v32, &rcx=v30) /* arguments inferred */;
        v31 = unknown_rdx_7d4279;
    } else {
        *v29 = *(uint64_t*)v17;
    }
    v29[1] = *(uint64_t*)v19;
    if (g_19d7cc0 != 0) {
        uint64_t v33 = runtime_gcWriteBarrierSI(v29) /* arguments inferred */;
        v29 = (uint64_t *)runtime_gcWriteBarrierSI(v33, &rbx=v32, &rcx=v30) /* arguments inferred */;
        v31 = unknown_rdx_7d42c0;
    } else {
        v29[2] = *(uint64_t*)v12;
        v29[3] = *(uint64_t*)v28;
    }
    v29[4] = v30;
    v29[5] = v31;
    v29[6] = v32;
    v29[8] = *(uint64_t*)v18;
    if (g_19d7cc0 != 0) {
        return runtime_gcWriteBarrierDX(v29) /* arguments inferred */;
    }
    v29[7] = *(uint64_t*)v13;
    return (uint64_t)v29;
}
