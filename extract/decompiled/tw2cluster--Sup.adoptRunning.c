struct s_51ef40_1 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
};
struct s_51ef40_2 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
};
struct s_51ef40_3 {
    uint8_t pad_0[0x18];
    uint64_t field_18;
    uint64_t field_20;
};
// assumes: go_internal_amd64 at 10 calls with inferred arguments
void main___Sup__adoptRunning(uint64_t rax) {
    extern uint32_t g_6c06f0;
    uint64_t v24;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_51f0c8 + 8);
        v1 = unknown_rsp_51f0c8;
        v2 = unknown_r14_51f0c8;
        v3 = unknown_rbp_51f0c8;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = v1 + 8;
    *(uint64_t*)v5 = v4;
    uint64_t v6 = *(uint64_t*)(v4 + 0x80);
    uint64_t v7 = v1 - 0x30;
    *(uint64_t*)v7 = v6;
    int64_t v8 = *(uint64_t*)(v4 + 0x88);
    uint64_t v9 = v1 - 0x40;
    *(uint64_t*)v9 = v8;
    uint64_t v10 = 0;
    while ((int64_t)v10 < v8) {
        uint64_t v11 = v1 - 0x48;
        *(uint64_t*)v11 = v10;
        struct s_51ef40_1 *v12 = (struct s_51ef40_1 *)*(uint64_t*)(v4 + 0x70);
        uint64_t v13 = *(uint64_t*)(v6 + v10 * 8);
        uint64_t v14 = v1 - 0x38;
        *(uint64_t*)v14 = v13;
        struct s_51ef40_2 *v15 = (struct s_51ef40_2 *)*(uint64_t*)v13;
        uint8_t v17;
        uint64_t v16 = main_readPID(v12->field_8, v12->field_10, v15->field_8, v15->field_10, v15->field_8, v13, v15, v12->field_8, &rbx=v17) /* arguments inferred */;
        if (v17 != 0) {
            uint64_t v18 = v1 - 0x50;
            *(uint64_t*)v18 = v16;
            if ((uint8_t)main_procAlive(v16) /* arguments inferred */ != 0) {
                uint64_t v19 = *(uint64_t*)v18;
                struct s_51ef40_3 *v20 = (struct s_51ef40_3 *)*(uint64_t*)v14;
                v20->field_18 = v19;
                v20->field_20 = 1;
                uint64_t v23;
                uint64_t v22;
                uint64_t v21 = time_Now(v19, &rbx=v23, &rcx=v22) /* arguments inferred */;
                v24 = *(uint64_t*)v14;
                *(uint64_t*)(v24 + 0x28) = v21;
                *(uint64_t*)(v24 + 0x30) = v23;
                if (g_6c06f0 != 0) {
                    runtime_gcWriteBarrierCX(v21) /* arguments inferred */;
                    v24 = unknown_rdx_51f026;
                } else {
                    *(uint64_t*)(v24 + 0x38) = v22;
                }
                uint64_t v25 = main___Svc__label(*(uint64_t*)v24) /* arguments inferred */;
                uint64_t v26 = v1 - 0x28;
                *(uint128_t*)v26 = unknown_xmm15_51f02e;
                uint64_t v27 = v1 - 0x18;
                *(uint128_t*)v27 = unknown_xmm15_51f02e;
                uint64_t v28 = runtime_convTstring(v25) /* arguments inferred */;
                *(uint64_t*)v26 = (uint64_t)&g_53b540;
                *(uint64_t*)(v1 - 0x20) = v28;
                uint64_t v29 = runtime_convT64(*(uint64_t*)v18) /* arguments inferred */;
                *(uint64_t*)v27 = (uint64_t)&g_53ae00;
                *(uint64_t*)(v1 - 0x10) = v29;
                uint64_t v30 = fmt_Sprintf(&g_5704c0, 0x69, v26, 2, 2) /* arguments inferred */;
                tx2_internal_logg___Logger__Info(*(uint64_t*)(*(uint64_t*)v5 + 0x78), v30) /* arguments inferred */;
            }
        }
        v10 = *(uint64_t*)v11 + 1;
        v4 = *(uint64_t*)v5;
        v6 = *(uint64_t*)v7;
        v8 = *(uint64_t*)v9;
    }
}
