struct s_7d51e0_1 {
    uint8_t pad_0[0x38];
    uint64_t field_38;
    uint64_t field_40;
};
struct s_7d51e0_2 {
    uint8_t pad_0[0x38];
    uint64_t field_38;
    uint64_t field_40;
};
// assumes: go_internal_amd64 at 33 calls with inferred arguments
uint64_t tx2_internal_actcode___Manager__writeLogFile(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8, uint64_t r9, uint64_t r10, uint64_t r11) {
    uint64_t v13, v78, v92, v94, v96, v97;
    struct s_7d51e0_2 *v79;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = r11;
    uint64_t v5 = rax;
    uint64_t v6 = r10;
    uint64_t v7 = r9;
    uint64_t v8 = r8;
    uint64_t v9 = rsi;
    uint64_t v10 = rcx;
    uint64_t v11 = rbx;
    uint64_t v12 = rdi;
    while (true) {
        v13 = v1 - 0xe0;
        if (v13 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v11;
        *(uint64_t*)(v1 + 0x18) = v10;
        *(uint64_t*)(v1 + 0x20) = v12;
        *(uint64_t*)(v1 + 0x28) = v9;
        *(uint64_t*)(v1 + 0x30) = v8;
        *(uint64_t*)(v1 + 0x38) = v7;
        *(uint64_t*)(v1 + 0x40) = v6;
        *(uint64_t*)(v1 + 0x48) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_7d5ac6 + 8);
        v11 = *(uint64_t*)(unknown_rsp_7d5ac6 + 0x10);
        v10 = *(uint64_t*)(unknown_rsp_7d5ac6 + 0x18);
        v12 = *(uint64_t*)(unknown_rsp_7d5ac6 + 0x20);
        v9 = *(uint64_t*)(unknown_rsp_7d5ac6 + 0x28);
        v8 = *(uint64_t*)(unknown_rsp_7d5ac6 + 0x30);
        v7 = *(uint64_t*)(unknown_rsp_7d5ac6 + 0x38);
        v6 = *(uint64_t*)(unknown_rsp_7d5ac6 + 0x40);
        v4 = *(uint64_t*)(unknown_rsp_7d5ac6 + 0x48);
        v1 = unknown_rsp_7d5ac6;
        v2 = unknown_r14_7d5ac6;
        v3 = unknown_rbp_7d5ac6;
    }
    uint64_t v14 = v1 - 0x160;
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 0x48) = v4;
    uint64_t v15 = v1 + 8;
    *(uint64_t*)v15 = v5;
    uint64_t v16 = v1 - 0xc0;
    *(uint64_t*)v16 = v6;
    uint64_t v17 = v1 - 0xc8;
    *(uint64_t*)v17 = v7;
    uint64_t v18 = v1 + 0x30;
    *(uint64_t*)v18 = v8;
    uint64_t v19 = v1 + 0x28;
    *(uint64_t*)v19 = v9;
    uint64_t v20 = v1 - 0x60;
    *(uint64_t*)v20 = v4;
    uint64_t v21 = v1 + 0x18;
    *(uint64_t*)v21 = v10;
    uint64_t v22 = v1 + 0x10;
    *(uint64_t*)v22 = v11;
    uint64_t v23 = *(uint64_t*)(v5 + 0x40);
    uint64_t v29;
    uint64_t v30;
    uint64_t v28;
    uint64_t v27;
    uint64_t v26;
    uint64_t v25;
    uint64_t v24;
    strings_TrimSpace(*(uint64_t*)(v5 + 0x38), v23, v10, v23, v9, v8, v7, v6, v4, &rbx=v29, &rdi=v30, &rsi=v28, &r8=v27, &r9=v26, &r10=v25, &r11=v24) /* arguments inferred */;
    if (v29 == 0) return 0;
    struct s_7d51e0_1 *v31 = (struct s_7d51e0_1 *)*(uint64_t*)v15;
    uint64_t v33;
    uint64_t v32 = path_filepath_Dir(v31->field_38, v31->field_40, v31, /*?*/ v30, /*?*/ v28, /*?*/ v27, /*?*/ v26, /*?*/ v25, /*?*/ v24, &rbx=v33) /* arguments inferred */;
    if (v33 != 0) {
        if (v33 != 1 || *(uint8_t*)v32 != 0x2e) {
            uint64_t v34 = os_MkdirAll(v32) /* arguments inferred */;
            if (v34 != 0) return v34;
        }
    }
    uint64_t v35 = v1 - 0x48;
    *(uint128_t*)v35 = unknown_xmm15_7d5280;
    uint64_t v36 = v1 - 0x38;
    *(uint128_t*)v36 = unknown_xmm15_7d5280;
    uint64_t v37 = v1 - 0x58;
    *(uint128_t*)v37 = unknown_xmm15_7d5280;
    uint64_t v38 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v15 + 0x28)) /* arguments inferred */;
    *(uint64_t*)v37 = (uint64_t)&g_c42360;
    uint64_t v39 = v1 - 0x50;
    *(uint64_t*)v39 = v38;
    uint64_t v40 = fmt_Sprintf(&g_cd3726, 7, v37, 1, 1) /* arguments inferred */;
    uint64_t v42;
    uint64_t v41 = runtime_concatstring3(0, &g_d077f8, 0x2a, v40, &rbx=v42) /* arguments inferred */;
    if (*(uint64_t*)v35 == 0) {
        *(uint64_t*)v35 = v35;
    } else if (*(uint64_t*)v35 != v35) {
        runtime_gopanic(&g_c42c20, &g_1010f20, *(uint64_t*)v35) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v43 = *(uint64_t*)v36;
    uint64_t v44 = v42 + v43;
    uint64_t v45 = v1 - 0xd0;
    *(uint64_t*)v45 = v44;
    uint64_t v46 = v1 - 0x30;
    uint64_t v47 = *(uint64_t*)v46;
    uint64_t v48 = v1 - 0x40;
    uint64_t v49 = *(uint64_t*)v48;
    if (v47 < v44) {
        uint64_t v50 = v1 - 0xd8;
        *(uint64_t*)v50 = v43;
        *(uint64_t*)(v1 - 0xf0) = v42;
        uint64_t v51 = v1 - 0x80;
        *(uint64_t*)v51 = v41;
        v49 = runtime_growslice(&g_c42ea0, v49, v43, v47, v44, v49, &rcx=v47) /* arguments inferred */;
        v41 = *(uint64_t*)v51;
        v43 = *(uint64_t*)v50;
    }
    uint64_t v52 = v1 - 0xd8;
    *(uint64_t*)v52 = v47;
    uint64_t v53 = v1 - 0x68;
    *(uint64_t*)v53 = v49;
    runtime_memmove(v49 + v43, v41) /* arguments inferred */;
    *(uint64_t*)v36 = *(uint64_t*)v45;
    *(uint64_t*)v46 = *(uint64_t*)v52;
    *(uint64_t*)v48 = *(uint64_t*)v53;
    uint64_t v55;
    uint64_t v54 = time_Time_Format(*(uint64_t*)v17, *(uint64_t*)v16, *(uint64_t*)v20, &g_ce3c6d, 0x13, &rbx=v55) /* arguments inferred */;
    *(uint64_t*)v14 = (uint64_t)&g_100fed8;
    *(uint64_t*)(v1 - 0x158) = 1;
    uint64_t v59;
    uint64_t v58;
    uint64_t v57;
    uint64_t v56 = runtime_concatstring5(v1 - 0xb8, &g_cd70be, 0xb, *(uint64_t*)v19, *(uint64_t*)v18, &g_ce278c, 0x12, v54, /*?*/ v55, &rbx=v59, &r9=v58, &r10=v57) /* arguments inferred */;
    if (*(uint64_t*)v35 == 0) {
        *(uint64_t*)v35 = v35;
    } else if (*(uint64_t*)v35 != v35) {
        runtime_gopanic(&g_c42c20, &g_1010f20) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v60 = *(uint64_t*)v36;
    uint64_t v61 = v59 + v60;
    *(uint64_t*)v45 = v61;
    uint64_t v62 = *(uint64_t*)v46;
    uint64_t v63 = *(uint64_t*)v48;
    if (v62 < v61) {
        *(uint64_t*)v52 = v60;
        uint64_t v64 = v1 - 0x88;
        *(uint64_t*)v64 = v56;
        *(uint64_t*)(v1 - 0xf8) = v59;
        v63 = runtime_growslice(&g_c42ea0, v63, v60, v62, v61, v35, /*?*/ v58, /*?*/ v57, &rcx=v62) /* arguments inferred */;
        v56 = *(uint64_t*)v64;
        v60 = *(uint64_t*)v52;
    }
    *(uint64_t*)v52 = v62;
    *(uint64_t*)v53 = v63;
    runtime_memmove(v63 + v60, v56) /* arguments inferred */;
    *(uint64_t*)v36 = *(uint64_t*)v45;
    *(uint64_t*)v46 = *(uint64_t*)v52;
    *(uint64_t*)v48 = *(uint64_t*)v53;
    *(uint128_t*)v37 = unknown_xmm15_7d556c;
    uint64_t v65 = runtime_convT64(*(uint64_t*)v21) /* arguments inferred */;
    *(uint64_t*)v37 = (uint64_t)&g_c42360;
    *(uint64_t*)v39 = v65;
    uint64_t v66 = fmt_Sprintf(&g_cd0742, 2, v37, 1, 1) /* arguments inferred */;
    uint64_t v68;
    uint64_t v67 = runtime_concatstring3(0, &g_cd226d, 6, v66, &rbx=v68) /* arguments inferred */;
    if (*(uint64_t*)v35 == 0) {
        *(uint64_t*)v35 = v35;
    } else if (*(uint64_t*)v35 != v35) {
        runtime_gopanic(&g_c42c20, &g_1010f20) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v69 = *(uint64_t*)v36;
    uint64_t v70 = v68 + v69;
    *(uint64_t*)v45 = v70;
    uint64_t v71 = *(uint64_t*)v46;
    uint64_t v72 = *(uint64_t*)v48;
    if (v71 < v70) {
        *(uint64_t*)v52 = v69;
        uint64_t v73 = v1 - 0x90;
        *(uint64_t*)v73 = v67;
        *(uint64_t*)(v1 - 0x100) = v68;
        v72 = runtime_growslice(&g_c42ea0, v72, v69, v71, v70, v35, &rcx=v71) /* arguments inferred */;
        v67 = *(uint64_t*)v73;
        v69 = *(uint64_t*)v52;
    }
    *(uint64_t*)v52 = v71;
    *(uint64_t*)v53 = v72;
    runtime_memmove(v72 + v69, v67) /* arguments inferred */;
    *(uint64_t*)v36 = *(uint64_t*)v45;
    *(uint64_t*)v46 = *(uint64_t*)v52;
    *(uint64_t*)v48 = *(uint64_t*)v53;
    if (*(uint64_t*)v35 == 0) {
        *(uint64_t*)v35 = v35;
    } else if (*(uint64_t*)v35 != v35) {
        runtime_gopanic(&g_c42c20, &g_1010f20) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v74 = *(uint64_t*)v36;
    uint64_t v75 = v74 + 0x69;
    *(uint64_t*)v45 = v75;
    uint64_t v76 = *(uint64_t*)v46;
    uint64_t v77 = *(uint64_t*)v48;
    if (v76 < v75) {
        *(uint64_t*)v52 = v74;
        v77 = runtime_growslice(&g_c42ea0, v77, v74, v76, v75, v35, &rcx=v76) /* arguments inferred */;
        v74 = *(uint64_t*)v52;
    }
    *(uint64_t*)v52 = v76;
    *(uint64_t*)v53 = v77;
    runtime_memmove(v77 + v74, &g_d3e7f0, 0x69) /* arguments inferred */;
    *(uint64_t*)v36 = *(uint64_t*)v45;
    *(uint64_t*)v46 = *(uint64_t*)v52;
    *(uint64_t*)v48 = *(uint64_t*)v53;
    if (*(uint64_t*)v21 == 0) {
        v78 = runtime_stringtoslicebyte(0, *(uint64_t*)v48, *(uint64_t*)v36) /* arguments inferred */;
        v79 = (struct s_7d51e0_2 *)*(uint64_t*)v15;
        return os_WriteFile(v79->field_38, v79->field_40, v78) /* arguments inferred */;
    }
    uint64_t v80 = *(uint64_t*)v22;
    uint64_t v81 = 0;
    while (true) {
        uint64_t v82 = v1 - 0xe8;
        *(uint64_t*)v82 = v81;
        uint64_t v83 = v1 - 0x70;
        *(uint64_t*)v83 = v80;
        uint64_t v85;
        uint64_t v84 = tx2_internal_actcode_group4(*(uint64_t*)v80, *(uint64_t*)(v80 + 8), v81, &rbx=v85) /* arguments inferred */;
        uint64_t v86 = v1 - 0x78;
        *(uint64_t*)v86 = v84;
        *(uint64_t*)v45 = v85;
        uint64_t v87 = v1 - 0x28;
        *(uint128_t*)v87 = unknown_xmm15_7d588c;
        uint64_t v88 = v1 - 0x18;
        *(uint128_t*)v88 = unknown_xmm15_7d588c;
        uint64_t v89 = *(uint64_t*)v82 + 1;
        *(uint64_t*)v52 = v89;
        uint64_t v90 = runtime_convT64(v89) /* arguments inferred */;
        *(uint64_t*)v87 = (uint64_t)&g_c42360;
        *(uint64_t*)(v1 - 0x20) = v90;
        uint64_t v91 = runtime_convTstring(*(uint64_t*)v86, *(uint64_t*)v45, (uint64_t)&g_c42360) /* arguments inferred */;
        *(uint64_t*)v88 = (uint64_t)&g_c42c20;
        *(uint64_t*)(v1 - 0x10) = v91;
        uint64_t v93;
        v92 = fmt_Sprintf(&g_cd423e, 8, v87, 2, 2, &rbx=v93) /* arguments inferred */;
        if (*(uint64_t*)v35 == 0) {
            *(uint64_t*)v35 = v35;
        } else if (*(uint64_t*)v35 != v35) {
            runtime_gopanic(&g_c42c20, &g_1010f20, *(uint64_t*)v35) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        v94 = *(uint64_t*)v36;
        uint64_t v95 = v94 + v93;
        *(uint64_t*)v45 = v95;
        v96 = *(uint64_t*)v46;
        v97 = *(uint64_t*)v48;
        if (v96 < v95) {
            uint64_t v98 = v1 - 0x98;
            *(uint64_t*)v98 = v92;
            *(uint64_t*)(v1 - 0x108) = v93;
            *(uint64_t*)v13 = v94;
            v97 = runtime_growslice(&g_c42ea0, v97, v94, v96, v95, v97, &rcx=v96) /* arguments inferred */;
            v92 = *(uint64_t*)v98;
            v94 = *(uint64_t*)v13;
        }
        *(uint64_t*)v53 = v97;
        *(uint64_t*)v13 = v96;
        runtime_memmove(v97 + v94, v92) /* arguments inferred */;
        *(uint64_t*)v36 = *(uint64_t*)v45;
        *(uint64_t*)v46 = *(uint64_t*)v13;
        *(uint64_t*)v48 = *(uint64_t*)v53;
        v81 = *(uint64_t*)v52;
        if ((int64_t)*(uint64_t*)v21 <= (int64_t)v81) {
            v78 = runtime_stringtoslicebyte(0, *(uint64_t*)v48, *(uint64_t*)v36) /* arguments inferred */;
            v79 = (struct s_7d51e0_2 *)*(uint64_t*)v15;
            return os_WriteFile(v79->field_38, v79->field_40, v78) /* arguments inferred */;
        }
        v80 = *(uint64_t*)v83 + 0x10;
    }
}
