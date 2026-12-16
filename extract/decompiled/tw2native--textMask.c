struct s_7a0240_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_7a0240_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_7a0240_3 {
    uint8_t pad_0[8];
    uint32_t field_8;
    uint32_t field_c;
};
struct s_7a0240_4 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_7a0240_5 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_7a0240_6 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_7a0240_7 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_7a0240_8 {
    uint64_t field_0;
    uint32_t field_8;
    uint32_t field_c;
};
struct s_7a0240_9 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_7a0240_10 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 71 calls with inferred arguments
uint64_t main_textMask(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8, uint64_t r9) {
    extern uint8_t g_193afa6;
    extern uint64_t g_18e3dd0, g_18e3e88, g_18e3d50, g_18e3d58, g_18e3ea0, g_18e3ec8, g_18e3dc0, g_18e3d88, g_18e3d90, g_18e3e78, g_18e4428;
    uint64_t v11, v62, v63, v64, v96;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rdi;
    uint64_t v6 = rbx;
    uint64_t v7 = rcx;
    uint64_t v8 = r8;
    uint64_t v9 = rsi;
    uint64_t v10 = r9;
    while (true) {
        v11 = v1 - 0xe8;
        if (v11 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v6;
        *(uint64_t*)(v1 + 0x18) = v7;
        *(uint64_t*)(v1 + 0x20) = v5;
        *(uint64_t*)(v1 + 0x28) = v9;
        *(uint8_t*)(v1 + 0x30) = v8;
        *(uint8_t*)(v1 + 0x31) = v10;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_7a0d40 + 8);
        v6 = *(uint64_t*)(unknown_rsp_7a0d40 + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_7a0d40 + 0x18);
        v5 = *(uint64_t*)(unknown_rsp_7a0d40 + 0x20);
        v9 = *(uint64_t*)(unknown_rsp_7a0d40 + 0x28);
        v8 = *(uint8_t*)(unknown_rsp_7a0d40 + 0x30);
        v10 = *(uint8_t*)(unknown_rsp_7a0d40 + 0x31);
        v1 = unknown_rsp_7a0d40;
        v2 = unknown_r14_7a0d40;
        v3 = unknown_rbp_7a0d40;
    }
    uint64_t v12 = v1 - 8;
    *(uint64_t*)v12 = v3;
    uint64_t v13 = v1 + 8;
    *(uint64_t*)v13 = v4;
    uint64_t v14 = v1 + 0x20;
    *(uint64_t*)v14 = v5;
    if (v6 == 0 || (int64_t)v7 < 4) return 0;
    uint64_t v15 = v1 - 0x129;
    *(uint8_t*)v15 = v8;
    uint64_t v16 = v1 + 0x18;
    *(uint64_t*)v16 = v7;
    uint64_t v17 = v1 + 0x10;
    *(uint64_t*)v17 = v6;
    *(uint64_t*)v13 = v4;
    uint64_t v18 = v1 + 0x28;
    *(uint64_t*)v18 = v9;
    *(uint64_t*)v14 = v5;
    uint64_t v19 = v1 - 0x12a;
    *(uint8_t*)v19 = v10;
    uint64_t v20 = runtime_newobject(&g_7c4960, v6, v7, v5, v9, v8, v10) /* arguments inferred */;
    uint64_t v21 = syscall___LazyProc__Call(g_18e3dd0, v20, 1, 1) /* arguments inferred */;
    if (v21 == 0) return 0;
    uint64_t v22 = v1 - 0x120;
    *(uint64_t*)v22 = v21;
    uint64_t v23 = main_createFontEx(*(uint64_t*)v16, *(uint8_t*)v15, *(uint8_t*)v19, *(uint64_t*)v14, *(uint64_t*)v18) /* arguments inferred */;
    if (v23 == 0) {
        uint64_t v24 = runtime_newobject(&g_7c5260) /* arguments inferred */;
        *(uint64_t*)(v24 + 8) = *(uint64_t*)v22;
        syscall___LazyProc__Call(g_18e3e78, v24, 2, 2) /* arguments inferred */;
        return 0;
    }
    *(uint64_t*)v11 = v23;
    struct s_7a0240_1 *v25 = (struct s_7a0240_1 *)runtime_newobject(&g_7c5260) /* arguments inferred */;
    v25->field_0 = *(uint64_t*)v22;
    v25->field_8 = *(uint64_t*)v11;
    uint64_t v26 = syscall___LazyProc__Call(g_18e3e88, v25, 2, 2, v25) /* arguments inferred */;
    uint64_t v27 = v1 - 0x108;
    *(uint64_t*)v27 = v26;
    uint64_t v28 = runtime_newobject(&g_7e4780) /* arguments inferred */;
    uint64_t v29 = v1 - 0x70;
    *(uint64_t*)v29 = v28;
    main_drawText(*(uint64_t*)v22, *(uint64_t*)v13, *(uint64_t*)v17, v28, 0x520) /* arguments inferred */;
    struct s_7a0240_2 *v30 = (struct s_7a0240_2 *)runtime_newobject(&g_7c5260) /* arguments inferred */;
    v30->field_0 = *(uint64_t*)v22;
    v30->field_8 = *(uint64_t*)v27;
    uint64_t v31 = syscall___LazyProc__Call(g_18e3e88, v30, 2, 2) /* arguments inferred */;
    struct s_7a0240_3 *v32 = (struct s_7a0240_3 *)*(uint64_t*)v29;
    uint64_t v33 = (v32->field_8 ^ 0x80000000) + 0xffffffff80000006;
    uint64_t v34 = v32->field_c ^ 0x80000000;
    if ((int64_t)v33 <= 0) {
    L_7a0436:
        *(uint64_t*)(v1 - 0x178) = v12;
        sub_462af0(v31, v34 - 0x80000000, v32, v1 - 0x88) /* arguments inferred */;
        uint64_t v35 = runtime_convTstring(*(uint64_t*)v13, *(uint64_t*)v17, v32) /* arguments inferred */;
        *(uint64_t*)(v1 - 0x58) = (uint64_t)&g_7c3440;
        *(uint64_t*)(v1 - 0x50) = v35;
        uint64_t v36 = runtime_convT64(*(uint64_t*)v16) /* arguments inferred */;
        *(uint64_t*)(v1 - 0x48) = (uint64_t)&g_7c2cc0;
        *(uint64_t*)(v1 - 0x40) = v36;
        uint64_t v37 = runtime_convTstring(*(uint64_t*)v14, *(uint64_t*)v18, (uint64_t)&g_7c2cc0) /* arguments inferred */;
        *(uint64_t*)(v1 - 0x38) = (uint64_t)&g_7c3440;
        *(uint64_t*)(v1 - 0x30) = v37;
        uint64_t v38 = runtime_convT32(*(uint32_t*)(*(uint64_t*)v29 + 8)) /* arguments inferred */;
        *(uint64_t*)(v1 - 0x28) = (uint64_t)&g_7c2d40;
        *(uint64_t*)(v1 - 0x20) = v38;
        uint64_t v39 = runtime_convT32(*(uint32_t*)(*(uint64_t*)v29 + 0xc)) /* arguments inferred */;
        *(uint64_t*)(v1 - 0x18) = (uint64_t)&g_7c2d40;
        *(uint64_t*)(v1 - 0x10) = v39;
        if (g_193afa6 != 0) {
            uint64_t v40 = runtime_concatstring3(v1 - 0xd0, &g_7fc0a2, 6, &g_81720b, 0x32, &g_aaa5a0, 1) /* arguments inferred */;
            fmt_Fprintf(&g_aab880, g_18e4428, v40) /* arguments inferred */;
        }
        uint64_t v41 = runtime_newobject(&g_7c4960) /* arguments inferred */;
        *(uint64_t*)v41 = *(uint64_t*)v11;
        syscall___LazyProc__Call(g_18e3d90, v41, 1, 1) /* arguments inferred */;
        uint64_t v42 = runtime_newobject(&g_7c5260) /* arguments inferred */;
        *(uint64_t*)(v42 + 8) = *(uint64_t*)v22;
        syscall___LazyProc__Call(g_18e3e78, v42, 2, 2) /* arguments inferred */;
        return 0;
    }
    if ((int64_t)(v34 - 0x7ffffffa) <= 0 || (int64_t)v33 > 0x800 || (int64_t)(v34 - 0x7ffffffa) > 0x200) goto L_7a0436;
    uint64_t v43 = v1 - 0x128;
    *(uint64_t*)v43 = v33;
    uint64_t v44 = v1 - 0xf0;
    *(uint64_t*)v44 = v34 - 0x7ffffffa;
    uint64_t v45 = runtime_newobject(&g_7c4960, v34 - 0x80000000, v32) /* arguments inferred */;
    *(uint64_t*)v45 = *(uint64_t*)v22;
    uint64_t v46 = syscall___LazyProc__Call(g_18e3d50, v45, 1, 1) /* arguments inferred */;
    if (v46 == 0) {
        uint64_t v47 = runtime_newobject(&g_7c4960) /* arguments inferred */;
        *(uint64_t*)v47 = *(uint64_t*)v11;
        syscall___LazyProc__Call(g_18e3d90, v47, 1, 1) /* arguments inferred */;
        uint64_t v48 = runtime_newobject(&g_7c5260) /* arguments inferred */;
        *(uint64_t*)(v48 + 8) = *(uint64_t*)v22;
        syscall___LazyProc__Call(g_18e3e78, v48, 2, 2) /* arguments inferred */;
        return 0;
    }
    uint64_t v49 = v1 - 0x100;
    *(uint64_t*)v49 = v46;
    uint64_t v50 = runtime_newobject(&g_7ef060) /* arguments inferred */;
    uint64_t v51 = v1 - 0x60;
    *(uint64_t*)v51 = v50;
    uint64_t v52 = v1 - 0xb0;
    *(uint64_t*)v52 = 0x28;
    uint64_t v53 = v1 - 0xa8;
    *(uint64_t*)v53 = 0x20000100000000;
    *(uint64_t*)(v1 - 0xa0) = 0;
    uint64_t v54 = v1 - 0x98;
    *(uint128_t*)v54 = unknown_xmm15_7a065a;
    *(uint32_t*)(v1 - 0xac) = *(uint64_t*)v43;
    *(uint32_t*)v53 = 0 - *(uint64_t*)v44;
    *(uint64_t*)v50 = *(uint64_t*)v52;
    *(uint128_t*)(v50 + 8) = *(uint128_t*)v53;
    *(uint128_t*)(v50 + 0x18) = *(uint128_t*)v54;
    uint64_t v55 = runtime_newobject(&g_7c3640) /* arguments inferred */;
    uint64_t v56 = v1 - 0x68;
    *(uint64_t*)v56 = v55;
    uint64_t v57 = v1 - 0x80;
    *(uint64_t*)v57 = *(uint64_t*)v51;
    uint64_t v58 = v1 - 0x88;
    *(uint64_t*)v58 = v55;
    uint64_t *v59 = (uint64_t *)runtime_newobject(&g_7c6220) /* arguments inferred */;
    *v59 = *(uint64_t*)v49;
    v59[1] = *(uint64_t*)v57;
    v59[2] = 0;
    v59[3] = *(uint64_t*)v58;
    *(uint128_t*)(v59 + 4 /* 0x20 bytes */) = unknown_xmm15_7a070c;
    uint64_t v61;
    uint64_t v60 = syscall___LazyProc__Call(g_18e3d58, v59, 6, 6, &rdi=v61) /* arguments inferred */;
    if (v60 == 0) {
        v62 = runtime_newobject(&g_7c4960) /* arguments inferred */;
        *(uint64_t*)v62 = *(uint64_t*)v49;
        syscall___LazyProc__Call(g_18e3d88, v62, 1, 1) /* arguments inferred */;
        v63 = runtime_newobject(&g_7c4960) /* arguments inferred */;
        *(uint64_t*)v63 = *(uint64_t*)v11;
        syscall___LazyProc__Call(g_18e3d90, v63, 1, 1) /* arguments inferred */;
        v64 = runtime_newobject(&g_7c5260) /* arguments inferred */;
        *(uint64_t*)(v64 + 8) = *(uint64_t*)v22;
        syscall___LazyProc__Call(g_18e3e78, v64, 2, 2) /* arguments inferred */;
        return 0;
    }
    uint64_t v65 = *(uint64_t*)(*(uint64_t*)v56);
    if (v65 == 0) {
        v62 = runtime_newobject(&g_7c4960) /* arguments inferred */;
        *(uint64_t*)v62 = *(uint64_t*)v49;
        syscall___LazyProc__Call(g_18e3d88, v62, 1, 1) /* arguments inferred */;
        v63 = runtime_newobject(&g_7c4960) /* arguments inferred */;
        *(uint64_t*)v63 = *(uint64_t*)v11;
        syscall___LazyProc__Call(g_18e3d90, v63, 1, 1) /* arguments inferred */;
        v64 = runtime_newobject(&g_7c5260) /* arguments inferred */;
        *(uint64_t*)(v64 + 8) = *(uint64_t*)v22;
        syscall___LazyProc__Call(g_18e3e78, v64, 2, 2) /* arguments inferred */;
        return 0;
    }
    uint64_t v66 = v1 - 0xe0;
    *(uint64_t*)v66 = v60;
    uint64_t v67 = v1 - 0x78;
    *(uint64_t*)v67 = v65;
    uint64_t v68 = *(uint64_t*)v44 * *(uint64_t*)v43;
    uint64_t v69 = v1 - 0xf8;
    *(uint64_t*)v69 = v68;
    uint64_t v70 = v1 - 0xd8;
    *(uint64_t*)v70 = v68 << 2;
    runtime_unsafeslice(&g_7c35c0, v65, v68 << 2, /*?*/ v61) /* arguments inferred */;
    uint64_t v71 = *(uint64_t*)v67;
    uint64_t v72 = *(uint64_t*)v70;
    uint64_t v73 = 0;
    while ((int64_t)v73 < (int64_t)v72) {
        if (v73 >= v72) {
            runtime_panicIndex(v73, v71, v72) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint8_t *v74 = (uint8_t *)(v71 + v73);
        *v74 = 0xff;
        uint64_t v75 = v73 + 1;
        if (v72 <= v75) {
            runtime_panicIndex(v75, v71, v72) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        v74[1] = 0xff;
        uint64_t v76 = v73 + 2;
        if (v72 <= v76) {
            runtime_panicIndex(v76, v71, v72) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        v74[2] = 0xff;
        uint64_t v77 = v73 + 3;
        if (v72 <= v77) {
            runtime_panicIndex(v77, v71, v72) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        v74[3] = 0xff;
        v73 = v73 + 4;
    }
    struct s_7a0240_4 *v78 = (struct s_7a0240_4 *)runtime_newobject(&g_7c5260, v71) /* arguments inferred */;
    v78->field_0 = *(uint64_t*)v49;
    v78->field_8 = *(uint64_t*)v66;
    uint64_t v79 = syscall___LazyProc__Call(g_18e3e88, v78, 2, 2, v78) /* arguments inferred */;
    uint64_t v80 = v1 - 0x110;
    *(uint64_t*)v80 = v79;
    struct s_7a0240_5 *v81 = (struct s_7a0240_5 *)runtime_newobject(&g_7c5260) /* arguments inferred */;
    v81->field_0 = *(uint64_t*)v49;
    v81->field_8 = *(uint64_t*)v11;
    uint64_t v82 = syscall___LazyProc__Call(g_18e3e88, v81, 2, 2, v81) /* arguments inferred */;
    uint64_t v83 = v1 - 0x118;
    *(uint64_t*)v83 = v82;
    struct s_7a0240_6 *v84 = (struct s_7a0240_6 *)runtime_newobject(&g_7c5260) /* arguments inferred */;
    v84->field_0 = *(uint64_t*)v49;
    v84->field_8 = 1;
    syscall___LazyProc__Call(g_18e3ea0, v84, 2, 2) /* arguments inferred */;
    struct s_7a0240_7 *v85 = (struct s_7a0240_7 *)runtime_newobject(&g_7c5260) /* arguments inferred */;
    v85->field_0 = *(uint64_t*)v49;
    v85->field_8 = 0;
    syscall___LazyProc__Call(g_18e3ec8, v85, 2, 2) /* arguments inferred */;
    struct s_7a0240_8 *v86 = (struct s_7a0240_8 *)runtime_newobject(&g_7e4780) /* arguments inferred */;
    v86->field_0 = 0x100000001;
    v86->field_8 = *(uint64_t*)v43;
    v86->field_c = *(uint64_t*)v44;
    main_drawText(*(uint64_t*)v49, *(uint64_t*)v13, *(uint64_t*)v17, v86, 0x120) /* arguments inferred */;
    uint64_t v87;
    syscall___LazyProc__Call(g_18e3dc0, 0, 0, 0, &rdi=v87) /* arguments inferred */;
    uint64_t v88 = runtime_makeslice(&g_7c35c0, *(uint64_t*)v69, *(uint64_t*)v69, /*?*/ v87) /* arguments inferred */;
    uint64_t v89 = *(uint64_t*)v43;
    uint64_t v90 = *(uint64_t*)v69;
    uint64_t v91 = *(uint64_t*)v67;
    uint64_t v92 = *(uint64_t*)v70;
    uint64_t v93 = *(uint64_t*)v44;
    uint64_t v94 = 0;
    while ((int64_t)v94 < (int64_t)v93) {
        uint64_t v95 = v94 * v89;
        v96 = 0;
        while ((int64_t)v96 < (int64_t)v89) {
            uint64_t v97 = v96 + v95;
            uint64_t v98 = (v95 << 2) + v96 * 4;
            if (v98 >= v92) {
                runtime_panicIndex(v98, v91, v92, v93, v92, v95 << 2, v94, v95, v96) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint32_t v99 = *(uint8_t*)(v91 + v98);
            if (v90 <= v97) {
                runtime_panicIndex(v97, v91, v90, v93, v92, v95 << 2, v94, v95, v96) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            *(uint8_t*)(v88 + v97) = 0 - (v99 + 1);
            v96 = v96 + 1;
        }
        v94 = v94 + 1;
    }
    *(uint64_t*)v67 = v88;
    struct s_7a0240_9 *v100 = (struct s_7a0240_9 *)runtime_newobject(&g_7c5260, v91, v89, v93, v92, v94) /* arguments inferred */;
    v100->field_0 = *(uint64_t*)v49;
    v100->field_8 = *(uint64_t*)v83;
    syscall___LazyProc__Call(g_18e3e88, v100, 2, 2) /* arguments inferred */;
    struct s_7a0240_10 *v101 = (struct s_7a0240_10 *)runtime_newobject(&g_7c5260) /* arguments inferred */;
    v101->field_0 = *(uint64_t*)v49;
    v101->field_8 = *(uint64_t*)v80;
    syscall___LazyProc__Call(g_18e3e88, v101, 2, 2) /* arguments inferred */;
    uint64_t v102 = runtime_newobject(&g_7c4960) /* arguments inferred */;
    *(uint64_t*)v102 = *(uint64_t*)v49;
    syscall___LazyProc__Call(g_18e3d88, v102, 1, 1) /* arguments inferred */;
    uint64_t v103 = runtime_newobject(&g_7c4960) /* arguments inferred */;
    *(uint64_t*)v103 = *(uint64_t*)v66;
    syscall___LazyProc__Call(g_18e3d90, v103, 1, 1) /* arguments inferred */;
    uint64_t v104 = runtime_newobject(&g_7c4960) /* arguments inferred */;
    *(uint64_t*)v104 = *(uint64_t*)v11;
    syscall___LazyProc__Call(g_18e3d90, v104, 1, 1) /* arguments inferred */;
    uint64_t v105 = runtime_newobject(&g_7c5260) /* arguments inferred */;
    *(uint64_t*)(v105 + 8) = *(uint64_t*)v22;
    syscall___LazyProc__Call(g_18e3e78, v105, 2, 2) /* arguments inferred */;
    return *(uint64_t*)v43;
}
