struct s_8b63c0_1 {
    uint64_t field_0;
    struct s_8b63c0_2 *field_8;
};
struct s_8b63c0_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8b63c0_3 {
    uint8_t pad_0[0x10];
    uint64_t field_10;
    uint64_t field_18;
};
struct s_8b63c0_4 {
    uint8_t pad_0[0x10];
    uint64_t field_10;
    uint64_t field_18;
};
struct s_8b63c0_5 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
};
// assumes: go_internal_amd64 at 13 calls with inferred arguments
uint64_t main___gmServer__mergedChars(uint64_t rax) {
    extern uint32_t g_e0ff30;
    uint64_t v5, v22, v23, v25, v26, v27, v29, v48;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    while (true) {
        v5 = v1 - 0x50;
        if (v5 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_8b6784 + 8);
        v1 = unknown_rsp_8b6784;
        v2 = unknown_r14_8b6784;
        v3 = unknown_rbp_8b6784;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v6 = v1 + 8;
    *(uint64_t*)v6 = v4;
    int64_t v8;
    uint64_t v7 = main___gmServer__gather(v4, &g_951ad5, 0xd, &rbx=v8) /* arguments inferred */;
    uint64_t v9 = v1 - 0x40;
    *(uint64_t*)v9 = v7;
    uint64_t v10 = v1 - 0x88;
    *(uint64_t*)v10 = v8;
    uint64_t v11 = 0;
    uint64_t v12 = 0;
    uint64_t v13 = 0;
    uint64_t v14 = 0;
    while (v8 > (int64_t)v11) {
        uint64_t v15 = *(uint64_t*)(v7 + v11 * 8);
        if (v15 != 0) {
            uint64_t v16 = v1 - 0x80;
            *(uint64_t*)v16 = v11;
            uint64_t v17 = v1 - 0x30;
            *(uint64_t*)v17 = v14;
            uint64_t v18 = v1 - 0x68;
            *(uint64_t*)v18 = v12;
            uint64_t v19 = v1 - 0x70;
            *(uint64_t*)v19 = v13;
            struct s_8b63c0_1 *v20 = (struct s_8b63c0_1 *)runtime_mapaccess1_faststr(&g_8fd7e0, v15, &g_94cf33, 5) /* arguments inferred */;
            struct s_8b63c0_2 *v21 = v20->field_8;
            if (v20->field_0 != (uint64_t)&g_8e84c0) {
                v22 = 0;
                v23 = 0;
            } else {
                v23 = v21->field_0;
                v22 = v21->field_8;
            }
            if (v22 == 0) {
                v13 = *(uint64_t*)v19;
                v12 = *(uint64_t*)v18;
                v14 = *(uint64_t*)v17;
            } else {
                uint64_t v24 = v1 - 0x90;
                *(uint64_t*)v24 = v22;
                v14 = *(uint64_t*)v17;
                v13 = *(uint64_t*)v19;
                v12 = *(uint64_t*)v18;
                v25 = 0;
                while (true) {
                    v26 = *(uint64_t*)(v23 + 8);
                    v27 = *(uint64_t*)v23;
                    bool v28 = v27 != (uint64_t)&g_8fd7e0;
                    v29 = (v28) ? 0 : v26;
                    uint64_t v30 = v1 - 0x48;
                    *(uint64_t*)v30 = v25;
                    uint64_t v31 = v1 - 0x10;
                    *(uint64_t*)v31 = v23;
                    *(uint64_t*)v5 = v13;
                    uint64_t v32 = v1 - 0x18;
                    *(uint64_t*)v32 = v26;
                    uint64_t v33 = v1 - 0x78;
                    *(uint64_t*)v33 = v27;
                    if (!v28) {
                        struct s_8b63c0_3 *v34 = (struct s_8b63c0_3 *)*(uint64_t*)v6;
                        uint64_t v35 = v34->field_10;
                        uint64_t v36 = *(uint64_t*)v16;
                        if (v36 >= v34->field_18) {
                            runtime_panicIndex(v36, v34, v34->field_18) /* arguments inferred */;
                            __no_fallthrough(); /* inferred after call */
                        }
                        uint64_t v37 = v1 - 0x38;
                        *(uint64_t*)v37 = v29;
                        uint64_t v38 = v1 - 0x58;
                        *(uint64_t*)v38 = v12;
                        uint64_t v39 = v1 - 0x20;
                        *(uint64_t*)v39 = v14;
                        uint64_t v40 = v36 + v36 * 4;
                        uint64_t v41 = v1 - 0x60;
                        *(uint64_t*)v41 = v40;
                        uint64_t v42 = runtime_convT32(*(uint32_t*)(v35 + v40 * 8), v34, v40) /* arguments inferred */;
                        uint64_t v43 = v1 - 0x28;
                        *(uint64_t*)v43 = v42;
                        uint64_t *v44 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v37, &g_94d221, 5) /* arguments inferred */;
                        *v44 = (uint64_t)&g_8ec4c0;
                        if (g_e0ff30 != 0) {
                            runtime_gcWriteBarrierDX(v44) /* arguments inferred */;
                        } else {
                            v44[1] = *(uint64_t*)v43;
                        }
                        struct s_8b63c0_4 *v45 = (struct s_8b63c0_4 *)*(uint64_t*)v6;
                        if (*(uint64_t*)v16 >= v45->field_18) {
                            runtime_panicIndex(*(uint64_t*)v16) /* arguments inferred */;
                            __no_fallthrough(); /* inferred after call */
                        }
                        struct s_8b63c0_5 *v46 = (struct s_8b63c0_5 *)(v45->field_10 + *(uint64_t*)v41 * 8);
                        *(uint64_t*)v43 = runtime_convTstring(v46->field_8, v46->field_10, *(uint64_t*)v41, v45->field_18, v45->field_10) /* arguments inferred */;
                        uint64_t *v47 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v37, &g_94f77c, 9) /* arguments inferred */;
                        *v47 = (uint64_t)&g_8ec380;
                        if (g_e0ff30 != 0) {
                            runtime_gcWriteBarrierDX(v47) /* arguments inferred */;
                        } else {
                            v47[1] = *(uint64_t*)v43;
                        }
                        v25 = *(uint64_t*)v30;
                        v26 = *(uint64_t*)v32;
                        v22 = *(uint64_t*)v24;
                        v14 = *(uint64_t*)v39;
                        v23 = *(uint64_t*)v31;
                        v13 = *(uint64_t*)v5;
                        v12 = *(uint64_t*)v38;
                        v27 = *(uint64_t*)v33;
                    }
                    v48 = v13 + 1;
                    if (v12 < v48) {
                        uint64_t v49;
                        v14 = runtime_growslice(&g_8f6560, &rbx=v49, &rcx=v12) /* arguments inferred */;
                        v48 = v49 + 1;
                        v22 = *(uint64_t*)v24;
                        v23 = *(uint64_t*)v31;
                        v13 = *(uint64_t*)v5;
                        v27 = *(uint64_t*)v33;
                        v25 = *(uint64_t*)v30;
                        v26 = *(uint64_t*)v32;
                    }
                    uint64_t v50 = v14 + (v13 << 4);
                    *(uint64_t*)v50 = v27;
                    if (g_e0ff30 != 0) {
                        v25 = runtime_gcWriteBarrierCX(v25, &rbx=v14, &r8=v23, &r10=v12, &r11=v13) /* arguments inferred */;
                        v22 = unknown_rdx_8b6748;
                    } else {
                        *(uint64_t*)(v50 + 8) = v26;
                        v13 = v48;
                    }
                    v25 = v25 + 1;
                    if ((int64_t)v22 <= (int64_t)v25) break;
                    v23 = v23 + 0x10;
                }
            }
            v8 = *(uint64_t*)v10;
            v7 = *(uint64_t*)v9;
            v11 = *(uint64_t*)v16;
        }
        v11 = v11 + 1;
    }
    return v14;
}
