struct s_7a7160_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_7a7160_2 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 26 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main___app__charSlot(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi) {
    extern uint32_t g_193bc50;
    extern uint64_t g_18dae18;
    extern uint64_t *g_18dae10;
    uint64_t v9, v27, v28, v31;
    uint64_t *v30;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rdi;
    uint8_t v6 = rsi;
    uint64_t v7 = rcx;
    uint64_t v8 = rbx;
    while (true) {
        v9 = v1 - 0x1b8;
        if (v9 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v8;
        *(uint64_t*)(v1 + 0x18) = v7;
        *(uint64_t*)(v1 + 0x20) = v5;
        *(uint8_t*)(v1 + 0x28) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_7a78e3 + 8);
        v8 = *(uint64_t*)(unknown_rsp_7a78e3 + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_7a78e3 + 0x18);
        v5 = *(uint64_t*)(unknown_rsp_7a78e3 + 0x20);
        v6 = *(uint8_t*)(unknown_rsp_7a78e3 + 0x28);
        v1 = unknown_rsp_7a78e3;
        v2 = unknown_r14_7a78e3;
        v3 = unknown_rbp_7a78e3;
    }
    uint64_t v10 = v1 - 8;
    *(uint64_t*)v10 = v3;
    uint64_t v11 = v1 + 8;
    *(uint64_t*)v11 = v4;
    uint64_t v12 = v1 + 0x20;
    *(uint64_t*)v12 = v5;
    uint8_t v13 = v6;
    uint64_t v14 = v1 + 0x28;
    *(uint8_t*)v14 = v13;
    uint64_t v15 = v1 + 0x18;
    *(uint64_t*)v15 = v7;
    uint64_t v16 = v1 + 0x10;
    *(uint64_t*)v16 = v8;
    if (v13 == 0) {
        uint64_t v17 = v8 + 0x94;
        uint64_t v18 = v1 - 0x1e0;
        uint64_t v19 = *(uint64_t*)(v4 + 0x30);
        *(uint64_t*)v18 = v17;
        uint64_t v20 = v7 + 0x32;
        uint64_t v21 = v1 - 0x1e8;
        *(uint64_t*)v21 = v20;
        main___canvas__inkWash(v19, v8, v7, v17, v20, 0xece6d8) /* arguments inferred */;
        main___canvas__inkWash(*(uint64_t*)(*(uint64_t*)v11 + 0x30), *(uint64_t*)v16, *(uint64_t*)v15, *(uint64_t*)v18, *(uint64_t*)v21, 0x3a4038) /* arguments inferred */;
        main___canvas__inkFrame(*(uint64_t*)(*(uint64_t*)v11 + 0x30), *(uint64_t*)v16 - 2, *(uint64_t*)v15 - 2, 0x98, 0x36, 0x1d2127, *(uint64_t*)v16, *(uint64_t*)v15) /* arguments inferred */;
    } else {
        main___canvas__inkWashGradH(*(uint64_t*)(v4 + 0x30), v8, v7, v8 + 0x94, v7 + 0x32, 0xe0b03c, 0xc25c18) /* arguments inferred */;
        main___canvas__inkFrame(*(uint64_t*)(*(uint64_t*)v11 + 0x30), *(uint64_t*)v16 - 2, *(uint64_t*)v15 - 2, 0x98, 0x36, 0x3a2a12) /* arguments inferred */;
        main___canvas__inkFrameFit(*(uint64_t*)(*(uint64_t*)v11 + 0x30), *(uint64_t*)v16, *(uint64_t*)v15, 0x94, 0x32, 0xffe6a8, 0xe08a30) /* arguments inferred */;
    }
    uint128_t *v22 = *(uint128_t **)v12;
    uint64_t v23 = v1 - 0x1c0;
    *(uint128_t*)v23 = *v22;
    uint64_t v24 = v1 - 0x1b0;
    *(uint128_t*)v24 = v22[1];
    *(uint128_t*)(v1 - 0x1a0) = v22[2];
    uint64_t v25 = *(uint64_t*)(v1 - 0x1a8);
    if (v25 == 0) {
        uint64_t *v26 = *(uint64_t **)(*(uint64_t*)v11);
        v25 = *(uint64_t*)runtime_mapaccess1_faststr(&g_7cd660, v26[0x41], *(uint64_t*)v23, *(uint64_t*)v9, v26, v25) /* arguments inferred */;
        v22 = *(uint128_t **)v12;
    }
    if (v25 == 9) {
        v27 = 6;
        v28 = (uint64_t)&g_7fc68a;
    } else {
        uint64_t v29 = g_18dae18;
        v30 = g_18dae10;
        if (v29 == 0) {
            if ((int64_t)*(uint64_t*)v24 >= 0xa) {
                v27 = 0xc;
                v28 = (uint64_t)&g_7ffcfc;
            } else {
                v27 = 6;
                v28 = (uint64_t)&g_7fc68a;
            }
        } else {
            v31 = 0;
            while (true) {
                uint64_t v32 = v1 - 0x70;
                *(uint64_t*)v32 = *v30;
                uint64_t v33 = v1 - 0x68;
                uint64_t v34 = v1 - 0x248;
                *(uint64_t*)v34 = v10;
                uint64_t v35 = sub_462e4c(v31) /* arguments inferred */;
                v10 = *(uint64_t*)v34;
                if (*(uint64_t*)v32 == v25) {
                    v28 = *(uint64_t*)v33;
                    v27 = *(uint64_t*)(v1 - 0x60);
                    break;
                }
                v31 = v35 + 1;
                if ((int64_t)v29 <= (int64_t)v31) {
                    if ((int64_t)*(uint64_t*)v24 >= 0xa) {
                        v27 = 0xc;
                        v28 = (uint64_t)&g_7ffcfc;
                    } else {
                        v27 = 6;
                        v28 = (uint64_t)&g_7fc68a;
                    }
                    break;
                }
                v30 = v30 + 0xd /* 0x68 bytes */;
            }
        }
    }
    uint64_t v36 = v1 - 0x1f8;
    *(uint64_t*)v36 = v27;
    uint64_t v37 = v1 - 0x1d8;
    *(uint64_t*)v37 = v28;
    uint64_t v38 = strconv_FormatInt(*(uint64_t*)(v22 + 1 /* 0x10 bytes */), 0xa, v28) /* arguments inferred */;
    uint64_t v39 = v1 - 0xc0;
    uint64_t v40 = v1 - 0x248;
    *(uint64_t*)v40 = v10;
    uint64_t v41 = sub_462e5a(v38) /* arguments inferred */;
    struct s_7a7160_1 *v42 = (struct s_7a7160_1 *)*(uint64_t*)v12;
    uint64_t v43 = v42->field_8;
    *(uint64_t*)v39 = v42->field_0;
    *(uint64_t*)(v1 - 0xb8) = v43;
    uint64_t v44 = *(uint64_t*)v16 + 0xf;
    *(uint64_t*)(v1 - 0xb0) = v44;
    uint64_t v45 = *(uint64_t*)v15;
    *(uint64_t*)(v1 - 0xa8) = v45 + 3;
    uint64_t v46 = v1 - 0x1f0;
    *(uint64_t*)v46 = *(uint8_t*)v14;
    *(uint32_t*)(v1 - 0x98) = (uint32_t)(*(uint8_t*)v14 != 0 ? 0x241708 : 0x1d2127);
    uint64_t v47 = v1 - 0x110;
    *(uint64_t*)v40 = *(uint64_t*)v40;
    uint64_t v48 = sub_462e5a(v41) /* arguments inferred */;
    *(uint64_t*)v47 = *(uint64_t*)v37;
    *(uint64_t*)(v1 - 0x108) = *(uint64_t*)v36;
    *(uint64_t*)(v1 - 0x100) = v44;
    uint64_t v49 = v1 - 0x1e0;
    *(uint64_t*)v49 = v45 + 0x1a;
    *(uint64_t*)(v1 - 0xf8) = v45 + 0x1a;
    uint64_t v50 = v1 - 0x160;
    *(uint64_t*)v40 = *(uint64_t*)v40;
    uint64_t v51 = sub_462e5a(v48) /* arguments inferred */;
    uint64_t v52 = *(uint64_t*)v40;
    uint64_t v54;
    uint64_t v53 = runtime_concatstring2(0, v51, &rbx=v54) /* arguments inferred */;
    *(uint64_t*)v50 = v53;
    *(uint64_t*)(v1 - 0x158) = v54;
    uint64_t v55 = *(uint64_t*)v16;
    *(uint64_t*)(v1 - 0x150) = v55 + 0x78;
    *(uint64_t*)(v1 - 0x148) = *(uint64_t*)v49;
    *(uint32_t*)(v1 - 0x138) = (uint32_t)(*(uint64_t*)v46 != 0 ? 0x3a2206 : 0x7a5312);
    uint64_t *v56 = *(uint64_t **)v11;
    uint64_t v57 = v56[0x16];
    uint64_t v58 = v56[0x15];
    uint64_t v59 = v56[0x17];
    uint64_t v60 = v57 + 3;
    if (v59 < v60) {
        uint64_t v61;
        v53 = runtime_growslice(&g_7ef1e0, v58, v57, v59, v60, v60, &rbx=v57, &rcx=v61) /* arguments inferred */;
        v56 = *(uint64_t **)v11;
        v56[0x17] = v61;
        if (g_193bc50 != 0) {
            runtime_gcWriteBarrier(v53) /* arguments inferred */;
        } else {
            v56[0x15] = v53;
        }
        v55 = *(uint64_t*)v16;
        v58 = v53;
    }
    v56[0x16] = v57 + 3;
    uint64_t v62 = v58 + ((v57 + v57 * 4) << 4);
    if (g_193bc50 != 0) {
        uint64_t v63 = v1 - 0x1c8;
        *(uint64_t*)v63 = v62 + 0x50;
        uint64_t v64 = v1 - 0x1d0;
        *(uint64_t*)v64 = v62 + 0xa0;
        runtime_typedmemmove(&g_7ef1e0, v62, v39, v62) /* arguments inferred */;
        runtime_typedmemmove(&g_7ef1e0, *(uint64_t*)v63, v47) /* arguments inferred */;
        runtime_typedmemmove(&g_7ef1e0, *(uint64_t*)v64, v50) /* arguments inferred */;
    } else {
        *(uint64_t*)v40 = v52;
        uint64_t v65 = sub_462e5a(v53, v58, v55, v62, v39, v62 + 0xa0, v62 + 0x50) /* arguments inferred */;
        *(uint64_t*)v40 = *(uint64_t*)v40;
        uint64_t v66 = sub_462e5a(v65) /* arguments inferred */;
        *(uint64_t*)v40 = *(uint64_t*)v40;
        sub_462e5a(v66) /* arguments inferred */;
    }
    uint64_t v67 = v1 - 0x190;
    *(uint128_t*)v67 = unknown_xmm15_7a768a;
    uint64_t v68 = v1 - 0x180;
    *(uint128_t*)v68 = unknown_xmm15_7a768a;
    uint64_t v69 = v1 - 0x170;
    *(uint64_t*)v69 = 0x94;
    *(uint64_t*)(v1 - 0x168) = 0x32;
    struct s_7a7160_2 *v70 = (struct s_7a7160_2 *)*(uint64_t*)v12;
    uint64_t v72;
    uint64_t v71 = runtime_concatstring2(0, &g_7fb96d, 5, v70->field_0, v70->field_8, &rbx=v72) /* arguments inferred */;
    *(uint64_t*)v67 = v71;
    *(uint64_t*)(v1 - 0x188) = v72;
    *(uint64_t*)v68 = *(uint64_t*)v16;
    *(uint64_t*)(v1 - 0x178) = *(uint64_t*)v15;
    uint64_t *v73 = *(uint64_t **)v11;
    uint64_t v74 = v73[0x13];
    uint64_t v75 = v73[0x12];
    uint64_t v76 = v73[0x14];
    uint64_t v77 = v74 + 1;
    if (v76 < v77) {
        uint64_t v78;
        v75 = runtime_growslice(&g_7e7a40, v75, v74, v76, v77, &rbx=v74, &rcx=v78) /* arguments inferred */;
        v73 = *(uint64_t **)v11;
        v73[0x14] = v78;
        if (g_193bc50 != 0) {
            runtime_gcWriteBarrier(v75) /* arguments inferred */;
        } else {
            v73[0x12] = v75;
        }
    }
    v73[0x13] = v74 + 1;
    uint64_t v79 = v75 + ((v74 + v74 * 2) << 4);
    if (g_193bc50 != 0) {
        runtime_typedmemmove(&g_7e7a40, v79, v67) /* arguments inferred */;
    } else {
        *(uint128_t*)v79 = *(uint128_t*)v67;
        *(uint128_t*)(v79 + 0x10) = *(uint128_t*)v68;
        *(uint128_t*)(v79 + 0x20) = *(uint128_t*)v69;
    }
}
