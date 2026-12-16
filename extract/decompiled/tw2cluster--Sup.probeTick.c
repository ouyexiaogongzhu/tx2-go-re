struct s_527a60_1 {
    uint8_t pad_0[0xd0];
    uint32_t field_d0;
    uint8_t pad_d4[0x1c];
    uint8_t field_f0;
};
struct s_527a60_2 {
    uint8_t pad_0[0xd0];
    uint32_t field_d0;
    uint8_t pad_d4[0x24];
    uint64_t field_f8;
};
// assumes: go_internal_amd64 at 13 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main___Sup__probeTick(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8, uint64_t r9, uint64_t r10, uint64_t r11) {
    extern uint32_t g_6c06f0;
    uint32_t v48;
    uint64_t v13, v37, v38, v47, v49;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdi;
    uint64_t v5 = rcx;
    uint64_t v6 = rbx;
    uint64_t v7 = rax;
    uint64_t v8 = rsi;
    uint64_t v9 = r8;
    uint64_t v10 = r9;
    uint64_t v11 = r10;
    uint64_t v12 = r11;
    while (true) {
        v13 = v1 - 0xd0;
        if (v13 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v7;
        *(uint64_t*)(v1 + 0x10) = v6;
        *(uint64_t*)(v1 + 0x18) = v5;
        *(uint64_t*)(v1 + 0x20) = v4;
        *(uint8_t*)(v1 + 0x28) = v8;
        *(uint64_t*)(v1 + 0x30) = v9;
        *(uint64_t*)(v1 + 0x38) = v10;
        *(uint64_t*)(v1 + 0x40) = v11;
        *(uint64_t*)(v1 + 0x48) = v12;
        runtime_morestack_noctxt(/* unknown arguments */);
        v7 = *(uint64_t*)(unknown_rsp_527e38 + 8);
        v6 = *(uint64_t*)(unknown_rsp_527e38 + 0x10);
        v5 = *(uint64_t*)(unknown_rsp_527e38 + 0x18);
        v4 = *(uint64_t*)(unknown_rsp_527e38 + 0x20);
        v8 = *(uint8_t*)(unknown_rsp_527e38 + 0x28);
        v9 = *(uint64_t*)(unknown_rsp_527e38 + 0x30);
        v10 = *(uint64_t*)(unknown_rsp_527e38 + 0x38);
        v11 = *(uint64_t*)(unknown_rsp_527e38 + 0x40);
        v12 = *(uint64_t*)(unknown_rsp_527e38 + 0x48);
        v1 = unknown_rsp_527e38;
        v2 = unknown_r14_527e38;
        v3 = unknown_rbp_527e38;
    }
    uint64_t v14 = v1 - 8;
    *(uint64_t*)v14 = v3;
    *(uint64_t*)(v1 + 0x20) = v4;
    uint64_t v15 = v1 - 0xb0;
    *(uint64_t*)v15 = v4;
    uint64_t v16 = v1 - 0xd8;
    *(uint64_t*)v16 = v5;
    uint64_t v17 = v1 - 0xe0;
    *(uint64_t*)v17 = v6;
    uint64_t v18 = v1 + 8;
    *(uint64_t*)v18 = v7;
    uint64_t v19 = v1 + 0x28;
    *(uint8_t*)v19 = v8;
    *(uint64_t*)(v1 + 0x30) = v9;
    *(uint64_t*)(v1 + 0x38) = v10;
    *(uint64_t*)(v1 + 0x40) = v11;
    *(uint64_t*)(v1 + 0x48) = v12;
    main___Sup__probeCollect(v7, v6, v5, v4, v8, v9, v10, v11, v12) /* arguments inferred */;
    uint64_t *v20 = *(uint64_t **)v18;
    uint64_t v21 = v20[0x10];
    uint64_t v22 = v1 - 0xb8;
    *(uint64_t*)v22 = v21;
    int64_t v23 = v20[0x11];
    uint64_t v24 = v1 - 0xe8;
    *(uint64_t*)v24 = v23;
    uint64_t v25 = 0;
    while ((int64_t)v25 < v23) {
        uint64_t *v26 = *(uint64_t **)(v21 + v25 * 8);
        if (*(uint8_t*)(v26 + 0x1e /* 0xf0 bytes */) != 0) {
            uint64_t v27 = v1 - 0xf0;
            *(uint64_t*)v27 = v25;
            uint64_t v28 = v1 - 0xc8;
            *(uint64_t*)v28 = (uint64_t)v26;
            int64_t v29 = time_Time_Sub(*(uint64_t*)v17, *(uint64_t*)v16, *(uint64_t*)v15, v26[0x1b], v26[0x1c], v26[0x1d], v26) /* arguments inferred */;
            v20 = *(uint64_t **)v18;
            if (v29 >= (int64_t)(v20[0xb] * 0xf4240)) {
                struct s_527a60_1 *v30 = (struct s_527a60_1 *)*(uint64_t*)v28;
                v30->field_f0 = 0;
                runtime_mapdelete_fast32(&g_541fa0, v20[0x2c], v30->field_d0) /* arguments inferred */;
                struct s_527a60_2 *v31 = (struct s_527a60_2 *)*(uint64_t*)v28;
                v31->field_d0 = 0;
                v31->field_f8 = v31->field_f8 + 1;
                v25 = *(uint64_t*)v27;
                v20 = *(uint64_t **)v18;
                v21 = *(uint64_t*)v22;
                v23 = *(uint64_t*)v24;
            } else {
                v25 = *(uint64_t*)v27;
                v21 = *(uint64_t*)v22;
                v23 = *(uint64_t*)v24;
            }
        }
        v25 = v25 + 1;
    }
    uint64_t v32 = v20[0x10];
    uint64_t v33 = v1 - 0xc0;
    *(uint64_t*)v33 = v32;
    uint64_t v34 = v20[0x11];
    *(uint64_t*)v24 = v34;
    uint64_t v35 = 0;
    while ((int64_t)v35 < (int64_t)v34) {
        uint64_t v36 = v1 - 0xf0;
        *(uint64_t*)v36 = v35;
        v37 = *(uint64_t*)(v32 + v35 * 8);
        *(uint64_t*)v13 = v37;
        if (*(uint8_t*)(v37 + 0xf0) == 0) {
            v38 = (uint32_t)main___svcState__running(v37) /* arguments inferred */ ^ 1;
            v32 = *(uint64_t*)v33;
            v34 = *(uint64_t*)v24;
            v37 = *(uint64_t*)v13;
            v35 = *(uint64_t*)v36;
        } else {
            v38 = 1;
        }
        if ((uint8_t)v38 == 0) {
            uint64_t v39 = v1 - 0x160;
            *(uint64_t*)v39 = v14;
            sub_462810(v35, v38, v32, v1 - 0x88, v34, v37) /* arguments inferred */;
            uint64_t v40 = *(uint64_t*)v39;
            uint64_t v41 = main___registryView__lookup(v19, *(uint64_t*)v37, v32) /* arguments inferred */;
            *(uint64_t*)v39 = v40;
            uint64_t v42 = sub_462b7a(v41) /* arguments inferred */;
            uint64_t v43 = v1 - 0xa8;
            *(uint64_t*)v39 = *(uint64_t*)v39;
            uint8_t v44 = sub_462b7a(v42) /* arguments inferred */;
            v14 = *(uint64_t*)v39;
            if (v44 != 0) {
                uint64_t *v45 = *(uint64_t **)v18;
                uint64_t v46;
                v47 = tx2_internal_cluster___Node__Probe(v45[0x13], *(uint32_t*)v43, v45, &rbx=v46) /* arguments inferred */;
                if (v46 != 0 || (v48 = v47) == 0) {
                    v35 = *(uint64_t*)v36;
                    v32 = *(uint64_t*)v33;
                    v34 = *(uint64_t*)v24;
                } else {
                    v49 = *(uint64_t*)v13;
                    *(uint32_t*)(v49 + 0xd0) = v48;
                    *(uint64_t*)(v49 + 0xd8) = *(uint64_t*)v17;
                    *(uint64_t*)(v49 + 0xe0) = *(uint64_t*)v16;
                    if (g_6c06f0 != 0) {
                        v47 = runtime_gcWriteBarrierR9(v47) /* arguments inferred */;
                        v49 = unknown_rdx_527d8b;
                    } else {
                        *(uint64_t*)(v49 + 0xe8) = *(uint64_t*)v15;
                    }
                    *(uint8_t*)(v49 + 0xf0) = 1;
                    uint64_t v50 = runtime_mapassign_fast32(&g_541fa0, *(uint64_t*)(*(uint64_t*)v18 + 0x160), (uint32_t)v47) /* arguments inferred */;
                    if (g_6c06f0 != 0) {
                        runtime_gcWriteBarrierCX(v50) /* arguments inferred */;
                    } else {
                        *(uint64_t*)v50 = *(uint64_t*)v13;
                    }
                    v35 = *(uint64_t*)v36;
                    v32 = *(uint64_t*)v33;
                    v34 = *(uint64_t*)v24;
                }
            } else {
                v35 = *(uint64_t*)v36;
                v32 = *(uint64_t*)v33;
                v34 = *(uint64_t*)v24;
            }
        }
        v35 = v35 + 1;
    }
}
