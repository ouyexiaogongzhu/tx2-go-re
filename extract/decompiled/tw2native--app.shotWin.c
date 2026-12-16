struct s_795460_1 {
    uint8_t pad_0[0x38];
    uint64_t field_38;
    uint64_t field_40;
};
struct s_795460_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_795460_3 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
struct s_795460_4 {
    uint8_t pad_0[0x38];
    uint64_t field_38;
    uint64_t field_40;
};
struct s_795460_5 {
    uint8_t pad_0[0x38];
    uint64_t field_38;
    uint64_t field_40;
};
// assumes: go_internal_amd64 at 27 calls with inferred arguments
uint64_t main___app__shotWin(uint64_t rax) {
    extern uint32_t g_193bc50;
    extern uint64_t g_18e3dd0, g_18e3d50, g_18e3d58, g_18e3e88, g_18e3e58, g_18e3dc0, g_18e4438, g_18e3d88, g_18e3e50;
    uint64_t v5, v12, v14;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    while (true) {
        v5 = v1 - 0xc8;
        if (v5 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_795a30 + 8);
        v1 = unknown_rsp_795a30;
        v2 = unknown_r14_795a30;
        v3 = unknown_rbp_795a30;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v6 = v1 + 8;
    *(uint64_t*)v6 = v4;
    uint64_t v8;
    uint64_t v7 = os_Getenv(&g_7fee78, 0xb, &rbx=v8) /* arguments inferred */;
    if (v8 == 0) return v7;
    uint64_t *v9 = *(uint64_t **)v6;
    if (v9[1] == 0) return v7;
    uint64_t v10 = v9[0x23];
    uint64_t v11 = v9[0x22];
    v12 = (!((v11 >> 63) & 1)) ? v10 : ((v11 << 1) >> 0x1f) + 0xdd7b17f80;
    uint64_t v13 = v1 - 0x110;
    *(uint64_t*)v13 = v8;
    *(uint64_t*)v5 = v7;
    if (v12 != 0) {
        v14 = v11;
    } else {
        uint32_t v15 = v11 & 0x3fffffff;
        v14 = v15;
        if (v15 == 0) {
            uint64_t v16 = v9[0x1a];
            v9[0x22] = v9[0x18];
            v9[0x23] = v9[0x19];
            if (g_193bc50 != 0) {
                runtime_gcWriteBarrier(v16, v9[0x18], v9[0x19], v9 + 0x24 /* 0x120 bytes */, v10) /* arguments inferred */;
            } else {
                v9[0x24] = v16;
            }
            return v16;
        }
    }
    int64_t v17 = time_Time_Sub(v9[0x18], v9[0x19], v9[0x1a], v11, v10, v9[0x24], v14, v12) /* arguments inferred */;
    if (v17 < 0x59682f00) return v17;
    uint64_t v18 = runtime_newobject(&g_7ef060) /* arguments inferred */;
    uint64_t v19 = v1 - 0xa0;
    *(uint64_t*)v19 = v18;
    uint64_t v20 = v1 - 0xf0;
    *(uint64_t*)v20 = 0x28;
    uint64_t v21 = v1 - 0xe8;
    *(uint64_t*)v21 = 0x20000100000000;
    *(uint64_t*)(v1 - 0xe0) = 0;
    uint64_t v22 = v1 - 0xd8;
    *(uint128_t*)v22 = unknown_xmm15_7955a6;
    struct s_795460_1 *v23 = (struct s_795460_1 *)*(uint64_t*)v6;
    *(uint32_t*)(v1 - 0xec) = v23->field_38;
    *(uint32_t*)v21 = 0 - v23->field_40;
    *(uint64_t*)v18 = *(uint64_t*)v20;
    *(uint128_t*)(v18 + 8) = *(uint128_t*)v21;
    *(uint128_t*)(v18 + 0x18) = *(uint128_t*)v22;
    uint64_t v24 = runtime_newobject(&g_7c4960) /* arguments inferred */;
    *(uint64_t*)v24 = *(uint64_t*)(*(uint64_t*)v6 + 8);
    uint64_t v25 = syscall___LazyProc__Call(g_18e3dd0, v24, 1, 1) /* arguments inferred */;
    uint64_t v26 = v1 - 0x118;
    *(uint64_t*)v26 = v25;
    uint64_t v27 = runtime_newobject(&g_7c4960) /* arguments inferred */;
    *(uint64_t*)v27 = *(uint64_t*)v26;
    uint64_t v28 = syscall___LazyProc__Call(g_18e3d50, v27, 1, 1) /* arguments inferred */;
    uint64_t v29 = v1 - 0x108;
    *(uint64_t*)v29 = v28;
    uint64_t v30 = runtime_newobject(&g_7c3640) /* arguments inferred */;
    uint64_t v31 = v1 - 0xa8;
    *(uint64_t*)v31 = v30;
    uint64_t v32 = v1 - 0xb0;
    *(uint64_t*)v32 = *(uint64_t*)v19;
    uint64_t v33 = v1 - 0xb8;
    *(uint64_t*)v33 = v30;
    uint64_t *v34 = (uint64_t *)runtime_newobject(&g_7c6220) /* arguments inferred */;
    *v34 = *(uint64_t*)v29;
    v34[1] = *(uint64_t*)v32;
    v34[2] = 0;
    v34[3] = *(uint64_t*)v33;
    *(uint128_t*)(v34 + 4 /* 0x20 bytes */) = unknown_xmm15_7956b0;
    uint64_t v35 = syscall___LazyProc__Call(g_18e3d58, v34, 6, 6) /* arguments inferred */;
    if (v35 == 0 || *(uint64_t*)(*(uint64_t*)v31) == 0) {
        uint64_t v36 = v1 - 0x98;
        *(uint128_t*)v36 = unknown_xmm15_7956f7;
        *(uint64_t*)v36 = (uint64_t)&g_7c3440;
        *(uint64_t*)(v1 - 0x90) = (uint64_t)&g_aaabd0;
        return fmt_Fprintln(&g_aab880, g_18e4438, v36, 1, 1) /* arguments inferred */;
    }
    uint64_t v37 = v1 - 0x100;
    *(uint64_t*)v37 = v35;
    struct s_795460_2 *v38 = (struct s_795460_2 *)runtime_newobject(&g_7c5260) /* arguments inferred */;
    v38->field_0 = *(uint64_t*)v29;
    v38->field_8 = *(uint64_t*)v37;
    syscall___LazyProc__Call(g_18e3e88, v38, 2, 2) /* arguments inferred */;
    struct s_795460_3 *v39 = (struct s_795460_3 *)runtime_newobject(&g_7c57a0) /* arguments inferred */;
    v39->field_0 = *(uint64_t*)(*(uint64_t*)v6 + 8);
    v39->field_8 = *(uint64_t*)v29;
    v39->field_10 = 2;
    syscall___LazyProc__Call(g_18e3e58, v39, 3, 3, v39) /* arguments inferred */;
    syscall___LazyProc__Call(g_18e3dc0, 0, 0, 0) /* arguments inferred */;
    uint64_t v40 = *(uint64_t*)(*(uint64_t*)v31);
    uint64_t v41 = v1 - 0xc0;
    *(uint64_t*)v41 = v40;
    struct s_795460_4 *v42 = (struct s_795460_4 *)*(uint64_t*)v6;
    uint64_t v43 = (v42->field_38 * v42->field_40) << 2;
    uint64_t v44 = v1 - 0xf8;
    *(uint64_t*)v44 = v43;
    runtime_unsafeslice(&g_7c35c0, v40, v43) /* arguments inferred */;
    uint64_t v45 = v1 - 0x48;
    *(uint128_t*)v45 = unknown_xmm15_795840;
    uint64_t v46 = v1 - 0x38;
    *(uint128_t*)v46 = unknown_xmm15_795840;
    uint64_t v47 = v1 - 0x28;
    *(uint128_t*)v47 = unknown_xmm15_795840;
    *(uint128_t*)(v1 - 0x18) = unknown_xmm15_795840;
    struct s_795460_5 *v48 = (struct s_795460_5 *)*(uint64_t*)v6;
    *(uint64_t*)v45 = v48->field_38;
    *(uint64_t*)(v1 - 0x40) = v48->field_40;
    *(uint64_t*)v46 = *(uint64_t*)v41;
    *(uint64_t*)(v1 - 0x30) = *(uint64_t*)v44;
    *(uint64_t*)v47 = *(uint64_t*)v44;
    uint64_t v49 = v1 - 0x68;
    *(uint128_t*)v49 = unknown_xmm15_795840;
    uint64_t v50 = v1 - 0x58;
    *(uint128_t*)v50 = unknown_xmm15_795840;
    *(uint64_t*)v49 = (uint64_t)&g_7c3440;
    *(uint64_t*)(v1 - 0x60) = (uint64_t)&g_aaabe0;
    uint64_t v51 = runtime_convTstring(*(uint64_t*)v5, *(uint64_t*)v13, (uint64_t)&g_7c3440) /* arguments inferred */;
    *(uint64_t*)v50 = (uint64_t)&g_7c3440;
    *(uint64_t*)(v1 - 0x50) = v51;
    uint64_t v53;
    uint64_t v52;
    fmt_Fprintln(&g_aab880, g_18e4438, v49, 2, 2, &rdi=v53, &rsi=v52) /* arguments inferred */;
    uint64_t v55;
    uint64_t v54 = main_savePNG(v45, *(uint64_t*)v5, *(uint64_t*)v13, /*?*/ v53, /*?*/ v52, &rbx=v55) /* arguments inferred */;
    bool v56 = v54 == 0;
    if (!v56) {
        uint64_t v57 = v1 - 0x88;
        *(uint128_t*)v57 = unknown_xmm15_795940;
        uint64_t v58 = v1 - 0x78;
        *(uint128_t*)v58 = unknown_xmm15_795940;
        *(uint64_t*)v57 = (uint64_t)&g_7c3440;
        *(uint64_t*)(v1 - 0x80) = (uint64_t)&g_aaabf0;
        if (!v56) v54 = *(uint64_t*)(v54 + 8);
        *(uint64_t*)v58 = v54;
        *(uint64_t*)(v1 - 0x70) = v55;
        fmt_Fprintln(&g_aab880, g_18e4438, v57, 2, 2) /* arguments inferred */;
    }
    uint64_t v59 = runtime_newobject(&g_7c4960) /* arguments inferred */;
    *(uint64_t*)v59 = *(uint64_t*)v29;
    syscall___LazyProc__Call(g_18e3d88, v59, 1, 1) /* arguments inferred */;
    uint64_t v60 = runtime_newobject(&g_7c4960) /* arguments inferred */;
    return syscall___LazyProc__Call(g_18e3e50, v60, 1, 1) /* arguments inferred */;
}
