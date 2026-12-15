struct s_a15740_1 {
    uint8_t pad_0[0x78];
    uint64_t field_78;
    uint8_t pad_80[0x10];
    uint64_t field_90;
    uint64_t field_98;
};
struct s_a15740_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_a15740_3 {
    uint8_t pad_0[0x60];
    uint64_t field_60;
    uint64_t field_68;
    uint8_t pad_70[8];
    uint64_t field_78;
    uint8_t pad_80[0x10];
    struct s_a15740_2 *field_90;
    uint64_t field_98;
    uint8_t pad_a0[0x38];
    uint8_t field_d8;
};
// assumes: go_internal_amd64 at 44 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void tx2_internal_server___Server__gmNpcApply(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8, uint64_t r9, uint64_t r10, uint64_t r11) {
    extern uint32_t g_19d7cc0;
    extern uint64_t g_197f680, g_197f688;
    uint8_t v105;
    uint64_t v13, v49, v50, v53, v55, v72, v73, v75, v77, v91, v92, v94, v96, v112, v113, v115, v117;
    flags_t v85;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = r11;
    uint64_t v5 = rax;
    uint64_t v6 = rbx;
    uint64_t v7 = rcx;
    uint64_t v8 = rdi;
    uint64_t v9 = rsi;
    uint64_t v10 = r8;
    uint64_t v11 = r9;
    uint64_t v12 = r10;
    while (true) {
        v13 = v1 - 0xf8;
        if (v13 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 0x58) = v5;
        *(uint64_t*)(v1 + 0x60) = v6;
        *(uint64_t*)(v1 + 0x68) = v7;
        *(uint64_t*)(v1 + 0x70) = v8;
        *(uint64_t*)(v1 + 0x78) = v9;
        *(uint64_t*)(v1 + 0x80) = v10;
        *(uint64_t*)(v1 + 0x88) = v11;
        *(uint64_t*)(v1 + 0x90) = v12;
        *(uint8_t*)(v1 + 0x98) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_a161c8 + 0x58);
        v6 = *(uint64_t*)(unknown_rsp_a161c8 + 0x60);
        v7 = *(uint64_t*)(unknown_rsp_a161c8 + 0x68);
        v8 = *(uint64_t*)(unknown_rsp_a161c8 + 0x70);
        v9 = *(uint64_t*)(unknown_rsp_a161c8 + 0x78);
        v10 = *(uint64_t*)(unknown_rsp_a161c8 + 0x80);
        v11 = *(uint64_t*)(unknown_rsp_a161c8 + 0x88);
        v12 = *(uint64_t*)(unknown_rsp_a161c8 + 0x90);
        v4 = *(uint8_t*)(unknown_rsp_a161c8 + 0x98);
        v1 = unknown_rsp_a161c8;
        v2 = unknown_r14_a161c8;
        v3 = unknown_rbp_a161c8;
    }
    uint64_t v14 = v1 - 8;
    *(uint64_t*)v14 = v3;
    uint64_t v15 = v1 + 0x98;
    *(uint8_t*)v15 = v4;
    uint64_t v16 = v1 - 0xc0;
    *(uint64_t*)v16 = v5;
    uint64_t v17 = v1 - 0x100;
    *(uint64_t*)v17 = v6;
    uint64_t v18 = v1 + 0x68;
    *(uint64_t*)v18 = v7;
    uint64_t v19 = v1 + 0x70;
    *(uint64_t*)v19 = v8;
    uint64_t v20 = v1 + 0x78;
    *(uint64_t*)v20 = v9;
    uint64_t v21 = v1 + 0x80;
    *(uint64_t*)v21 = v10;
    uint64_t v22 = v1 + 0x88;
    *(uint64_t*)v22 = v11;
    uint64_t v23 = v1 + 0x90;
    *(uint64_t*)v23 = v12;
    uint64_t v24 = v1 - 0x28;
    uint64_t v25 = v1 - 0x188;
    *(uint64_t*)v25 = v14;
    uint64_t v26 = sub_465630(v5, v6, v7, v24, v9, v10, v11, v12, v4) /* arguments inferred */;
    uint64_t v27 = v1 - 0x58;
    uint64_t v28 = v1 - 0x88;
    *(uint64_t*)v25 = *(uint64_t*)v25;
    sub_465630(v26) /* arguments inferred */;
    uint64_t v29 = *(uint64_t*)v25;
    uint64_t v30 = g_197f688;
    *(uint64_t*)(v1 - 0x30) = g_197f680;
    *(uint64_t*)v24 = v30;
    struct s_a15740_1 *v31 = (struct s_a15740_1 *)tx2_internal_guidenpc_ByPlaceID(/* unknown arguments */);
    if (v31 == 0) {
        uint64_t v32 = v1 - 0xb8;
        *(uint128_t*)v32 = unknown_xmm15_a15814;
        uint64_t v33 = runtime_convT64(*(uint64_t*)v17) /* arguments inferred */;
        *(uint64_t*)v32 = (uint64_t)&g_c42360;
        *(uint64_t*)(v1 - 0xb0) = v33;
        uint64_t v35;
        uint64_t v34 = fmt_Sprintf(&g_d15081, 0x37, v32, 1, 1, &rbx=v35) /* arguments inferred */;
        *(uint64_t*)(v1 - 0x50) = v34;
        *(uint64_t*)(v1 - 0x48) = v35;
        *(uint64_t*)v25 = v29;
        sub_46599a(v34) /* arguments inferred */;
        return;
    }
    uint64_t v36 = v31->field_90;
    uint64_t v37 = v1 - 0xd8;
    *(uint64_t*)v37 = v36;
    uint64_t v38 = v1 - 0x118;
    *(uint64_t*)v38 = v31->field_98;
    uint64_t v39 = v31->field_78;
    uint64_t v40 = v1 - 0x120;
    *(uint64_t*)v40 = v39;
    uint8_t v41 = *(uint8_t*)v15;
    if (v41 == 0) {
        uint64_t v43;
        uint64_t v44;
        uint64_t v45;
        uint64_t v42 = tx2_internal_server_resolveAppearance(v18, v31, v36, v41, v39, &rbx=v43, &rdi=v44, &rsi=v45) /* arguments inferred */;
        uint64_t v46 = v1 - 0xe0;
        *(uint64_t*)v46 = v44;
        uint64_t v47 = v1 - 0x128;
        *(uint64_t*)v47 = v45;
        uint64_t v48 = v1 - 0x18;
        v49 = *(uint64_t*)v48;
        v50 = v49 + v43;
        uint64_t v51 = v1 - 0x108;
        *(uint64_t*)v51 = v50;
        uint64_t v52 = v1 - 0x10;
        v53 = *(uint64_t*)v52;
        uint64_t v54 = v1 - 0x20;
        v55 = *(uint64_t*)v54;
        if (v53 < v50) {
            *(uint64_t*)(v1 - 0x138) = v43;
            uint64_t v56 = v1 - 0x110;
            *(uint64_t*)v56 = v49;
            *(uint64_t*)v13 = v42;
            v55 = runtime_growslice(&g_c42c20, v55, v49, v53, v50, v53, v55, &rcx=v53) /* arguments inferred */;
            v50 = *(uint64_t*)v51;
            v49 = *(uint64_t*)v56;
        }
        if (v49 > v50) {
            runtime_panicSliceB(v49) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v57 = v1 - 0xc8;
        *(uint64_t*)v57 = v55;
        uint64_t v58 = v1 - 0x110;
        *(uint64_t*)v58 = v53;
        runtime_typedslicecopy(&g_c42c20, ((v49 << 4) & (uint64_t)((int64_t)(v49 - v53) >> 63)) + v55) /* arguments inferred */;
        *(uint64_t*)v54 = *(uint64_t*)v57;
        *(uint64_t*)v48 = *(uint64_t*)v51;
        *(uint64_t*)v52 = *(uint64_t*)v58;
        if (*(uint64_t*)v47 != 0) {
            *(uint64_t*)(v1 - 0x50) = *(uint64_t*)v46;
            *(uint64_t*)(v1 - 0x48) = *(uint64_t*)v47;
            *(uint64_t*)v25 = v29;
            sub_46599a(*(uint64_t*)v46) /* arguments inferred */;
            return;
        }
        uint64_t v59 = tx2_internal_guidenpc_ApplyOverride(*(uint64_t*)v17, *(uint64_t*)v18, *(uint64_t*)v19, *(uint64_t*)v20, *(uint64_t*)v21, *(uint64_t*)v22, *(uint64_t*)v23) /* arguments inferred */;
        if (v59 != 0) {
            uint64_t v60 = ((uint64_t (*)())*(uint64_t*)(v59 + 0x18))(/* unknown arguments */);
            uint64_t v62;
            uint64_t v61 = runtime_concatstring2(0, &g_cddc3b, 0xf, v60, &rbx=v62) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x50) = v61;
            *(uint64_t*)(v1 - 0x48) = v62;
            *(uint64_t*)v25 = v29;
            sub_46599a(v61) /* arguments inferred */;
            return;
        }
    } else {
        uint64_t v63 = tx2_internal_guidenpc_ClearOverride(*(uint64_t*)v17) /* arguments inferred */;
        if (v63 != 0) {
            uint64_t v64 = ((uint64_t (*)())*(uint64_t*)(v63 + 0x18))(/* unknown arguments */);
            uint64_t v66;
            uint64_t v65 = runtime_concatstring2(0, &g_cdde66, 0xf, v64, &rbx=v66) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x50) = v65;
            *(uint64_t*)(v1 - 0x48) = v66;
            *(uint64_t*)v25 = v29;
            sub_46599a(v65) /* arguments inferred */;
            return;
        }
    }
    struct s_a15740_3 *v67 = (struct s_a15740_3 *)tx2_internal_server___Server__gmNpcRowOf(*(uint64_t*)v16, *(uint64_t*)v17) /* arguments inferred */;
    uint64_t v68 = v1 - 0xf0;
    *(uint64_t*)v68 = (uint64_t)v67;
    if (v67 != 0) {
        *(uint64_t*)(v1 - 0x40) = (uint64_t)v67;
        if (v67->field_d8 == 0) {
            uint64_t v69 = v1 - 0xb8;
            *(uint128_t*)v69 = unknown_xmm15_a15a56;
            uint64_t v70 = v67->field_60;
            uint64_t v71 = runtime_convTstring(v70, v67->field_68, v70) /* arguments inferred */;
            *(uint64_t*)v69 = (uint64_t)&g_c42c20;
            *(uint64_t*)(v1 - 0xb0) = v71;
            v72 = fmt_Sprintf(&g_d1cc2b, 0x41, v69, 1, 1, &rbx=v73) /* arguments inferred */;
            uint64_t v74 = v1 - 0x18;
            v75 = *(uint64_t*)v74;
            uint64_t v76 = v1 - 0x20;
            v77 = *(uint64_t*)v76;
            uint64_t v78 = v1 - 0x10;
            uint64_t v79 = v75 + 1;
            if (*(uint64_t*)v78 < v79) {
                uint64_t v80 = v1 - 0x108;
                *(uint64_t*)v80 = v73;
                uint64_t v81 = v1 - 0xd0;
                *(uint64_t*)v81 = v72;
                uint64_t v82;
                v77 = runtime_growslice(&g_c42c20, v77, v75, *(uint64_t*)v78, v79, &rbx=v75, &rcx=v82) /* arguments inferred */;
                *(uint64_t*)v78 = v82;
                *(uint64_t*)v76 = v77;
                v72 = *(uint64_t*)v81;
                v73 = *(uint64_t*)v80;
            }
            *(uint64_t*)v74 = v75 + 1;
            uint64_t v83 = v77 + (v75 << 4);
            *(uint64_t*)(v83 + 8) = v73;
            if (g_19d7cc0 != 0) {
                runtime_gcWriteBarrier(v72) /* arguments inferred */;
            } else {
                *(uint64_t*)v83 = v72;
            }
            v67 = (struct s_a15740_3 *)*(uint64_t*)v68;
        }
        struct s_a15740_2 *v84 = v67->field_90;
        if (v67->field_98 != 0x10) {
            v85 = __flags_x86_logic_and8(*(uint8_t*)v15, *(uint8_t*)v15);
        } else if (v84->field_0 != 0x727265766f5f6d67) {
            v85 = __flags_x86_logic_and8(*(uint8_t*)v15, *(uint8_t*)v15);
        } else if (v84->field_8 == 0x7373696d5f656469) {
            uint64_t v86 = v1 - 0xa8;
            *(uint128_t*)v86 = unknown_xmm15_a15a56;
            uint64_t v87 = v1 - 0x98;
            *(uint128_t*)v87 = unknown_xmm15_a15a56;
            uint64_t v88 = v67->field_60;
            uint64_t v89 = runtime_convTstring(v88, v67->field_68, v88) /* arguments inferred */;
            *(uint64_t*)v86 = (uint64_t)&g_c42c20;
            *(uint64_t*)(v1 - 0xa0) = v89;
            uint64_t v90 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v68 + 0x70)) /* arguments inferred */;
            *(uint64_t*)v87 = (uint64_t)&g_c42360;
            *(uint64_t*)(v1 - 0x90) = v90;
            v91 = fmt_Sprintf(&g_d52f4b, 0x9b, v86, 2, 2, &rbx=v92) /* arguments inferred */;
            uint64_t v93 = v1 - 0x18;
            v94 = *(uint64_t*)v93;
            uint64_t v95 = v1 - 0x20;
            v96 = *(uint64_t*)v95;
            uint64_t v97 = v1 - 0x10;
            uint64_t v98 = v94 + 1;
            if (*(uint64_t*)v97 < v98) {
                uint64_t v99 = v1 - 0x108;
                *(uint64_t*)v99 = v92;
                uint64_t v100 = v1 - 0xd0;
                *(uint64_t*)v100 = v91;
                uint64_t v101;
                v96 = runtime_growslice(&g_c42c20, v96, v94, *(uint64_t*)v97, v98, &rbx=v94, &rcx=v101) /* arguments inferred */;
                *(uint64_t*)v97 = v101;
                *(uint64_t*)v95 = v96;
                v91 = *(uint64_t*)v100;
                v92 = *(uint64_t*)v99;
            }
            *(uint64_t*)v93 = v94 + 1;
            uint64_t v102 = v96 + (v94 << 4);
            *(uint64_t*)(v102 + 8) = v92;
            if (g_19d7cc0 != 0) {
                runtime_gcWriteBarrier(v91) /* arguments inferred */;
                v85 = __flags_x86_logic_and8(*(uint8_t*)v15, *(uint8_t*)v15);
            } else {
                *(uint64_t*)v102 = v91;
                v85 = __flags_x86_logic_and8(*(uint8_t*)v15, *(uint8_t*)v15);
            }
            v67 = (struct s_a15740_3 *)*(uint64_t*)v68;
        } else {
            v85 = __flags_x86_logic_and8(*(uint8_t*)v15, *(uint8_t*)v15);
        }
        if (__x86_cond_e(v85)) {
            if (*(uint64_t*)v21 != 0 || *(uint64_t*)v20 != 0) {
                uint64_t v103 = v67->field_68;
                uint64_t v104 = v67->field_60;
                if (v103 == *(uint64_t*)v38) {
                    v105 = runtime_memequal(v104, *(uint64_t*)v37, v103) /* arguments inferred */;
                    v67 = (struct s_a15740_3 *)*(uint64_t*)v68;
                } else {
                    v105 = 0;
                }
            } else {
                v105 = 0;
            }
        } else {
            v105 = 0;
        }
        if (v105 != 0 && v67->field_78 == *(uint64_t*)v40) {
            *(uint128_t*)v28 = unknown_xmm15_a15a56;
            uint64_t v106 = v1 - 0x78;
            *(uint128_t*)v106 = unknown_xmm15_a15a56;
            uint64_t v107 = v1 - 0x68;
            *(uint128_t*)v107 = unknown_xmm15_a15a56;
            uint64_t v108 = v67->field_60;
            uint64_t v109 = runtime_convTstring(v108, v67->field_68, v108) /* arguments inferred */;
            *(uint64_t*)v28 = (uint64_t)&g_c42c20;
            *(uint64_t*)(v1 - 0x80) = v109;
            uint64_t v110 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v68 + 0x70)) /* arguments inferred */;
            *(uint64_t*)v106 = (uint64_t)&g_c42360;
            *(uint64_t*)(v1 - 0x70) = v110;
            uint64_t v111 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v68 + 0x78)) /* arguments inferred */;
            *(uint64_t*)v107 = (uint64_t)&g_c42360;
            *(uint64_t*)(v1 - 0x60) = v111;
            v112 = fmt_Sprintf(&g_d5f7e2, 0xd3, v28, 3, 3, &rbx=v113) /* arguments inferred */;
            uint64_t v114 = v1 - 0x18;
            v115 = *(uint64_t*)v114;
            uint64_t v116 = v1 - 0x20;
            v117 = *(uint64_t*)v116;
            uint64_t v118 = v1 - 0x10;
            uint64_t v119 = v115 + 1;
            if (*(uint64_t*)v118 < v119) {
                uint64_t v120 = v1 - 0xd0;
                *(uint64_t*)v120 = v112;
                uint64_t v121 = v1 - 0x108;
                *(uint64_t*)v121 = v113;
                uint64_t v122;
                v117 = runtime_growslice(&g_c42c20, v117, v115, *(uint64_t*)v118, v119, &rbx=v115, &rcx=v122) /* arguments inferred */;
                *(uint64_t*)v118 = v122;
                *(uint64_t*)v116 = v117;
                v112 = *(uint64_t*)v120;
                v113 = *(uint64_t*)v121;
            }
            *(uint64_t*)v114 = v115 + 1;
            uint64_t v123 = v117 + (v115 << 4);
            *(uint64_t*)(v123 + 8) = v113;
            if (g_19d7cc0 != 0) {
                runtime_gcWriteBarrier(v112) /* arguments inferred */;
            } else {
                *(uint64_t*)v123 = v112;
            }
        }
    }
    uint64_t v125;
    uint64_t v126;
    uint64_t v124 = tx2_internal_server___Server__gmNpcRefresh(*(uint64_t*)v16, *(uint64_t*)v17, &rbx=v125, &rcx=v126) /* arguments inferred */;
    uint64_t v127 = v1 - 0xe8;
    *(uint64_t*)v127 = v125;
    uint64_t v128 = v1 - 0x130;
    *(uint64_t*)v128 = v126;
    *(uint64_t*)(v1 - 0x38) = v124;
    *(uint8_t*)v27 = 1;
    uint64_t v130;
    uint64_t v129 = tx2_internal_server_rowSummary(*(uint64_t*)v68, /*?*/ v125, &rbx=v130) /* arguments inferred */;
    uint64_t v131 = v1 - 0xd0;
    *(uint64_t*)v131 = v129;
    *(uint64_t*)v17 = v130;
    uint64_t v132 = v1 - 0xa8;
    *(uint128_t*)v132 = unknown_xmm15_a15eea;
    uint64_t v133 = v1 - 0x98;
    *(uint128_t*)v133 = unknown_xmm15_a15eea;
    uint64_t v134 = runtime_convTstring(g_197f680, g_197f688, g_197f680) /* arguments inferred */;
    *(uint64_t*)v132 = (uint64_t)&g_c42c20;
    *(uint64_t*)(v1 - 0xa0) = v134;
    uint64_t v135 = runtime_convTstring(*(uint64_t*)v131, *(uint64_t*)v17, (uint64_t)&g_c42c20) /* arguments inferred */;
    *(uint64_t*)v133 = (uint64_t)&g_c42c20;
    *(uint64_t*)(v1 - 0x90) = v135;
    uint64_t v137;
    uint64_t v136 = fmt_Sprintf(&g_cedd8f, 0x17, v132, 2, 2, &rbx=v137) /* arguments inferred */;
    uint64_t v138 = v1 - 0x50;
    *(uint64_t*)v138 = v136;
    uint64_t v139 = v1 - 0x48;
    *(uint64_t*)v139 = v137;
    if (*(uint64_t*)v128 != 0) {
        uint64_t v140;
        v136 = runtime_concatstring3(0, *(uint64_t*)v138, *(uint64_t*)v139, &g_cd1099, 3, *(uint64_t*)v127, *(uint64_t*)v128, &rbx=v140) /* arguments inferred */;
        *(uint64_t*)v138 = v136;
        *(uint64_t*)v139 = v140;
    }
    *(uint64_t*)v25 = v29;
    sub_46599a(v136) /* arguments inferred */;
}
