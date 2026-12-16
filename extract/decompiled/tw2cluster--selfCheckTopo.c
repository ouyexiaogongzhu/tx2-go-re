struct s_51cda0_1 {
    uint64_t field_0;
    uint8_t pad_8[0x38];
    uint64_t field_40;
    uint64_t field_48;
};
// assumes: go_internal_amd64 at 22 calls with inferred arguments
uint64_t main_selfCheckTopo(uint64_t rax) {
    extern uint32_t g_6c06f0;
    uint64_t v6, v17, v23, v24, v25, v26, v28, v29, v30, v34, v50, v51, v52, v66, v67, v68;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint128_t v5 = xmm15;
    while (true) {
        v6 = v1 - 0x328;
        if (v6 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_51d36c + 8);
        v1 = unknown_rsp_51d36c;
        v2 = unknown_r14_51d36c;
        v3 = unknown_rbp_51d36c;
        v5 = unknown_xmm15_51d36c;
    }
    uint64_t v7 = v1 - 8;
    *(uint64_t*)v7 = v3;
    uint64_t v8 = v1 + 8;
    *(uint64_t*)v8 = v4;
    uint64_t v9 = v1 - 0x2c8;
    *(uint128_t*)v9 = v5;
    uint64_t v10 = v1 - 0x2b8;
    *(uint128_t*)v10 = v5;
    *(uint128_t*)(v1 - 0x2a8) = v5;
    uint64_t v11 = v1 - 0x3b8;
    *(uint64_t*)v11 = v7;
    uint64_t v12 = sub_4627e2(v4) /* arguments inferred */;
    uint64_t v13 = *(uint64_t*)v11;
    *(uint64_t*)v10 = v1 - 0xd8;
    *(uint32_t*)(v1 - 0x2bc) = runtime_fastrand(v12) /* arguments inferred */;
    struct s_51cda0_1 *v14 = (struct s_51cda0_1 *)*(uint64_t*)v8;
    uint64_t v15 = v14->field_48;
    uint64_t v16 = v14->field_40;
    if (v15 != 0) {
        *(uint64_t*)v6 = v15;
        v17 = 0;
        while (true) {
            uint64_t v18 = v1 - 0x330;
            *(uint64_t*)v18 = v17;
            uint64_t v19 = v1 - 0x300;
            *(uint64_t*)v19 = v16;
            *(uint64_t*)v11 = v13;
            sub_462b18(v14, v17) /* arguments inferred */;
            v13 = *(uint64_t*)v11;
            uint64_t v20 = v1 - 0x338;
            *(uint64_t*)v20 = *(uint64_t*)(v1 - 0x198);
            v14 = (struct s_51cda0_1 *)runtime_mapassign_faststr(&g_541be0, v9, *(uint64_t*)(v1 - 0x190), *(uint64_t*)(v1 - 0x188)) /* arguments inferred */;
            v14->field_0 = *(uint64_t*)v20;
            v17 = *(uint64_t*)v18 + 1;
            if ((int64_t)*(uint64_t*)v6 <= (int64_t)v17) break;
            v16 = *(uint64_t*)v19 + 0xc0;
        }
        v14 = (struct s_51cda0_1 *)*(uint64_t*)v8;
    }
    uint64_t v21 = v14->field_48;
    uint64_t v22 = v14->field_40;
    if (v21 == 0) {
        v23 = 0;
        v24 = 0;
    } else {
        *(uint64_t*)v6 = v21;
        v25 = 0;
        v26 = 0;
        v24 = 0;
        while (true) {
            uint64_t v27 = v1 - 0x258;
            *(uint64_t*)v11 = v13;
            v28 = sub_462b18(v25, &rbx=v23) /* arguments inferred */;
            v13 = *(uint64_t*)v11;
            v29 = *(uint64_t*)(v1 - 0x1c0);
            v30 = *(uint64_t*)(v1 - 0x1c8);
            if (v29 != 0) {
                uint64_t v31 = v1 - 0x330;
                *(uint64_t*)v31 = v28;
                uint64_t v32 = v1 - 0x300;
                *(uint64_t*)v32 = v22;
                uint64_t v33 = v1 - 0x338;
                *(uint64_t*)v33 = v29;
                v34 = 0;
                while (true) {
                    uint64_t v35 = v1 - 0x340;
                    *(uint64_t*)v35 = v34;
                    uint64_t v36 = v1 - 0x308;
                    *(uint64_t*)v36 = v30;
                    uint64_t v37 = v1 - 0x358;
                    *(uint64_t*)v37 = v23;
                    uint64_t v38 = v1 - 0x350;
                    *(uint64_t*)v38 = v26;
                    uint64_t v39 = v1 - 0x318;
                    *(uint64_t*)v39 = v24;
                    uint64_t v40 = *(uint64_t*)v30;
                    uint64_t v41 = v1 - 0x320;
                    *(uint64_t*)v41 = v40;
                    uint64_t v42 = *(uint64_t*)(v30 + 8);
                    uint64_t v43 = v1 - 0x368;
                    *(uint64_t*)v43 = v42;
                    uint8_t v45;
                    uint64_t v44 = runtime_mapaccess2_faststr(&g_541be0, v9, v40, v42, v34, v22, v24, v29, v30, &rbx=v45) /* arguments inferred */;
                    if (v45 == 0) {
                        uint64_t v46 = v1 - 0x2e8;
                        *(uint128_t*)v46 = unknown_xmm15_51d08b;
                        uint64_t v47 = v1 - 0x2d8;
                        *(uint128_t*)v47 = unknown_xmm15_51d08b;
                        uint64_t v48 = runtime_convTstring(*(uint64_t*)(v1 - 0x250), *(uint64_t*)(v1 - 0x248)) /* arguments inferred */;
                        *(uint64_t*)v46 = (uint64_t)&g_53b540;
                        *(uint64_t*)(v1 - 0x2e0) = v48;
                        uint64_t v49 = runtime_convTstring(*(uint64_t*)v41, *(uint64_t*)v43, (uint64_t)&g_53b540) /* arguments inferred */;
                        *(uint64_t*)v47 = (uint64_t)&g_53b540;
                        *(uint64_t*)(v1 - 0x2d0) = v49;
                        v50 = fmt_Sprintf(&g_56de40, 0x2d, v46, 2, 2, &rbx=v51) /* arguments inferred */;
                        v52 = *(uint64_t*)v37;
                        v23 = v52 + 1;
                        v26 = *(uint64_t*)v38;
                        if (v26 < v23) {
                            uint64_t v53 = v1 - 0x310;
                            *(uint64_t*)v53 = v50;
                            uint64_t v54 = v1 - 0x348;
                            *(uint64_t*)v54 = v51;
                            uint64_t v55;
                            v24 = runtime_growslice(&g_53b540, *(uint64_t*)v39, v52, v26, v23, &rbx=v55, &rcx=v26) /* arguments inferred */;
                            v23 = v55 + 1;
                            v51 = *(uint64_t*)v54;
                            v50 = *(uint64_t*)v53;
                            v52 = *(uint64_t*)v37;
                        } else {
                            v24 = *(uint64_t*)v39;
                        }
                        uint64_t v56 = v24 + (v52 << 4);
                        *(uint64_t*)(v56 + 8) = v51;
                        if (g_6c06f0 != 0) {
                            runtime_gcWriteBarrier(v50) /* arguments inferred */;
                        } else {
                            *(uint64_t*)v56 = v50;
                        }
                    } else if ((int64_t)*(uint64_t*)v27 < (int64_t)*(uint64_t*)v44) {
                        uint64_t v57 = v1 - 0x360;
                        *(uint64_t*)v57 = *(uint64_t*)v44;
                        uint64_t v58 = v1 - 0x298;
                        *(uint128_t*)v58 = unknown_xmm15_51d08b;
                        uint64_t v59 = v1 - 0x288;
                        *(uint128_t*)v59 = unknown_xmm15_51d08b;
                        uint64_t v60 = v1 - 0x278;
                        *(uint128_t*)v60 = unknown_xmm15_51d08b;
                        uint64_t v61 = v1 - 0x268;
                        *(uint128_t*)v61 = unknown_xmm15_51d08b;
                        uint64_t v62 = runtime_convTstring(*(uint64_t*)(v1 - 0x250), *(uint64_t*)(v1 - 0x248)) /* arguments inferred */;
                        *(uint64_t*)v58 = (uint64_t)&g_53b540;
                        *(uint64_t*)(v1 - 0x290) = v62;
                        uint64_t v63 = runtime_convT64(*(uint64_t*)v27) /* arguments inferred */;
                        *(uint64_t*)v59 = (uint64_t)&g_53ae00;
                        *(uint64_t*)(v1 - 0x280) = v63;
                        uint64_t v64 = runtime_convTstring(*(uint64_t*)v41, *(uint64_t*)v43, (uint64_t)&g_53ae00) /* arguments inferred */;
                        *(uint64_t*)v60 = (uint64_t)&g_53b540;
                        *(uint64_t*)(v1 - 0x270) = v64;
                        uint64_t v65 = runtime_convT64(*(uint64_t*)v57) /* arguments inferred */;
                        *(uint64_t*)v61 = (uint64_t)&g_53ae00;
                        *(uint64_t*)(v1 - 0x260) = v65;
                        v66 = fmt_Sprintf(&g_56e3c4, 0x2f, v58, 4, 4, &rbx=v67) /* arguments inferred */;
                        v68 = *(uint64_t*)v37;
                        v23 = v68 + 1;
                        v26 = *(uint64_t*)v38;
                        if (v26 < v23) {
                            uint64_t v69 = v1 - 0x310;
                            *(uint64_t*)v69 = v66;
                            uint64_t v70 = v1 - 0x348;
                            *(uint64_t*)v70 = v67;
                            uint64_t v71;
                            v24 = runtime_growslice(&g_53b540, *(uint64_t*)v39, v68, v26, v23, &rbx=v71, &rcx=v26) /* arguments inferred */;
                            v23 = v71 + 1;
                            v67 = *(uint64_t*)v70;
                            v66 = *(uint64_t*)v69;
                            v68 = *(uint64_t*)v37;
                        } else {
                            v24 = *(uint64_t*)v39;
                        }
                        uint64_t v72 = v24 + (v68 << 4);
                        *(uint64_t*)(v72 + 8) = v67;
                        if (g_6c06f0 != 0) {
                            runtime_gcWriteBarrier(v66) /* arguments inferred */;
                        } else {
                            *(uint64_t*)v72 = v66;
                        }
                    } else {
                        v23 = *(uint64_t*)v37;
                        v26 = *(uint64_t*)v38;
                        v24 = *(uint64_t*)v39;
                    }
                    v22 = *(uint64_t*)v35 + 1;
                    if ((int64_t)*(uint64_t*)v33 <= (int64_t)v22) break;
                    v29 = *(uint64_t*)v36;
                    v30 = v29 + 0x10;
                    v34 = v22;
                }
                v28 = *(uint64_t*)v31;
                v22 = *(uint64_t*)v32;
                v21 = *(uint64_t*)v6;
            }
            v25 = v28 + 1;
            if ((int64_t)v21 <= (int64_t)v25) break;
            v22 = v22 + 0xc0;
        }
    }
    if (v23 == 0) return 0;
    uint64_t v73 = strings_Join(v24) /* arguments inferred */;
    uint64_t v74 = v1 - 0x2f8;
    *(uint128_t*)v74 = unknown_xmm15_51cf30;
    uint64_t v75 = runtime_convTstring(v73) /* arguments inferred */;
    *(uint64_t*)v74 = (uint64_t)&g_53b540;
    *(uint64_t*)(v1 - 0x2f0) = v75;
    return fmt_Errorf(&g_56be8e, 0x22, v74, 1, 1) /* arguments inferred */;
}
