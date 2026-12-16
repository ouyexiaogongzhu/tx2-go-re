struct s_8be680_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
};
struct s_8be680_2 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
struct s_8be680_3 {
    uint8_t pad_0[0x40];
    uint64_t field_40;
    uint64_t field_48;
};
struct s_8be680_4 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
};
struct s_8be680_5 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
};
struct s_8be680_6 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
};
struct s_8be680_7 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
struct s_8be680_8 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
// assumes: go_internal_amd64 at 61 calls with inferred arguments; 1 store overwritten before any read not shown
uint64_t main___adminAPI__forward(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8, uint64_t r9, uint64_t r10) {
    extern uint32_t g_de8f20;
    extern uint64_t g_d8f5f8, g_d8ff70, g_de8998;
    uint64_t v12, v35;
    struct s_8be680_1 *v34;
    uint64_t *v72;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = r9;
    uint64_t v5 = rdi;
    uint64_t v6 = rax;
    uint64_t v7 = r8;
    uint64_t v8 = rsi;
    uint64_t v9 = rcx;
    uint64_t v10 = rbx;
    uint64_t v11 = r10;
    while (true) {
        v12 = v1 - 0x158;
        if (v12 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 0x38) = v6;
        *(uint64_t*)(v1 + 0x40) = v10;
        *(uint64_t*)(v1 + 0x48) = v9;
        *(uint64_t*)(v1 + 0x50) = v5;
        *(uint64_t*)(v1 + 0x58) = v8;
        *(uint64_t*)(v1 + 0x60) = v7;
        *(uint64_t*)(v1 + 0x68) = v4;
        *(uint64_t*)(v1 + 0x70) = v11;
        runtime_morestack_noctxt(/* unknown arguments */);
        v6 = *(uint64_t*)(unknown_rsp_8bf245 + 0x38);
        v10 = *(uint64_t*)(unknown_rsp_8bf245 + 0x40);
        v9 = *(uint64_t*)(unknown_rsp_8bf245 + 0x48);
        v5 = *(uint64_t*)(unknown_rsp_8bf245 + 0x50);
        v8 = *(uint64_t*)(unknown_rsp_8bf245 + 0x58);
        v7 = *(uint64_t*)(unknown_rsp_8bf245 + 0x60);
        v4 = *(uint64_t*)(unknown_rsp_8bf245 + 0x68);
        v11 = *(uint64_t*)(unknown_rsp_8bf245 + 0x70);
        v1 = unknown_rsp_8bf245;
        v2 = unknown_r14_8bf245;
        v3 = unknown_rbp_8bf245;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v13 = v1 + 0x68;
    *(uint64_t*)v13 = v4;
    uint64_t v14 = v1 - 0x10;
    *(uint64_t*)v14 = 0;
    uint64_t v15 = v1 + 0x50;
    *(uint64_t*)v15 = v5;
    uint64_t v16 = v1 + 0x38;
    *(uint64_t*)v16 = v6;
    uint64_t v17 = v1 + 0x60;
    *(uint64_t*)v17 = v7;
    uint64_t v18 = v1 + 0x58;
    *(uint64_t*)v18 = v8;
    uint64_t v19 = v1 + 0x48;
    *(uint64_t*)v19 = v9;
    uint64_t v20 = v1 + 0x40;
    *(uint64_t*)v20 = v10;
    uint64_t v21 = v1 - 0x189;
    *(uint8_t*)v21 = 0;
    uint64_t v22 = v1 + 8;
    if (*(uint64_t*)v22 != 0) {
        uint64_t v23 = v1 + 0x70;
        *(uint64_t*)v23 = v11;
        *(uint64_t*)v13 = v4;
        uint64_t v27;
        uint64_t v26;
        uint64_t v24;
        uint64_t v25 = encoding_json_Marshal(*(uint64_t*)v22, *(uint64_t*)(v1 + 0x10), v9, v5, v8, v7, v4, v11, &rbx=v27, &rcx=v26, &rdi=v24) /* arguments inferred */;
        if (v24 != 0) {
            uint64_t v28 = runtime_makemap_small(v25) /* arguments inferred */;
            uint64_t v29 = v1 - 0xb8;
            *(uint64_t*)v29 = v28;
            uint64_t *v30 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, v28, &g_9491a7, 2) /* arguments inferred */;
            *v30 = (uint64_t)&g_8e7280;
            if (g_de8f20 != 0) {
                runtime_gcWriteBarrierDX(v30) /* arguments inferred */;
            } else {
                v30[1] = (uint64_t)&g_d53d60;
            }
            uint64_t *v31 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, *(uint64_t*)v29, &g_949572, 3) /* arguments inferred */;
            *v31 = (uint64_t)&g_8e9340;
            if (g_de8f20 != 0) {
                runtime_gcWriteBarrierDX(v31) /* arguments inferred */;
            } else {
                v31[1] = (uint64_t)&g_a7cf40;
            }
            return main_writeQueryJSON(*(uint64_t*)v20, *(uint64_t*)v19, 0x1f4, &g_8fa040, *(uint64_t*)v29) /* arguments inferred */;
        }
        uint64_t v32 = v1 - 0x160;
        *(uint64_t*)v32 = v27;
        *(uint64_t*)v12 = v26;
        uint64_t v33 = v1 - 0x108;
        *(uint64_t*)v33 = v25;
        v34 = (struct s_8be680_1 *)runtime_newobject(&g_918ca0) /* arguments inferred */;
        v34->field_8 = *(uint64_t*)v32;
        v34->field_10 = *(uint64_t*)v12;
        if (g_de8f20 != 0) {
            v34 = (struct s_8be680_1 *)runtime_gcWriteBarrierDX(v34) /* arguments inferred */;
        } else {
            v34->field_0 = *(uint64_t*)v33;
        }
        v34->field_18 = 0;
        v34->field_20 = 0xffffffffffffffff;
        v5 = *(uint64_t*)v15;
        v7 = *(uint64_t*)v17;
        v4 = *(uint64_t*)v13;
        v11 = *(uint64_t*)v23;
        v6 = *(uint64_t*)v16;
        v35 = (uint64_t)&g_a7de60;
    } else {
        v34 = 0;
        v35 = 0;
    }
    *(uint64_t*)(v1 - 0x138) = (uint64_t)v34;
    *(uint64_t*)(v1 - 0x180) = v35;
    uint64_t v36 = *(uint64_t*)(v5 + 0xe8);
    uint64_t v37 = *(uint64_t*)(v5 + 0xf0);
    if (v36 == 0) {
        v37 = g_d8f5f8;
        v36 = (uint64_t)&g_a80848;
    }
    uint64_t v38 = v1 - 0x188;
    *(uint64_t*)v38 = v36;
    uint64_t v39 = v1 - 0x148;
    *(uint64_t*)v39 = v37;
    uint64_t v40 = runtime_concatstring2(0, *(uint64_t*)(v6 + 8), *(uint64_t*)(v6 + 0x10), v4, v11, v7, v4, v11, v35) /* arguments inferred */;
    uint64_t v42;
    uint64_t v41 = net_http_NewRequestWithContext(*(uint64_t*)v38, *(uint64_t*)v39, *(uint64_t*)v18, *(uint64_t*)v17, v40, &rbx=v42) /* arguments inferred */;
    if (v42 != 0) {
        uint64_t v43 = runtime_makemap_small(v41) /* arguments inferred */;
        uint64_t v44 = v1 - 0x100;
        *(uint64_t*)v44 = v43;
        uint64_t *v45 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, v43, &g_9491a7, 2) /* arguments inferred */;
        *v45 = (uint64_t)&g_8e7280;
        if (g_de8f20 != 0) {
            runtime_gcWriteBarrierDX(v45) /* arguments inferred */;
        } else {
            v45[1] = (uint64_t)&g_d53d60;
        }
        uint64_t *v46 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, *(uint64_t*)v44, &g_949572, 3) /* arguments inferred */;
        *v46 = (uint64_t)&g_8e9340;
        if (g_de8f20 != 0) {
            runtime_gcWriteBarrierDX(v46) /* arguments inferred */;
        } else {
            v46[1] = 0xa7cf40;
        }
        return main_writeQueryJSON(*(uint64_t*)v20, *(uint64_t*)v19, 0x1f4, 0x8fa040, *(uint64_t*)v44) /* arguments inferred */;
    }
    if (*(uint64_t*)v22 != 0) {
        uint64_t v47 = v1 - 0x140;
        *(uint64_t*)v47 = v41;
        uint64_t v48 = *(uint64_t*)(v41 + 0x38);
        uint64_t v49 = v1 - 0x120;
        *(uint64_t*)v49 = v48;
        uint64_t v51;
        uint64_t v50 = net_textproto_CanonicalMIMEHeaderKey(&g_94e222, 0xc, v48, &rbx=v51) /* arguments inferred */;
        uint64_t v52 = v1 - 0xc0;
        *(uint64_t*)v52 = v50;
        uint64_t v53 = v1 - 0x150;
        *(uint64_t*)v53 = v51;
        uint64_t v54 = runtime_newobject(&g_8eaba0) /* arguments inferred */;
        uint64_t v55 = v1 - 0xc8;
        *(uint64_t*)v55 = v54;
        *(uint64_t*)(v54 + 8) = 0x1f;
        *(uint64_t*)v54 = (uint64_t)&g_963986;
        struct s_8be680_2 *v56 = (struct s_8be680_2 *)runtime_mapassign_faststr(&g_924140, *(uint64_t*)v49, *(uint64_t*)v52, *(uint64_t*)v53) /* arguments inferred */;
        v56->field_8 = v56->field_10 = 1;
        if (g_de8f20 != 0) {
            runtime_gcWriteBarrierCX(v56) /* arguments inferred */;
        } else {
            v56->field_0 = *(uint64_t*)v55;
        }
        v41 = *(uint64_t*)v47;
    }
    uint64_t *v57 = *(uint64_t **)v16;
    uint64_t v60;
    uint64_t v59;
    struct s_8be680_3 *v58 = (struct s_8be680_3 *)net_http___Client__do(v57[6], v41, v57, &rbx=v60, &rcx=v59) /* arguments inferred */;
    if (v60 == 0) {
        uint64_t v61 = v1 - 0xb0;
        *(uint64_t*)v61 = (uint64_t)v58;
        uint64_t v62 = v1 - 0xa8;
        uint64_t v63 = v58->field_40;
        uint64_t v64 = v58->field_48;
        *(uint128_t*)v62 = unknown_xmm15_8bea59;
        uint64_t v65 = v1 - 0x98;
        *(uint64_t*)v62 = (uint64_t)main___adminAPI__forward_func1 /* 0x8bf280 */;
        *(uint64_t*)(v1 - 0xa0) = v63;
        *(uint64_t*)v65 = v64;
        *(uint64_t*)v14 = v62;
        *(uint8_t*)v21 = 1;
        uint64_t v66 = v58->field_48;
        uint64_t v67 = v1 - 0x130;
        *(uint64_t*)v67 = v66;
        uint64_t v70;
        uint64_t v69;
        uint64_t v68 = runtime_convI2I(&g_902940, v58->field_40, v66, &rbx=v70, &rcx=v69) /* arguments inferred */;
        uint64_t v71 = v1 - 0xe0;
        *(uint64_t*)v71 = v68;
        v72 = (uint64_t *)runtime_newobject(&g_910b20, /*?*/ v70, /*?*/ v69) /* arguments inferred */;
        *v72 = *(uint64_t*)v71;
        if (g_de8f20 != 0) {
            v72 = (uint64_t *)runtime_gcWriteBarrierCX(v72) /* arguments inferred */;
        } else {
            v72[1] = *(uint64_t*)v67;
        }
        v72[2] = 0x100000;
        uint64_t v75;
        uint64_t v74;
        uint64_t v73 = io_ReadAll(&g_a7e0e0, v72, &rbx=v75, &rcx=v74) /* arguments inferred */;
        uint64_t v76 = v1 - 0x110;
        *(uint64_t*)v76 = v73;
        uint64_t v77 = v1 - 0x170;
        *(uint64_t*)v77 = v75;
        uint64_t v78 = v1 - 0x168;
        *(uint64_t*)v78 = v74;
        uint64_t v79 = ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v20 + 0x18))(*(uint64_t*)v19) /* arguments inferred */;
        uint64_t v80 = v1 - 0xe8;
        *(uint64_t*)v80 = v79;
        uint64_t v82;
        uint64_t v81 = net_textproto_CanonicalMIMEHeaderKey(&g_94e222, 0xc, &rbx=v82) /* arguments inferred */;
        uint64_t v83 = v1 - 0xc0;
        *(uint64_t*)v83 = v81;
        uint64_t v84 = v1 - 0x150;
        *(uint64_t*)v84 = v82;
        uint64_t v85 = runtime_newobject(&g_8eaba0) /* arguments inferred */;
        uint64_t v86 = v1 - 0xf0;
        *(uint64_t*)v86 = v85;
        *(uint64_t*)(v85 + 8) = 0x1f;
        *(uint64_t*)v85 = (uint64_t)&g_963986;
        struct s_8be680_7 *v87 = (struct s_8be680_7 *)runtime_mapassign_faststr(&g_924140, *(uint64_t*)v80, *(uint64_t*)v83, *(uint64_t*)v84) /* arguments inferred */;
        v87->field_8 = v87->field_10 = 1;
        if (g_de8f20 != 0) {
            runtime_gcWriteBarrierCX(v87) /* arguments inferred */;
        } else {
            v87->field_0 = *(uint64_t*)v86;
        }
        uint64_t v88 = ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v20 + 0x18))(*(uint64_t*)v19) /* arguments inferred */;
        uint64_t v89 = v1 - 0x128;
        *(uint64_t*)v89 = v88;
        uint64_t v91;
        uint64_t v90 = net_textproto_CanonicalMIMEHeaderKey(&g_94ef2c, 0xd, &rbx=v91) /* arguments inferred */;
        *(uint64_t*)v83 = v90;
        *(uint64_t*)v84 = v91;
        uint64_t v92 = runtime_newobject(&g_8eaba0) /* arguments inferred */;
        uint64_t v93 = v1 - 0xf8;
        *(uint64_t*)v93 = v92;
        *(uint64_t*)(v92 + 8) = 8;
        *(uint64_t*)v92 = (uint64_t)&g_94bce4;
        struct s_8be680_8 *v94 = (struct s_8be680_8 *)runtime_mapassign_faststr(&g_924140, *(uint64_t*)v89, *(uint64_t*)v83, *(uint64_t*)v84) /* arguments inferred */;
        v94->field_8 = v94->field_10 = 1;
        if (g_de8f20 != 0) {
            runtime_gcWriteBarrierCX(v94) /* arguments inferred */;
        } else {
            v94->field_0 = *(uint64_t*)v93;
        }
        uint64_t *v95 = *(uint64_t **)v20;
        ((uint64_t (*)())v95[5])(*(uint64_t*)v19, *(uint64_t*)(*(uint64_t*)v61 + 0x10), v95) /* arguments inferred */;
        ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v20 + 0x20))(*(uint64_t*)v19, *(uint64_t*)v76, *(uint64_t*)v77, *(uint64_t*)v78) /* arguments inferred */;
        uint64_t v97;
        uint64_t v96 = main_adminMsgOf(*(uint64_t*)v76, *(uint64_t*)v77, *(uint64_t*)v78, &rbx=v97) /* arguments inferred */;
        *(uint64_t*)v83 = v96;
        *(uint64_t*)v84 = v97;
        uint64_t v98 = v1 - 0x40;
        *(uint128_t*)v98 = unknown_xmm15_8bf004;
        uint64_t v99 = v1 - 0x30;
        *(uint128_t*)v99 = unknown_xmm15_8bf004;
        uint64_t v100 = v1 - 0x20;
        *(uint128_t*)v100 = unknown_xmm15_8bf004;
        uint64_t v101 = runtime_convTstring(*(uint64_t*)(v1 + 0x18), *(uint64_t*)(v1 + 0x20)) /* arguments inferred */;
        *(uint64_t*)v98 = (uint64_t)&g_8e9340;
        *(uint64_t*)(v1 - 0x38) = v101;
        uint64_t v102 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v61 + 0x10)) /* arguments inferred */;
        *(uint64_t*)v99 = (uint64_t)&g_8e8a80;
        *(uint64_t*)(v1 - 0x28) = v102;
        uint64_t v103 = runtime_convTstring(*(uint64_t*)v83, *(uint64_t*)v84, (uint64_t)&g_8e8a80) /* arguments inferred */;
        *(uint64_t*)v100 = (uint64_t)&g_8e9340;
        *(uint64_t*)(v1 - 0x18) = v103;
        uint64_t v104 = fmt_Sprintf(&g_953055, 0x11, v98, 3, 3) /* arguments inferred */;
        uint64_t v105 = main___adminAPI__audit(*(uint64_t*)v16, *(uint64_t*)v15, v104) /* arguments inferred */;
        *(uint8_t*)v21 = 0;
        return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v14))(v105) /* arguments inferred */;
    }
    uint64_t v106 = v1 - 0x178;
    *(uint64_t*)v106 = v60;
    uint64_t v107 = v1 - 0x118;
    *(uint64_t*)v107 = v59;
    struct s_8be680_4 *v108 = (struct s_8be680_4 *)*(uint64_t*)v16;
    uint64_t v109 = v1 + 0x18;
    uint64_t v110 = v1 + 0x20;
    uint64_t v111 = runtime_concatstring4(0, &g_958842, 0x14, v108->field_8, v108->field_10, &g_9490bf, 2, *(uint64_t*)v109, *(uint64_t*)v110) /* arguments inferred */;
    main___adminAPI__audit(*(uint64_t*)v16, *(uint64_t*)v15, v111) /* arguments inferred */;
    uint64_t v112 = v1 - 0x70;
    *(uint128_t*)v112 = unknown_xmm15_8beae0;
    uint64_t v113 = v1 - 0x60;
    *(uint128_t*)v113 = unknown_xmm15_8beae0;
    uint64_t v114 = v1 - 0x50;
    *(uint128_t*)v114 = unknown_xmm15_8beae0;
    uint64_t v115 = runtime_convTstring(*(uint64_t*)v109, *(uint64_t*)v110) /* arguments inferred */;
    *(uint64_t*)v112 = (uint64_t)&g_8e9340;
    *(uint64_t*)(v1 - 0x68) = v115;
    struct s_8be680_5 *v116 = (struct s_8be680_5 *)*(uint64_t*)v16;
    uint64_t v117 = runtime_convTstring(v116->field_8, v116->field_10) /* arguments inferred */;
    *(uint64_t*)v113 = (uint64_t)&g_8e9340;
    *(uint64_t*)(v1 - 0x58) = v117;
    uint64_t v118 = *(uint64_t*)v106;
    if (v118 != 0) v118 = *(uint64_t*)(v118 + 8);
    *(uint64_t*)v114 = v118;
    *(uint64_t*)(v1 - 0x48) = *(uint64_t*)v107;
    uint64_t v119 = fmt_Fprintf(&g_a7e520, g_d8ff70, &g_96cb4c, 0x35, v112, 3, 3) /* arguments inferred */;
    uint64_t v120 = runtime_makemap_small(v119) /* arguments inferred */;
    uint64_t v121 = v1 - 0xd0;
    *(uint64_t*)v121 = v120;
    uint64_t *v122 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, v120, &g_9491a7, 2) /* arguments inferred */;
    *v122 = (uint64_t)&g_8e7280;
    if (g_de8f20 != 0) {
        runtime_gcWriteBarrierCX(v122) /* arguments inferred */;
    } else {
        v122[1] = (uint64_t)&g_d53d60;
    }
    uint64_t v123 = v1 - 0x90;
    *(uint128_t*)v123 = unknown_xmm15_8bebe0;
    uint64_t v124 = v1 - 0x80;
    *(uint128_t*)v124 = unknown_xmm15_8bebe0;
    struct s_8be680_6 *v125 = (struct s_8be680_6 *)*(uint64_t*)v16;
    uint64_t v126 = runtime_convTstring(v125->field_8, v125->field_10, v125) /* arguments inferred */;
    *(uint64_t*)v123 = (uint64_t)&g_8e9340;
    *(uint64_t*)(v1 - 0x88) = v126;
    uint64_t v127 = runtime_convT64(g_de8998) /* arguments inferred */;
    *(uint64_t*)v124 = (uint64_t)&g_8e8a80;
    *(uint64_t*)(v1 - 0x78) = v127;
    uint64_t v128 = fmt_Sprintf(&g_9722c9, 0x94, v123, 2, 2) /* arguments inferred */;
    uint64_t v129 = runtime_convTstring(v128) /* arguments inferred */;
    uint64_t v130 = v1 - 0xd8;
    *(uint64_t*)v130 = v129;
    uint64_t *v131 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, *(uint64_t*)v121, &g_949572, 3) /* arguments inferred */;
    *v131 = (uint64_t)&g_8e9340;
    if (g_de8f20 != 0) {
        runtime_gcWriteBarrierDX(v131) /* arguments inferred */;
    } else {
        v131[1] = *(uint64_t*)v130;
    }
    return main_writeQueryJSON(*(uint64_t*)v20, *(uint64_t*)v19, 0x1f6, &g_8fa040, *(uint64_t*)v121) /* arguments inferred */;
}
