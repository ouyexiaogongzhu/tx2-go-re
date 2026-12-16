struct s_5200a0_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_5200a0_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_5200a0_3 {
    uint8_t pad_0[0x10];
    uint64_t field_10;
    uint64_t field_18;
};
struct s_5200a0_4 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_5200a0_5 {
    uint8_t pad_0[0x38];
    uint64_t field_38;
    uint8_t pad_40[8];
    uint64_t field_48;
    uint64_t field_50;
};
struct s_5200a0_6 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_5200a0_7 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 23 calls with inferred arguments
uint64_t main_svcEnv(uint64_t rax) {
    extern uint32_t g_6bb370;
    uint64_t v5, v36, v37, v38, v39, v50, v51, v54, v69, v70, v74, v75, v76, v79;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    while (true) {
        v5 = v1 - 0xe8;
        if (v5 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 0x58) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_520550 + 0x58);
        v1 = unknown_rsp_520550;
        v2 = unknown_r14_520550;
        v3 = unknown_rbp_520550;
    }
    uint64_t v6 = v1 - 8;
    *(uint64_t*)v6 = v3;
    uint64_t v7 = v1 + 0x58;
    *(uint64_t*)v7 = v4;
    uint64_t v8 = runtime_newobject(&g_5384c0) /* arguments inferred */;
    uint64_t v9 = v1 - 0xf0;
    *(uint64_t*)v9 = v8;
    struct s_5200a0_1 *v10 = (struct s_5200a0_1 *)*(uint64_t*)v7;
    uint64_t v12;
    uint64_t v11 = runtime_concatstring2(0, &g_55eff2, 9, v10->field_0, v10->field_8, &rbx=v12) /* arguments inferred */;
    struct s_5200a0_2 *v13 = (struct s_5200a0_2 *)*(uint64_t*)v9;
    v13->field_8 = v12;
    if (g_6bb370 != 0) {
        runtime_gcWriteBarrier(v11) /* arguments inferred */;
    } else {
        v13->field_0 = v11;
    }
    struct s_5200a0_3 *v14 = (struct s_5200a0_3 *)*(uint64_t*)v7;
    uint64_t v16;
    uint64_t v15 = runtime_concatstring2(0, &g_5604fd, 0xd, v14->field_10, v14->field_18, &rbx=v16) /* arguments inferred */;
    uint64_t *v17 = *(uint64_t **)v9;
    v17[3] = v16;
    if (g_6bb370 != 0) {
        runtime_gcWriteBarrier(v15) /* arguments inferred */;
    } else {
        v17[2] = v15;
    }
    uint64_t v19;
    uint64_t v18 = runtime_concatstring2(0, &g_560558, 0xd, *(uint64_t*)(v1 + 8), *(uint64_t*)(v1 + 0x10), &rbx=v19) /* arguments inferred */;
    uint64_t *v20 = *(uint64_t **)v9;
    v20[5] = v19;
    if (g_6bb370 != 0) {
        runtime_gcWriteBarrier(v18) /* arguments inferred */;
    } else {
        v20[4] = v18;
    }
    *(uint128_t*)v5 = unknown_xmm15_520189;
    uint64_t v21 = v1 - 0xd8;
    *(uint128_t*)v21 = unknown_xmm15_520189;
    uint64_t v22 = v1 - 0xc8;
    *(uint128_t*)v22 = unknown_xmm15_520189;
    struct s_5200a0_4 *v23 = (struct s_5200a0_4 *)*(uint64_t*)v7;
    uint64_t v24 = v23->field_8;
    *(uint64_t*)v5 = v23->field_0;
    *(uint64_t*)(v1 - 0xe0) = v24;
    *(uint64_t*)v21 = (uint64_t)&g_55de64;
    *(uint64_t*)(v1 - 0xd0) = 4;
    *(uint64_t*)v22 = (uint64_t)&g_55f1a2;
    *(uint64_t*)(v1 - 0xc0) = 9;
    uint64_t v29;
    uint64_t v26;
    uint64_t v27;
    uint64_t v28;
    uint64_t v25 = path_filepath_Join(v5, 3, 3, v24, (uint64_t)&g_55f1a2, &rbx=v29, &rcx=v26, &rdi=v27, &rsi=v28) /* arguments inferred */;
    uint64_t v30 = v1 - 0x108;
    *(uint64_t*)v30 = v25;
    uint64_t v31 = v1 - 0x128;
    *(uint64_t*)v31 = v29;
    if ((uint8_t)main_fileExists(v25, /*?*/ v29, /*?*/ v26, /*?*/ v27, /*?*/ v28) /* arguments inferred */ != 0) {
        uint64_t v33;
        uint64_t v32 = runtime_concatstring2(0, &g_55f4a5, 0xa, *(uint64_t*)v30, *(uint64_t*)v31, &rbx=v33) /* arguments inferred */;
        uint64_t v34 = v1 - 0xf8;
        *(uint64_t*)v34 = v32;
        uint64_t v35 = v1 - 0x110;
        *(uint64_t*)v35 = v33;
        v36 = runtime_growslice(&g_537260, *(uint64_t*)v9, 3, 3, 4, &rbx=v38, &rcx=v37) /* arguments inferred */;
        *(uint64_t*)(v36 + 0x38) = *(uint64_t*)v35;
        if (g_6bb370 != 0) {
            v36 = runtime_gcWriteBarrierDX(v36, &rbx=v38, &rcx=v37) /* arguments inferred */;
        } else {
            *(uint64_t*)(v36 + 0x30) = *(uint64_t*)v34;
        }
        v39 = v38 + 1;
    } else {
        v36 = *(uint64_t*)v9;
        v37 = 3;
        v39 = 3;
    }
    uint64_t v40 = v1 - 0x178;
    *(uint64_t*)v40 = v6;
    uint64_t v41 = sub_46239a(v36) /* arguments inferred */;
    uint64_t v42 = *(uint64_t*)v40;
    struct s_5200a0_5 *v43 = (struct s_5200a0_5 *)*(uint64_t*)v7;
    uint64_t v44 = v43->field_50;
    uint64_t v45 = v43->field_48;
    if (v44 != 0) {
        uint8_t v46 = *(uint8_t*)(v1 - 0x80);
        if (v46 != 4 && v46 != 7 && v46 != 0xa) {
            uint64_t v47 = v1 - 0x118;
            *(uint64_t*)v47 = v37;
            uint64_t v48 = v1 - 0x120;
            *(uint64_t*)v48 = v39;
            uint64_t v49 = v1 - 0x100;
            *(uint64_t*)v49 = v41;
            uint64_t v52;
            uint64_t v53;
            v50 = runtime_concatstring2(0, &g_5609f6, 0xe, v45, v44, v43, v46, &rbx=v51, &r8=v52, &r9=v53) /* arguments inferred */;
            v54 = *(uint64_t*)v48;
            v39 = v54 + 1;
            v37 = *(uint64_t*)v47;
            if (v37 < v39) {
                uint64_t v55 = v1 - 0x110;
                *(uint64_t*)v55 = v51;
                uint64_t v56 = v1 - 0xf8;
                *(uint64_t*)v56 = v50;
                uint64_t v57;
                v41 = runtime_growslice(&g_537260, *(uint64_t*)v49, v54, v37, v39, /*?*/ v52, /*?*/ v53, &rbx=v57, &rcx=v37) /* arguments inferred */;
                v39 = v57 + 1;
                v51 = *(uint64_t*)v55;
                v50 = *(uint64_t*)v56;
                v54 = *(uint64_t*)v48;
            } else {
                v41 = *(uint64_t*)v49;
            }
            uint64_t v58 = v41 + (v54 << 4);
            *(uint64_t*)(v58 + 8) = v51;
            if (g_6bb370 != 0) {
                runtime_gcWriteBarrier(v50) /* arguments inferred */;
            } else {
                *(uint64_t*)v58 = v50;
            }
            v43 = (struct s_5200a0_5 *)*(uint64_t*)v7;
        }
    }
    uint64_t v59 = v1 - 0x118;
    *(uint64_t*)v59 = v37;
    uint64_t v60 = v1 - 0x120;
    *(uint64_t*)v60 = v39;
    uint64_t v61 = v1 - 0x100;
    *(uint64_t*)v61 = v41;
    uint64_t v62 = v1 - 0x68;
    uint64_t v63 = v43->field_38;
    *(uint64_t*)v40 = v42;
    sub_46202b(v41, v63) /* arguments inferred */;
    runtime_mapiterinit(&g_53dd40) /* arguments inferred */;
    uint64_t v64 = *(uint64_t*)v59;
    uint64_t v65 = *(uint64_t*)v60;
    uint64_t v66 = *(uint64_t*)v61;
    while (true) {
        struct s_5200a0_6 *v67 = (struct s_5200a0_6 *)*(uint64_t*)v62;
        if (v67 == 0) break;
        *(uint64_t*)v59 = v64;
        *(uint64_t*)v60 = v65;
        *(uint64_t*)v61 = v66;
        struct s_5200a0_7 *v68 = (struct s_5200a0_7 *)*(uint64_t*)(v1 - 0x60);
        uint64_t v71;
        uint64_t v72;
        uint64_t v73;
        v69 = runtime_concatstring3(0, v67->field_0, v67->field_8, &g_55d7b7, 1, v68->field_0, v68->field_8, v67, &rbx=v70, &r8=v71, &r9=v72, &r10=v73) /* arguments inferred */;
        v74 = *(uint64_t*)v60;
        v75 = v74 + 1;
        v76 = *(uint64_t*)v59;
        if (v76 < v75) {
            uint64_t v77 = v1 - 0x110;
            *(uint64_t*)v77 = v70;
            uint64_t v78 = v1 - 0xf8;
            *(uint64_t*)v78 = v69;
            uint64_t v80;
            v79 = runtime_growslice(&g_537260, *(uint64_t*)v61, v74, v76, v75, /*?*/ v71, /*?*/ v72, /*?*/ v73, &rbx=v80, &rcx=v76) /* arguments inferred */;
            v75 = v80 + 1;
            v70 = *(uint64_t*)v77;
            v69 = *(uint64_t*)v78;
            v74 = *(uint64_t*)v60;
        } else {
            v79 = *(uint64_t*)v61;
        }
        *(uint64_t*)v61 = v79;
        *(uint64_t*)v60 = v75;
        *(uint64_t*)v59 = v76;
        uint64_t v81 = v74 << 4;
        uint64_t *v82 = (uint64_t *)(v79 + v81);
        v82[1] = v70;
        if (g_6bb370 != 0) {
            runtime_gcWriteBarrier(v69, v82, v81, v82, v75) /* arguments inferred */;
        } else {
            *v82 = v69;
        }
        runtime_mapiternext(v62, v82, v81) /* arguments inferred */;
        v64 = *(uint64_t*)v59;
        v65 = *(uint64_t*)v60;
        v66 = *(uint64_t*)v61;
    }
    return v66;
}
