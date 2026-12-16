struct s_62af60_1 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 14 calls with inferred arguments
uint64_t main_equipSchoolNames() {
    extern uint32_t g_bf69a0;
    extern uint64_t g_b960b8, g_b960b0, g_b9f968;
    uint64_t v4, v22, v23, v25, v26, v29, v33, v38, v43, v46;
    int64_t v24;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    while (true) {
        v4 = v1 - 0x60;
        if (v4 > *(uint64_t*)(v2 + 0x10)) break;
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_62b317;
        v2 = unknown_r14_62b317;
        v3 = unknown_rbp_62b317;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = g_b960b8;
    uint64_t v6 = v1 - 0x90;
    *(uint64_t*)v6 = v5;
    uint64_t v7 = runtime_makeslice(&g_64d980, 0, v5) /* arguments inferred */;
    uint64_t v8 = g_b960b0;
    uint64_t v9 = v1 - 0x10;
    *(uint64_t*)v9 = v8;
    uint64_t v10 = g_b960b8;
    uint64_t v11 = v1 - 0x58;
    *(uint64_t*)v11 = v10;
    uint64_t v12 = *(uint64_t*)v6;
    uint64_t v13 = 0;
    uint64_t v14 = 0;
    while ((int64_t)v13 < (int64_t)v10) {
        *(uint64_t*)v4 = v13;
        uint64_t v15 = v1 - 0x98;
        *(uint64_t*)v15 = v14;
        uint64_t v16 = *(uint64_t*)(v8 + v13 * 8);
        if ((int64_t)v16 >= 0) {
            if (v16 != 0) {
                uint64_t v17 = v1 - 0x88;
                *(uint64_t*)v17 = v16;
                uint64_t v18 = v1 - 0x28;
                *(uint64_t*)v18 = v7;
                uint64_t v19 = v1 - 0x68;
                *(uint64_t*)v19 = v12;
                uint8_t v21;
                struct s_62af60_1 *v20 = (struct s_62af60_1 *)runtime_mapaccess2_fast64(&g_659000, g_b9f968, v16, &rbx=v21) /* arguments inferred */;
                v22 = v20->field_0;
                v23 = v20->field_8;
                if (v21 == 0) {
                    v24 = *(uint64_t*)v17;
                    v25 = 0;
                    v26 = 0;
                    while (v24 > 0) {
                        *(uint64_t*)v17 = v24;
                        uint64_t v27 = v1 - 0x80;
                        *(uint64_t*)v27 = v25;
                        uint64_t v28 = v1 - 0x20;
                        *(uint64_t*)v28 = v26;
                        v29 = runtime_newobject(&g_64ede0) /* arguments inferred */;
                        uint64_t v30 = (uint64_t)(((__int128)(int64_t)0xcccccccccccccccd * (__int128)(int64_t)(*(uint64_t*)v17)) >> 64);
                        uint64_t v31 = (uint64_t)((int64_t)(v30 + *(uint64_t*)v17) >> 3);
                        uint64_t v32 = v1 - 0x70;
                        *(uint64_t*)v32 = v31;
                        *(uint8_t*)v29 = *(uint64_t*)v17 - ((v31 + v31 * 4) << 1) + 0x30;
                        v33 = *(uint64_t*)v27;
                        uint64_t v34 = v33 + 1;
                        uint64_t v35 = v1 - 0x78;
                        *(uint64_t*)v35 = v34;
                        if (v34 > 1) {
                            v29 = runtime_growslice(&g_64db40, v29, 1, 1, v34) /* arguments inferred */;
                            v33 = *(uint64_t*)v27;
                        }
                        uint64_t v36 = v1 - 0x18;
                        *(uint64_t*)v36 = v29;
                        runtime_memmove(v29 + 1, *(uint64_t*)v28, v33) /* arguments inferred */;
                        v24 = *(uint64_t*)v32;
                        v25 = *(uint64_t*)v35;
                        v26 = *(uint64_t*)v36;
                    }
                    uint64_t v37 = runtime_slicebytetostring(v1 - 0x50, v26, v25) /* arguments inferred */;
                    v22 = runtime_concatstring3(0, &g_697791, 7, v37, &rbx=v23) /* arguments inferred */;
                }
                v38 = *(uint64_t*)v15;
                v14 = v38 + 1;
                v12 = *(uint64_t*)v19;
                if (v12 < v14) {
                    uint64_t v39 = v1 - 0xa0;
                    *(uint64_t*)v39 = v23;
                    uint64_t v40 = v1 - 0x30;
                    *(uint64_t*)v40 = v22;
                    uint64_t v41;
                    v7 = runtime_growslice(&g_64d980, *(uint64_t*)v18, v38, v12, v14, v14, &rbx=v41, &rcx=v12) /* arguments inferred */;
                    v14 = v41 + 1;
                    v22 = *(uint64_t*)v40;
                    v23 = *(uint64_t*)v39;
                    v38 = *(uint64_t*)v15;
                } else {
                    v7 = *(uint64_t*)v18;
                }
                uint64_t v42 = v7 + (v38 << 4);
                *(uint64_t*)(v42 + 8) = v23;
                if (g_bf69a0 != 0) {
                    v7 = runtime_gcWriteBarrierDX(v7, &rcx=v12, &r8=v14) /* arguments inferred */;
                } else {
                    *(uint64_t*)v42 = v22;
                }
                v13 = *(uint64_t*)v4;
                v8 = *(uint64_t*)v9;
                v10 = *(uint64_t*)v11;
            } else {
                v43 = v14 + 1;
                if (v12 < v43) {
                    uint64_t v44;
                    v7 = runtime_growslice(&g_64d980, v7, &rbx=v44, &rcx=v12) /* arguments inferred */;
                    v43 = v44 + 1;
                    v8 = *(uint64_t*)v9;
                    v14 = *(uint64_t*)v15;
                    v10 = *(uint64_t*)v11;
                    v13 = *(uint64_t*)v4;
                }
                uint64_t v45 = v7 + (v14 << 4);
                *(uint64_t*)(v45 + 8) = 0xc;
                if (g_bf69a0 != 0) {
                    v7 = runtime_gcWriteBarrierDX(v7, &rbx=v12, &rcx=v13, &rsi=v10, &r8=v14, &r10=v8) /* arguments inferred */;
                } else {
                    *(uint64_t*)v45 = (uint64_t)&g_699110;
                    v14 = v43;
                }
            }
        } else {
            v46 = v14 + 1;
            if (v12 < v46) {
                uint64_t v47;
                v7 = runtime_growslice(&g_64d980, v7, &rbx=v47, &rcx=v12) /* arguments inferred */;
                v46 = v47 + 1;
                v8 = *(uint64_t*)v9;
                v14 = *(uint64_t*)v15;
                v10 = *(uint64_t*)v11;
                v13 = *(uint64_t*)v4;
            }
            uint64_t v48 = v7 + (v14 << 4);
            *(uint64_t*)(v48 + 8) = 0xc;
            if (g_bf69a0 != 0) {
                v7 = runtime_gcWriteBarrierDX(v7, &rbx=v12, &rcx=v13, &rsi=v10, &r8=v14, &r10=v8) /* arguments inferred */;
            } else {
                *(uint64_t*)v48 = (uint64_t)&g_699140;
                v14 = v46;
            }
        }
        v13 = v13 + 1;
    }
    return v7;
}
