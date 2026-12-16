struct s_aee200_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_aee200_2 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
// assumes: go_internal_amd64 at 57 calls with inferred arguments
uint64_t main_main_func4(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8, uint64_t r9, uint64_t r10, uint64_t r11) {
    extern uint32_t g_1726780;
    uint64_t v93, v94;
    struct s_aee200_2 *v92;
    uint64_t *v113;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rcx;
    uint32_t v6 = r9;
    uint64_t v7 = r10;
    uint64_t v8 = rdx;
    uint128_t v9 = xmm15;
    uint64_t v10 = rdi;
    uint64_t v11 = rbx;
    uint64_t v12 = r8;
    uint64_t v13 = r11;
    uint64_t v14 = rsi;
    while (v1 - 0x300 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v11;
        *(uint64_t*)(v1 + 0x20) = v5;
        *(uint64_t*)(v1 + 0x28) = v10;
        *(uint64_t*)(v1 + 0x30) = v14;
        *(uint64_t*)(v1 + 0x38) = v12;
        *(uint32_t*)(v1 + 0x40) = v6;
        *(uint64_t*)(v1 + 0x48) = v7;
        *(uint64_t*)(v1 + 0x50) = v13;
        runtime_morestack(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_aeed95 + 0x10);
        v11 = *(uint64_t*)(unknown_rsp_aeed95 + 0x18);
        v5 = *(uint64_t*)(unknown_rsp_aeed95 + 0x20);
        v10 = *(uint64_t*)(unknown_rsp_aeed95 + 0x28);
        v14 = *(uint64_t*)(unknown_rsp_aeed95 + 0x30);
        v12 = *(uint64_t*)(unknown_rsp_aeed95 + 0x38);
        v6 = *(uint32_t*)(unknown_rsp_aeed95 + 0x40);
        v7 = *(uint64_t*)(unknown_rsp_aeed95 + 0x48);
        v13 = *(uint64_t*)(unknown_rsp_aeed95 + 0x50);
        v1 = unknown_rsp_aeed95;
        v2 = unknown_r14_aeed95;
        v3 = unknown_rbp_aeed95;
        v8 = unknown_rdx_aeed95;
        v9 = unknown_xmm15_aeed95;
    }
    uint64_t v15 = v1 - 8;
    *(uint64_t*)v15 = v3;
    uint64_t v16 = v1 + 0x10;
    *(uint64_t*)v16 = v4;
    uint64_t v17 = v1 + 0x20;
    *(uint64_t*)v17 = v5;
    uint64_t v18 = v1 + 0x40;
    *(uint32_t*)v18 = v6;
    uint64_t v19 = v1 + 0x48;
    *(uint64_t*)v19 = v7;
    uint64_t v20 = v1 - 0x250;
    *(uint64_t*)v20 = *(uint64_t*)(v8 + 0x20);
    uint32_t v21 = *(uint32_t*)(v8 + 0x18);
    uint64_t v22 = *(uint64_t*)(v8 + 0x28);
    uint64_t v23 = v1 - 0x278;
    *(uint64_t*)v23 = *(uint64_t*)(v8 + 0x30);
    struct s_aee200_1 *v24 = (struct s_aee200_1 *)*(uint64_t*)(v8 + 8);
    uint64_t v25 = v1 - 0x228;
    *(uint128_t*)v25 = v9;
    if (v24->field_0 == 0 || v24->field_0 == (uint64_t)&g_17255f4) {
        *(uint128_t*)v25 = v9;
    } else {
        uint64_t v26 = v24->field_8;
        *(uint64_t*)v25 = v24->field_0;
        *(uint64_t*)(v1 - 0x220) = v26;
    }
    uint64_t v27 = *(uint64_t*)(v1 - 0x220);
    if (*(uint64_t*)v25 == 0) return;
    if (*(uint64_t*)v25 != (uint64_t)&g_b8eba0) v27 = 0;
    if (v27 == 0) return;
    uint64_t v28 = v1 - 0x2bc;
    *(uint32_t*)v28 = v21;
    uint64_t v29 = v1 - 0x268;
    *(uint64_t*)v29 = v22;
    uint64_t v30 = v1 + 0x28;
    *(uint64_t*)v30 = v10;
    *(uint64_t*)v17 = v5;
    uint64_t v31 = v1 - 0x260;
    *(uint64_t*)v31 = v27;
    uint64_t v32 = v1 + 0x18;
    *(uint64_t*)v32 = v11;
    *(uint64_t*)v16 = v4;
    uint64_t v33 = v1 + 0x38;
    *(uint64_t*)v33 = v12;
    uint64_t v34 = v1 + 0x50;
    *(uint64_t*)v34 = v13;
    uint64_t v35 = v1 + 0x30;
    *(uint64_t*)v35 = v14;
    uint64_t v36 = v1 - 0x148;
    uint64_t v37 = v1 - 0x390;
    *(uint64_t*)v37 = v15;
    sub_465530(v4, v11, v5, v36, v14, v12, v27, (uint64_t)&g_b8eba0, v13) /* arguments inferred */;
    uint64_t v38 = *(uint64_t*)v37;
    uint64_t v39 = tx2_internal_cluster___Registry__Pick(/* unknown arguments */);
    *(uint64_t*)v37 = v38;
    uint64_t v40 = sub_46589a(v39) /* arguments inferred */;
    uint64_t v41 = v1 - 0x1b8;
    *(uint64_t*)v37 = *(uint64_t*)v37;
    uint8_t v42 = sub_46589a(v40) /* arguments inferred */;
    uint64_t v43 = *(uint64_t*)v37;
    if (v42 == 0) {
        uint64_t v44 = v1 - 0x208;
        *(uint128_t*)v44 = unknown_xmm15_aee3cd;
        uint64_t v45 = v1 - 0x1f8;
        *(uint128_t*)v45 = unknown_xmm15_aee3cd;
        uint64_t v46 = runtime_convTstring(*(uint64_t*)v16, *(uint64_t*)v32) /* arguments inferred */;
        *(uint64_t*)v44 = (uint64_t)&g_b27800;
        *(uint64_t*)(v1 - 0x200) = v46;
        uint64_t v47 = runtime_convT32(*(uint32_t*)v28) /* arguments inferred */;
        *(uint64_t*)v45 = (uint64_t)&g_b279c0;
        *(uint64_t*)(v1 - 0x1f0) = v47;
        uint64_t v48 = fmt_Sprintf(&g_c0f079, 0xa1, v44, 2, 2) /* arguments inferred */;
        return tx2_internal_logg___Logger__Info(*(uint64_t*)v20, v48) /* arguments inferred */;
    }
    if (*(uint64_t*)v34 == 0) {
        uint64_t v49 = v1 - 0x1e8;
        *(uint128_t*)v49 = unknown_xmm15_aee3cd;
        uint64_t v50 = v1 - 0x1d8;
        *(uint128_t*)v50 = unknown_xmm15_aee3cd;
        uint64_t v51 = v1 - 0x1c8;
        *(uint128_t*)v51 = unknown_xmm15_aee3cd;
        uint64_t v52 = runtime_convTstring(*(uint64_t*)v16, *(uint64_t*)v32) /* arguments inferred */;
        *(uint64_t*)v49 = (uint64_t)&g_b27800;
        *(uint64_t*)(v1 - 0x1e0) = v52;
        uint64_t v53 = runtime_convT32(*(uint32_t*)v18) /* arguments inferred */;
        *(uint64_t*)v50 = (uint64_t)&g_b279c0;
        *(uint64_t*)(v1 - 0x1d0) = v53;
        uint64_t v54 = runtime_convT32(*(uint32_t*)v18) /* arguments inferred */;
        *(uint64_t*)v51 = (uint64_t)&g_b279c0;
        *(uint64_t*)(v1 - 0x1c0) = v54;
        uint64_t v57;
        uint64_t v56;
        uint64_t v58;
        uint64_t v55 = fmt_Sprintf(&g_c13a05, 0xb7, v49, 3, 3, &rbx=v57, &rdi=v56, &rsi=v58) /* arguments inferred */;
        tx2_internal_logg___Logger__Info(*(uint64_t*)v20, v55, /*?*/ v57, /*?*/ v56, /*?*/ v58) /* arguments inferred */;
    }
    if (*(uint64_t*)v29 != 0) {
        uint64_t v59 = v1 - 0x1a0;
        uint64_t v60 = v1 - 0x198;
        uint64_t v63;
        uint64_t v62;
        uint64_t v61 = net_ResolveUDPAddr(&g_bb4127, 4, *(uint64_t*)v59, *(uint64_t*)v60, *(uint64_t*)v29, &rbx=v63, &rcx=v62) /* arguments inferred */;
        if (v63 != 0) {
            *(uint64_t*)(v1 - 0x270) = v62;
            *(uint64_t*)(v1 - 0x2b0) = v63;
            uint64_t v64 = v1 - 0x208;
            *(uint128_t*)v64 = unknown_xmm15_aee501;
            uint64_t v65 = v1 - 0x1f8;
            *(uint128_t*)v65 = unknown_xmm15_aee501;
            uint64_t v66 = runtime_convTstring(*(uint64_t*)v16, *(uint64_t*)v32) /* arguments inferred */;
            *(uint64_t*)v64 = (uint64_t)&g_b27800;
            *(uint64_t*)(v1 - 0x200) = v66;
            uint64_t v67 = runtime_convTstring(*(uint64_t*)v59, *(uint64_t*)v60, (uint64_t)&g_b27800) /* arguments inferred */;
            *(uint64_t*)v65 = (uint64_t)&g_b27800;
            *(uint64_t*)(v1 - 0x1f0) = v67;
            uint64_t v68 = fmt_Sprintf(&g_bfe3ea, 0x63, v64, 2, 2) /* arguments inferred */;
            return tx2_internal_logg___Logger__Error(*(uint64_t*)v20, v68) /* arguments inferred */;
        }
        uint64_t v69 = v1 - 0x258;
        *(uint64_t*)v69 = v61;
        uint64_t v72;
        uint64_t v71;
        uint64_t v70 = time_Now(v61, /*?*/ v63, /*?*/ v62, &rbx=v72, &rcx=v71) /* arguments inferred */;
        uint64_t v73 = v1 - 0x298;
        *(uint64_t*)v73 = v70;
        uint64_t v74 = v1 - 0x290;
        *(uint64_t*)v74 = v72;
        uint64_t v75 = v1 - 0x230;
        *(uint64_t*)v75 = v71;
        uint64_t v78;
        uint64_t v77;
        uint64_t v76 = tx2_internal_proxy___Manager__NewTunnel(*(uint64_t*)v29, *(uint64_t*)v69, *(uint32_t*)v18, *(uint32_t*)v28, &rbx=v78, &rcx=v77) /* arguments inferred */;
        if (v78 != 0) {
            *(uint64_t*)(v1 - 0x280) = v77;
            *(uint64_t*)(v1 - 0x2b8) = v78;
            uint64_t v79 = v1 - 0x218;
            *(uint128_t*)v79 = unknown_xmm15_aee552;
            uint64_t v80 = runtime_convTstring(*(uint64_t*)v16, *(uint64_t*)v32) /* arguments inferred */;
            *(uint64_t*)v79 = (uint64_t)&g_b27800;
            *(uint64_t*)(v1 - 0x210) = v80;
            uint64_t v81 = fmt_Sprintf(&g_bf8479, 0x55, v79, 1, 1) /* arguments inferred */;
            return tx2_internal_logg___Logger__Error(*(uint64_t*)v20, v81) /* arguments inferred */;
        }
        uint64_t v82 = v1 - 0x288;
        *(uint64_t*)v82 = v76;
        uint64_t v83 = v1 - 0x248;
        *(uint64_t*)v83 = *(uint64_t*)(v76 + 0x18);
        uint64_t v84 = v1 - 0x2a8;
        *(uint64_t*)v84 = *(uint64_t*)(v76 + 0x20);
        uint64_t v85 = time_Since(*(uint64_t*)v73, *(uint64_t*)v74, *(uint64_t*)v75) /* arguments inferred */;
        if ((int64_t)v85 > 0x1312d00) {
            uint64_t v86 = v1 - 0x218;
            *(uint128_t*)v86 = unknown_xmm15_aee5a2;
            uint64_t v87 = runtime_convT64(v85) /* arguments inferred */;
            *(uint64_t*)v86 = (uint64_t)&g_b81120;
            *(uint64_t*)(v1 - 0x210) = v87;
            uint64_t v90;
            uint64_t v89;
            uint64_t v91;
            uint64_t v88 = fmt_Sprintf(&g_bfbcf0, 0x5d, v86, 1, 1, &rbx=v90, &rdi=v89, &rsi=v91) /* arguments inferred */;
            tx2_internal_logg___Logger__Info(*(uint64_t*)v20, v88, /*?*/ v90, /*?*/ v89, /*?*/ v91) /* arguments inferred */;
        }
        if (*(uint64_t*)v17 != 0 && (int64_t)*(uint64_t*)v33 > 0) {
            v92 = (struct s_aee200_2 *)runtime_newobject(&g_b65c20) /* arguments inferred */;
            v92->field_8 = *(uint64_t*)v30;
            v92->field_10 = *(uint64_t*)v35;
            if (g_1726780 != 0) {
                v92 = (struct s_aee200_2 *)runtime_gcWriteBarrierSI(v92) /* arguments inferred */;
            } else {
                v92->field_0 = *(uint64_t*)v17;
            }
            v92->field_18 = *(uint64_t*)v33;
            tx2_internal_proxy___Manager__BindClient(*(uint64_t*)v29, *(uint64_t*)v82, v92) /* arguments inferred */;
        }
        v93 = *(uint64_t*)v83;
        v94 = *(uint64_t*)v84;
    } else {
        v93 = *(uint64_t*)v16;
        v94 = *(uint64_t*)v32;
    }
    uint64_t v95 = v1 - 0x2a8;
    *(uint64_t*)v95 = v94;
    uint64_t v96 = v1 - 0x248;
    *(uint64_t*)v96 = v93;
    uint64_t v97 = net_IP_String(*(uint64_t*)v17, *(uint64_t*)v30, *(uint64_t*)v35) /* arguments inferred */;
    *(uint64_t*)v37 = v43;
    uint64_t v99;
    uint64_t v98 = sub_46550b(v97, &rbx=v99) /* arguments inferred */;
    *(uint32_t*)(v1 - 0xc8) = *(uint32_t*)v41;
    *(uint64_t*)(v1 - 0xc0) = *(uint64_t*)v96;
    *(uint64_t*)(v1 - 0xb8) = *(uint64_t*)v95;
    *(uint64_t*)(v1 - 0xb0) = v98;
    *(uint64_t*)(v1 - 0xa8) = v99;
    *(uint64_t*)(v1 - 0xa0) = *(uint64_t*)v33;
    *(uint64_t*)(v1 - 0x98) = *(uint64_t*)v19;
    *(uint64_t*)(v1 - 0x90) = *(uint64_t*)v34;
    *(uint32_t*)(v1 - 0x88) = *(uint32_t*)(v1 + 8);
    *(uint32_t*)(v1 - 0x84) = *(uint32_t*)v28;
    *(uint32_t*)(v1 - 0x80) = *(uint32_t*)v18;
    *(uint64_t*)v37 = *(uint64_t*)v37;
    uint64_t v100 = sub_465838(v98) /* arguments inferred */;
    uint64_t v101 = *(uint64_t*)v37;
    uint64_t v102 = tx2_internal_cluster_SessionGrant_Encode(v100) /* arguments inferred */;
    uint64_t v104;
    uint64_t v103 = tx2_internal_cluster___Node__Send(*(uint64_t*)v31, v102, &rbx=v104) /* arguments inferred */;
    if (v103 != 0) {
        *(uint64_t*)(v1 - 0x240) = v104;
        *(uint64_t*)(v1 - 0x2a0) = v103;
        uint64_t v105 = v1 - 0x208;
        *(uint128_t*)v105 = unknown_xmm15_aee7e9;
        uint64_t v106 = v1 - 0x1f8;
        *(uint128_t*)v106 = unknown_xmm15_aee7e9;
        uint64_t v107 = runtime_convTstring(*(uint64_t*)(v1 - 0x1b0), *(uint64_t*)(v1 - 0x1a8)) /* arguments inferred */;
        *(uint64_t*)v105 = (uint64_t)&g_b27800;
        *(uint64_t*)(v1 - 0x200) = v107;
        uint64_t v108 = runtime_convTstring(*(uint64_t*)v16, *(uint64_t*)v32, (uint64_t)&g_b27800) /* arguments inferred */;
        *(uint64_t*)v106 = (uint64_t)&g_b27800;
        *(uint64_t*)(v1 - 0x1f0) = v108;
        uint64_t v109 = fmt_Sprintf(&g_bf84ce, 0x55, v105, 2, 2) /* arguments inferred */;
        return tx2_internal_logg___Logger__Error(*(uint64_t*)v20, v109) /* arguments inferred */;
    }
    if (*(uint64_t*)v34 != 0) {
        uint64_t *v110 = (uint64_t *)runtime_newobject(&g_b60ea0) /* arguments inferred */;
        uint64_t v111 = v1 - 0x238;
        *(uint64_t*)v111 = (uint64_t)v110;
        *v110 = (uint64_t)main_main_func4_1 /* 0xaeee40 */;
        if (g_1726780 != 0) {
            uint64_t v112 = runtime_gcWriteBarrierCX(v110) /* arguments inferred */;
            runtime_gcWriteBarrierCX(v112) /* arguments inferred */;
        } else {
            v110[1] = *(uint64_t*)v23;
            v110[2] = *(uint64_t*)v20;
        }
        v113 = (uint64_t *)runtime_newobject(&g_b7fc40) /* arguments inferred */;
        *v113 = (uint64_t)main_main_func4_2 /* 0xaeede0 */;
        if (g_1726780 != 0) {
            v113 = (uint64_t *)runtime_gcWriteBarrierCX(v113) /* arguments inferred */;
        } else {
            v113[1] = *(uint64_t*)v111;
        }
        v113[3] = *(uint64_t*)v34;
        if (g_1726780 != 0) {
            v113 = (uint64_t *)runtime_gcWriteBarrierDX(v113) /* arguments inferred */;
        } else {
            v113[2] = *(uint64_t*)v19;
        }
        v113[5] = *(uint64_t*)v95;
        if (g_1726780 != 0) {
            uint64_t v114 = runtime_gcWriteBarrierBX(v113, *(uint64_t*)v96) /* arguments inferred */;
            v113 = (uint64_t *)runtime_gcWriteBarrierBX(v114, *(uint64_t*)v31) /* arguments inferred */;
        } else {
            v113[4] = *(uint64_t*)v96;
            v113[6] = *(uint64_t*)v31;
        }
        v103 = runtime_newproc(v113) /* arguments inferred */;
    }
    uint64_t v115 = v1 - 0x168;
    *(uint64_t*)v37 = v101;
    sub_465530(v103) /* arguments inferred */;
    uint64_t v116 = runtime_convTstring(*(uint64_t*)v16, *(uint64_t*)v32) /* arguments inferred */;
    *(uint64_t*)v115 = (uint64_t)&g_b27800;
    *(uint64_t*)(v1 - 0x160) = v116;
    uint64_t v117 = runtime_convTstring(*(uint64_t*)(v1 - 0x1b0), *(uint64_t*)(v1 - 0x1a8), (uint64_t)&g_b27800) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x158) = (uint64_t)&g_b27800;
    *(uint64_t*)(v1 - 0x150) = v117;
    uint64_t v118 = runtime_convT32(*(uint32_t*)v28) /* arguments inferred */;
    *(uint64_t*)v36 = (uint64_t)&g_b279c0;
    *(uint64_t*)(v1 - 0x140) = v118;
    uint64_t v119 = runtime_convTstring(*(uint64_t*)v19, *(uint64_t*)v34, (uint64_t)&g_b279c0) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x138) = (uint64_t)&g_b27800;
    *(uint64_t*)(v1 - 0x130) = v119;
    uint64_t v120 = runtime_convT32(*(uint32_t*)v18) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x128) = (uint64_t)&g_b279c0;
    *(uint64_t*)(v1 - 0x120) = v120;
    uint64_t v121 = fmt_Sprintf(&g_bf5dc3, 0x50, v115, 5, 5) /* arguments inferred */;
    return tx2_internal_logg___Logger__Info(*(uint64_t*)v20, v121) /* arguments inferred */;
}
