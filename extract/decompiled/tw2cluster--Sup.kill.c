struct s_52ad20_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
};
// assumes: go_internal_amd64 at 32 calls with inferred arguments
uint64_t main___Sup__kill(uint64_t rax, struct s_52ad20_1 *rbx, uint64_t rcx, uint64_t rdi) {
    extern uint32_t g_6c06f0;
    uint64_t v8, v14, v54;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rcx;
    struct s_52ad20_1 *v5 = rbx;
    uint64_t v6 = rax;
    uint64_t v7 = rdi;
    while (true) {
        v8 = v1 - 0x78;
        if (v8 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v6;
        *(uint64_t*)(v1 + 0x10) = (uint64_t)v5;
        *(uint64_t*)(v1 + 0x18) = v4;
        *(uint64_t*)(v1 + 0x20) = v7;
        runtime_morestack_noctxt(/* unknown arguments */);
        v6 = *(uint64_t*)(unknown_rsp_52b1c9 + 8);
        v5 = (struct s_52ad20_1 *)*(uint64_t*)(unknown_rsp_52b1c9 + 0x10);
        v4 = *(uint64_t*)(unknown_rsp_52b1c9 + 0x18);
        v7 = *(uint64_t*)(unknown_rsp_52b1c9 + 0x20);
        v1 = unknown_rsp_52b1c9;
        v2 = unknown_r14_52b1c9;
        v3 = unknown_rbp_52b1c9;
    }
    uint64_t v9 = v1 - 8;
    *(uint64_t*)v9 = v3;
    uint64_t v10 = v1 + 0x18;
    *(uint64_t*)v10 = v4;
    uint64_t v11 = v5->field_0;
    uint64_t *v12 = v5->field_8;
    if (v12 == 0 || v5->field_10 == 0) {
        uint64_t v13 = v5->field_18;
        v14 = v13 != 0 ? v13 : 0;
    } else {
        v14 = *(uint64_t*)(v12[0x14]);
    }
    if ((int64_t)v14 <= 0) {
        v5->field_20 = 0;
        return;
    }
    uint64_t v15 = v1 + 8;
    *(uint64_t*)v15 = v6;
    uint64_t v16 = v1 + 0x10;
    *(uint64_t*)v16 = (uint64_t)v5;
    uint64_t v17 = v1 - 0xb0;
    *(uint64_t*)v17 = v11;
    uint64_t v18 = v1 - 0xc8;
    *(uint64_t*)v18 = v14;
    uint64_t v19 = v1 + 0x20;
    *(uint64_t*)v19 = v7;
    *(uint64_t*)v10 = v4;
    uint64_t v20 = v6 + 0x128;
    *(uint64_t*)v20 = *(uint64_t*)v20 + 1;
    uint64_t v21 = main___Svc__label(v11, v5, v4, v7, v14) /* arguments inferred */;
    *(uint128_t*)v8 = unknown_xmm15_52adc0;
    uint64_t v22 = v1 - 0x68;
    *(uint128_t*)v22 = unknown_xmm15_52adc0;
    uint64_t v23 = v1 - 0x58;
    *(uint128_t*)v23 = unknown_xmm15_52adc0;
    uint64_t v24 = runtime_convTstring(v21) /* arguments inferred */;
    *(uint64_t*)v8 = (uint64_t)&g_53b540;
    *(uint64_t*)(v1 - 0x70) = v24;
    uint64_t v25 = runtime_convT64(*(uint64_t*)v18) /* arguments inferred */;
    *(uint64_t*)v22 = (uint64_t)&g_53ae00;
    *(uint64_t*)(v1 - 0x60) = v25;
    uint64_t v26 = runtime_convTstring(*(uint64_t*)v10, *(uint64_t*)v19, (uint64_t)&g_53ae00) /* arguments inferred */;
    *(uint64_t*)v23 = (uint64_t)&g_53b540;
    *(uint64_t*)(v1 - 0x50) = v26;
    uint64_t v27 = fmt_Sprintf(&g_56be4a, 0x22, v8, 3, 3) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)(*(uint64_t*)v15 + 0x78), v27) /* arguments inferred */;
    uint64_t v28;
    uint64_t v29 = strconv_FormatInt(*(uint64_t*)v18, 0xa, &rbx=v28) /* arguments inferred */;
    uint64_t v30 = v1 - 0x48;
    *(uint128_t*)v30 = unknown_xmm15_52ae94;
    uint64_t v31 = v1 - 0x38;
    *(uint128_t*)v31 = unknown_xmm15_52ae94;
    uint64_t v32 = v1 - 0x28;
    *(uint128_t*)v32 = unknown_xmm15_52ae94;
    uint64_t v33 = v1 - 0x18;
    *(uint128_t*)v33 = unknown_xmm15_52ae94;
    *(uint64_t*)v30 = (uint64_t)&g_56326d;
    *(uint64_t*)(v1 - 0x40) = 4;
    *(uint64_t*)v31 = v29;
    *(uint64_t*)(v1 - 0x30) = v28;
    *(uint64_t*)v32 = (uint64_t)&g_562fa6;
    *(uint64_t*)(v1 - 0x20) = 2;
    *(uint64_t*)v33 = (uint64_t)&g_562fa4;
    *(uint64_t*)(v1 - 0x10) = 2;
    uint64_t v35;
    uint64_t v34;
    uint64_t v37;
    uint64_t v36 = os_exec_Command(&g_563e74, 8, v30, 4, 4, &rbx=v35, &rcx=v34, &rdi=v37) /* arguments inferred */;
    uint64_t v38 = v1 - 0xa8;
    *(uint64_t*)v38 = v36;
    uint64_t v39 = runtime_newobject(&g_559780, /*?*/ v35, /*?*/ v34, /*?*/ v37) /* arguments inferred */;
    *(uint32_t*)(v39 + 0x18) = 0x8000000;
    uint64_t v40 = *(uint64_t*)v38;
    if (g_6c06f0 != 0) {
        runtime_gcWriteBarrier(v39) /* arguments inferred */;
    } else {
        *(uint64_t*)(v40 + 0x98) = v39;
    }
    uint64_t v41 = os_exec___Cmd__Run(v40) /* arguments inferred */;
    uint64_t v42 = time_Now(v41) /* arguments inferred */;
    uint64_t v44;
    uint64_t v43;
    uint64_t v45 = time_Time_Add(v42, &rbx=v44, &rcx=v43) /* arguments inferred */;
    *(uint64_t*)(v1 - 0xb8) = v45;
    *(uint64_t*)(v1 - 0xc0) = v44;
    *(uint64_t*)(v1 - 0xa0) = v43;
    while (true) {
        uint64_t v46 = time_Now(v45) /* arguments inferred */;
        if ((uint8_t)time_Time_Before(v46) /* arguments inferred */ == 0) break;
        if ((uint8_t)main_procAlive(*(uint64_t*)v18) /* arguments inferred */ == 0) break;
        v45 = time_Sleep(0x5f5e100) /* arguments inferred */;
    }
    if ((uint8_t)main_procAlive(*(uint64_t*)v18) /* arguments inferred */ != 0) {
        uint64_t v47 = main___Svc__label(*(uint64_t*)v17) /* arguments inferred */;
        uint64_t v48 = v1 - 0x98;
        *(uint128_t*)v48 = unknown_xmm15_52b012;
        uint64_t v49 = v1 - 0x88;
        *(uint128_t*)v49 = unknown_xmm15_52b012;
        uint64_t v50 = runtime_convTstring(v47) /* arguments inferred */;
        *(uint64_t*)v48 = (uint64_t)&g_53b540;
        *(uint64_t*)(v1 - 0x90) = v50;
        uint64_t v51 = runtime_convT64(*(uint64_t*)v18) /* arguments inferred */;
        *(uint64_t*)v49 = (uint64_t)&g_53ae00;
        *(uint64_t*)(v1 - 0x80) = v51;
        uint64_t v52 = fmt_Sprintf(&g_570595, 0x6e, v48, 2, 2) /* arguments inferred */;
        tx2_internal_logg___Logger__Info(*(uint64_t*)(*(uint64_t*)v15 + 0x78), v52) /* arguments inferred */;
    }
    if (g_6c06f0 != 0) {
        uint64_t v53 = runtime_gcWriteBarrierCX(*(uint64_t*)v16) /* arguments inferred */;
        v54 = runtime_gcWriteBarrierCX(v53) /* arguments inferred */;
    } else {
        v54 = *(uint64_t*)v16;
        *(uint128_t*)(v54 + 8) = unknown_xmm15_52b000;
    }
    *(uint128_t*)(v54 + 0x18) = unknown_xmm15_52b000;
    uint64_t v56;
    uint64_t v55;
    uint64_t v57 = time_Now(v54, &rbx=v56, &rcx=v55) /* arguments inferred */;
    uint64_t v58 = *(uint64_t*)v16;
    *(uint64_t*)(v58 + 0x28) = v57;
    *(uint64_t*)(v58 + 0x30) = v56;
    if (g_6c06f0 != 0) {
        v57 = runtime_gcWriteBarrierCX(v57) /* arguments inferred */;
        v58 = unknown_rdx_52b0f7;
    } else {
        *(uint64_t*)(v58 + 0x38) = v55;
    }
    *(uint64_t*)(v58 + 0x40) = 0;
    *(uint128_t*)(v58 + 0x80) = unknown_xmm15_52b0cf;
    if (g_6c06f0 != 0) {
        v57 = runtime_gcWriteBarrierSI(v57) /* arguments inferred */;
        v58 = unknown_rdx_52b12b;
    } else {
        *(uint64_t*)(v58 + 0x90) = 0;
    }
    uint32_t v59 = *(uint32_t*)(v58 + 0xd0);
    if (v59 != 0) {
        v57 = runtime_mapdelete_fast32(&g_541fa0, *(uint64_t*)(*(uint64_t*)v15 + 0x160), v59) /* arguments inferred */;
        v58 = *(uint64_t*)v16;
    }
    uint64_t v60 = v58 + 0xd0;
    if (g_6c06f0 != 0) {
        return runtime_typedmemclr(&g_55a680, v60) /* arguments inferred */;
    }
    *(uint64_t*)(v1 - 0x108) = v9;
    return sub_46280b(v57) /* arguments inferred */;
}
