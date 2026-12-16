struct s_87f020_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_87f020_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_87f020_3 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_87f020_4 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_87f020_5 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 50 calls with inferred arguments
uint64_t main_main() {
    extern uint32_t g_d840a0;
    extern uint64_t g_d2b188, g_d2d6b8, g_d2d6b0, g_d2d6c0, g_d2b960, g_d1e4b0, g_d2b970;
    uint64_t v4, v27;
    uint64_t *v105;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    while (true) {
        v4 = v1 - 0x128;
        if (v4 > *(uint64_t*)(v2 + 0x10)) break;
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_87f90d;
        v2 = unknown_r14_87f90d;
        v3 = unknown_rbp_87f90d;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = v1 - 0x10;
    *(uint64_t*)v5 = 0;
    uint64_t v6 = v1 - 0x169;
    *(uint8_t*)v6 = 0;
    uint64_t v7 = tx2_internal_console_Enable(/* unknown arguments */);
    *(uint64_t*)v5 = v7;
    *(uint8_t*)v6 = 1;
    tx2_internal_console_StartDisclaimer(v7) /* arguments inferred */;
    *(uint64_t*)v4 = flag___FlagSet__String(g_d2b188, &g_8f5576, 6, &g_8fabe6, 0xf, &g_917654, 0x47) /* arguments inferred */;
    uint64_t v8 = flag___FlagSet__String(g_d2b188, &g_8f53c6, 6, &g_8f9e26, 0xe, &g_918157, 0x52) /* arguments inferred */;
    uint64_t v9 = v1 - 0x130;
    *(uint64_t*)v9 = v8;
    uint64_t v10 = flag___FlagSet__Bool(g_d2b188, &g_8f5450, 6, 0, &g_90e9a6, 0x21) /* arguments inferred */;
    uint64_t v11 = g_d2d6b8;
    uint64_t v12 = g_d2d6b0;
    uint64_t v13 = g_d2d6c0;
    if (v11 < 1) {
        runtime_panicSliceB(1, v13, v11) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v14 = v1 - 0x138;
    *(uint64_t*)v14 = v10;
    flag___FlagSet__Parse(g_d2b188, v12 + ((uint32_t)(uint64_t)((int64_t)(0 - (v13 - 1)) >> 63) & 0x10), v11 - 1, v13 - 1, v13 - 1) /* arguments inferred */;
    uint64_t v15 = v1 - 0x50;
    *(uint128_t*)v15 = unknown_xmm15_87f160;
    uint64_t v16 = v1 - 0x40;
    *(uint128_t*)v16 = unknown_xmm15_87f160;
    uint64_t v17 = v1 - 0x30;
    *(uint128_t*)v17 = unknown_xmm15_87f160;
    uint64_t v18 = v1 - 0x20;
    *(uint128_t*)v18 = unknown_xmm15_87f160;
    *(uint64_t*)v15 = (uint64_t)&g_8f57de;
    *(uint64_t*)(v1 - 0x48) = 7;
    struct s_87f020_1 *v19 = (struct s_87f020_1 *)*(uint64_t*)v4;
    uint64_t v20 = v19->field_8;
    *(uint64_t*)v16 = v19->field_0;
    *(uint64_t*)(v1 - 0x38) = v20;
    *(uint64_t*)v17 = (uint64_t)&g_8f57d7;
    *(uint64_t*)(v1 - 0x28) = 7;
    struct s_87f020_2 *v21 = (struct s_87f020_2 *)*(uint64_t*)v9;
    uint64_t v22 = v21->field_8;
    *(uint64_t*)v18 = v21->field_0;
    *(uint64_t*)(v1 - 0x18) = v22;
    uint64_t v23 = 0;
    while (true) {
        uint64_t v24 = v1 - 0x148;
        *(uint64_t*)v24 = v23;
        uint64_t v25 = v1 - 0xe8;
        *(uint64_t*)v25 = v15;
        uint64_t v26 = v1 - 0xb0;
        runtime_typedmemmove(&g_8a3040, v26, v15) /* arguments inferred */;
        uint64_t v28;
        v27 = tx2_internal_config_ValidateExternalIP(*(uint64_t*)v26, *(uint64_t*)(v1 - 0xa8), *(uint64_t*)(v1 - 0xa0), *(uint64_t*)(v1 - 0x98), &rbx=v28) /* arguments inferred */;
        bool v29 = v27 == 0;
        if (!v29) {
            uint64_t v30 = v1 - 0x90;
            *(uint128_t*)v30 = unknown_xmm15_87f260;
            uint64_t v31 = v1 - 0x80;
            *(uint128_t*)v31 = unknown_xmm15_87f260;
            *(uint64_t*)v30 = (uint64_t)&g_8a0de0;
            *(uint64_t*)(v1 - 0x88) = (uint64_t)&g_a26d40;
            if (!v29) v27 = *(uint64_t*)(v27 + 8);
            *(uint64_t*)v31 = v27;
            *(uint64_t*)(v1 - 0x78) = v28;
            uint64_t v32;
            uint64_t v33;
            uint64_t v34;
            uint64_t v35;
            uint64_t v36;
            fmt_Fprintln(&g_a28140, g_d2b960, v30, 2, 2, (uint64_t)&g_a26d40, &rbx=v32, &rcx=v33, &rdi=v34, &rsi=v35, &r8=v36) /* arguments inferred */;
            tx2_internal_console_Exit(2, /*?*/ v32, /*?*/ v33, /*?*/ v34, /*?*/ v35, /*?*/ v36) /* arguments inferred */;
        }
        v23 = *(uint64_t*)v24 + 1;
        if ((int64_t)v23 >= 2) break;
        v15 = *(uint64_t*)v25 + 0x20;
    }
    struct s_87f020_3 *v37 = (struct s_87f020_3 *)*(uint64_t*)v4;
    main_splitHostPort(v37->field_0, v37->field_8, v37) /* arguments inferred */;
    uint64_t v38 = v1 - 0x90;
    *(uint128_t*)v38 = unknown_xmm15_87f300;
    uint64_t v39 = v1 - 0x80;
    *(uint128_t*)v39 = unknown_xmm15_87f300;
    *(uint64_t*)v38 = (uint64_t)&g_8a0de0;
    *(uint64_t*)(v1 - 0x88) = (uint64_t)&g_a26d50;
    uint64_t v40 = runtime_convT64(/* unknown arguments */);
    *(uint64_t*)v39 = (uint64_t)&g_8a0560;
    *(uint64_t*)(v1 - 0x78) = v40;
    uint64_t v42;
    uint64_t v41 = fmt_Sprintf(&g_8f47a6, 5, v38, 2, 2, &rbx=v42) /* arguments inferred */;
    struct s_87f020_4 *v43 = (struct s_87f020_4 *)*(uint64_t*)v4;
    v43->field_8 = v42;
    if (g_d840a0 != 0) {
        runtime_gcWriteBarrier(v41) /* arguments inferred */;
    } else {
        v43->field_0 = v41;
    }
    uint64_t v45;
    uint64_t v46;
    uint64_t v44 = main_splitHostPort(v43->field_0, v43->field_8, &rbx=v45, &rcx=v46) /* arguments inferred */;
    uint64_t v47 = v1 - 0x108;
    *(uint64_t*)v47 = v44;
    uint64_t v48 = v1 - 0x158;
    *(uint64_t*)v48 = v45;
    uint64_t v49 = v1 - 0x160;
    *(uint64_t*)v49 = v46;
    uint64_t v51;
    uint64_t v52;
    uint64_t v53;
    uint64_t v50 = io_fs_Sub(&g_a284e0, g_d1e4b0, &g_8f40e2, 3, &rbx=v51, &rcx=v52, &rdi=v53) /* arguments inferred */;
    uint64_t v54 = v1 - 0xf0;
    *(uint64_t*)v54 = v50;
    uint64_t v55 = v1 - 0x118;
    *(uint64_t*)v55 = v51;
    bool v56 = v52 == 0;
    if (!v56) {
        uint64_t v57 = v1 - 0xd0;
        *(uint128_t*)v57 = unknown_xmm15_87f3d4;
        if (!v56) v52 = *(uint64_t*)(v52 + 8);
        *(uint64_t*)v57 = v52;
        *(uint64_t*)(v1 - 0xc8) = v53;
        log_Fatalf(&g_90b994, 0x1c, v57, 1, 1) /* arguments inferred */;
    }
    uint64_t v58 = runtime_newobject(&g_8d5640) /* arguments inferred */;
    uint64_t v59 = v1 - 0x140;
    *(uint64_t*)v59 = v58;
    uint64_t v60 = v1 - 0xe0;
    *(uint128_t*)v60 = unknown_xmm15_87f436;
    *(uint64_t*)v60 = *(uint64_t*)v54;
    *(uint64_t*)(v1 - 0xd8) = *(uint64_t*)v55;
    uint64_t v62;
    uint64_t v63;
    uint64_t v61 = runtime_convT(&g_8c0d40, v60, *(uint64_t*)v55, &rbx=v62, &rcx=v63) /* arguments inferred */;
    uint64_t v64 = v1 - 0xf8;
    *(uint64_t*)v64 = v61;
    uint64_t v65 = runtime_newobject(&g_8bbd20, /*?*/ v62, /*?*/ v63) /* arguments inferred */;
    *(uint64_t*)v65 = (uint64_t)&g_a28800;
    if (g_d840a0 != 0) {
        v65 = runtime_gcWriteBarrierDX(v65) /* arguments inferred */;
    } else {
        *(uint64_t*)(v65 + 8) = *(uint64_t*)v64;
    }
    uint64_t v66;
    uint64_t v67;
    uint64_t v68;
    uint64_t v69;
    net_http___ServeMux__Handle(*(uint64_t*)v59, &g_8f3b51, 1, &g_a28000, v65, &rbx=v66, &rcx=v67, &rdi=v68, &rsi=v69) /* arguments inferred */;
    uint64_t *v70 = (uint64_t *)runtime_newobject(&g_8c81e0, /*?*/ v66, /*?*/ v67, /*?*/ v68, /*?*/ v69) /* arguments inferred */;
    *v70 = (uint64_t)main_main_func1 /* 0x87fa40 */;
    v70[2] = *(uint64_t*)v48;
    if (g_d840a0 != 0) {
        v70 = (uint64_t *)runtime_gcWriteBarrierR8(v70) /* arguments inferred */;
    } else {
        v70[1] = *(uint64_t*)v47;
    }
    v70[3] = *(uint64_t*)v49;
    if (v70 == 0) {
        runtime_gopanic(0x8a0de0, 0xa26d60) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v71;
    uint64_t v72;
    uint64_t v73;
    uint64_t v74;
    net_http___ServeMux__Handle(*(uint64_t*)v59, &g_8f3e5d, 3, &g_a28620, v70, &rbx=v71, &rcx=v72, &rdi=v73, &rsi=v74) /* arguments inferred */;
    uint64_t v75 = runtime_newobject(&g_8bde20, /*?*/ v71, /*?*/ v72, /*?*/ v73, /*?*/ v74) /* arguments inferred */;
    *(uint64_t*)v75 = (uint64_t)main_main_func2 /* 0x87f980 */;
    if (g_d840a0 != 0) {
        v75 = runtime_gcWriteBarrierDX(v75) /* arguments inferred */;
    } else {
        *(uint64_t*)(v75 + 8) = *(uint64_t*)v4;
    }
    if (v75 == 0) {
        runtime_gopanic(0x8a0de0, 0xa26d60) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v76;
    uint64_t v77;
    uint64_t v78;
    net_http___ServeMux__Handle(*(uint64_t*)v59, &g_8f6a62, 9, &g_a28620, v75, &rcx=v76, &rdi=v77, &rsi=v78) /* arguments inferred */;
    struct s_87f020_5 *v79 = (struct s_87f020_5 *)*(uint64_t*)v9;
    uint64_t v81;
    uint64_t v82;
    uint64_t v83;
    uint64_t v84;
    uint64_t v85;
    uint64_t v80 = main_listenFirst(v79->field_0, v79->field_8, /*?*/ v76, /*?*/ v77, /*?*/ v78, &rbx=v81, &rcx=v82, &rdi=v83, &rsi=v84, &r8=v85) /* arguments inferred */;
    *(uint64_t*)v54 = v80;
    uint64_t v86 = v1 - 0x110;
    *(uint64_t*)v86 = v81;
    bool v87 = v84 == 0;
    if (!v87) {
        *(uint64_t*)(v1 - 0x150) = v83;
        *(uint64_t*)(v1 - 0x100) = v82;
        uint64_t v88 = v1 - 0xd0;
        *(uint128_t*)v88 = unknown_xmm15_87f5d5;
        if (!v87) v84 = *(uint64_t*)(v84 + 8);
        *(uint64_t*)v88 = v84;
        *(uint64_t*)(v1 - 0xc8) = v85;
        log_Fatalf(&g_8fcfdc, 0x10, v88, 1, 1) /* arguments inferred */;
    }
    uint64_t v90;
    uint64_t v89 = runtime_concatstring2(0, &g_8f5ced, 7, &rbx=v90) /* arguments inferred */;
    uint64_t v91 = v1 - 0x120;
    *(uint64_t*)v91 = v89;
    uint64_t v92 = v1 - 0x168;
    *(uint64_t*)v92 = v90;
    fmt_Fprintf(&g_a28140, g_d2b970, &g_90d87e, 0x20, 0, 0, 0) /* arguments inferred */;
    uint64_t v93 = v1 - 0x70;
    *(uint128_t*)v93 = unknown_xmm15_87f698;
    uint64_t v94 = v1 - 0x60;
    *(uint128_t*)v94 = unknown_xmm15_87f698;
    uint64_t v95 = runtime_convTstring(*(uint64_t*)v47, *(uint64_t*)v48) /* arguments inferred */;
    *(uint64_t*)v93 = (uint64_t)&g_8a0de0;
    *(uint64_t*)(v1 - 0x68) = v95;
    uint64_t v96 = runtime_convT64(*(uint64_t*)v49) /* arguments inferred */;
    *(uint64_t*)v94 = (uint64_t)&g_8a0560;
    *(uint64_t*)(v1 - 0x58) = v96;
    fmt_Fprintf(&g_a28140, g_d2b970, &g_900f59, 0x14, v93, 2, 2) /* arguments inferred */;
    uint64_t v97 = v1 - 0xc0;
    *(uint128_t*)v97 = unknown_xmm15_87f728;
    uint64_t v98 = runtime_convTstring(*(uint64_t*)v91, *(uint64_t*)v92) /* arguments inferred */;
    *(uint64_t*)v97 = (uint64_t)&g_8a0de0;
    *(uint64_t*)(v1 - 0xb8) = v98;
    fmt_Fprintf(&g_a28140, g_d2b970, &g_8fbc6c, 0x10, v97, 1, 1) /* arguments inferred */;
    uint64_t v99;
    uint64_t v100;
    uint64_t v101;
    uint64_t v102;
    uint64_t v103;
    uint64_t v104;
    fmt_Fprintf(&g_a28140, g_d2b970, &g_907df7, 0x19, 0, 0, 0, &rbx=v99, &rcx=v100, &rdi=v101, &rsi=v102, &r8=v103, &r9=v104) /* arguments inferred */;
    if (*(uint8_t*)(*(uint64_t*)v14) == 0) {
        v105 = (uint64_t *)runtime_newobject(&g_8bdda0, /*?*/ v99, /*?*/ v100, /*?*/ v101, /*?*/ v102, /*?*/ v103, /*?*/ v104) /* arguments inferred */;
        *v105 = (uint64_t)main_main_func3 /* 0x87f920 */;
        v105[2] = *(uint64_t*)v92;
        if (g_d840a0 != 0) {
            v105 = (uint64_t *)runtime_gcWriteBarrierCX(v105) /* arguments inferred */;
        } else {
            v105[1] = *(uint64_t*)v91;
        }
        runtime_newproc(v105) /* arguments inferred */;
    }
    uint64_t v106 = runtime_newobject(&g_8ec5e0) /* arguments inferred */;
    *(uint64_t*)(v106 + 0x10) = (uint64_t)&g_a27f60;
    if (g_d840a0 != 0) {
        v106 = runtime_gcWriteBarrierDX(v106) /* arguments inferred */;
    } else {
        *(uint64_t*)(v106 + 0x18) = *(uint64_t*)v59;
    }
    uint64_t v108;
    uint64_t v107 = net_http___Server__Serve(v106, *(uint64_t*)v54, *(uint64_t*)v86, &rbx=v108) /* arguments inferred */;
    bool v109 = v107 == 0;
    if (!v109) {
        uint64_t v110 = v1 - 0xd0;
        *(uint128_t*)v110 = unknown_xmm15_87f857;
        if (!v109) v107 = *(uint64_t*)(v107 + 8);
        *(uint64_t*)v110 = v107;
        *(uint64_t*)(v1 - 0xc8) = v108;
        log_Fatalf(0x8fcfcc, 0x10, v110, 1, 1) /* arguments inferred */;
    }
    *(uint8_t*)v6 = 0;
    uint64_t v111 = *(uint64_t*)(*(uint64_t*)v5);
    return ((uint64_t (*)())v111)(v111) /* arguments inferred */;
}
