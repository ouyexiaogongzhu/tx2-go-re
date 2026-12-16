struct s_51f320_1 {
    uint8_t pad_0[0x70];
    struct s_51f320_2 *field_70;
    uint8_t pad_78[0x20];
    uint64_t field_98;
};
struct s_51f320_2 {
    uint8_t pad_0[0x18];
    uint64_t field_18;
    uint64_t field_20;
};
struct s_51f320_3 {
    uint8_t pad_0[0x80];
    uint64_t field_80;
    uint64_t field_88;
};
struct s_51f320_4 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
};
// assumes: go_internal_amd64 at 21 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main___Sup__tick(uint64_t rax) {
    extern uint32_t g_6c06f0;
    uint64_t v65;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    while (v1 - 0x358 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_51f970 + 8);
        v1 = unknown_rsp_51f970;
        v2 = unknown_r14_51f970;
        v3 = unknown_rbp_51f970;
    }
    uint64_t v5 = v1 - 0x3d8;
    uint64_t v6 = v1 - 8;
    *(uint64_t*)v6 = v3;
    uint64_t v7 = v1 + 8;
    *(uint64_t*)v7 = v4;
    uint64_t v9;
    uint64_t v10;
    uint64_t v8 = time_Now(v4, &rbx=v9, &rcx=v10) /* arguments inferred */;
    uint64_t v11 = v1 - 0x2a0;
    *(uint64_t*)v11 = v8;
    uint64_t v12 = v1 - 0x2a8;
    *(uint64_t*)v12 = v9;
    uint64_t v13 = v1 - 0x1f0;
    *(uint64_t*)v13 = v10;
    uint64_t *v14 = *(uint64_t **)v7;
    v14[0x2a] = v14[0x2a] + 1;
    main___Sup__ensureNode(v14, v8) /* arguments inferred */;
    struct s_51f320_1 *v15 = (struct s_51f320_1 *)*(uint64_t*)v7;
    struct s_51f320_2 *v16 = v15->field_70;
    uint64_t v18;
    uint64_t v19;
    uint64_t v20;
    uint64_t v21;
    uint8_t v17 = main_snapshot(v15->field_98, v16->field_18, v16->field_20, &rbx=v18, &rcx=v19, &rdi=v20, &rsi=v21) /* arguments inferred */;
    uint64_t v22 = v1 - 0x190;
    *(uint8_t*)v22 = v17;
    uint64_t v23 = v1 - 0x188;
    *(uint64_t*)v23 = v18;
    *(uint64_t*)(v1 - 0x180) = v19;
    uint64_t v24 = v1 - 0x178;
    *(uint64_t*)v24 = v20;
    *(uint64_t*)(v1 - 0x170) = v21;
    uint64_t v25 = v1 - 0x1b8;
    *(uint64_t*)v25 = *(uint64_t*)v22;
    uint64_t v26 = v1 - 0x1b0;
    *(uint128_t*)v26 = *(uint128_t*)v23;
    uint64_t v27 = v1 - 0x1a0;
    *(uint128_t*)v27 = *(uint128_t*)v24;
    uint64_t v28 = v1 - 0x1a8;
    uint64_t v29 = v1 - 0x198;
    main___Sup__noteRegFlip(*(uint64_t*)v7, *(uint8_t*)v25, *(uint64_t*)v26, *(uint64_t*)v28, *(uint64_t*)v27, *(uint64_t*)v29) /* arguments inferred */;
    main___Sup__probeTick(*(uint64_t*)v7, *(uint64_t*)v11, *(uint64_t*)v12, *(uint64_t*)v13, *(uint8_t*)v25, *(uint64_t*)v26, *(uint64_t*)v28, *(uint64_t*)v27, *(uint64_t*)v29) /* arguments inferred */;
    uint64_t v30 = *(uint64_t*)(*(uint64_t*)v7 + 0x88);
    uint64_t v31 = v1 - 0x2b8;
    *(uint64_t*)v31 = v30;
    uint64_t v32 = runtime_makeslice(&g_53a200, v30, v30) /* arguments inferred */;
    uint64_t v33 = v1 - 0x1f8;
    *(uint64_t*)v33 = v32;
    uint64_t v34 = runtime_makeslice(&g_556e40, *(uint64_t*)v31, *(uint64_t*)v31) /* arguments inferred */;
    uint64_t v35 = v1 - 0x200;
    *(uint64_t*)v35 = v34;
    uint64_t *v36 = *(uint64_t **)v7;
    uint64_t v37 = v36[0x10];
    uint64_t v38 = v1 - 0x208;
    *(uint64_t*)v38 = v37;
    uint64_t v39 = v36[0x11];
    uint64_t v40 = v1 - 0x2b0;
    *(uint64_t*)v40 = v39;
    uint64_t v41 = 0;
    while ((int64_t)v41 < (int64_t)v39) {
        uint64_t v42 = v1 - 0x2c0;
        *(uint64_t*)v42 = v41;
        uint64_t v43 = *(uint64_t*)(v37 + v41 * 8);
        uint64_t v44 = v1 - 0x228;
        *(uint64_t*)v44 = v43;
        uint64_t v45 = main___svcState__running(v43, v39, v36) /* arguments inferred */;
        uint64_t v46 = *(uint64_t*)v42;
        if (v46 >= *(uint64_t*)v31) {
            runtime_panicIndex(v46) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        *(uint8_t*)(*(uint64_t*)v33 + v46) = v45;
        uint64_t v47 = v1 - 0x3e8;
        uint64_t v48 = *(uint64_t*)(*(uint64_t*)v44);
        *(uint64_t*)v47 = v6;
        uint64_t v49 = sub_462b6c(v45) /* arguments inferred */;
        *(uint64_t*)v47 = *(uint64_t*)v47;
        uint64_t v50 = sub_462b5e(v49) /* arguments inferred */;
        *(uint64_t*)v47 = *(uint64_t*)v47;
        uint64_t v51 = *(uint8_t*)v25;
        uint64_t v52 = sub_462b6c(v50) /* arguments inferred */;
        *(uint64_t*)v47 = *(uint64_t*)v47;
        uint32_t v53 = sub_462b5e(v52) /* arguments inferred */;
        v6 = *(uint64_t*)v47;
        uint8_t v55;
        uint8_t v56;
        uint8_t v57;
        uint8_t v58;
        uint64_t v59;
        uint64_t v60;
        uint8_t v54 = main_evalHealth(v48, v53, v51, &rbx=v55, &rcx=v56, &rdi=v57, &rsi=v58, &r8=v59, &r9=v60) /* arguments inferred */;
        uint64_t v61 = v1 - 0x1e8;
        *(uint8_t*)v61 = v54;
        *(uint8_t*)(v1 - 0x1e7) = v55;
        *(uint8_t*)(v1 - 0x1e6) = v56;
        *(uint8_t*)(v1 - 0x1e5) = v57;
        *(uint8_t*)(v1 - 0x1e4) = v58;
        uint64_t v62 = v1 - 0x1e0;
        *(uint64_t*)v62 = v59;
        *(uint64_t*)(v1 - 0x1d8) = v60;
        uint64_t v63 = v1 - 0x1d0;
        *(uint64_t*)v63 = *(uint64_t*)v61;
        uint64_t v64 = v1 - 0x1c8;
        *(uint128_t*)v64 = *(uint128_t*)v62;
        v65 = *(uint64_t*)v42;
        v34 = *(uint64_t*)v35;
        uint64_t v66 = v34 + (v65 + v65 * 2) * 8;
        if (g_6c06f0 != 0) {
            runtime_typedmemmove(&g_556e40, v66, v63) /* arguments inferred */;
            v65 = *(uint64_t*)v42;
            v34 = *(uint64_t*)v35;
        } else {
            *(uint64_t*)v66 = *(uint64_t*)v63;
            *(uint128_t*)(v66 + 8) = *(uint128_t*)v64;
        }
        v41 = v65 + 1;
        v36 = *(uint64_t **)v7;
        v37 = *(uint64_t*)v38;
        v39 = *(uint64_t*)v40;
    }
    *(uint128_t*)(v1 - 0x168) = unknown_xmm15_51f4ca;
    uint64_t v67 = v1 - 0x158;
    *(uint128_t*)v67 = unknown_xmm15_51f4ca;
    *(uint128_t*)(v1 - 0x148) = unknown_xmm15_51f4ca;
    if ((int64_t)*(uint64_t*)v31 <= 8) {
        *(uint64_t*)(v1 - 0x3e8) = v6;
        sub_4627e2(v34, *(uint64_t*)v31, v36, v1 - 0x108, v41) /* arguments inferred */;
        *(uint64_t*)v67 = v1 - 0xd8;
    }
    uint64_t v68 = runtime_makemap(&g_541be0) /* arguments inferred */;
    uint64_t v69 = v1 - 0x220;
    *(uint64_t*)v69 = v68;
    struct s_51f320_3 *v70 = (struct s_51f320_3 *)*(uint64_t*)v7;
    uint64_t v71 = v70->field_80;
    uint64_t v72 = v1 - 0x210;
    *(uint64_t*)v72 = v71;
    int64_t v73 = v70->field_88;
    *(uint64_t*)v40 = v73;
    uint64_t v74 = 0;
    while ((int64_t)v74 < v73) {
        uint64_t v75 = v1 - 0x2c8;
        *(uint64_t*)v75 = v74;
        struct s_51f320_4 *v76 = (struct s_51f320_4 *)*(uint64_t*)(*(uint64_t*)(v71 + v74 * 8));
        uint64_t v77 = runtime_mapassign_faststr(&g_541be0, v68, v76->field_8, v76->field_10, v71, v76->field_8) /* arguments inferred */;
        uint64_t v78 = *(uint64_t*)v75;
        *(uint64_t*)v77 = v78;
        v74 = v78 + 1;
        v68 = *(uint64_t*)v69;
        v70 = (struct s_51f320_3 *)*(uint64_t*)v7;
        v71 = *(uint64_t*)v72;
        v73 = *(uint64_t*)v40;
    }
    uint64_t v79 = v70->field_80;
    uint64_t v80 = v1 - 0x218;
    *(uint64_t*)v80 = v79;
    int64_t v81 = v70->field_88;
    *(uint64_t*)v40 = v81;
    uint64_t v82 = 0;
    while ((int64_t)v82 < v81) {
        uint64_t v83 = v1 - 0x2d0;
        *(uint64_t*)v83 = v82;
        uint64_t v84 = *(uint64_t*)(v79 + v82 * 8);
        *(uint64_t*)v5 = *(uint64_t*)v25;
        *(uint128_t*)(v1 - 0x3d0) = *(uint128_t*)v26;
        *(uint128_t*)(v1 - 0x3c0) = *(uint128_t*)v27;
        *(uint64_t*)(v1 - 0x3b0) = *(uint64_t*)v35;
        uint64_t v85 = *(uint64_t*)v31;
        *(uint64_t*)(v1 - 0x3a8) = v85;
        *(uint64_t*)(v1 - 0x3a0) = v85;
        *(uint64_t*)(v1 - 0x398) = v68;
        main___Sup__decide(v70, v84, v82, *(uint64_t*)v11, *(uint64_t*)v12, *(uint64_t*)v13, *(uint64_t*)v33, v85, v85) /* arguments inferred */;
        v82 = *(uint64_t*)v83 + 1;
        v68 = *(uint64_t*)v69;
        v70 = (struct s_51f320_3 *)*(uint64_t*)v7;
        v79 = *(uint64_t*)v80;
        v81 = *(uint64_t*)v40;
    }
    *(uint64_t*)v5 = *(uint64_t*)v35;
    *(uint64_t*)(v1 - 0x3d0) = *(uint64_t*)v31;
    *(uint64_t*)(v1 - 0x3c8) = *(uint64_t*)v31;
    main___Sup__emitStat(v70, *(uint64_t*)v11, *(uint64_t*)v12, *(uint64_t*)v13, *(uint8_t*)v25, *(uint64_t*)v26, *(uint64_t*)v28, *(uint64_t*)v27, *(uint64_t*)v29) /* arguments inferred */;
}
