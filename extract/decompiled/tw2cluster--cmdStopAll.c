struct s_5272c0_1 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
};
struct s_5272c0_2 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
};
// assumes: go_internal_amd64 at 30 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main_cmdStopAll(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi) {
    extern uint32_t g_6c06f0;
    extern uint64_t g_66b1a0, g_66b190;
    uint64_t v58, v60, v67, v75;
    flags_t v68;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    uint64_t v6 = rsi;
    uint64_t v7 = rdi;
    uint64_t v8 = rcx;
    uint128_t v9 = xmm15;
    while (v1 - 0xc0 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v8;
        *(uint64_t*)(v1 + 0x20) = v7;
        *(uint64_t*)(v1 + 0x28) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_527875 + 8);
        v5 = *(uint64_t*)(unknown_rsp_527875 + 0x10);
        v8 = *(uint64_t*)(unknown_rsp_527875 + 0x18);
        v7 = *(uint64_t*)(unknown_rsp_527875 + 0x20);
        v6 = *(uint64_t*)(unknown_rsp_527875 + 0x28);
        v1 = unknown_rsp_527875;
        v2 = unknown_r14_527875;
        v3 = unknown_rbp_527875;
        v9 = unknown_xmm15_527875;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v10 = v1 + 8;
    *(uint64_t*)v10 = v4;
    uint64_t v11 = v1 + 0x10;
    *(uint64_t*)v11 = v5;
    uint64_t v12 = v1 + 0x28;
    *(uint64_t*)v12 = v6;
    uint64_t v13 = v1 + 0x20;
    *(uint64_t*)v13 = v7;
    uint64_t v14 = v1 + 0x18;
    *(uint64_t*)v14 = v8;
    uint64_t v15 = v1 - 0x38;
    uint64_t v16 = *(uint64_t*)(v4 + 8);
    uint64_t v17 = *(uint64_t*)(v4 + 0x10);
    *(uint128_t*)v15 = v9;
    uint64_t v18 = v1 - 0x28;
    *(uint128_t*)v18 = v9;
    uint64_t v19 = v1 - 0x18;
    *(uint128_t*)v19 = v9;
    *(uint64_t*)v15 = v16;
    uint64_t v20 = v1 - 0x30;
    *(uint64_t*)v20 = v17;
    *(uint64_t*)v18 = (uint64_t)&g_5631d6;
    uint64_t v21 = v1 - 0x20;
    *(uint64_t*)v21 = 3;
    *(uint64_t*)v19 = (uint64_t)&g_56596c;
    uint64_t v22 = v1 - 0x10;
    *(uint64_t*)v22 = 0xf;
    uint64_t v24;
    uint64_t v23 = path_filepath_Join(v15, 3, 3, v7, v6, (uint64_t)&g_56596c, &rbx=v24) /* arguments inferred */;
    uint64_t v25 = v1 - 0xb0;
    *(uint64_t*)v25 = v23;
    uint64_t v26 = v1 - 0x100;
    *(uint64_t*)v26 = v24;
    uint64_t v27 = path_filepath_Dir(v23) /* arguments inferred */;
    uint64_t v28 = os_MkdirAll(v27) /* arguments inferred */;
    if (v28 == 0) {
        uint64_t v29 = time_Now(v28) /* arguments inferred */;
        uint64_t v30 = time_Time_Format(v29) /* arguments inferred */;
        uint64_t v31 = runtime_concatstring2(v1 - 0xd8, v30) /* arguments inferred */;
        uint64_t v32 = runtime_stringtoslicebyte(0, v31) /* arguments inferred */;
        v28 = os_WriteFile(*(uint64_t*)v25, *(uint64_t*)v26, v32) /* arguments inferred */;
    }
    uint64_t v33 = time_Now(v28) /* arguments inferred */;
    uint64_t v35;
    uint64_t v36;
    uint64_t v34 = time_Time_Add(v33, &rbx=v35, &rcx=v36) /* arguments inferred */;
    *(uint64_t*)(v1 - 0xe0) = v34;
    *(uint64_t*)(v1 - 0xe8) = v35;
    *(uint64_t*)(v1 - 0xa0) = v36;
    while (true) {
        uint64_t v37 = time_Now(v34) /* arguments inferred */;
        if ((uint8_t)time_Time_Before(v37) /* arguments inferred */ == 0) break;
        struct s_5272c0_1 *v38 = (struct s_5272c0_1 *)*(uint64_t*)v10;
        uint64_t v39 = v38->field_8;
        uint64_t v40 = v38->field_10;
        *(uint128_t*)v15 = unknown_xmm15_527460;
        *(uint128_t*)v18 = unknown_xmm15_527460;
        *(uint128_t*)v19 = unknown_xmm15_527460;
        *(uint64_t*)v15 = v39;
        *(uint64_t*)v20 = v40;
        *(uint64_t*)v18 = (uint64_t)&g_5631d6;
        *(uint64_t*)v21 = 3;
        *(uint64_t*)v19 = (uint64_t)&g_56597b;
        *(uint64_t*)v22 = 0xf;
        uint64_t v42;
        uint64_t v45;
        uint64_t v44;
        uint64_t v43;
        uint64_t v41 = path_filepath_Join(v15, 3, 3, (uint64_t)&g_56597b, (uint64_t)&g_5631d6, &rbx=v42, &rcx=v45, &rdi=v44, &rsi=v43) /* arguments inferred */;
        uint64_t v46;
        os_Stat(v41, /*?*/ v42, /*?*/ v45, /*?*/ v44, /*?*/ v43, &rcx=v46) /* arguments inferred */;
        if (v46 != 0) break;
        v34 = time_Sleep(0xbebc200) /* arguments inferred */;
    }
    struct s_5272c0_2 *v47 = (struct s_5272c0_2 *)*(uint64_t*)v10;
    uint64_t v48 = v47->field_8;
    uint64_t v49 = v47->field_10;
    *(uint128_t*)v15 = unknown_xmm15_527460;
    *(uint128_t*)v18 = unknown_xmm15_527460;
    *(uint128_t*)v19 = unknown_xmm15_527460;
    *(uint64_t*)v15 = v48;
    *(uint64_t*)v20 = v49;
    *(uint64_t*)v18 = (uint64_t)&g_5631d6;
    *(uint64_t*)v21 = 3;
    *(uint64_t*)v19 = (uint64_t)&g_56597b;
    *(uint64_t*)v22 = 0xf;
    uint64_t v51;
    uint64_t v52;
    uint64_t v50 = path_filepath_Join(v15, 3, 3, &rbx=v51, &rcx=v52) /* arguments inferred */;
    uint64_t v53;
    os_Stat(v50, /*?*/ v51, /*?*/ v52, &rcx=v53) /* arguments inferred */;
    if (v53 == 0) {
        uint64_t v54 = v1 - 0x88;
        *(uint128_t*)v54 = unknown_xmm15_52758f;
        *(uint64_t*)v54 = (uint64_t)&g_53b540;
        *(uint64_t*)(v1 - 0x80) = (uint64_t)&g_59cac8;
        fmt_Fprintln(&g_59d468, g_66b1a0, v54, 1, 1, (uint64_t)&g_59cac8) /* arguments inferred */;
    } else {
        uint64_t v55 = v1 - 0x98;
        *(uint128_t*)v55 = unknown_xmm15_52758f;
        *(uint64_t*)v55 = (uint64_t)&g_53b540;
        *(uint64_t*)(v1 - 0x90) = (uint64_t)&g_59cad8;
        fmt_Fprintln(&g_59d468, g_66b1a0, v55, 1, 1, (uint64_t)&g_59cad8) /* arguments inferred */;
    }
    uint64_t v57;
    uint64_t v56 = strings_TrimSpace(*(uint64_t*)v13, *(uint64_t*)v12, &rbx=v57) /* arguments inferred */;
    if (v57 != 0) {
        v58 = v1 - 0x58;
        *(uint128_t*)v58 = unknown_xmm15_527641;
        uint64_t v59 = v1 - 0x48;
        *(uint128_t*)v59 = unknown_xmm15_527641;
        *(uint64_t*)v58 = (uint64_t)&g_56362f;
        *(uint64_t*)(v1 - 0x50) = 6;
        *(uint64_t*)v59 = v56;
        *(uint64_t*)(v1 - 0x40) = v57;
        v60 = 2;
    } else {
        v60 = 0;
        v58 = 0;
    }
    uint64_t v61 = v1 - 0x68;
    *(uint128_t*)v61 = unknown_xmm15_527641;
    *(uint64_t*)v61 = (uint64_t)&g_5633ad;
    *(uint64_t*)(v1 - 0x60) = 4;
    uint64_t v62 = v60 + 1;
    uint64_t v63 = v1 - 0xf0;
    *(uint64_t*)v63 = v62;
    flags_t v64 = __flags_x86_subtract_subtract64(v62, 1);
    if (v62 > 1) {
        uint64_t v65 = v1 - 0x108;
        *(uint64_t*)v65 = v60;
        uint64_t v66 = v1 - 0xb8;
        *(uint64_t*)v66 = v58;
        v61 = runtime_growslice(&g_53b540, v61, 1, 1, v62, &rcx=v67) /* arguments inferred */;
        v62 = *(uint64_t*)v63;
        v60 = *(uint64_t*)v65;
        v58 = *(uint64_t*)v66;
        v68 = __flags_x86_subtract_subtract64(v62, 1);
    } else {
        v68 = v64;
        v67 = 1;
    }
    if (__x86_cond_b(v68)) {
        runtime_panicSliceB(1, v61, v62) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v69 = v1 - 0xf8;
    *(uint64_t*)v69 = v67;
    uint64_t v70 = v1 - 0xa8;
    *(uint64_t*)v70 = v61;
    uint64_t v71 = ((uint32_t)(uint64_t)((int64_t)(0 - (v67 - 1)) >> 63) & 0x10) + v61;
    uint64_t v72;
    runtime_typedslicecopy(&g_53b540, v71, v60, v58, v60, v71, &r8=v72) /* arguments inferred */;
    uint64_t *v73 = (uint64_t *)os_exec_Command(*(uint64_t*)v11, *(uint64_t*)v14, *(uint64_t*)v70, *(uint64_t*)v63, *(uint64_t*)v69, /*?*/ v72) /* arguments inferred */;
    uint64_t v74 = g_66b1a0;
    v73[0xc] = (uint64_t)&g_59d468;
    if (g_6c06f0 != 0) {
        v73 = (uint64_t *)runtime_gcWriteBarrierDX(v73, &r8=v75) /* arguments inferred */;
    } else {
        v73[0xd] = v74;
        v75 = (uint64_t)&g_59d468;
    }
    uint64_t v76 = g_66b190;
    v73[0xe] = v75;
    if (g_6c06f0 != 0) {
        v73 = (uint64_t *)runtime_gcWriteBarrierCX(v73) /* arguments inferred */;
    } else {
        v73[0xf] = v76;
    }
    uint64_t v78;
    uint64_t v77 = os_exec___Cmd__Run(v73, &rbx=v78) /* arguments inferred */;
    bool v79 = v77 == 0;
    if (v79) return;
    uint64_t v80 = v1 - 0x78;
    *(uint128_t*)v80 = unknown_xmm15_5277d9;
    if (!v79) v77 = *(uint64_t*)(v77 + 8);
    *(uint64_t*)v80 = v77;
    *(uint64_t*)(v1 - 0x70) = v78;
    fmt_Fprintf(&g_59d468, g_66b190, &g_56a156, 0x1c, v80, 1, 1) /* arguments inferred */;
    tx2_internal_console_Exit(1) /* arguments inferred */;
}
