// assumes: go_internal_amd64 at 30 calls with inferred arguments
uint64_t main___Sup__emitStat(uint64_t *rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8, uint64_t r9, uint64_t r10, uint64_t r11) {
    extern uint32_t g_6c06f0;
    uint64_t v13, v22, v24, v41, v42, v43, v44, v45, v64, v65, v66;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdi;
    uint8_t v5 = rsi;
    uint64_t v6 = r8;
    uint64_t v7 = r9;
    uint64_t v8 = r10;
    uint64_t v9 = r11;
    uint64_t *v10 = rax;
    uint64_t v11 = rbx;
    uint64_t v12 = rcx;
    while (true) {
        v13 = v1 - 0x170;
        if (v13 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 0x20) = (uint64_t)v10;
        *(uint64_t*)(v1 + 0x28) = v11;
        *(uint64_t*)(v1 + 0x30) = v12;
        *(uint64_t*)(v1 + 0x38) = v4;
        *(uint8_t*)(v1 + 0x40) = v5;
        *(uint64_t*)(v1 + 0x48) = v6;
        *(uint64_t*)(v1 + 0x50) = v7;
        *(uint64_t*)(v1 + 0x58) = v8;
        *(uint64_t*)(v1 + 0x60) = v9;
        runtime_morestack_noctxt(/* unknown arguments */);
        v10 = *(uint64_t **)(unknown_rsp_5224a0 + 0x20);
        v11 = *(uint64_t*)(unknown_rsp_5224a0 + 0x28);
        v12 = *(uint64_t*)(unknown_rsp_5224a0 + 0x30);
        v4 = *(uint64_t*)(unknown_rsp_5224a0 + 0x38);
        v5 = *(uint8_t*)(unknown_rsp_5224a0 + 0x40);
        v6 = *(uint64_t*)(unknown_rsp_5224a0 + 0x48);
        v7 = *(uint64_t*)(unknown_rsp_5224a0 + 0x50);
        v8 = *(uint64_t*)(unknown_rsp_5224a0 + 0x58);
        v9 = *(uint64_t*)(unknown_rsp_5224a0 + 0x60);
        v1 = unknown_rsp_5224a0;
        v2 = unknown_r14_5224a0;
        v3 = unknown_rbp_5224a0;
    }
    uint64_t v14 = v1 - 8;
    *(uint64_t*)v14 = v3;
    *(uint64_t*)(v1 + 0x38) = v4;
    uint64_t v15 = v1 + 0x40;
    *(uint8_t*)v15 = v5;
    uint64_t v16 = v1 + 0x48;
    *(uint64_t*)v16 = v6;
    *(uint64_t*)(v1 + 0x50) = v7;
    uint64_t v17 = v1 + 0x58;
    *(uint64_t*)v17 = v8;
    *(uint64_t*)(v1 + 0x60) = v9;
    uint64_t *v18 = v10 + 0x26 /* 0x130 bytes */;
    uint64_t v19 = *v18;
    uint64_t *v20 = v10 + 0x27 /* 0x138 bytes */;
    uint64_t v21 = *v20;
    v22 = (!((v19 >> 63) & 1)) ? v21 : ((v19 << 1) >> 0x1f) + 0xdd7b17f80;
    uint64_t *v23 = v10 + 0x28 /* 0x140 bytes */;
    *(uint64_t*)(v1 - 0x148) = (uint64_t)v23;
    if (v22 != 0) {
        v24 = v19;
    } else {
        uint32_t v25 = v19 & 0x3fffffff;
        v24 = v25;
        if (v25 == 0) {
            *v18 = v11;
            *v20 = v12;
            if (g_6c06f0 != 0) {
                runtime_gcWriteBarrier(v4, v11, v12, v23, v21, v6, v24, v23, v9) /* arguments inferred */;
            } else {
                *v23 = v4;
            }
            return;
        }
    }
    uint64_t v26 = v1 + 0x20;
    *(uint64_t*)v26 = (uint64_t)v10;
    uint64_t v27 = v1 - 0x150;
    *(uint64_t*)v27 = v4;
    *(uint64_t*)v13 = v12;
    uint64_t v28 = v1 - 0x178;
    *(uint64_t*)v28 = v11;
    int64_t v29 = time_Time_Sub(v11, v12, v4, v19, v21, *v23, v24, v23, v9) /* arguments inferred */;
    uint64_t *v30 = *(uint64_t **)v26;
    if (v29 < (int64_t)(v30[9] * 0xf4240)) return v29;
    v30[0x26] = *(uint64_t*)v28;
    v30[0x27] = *(uint64_t*)v13;
    if (g_6c06f0 != 0) {
        v30 = (uint64_t *)runtime_gcWriteBarrierDX(v30) /* arguments inferred */;
    } else {
        v30[0x28] = *(uint64_t*)v27;
    }
    uint64_t v31 = v30[0x10];
    uint64_t v32 = v1 - 0x158;
    *(uint64_t*)v32 = v31;
    uint64_t v33 = v30[0x11];
    uint64_t v34 = v1 - 0x180;
    *(uint64_t*)v34 = v33;
    uint64_t v35 = 0;
    uint64_t v36 = 0;
    uint64_t v37 = 0;
    uint64_t v38 = 0;
    uint64_t v39 = 0;
    uint64_t v40 = 0;
    while (true) {
        v41 = v1 - 0x190;
        *(uint64_t*)v41 = v36;
        v42 = v1 - 0x198;
        *(uint64_t*)v42 = v35;
        v43 = v1 - 0x1a8;
        *(uint64_t*)v43 = v37;
        v44 = v1 - 0x1b0;
        *(uint64_t*)v44 = v39;
        v45 = v1 - 0x1a0;
        *(uint64_t*)v45 = v40;
        if ((int64_t)v38 >= (int64_t)v33) break;
        uint64_t v46 = v1 - 0x188;
        *(uint64_t*)v46 = v38;
        uint64_t v47 = *(uint64_t*)(v31 + v38 * 8);
        uint64_t v48 = v1 - 0x160;
        *(uint64_t*)v48 = v47;
        uint8_t v49 = main___svcState__running(v47, v39, v47, v35, v36, v37) /* arguments inferred */;
        v40 = v49 != 0 ? *(uint64_t*)v45 + 1 : *(uint64_t*)v45;
        int64_t v50 = *(uint64_t*)(*(uint64_t*)v48 + 0x20);
        if (v50 > 2) {
            if (v50 != 3) {
                if (v50 != 4) {
                    v36 = *(uint64_t*)v41;
                    v35 = *(uint64_t*)v42;
                    v37 = *(uint64_t*)v43;
                    v39 = *(uint64_t*)v44;
                } else {
                    v35 = *(uint64_t*)v42 + 1;
                    v36 = *(uint64_t*)v41;
                    v37 = *(uint64_t*)v43;
                    v39 = *(uint64_t*)v44;
                }
            } else {
                v37 = *(uint64_t*)v43 + 1;
                v36 = *(uint64_t*)v41;
                v35 = *(uint64_t*)v42;
                v39 = *(uint64_t*)v44;
            }
        } else if (v50 != 0) {
            if (v50 != 2) {
                v36 = *(uint64_t*)v41;
                v35 = *(uint64_t*)v42;
                v37 = *(uint64_t*)v43;
                v39 = *(uint64_t*)v44;
            } else {
                v39 = *(uint64_t*)v44 + 1;
                v36 = *(uint64_t*)v41;
                v35 = *(uint64_t*)v42;
                v37 = *(uint64_t*)v43;
            }
        } else {
            v36 = *(uint64_t*)v41 + 1;
            v35 = *(uint64_t*)v42;
            v37 = *(uint64_t*)v43;
            v39 = *(uint64_t*)v44;
        }
        v38 = *(uint64_t*)v46 + 1;
        v30 = *(uint64_t **)v26;
        v31 = *(uint64_t*)v32;
        v33 = *(uint64_t*)v34;
    }
    uint64_t v51 = v30[0x11];
    *(uint64_t*)v34 = v51;
    if (v40 == v51 && v39 == v51) {
        uint64_t *v52 = v30 + 0x29 /* 0x148 bytes */;
        if (*(uint8_t*)v52 == 0) return v38;
        *(uint8_t*)v52 = 0;
        uint64_t v53 = v1 - 0x108;
        *(uint64_t*)(v1 - 0x200) = v14;
        sub_462810(v38, v39, v40, v1 - 0x138, v36, v37) /* arguments inferred */;
        uint64_t v54 = runtime_convT64(v40) /* arguments inferred */;
        *(uint64_t*)v53 = (uint64_t)&g_53ae00;
        *(uint64_t*)(v1 - 0x100) = v54;
        uint64_t v55 = runtime_convT64(*(uint64_t*)v34) /* arguments inferred */;
        *(uint64_t*)(v1 - 0xf8) = (uint64_t)&g_53ae00;
        *(uint64_t*)(v1 - 0xf0) = v55;
        uint64_t v56 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v26 + 0x118)) /* arguments inferred */;
        *(uint64_t*)(v1 - 0xe8) = (uint64_t)&g_53ae00;
        *(uint64_t*)(v1 - 0xe0) = v56;
        uint64_t v57 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v26 + 0x120)) /* arguments inferred */;
        *(uint64_t*)(v1 - 0xd8) = (uint64_t)&g_53ae00;
        *(uint64_t*)(v1 - 0xd0) = v57;
        uint64_t v58 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v26 + 0x128)) /* arguments inferred */;
        *(uint64_t*)(v1 - 0xc8) = (uint64_t)&g_53ae00;
        *(uint64_t*)(v1 - 0xc0) = v58;
        uint64_t v59 = fmt_Sprintf(&g_5708d4, 0x93, v53, 5, 5) /* arguments inferred */;
        return tx2_internal_logg___Logger__Info(*(uint64_t*)(*(uint64_t*)v26 + 0x78), v59) /* arguments inferred */;
    }
    *(uint8_t*)(v30 + 0x29 /* 0x148 bytes */) = 1;
    uint64_t v60 = *(uint64_t*)v15;
    uint64_t v61 = v1 - 0x130;
    *(uint64_t*)v61 = v60;
    uint64_t v62 = v1 - 0x128;
    *(uint128_t*)v62 = *(uint128_t*)v16;
    uint64_t v63 = v1 - 0x118;
    *(uint128_t*)v63 = *(uint128_t*)v17;
    if (*(uint8_t*)v61 == 0) {
        v64 = runtime_concatstring3(0, &g_568c60, 0x18, *(uint64_t*)v62, *(uint64_t*)(v1 - 0x120), &g_56c261, 0x23, v51, v60, &rbx=v65) /* arguments inferred */;
    } else {
        v66 = (*(uint64_t*)v63 == 0) ? 0 : *(uint64_t*)(*(uint64_t*)v63);
        uint64_t v67 = v1 - 0x140;
        *(uint128_t*)v67 = unknown_xmm15_521e42;
        uint64_t v68;
        uint64_t v69;
        uint64_t v70;
        uint64_t v71;
        uint64_t v72 = runtime_convT64(v66, v39, v40, v35, v36, v37, v66, v51, v60, &r8=v68, &r9=v69, &r10=v70, &r11=v71) /* arguments inferred */;
        *(uint64_t*)v67 = (uint64_t)&g_53ae00;
        *(uint64_t*)(v1 - 0x138) = v72;
        v64 = fmt_Sprintf(&g_56b04b, 0x1f, v67, 1, 1, /*?*/ v68, /*?*/ v69, /*?*/ v70, /*?*/ v71, &rbx=v65) /* arguments inferred */;
    }
    uint64_t v73 = v1 - 0x1b8;
    *(uint64_t*)v73 = v65;
    uint64_t v74 = v1 - 0x168;
    *(uint64_t*)v74 = v64;
    uint64_t v75 = v1 - 0xb8;
    *(uint64_t*)(v1 - 0x200) = v14;
    sub_4627ef(v64) /* arguments inferred */;
    uint64_t v76 = runtime_convT64(*(uint64_t*)v45) /* arguments inferred */;
    *(uint64_t*)v75 = (uint64_t)&g_53ae00;
    *(uint64_t*)(v1 - 0xb0) = v76;
    uint64_t v77 = runtime_convT64(*(uint64_t*)v34) /* arguments inferred */;
    *(uint64_t*)(v1 - 0xa8) = (uint64_t)&g_53ae00;
    *(uint64_t*)(v1 - 0xa0) = v77;
    uint64_t v78 = runtime_convT64(*(uint64_t*)v44) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x98) = (uint64_t)&g_53ae00;
    *(uint64_t*)(v1 - 0x90) = v78;
    uint64_t v79 = runtime_convT64(*(uint64_t*)v43) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x88) = (uint64_t)&g_53ae00;
    *(uint64_t*)(v1 - 0x80) = v79;
    uint64_t v80 = runtime_convT64(*(uint64_t*)v42) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x78) = (uint64_t)&g_53ae00;
    *(uint64_t*)(v1 - 0x70) = v80;
    uint64_t v81 = runtime_convT64(*(uint64_t*)v41) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x68) = (uint64_t)&g_53ae00;
    *(uint64_t*)(v1 - 0x60) = v81;
    uint64_t v82 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v26 + 0x118)) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x58) = (uint64_t)&g_53ae00;
    *(uint64_t*)(v1 - 0x50) = v82;
    uint64_t v83 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v26 + 0x120)) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x48) = (uint64_t)&g_53ae00;
    *(uint64_t*)(v1 - 0x40) = v83;
    uint64_t v84 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v26 + 0x128)) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x38) = (uint64_t)&g_53ae00;
    *(uint64_t*)(v1 - 0x30) = v84;
    uint64_t v85 = runtime_convTstring(*(uint64_t*)v74, *(uint64_t*)v73, (uint64_t)&g_53ae00) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x28) = (uint64_t)&g_53b540;
    *(uint64_t*)(v1 - 0x20) = v85;
    uint64_t v86 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v26 + 0x150)) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x18) = (uint64_t)&g_53ae00;
    *(uint64_t*)(v1 - 0x10) = v86;
    uint64_t v87 = fmt_Sprintf(&g_5707cc, 0x7f, v75, 0xb, 0xb) /* arguments inferred */;
    return tx2_internal_logg___Logger__Info(*(uint64_t*)(*(uint64_t*)v26 + 0x78), v87) /* arguments inferred */;
}
