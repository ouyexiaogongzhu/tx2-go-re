struct s_5291e0_1 {
    uint8_t pad_0[0x18];
    uint64_t field_18;
    uint64_t field_20;
};
struct s_5291e0_2 {
    uint8_t pad_0[0x18];
    uint64_t field_18;
    uint64_t field_20;
};
struct s_5291e0_3 {
    uint64_t field_0;
    uint8_t pad_8[0xc0];
    uint64_t field_c8;
};
struct s_5291e0_4 {
    uint8_t pad_0[0x70];
    struct s_5291e0_5 *field_70;
    uint8_t pad_78[0x58];
    uint64_t field_d0;
    uint8_t field_d8;
};
struct s_5291e0_5 {
    uint8_t pad_0[0x18];
    uint64_t field_18;
    uint64_t field_20;
};
// assumes: go_internal_amd64 at 27 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main___Sup__ensureNode(uint64_t *rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    extern uint32_t g_6c06f0;
    uint64_t v9, v18, v19, v20, v21, v25, v26, v29, v30, v32, v33, v34;
    struct s_5291e0_2 *v31;
    struct s_5291e0_4 *v58;
    uint64_t *v27;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdi;
    uint64_t v5 = rcx;
    uint64_t v6 = rbx;
    uint64_t *v7 = rax;
    uint128_t v8 = xmm15;
    while (true) {
        v9 = v1 - 0x50;
        if (v9 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = (uint64_t)v7;
        *(uint64_t*)(v1 + 0x10) = v6;
        *(uint64_t*)(v1 + 0x18) = v5;
        *(uint64_t*)(v1 + 0x20) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v7 = *(uint64_t **)(unknown_rsp_5297a0 + 8);
        v6 = *(uint64_t*)(unknown_rsp_5297a0 + 0x10);
        v5 = *(uint64_t*)(unknown_rsp_5297a0 + 0x18);
        v4 = *(uint64_t*)(unknown_rsp_5297a0 + 0x20);
        v1 = unknown_rsp_5297a0;
        v2 = unknown_r14_5297a0;
        v3 = unknown_rbp_5297a0;
        v8 = unknown_xmm15_5297a0;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 0x20) = v4;
    uint64_t v10 = v1 - 0x78;
    *(uint64_t*)v10 = v5;
    uint64_t v11 = v1 - 0x48;
    *(uint64_t*)v11 = v4;
    uint64_t v12 = v1 - 0x80;
    *(uint64_t*)v12 = v6;
    uint64_t v13 = v1 + 8;
    *(uint64_t*)v13 = (uint64_t)v7;
    uint64_t *v14 = v7 + 0x1a /* 0xd0 bytes */;
    uint64_t v15 = *v14;
    *(uint64_t*)v9 = (uint64_t)v14;
    if (v15 != 0) {
        uint64_t v16 = v1 - 0x40;
        *(uint64_t*)v16 = 0;
        uint64_t v17 = v1 - 0x38;
        *(uint128_t*)v17 = v8;
        if ((uint8_t)runtime_selectnbrecv(v16, v15, v5, v4) /* arguments inferred */ != 0) {
            v18 = *(uint64_t*)v17;
            v19 = *(uint64_t*)v16;
            v20 = *(uint64_t*)(v1 - 0x30);
            v21 = *(uint64_t*)v13;
            *(uint8_t*)(v21 + 0xd8) = 0;
            if (g_6c06f0 != 0) {
                v19 = runtime_gcWriteBarrierSI(v19, v21, v18, *(uint64_t*)v9, 0, &rbx=v21, &rcx=v18) /* arguments inferred */;
                v20 = unknown_rdx_5292c5;
            } else {
                *(uint64_t*)(v21 + 0xd0) = 0;
            }
            if (v18 != 0) {
                uint64_t v22 = v1 - 0x58;
                *(uint64_t*)v22 = v20;
                uint64_t v23 = v1 - 0x88;
                *(uint64_t*)v23 = v18;
                uint64_t v24 = v21 + 0xc8;
                *(uint64_t*)v24 = *(uint64_t*)v24 + 1;
                v26 = ((uint64_t (*)())*(uint64_t*)(v18 + 0x18))(/* unknown arguments */&rbx=v25);
                v27 = *(uint64_t **)v13;
                uint64_t v28 = v27[0x17];
                if (v27[0x18] != v25) {
                    v27[0x18] = v25;
                    if (g_6c06f0 != 0) {
                        runtime_gcWriteBarrier(v26) /* arguments inferred */;
                    } else {
                        v27[0x17] = v26;
                    }
                    v29 = v1 - 0x28;
                    *(uint128_t*)v29 = unknown_xmm15_5293fd;
                    v30 = v1 - 0x18;
                    *(uint128_t*)v30 = unknown_xmm15_5293fd;
                    v31 = (struct s_5291e0_2 *)v27[0xe];
                    v32 = runtime_convTstring(v31->field_18, v31->field_20, v27) /* arguments inferred */;
                    *(uint64_t*)v29 = (uint64_t)&g_53b540;
                    *(uint64_t*)(v1 - 0x20) = v32;
                    v33 = *(uint64_t*)v23;
                    if (v33 != 0) v33 = *(uint64_t*)(v33 + 8);
                    *(uint64_t*)v30 = v33;
                    *(uint64_t*)(v1 - 0x10) = *(uint64_t*)v22;
                    v34 = fmt_Sprintf(&g_570fac, 0xdd, v29, 2, 2) /* arguments inferred */;
                    tx2_internal_logg___Logger__Info(*(uint64_t*)(*(uint64_t*)v13 + 0x78), v34) /* arguments inferred */;
                } else {
                    uint64_t v35 = v1 - 0x98;
                    *(uint64_t*)v35 = v25;
                    uint64_t v36 = v1 - 0x70;
                    *(uint64_t*)v36 = v26;
                    if ((uint8_t)runtime_memequal(v26, v28) /* arguments inferred */ == 0) {
                        v26 = *(uint64_t*)v36;
                        v27 = *(uint64_t **)v13;
                        v25 = *(uint64_t*)v35;
                        v27[0x18] = v25;
                        if (g_6c06f0 != 0) {
                            runtime_gcWriteBarrier(v26) /* arguments inferred */;
                        } else {
                            v27[0x17] = v26;
                        }
                        v29 = v1 - 0x28;
                        *(uint128_t*)v29 = unknown_xmm15_5293fd;
                        v30 = v1 - 0x18;
                        *(uint128_t*)v30 = unknown_xmm15_5293fd;
                        v31 = (struct s_5291e0_2 *)v27[0xe];
                        v32 = runtime_convTstring(v31->field_18, v31->field_20, v27) /* arguments inferred */;
                        *(uint64_t*)v29 = (uint64_t)&g_53b540;
                        *(uint64_t*)(v1 - 0x20) = v32;
                        v33 = *(uint64_t*)v23;
                        if (v33 != 0) v33 = *(uint64_t*)(v33 + 8);
                        *(uint64_t*)v30 = v33;
                        *(uint64_t*)(v1 - 0x10) = *(uint64_t*)v22;
                        v34 = fmt_Sprintf(&g_570fac, 0xdd, v29, 2, 2) /* arguments inferred */;
                        tx2_internal_logg___Logger__Info(*(uint64_t*)(*(uint64_t*)v13 + 0x78), v34) /* arguments inferred */;
                    }
                }
            } else {
                if (g_6c06f0 != 0) {
                    runtime_gcWriteBarrier(v19) /* arguments inferred */;
                } else {
                    *(uint64_t*)(v21 + 0x98) = v19;
                }
                *(uint128_t*)(v21 + 0xc0) = unknown_xmm15_529269;
                if (g_6c06f0 != 0) {
                    v19 = runtime_gcWriteBarrierSI(v19) /* arguments inferred */;
                } else {
                    *(uint64_t*)(v21 + 0xb8) = 0;
                }
                uint32_t v37 = tx2_internal_cluster___Node__ID(v19) /* arguments inferred */;
                uint64_t v38 = v1 - 0x9c;
                *(uint32_t*)v38 = v37;
                uint64_t v39 = v1 - 0x28;
                *(uint128_t*)v39 = unknown_xmm15_529329;
                uint64_t v40 = v1 - 0x18;
                *(uint128_t*)v40 = unknown_xmm15_529329;
                uint64_t *v41 = *(uint64_t **)v13;
                struct s_5291e0_1 *v42 = (struct s_5291e0_1 *)v41[0xe];
                uint64_t v43 = runtime_convTstring(v42->field_18, v42->field_20, v41) /* arguments inferred */;
                *(uint64_t*)v39 = (uint64_t)&g_53b540;
                *(uint64_t*)(v1 - 0x20) = v43;
                uint64_t v44 = runtime_convT32(*(uint32_t*)v38) /* arguments inferred */;
                *(uint64_t*)v40 = (uint64_t)&g_53b640;
                *(uint64_t*)(v1 - 0x10) = v44;
                uint64_t v45 = fmt_Sprintf(&g_56ff8c, 0x51, v39, 2, 2) /* arguments inferred */;
                tx2_internal_logg___Logger__Info(*(uint64_t*)(*(uint64_t*)v13 + 0x78), v45) /* arguments inferred */;
            }
        }
        v7 = *(uint64_t **)v13;
        v5 = *(uint64_t*)v10;
        v6 = *(uint64_t*)v12;
        v4 = *(uint64_t*)v11;
        v14 = *(uint64_t **)v9;
    }
    uint64_t v46 = v7[0x13];
    if (v46 != 0) {
        if ((uint32_t)tx2_internal_cluster___Node__ID(v46, v6, v5, v4) /* arguments inferred */ != 0) return;
        v7 = *(uint64_t **)v13;
        v5 = *(uint64_t*)v10;
        v6 = *(uint64_t*)v12;
        v4 = *(uint64_t*)v11;
        v14 = *(uint64_t **)v9;
    }
    if (*(uint8_t*)(v7 + 0x1b /* 0xd8 bytes */) != 0) return;
    if (v7[0x13] != 0) return;
    if ((uint8_t)time_Time_Before(v6, v5, v4, v7[0x14], v7[0x15], v7[0x16], v14) /* arguments inferred */ != 0) return;
    struct s_5291e0_3 *v47 = (struct s_5291e0_3 *)*(uint64_t*)v13;
    uint64_t v48 = v47->field_0 * 0xf4240;
    uint64_t v49 = v47->field_c8;
    if ((int64_t)v49 > 0) {
        uint64_t v50 = (int64_t)v49 < 5 ? v49 : 5;
        v14 = (uint64_t *)((0x3e8ull << ((uint8_t)v50 & 0x3f)) & (0 - (uint64_t)(v50 < 0x40)));
        uint64_t v51 = (uint64_t)v14 * 0xf4240;
        v48 = (int64_t)v51 > 0x4a817c800 ? 0x4a817c800 : v51;
        v49 = 0x4a817c800;
    }
    uint64_t v53;
    uint64_t v52;
    uint64_t v54 = time_Time_Add(*(uint64_t*)v12, *(uint64_t*)v10, *(uint64_t*)v11, v48, v48, v49, v14, &rbx=v53, &rcx=v52) /* arguments inferred */;
    uint64_t *v55 = *(uint64_t **)v13;
    v55[0x14] = v54;
    v55[0x15] = v53;
    if (g_6c06f0 != 0) {
        runtime_gcWriteBarrierCX(v54) /* arguments inferred */;
    } else {
        v55[0x16] = v52;
    }
    uint64_t v56 = runtime_makechan(&g_53a380, 1) /* arguments inferred */;
    uint64_t v57 = v1 - 0x68;
    *(uint64_t*)v57 = v56;
    if (g_6c06f0 != 0) {
        runtime_gcWriteBarrier(v56) /* arguments inferred */;
        v58 = (struct s_5291e0_4 *)*(uint64_t*)v13;
    } else {
        v58 = (struct s_5291e0_4 *)*(uint64_t*)v13;
        v58->field_d0 = v56;
    }
    v58->field_d8 = 1;
    struct s_5291e0_5 *v59 = v58->field_70;
    uint64_t v60 = v59->field_18;
    uint64_t v61 = v1 - 0x60;
    *(uint64_t*)v61 = v60;
    uint64_t v62 = v1 - 0x90;
    *(uint64_t*)v62 = v59->field_20;
    uint64_t *v63 = (uint64_t *)runtime_newobject(&g_5522a0, v60, v58) /* arguments inferred */;
    *v63 = (uint64_t)main___Sup__ensureNode_func1 /* 0x5297c0 */;
    v63[2] = *(uint64_t*)v62;
    if (g_6c06f0 != 0) {
        uint64_t v64 = runtime_gcWriteBarrierCX(v63) /* arguments inferred */;
        uint64_t v65 = runtime_gcWriteBarrierCX(v64) /* arguments inferred */;
        v63 = (uint64_t *)runtime_gcWriteBarrierCX(v65) /* arguments inferred */;
    } else {
        v63[1] = *(uint64_t*)v61;
        v63[3] = *(uint64_t*)v13;
        v63[4] = *(uint64_t*)v57;
    }
    runtime_newproc(v63) /* arguments inferred */;
}
