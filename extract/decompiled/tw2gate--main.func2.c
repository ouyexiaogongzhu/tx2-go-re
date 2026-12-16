// assumes: go_internal_amd64 at 42 calls with inferred arguments
uint64_t main_main_func2(uint64_t rax, uint64_t rbx) {
    extern uint32_t g_1726780;
    extern uint64_t g_1725bf8, g_16b3e08, g_16b3e00;
    uint64_t v8, v52;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    uint64_t v6 = rdx;
    uint128_t v7 = xmm15;
    while (true) {
        v8 = v1 - 0x200;
        if (v8 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        runtime_morestack(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_aefba0 + 8);
        v4 = *(uint64_t*)(unknown_rsp_aefba0 + 0x10);
        v1 = unknown_rsp_aefba0;
        v2 = unknown_r14_aefba0;
        v3 = unknown_rbp_aefba0;
        v6 = unknown_rdx_aefba0;
        v7 = unknown_xmm15_aefba0;
    }
    uint64_t v9 = v1 - 8;
    *(uint64_t*)v9 = v3;
    uint64_t v10 = v1 - 0x10;
    *(uint64_t*)v10 = 0;
    uint64_t v11 = v1 + 0x10;
    *(uint64_t*)v11 = v4;
    uint64_t v12 = v1 + 8;
    *(uint64_t*)v12 = v5;
    uint64_t v13 = v1 - 0x205;
    *(uint8_t*)v13 = 0;
    uint64_t v14 = *(uint64_t*)(v6 + 8);
    uint64_t v15 = v1 - 0x1d0;
    *(uint64_t*)v15 = *(uint64_t*)(v6 + 0x20);
    uint32_t v16 = *(uint32_t*)(v6 + 0x18);
    uint64_t v17 = v1 - 0x204;
    *(uint32_t*)v17 = v16;
    *(uint64_t*)v8 = *(uint64_t*)(v6 + 0x30);
    uint64_t v18 = *(uint64_t*)(v6 + 0x10);
    uint64_t v19 = v1 - 0x1c0;
    *(uint64_t*)v19 = *(uint64_t*)(v6 + 0x38);
    uint64_t v20 = v1 - 0x1e8;
    *(uint64_t*)v20 = *(uint64_t*)(v6 + 0x40);
    uint64_t v21 = v1 - 0x206;
    *(uint8_t*)v21 = *(uint8_t*)(v6 + 0x28);
    uint32_t v22 = *(uint32_t*)v14;
    bool v23 = v22 == 0;
    uint64_t v24 = v23 ? 0 : (uint64_t)v22;
    *(uint32_t*)v14 = v23 ? 1 : v22;
    if (!v23) {
        uint64_t v25 = v1 - 0x1b8;
        *(uint64_t*)v25 = v14;
        *(uint64_t*)(v1 - 0x1e0) = v18;
        v24 = sync___Mutex__lockSlow(v14, v4, v16) /* arguments inferred */;
        v14 = *(uint64_t*)v25;
        v7 = unknown_xmm15_aef4a0;
    }
    uint64_t v26 = v1 - 0x1b0;
    *(uint128_t*)v26 = v7;
    *(uint64_t*)v26 = (uint64_t)main_main_func2_1 /* 0xaefbc0 */;
    *(uint64_t*)(v1 - 0x1a8) = v14;
    *(uint64_t*)v10 = v26;
    *(uint8_t*)v13 = 1;
    uint64_t v27 = v1 - 0xf0;
    uint64_t v28 = v1 - 0x290;
    *(uint64_t*)v28 = v9;
    sub_465530(v24) /* arguments inferred */;
    uint64_t v29 = *(uint64_t*)v28;
    uint64_t v30 = tx2_internal_cluster___Registry__Pick(/* unknown arguments */);
    *(uint64_t*)v28 = v29;
    uint64_t v31 = sub_46589a(v30) /* arguments inferred */;
    *(uint64_t*)v28 = *(uint64_t*)v28;
    uint8_t v32 = sub_46589a(v31) /* arguments inferred */;
    uint64_t v33 = *(uint64_t*)v28;
    if (v32 == 0) {
        uint64_t v34 = v1 - 0x1a0;
        *(uint128_t*)v34 = unknown_xmm15_aef56d;
        uint64_t v35 = v1 - 0x190;
        *(uint128_t*)v35 = unknown_xmm15_aef56d;
        uint64_t v36 = runtime_convTstring(*(uint64_t*)v12, *(uint64_t*)v11) /* arguments inferred */;
        *(uint64_t*)v34 = (uint64_t)&g_b27800;
        *(uint64_t*)(v1 - 0x198) = v36;
        uint64_t v37 = runtime_convT32(*(uint32_t*)v17) /* arguments inferred */;
        *(uint64_t*)v35 = (uint64_t)&g_b279c0;
        *(uint64_t*)(v1 - 0x188) = v37;
        uint64_t v38 = fmt_Sprintf(&g_bfed4f, 0x65, v34, 2, 2) /* arguments inferred */;
        uint64_t v39 = tx2_internal_logg___Logger__Info(*(uint64_t*)v15, v38) /* arguments inferred */;
        *(uint8_t*)v13 = 0;
        return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v10))(v39) /* arguments inferred */;
    }
    uint64_t v40 = v1 - 0xf8;
    uint64_t v41;
    uint64_t v42;
    uint64_t v44;
    uint64_t v43;
    net_SplitHostPort(*(uint64_t*)v40, *(uint64_t*)v27, &rcx=v41, &rdi=v42, &rsi=v44, &r8=v43) /* arguments inferred */;
    if (v44 != 0) {
        uint64_t v45 = v1 - 0x1c8;
        *(uint64_t*)v45 = v43;
        uint64_t v46 = v1 - 0x1f0;
        *(uint64_t*)v46 = v44;
        uint64_t v47 = v1 - 0x180;
        *(uint128_t*)v47 = unknown_xmm15_aef58e;
        uint64_t v48 = v1 - 0x170;
        *(uint128_t*)v48 = unknown_xmm15_aef58e;
        uint64_t v49 = v1 - 0x160;
        *(uint128_t*)v49 = unknown_xmm15_aef58e;
        uint64_t v50 = runtime_convTstring(*(uint64_t*)v12, *(uint64_t*)v11) /* arguments inferred */;
        *(uint64_t*)v47 = (uint64_t)&g_b27800;
        *(uint64_t*)(v1 - 0x178) = v50;
        uint64_t v51 = runtime_convTstring(*(uint64_t*)v40, *(uint64_t*)v27, (uint64_t)&g_b27800) /* arguments inferred */;
        *(uint64_t*)v48 = (uint64_t)&g_b27800;
        *(uint64_t*)(v1 - 0x168) = v51;
        v52 = *(uint64_t*)v46;
        if (v52 != 0) v52 = *(uint64_t*)(v52 + 8);
        *(uint64_t*)v49 = v52;
        *(uint64_t*)(v1 - 0x158) = *(uint64_t*)v45;
        uint64_t v53 = fmt_Sprintf(&g_be78d7, 0x34, v47, 3, 3) /* arguments inferred */;
        uint64_t v54 = tx2_internal_logg___Logger__Info(*(uint64_t*)v15, v53) /* arguments inferred */;
        *(uint8_t*)v13 = 0;
        return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v10))(v54) /* arguments inferred */;
    }
    uint64_t v55 = v1 - 0x1f8;
    *(uint64_t*)v55 = v42;
    uint64_t v56 = v1 - 0x1d8;
    *(uint64_t*)v56 = v41;
    uint64_t v57;
    uint64_t v58 = strconv_Atoi(/* unknown arguments */&rbx=v57);
    if (v57 != 0 || (int64_t)v58 <= 0) {
        uint64_t v59 = v1 - 0x1a0;
        *(uint128_t*)v59 = unknown_xmm15_aef6c0;
        uint64_t v60 = v1 - 0x190;
        *(uint128_t*)v60 = unknown_xmm15_aef6c0;
        uint64_t v61 = runtime_convTstring(*(uint64_t*)v12, *(uint64_t*)v11) /* arguments inferred */;
        *(uint64_t*)v59 = (uint64_t)&g_b27800;
        *(uint64_t*)(v1 - 0x198) = v61;
        uint64_t v62 = runtime_convTstring(*(uint64_t*)v56, *(uint64_t*)v55, (uint64_t)&g_b27800) /* arguments inferred */;
        *(uint64_t*)v60 = (uint64_t)&g_b27800;
        *(uint64_t*)(v1 - 0x188) = v62;
        uint64_t v63 = fmt_Sprintf(&g_be2446, 0x2c, v59, 2, 2) /* arguments inferred */;
        uint64_t v64 = tx2_internal_logg___Logger__Info(*(uint64_t*)v15, v63) /* arguments inferred */;
        *(uint8_t*)v13 = 0;
        return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v10))(v64) /* arguments inferred */;
    }
    if (*(uint8_t*)v21 == 0) {
        g_1725bf8 = v58;
        g_16b3e08 = 9;
        if (g_1726780 != 0) {
            runtime_gcWriteBarrierCX(v58) /* arguments inferred */;
        } else {
            g_16b3e00 = (uint64_t)&g_bb7205;
        }
        uint64_t v65 = v1 - 0x150;
        *(uint128_t*)v65 = unknown_xmm15_aef6c0;
        uint64_t v66 = v1 - 0x140;
        *(uint128_t*)v66 = unknown_xmm15_aef6c0;
        uint64_t v67 = v1 - 0x130;
        *(uint128_t*)v67 = unknown_xmm15_aef6c0;
        uint64_t v68 = v1 - 0x120;
        *(uint128_t*)v68 = unknown_xmm15_aef6c0;
        uint64_t v69 = runtime_convTstring(*(uint64_t*)v12, *(uint64_t*)v11) /* arguments inferred */;
        *(uint64_t*)v65 = (uint64_t)&g_b27800;
        *(uint64_t*)(v1 - 0x148) = v69;
        uint64_t v70 = runtime_convT32(*(uint32_t*)v17) /* arguments inferred */;
        *(uint64_t*)v66 = (uint64_t)&g_b279c0;
        *(uint64_t*)(v1 - 0x138) = v70;
        uint64_t v71 = runtime_convTstring(*(uint64_t*)v40, *(uint64_t*)v27, (uint64_t)&g_b279c0) /* arguments inferred */;
        *(uint64_t*)v67 = (uint64_t)&g_b27800;
        *(uint64_t*)(v1 - 0x128) = v71;
        uint64_t v72 = runtime_convTstring(*(uint64_t*)(v1 - 0x108), *(uint64_t*)(v1 - 0x100), (uint64_t)&g_b27800) /* arguments inferred */;
        *(uint64_t*)v68 = (uint64_t)&g_b27800;
        *(uint64_t*)(v1 - 0x118) = v72;
        uint64_t v73 = fmt_Sprintf(&g_bf3fe6, 0x4d, v65, 4, 4) /* arguments inferred */;
        uint64_t v74 = tx2_internal_logg___Logger__Info(*(uint64_t*)v15, v73) /* arguments inferred */;
        *(uint8_t*)v13 = 0;
        return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v10))(v74) /* arguments inferred */;
    }
    g_1725bf8 = *(uint64_t*)v8;
    g_16b3e08 = 9;
    if (g_1726780 != 0) {
        v58 = runtime_gcWriteBarrierDX(v58) /* arguments inferred */;
    } else {
        g_16b3e00 = (uint64_t)&g_bb7205;
    }
    uint64_t v75 = v1 - 0x70;
    *(uint64_t*)v28 = v33;
    sub_46552b(v58) /* arguments inferred */;
    uint64_t v76 = runtime_convTstring(*(uint64_t*)v12, *(uint64_t*)v11) /* arguments inferred */;
    *(uint64_t*)v75 = (uint64_t)&g_b27800;
    *(uint64_t*)(v1 - 0x68) = v76;
    uint64_t v77 = runtime_convT32(*(uint32_t*)v17) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x60) = (uint64_t)&g_b279c0;
    *(uint64_t*)(v1 - 0x58) = v77;
    uint64_t v78 = runtime_convTstring(*(uint64_t*)v40, *(uint64_t*)v27, (uint64_t)&g_b279c0) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x50) = (uint64_t)&g_b27800;
    *(uint64_t*)(v1 - 0x48) = v78;
    uint64_t v79 = runtime_convTstring(*(uint64_t*)(v1 - 0x108), *(uint64_t*)(v1 - 0x100), (uint64_t)&g_b27800) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x40) = (uint64_t)&g_b27800;
    *(uint64_t*)(v1 - 0x38) = v79;
    uint64_t v80 = runtime_convTstring(*(uint64_t*)v19, *(uint64_t*)v20, (uint64_t)&g_b27800) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x30) = (uint64_t)&g_b27800;
    *(uint64_t*)(v1 - 0x28) = v80;
    uint64_t v81 = runtime_convT64(*(uint64_t*)v8) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x20) = (uint64_t)&g_b26f40;
    *(uint64_t*)(v1 - 0x18) = v81;
    uint64_t v82 = fmt_Sprintf(&g_bfec20, 0x65, v75, 6, 6) /* arguments inferred */;
    uint64_t v83 = tx2_internal_logg___Logger__Info(*(uint64_t*)v15, v82) /* arguments inferred */;
    *(uint8_t*)v13 = 0;
    return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v10))(v83) /* arguments inferred */;
}
