struct s_b14460_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_b14460_2 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
struct s_b14460_3 {
    uint8_t pad_0[0x40];
    uint64_t field_40;
    uint64_t field_48;
};
struct s_b14460_4 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
};
// assumes: go_internal_amd64 at 33 calls with inferred arguments
uint64_t tx2_internal_server___Server__sendSkillQuery(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8, uint64_t r9) {
    extern uint32_t g_19d7cc0;
    extern uint64_t g_197e270;
    uint8_t v26;
    uint64_t v11, v27, v44, v47, v62, v69, v73, v88;
    uint64_t *v43;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdi;
    uint64_t v5 = rbx;
    uint64_t v6 = r9;
    uint64_t v7 = rsi;
    uint64_t v8 = rcx;
    uint64_t v9 = r8;
    uint64_t v10 = rax;
    while (true) {
        v11 = v1 - 0x2d0;
        if (v11 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v10;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v8;
        *(uint64_t*)(v1 + 0x20) = v4;
        *(uint32_t*)(v1 + 0x28) = v7;
        *(uint64_t*)(v1 + 0x30) = v9;
        *(uint64_t*)(v1 + 0x38) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v10 = *(uint64_t*)(unknown_rsp_b14bf0 + 8);
        v5 = *(uint64_t*)(unknown_rsp_b14bf0 + 0x10);
        v8 = *(uint64_t*)(unknown_rsp_b14bf0 + 0x18);
        v4 = *(uint64_t*)(unknown_rsp_b14bf0 + 0x20);
        v7 = *(uint32_t*)(unknown_rsp_b14bf0 + 0x28);
        v9 = *(uint64_t*)(unknown_rsp_b14bf0 + 0x30);
        v6 = *(uint64_t*)(unknown_rsp_b14bf0 + 0x38);
        v1 = unknown_rsp_b14bf0;
        v2 = unknown_r14_b14bf0;
        v3 = unknown_rbp_b14bf0;
    }
    uint64_t v12 = v1 - 8;
    *(uint64_t*)v12 = v3;
    uint64_t v13 = v1 + 0x20;
    *(uint64_t*)v13 = v4;
    uint64_t v14 = v1 + 0x10;
    *(uint64_t*)v14 = v5;
    uint64_t v15 = v1 + 0x38;
    *(uint64_t*)v15 = v6;
    uint64_t v16 = v1 - 0x30c;
    *(uint32_t*)v16 = v7;
    uint64_t v17 = v1 + 0x18;
    *(uint64_t*)v17 = v8;
    uint64_t v18 = v1 + 0x30;
    *(uint64_t*)v18 = v9;
    uint64_t v19 = v1 - 0x250;
    *(uint64_t*)v19 = v10;
    uint64_t v20 = *(uint64_t*)(v4 + 0x20);
    uint64_t v21 = *(uint64_t*)(v4 + 0x18);
    if (v20 != 0) {
        *(uint64_t*)v11 = v20;
        uint64_t v22 = v1 - 0x278;
        *(uint64_t*)v22 = v21;
        uint64_t v23 = v1 - 0x218;
        uint64_t v24 = v1 - 0x360;
        uint64_t v25 = g_197e270;
        *(uint64_t*)v24 = v12;
        sub_46562b(v10, v25, v8, v1 - 0x238, v7, v9, v6, v21) /* arguments inferred */;
        v12 = *(uint64_t*)v24;
        runtime_mapiterinit(&g_c58b20) /* arguments inferred */;
        while (true) {
            if (*(uint64_t*)v23 == 0) {
                v8 = *(uint64_t*)v17;
                v5 = *(uint64_t*)v14;
                v7 = *(uint32_t*)v16;
                v4 = *(uint64_t*)v13;
                v9 = *(uint64_t*)v18;
                v6 = *(uint64_t*)v15;
                v26 = 0;
                v27 = 0;
                break;
            }
            struct s_b14460_1 *v28 = (struct s_b14460_1 *)*(uint64_t*)(v1 - 0x210);
            uint64_t v29 = v28->field_8;
            uint64_t v30 = *(uint64_t*)(*(uint64_t*)v23);
            uint64_t v31 = v28->field_0;
            if (v29 == *(uint64_t*)v11) {
                uint64_t v32 = v1 - 0x300;
                *(uint64_t*)v32 = v30;
                if ((uint8_t)runtime_memequal(v31, *(uint64_t*)v22, v29) /* arguments inferred */ != 0) {
                    v8 = *(uint64_t*)v17;
                    v5 = *(uint64_t*)v14;
                    v7 = *(uint32_t*)v16;
                    v4 = *(uint64_t*)v13;
                    v9 = *(uint64_t*)v18;
                    v6 = *(uint64_t*)v15;
                    v27 = *(uint64_t*)v32;
                    v26 = 1;
                    break;
                }
            }
            runtime_mapiternext(v23) /* arguments inferred */;
        }
    } else {
        v26 = 0;
        v27 = 0;
    }
    if (v26 == 0) {
        if (v8 == 0 || (v27 = *(uint64_t*)(v8 + 0x2c8)) - 1 > 7) v27 = 0;
    }
    uint64_t v33 = v1 - 0x2f8;
    *(uint64_t*)v33 = v27;
    uint64_t v34;
    uint64_t v35 = tx2_internal_server_skillMasterQueryEntries(v8, v5, v8, v4, v7, v9, v6, v27, &rbx=v34) /* arguments inferred */;
    uint64_t v36 = v1 - 0x270;
    *(uint64_t*)v36 = v35;
    *(uint128_t*)(v1 - 0x248) = unknown_xmm15_b14620;
    uint64_t v37 = v1 - 0x238;
    *(uint128_t*)v37 = unknown_xmm15_b14620;
    *(uint128_t*)(v1 - 0x228) = unknown_xmm15_b14620;
    if ((int64_t)v34 <= 8) {
        uint64_t v38 = v1 - 0x360;
        *(uint64_t*)v38 = v12;
        sub_4655eb(v35, &rbx=v34) /* arguments inferred */;
        v12 = *(uint64_t*)v38;
        *(uint64_t*)v37 = v1 - 0x118;
    }
    uint64_t v39 = v1 - 0x2c0;
    *(uint64_t*)v39 = v34;
    uint64_t v40 = runtime_makemap(&g_c58700) /* arguments inferred */;
    uint64_t v41 = v1 - 0x288;
    *(uint64_t*)v41 = v40;
    uint64_t v42 = *(uint64_t*)v39;
    if (v42 != 0) {
        v43 = *(uint64_t **)v36;
        v44 = 0;
        while (true) {
            uint64_t v45 = v43[1];
            uint64_t v46 = *v43;
            if ((int64_t)v46 <= 0) {
                v47 = v44;
            } else {
                uint64_t v48 = v1 - 0x298;
                *(uint64_t*)v48 = v44;
                uint64_t v49 = v1 - 0x258;
                *(uint64_t*)v49 = (uint64_t)v43;
                uint64_t v50 = v1 - 0x2a0;
                *(uint64_t*)v50 = v46;
                uint64_t v51 = v1 - 0x2a8;
                *(uint64_t*)v51 = v45;
                uint64_t v52;
                uint64_t v53;
                uint64_t v54;
                uint64_t v55 = runtime_makeslice(&g_c42360, 3, 3, v45, v43, v46, &rdi=v52, &rsi=v53, &r8=v54) /* arguments inferred */;
                uint64_t v56 = v1 - 0x260;
                *(uint64_t*)v56 = v55;
                if (*(uint64_t*)v51 < 3) *(uint64_t*)(v55 + *(uint64_t*)v51 * 8) = 0xa;
                struct s_b14460_2 *v57 = (struct s_b14460_2 *)runtime_mapassign_fast64(&g_c58700, *(uint64_t*)v41, *(uint64_t*)v50, /*?*/ v52, /*?*/ v53, /*?*/ v54) /* arguments inferred */;
                v57->field_8 = v57->field_10 = 3;
                if (g_19d7cc0 != 0) {
                    runtime_gcWriteBarrierDX(v57) /* arguments inferred */;
                } else {
                    v57->field_0 = *(uint64_t*)v56;
                }
                v40 = *(uint64_t*)v41;
                v47 = *(uint64_t*)v48;
                v42 = *(uint64_t*)v39;
                v43 = *(uint64_t **)v49;
            }
            v44 = v47 + 1;
            if ((int64_t)v42 <= (int64_t)v44) break;
            v43 = v43 + 2 /* 0x10 bytes */;
        }
    }
    uint64_t v58;
    uint64_t v59 = tx2_internal_protocol_PyPickleIntListMap(v40, &rbx=v58) /* arguments inferred */;
    uint64_t v60 = v1 - 0x268;
    *(uint64_t*)v60 = v59;
    uint64_t *v61 = *(uint64_t **)v17;
    v62 = (v61 == 0) ? 0 : v61[0x5a];
    uint64_t v63 = v1 - 0x2c8;
    *(uint64_t*)v63 = v62;
    uint64_t v64 = v1 - 0x2b8;
    *(uint64_t*)v64 = v58;
    uint64_t v65 = v1 - 0x2d8;
    *(uint64_t*)v65 = v58 + 7;
    uint64_t v66 = runtime_makeslice(&g_c42ea0, 0, v58 + 7) /* arguments inferred */;
    uint64_t v67 = *(uint64_t*)v65;
    if (v67 < 3) {
        uint64_t v68;
        v66 = runtime_growslice(&g_c42ea0, v66, 0, v67, 3, &rbx=v68, &rcx=v67) /* arguments inferred */;
        v69 = v68 + 3;
    } else {
        v69 = 3;
    }
    uint64_t v70 = v1 - 0x2e0;
    *(uint64_t*)v70 = v69;
    uint8_t v71 = *(uint64_t*)v33;
    *(uint8_t*)v66 = v71;
    *(uint8_t*)(v66 + 1) = v71;
    *(uint8_t*)(v66 + 2) = *(uint64_t*)v63;
    uint64_t v72 = *(uint64_t*)v64;
    if ((int64_t)v72 >= 0xff) {
        v73 = v69 + 4;
        if (v67 < v73) {
            uint64_t v74;
            v66 = runtime_growslice(&g_c42ea0, v66, v69, &rbx=v74, &rcx=v67) /* arguments inferred */;
            v73 = v74 + 4;
            v69 = *(uint64_t*)v70;
            v72 = *(uint64_t*)v64;
        }
        uint8_t *v75 = (uint8_t *)(v66 + v69);
        *v75 = 0xff;
        v75[1] = (uint64_t)((int64_t)v72 >> 16);
        v75[2] = (uint64_t)((int64_t)v72 >> 8);
        v75[3] = v72;
    } else {
        v73 = v69 + 1;
        if (v67 < v73) {
            uint64_t v76;
            v66 = runtime_growslice(&g_c42ea0, v66, v69, &rbx=v76, &rcx=v67) /* arguments inferred */;
            v73 = v76 + 1;
            v69 = *(uint64_t*)v70;
            v72 = *(uint64_t*)v64;
        }
        *(uint8_t*)(v66 + v69) = v72;
    }
    uint64_t v77 = v73 + v72;
    uint64_t v78 = v1 - 0x308;
    *(uint64_t*)v78 = v77;
    if (v67 < v77) {
        *(uint64_t*)v70 = v73;
        v66 = runtime_growslice(&g_c42ea0, v66, v73, &rcx=v67) /* arguments inferred */;
        v73 = *(uint64_t*)v70;
        v72 = *(uint64_t*)v64;
    }
    uint64_t v79 = v1 - 0x2b0;
    *(uint64_t*)v79 = v67;
    uint64_t v80 = v1 - 0x290;
    *(uint64_t*)v80 = v66;
    runtime_memmove(v66 + v73, *(uint64_t*)v60, v72) /* arguments inferred */;
    uint64_t v81 = tx2_internal_protocol_BuildEntityClientMethod(0xffffff80, *(uint32_t*)v16, *(uint64_t*)v80, *(uint64_t*)v78, *(uint64_t*)v79, 0, 0) /* arguments inferred */;
    uint64_t v82;
    uint64_t v83;
    uint64_t v84 = tx2_internal_server___Server__chanWrap(*(uint64_t*)v19, v81, &rbx=v82, &rcx=v83) /* arguments inferred */;
    uint64_t v85 = v1 - 0x280;
    *(uint64_t*)v85 = v84;
    uint64_t v86 = v1 - 0x2f0;
    *(uint64_t*)v86 = v82;
    uint64_t v87 = v1 - 0x2e8;
    *(uint64_t*)v87 = v83;
    v88 = (*(uint64_t*)v41 == 0) ? 0 : *(uint64_t*)(*(uint64_t*)v41);
    uint64_t v89 = v1 - 0x298;
    *(uint64_t*)v89 = v88;
    uint64_t v90 = v1 - 0x1b8;
    *(uint64_t*)(v1 - 0x360) = v12;
    sub_465614(v84) /* arguments inferred */;
    struct s_b14460_3 *v91 = (struct s_b14460_3 *)*(uint64_t*)v13;
    uint64_t v92 = runtime_convTstring(v91->field_40, v91->field_48, v91) /* arguments inferred */;
    *(uint64_t*)v90 = (uint64_t)&g_c42c20;
    *(uint64_t*)(v1 - 0x1b0) = v92;
    struct s_b14460_4 *v93 = (struct s_b14460_4 *)*(uint64_t*)v13;
    uint64_t v94 = runtime_convTstring(v93->field_8, v93->field_10, (uint64_t)&g_c42c20) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x1a8) = (uint64_t)&g_c42c20;
    *(uint64_t*)(v1 - 0x1a0) = v94;
    uint64_t v95 = runtime_convT64(*(uint64_t*)v33) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x198) = (uint64_t)&g_c42360;
    *(uint64_t*)(v1 - 0x190) = v95;
    uint64_t v96 = runtime_convT64(*(uint64_t*)v33) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x188) = (uint64_t)&g_c42360;
    *(uint64_t*)(v1 - 0x180) = v96;
    uint64_t v97 = runtime_convT64(*(uint64_t*)v63) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x178) = (uint64_t)&g_c42360;
    *(uint64_t*)(v1 - 0x170) = v97;
    uint64_t v98 = runtime_convT64(*(uint64_t*)v89) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x168) = (uint64_t)&g_c42360;
    *(uint64_t*)(v1 - 0x160) = v98;
    uint64_t v99 = runtime_convT64(*(uint64_t*)v64) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x158) = (uint64_t)&g_c42360;
    *(uint64_t*)(v1 - 0x150) = v99;
    uint64_t v100 = runtime_convT64(*(uint64_t*)v86) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x148) = (uint64_t)&g_c42360;
    *(uint64_t*)(v1 - 0x140) = v100;
    uint64_t v101 = runtime_convT32(*(uint32_t*)v16) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x138) = (uint64_t)&g_c423e0;
    *(uint64_t*)(v1 - 0x130) = v101;
    uint64_t v102 = runtime_convTstring(*(uint64_t*)v18, *(uint64_t*)v15, (uint64_t)&g_c423e0) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x128) = (uint64_t)&g_c42c20;
    *(uint64_t*)(v1 - 0x120) = v102;
    uint64_t v103 = fmt_Sprintf(&g_d3de19, 0x68, v90, 0xa, 0xa) /* arguments inferred */;
    return tx2_internal_server___Server__rawSend(*(uint64_t*)v19, *(uint64_t*)v85, *(uint64_t*)v86, *(uint64_t*)v87, *(uint64_t*)(*(uint64_t*)v14 + 0x28), v103) /* arguments inferred */;
}
