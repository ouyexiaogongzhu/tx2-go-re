struct s_aefdc0_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_aefdc0_2 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
struct s_aefdc0_3 {
    uint8_t pad_0[0x18];
    uint64_t field_18;
    uint64_t field_20;
};
// assumes: go_internal_amd64 at 55 calls with inferred arguments
uint64_t main_migrateSession(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8) {
    extern uint32_t g_1726780;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rcx;
    uint64_t v6 = r8;
    uint64_t v7 = rax;
    uint64_t v8 = rdi;
    uint64_t v9 = rsi;
    while (v1 - 0x3c8 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v7;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v5;
        *(uint64_t*)(v1 + 0x20) = v8;
        *(uint64_t*)(v1 + 0x28) = v9;
        *(uint64_t*)(v1 + 0x30) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v7 = *(uint64_t*)(unknown_rsp_af0904 + 8);
        v4 = *(uint64_t*)(unknown_rsp_af0904 + 0x10);
        v5 = *(uint64_t*)(unknown_rsp_af0904 + 0x18);
        v8 = *(uint64_t*)(unknown_rsp_af0904 + 0x20);
        v9 = *(uint64_t*)(unknown_rsp_af0904 + 0x28);
        v6 = *(uint64_t*)(unknown_rsp_af0904 + 0x30);
        v1 = unknown_rsp_af0904;
        v2 = unknown_r14_af0904;
        v3 = unknown_rbp_af0904;
    }
    uint64_t v10 = v1 - 0x448;
    uint64_t v11 = v1 - 8;
    *(uint64_t*)v11 = v3;
    uint64_t v12 = v1 + 0x10;
    *(uint64_t*)v12 = v4;
    uint64_t v13 = v1 - 0x318;
    *(uint64_t*)v13 = v5;
    uint64_t v14 = v1 + 0x30;
    *(uint64_t*)v14 = v6;
    uint64_t v15 = v1 - 0x320;
    *(uint64_t*)v15 = v7;
    uint64_t v16 = v1 + 0x20;
    *(uint64_t*)v16 = v8;
    *(uint64_t*)(v1 + 0x28) = v9;
    uint64_t v19;
    uint64_t v20;
    uint64_t v17;
    uint64_t v18 = runtime_newobject(&g_b50f80, v4, v5, v8, v9, v6, &rdi=v19, &rsi=v20, &r8=v17) /* arguments inferred */;
    uint64_t v21 = v1 - 0x310;
    *(uint64_t*)v21 = v18;
    if (g_1726780 != 0) {
        v18 = runtime_typedmemmove(&g_b50f80, v18, v16, /*?*/ v19, /*?*/ v20, /*?*/ v17) /* arguments inferred */;
    } else {
        *(uint128_t*)v18 = *(uint128_t*)v16;
    }
    uint64_t v22 = v1 - 0x150;
    *(uint128_t*)v22 = unknown_xmm15_aefe20;
    uint64_t v23 = v1 - 0x458;
    *(uint64_t*)v23 = v11;
    sub_465522(v18) /* arguments inferred */;
    uint64_t v24 = *(uint64_t*)v23;
    uint64_t v25 = tx2_internal_cluster___Envelop__AsSessionMigrate(*(uint64_t*)v15) /* arguments inferred */;
    *(uint64_t*)v22 = *(uint64_t*)v10;
    *(uint64_t*)v23 = v24;
    uint64_t v26 = sub_465870(v25) /* arguments inferred */;
    uint64_t v27 = v1 - 0x1d8;
    *(uint64_t*)v27 = *(uint64_t*)v22;
    uint64_t v28 = v1 - 0x1d0;
    *(uint64_t*)v23 = *(uint64_t*)v23;
    uint8_t v29 = sub_465870(v26) /* arguments inferred */;
    uint64_t v30 = *(uint64_t*)v23;
    if (v29 == 0) {
        return tx2_internal_logg___Logger__Info(*(uint64_t*)v14, 0xbefbfb, 0x46) /* arguments inferred */;
    }
    uint64_t v31 = v1 - 0x2e8;
    *(uint128_t*)v31 = unknown_xmm15_aefeea;
    uint64_t v32 = v1 - 0x2d8;
    *(uint128_t*)v32 = unknown_xmm15_aefeea;
    *(uint64_t*)v31 = (uint64_t)main_migrateSession_func1 /* 0xaf0940 */;
    *(uint64_t*)(v1 - 0x2e0) = v27;
    *(uint64_t*)v32 = *(uint64_t*)v21;
    *(uint64_t*)(v1 - 0x2d0) = *(uint64_t*)v14;
    if (*(uint64_t*)v12 == 0) {
        uint64_t v33 = *(uint64_t*)v31;
        return ((uint64_t (*)())v33)(0, 0xbe9537, 0x37, *(uint64_t*)v14, v33) /* arguments inferred */;
    }
    uint64_t v34 = v1 - 0x1c8;
    uint64_t v35 = tx2_internal_proxy___Manager__TunnelByTag(*(uint64_t*)v12, *(uint64_t*)v28, *(uint64_t*)v34, *(uint64_t*)v14, *(uint64_t*)v21) /* arguments inferred */;
    if (v35 == 0) {
        uint64_t v36 = v1 - 0x2f8;
        *(uint128_t*)v36 = unknown_xmm15_aeff6d;
        uint64_t v37 = runtime_convTstring(*(uint64_t*)v28, *(uint64_t*)v34) /* arguments inferred */;
        *(uint64_t*)v36 = 0xb27800;
        *(uint64_t*)(v1 - 0x2f0) = v37;
        uint64_t v38 = fmt_Sprintf(0xbfd4fe, 0x61, v36, 1, 1) /* arguments inferred */;
        tx2_internal_logg___Logger__Info(*(uint64_t*)v14, v38) /* arguments inferred */;
        return ((uint64_t (*)())*(uint64_t*)v31)(0, 0xbbe7af, 0xf) /* arguments inferred */;
    }
    uint64_t v39 = v1 - 0x358;
    *(uint64_t*)v39 = v35;
    uint64_t v40 = v1 - 0x258;
    *(uint64_t*)v23 = v30;
    sub_465530(v35) /* arguments inferred */;
    uint64_t v41 = v1 - 0x1b0;
    uint64_t v42 = *(uint64_t*)v23;
    uint64_t v43 = tx2_internal_cluster___Registry__Pick(*(uint64_t*)v13, 2, *(uint32_t*)v41, 0, 0, 0) /* arguments inferred */;
    *(uint64_t*)v23 = v42;
    uint64_t v44 = sub_46589a(v43) /* arguments inferred */;
    uint64_t v45 = v1 - 0x2c8;
    *(uint64_t*)v23 = *(uint64_t*)v23;
    uint8_t v46 = sub_46589a(v44) /* arguments inferred */;
    uint64_t v47 = *(uint64_t*)v23;
    if (v46 == 0) {
        uint64_t v48 = v1 - 0x2f8;
        *(uint128_t*)v48 = unknown_xmm15_af000d;
        uint64_t v49 = runtime_convT32(*(uint32_t*)v41) /* arguments inferred */;
        *(uint64_t*)v48 = (uint64_t)&g_b279c0;
        uint64_t v50 = v1 - 0x2f0;
        *(uint64_t*)v50 = v49;
        uint64_t v51 = fmt_Sprintf(&g_bffae2, 0x67, v48, 1, 1) /* arguments inferred */;
        tx2_internal_logg___Logger__Info(*(uint64_t*)v14, v51) /* arguments inferred */;
        *(uint128_t*)v48 = unknown_xmm15_af0759;
        uint64_t v52 = runtime_convT32(*(uint32_t*)v41) /* arguments inferred */;
        *(uint64_t*)v48 = 0xb279c0;
        *(uint64_t*)v50 = v52;
        uint64_t v53 = fmt_Sprintf(0xbd9de0, 0x22, v48, 1, 1) /* arguments inferred */;
        return ((uint64_t (*)())*(uint64_t*)v31)(0, v53) /* arguments inferred */;
    }
    uint64_t v54 = v1 - 0x2b0;
    uint64_t v55 = v1 - 0x2a8;
    uint64_t v56;
    uint64_t v57;
    uint64_t v58 = net_ResolveUDPAddr(&g_bb4127, 4, *(uint64_t*)v54, *(uint64_t*)v55, &rbx=v56, &rcx=v57) /* arguments inferred */;
    if (v56 != 0) {
        *(uint64_t*)(v1 - 0x338) = v57;
        *(uint64_t*)(v1 - 0x370) = v56;
        uint64_t v59 = v1 - 0x2f8;
        *(uint128_t*)v59 = unknown_xmm15_af003a;
        uint64_t v60 = runtime_convTstring(*(uint64_t*)v54, *(uint64_t*)v55) /* arguments inferred */;
        *(uint64_t*)v59 = (uint64_t)&g_b27800;
        *(uint64_t*)(v1 - 0x2f0) = v60;
        uint64_t v61 = fmt_Sprintf(&g_be6607, 0x32, v59, 1, 1) /* arguments inferred */;
        tx2_internal_logg___Logger__Error(*(uint64_t*)v14, v61) /* arguments inferred */;
        return ((uint64_t (*)())*(uint64_t*)v31)(0, &g_bd55ed, 0x1e) /* arguments inferred */;
    }
    uint64_t v62 = v1 - 0x308;
    *(uint128_t*)v62 = unknown_xmm15_af003a;
    struct s_aefdc0_1 *v63 = (struct s_aefdc0_1 *)*(uint64_t*)v21;
    if (v63->field_0 == 0 || v63->field_0 == (uint64_t)&g_17255f4) {
        *(uint128_t*)v62 = unknown_xmm15_af003a;
    } else {
        uint64_t v64 = v63->field_8;
        *(uint64_t*)v62 = v63->field_0;
        *(uint64_t*)(v1 - 0x300) = v64;
    }
    uint64_t v65 = *(uint64_t*)v62;
    uint64_t v66 = *(uint64_t*)(v1 - 0x300);
    if (v65 == 0) {
        uint64_t v67 = *(uint64_t*)v31;
        return ((uint64_t (*)())v67)(0, &g_bd1cfe, 0x1b, v66, v67) /* arguments inferred */;
    }
    if (v65 != (uint64_t)&g_b8eba0) {
        runtime_panicdottypeE(v65, (uint64_t)&g_b8eba0, &g_b34f80, v66, v65) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v68 = v1 - 0x348;
    *(uint64_t*)v68 = v58;
    uint64_t v69 = v1 - 0x330;
    *(uint64_t*)v69 = v66;
    uint64_t v70 = tx2_internal_proxy___Tunnel__Client(*(uint64_t*)v39, (uint64_t)&g_b8eba0) /* arguments inferred */;
    uint64_t v71 = v1 - 0x328;
    *(uint64_t*)v71 = v70;
    uint64_t v72;
    uint64_t v73 = tx2_internal_proxy___Manager__NewTunnel(*(uint64_t*)v12, *(uint64_t*)v68, 0, *(uint32_t*)v41, &rbx=v72) /* arguments inferred */;
    if (v72 != 0) {
        tx2_internal_logg___Logger__Error(*(uint64_t*)v14, &g_bd65a4, 0x1f) /* arguments inferred */;
        return ((uint64_t (*)())*(uint64_t*)v31)(0, &g_bbe791, 0xf) /* arguments inferred */;
    }
    uint64_t v74 = v1 - 0x350;
    *(uint64_t*)v74 = v73;
    struct s_aefdc0_2 *v75 = (struct s_aefdc0_2 *)*(uint64_t*)v68;
    uint64_t v76 = v75->field_0;
    uint64_t v77 = *(uint64_t*)(v73 + 0x18);
    uint64_t v78 = v1 - 0x360;
    uint64_t v79 = v75->field_8;
    uint64_t v80 = v75->field_10;
    *(uint64_t*)v78 = v77;
    uint64_t v81 = *(uint64_t*)(v73 + 0x20);
    uint64_t v82 = v1 - 0x380;
    *(uint64_t*)v82 = v81;
    uint64_t v83 = net_IP_String(v76, v79, v80, v77, v76, v81) /* arguments inferred */;
    *(uint64_t*)v23 = v47;
    uint64_t v84;
    uint64_t v85 = sub_465838(v83, &rbx=v84) /* arguments inferred */;
    *(uint32_t*)(v1 - 0xc8) = *(uint32_t*)v45;
    *(uint64_t*)(v1 - 0xc0) = *(uint64_t*)v78;
    *(uint64_t*)(v1 - 0xb8) = *(uint64_t*)v82;
    *(uint64_t*)(v1 - 0xb0) = v85;
    *(uint64_t*)(v1 - 0xa8) = v84;
    *(uint64_t*)(v1 - 0xa0) = *(uint64_t*)(*(uint64_t*)v68 + 0x18);
    *(uint64_t*)(v1 - 0x98) = *(uint64_t*)(v1 - 0x1c0);
    *(uint64_t*)(v1 - 0x90) = *(uint64_t*)(v1 - 0x1b8);
    *(uint32_t*)(v1 - 0x88) = *(uint32_t*)(v1 - 0x18c);
    *(uint32_t*)(v1 - 0x84) = *(uint32_t*)v41;
    *(uint32_t*)(v1 - 0x80) = *(uint32_t*)(v1 - 0x190);
    *(uint32_t*)(v1 - 0x78) = *(uint32_t*)v41;
    *(uint64_t*)(v1 - 0x70) = *(uint64_t*)(v1 - 0x1a8);
    *(uint64_t*)(v1 - 0x68) = *(uint64_t*)(v1 - 0x1a0);
    *(uint64_t*)(v1 - 0x60) = *(uint64_t*)(v1 - 0x198);
    *(uint32_t*)(v1 - 0x58) = *(uint32_t*)(v1 - 0x188);
    *(uint32_t*)(v1 - 0x54) = *(uint32_t*)(v1 - 0x184);
    uint64_t v86 = v1 - 0x180;
    *(uint32_t*)(v1 - 0x50) = *(uint32_t*)v86;
    *(uint64_t*)(v1 - 0x48) = *(uint64_t*)(v1 - 0x178);
    uint64_t v87 = v1 - 0x170;
    uint64_t v88 = v1 - 0x168;
    *(uint64_t*)(v1 - 0x40) = *(uint64_t*)v87;
    *(uint64_t*)(v1 - 0x38) = *(uint64_t*)v88;
    *(uint32_t*)(v1 - 0x30) = *(uint32_t*)(v1 - 0x1d4);
    *(uint64_t*)(v1 - 0x28) = *(uint64_t*)v28;
    *(uint64_t*)(v1 - 0x20) = *(uint64_t*)v34;
    *(uint8_t*)(v1 - 0x18) = *(uint8_t*)(v1 - 0x160);
    *(uint32_t*)(v1 - 0x14) = *(uint32_t*)(v1 - 0x15c);
    *(uint32_t*)(v1 - 0x10) = *(uint32_t*)(v1 - 0x158);
    *(uint64_t*)v23 = *(uint64_t*)v23;
    uint64_t v89 = sub_465838(v85) /* arguments inferred */;
    uint64_t v90 = *(uint64_t*)v23;
    uint64_t v91 = tx2_internal_cluster_SessionGrant_Encode(v89) /* arguments inferred */;
    uint64_t v92;
    uint64_t v93 = tx2_internal_cluster___Node__Send(*(uint64_t*)v69, v91, &rbx=v92) /* arguments inferred */;
    if (v93 != 0) {
        *(uint64_t*)(v1 - 0x340) = v92;
        *(uint64_t*)(v1 - 0x378) = v93;
        uint64_t v94 = v1 - 0x2f8;
        *(uint128_t*)v94 = unknown_xmm15_af0349;
        uint64_t v95 = runtime_convTstring(*(uint64_t*)(v1 - 0x2c0), *(uint64_t*)(v1 - 0x2b8)) /* arguments inferred */;
        *(uint64_t*)v94 = (uint64_t)&g_b27800;
        *(uint64_t*)(v1 - 0x2f0) = v95;
        uint64_t v96 = fmt_Sprintf(&g_bdd99e, 0x26, v94, 1, 1) /* arguments inferred */;
        tx2_internal_logg___Logger__Error(*(uint64_t*)v14, v96) /* arguments inferred */;
        tx2_internal_proxy___Tunnel__close(*(uint64_t*)v74, &g_bbadef, 0xc) /* arguments inferred */;
        return ((uint64_t (*)())*(uint64_t*)v31)(0, &g_bcd598, 0x18) /* arguments inferred */;
    }
    if (*(uint64_t*)v71 != 0) tx2_internal_proxy___Manager__BindClient(*(uint64_t*)v12, *(uint64_t*)v74, *(uint64_t*)v71) /* arguments inferred */;
    uint64_t v97 = tx2_internal_proxy___Tunnel__close(*(uint64_t*)v39, &g_bb7cc7, 9) /* arguments inferred */;
    struct s_aefdc0_3 *v98 = (struct s_aefdc0_3 *)*(uint64_t*)v74;
    uint64_t v99 = v1 - 0x368;
    *(uint64_t*)v99 = v98->field_18;
    uint64_t v100 = v1 - 0x388;
    *(uint64_t*)v100 = v98->field_20;
    uint64_t v101 = v1 - 0x278;
    *(uint64_t*)v23 = v90;
    sub_465530(v97) /* arguments inferred */;
    uint64_t v102 = runtime_convTstring(*(uint64_t*)v28, *(uint64_t*)v34) /* arguments inferred */;
    *(uint64_t*)v101 = (uint64_t)&g_b27800;
    *(uint64_t*)(v1 - 0x270) = v102;
    uint64_t v103 = runtime_convTstring(*(uint64_t*)v99, *(uint64_t*)v100) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x268) = (uint64_t)&g_b27800;
    *(uint64_t*)(v1 - 0x260) = v103;
    uint64_t v104 = runtime_convT32(*(uint32_t*)v41) /* arguments inferred */;
    *(uint64_t*)v40 = (uint64_t)&g_b279c0;
    *(uint64_t*)(v1 - 0x250) = v104;
    uint64_t v105 = runtime_convTstring(*(uint64_t*)v87, *(uint64_t*)v88) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x248) = (uint64_t)&g_b27800;
    *(uint64_t*)(v1 - 0x240) = v105;
    uint64_t v106 = runtime_convT32(*(uint32_t*)v86) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x238) = (uint64_t)&g_b26fc0;
    *(uint64_t*)(v1 - 0x230) = v106;
    uint64_t v107 = fmt_Sprintf(&g_c0826d, 0x83, v101, 5, 5) /* arguments inferred */;
    return tx2_internal_logg___Logger__Info(*(uint64_t*)v14, v107) /* arguments inferred */;
}
