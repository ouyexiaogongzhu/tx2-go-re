struct s_77e260_1 {
    uint8_t pad_0[0x1b8];
    struct s_77e260_2 *field_1b8;
    uint64_t field_1c0;
};
struct s_77e260_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_77e260_3 {
    uint8_t pad_0[0x20];
    uint64_t field_20;
    uint64_t field_28;
};
// assumes: go_internal_amd64 at 83 calls with inferred arguments; the return value is not shown: every call in the image (2 sites) overwrites the result registers before reading them
void main___app__snapshot(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8, uint64_t r9, uint64_t r10, uint64_t r11) {
    extern uint32_t g_193bc50;
    uint64_t v13, v38, v39, v103;
    int64_t v65;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rcx;
    uint64_t v5 = rbx;
    uint64_t v6 = rsi;
    uint64_t v7 = r8;
    uint64_t v8 = r9;
    uint64_t v9 = rax;
    uint64_t v10 = rdi;
    uint64_t v11 = r11;
    uint64_t v12 = r10;
    while (true) {
        v13 = v1 - 0x1d8;
        if (v13 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 0x18) = v9;
        *(uint64_t*)(v1 + 0x20) = v5;
        *(uint64_t*)(v1 + 0x28) = v4;
        *(uint64_t*)(v1 + 0x30) = v10;
        *(uint64_t*)(v1 + 0x38) = v6;
        *(uint64_t*)(v1 + 0x40) = v7;
        *(uint64_t*)(v1 + 0x48) = v8;
        *(uint64_t*)(v1 + 0x50) = v12;
        *(uint64_t*)(v1 + 0x58) = v11;
        runtime_morestack_noctxt(/* unknown arguments */);
        v9 = *(uint64_t*)(unknown_rsp_77eb8b + 0x18);
        v5 = *(uint64_t*)(unknown_rsp_77eb8b + 0x20);
        v4 = *(uint64_t*)(unknown_rsp_77eb8b + 0x28);
        v10 = *(uint64_t*)(unknown_rsp_77eb8b + 0x30);
        v6 = *(uint64_t*)(unknown_rsp_77eb8b + 0x38);
        v7 = *(uint64_t*)(unknown_rsp_77eb8b + 0x40);
        v8 = *(uint64_t*)(unknown_rsp_77eb8b + 0x48);
        v12 = *(uint64_t*)(unknown_rsp_77eb8b + 0x50);
        v11 = *(uint64_t*)(unknown_rsp_77eb8b + 0x58);
        v1 = unknown_rsp_77eb8b;
        v2 = unknown_r14_77eb8b;
        v3 = unknown_rbp_77eb8b;
    }
    uint64_t v14 = v1 - 8;
    *(uint64_t*)v14 = v3;
    uint64_t v15 = v1 + 0x28;
    *(uint64_t*)v15 = v4;
    uint64_t v16 = v1 + 0x20;
    *(uint64_t*)v16 = v5;
    uint64_t v17 = v1 + 0x38;
    *(uint64_t*)v17 = v6;
    uint64_t v18 = v1 + 0x40;
    *(uint64_t*)v18 = v7;
    uint64_t v19 = v1 + 0x48;
    *(uint64_t*)v19 = v8;
    uint64_t v20 = v1 + 0x18;
    *(uint64_t*)v20 = v9;
    uint64_t v21 = v1 + 0x30;
    *(uint64_t*)v21 = v10;
    uint64_t v22 = v1 + 0x58;
    *(uint64_t*)v22 = v11;
    uint64_t v23 = v1 + 0x50;
    *(uint64_t*)v23 = v12;
    uint64_t v24 = time_Now(v9, v5, v4, v10, v6, v7, v8, v12, v11) /* arguments inferred */;
    uint64_t v26;
    uint64_t v25;
    uint64_t v27 = time_Time_Add(v24, &rbx=v26, &rcx=v25) /* arguments inferred */;
    uint64_t v28 = *(uint64_t*)v20;
    *(uint64_t*)(v28 + 0xf8) = v27;
    *(uint64_t*)(v28 + 0x100) = v26;
    if (g_193bc50 != 0) {
        runtime_gcWriteBarrierCX(v27) /* arguments inferred */;
        v28 = unknown_rdx_77e314;
    } else {
        *(uint64_t*)(v28 + 0x108) = v25;
    }
    if (*(uint64_t*)v17 != 0) {
        main_setText(*(uint64_t*)(v28 + 0x58), *(uint64_t*)v21, *(uint64_t*)v17) /* arguments inferred */;
        main_setText(*(uint64_t*)(*(uint64_t*)v20 + 0x60), *(uint64_t*)v18, *(uint64_t*)v19) /* arguments inferred */;
        uint64_t v29 = main___app__doLogin(*(uint64_t*)v20, 0) /* arguments inferred */;
        uint64_t v30 = v1 - 0x158;
        *(uint128_t*)v30 = unknown_xmm15_77e366;
        *(uint64_t*)v30 = (uint64_t)main___app__snapshot_func1 /* 0x77ecc0 */;
        *(uint64_t*)(v1 - 0x150) = *(uint64_t*)v20;
        runtime_printlock(v29) /* arguments inferred */;
        uint64_t v31 = runtime_printstring(&g_813b1c, 0x23) /* arguments inferred */;
        runtime_printunlock(v31) /* arguments inferred */;
        uint64_t v32 = v1 - 0x168;
        *(uint128_t*)v32 = unknown_xmm15_77e3a9;
        *(uint64_t*)v32 = (uint64_t)main___app__snapshot_func2 /* 0x77ec80 */;
        *(uint64_t*)(v1 - 0x160) = *(uint64_t*)v20;
        uint64_t v33 = ((uint64_t (*)())*(uint64_t*)v30)(v32, 0x1f40) /* arguments inferred */;
        uint64_t v34 = v1 - 0x231;
        *(uint8_t*)v34 = v33;
        runtime_printlock(v33) /* arguments inferred */;
        runtime_printstring(&g_80cfc9, 0x18) /* arguments inferred */;
        uint64_t v35 = runtime_printbool(*(uint8_t*)v34) /* arguments inferred */;
        uint64_t v36 = runtime_printnl(v35) /* arguments inferred */;
        runtime_printunlock(v36) /* arguments inferred */;
        uint64_t v37 = v1 + 0x10;
        if (*(uint64_t*)v37 == 0) {
            v38 = *(uint64_t*)v22;
            v39 = *(uint64_t*)v23;
        } else {
            uint64_t *v40 = *(uint64_t **)v20;
            uint64_t *v41 = (uint64_t *)(*v40 + 0x1e8);
            if (*v41 == 0) *v41 = 1;
            uint64_t *v42 = (uint64_t *)(*v40 + 0x1f0);
            if (*v42 == 0) *v42 = 1;
            runtime_printlock(v40) /* arguments inferred */;
            uint64_t v43 = runtime_printstring(&g_80bdc1, 0x17) /* arguments inferred */;
            runtime_printunlock(v43) /* arguments inferred */;
            uint64_t v44 = main_setText(*(uint64_t*)(*(uint64_t*)v20 + 0x70), *(uint64_t*)(v1 + 8), *(uint64_t*)v37) /* arguments inferred */;
            runtime_printlock(v44) /* arguments inferred */;
            uint64_t v45 = runtime_printstring(&g_81499c, 0x26) /* arguments inferred */;
            runtime_printunlock(v45) /* arguments inferred */;
            uint64_t v46 = main___app__doCreate(*(uint64_t*)v20) /* arguments inferred */;
            runtime_printlock(v46) /* arguments inferred */;
            uint64_t v47 = runtime_printstring(&g_811159, 0x1d) /* arguments inferred */;
            runtime_printunlock(v47) /* arguments inferred */;
            uint64_t v48 = v1 - 0x178;
            *(uint128_t*)v48 = unknown_xmm15_77e4ed;
            *(uint64_t*)v48 = (uint64_t)main___app__snapshot_func3 /* 0x77ec40 */;
            *(uint64_t*)(v1 - 0x170) = *(uint64_t*)v20;
            uint64_t v49 = *(uint64_t*)v30;
            uint64_t v50 = ((uint64_t (*)())v49)(v48, 0x2ee0, v49) /* arguments inferred */;
            *(uint8_t*)v34 = v50;
            runtime_printlock(v50) /* arguments inferred */;
            runtime_printstring(&g_8050b6, 0x12) /* arguments inferred */;
            uint64_t v51 = runtime_printbool(*(uint8_t*)v34) /* arguments inferred */;
            uint64_t v52 = runtime_printnl(v51) /* arguments inferred */;
            runtime_printunlock(v52) /* arguments inferred */;
            v39 = 0;
            v38 = 0;
        }
        if (v38 != 0) {
            v28 = *(uint64_t*)v20;
        } else {
            v28 = *(uint64_t*)v20;
            struct s_77e260_1 *v53 = (struct s_77e260_1 *)*(uint64_t*)v28;
            struct s_77e260_2 *v54 = v53->field_1b8;
            if (v53->field_1c0 != 0) {
                v38 = v54->field_8;
                v39 = v54->field_0;
            }
        }
        if (v38 != 0) {
            if (*(uint64_t*)(v28 + 0x228) != 0) {
                uint64_t *v55 = *(uint64_t **)v28;
                v55[0x40] = v38;
                if (g_193bc50 != 0) {
                    runtime_gcWriteBarrierCX(v38, &rsi=v28) /* arguments inferred */;
                } else {
                    v55[0x3f] = v39;
                }
                tx2_internal_miniclient___Session__SendSelect(*(uint64_t*)(v28 + 0x228)) /* arguments inferred */;
                v28 = *(uint64_t*)v20;
            }
            uint64_t v56 = v1 - 0x188;
            *(uint128_t*)v56 = unknown_xmm15_77e420;
            *(uint64_t*)v56 = (uint64_t)main___app__snapshot_func4 /* 0x77ec00 */;
            *(uint64_t*)(v1 - 0x180) = v28;
            uint64_t v57 = *(uint64_t*)v30;
            uint64_t v58 = ((uint64_t (*)())v57)(v56, 0x1f40, v57) /* arguments inferred */;
            *(uint8_t*)v34 = v58;
            runtime_printlock(v58) /* arguments inferred */;
            runtime_printstring(&g_8090b6, 0x15) /* arguments inferred */;
            uint64_t v59 = runtime_printbool(*(uint8_t*)v34) /* arguments inferred */;
            uint64_t v60 = runtime_printnl(v59) /* arguments inferred */;
            runtime_printunlock(v60) /* arguments inferred */;
            uint64_t v61 = v1 - 0x198;
            *(uint128_t*)v61 = unknown_xmm15_77e68a;
            *(uint64_t*)v61 = (uint64_t)main___app__snapshot_func5 /* 0x77ebe0 */;
            *(uint64_t*)(v1 - 0x190) = *(uint64_t*)v20;
            uint64_t v62 = ((uint64_t (*)())*(uint64_t*)v30)(v61, 0x1388, *(uint64_t*)v20) /* arguments inferred */;
            *(uint8_t*)v34 = v62;
            runtime_printlock(v62) /* arguments inferred */;
            runtime_printstring(&g_8050c8, 0x12) /* arguments inferred */;
            uint64_t v63 = runtime_printbool(*(uint8_t*)v34) /* arguments inferred */;
            uint64_t v64 = runtime_printnl(v63) /* arguments inferred */;
            runtime_printunlock(v64) /* arguments inferred */;
            v65 = 0;
            while (v65 < 0xc) {
                uint64_t v66 = v1 - 0x1f0;
                *(uint64_t*)v66 = v65;
                main___app__render(*(uint64_t*)v20) /* arguments inferred */;
                time_Sleep(0x2625a00) /* arguments inferred */;
                v65 = *(uint64_t*)v66 + 1;
            }
            v28 = *(uint64_t*)v20;
        }
    }
    uint64_t *v67 = *(uint64_t **)v28;
    uint64_t v68;
    uint64_t v69 = strconv_FormatInt(v67[0xe], 0xa, v67, &rbx=v68) /* arguments inferred */;
    uint64_t v70 = v1 - 0x1a8;
    *(uint64_t*)v70 = v69;
    uint64_t v71 = v1 - 0x1f8;
    *(uint64_t*)v71 = v68;
    uint64_t *v72 = *(uint64_t **)v20;
    uint64_t v73;
    uint64_t v74 = strconv_FormatInt(*(uint64_t*)(*v72 + 0x78), 0xa, v72, &rbx=v73) /* arguments inferred */;
    uint64_t v75 = v1 - 0x1b0;
    *(uint64_t*)v75 = v74;
    uint64_t v76 = v1 - 0x200;
    *(uint64_t*)v76 = v73;
    uint64_t *v77 = *(uint64_t **)v20;
    uint64_t v78;
    uint64_t v79 = strconv_FormatInt(*(uint64_t*)(*v77 + 0x80), 0xa, v77, &rbx=v78) /* arguments inferred */;
    uint64_t v80 = v1 - 0x1b8;
    *(uint64_t*)v80 = v79;
    uint64_t v81 = v1 - 0x208;
    *(uint64_t*)v81 = v78;
    uint64_t *v82 = *(uint64_t **)v20;
    uint64_t v83;
    uint64_t v84 = strconv_FormatInt(*(uint64_t*)(*v82 + 0x88), 0xa, v82, &rbx=v83) /* arguments inferred */;
    uint64_t v85 = v1 - 0x1c0;
    *(uint64_t*)v85 = v84;
    uint64_t v86 = v1 - 0x210;
    *(uint64_t*)v86 = v83;
    uint64_t *v87 = *(uint64_t **)v20;
    uint64_t v88;
    uint64_t v89 = strconv_FormatInt(*(uint64_t*)(*v87 + 0x68), 0xa, v87, &rbx=v88) /* arguments inferred */;
    uint64_t v90 = v1 - 0x1c8;
    *(uint64_t*)v90 = v89;
    uint64_t v91 = v1 - 0x218;
    *(uint64_t*)v91 = v88;
    uint64_t *v92 = *(uint64_t **)v20;
    uint64_t v93;
    uint64_t v94 = strconv_FormatInt(*(uint64_t*)(*v92 + 0x90), 0xa, v92, &rbx=v93) /* arguments inferred */;
    uint64_t v95 = v1 - 0x1d0;
    *(uint64_t*)v95 = v94;
    uint64_t v96 = v1 - 0x220;
    *(uint64_t*)v96 = v93;
    uint64_t *v97 = *(uint64_t **)v20;
    uint64_t v98;
    uint64_t v99 = strconv_FormatInt(*(uint32_t*)(*v97 + 0x50), 0xa, v97, &rbx=v98) /* arguments inferred */;
    *(uint64_t*)v13 = v99;
    uint64_t v100 = v1 - 0x228;
    *(uint64_t*)v100 = v98;
    uint64_t *v101 = *(uint64_t **)v20;
    uint64_t *v102 = *(uint64_t **)(*v101 + 0xe0);
    v103 = (v102 == 0) ? 0 : *v102;
    uint64_t v104;
    uint64_t v105 = strconv_FormatInt(v103, 0xa, v101, &rbx=v104) /* arguments inferred */;
    uint64_t v106 = v1 - 0x1e0;
    *(uint64_t*)v106 = v105;
    uint64_t v107 = v1 - 0x230;
    *(uint64_t*)v107 = v104;
    uint64_t *v108 = *(uint64_t **)v20;
    uint64_t v109 = strconv_FormatInt(*(uint64_t*)(*v108 + 0x98), 0xa, v108) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x268) = v14;
    uint64_t v110;
    uint64_t v111 = sub_462d88(v109, &rbx=v110) /* arguments inferred */;
    struct s_77e260_3 *v112 = (struct s_77e260_3 *)*(uint64_t*)(*(uint64_t*)v20);
    uint64_t v113 = v112->field_20;
    uint64_t v114 = v112->field_28;
    *(uint64_t*)(v1 - 0x138) = v113;
    *(uint64_t*)(v1 - 0x130) = v114;
    *(uint64_t*)(v1 - 0x118) = *(uint64_t*)v70;
    *(uint64_t*)(v1 - 0x110) = *(uint64_t*)v71;
    *(uint64_t*)(v1 - 0xf8) = *(uint64_t*)v75;
    *(uint64_t*)(v1 - 0xf0) = *(uint64_t*)v76;
    *(uint64_t*)(v1 - 0xd8) = *(uint64_t*)v80;
    *(uint64_t*)(v1 - 0xd0) = *(uint64_t*)v81;
    *(uint64_t*)(v1 - 0xb8) = *(uint64_t*)v85;
    *(uint64_t*)(v1 - 0xb0) = *(uint64_t*)v86;
    *(uint64_t*)(v1 - 0x98) = *(uint64_t*)v90;
    *(uint64_t*)(v1 - 0x90) = *(uint64_t*)v91;
    *(uint64_t*)(v1 - 0x78) = *(uint64_t*)v95;
    *(uint64_t*)(v1 - 0x70) = *(uint64_t*)v96;
    *(uint64_t*)(v1 - 0x58) = *(uint64_t*)v13;
    *(uint64_t*)(v1 - 0x50) = *(uint64_t*)v100;
    *(uint64_t*)(v1 - 0x38) = *(uint64_t*)v106;
    *(uint64_t*)(v1 - 0x30) = *(uint64_t*)v107;
    *(uint64_t*)(v1 - 0x18) = v111;
    *(uint64_t*)(v1 - 0x10) = v110;
    uint64_t v115;
    uint64_t v116 = runtime_concatstrings(0, v1 - 0x148, 0x14, 0x14, v113, &rbx=v115) /* arguments inferred */;
    uint64_t v117 = v1 - 0x1a0;
    *(uint64_t*)v117 = v116;
    uint64_t v118 = v1 - 0x1e8;
    *(uint64_t*)v118 = v115;
    runtime_printlock(v116) /* arguments inferred */;
    uint64_t v119 = runtime_printstring(*(uint64_t*)v117, *(uint64_t*)v118) /* arguments inferred */;
    uint64_t v120 = runtime_printnl(v119) /* arguments inferred */;
    uint64_t v121 = runtime_printunlock(v120) /* arguments inferred */;
    runtime_printlock(v121) /* arguments inferred */;
    uint64_t v122 = runtime_printstring(&g_8079cf, 0x14) /* arguments inferred */;
    runtime_printunlock(v122) /* arguments inferred */;
    uint64_t v123 = main___app__render(*(uint64_t*)v20) /* arguments inferred */;
    runtime_printlock(v123) /* arguments inferred */;
    uint64_t v124 = runtime_printstring(&g_813b3f, 0x23) /* arguments inferred */;
    runtime_printunlock(v124) /* arguments inferred */;
    uint64_t v125 = main___app__capture(*(uint64_t*)v20, *(uint64_t*)v16, *(uint64_t*)v15) /* arguments inferred */;
    if (v125 == 0) {
        runtime_printlock(v125) /* arguments inferred */;
        runtime_printstring(&g_7ff2a3, 0xb) /* arguments inferred */;
        uint64_t v126 = runtime_printstring(*(uint64_t*)v16, *(uint64_t*)v15) /* arguments inferred */;
        uint64_t v127 = runtime_printnl(v126) /* arguments inferred */;
        runtime_printunlock(v127) /* arguments inferred */;
        return;
    }
    uint64_t v128;
    uint64_t v129 = ((uint64_t (*)())*(uint64_t*)(v125 + 0x18))(/* unknown arguments */&rbx=v128);
    *(uint64_t*)v117 = v129;
    *(uint64_t*)v118 = v128;
    runtime_printlock(v129) /* arguments inferred */;
    runtime_printstring(&g_80143f, 0xe) /* arguments inferred */;
    uint64_t v130 = runtime_printstring(*(uint64_t*)v117, *(uint64_t*)v118) /* arguments inferred */;
    uint64_t v131 = runtime_printnl(v130) /* arguments inferred */;
    runtime_printunlock(v131) /* arguments inferred */;
}
