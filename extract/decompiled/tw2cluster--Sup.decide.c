struct s_51fae0_1 {
    uint8_t pad_0[0x18];
    uint64_t field_18;
    uint8_t pad_20[0x40];
    uint64_t field_60;
};
struct s_51fae0_2 {
    uint8_t pad_0[0x18];
    uint64_t field_18;
    uint64_t field_20;
};
// assumes: go_internal_amd64 at 15 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main___Sup__decide(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8, uint64_t r9, uint64_t r10, uint64_t r11) {
    extern uint32_t g_6c06f0;
    uint8_t v34;
    uint64_t v13, v29, v30, v31, v47, v48;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = r8;
    uint64_t v5 = rcx;
    uint64_t v6 = rsi;
    uint64_t v7 = rdi;
    uint64_t v8 = r10;
    uint64_t v9 = rbx;
    uint64_t v10 = rax;
    uint64_t v11 = r9;
    uint64_t v12 = r11;
    while (true) {
        v13 = v1 - 0x38;
        if (v13 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 0x50) = v10;
        *(uint64_t*)(v1 + 0x58) = v9;
        *(uint64_t*)(v1 + 0x60) = v5;
        *(uint64_t*)(v1 + 0x68) = v7;
        *(uint64_t*)(v1 + 0x70) = v6;
        *(uint64_t*)(v1 + 0x78) = v4;
        *(uint64_t*)(v1 + 0x80) = v11;
        *(uint64_t*)(v1 + 0x88) = v8;
        *(uint64_t*)(v1 + 0x90) = v12;
        runtime_morestack_noctxt(/* unknown arguments */);
        v10 = *(uint64_t*)(unknown_rsp_51fea1 + 0x50);
        v9 = *(uint64_t*)(unknown_rsp_51fea1 + 0x58);
        v5 = *(uint64_t*)(unknown_rsp_51fea1 + 0x60);
        v7 = *(uint64_t*)(unknown_rsp_51fea1 + 0x68);
        v6 = *(uint64_t*)(unknown_rsp_51fea1 + 0x70);
        v4 = *(uint64_t*)(unknown_rsp_51fea1 + 0x78);
        v11 = *(uint64_t*)(unknown_rsp_51fea1 + 0x80);
        v8 = *(uint64_t*)(unknown_rsp_51fea1 + 0x88);
        v12 = *(uint64_t*)(unknown_rsp_51fea1 + 0x90);
        v1 = unknown_rsp_51fea1;
        v2 = unknown_r14_51fea1;
        v3 = unknown_rbp_51fea1;
    }
    uint64_t v14 = v1 - 0xb8;
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 0x78) = v4;
    uint64_t v15 = v1 - 0x30;
    *(uint64_t*)v15 = v4;
    uint64_t v16 = v1 + 0x60;
    *(uint64_t*)v16 = v5;
    *(uint64_t*)v13 = v6;
    uint64_t v17 = v1 - 0x40;
    *(uint64_t*)v17 = v7;
    uint64_t v18 = v1 + 0x88;
    *(uint64_t*)v18 = v8;
    uint64_t v19 = v1 + 0x58;
    *(uint64_t*)v19 = v9;
    uint64_t v20 = v1 + 0x50;
    *(uint64_t*)v20 = v10;
    uint64_t v21 = v1 + 0x80;
    *(uint64_t*)v21 = v11;
    uint64_t v24;
    uint64_t v23;
    uint64_t v22;
    uint64_t v27;
    uint64_t v25;
    uint64_t v28;
    uint8_t v26 = main___Sup__reap(v10, v9, v7, v6, v4, v4, v11, v8, v12, &rdi=v24, &rsi=v23, &r8=v22, &r9=v27, &r10=v25, &r11=v28) /* arguments inferred */;
    if (v26 == 0) {
        v29 = *(uint64_t*)v16;
        v30 = *(uint64_t*)v18;
        v31 = *(uint64_t*)v21;
    } else {
        v30 = *(uint64_t*)v18;
        v29 = *(uint64_t*)v16;
        if (v30 <= v29) {
            runtime_panicIndex(v29) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        v31 = *(uint64_t*)v21;
        *(uint8_t*)(v31 + v29) = 0;
    }
    uint64_t *v32 = *(uint64_t **)v19;
    uint64_t v33 = v32[3];
    if (v33 != 0) {
        v34 = main_procAlive(v33, v32, v30, /*?*/ v24, /*?*/ v23, /*?*/ v22, /*?*/ v27, /*?*/ v25, /*?*/ v28) /* arguments inferred */ ^ 1;
        v30 = *(uint64_t*)v18;
        v31 = *(uint64_t*)v21;
        v32 = *(uint64_t **)v19;
        v29 = *(uint64_t*)v16;
    } else {
        v34 = 0;
    }
    if (v34 != 0) {
        uint64_t v35 = main___Svc__label(*v32, v32, v30) /* arguments inferred */;
        uint64_t v36 = v1 - 0x28;
        *(uint128_t*)v36 = unknown_xmm15_51fbec;
        uint64_t v37 = v1 - 0x18;
        *(uint128_t*)v37 = unknown_xmm15_51fbec;
        uint64_t v38 = runtime_convTstring(v35) /* arguments inferred */;
        *(uint64_t*)v36 = (uint64_t)&g_53b540;
        *(uint64_t*)(v1 - 0x20) = v38;
        uint64_t v39 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v19 + 0x18)) /* arguments inferred */;
        *(uint64_t*)v37 = (uint64_t)&g_53ae00;
        *(uint64_t*)(v1 - 0x10) = v39;
        uint64_t v40 = fmt_Sprintf(&g_570184, 0x56, v36, 2, 2) /* arguments inferred */;
        tx2_internal_logg___Logger__Info(*(uint64_t*)(*(uint64_t*)v20 + 0x78), v40) /* arguments inferred */;
        struct s_51fae0_1 *v41 = (struct s_51fae0_1 *)*(uint64_t*)v19;
        v41->field_18 = 0;
        uint64_t v42 = *(uint64_t*)v16;
        if (*(uint64_t*)v18 <= v42) {
            runtime_panicIndex(v42) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v43 = *(uint64_t*)v21;
        *(uint8_t*)(v43 + v42) = 0;
        uint64_t v44 = v41->field_60 + 1;
        v41->field_60 = v44;
        uint64_t v45 = (int64_t)v44 < 1 ? 1 : v44;
        struct s_51fae0_2 *v46 = (struct s_51fae0_2 *)*(uint64_t*)v20;
        v47 = v46->field_18 * 0xf4240;
        v48 = 1;
        while ((int64_t)v48 < (int64_t)v45) {
            v47 = v47 << 1;
            if ((int64_t)v47 >= (int64_t)(v46->field_20 * 0xf4240)) break;
            v48 = v48 + 1;
        }
        uint64_t v49 = v46->field_20 * 0xf4240;
        uint64_t v50 = (int64_t)v47 > (int64_t)v49 ? v49 : v47;
        uint64_t v52;
        uint64_t v51;
        uint64_t v53 = time_Time_Add(*(uint64_t*)v17, *(uint64_t*)v13, *(uint64_t*)v15, v50, v43, v45, v48, v46, v50, &rbx=v52, &rcx=v51) /* arguments inferred */;
        uint64_t *v54 = *(uint64_t **)v19;
        v54[0xd] = v53;
        v54[0xe] = v52;
        if (g_6c06f0 != 0) {
            runtime_gcWriteBarrierCX(v53) /* arguments inferred */;
        } else {
            v54[0xf] = v51;
        }
        v29 = *(uint64_t*)v16;
        v30 = *(uint64_t*)v18;
        v31 = *(uint64_t*)v21;
    }
    if (v30 <= v29) {
        runtime_panicIndex(v29) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    if (*(uint8_t*)(v31 + v29) == 0) {
        main___Sup__decideDown(*(uint64_t*)v20) /* arguments inferred */;
        return;
    }
    *(uint64_t*)v14 = *(uint64_t*)(v1 + 8);
    *(uint128_t*)(v1 - 0xb0) = *(uint128_t*)(v1 + 0x10);
    *(uint128_t*)(v1 - 0xa0) = *(uint128_t*)(v1 + 0x20);
    *(uint64_t*)(v1 - 0x90) = *(uint64_t*)(v1 + 0x48);
    main___Sup__decideUp(*(uint64_t*)v20) /* arguments inferred */;
}
