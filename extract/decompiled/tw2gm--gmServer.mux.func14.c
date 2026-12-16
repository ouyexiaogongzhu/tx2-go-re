struct s_8c26a0_1 {
    uint64_t field_0;
    uint8_t field_8;
};
struct s_8c26a0_2 {
    uint8_t pad_0[0x10];
    uint64_t field_10;
    uint64_t field_18;
};
struct s_8c26a0_3 {
    uint8_t pad_0[0x10];
    uint64_t field_10;
    uint64_t field_18;
};
// assumes: go_internal_amd64 at 53 calls with inferred arguments
uint64_t main___gmServer__mux_func14(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint32_t g_e0ff30;
    uint32_t v31;
    uint64_t v8, v38, v39, v40, v41, v63, v82;
    uint64_t *v37;
    uint64_t *v72;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    uint64_t v6 = rcx;
    uint64_t v7 = rdx;
    while (true) {
        v8 = v1 - 0x198;
        if (v8 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v6;
        runtime_morestack(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_8c3074 + 8);
        v4 = *(uint64_t*)(unknown_rsp_8c3074 + 0x10);
        v6 = *(uint64_t*)(unknown_rsp_8c3074 + 0x18);
        v1 = unknown_rsp_8c3074;
        v2 = unknown_r14_8c3074;
        v3 = unknown_rbp_8c3074;
        v7 = unknown_rdx_8c3074;
    }
    uint64_t v9 = v1 - 0x218;
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v10 = v1 + 0x10;
    *(uint64_t*)v10 = v4;
    uint64_t v11 = v1 + 8;
    *(uint64_t*)v11 = v5;
    uint64_t v12 = v1 - 0x158;
    *(uint64_t*)v12 = v6;
    uint64_t v13 = *(uint64_t*)(v7 + 0x18);
    uint64_t v14 = v1 - 0x1a0;
    *(uint64_t*)v14 = v13;
    uint64_t v15 = *(uint64_t*)(v7 + 0x10);
    uint64_t v16 = v1 - 0x190;
    *(uint64_t*)v16 = v15;
    uint64_t v17 = *(uint64_t*)(v7 + 0x20);
    *(uint64_t*)v8 = v17;
    uint64_t v18 = *(uint64_t*)(*(uint64_t*)(v7 + 8));
    uint64_t v19;
    uint64_t v21;
    uint8_t v22;
    uint64_t v20 = ((uint64_t (*)())v18)(v6, v4, v6, v15, v13, v17, v18, &rbx=v19, &rcx=v21, &rdi=v22) /* arguments inferred */;
    if (v22 == 0) {
        uint64_t v23 = fmt_Errorf(&g_95cd70, 0x15, 0, 0, 0) /* arguments inferred */;
        return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v16))(*(uint64_t*)v11, *(uint64_t*)v10, v23) /* arguments inferred */;
    }
    uint64_t v24 = v1 - 0x1c0;
    *(uint64_t*)v24 = v19;
    uint64_t v25 = v1 - 0x1b8;
    *(uint64_t*)v25 = v21;
    uint64_t v26 = v1 - 0x188;
    *(uint64_t*)v26 = v20;
    uint64_t v27 = runtime_newobject(&g_90eb00) /* arguments inferred */;
    uint64_t v28 = v1 - 0x148;
    *(uint64_t*)v28 = v27;
    encoding_json_Unmarshal(*(uint64_t*)v26, *(uint64_t*)v24, *(uint64_t*)v25, &g_8e5c00, v27) /* arguments inferred */;
    struct s_8c26a0_1 *v29 = (struct s_8c26a0_1 *)*(uint64_t*)v28;
    if (v29->field_8 == 0) {
        uint32_t *v30 = v29->field_0;
        v31 = (v30 == 0) ? 0 : *v30;
        uint64_t v32 = v1 - 0x110;
        *(uint128_t*)v32 = unknown_xmm15_8c275a;
        uint64_t v33 = v1 - 0x108;
        *(uint128_t*)v33 = unknown_xmm15_8c275a;
        uint64_t v34 = v1 - 0xf8;
        *(uint128_t*)v34 = unknown_xmm15_8c275a;
        struct s_8c26a0_2 *v35 = (struct s_8c26a0_2 *)*(uint64_t*)v14;
        int64_t v36 = v35->field_18;
        v37 = v35->field_10;
        if (v36 == 0) {
            v38 = v1 - 0x120;
            *(uint128_t*)v38 = unknown_xmm15_8c275a;
            v39 = runtime_convT32(v31) /* arguments inferred */;
            *(uint64_t*)v38 = (uint64_t)&g_8ec4c0;
            *(uint64_t*)(v1 - 0x118) = v39;
            v40 = fmt_Errorf(&g_96b918, 0x29, v38, 1, 1) /* arguments inferred */;
            *(uint128_t*)v32 = unknown_xmm15_8c2ee0;
            *(uint128_t*)v33 = unknown_xmm15_8c2ee0;
            *(uint128_t*)v34 = unknown_xmm15_8c2ee0;
        } else {
            v41 = 0;
            while (true) {
                uint64_t v42 = v1 - 0xe8;
                *(uint64_t*)v42 = *v37;
                uint64_t v43 = v1 - 0xe0;
                *(uint128_t*)v43 = *(uint128_t*)(v37 + 1 /* 8 bytes */);
                uint64_t v44 = v1 - 0xd0;
                *(uint128_t*)v44 = *(uint128_t*)(v37 + 3 /* 0x18 bytes */);
                if (*(uint32_t*)v42 == v31) {
                    *(uint64_t*)v32 = *(uint64_t*)v42;
                    *(uint128_t*)v33 = *(uint128_t*)v43;
                    *(uint128_t*)v34 = *(uint128_t*)v44;
                    v40 = 0;
                    break;
                }
                v41 = v41 + 1;
                if (v36 <= (int64_t)v41) {
                    v38 = v1 - 0x120;
                    *(uint128_t*)v38 = unknown_xmm15_8c275a;
                    v39 = runtime_convT32(v31) /* arguments inferred */;
                    *(uint64_t*)v38 = (uint64_t)&g_8ec4c0;
                    *(uint64_t*)(v1 - 0x118) = v39;
                    v40 = fmt_Errorf(&g_96b918, 0x29, v38, 1, 1) /* arguments inferred */;
                    *(uint128_t*)v32 = unknown_xmm15_8c2ee0;
                    *(uint128_t*)v33 = unknown_xmm15_8c2ee0;
                    *(uint128_t*)v34 = unknown_xmm15_8c2ee0;
                    break;
                }
                v37 = v37 + 5 /* 0x28 bytes */;
            }
        }
        uint64_t v45 = v1 - 0x98;
        *(uint64_t*)v45 = *(uint64_t*)v32;
        uint64_t v46 = v1 - 0x90;
        *(uint128_t*)v46 = *(uint128_t*)v33;
        uint64_t v47 = v1 - 0x80;
        *(uint128_t*)v47 = *(uint128_t*)v34;
        if (v40 == 0) {
            uint64_t v48 = *(uint64_t*)(*(uint64_t*)v8);
            *(uint64_t*)v9 = *(uint64_t*)v26;
            *(uint64_t*)(v1 - 0x210) = *(uint64_t*)v24;
            *(uint64_t*)(v1 - 0x208) = *(uint64_t*)v25;
            return ((uint64_t (*)())v48)(*(uint64_t*)v11, *(uint64_t*)v10, *(uint64_t*)v12, *(uint32_t*)v45, *(uint64_t*)v46, *(uint64_t*)(v1 - 0x88), *(uint64_t*)v47, *(uint64_t*)(v1 - 0x78), v48) /* arguments inferred */;
        }
        return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v16))(*(uint64_t*)v11, *(uint64_t*)v10, v40) /* arguments inferred */;
    }
    uint64_t v49 = runtime_newobject(&g_916920) /* arguments inferred */;
    uint64_t v50 = v1 - 0x140;
    *(uint64_t*)v50 = v49;
    uint64_t v51 = runtime_newobject(&g_8eba80) /* arguments inferred */;
    uint64_t v52 = v1 - 0x128;
    *(uint64_t*)v52 = v51;
    uint64_t v53 = runtime_newobject(&g_8eba80) /* arguments inferred */;
    uint64_t v54 = v1 - 0x130;
    *(uint64_t*)v54 = v53;
    uint64_t v55 = runtime_newobject(&g_8eba80) /* arguments inferred */;
    uint64_t v56 = v1 - 0x138;
    *(uint64_t*)v56 = v55;
    *(uint64_t*)(*(uint64_t*)v52) = 0;
    *(uint64_t*)(*(uint64_t*)v54) = 0;
    *(uint64_t*)v55 = 0;
    uint64_t v57 = runtime_newobject(&g_91f980) /* arguments inferred */;
    struct s_8c26a0_3 *v58 = (struct s_8c26a0_3 *)*(uint64_t*)v14;
    uint64_t v59 = v58->field_18;
    uint64_t v60 = v58->field_10;
    if (v59 != 0) {
        uint64_t v61 = v1 - 0x150;
        *(uint64_t*)v61 = v57;
        uint64_t v62 = v1 - 0x1a8;
        *(uint64_t*)v62 = v59;
        v63 = 0;
        while (true) {
            uint64_t v64 = v1 - 0x1b0;
            *(uint64_t*)v64 = v63;
            uint64_t v65 = v1 - 0x170;
            *(uint64_t*)v65 = v60;
            uint64_t v66 = *(uint64_t*)v60;
            uint64_t v67 = v1 - 0xc0;
            *(uint64_t*)v67 = v66;
            uint64_t v68 = v1 - 0xb8;
            *(uint128_t*)v68 = *(uint128_t*)(v60 + 8);
            uint64_t v69 = v1 - 0xa8;
            *(uint128_t*)v69 = *(uint128_t*)(v60 + 0x18);
            uint64_t v70;
            uint64_t v71;
            sync___WaitGroup__Add(v57, 1, v66, &rbx=v70, &rcx=v71) /* arguments inferred */;
            v72 = (uint64_t *)runtime_newobject(&g_935f20, /*?*/ v70, /*?*/ v71) /* arguments inferred */;
            *v72 = (uint64_t)main___gmServer__mux_func14_1 /* 0x8c3100 */;
            if (g_e0ff30 != 0) {
                uint64_t v73 = runtime_gcWriteBarrierDX(v72) /* arguments inferred */;
                v72 = (uint64_t *)runtime_gcWriteBarrierBX(v73, *(uint64_t*)v14) /* arguments inferred */;
            } else {
                v72[1] = *(uint64_t*)v61;
                v72[2] = *(uint64_t*)v14;
            }
            uint64_t v74 = v1 - 0x178;
            *(uint64_t*)v74 = (uint64_t)v72;
            v72[4] = *(uint64_t*)v24;
            v72[5] = *(uint64_t*)v25;
            if (g_e0ff30 != 0) {
                uint64_t v75 = runtime_gcWriteBarrierR9(v72) /* arguments inferred */;
                uint64_t v76 = runtime_gcWriteBarrierR9(v75) /* arguments inferred */;
                uint64_t v77 = runtime_gcWriteBarrierR9(v76) /* arguments inferred */;
                uint64_t v78 = runtime_gcWriteBarrierR9(v77) /* arguments inferred */;
                runtime_gcWriteBarrierR9(v78) /* arguments inferred */;
            } else {
                v72[3] = *(uint64_t*)v26;
                v72[6] = *(uint64_t*)v50;
                v72[7] = *(uint64_t*)v56;
                v72[8] = *(uint64_t*)v52;
                v72[9] = *(uint64_t*)v54;
            }
            uint64_t v79 = v1 - 0x70;
            *(uint64_t*)v79 = *(uint64_t*)v67;
            uint64_t v80 = v1 - 0x68;
            *(uint128_t*)v80 = *(uint128_t*)v68;
            uint64_t v81 = v1 - 0x58;
            *(uint128_t*)v81 = *(uint128_t*)v69;
            v82 = runtime_newobject(&g_919880) /* arguments inferred */;
            *(uint64_t*)v82 = (uint64_t)main___gmServer__mux_func14_2 /* 0x8c30a0 */;
            if (g_e0ff30 != 0) {
                v82 = runtime_gcWriteBarrierDX(v82) /* arguments inferred */;
            } else {
                *(uint64_t*)(v82 + 8) = *(uint64_t*)v74;
            }
            if (g_e0ff30 != 0) {
                uint64_t v83 = v1 - 0x180;
                *(uint64_t*)v83 = v82;
                runtime_typedmemmove(&g_91d4c0, v82 + 0x10, v79) /* arguments inferred */;
                v82 = *(uint64_t*)v83;
            } else {
                *(uint64_t*)(v82 + 0x10) = *(uint64_t*)v79;
                *(uint128_t*)(v82 + 0x18) = *(uint128_t*)v80;
                *(uint128_t*)(v82 + 0x28) = *(uint128_t*)v81;
            }
            runtime_newproc(v82) /* arguments inferred */;
            v63 = *(uint64_t*)v64 + 1;
            if ((int64_t)*(uint64_t*)v62 <= (int64_t)v63) break;
            v60 = *(uint64_t*)v65 + 0x28;
            v57 = *(uint64_t*)v61;
        }
        v57 = *(uint64_t*)v61;
    }
    uint64_t v84 = sync___WaitGroup__Wait(v57) /* arguments inferred */;
    uint64_t v85 = runtime_makemap_small(v84) /* arguments inferred */;
    uint64_t v86 = v1 - 0x160;
    *(uint64_t*)v86 = v85;
    uint64_t *v87 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, v85, &g_94c153, 2) /* arguments inferred */;
    *v87 = (uint64_t)&g_8ea1c0;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierCX(v87) /* arguments inferred */;
    } else {
        v87[1] = (uint64_t)&g_d81128;
    }
    uint64_t v88 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v52)) /* arguments inferred */;
    uint64_t v89 = v1 - 0x168;
    *(uint64_t*)v89 = v88;
    uint64_t *v90 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v86, &g_94e17e, 7) /* arguments inferred */;
    *v90 = (uint64_t)&g_8eba80;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v90) /* arguments inferred */;
    } else {
        v90[1] = *(uint64_t*)v89;
    }
    *(uint64_t*)v89 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v54)) /* arguments inferred */;
    uint64_t *v91 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v86, &g_94cf51, 5) /* arguments inferred */;
    *v91 = (uint64_t)&g_8eba80;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v91) /* arguments inferred */;
    } else {
        v91[1] = *(uint64_t*)v89;
    }
    *(uint64_t*)v89 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v56)) /* arguments inferred */;
    uint64_t *v92 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v86, &g_94ecff, 8) /* arguments inferred */;
    *v92 = (uint64_t)&g_8eba80;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v92) /* arguments inferred */;
    } else {
        v92[1] = *(uint64_t*)v89;
    }
    *(uint64_t*)v89 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v14 + 0x18)) /* arguments inferred */;
    uint64_t *v93 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v86, &g_94f665, 9) /* arguments inferred */;
    *v93 = (uint64_t)&g_8eba80;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v93) /* arguments inferred */;
    } else {
        v93[1] = *(uint64_t*)v89;
    }
    uint64_t *v94 = *(uint64_t **)v14;
    uint64_t v95 = v1 - 0x1a8;
    *(uint64_t*)v95 = v94[3];
    uint64_t v96 = v1 - 0x48;
    *(uint128_t*)v96 = unknown_xmm15_8c2a8a;
    uint64_t v97 = v1 - 0x38;
    *(uint128_t*)v97 = unknown_xmm15_8c2a8a;
    uint64_t v98 = v1 - 0x28;
    *(uint128_t*)v98 = unknown_xmm15_8c2a8a;
    uint64_t v99 = v1 - 0x18;
    *(uint128_t*)v99 = unknown_xmm15_8c2a8a;
    uint64_t *v100 = *(uint64_t **)v52;
    uint64_t v101 = runtime_convT64(*v100, v100, v94) /* arguments inferred */;
    *(uint64_t*)v96 = (uint64_t)&g_8eba80;
    *(uint64_t*)(v1 - 0x40) = v101;
    uint64_t v102 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v56)) /* arguments inferred */;
    *(uint64_t*)v97 = (uint64_t)&g_8eba80;
    *(uint64_t*)(v1 - 0x30) = v102;
    uint64_t v103 = runtime_convT64(*(uint64_t*)v95) /* arguments inferred */;
    *(uint64_t*)v98 = (uint64_t)&g_8eba80;
    *(uint64_t*)(v1 - 0x20) = v103;
    uint64_t v104 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v54)) /* arguments inferred */;
    *(uint64_t*)v99 = (uint64_t)&g_8eba80;
    *(uint64_t*)(v1 - 0x10) = v104;
    uint64_t v105 = fmt_Sprintf(&g_97375c, 0x5c, v96, 4, 4) /* arguments inferred */;
    *(uint64_t*)v89 = runtime_convTstring(v105) /* arguments inferred */;
    uint64_t *v106 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v86, &g_94c540, 3) /* arguments inferred */;
    *v106 = (uint64_t)&g_8ec380;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v106) /* arguments inferred */;
    } else {
        v106[1] = *(uint64_t*)v89;
    }
    return main___gmServer__writeJSON(*(uint64_t*)v14, *(uint64_t*)v11, *(uint64_t*)v10, 0xc8, &g_8fd7e0, *(uint64_t*)v86) /* arguments inferred */;
}
