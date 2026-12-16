struct s_5237a0_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_5237a0_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_5237a0_3 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_5237a0_4 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_5237a0_5 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 22 calls with inferred arguments
uint64_t main_LoadConf_func1(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    extern uint32_t g_6bb370;
    uint32_t v47;
    uint64_t v9, v41, v42, v43, v48, v49, v52, v57, v58;
    uint32_t *v46;
    uint64_t *v56;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rcx;
    uint64_t v5 = rax;
    uint64_t v6 = rbx;
    uint64_t v7 = rdx;
    uint64_t v8 = rdi;
    while (true) {
        v9 = v1 - 0x78;
        if (v9 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v6;
        *(uint64_t*)(v1 + 0x18) = v4;
        *(uint64_t*)(v1 + 0x20) = v8;
        runtime_morestack(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_523c87 + 8);
        v6 = *(uint64_t*)(unknown_rsp_523c87 + 0x10);
        v4 = *(uint64_t*)(unknown_rsp_523c87 + 0x18);
        v8 = *(uint64_t*)(unknown_rsp_523c87 + 0x20);
        v1 = unknown_rsp_523c87;
        v2 = unknown_r14_523c87;
        v3 = unknown_rbp_523c87;
        v7 = unknown_rdx_523c87;
    }
    uint64_t v10 = v1 - 8;
    *(uint64_t*)v10 = v3;
    *(uint64_t*)(v1 + 0x18) = v4;
    uint64_t v11 = v1 + 8;
    *(uint64_t*)v11 = v5;
    uint64_t v12 = v1 + 0x10;
    *(uint64_t*)v12 = v6;
    uint64_t v13 = *(uint64_t*)(v7 + 0x10);
    uint64_t v14 = v1 - 0x88;
    *(uint64_t*)v14 = v13;
    uint64_t v15 = runtime_mapaccess1_faststr(&g_53dc80, *(uint64_t*)(v7 + 8), v4, v8, v13) /* arguments inferred */;
    uint64_t v16 = *(uint64_t*)v15;
    if (v16 == 0) return v15;
    uint64_t v17 = v1 - 0x98;
    *(uint64_t*)v17 = v16;
    struct s_5237a0_1 *v18 = (struct s_5237a0_1 *)runtime_mapaccess1_faststr(&g_53dd40, v16, &g_55e5aa, 6) /* arguments inferred */;
    uint64_t v20;
    uint64_t v19 = strings_TrimSpace(v18->field_0, v18->field_8, &rbx=v20) /* arguments inferred */;
    if (v20 == 1 && *(uint8_t*)v19 == 0x30) return v19;
    v19 = strings_EqualFold(v19) /* arguments inferred */;
    if ((uint8_t)v19 != 0) return v19;
    uint64_t v21;
    uint64_t v23;
    struct s_5237a0_2 *v22 = (struct s_5237a0_2 *)runtime_mapaccess1_faststr(&g_53dd40, *(uint64_t*)v17, &g_55db58, 3, &rcx=v21, &rdi=v23) /* arguments inferred */;
    uint64_t v25;
    uint64_t v24 = strings_TrimSpace(v22->field_0, v22->field_8, /*?*/ v21, /*?*/ v23, &rbx=v25) /* arguments inferred */;
    if (v25 == 0) {
        *(uint128_t*)v9 = unknown_xmm15_52388f;
        uint64_t v26 = v1 - 0x68;
        *(uint128_t*)v26 = unknown_xmm15_52388f;
        *(uint64_t*)v9 = (uint64_t)&g_55db34;
        *(uint64_t*)(v1 - 0x70) = 3;
        uint64_t v28;
        uint64_t v30;
        uint64_t v29;
        uint64_t v27 = runtime_concatstring2(0, *(uint64_t*)v11, *(uint64_t*)v12, &g_55dd34, 4, &rbx=v28, &rdi=v30, &rsi=v29) /* arguments inferred */;
        *(uint64_t*)v26 = v27;
        *(uint64_t*)(v1 - 0x60) = v28;
        v24 = path_filepath_Join(v9, 2, 2, /*?*/ v30, /*?*/ v29, &rbx=v25) /* arguments inferred */;
    }
    uint64_t v31 = v1 - 0xb8;
    *(uint64_t*)v31 = v25;
    uint64_t v32 = v1 - 0x90;
    *(uint64_t*)v32 = v24;
    uint64_t v33;
    uint64_t v35;
    struct s_5237a0_3 *v34 = (struct s_5237a0_3 *)runtime_mapaccess1_faststr(&g_53dd40, *(uint64_t*)v17, &g_55ddf4, 4, &rcx=v33, &rdi=v35) /* arguments inferred */;
    uint64_t v37;
    uint32_t v38;
    uint32_t v39;
    uint32_t v40;
    uint64_t v36 = strings_TrimSpace(v34->field_0, v34->field_8, /*?*/ v33, /*?*/ v35, &rbx=v37, &rdi=v38, &r9=v39, &r10=v40) /* arguments inferred */;
    if (v37 != 0) {
        v42 = strings_Fields(v36, /*?*/ v37, &rbx=v43, &rcx=v41, &rdi=v38, &r9=v39, &r10=v40) /* arguments inferred */;
    } else {
        v41 = 0;
        v42 = 0;
        v43 = 0;
    }
    uint64_t v44 = *(uint64_t*)v12;
    bool v45 = v44 != 4;
    if (!v45) {
        v46 = *(uint32_t **)v11;
        if (*v46 != 0x65746167) {
            if (v45) goto L_5239b2;
            if (*v46 != 0x74616863) goto L_5239b2;
            v47 = 0;
            v48 = 0;
            v49 = 0;
        } else {
            v47 = 0;
            v48 = 0;
            v49 = 0;
        }
    L_523b25:
        uint64_t v50 = v1 - 0x58;
        uint64_t v51 = v1 - 0x108;
        *(uint64_t*)v51 = v10;
        uint64_t v53;
        uint8_t v54;
        v52 = sub_462030(v42, &rbx=v53, &rsi=v54) /* arguments inferred */;
        uint64_t v55 = *(uint64_t*)v51;
        *(uint64_t*)v50 = (uint64_t)v46;
        *(uint64_t*)(v1 - 0x50) = v44;
        *(uint64_t*)(v1 - 0x48) = *(uint64_t*)v32;
        *(uint64_t*)(v1 - 0x40) = *(uint64_t*)v31;
        *(uint64_t*)(v1 - 0x38) = v52;
        *(uint64_t*)(v1 - 0x30) = v53;
        *(uint64_t*)(v1 - 0x28) = v41;
        *(uint8_t*)(v1 - 0x20) = v54;
        *(uint32_t*)(v1 - 0x1c) = v47;
        *(uint64_t*)(v1 - 0x18) = v49;
        *(uint64_t*)(v1 - 0x10) = v48;
        v56 = *(uint64_t **)v14;
        v57 = v56[5];
        v58 = v56[4];
        uint64_t v59 = v56[6];
        uint64_t v60 = v57 + 1;
        if (v59 < v60) {
            uint64_t v61;
            v52 = runtime_growslice(&g_552100, v58, v57, v59, v60, v46, &rbx=v57, &rcx=v61) /* arguments inferred */;
            v56 = *(uint64_t **)v14;
            v56[6] = v61;
            if (g_6bb370 != 0) {
                runtime_gcWriteBarrier(v52) /* arguments inferred */;
            } else {
                v56[4] = v52;
            }
            v58 = v52;
        }
        v56[5] = v57 + 1;
        uint64_t v62 = v58 + ((v57 + v57 * 4) << 4);
        if (g_6bb370 != 0) {
            return runtime_typedmemmove(&g_552100, v62, v50, v62) /* arguments inferred */;
        }
        *(uint64_t*)v51 = v55;
        return sub_46239a(v52, v58) /* arguments inferred */;
    }
    v46 = *(uint32_t **)v11;
L_5239b2:
    if (v44 != 5) {
    L_5239e0:
        if (v44 != 2) goto L_523a0f;
        if (*(uint16_t*)v46 != 0x6d67) goto L_523a0f;
        v47 = 0;
        v48 = 0;
        v49 = 0;
    } else if (*v46 != 0x676d6264) {
        goto L_5239e0;
    } else if (*(uint8_t*)(v46 + 1 /* 4 bytes */) != 0x72) {
        goto L_5239e0;
    } else {
        v47 = 0;
        v48 = 0;
        v49 = 0;
    }
    goto L_523b25;
L_523a0f:
    if (v45) {
    L_523a4d:
        uint64_t v63 = v1 - 0xa8;
        *(uint64_t*)v63 = v41;
        *(uint64_t*)(v1 - 0xb0) = v43;
        uint64_t v64 = v1 - 0x80;
        *(uint64_t*)v64 = v42;
        if (v44 != 7 || *v46 != 0x63746361 || *(uint16_t*)(v46 + 1 /* 4 bytes */) != 0x646f || *(uint8_t*)((uint64_t)v46 + 6) != 0x65) {
            struct s_5237a0_4 *v65 = (struct s_5237a0_4 *)runtime_mapaccess1_faststr(&g_53dd40, *(uint64_t*)v17, &g_55e2b7, 5) /* arguments inferred */;
            uint64_t v66 = strings_TrimSpace(v65->field_0, v65->field_8) /* arguments inferred */;
            uint64_t v67 = main_atoi(v66) /* arguments inferred */;
            uint64_t v68 = v1 - 0xa0;
            *(uint64_t*)v68 = v67;
            struct s_5237a0_5 *v69 = (struct s_5237a0_5 *)runtime_mapaccess1_faststr(&g_53dd40, *(uint64_t*)v17, &g_55defc, 4) /* arguments inferred */;
            v49 = strings_TrimSpace(v69->field_0, v69->field_8, &rbx=v48) /* arguments inferred */;
            v41 = *(uint64_t*)v63;
            v44 = *(uint64_t*)v12;
            v46 = *(uint32_t **)v11;
            v47 = *(uint64_t*)v68;
            v42 = *(uint64_t*)v64;
        } else {
            v47 = v38 ^ v38;
            v48 = v39 ^ v39;
            v49 = v40 ^ v40;
        }
    } else if (*v46 != 0x656d6167) {
        if (v45) goto L_523a4d;
        if (*v46 != 0x6d616574) goto L_523a4d;
        v47 = v38 ^ v38;
        v48 = v39 ^ v39;
        v49 = v40 ^ v40;
    } else {
        v47 = v38 ^ v38;
        v48 = v39 ^ v39;
        v49 = v40 ^ v40;
    }
    goto L_523b25;
}
