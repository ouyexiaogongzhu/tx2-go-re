struct s_775a40_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_775a40_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_775a40_3 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_775a40_4 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_775a40_5 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_775a40_6 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint8_t pad_30[0x68];
    uint64_t field_98;
};
struct s_775a40_7 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_775a40_8 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_775a40_9 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_775a40_10 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_775a40_11 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_775a40_12 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_775a40_13 {
    uint64_t field_0;
    uint8_t pad_8[0x28];
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
};
struct s_775a40_14 {
    uint64_t field_0;
    uint8_t pad_8[0x28];
    uint64_t field_30;
};
struct s_775a40_15 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_775a40_16 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_775a40_17 {
    uint8_t pad_0[0x70];
    uint64_t field_70;
    uint64_t field_78;
};
struct s_775a40_18 {
    uint8_t pad_0[0x80];
    uint64_t field_80;
    uint64_t field_88;
};
struct s_775a40_19 {
    uint8_t pad_0[0xa0];
    uint64_t field_a0;
    uint64_t field_a8;
    uint64_t field_b0;
};
struct s_775a40_20 {
    uint8_t pad_0[0xa0];
    uint64_t field_a0;
    uint64_t field_a8;
    uint64_t field_b0;
    uint64_t field_b8;
    uint64_t field_c0;
    uint64_t field_c8;
};
struct s_775a40_21 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint8_t pad_20[0x10];
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    uint8_t pad_50[0x10];
    uint64_t field_60;
    uint64_t field_68;
    uint64_t field_70;
    uint64_t field_78;
};
struct s_775a40_22 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
struct s_775a40_23 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint8_t pad_28[8];
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
};
struct s_775a40_24 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint8_t pad_28[8];
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
};
struct s_775a40_25 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_775a40_26 {
    uint8_t pad_0[0x1f8];
    uint64_t field_1f8;
    uint64_t field_200;
};
struct s_775a40_27 {
    uint8_t pad_0[0x220];
    uint64_t field_220;
    uint64_t field_228;
};
struct s_775a40_28 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_775a40_29 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_775a40_30 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_775a40_31 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 180 calls with inferred arguments
uint64_t main_main() {
    extern uint32_t g_193bc50;
    extern uint64_t g_18e3ae8, g_18e5a28, g_18e5a20, g_18e5a30, g_18e4428, g_aa9fc8, g_18e3f18, g_18e3d70, g_aa9878, g_aa9c20, g_aaa300, g_aaa1e0, g_aaa448, g_aa9b48, g_aa95f8, g_aa9b28, g_aaa358;
    uint64_t v5, v116, v152, v153, v155, v156, v166, v179, v240, v253, v260, v281;
    struct s_775a40_13 *v167;
    uint64_t *v107;
    uint64_t *v145;
    uint64_t *v175;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = mxcsr;
    while (true) {
        v5 = v1 - 0x220;
        if (v5 > *(uint64_t*)(v2 + 0x10)) break;
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_777ba0;
        v2 = unknown_r14_777ba0;
        v3 = unknown_rbp_777ba0;
        v4 = unknown_mxcsr_777ba0;
    }
    uint64_t v6 = v1 - 0x2a0;
    uint64_t v7 = v1 - 8;
    *(uint64_t*)v7 = v3;
    uint64_t v8 = v1 - 0x10;
    *(uint64_t*)v8 = 0;
    uint64_t v9 = v1 - 0x241;
    *(uint8_t*)v9 = 0;
    uint64_t v10 = tx2_internal_console_Enable(/* unknown arguments */);
    *(uint64_t*)v8 = v10;
    *(uint8_t*)v9 = 1;
    tx2_internal_console_StartDisclaimer(v10) /* arguments inferred */;
    uint64_t v11 = flag___FlagSet__String(g_18e3ae8, &g_7fc462, 6, &g_7fd8c2, 9, &g_818b07, 0x47) /* arguments inferred */;
    uint64_t v12 = v1 - 0x140;
    *(uint64_t*)v12 = v11;
    uint64_t v13 = flag___FlagSet__Int(g_18e3ae8, &g_7fb5c5, 4, 0x7dc8, &g_802461, 0xf) /* arguments inferred */;
    uint64_t v14 = v1 - 0x148;
    *(uint64_t*)v14 = v13;
    uint64_t v15 = flag___FlagSet__String(g_18e3ae8, &g_7fb639, 4, 0, 0, &g_811842, 0x1d) /* arguments inferred */;
    uint64_t v16 = v1 - 0x150;
    *(uint64_t*)v16 = v15;
    uint64_t v17 = flag___FlagSet__String(g_18e3ae8, &g_7faf42, 3, 0, 0, &g_814464, 0x24) /* arguments inferred */;
    uint64_t v18 = v1 - 0x158;
    *(uint64_t*)v18 = v17;
    uint64_t v19 = flag___FlagSet__String(g_18e3ae8, &g_7fb5ad, 4, 0, 0, &g_805bf6, 0x12) /* arguments inferred */;
    uint64_t v20 = v1 - 0x160;
    *(uint64_t*)v20 = v19;
    uint64_t v21 = flag___FlagSet__String(g_18e3ae8, &g_7fb032, 3, 0, 0, &g_817ea2, 0x39) /* arguments inferred */;
    uint64_t v22 = v1 - 0x168;
    *(uint64_t*)v22 = v21;
    uint64_t v23 = flag___FlagSet__String(g_18e3ae8, &g_7faff0, 3, 0, 0, &g_818253, 0x3c) /* arguments inferred */;
    uint64_t v24 = v1 - 0x170;
    *(uint64_t*)v24 = v23;
    uint64_t v25 = flag___FlagSet__Int(g_18e3ae8, &g_7fb551, 4, 0, &g_819430, 0x57) /* arguments inferred */;
    uint64_t v26 = v1 - 0x178;
    *(uint64_t*)v26 = v25;
    uint64_t v27 = flag___FlagSet__Bool(g_18e3ae8, &g_7fb6d5, 4, 0, &g_818804, 0x45) /* arguments inferred */;
    uint64_t v28 = v1 - 0x180;
    *(uint64_t*)v28 = v27;
    uint64_t v29 = flag___FlagSet__Bool(g_18e3ae8, &g_7fb9fe, 5, 0, &g_818b4e, 0x48) /* arguments inferred */;
    uint64_t v30 = v1 - 0x188;
    *(uint64_t*)v30 = v29;
    uint64_t v31 = flag___FlagSet__Bool(g_18e3ae8, &g_7fb4f9, 4, 0, &g_81918e, 0x52) /* arguments inferred */;
    uint64_t v32 = v1 - 0x190;
    *(uint64_t*)v32 = v31;
    uint64_t v33 = flag___FlagSet__Bool(g_18e3ae8, &g_7fb4e9, 4, 0, &g_818fb0, 0x4e) /* arguments inferred */;
    uint64_t v34 = v1 - 0x198;
    *(uint64_t*)v34 = v33;
    uint64_t v35 = flag___FlagSet__String(g_18e3ae8, &g_7fbc47, 5, 0, 0, &g_81847b, 0x3e) /* arguments inferred */;
    uint64_t v36 = v1 - 0x1a0;
    *(uint64_t*)v36 = v35;
    uint64_t v37 = flag___FlagSet__Float64(g_18e3ae8, &g_7fd6e6, 8, &g_818ffe, 0x4e) /* arguments inferred */;
    uint64_t v38 = v1 - 0x1a8;
    *(uint64_t*)v38 = v37;
    uint64_t v39 = flag___FlagSet__Int(g_18e3ae8, &g_7fc2b2, 6, 0, &g_81877d, 0x43) /* arguments inferred */;
    uint64_t v40 = v1 - 0x1b0;
    *(uint64_t*)v40 = v39;
    uint64_t v41 = flag___FlagSet__Int(g_18e3ae8, &g_7fb954, 5, 0xffffffffffffffff, &g_818849, 0x45) /* arguments inferred */;
    uint64_t v42 = v1 - 0x1b8;
    *(uint64_t*)v42 = v41;
    uint64_t v43 = flag___FlagSet__String(g_18e3ae8, &g_7fac76, 2, 0, 0, &g_819538, 0x5b) /* arguments inferred */;
    uint64_t v44 = v1 - 0x1c0;
    *(uint64_t*)v44 = v43;
    uint64_t v45 = flag___FlagSet__Int(g_18e3ae8, &g_7fafd2, 3, 0, &g_8189a6, 0x46) /* arguments inferred */;
    uint64_t v46 = v1 - 0x1c8;
    *(uint64_t*)v46 = v45;
    uint64_t v47 = flag___FlagSet__String(g_18e3ae8, &g_7fb986, 5, 0, 0, &g_81913c, 0x52) /* arguments inferred */;
    uint64_t v48 = v1 - 0x1d0;
    *(uint64_t*)v48 = v47;
    uint64_t v49 = flag___FlagSet__Bool(g_18e3ae8, &g_7fc13e, 6, 0, &g_8190eb, 0x51) /* arguments inferred */;
    uint64_t v50 = v1 - 0x1d8;
    *(uint64_t*)v50 = v49;
    uint64_t v51 = flag___FlagSet__String(g_18e3ae8, &g_7fc360, 6, 0, 0, &g_819487, 0x57) /* arguments inferred */;
    uint64_t v52 = v1 - 0x1e0;
    *(uint64_t*)v52 = v51;
    uint64_t v53 = flag___FlagSet__Float64(g_18e3ae8, &g_7fac26, 2, &g_8199da, 0x70) /* arguments inferred */;
    uint64_t v54 = g_18e5a28;
    uint64_t v55 = g_18e5a20;
    uint64_t v56 = g_18e5a30;
    if (v54 < 1) {
        runtime_panicSliceB(1, v56, v54) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v57 = v1 - 0x1e8;
    *(uint64_t*)v57 = v53;
    uint64_t v58;
    flag___FlagSet__Parse(g_18e3ae8, v55 + ((uint32_t)(uint64_t)((int64_t)(0 - (v56 - 1)) >> 63) & 0x10), v54 - 1, v56 - 1, v56 - 1, &rsi=v58) /* arguments inferred */;
    struct s_775a40_1 *v59 = (struct s_775a40_1 *)*(uint64_t*)v12;
    uint64_t v61;
    uint64_t v60 = tx2_internal_config_ValidateExternalIP(&g_7fc7fa, 7, v59->field_0, v59->field_8, /*?*/ v58, &rbx=v61) /* arguments inferred */;
    bool v62 = v60 == 0;
    if (!v62) {
        uint64_t v63 = v1 - 0xc0;
        *(uint128_t*)v63 = unknown_xmm15_775f94;
        uint64_t v64 = v1 - 0xb0;
        *(uint128_t*)v64 = unknown_xmm15_775f94;
        *(uint64_t*)v63 = (uint64_t)&g_7c3440;
        *(uint64_t*)(v1 - 0xb8) = (uint64_t)&g_aaac00;
        if (!v62) v60 = *(uint64_t*)(v60 + 8);
        *(uint64_t*)v64 = v60;
        *(uint64_t*)(v1 - 0xa8) = v61;
        uint64_t v65;
        uint64_t v66;
        uint64_t v67;
        uint64_t v68;
        uint64_t v69;
        fmt_Fprintln(&g_aab880, g_18e4428, v63, 2, 2, (uint64_t)&g_aaac00, &rbx=v65, &rcx=v66, &rdi=v67, &rsi=v68, &r8=v69) /* arguments inferred */;
        v60 = tx2_internal_console_Exit(2, /*?*/ v65, /*?*/ v66, /*?*/ v67, /*?*/ v68, /*?*/ v69) /* arguments inferred */;
    }
    struct s_775a40_2 *v70 = (struct s_775a40_2 *)*(uint64_t*)v12;
    v70->field_8 = 9;
    if (g_193bc50 != 0) {
        runtime_gcWriteBarrierDX(v60) /* arguments inferred */;
    } else {
        v70->field_0 = (uint64_t)&g_7fd8c2;
    }
    struct s_775a40_3 *v71 = (struct s_775a40_3 *)*(uint64_t*)v52;
    if (v71->field_8 != 0) {
        uint64_t v72 = main_renderNoviceSheet(v71->field_0, v71->field_8) /* arguments inferred */;
        if (v72 != 0) {
            uint64_t v74;
            uint64_t v73 = ((uint64_t (*)())*(uint64_t*)(v72 + 0x18))(/* unknown arguments */&rbx=v74);
            *(uint64_t*)(v1 - 0xf8) = v73;
            uint64_t v75 = v1 - 0x200;
            *(uint64_t*)v75 = v74;
            runtime_printlock(v73) /* arguments inferred */;
            runtime_printstring(0x803df0, 0x11) /* arguments inferred */;
            uint64_t v76 = runtime_printstring(*(uint64_t*)(v1 - 0xf8), *(uint64_t*)v75) /* arguments inferred */;
            uint64_t v77 = runtime_printnl(v76) /* arguments inferred */;
            runtime_printunlock(v77) /* arguments inferred */;
        }
        *(uint8_t*)v9 = 0;
        uint64_t v78 = *(uint64_t*)(*(uint64_t*)v8);
        return ((uint64_t (*)())v78)(v78) /* arguments inferred */;
    }
    struct s_775a40_4 *v79 = (struct s_775a40_4 *)*(uint64_t*)v36;
    uint64_t v80 = v79->field_8;
    if (v80 != 0) {
        uint64_t v81 = main_renderSheet(v79->field_0, v80) /* arguments inferred */;
        if (v81 != 0) {
            uint64_t v83;
            uint64_t v82 = ((uint64_t (*)())*(uint64_t*)(v81 + 0x18))(/* unknown arguments */&rbx=v83);
            *(uint64_t*)(v1 - 0xf8) = v82;
            uint64_t v84 = v1 - 0x200;
            *(uint64_t*)v84 = v83;
            runtime_printlock(v82) /* arguments inferred */;
            runtime_printstring(0x802d07, 0x10) /* arguments inferred */;
            uint64_t v85 = runtime_printstring(*(uint64_t*)(v1 - 0xf8), *(uint64_t*)v84) /* arguments inferred */;
            uint64_t v86 = runtime_printnl(v85) /* arguments inferred */;
            runtime_printunlock(v86) /* arguments inferred */;
        }
        *(uint8_t*)v9 = 0;
        uint64_t v87 = *(uint64_t*)(*(uint64_t*)v8);
        return ((uint64_t (*)())v87)(v87) /* arguments inferred */;
    }
    flags_t v88 = __x86_float_bits64_compare_unordered__flags(mxcsr=v4, xmm0=(uint128_t)*(uint64_t*)(*(uint64_t*)v38), src=(uint64_t)0);
    if (!__x86_cond_be(v88)) {
        struct s_775a40_5 *v89 = (struct s_775a40_5 *)*(uint64_t*)v16;
        v80 = v89->field_8;
        if (v80 != 0) {
            uint64_t v90 = main_renderSheetBig(v89->field_0, v80, *(uint64_t*)(*(uint64_t*)v40)) /* arguments inferred */;
            if (v90 != 0) {
                uint64_t v92;
                uint64_t v91 = ((uint64_t (*)())*(uint64_t*)(v90 + 0x18))(/* unknown arguments */&rbx=v92);
                uint64_t v93 = v1 - 0xf8;
                *(uint64_t*)v93 = v91;
                uint64_t v94 = v1 - 0x200;
                *(uint64_t*)v94 = v92;
                runtime_printlock(v91) /* arguments inferred */;
                runtime_printstring(&g_802d07, 0x10) /* arguments inferred */;
                uint64_t v95 = runtime_printstring(*(uint64_t*)v93, *(uint64_t*)v94) /* arguments inferred */;
                uint64_t v96 = runtime_printnl(v95) /* arguments inferred */;
                runtime_printunlock(v96) /* arguments inferred */;
            }
            *(uint8_t*)v9 = 0;
            uint64_t v97 = *(uint64_t*)(*(uint64_t*)v8);
            return ((uint64_t (*)())v97)(v97) /* arguments inferred */;
        }
    }
    uint64_t *v98 = *(uint64_t **)v14;
    uint64_t v99 = v1 - 0x228;
    *(uint64_t*)v99 = *v98;
    struct s_775a40_6 *v100 = (struct s_775a40_6 *)runtime_newobject(&g_7f7960, v80, v98) /* arguments inferred */;
    uint64_t v101 = v1 - 0x1f0;
    *(uint64_t*)v101 = (uint64_t)v100;
    v100->field_10 = 9;
    v100->field_8 = (uint64_t)&g_7fd8c2;
    v100->field_18 = *(uint64_t*)v99;
    v100->field_28 = 5;
    v100->field_20 = (uint64_t)&g_7fbb25;
    v100->field_98 = 1;
    uint64_t v102 = runtime_makemap_small(v100) /* arguments inferred */;
    if (g_193bc50 != 0) {
        runtime_gcWriteBarrier(v102) /* arguments inferred */;
    } else {
        *(uint64_t*)(*(uint64_t*)v101 + 0xe0) = v102;
    }
    uint64_t v103 = runtime_makemap_small(v102) /* arguments inferred */;
    if (g_193bc50 != 0) {
        runtime_gcWriteBarrier(v103) /* arguments inferred */;
    } else {
        *(uint64_t*)(*(uint64_t*)v101 + 0xe8) = v103;
    }
    uint64_t v104 = runtime_makemap_small(v103) /* arguments inferred */;
    if (g_193bc50 != 0) {
        runtime_gcWriteBarrier(v104) /* arguments inferred */;
    } else {
        *(uint64_t*)(*(uint64_t*)v101 + 0x208) = v104;
    }
    uint64_t v105 = runtime_makemap_small(v104) /* arguments inferred */;
    if (g_193bc50 != 0) {
        runtime_gcWriteBarrier(v105) /* arguments inferred */;
    } else {
        *(uint64_t*)(*(uint64_t*)v101 + 0x210) = v105;
    }
    uint64_t v106 = runtime_makemap_small(v105) /* arguments inferred */;
    if (g_193bc50 != 0) {
        v107 = *(uint64_t **)v101;
        runtime_gcWriteBarrier(v106) /* arguments inferred */;
    } else {
        v107 = *(uint64_t **)v101;
        v107[0x43] = v106;
    }
    v107[0x1a] = 0;
    v107[0x3d] = 1;
    v107[0x3e] = 1;
    uint64_t v109;
    uint64_t v110;
    uint64_t v108 = runtime_makechan(&g_7c1e40, 0x200, v107, &rbx=v109, &rcx=v110) /* arguments inferred */;
    uint64_t v111 = v1 - 0x100;
    *(uint64_t*)v111 = v108;
    uint64_t v112 = runtime_newobject(0x7f9420, /*?*/ v109, /*?*/ v110) /* arguments inferred */;
    if (g_193bc50 != 0) {
        v112 = runtime_gcWriteBarrierCX(v112) /* arguments inferred */;
    } else {
        *(uint64_t*)v112 = *(uint64_t*)v101;
    }
    uint64_t v113 = v1 - 0x128;
    *(uint64_t*)v113 = v112;
    *(uint64_t*)(v112 + 0x38) = 0x400;
    *(uint64_t*)(v112 + 0x40) = 0x300;
    uint64_t v114 = runtime_makemap_small(v112) /* arguments inferred */;
    if (g_193bc50 != 0) {
        runtime_gcWriteBarrier(v114) /* arguments inferred */;
    } else {
        *(uint64_t*)(*(uint64_t*)v113 + 0x48) = v114;
    }
    uint64_t v115 = runtime_makemap_small(v114) /* arguments inferred */;
    if (g_193bc50 != 0) {
        runtime_gcWriteBarrier(v115) /* arguments inferred */;
        v115 = runtime_gcWriteBarrierSI(v115) /* arguments inferred */;
        v116 = unknown_rdx_776394;
    } else {
        v116 = *(uint64_t*)v113;
        *(uint64_t*)(v116 + 0x50) = v115;
        *(uint64_t*)(v116 + 0x220) = *(uint64_t*)v111;
    }
    struct s_775a40_7 *v117 = (struct s_775a40_7 *)*(uint64_t*)v12;
    uint64_t v118 = v117->field_0;
    *(uint64_t*)(v116 + 0x240) = v117->field_8;
    if (g_193bc50 != 0) {
        runtime_gcWriteBarrierR8(v115) /* arguments inferred */;
        v116 = unknown_rdx_7763c9;
    } else {
        *(uint64_t*)(v116 + 0x238) = v118;
    }
    uint64_t *v119 = *(uint64_t **)v14;
    *(uint64_t*)(v116 + 0x248) = *v119;
    uint128_t v120 = __x86_float_bits64_multiply__xmm0(mxcsr=v4, xmm0=(uint128_t)g_aa9fc8, src=*(uint64_t*)(*(uint64_t*)v57));
    *(uint64_t*)(v116 + 0xf0) = __x86_float_bits64_integer_bits64_to_signed_truncate__r8(mxcsr=v4, src=(uint64_t)v120);
    uint64_t v121 = *(uint64_t*)(*(uint64_t*)v42);
    if ((int64_t)v121 >= 0) {
        uint128_t v122 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v4, xmm0=0, src=v121);
        *(uint64_t*)(*(uint64_t*)v116 + 0x168) = v122;
    }
    uint64_t v123 = *(uint64_t*)(v116 + 0x38);
    uint64_t v124 = v1 - 0x230;
    *(uint64_t*)v124 = v123;
    uint64_t v125 = *(uint64_t*)(v116 + 0x40);
    uint64_t v126 = v1 - 0x218;
    *(uint64_t*)v126 = v125;
    uint64_t v127 = (v125 * v123) << 2;
    uint64_t v128 = v1 - 0x200;
    *(uint64_t*)v128 = v127;
    uint64_t v130;
    uint64_t v131;
    uint64_t v132;
    uint64_t v129 = runtime_makeslice(0x7c35c0, v127, v127, v119, &rbx=v130, &rcx=v131, &rdi=v132) /* arguments inferred */;
    uint64_t v133 = v1 - 0x108;
    *(uint64_t*)v133 = v129;
    uint64_t *v134 = (uint64_t *)runtime_newobject(0x7e46c0, /*?*/ v130, /*?*/ v131, /*?*/ v132) /* arguments inferred */;
    *v134 = *(uint64_t*)v124;
    v134[1] = *(uint64_t*)v126;
    uint64_t v135 = *(uint64_t*)v128;
    v134[3] = v135;
    v134[4] = v135;
    if (g_193bc50 != 0) {
        v134 = (uint64_t *)runtime_gcWriteBarrierCX(v134) /* arguments inferred */;
    } else {
        v134[2] = *(uint64_t*)v133;
    }
    uint64_t v136 = v1 - 0x130;
    *(uint64_t*)v136 = (uint64_t)v134;
    uint64_t v137 = main___canvas__buildPaper(v134) /* arguments inferred */;
    uint64_t v138 = *(uint64_t*)v113;
    *(uint64_t*)(v1 - 0x110) = v138 + 0x30;
    if (g_193bc50 != 0) {
        uint64_t v139 = runtime_gcWriteBarrierDX(v137) /* arguments inferred */;
        runtime_gcWriteBarrierCX(v139) /* arguments inferred */;
    } else {
        *(uint64_t*)(v138 + 0x30) = *(uint64_t*)v136;
        g_18e3f18 = v138;
    }
    uint64_t v140 = runtime_newobject(0x7c4960) /* arguments inferred */;
    *(uint64_t*)v140 = 0xefe9db;
    uint64_t v141 = syscall___LazyProc__Call(g_18e3d70, v140, 1, 1) /* arguments inferred */;
    uint64_t *v142 = *(uint64_t **)v113;
    v142[0x26] = v141;
    main___app__createWindow(v142) /* arguments inferred */;
    struct s_775a40_8 *v143 = (struct s_775a40_8 *)*(uint64_t*)v12;
    main___app__setupSession(*(uint64_t*)v113, v143->field_0, v143->field_8, *(uint64_t*)(*(uint64_t*)v14)) /* arguments inferred */;
    int64_t v144 = *(uint64_t*)(*(uint64_t*)v26);
    if (v144 > 0) {
        v145 = *(uint64_t **)v113;
        v145[0x2c] = v144;
        struct s_775a40_9 *v146 = (struct s_775a40_9 *)*(uint64_t*)v16;
        uint64_t v147 = v146->field_0;
        v145[0x2e] = v146->field_8;
        if (g_193bc50 != 0) {
            v145 = (uint64_t *)runtime_gcWriteBarrierDX(v145) /* arguments inferred */;
        } else {
            v145[0x2d] = v147;
        }
        struct s_775a40_10 *v148 = (struct s_775a40_10 *)*(uint64_t*)v18;
        uint64_t v149 = v148->field_0;
        uint64_t v150 = v148->field_8;
        struct s_775a40_11 *v151 = (struct s_775a40_11 *)*(uint64_t*)v20;
        v152 = v151->field_0;
        v153 = v151->field_8;
        struct s_775a40_12 *v154 = (struct s_775a40_12 *)*(uint64_t*)v22;
        v155 = v154->field_0;
        v156 = v154->field_8;
        v145[0x30] = v150;
        if (g_193bc50 != 0) {
            v145 = (uint64_t *)runtime_gcWriteBarrierDX(v145, v153, v150, v145 + 0x2f /* 0x178 bytes */, v152, v156, v155, &rbx=v153, &rsi=v152, &r8=v156, &r9=v155) /* arguments inferred */;
        } else {
            v145[0x2f] = v149;
        }
        v145[0x32] = v153;
        if (g_193bc50 != 0) {
            v145 = (uint64_t *)runtime_gcWriteBarrierSI(v145, &r8=v156, &r9=v155) /* arguments inferred */;
        } else {
            v145[0x31] = v152;
        }
        v145[0x34] = v156;
        if (g_193bc50 != 0) {
            v145 = (uint64_t *)runtime_gcWriteBarrierR9(v145) /* arguments inferred */;
        } else {
            v145[0x33] = v155;
        }
        *(uint8_t*)(v145 + 0x3c /* 0x1e0 bytes */) = *(uint8_t*)(*(uint64_t*)v28);
        *(uint8_t*)(v145 + 0x40 /* 0x200 bytes */) = *(uint8_t*)(*(uint64_t*)v30);
        *(uint8_t*)((uint64_t)v145 + 0x201) = *(uint8_t*)(*(uint64_t*)v32);
        *(uint8_t*)((uint64_t)v145 + 0x202) = *(uint8_t*)(*(uint64_t*)v34);
        uint64_t v158;
        uint64_t v159;
        uint64_t v157 = time_Now(v145, &rbx=v158, &rcx=v159) /* arguments inferred */;
        uint64_t *v160 = *(uint64_t **)v113;
        v160[0x35] = v157;
        v160[0x36] = v158;
        if (g_193bc50 != 0) {
            runtime_gcWriteBarrierCX(v157) /* arguments inferred */;
        } else {
            v160[0x37] = v159;
        }
        uint64_t v161 = main___app__run(/* unknown arguments */);
        *(uint8_t*)v9 = 0;
        return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v8))(v161) /* arguments inferred */;
    }
    uint64_t *v162 = *(uint64_t **)v16;
    uint64_t v163 = v162[1];
    uint64_t v164 = *v162;
    bool v165 = v163 == 0;
    if (v165) {
        v166 = main___app__run(*(uint64_t*)v113, v164, v163) /* arguments inferred */;
        *(uint8_t*)v9 = 0;
        return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v8))(v166) /* arguments inferred */;
    }
    if (*(uint8_t*)(*(uint64_t*)v50) != 0) {
        v167 = (struct s_775a40_13 *)*(uint64_t*)v113;
        if (v167->field_30 == 0) {
            uint64_t v168 = v167->field_38;
            uint64_t v169 = v1 - 0x238;
            *(uint64_t*)v169 = v168;
            uint64_t v170 = v167->field_40;
            *(uint64_t*)v5 = v170;
            uint64_t v171 = (v170 * v168) << 2;
            *(uint64_t*)v128 = v171;
            uint64_t v173;
            uint64_t v174;
            uint64_t v172 = runtime_makeslice(0x7c35c0, v171, v171, &rbx=v173, &rcx=v174) /* arguments inferred */;
            *(uint64_t*)v133 = v172;
            v175 = (uint64_t *)runtime_newobject(0x7e46c0, /*?*/ v173, /*?*/ v174) /* arguments inferred */;
            *v175 = *(uint64_t*)v169;
            v175[1] = *(uint64_t*)v5;
            uint64_t v176 = *(uint64_t*)v128;
            v175[3] = v176;
            v175[4] = v176;
            if (g_193bc50 != 0) {
                v175 = (uint64_t *)runtime_gcWriteBarrierCX(v175) /* arguments inferred */;
            } else {
                v175[2] = *(uint64_t*)v133;
            }
            uint64_t v177 = v1 - 0x138;
            *(uint64_t*)v177 = (uint64_t)v175;
            uint64_t v178 = main___canvas__buildPaper(v175) /* arguments inferred */;
            if (g_193bc50 != 0) {
                runtime_gcWriteBarrierDX(v178) /* arguments inferred */;
                v167 = (struct s_775a40_13 *)*(uint64_t*)v113;
            } else {
                v167 = (struct s_775a40_13 *)*(uint64_t*)v113;
                v167->field_30 = *(uint64_t*)v177;
            }
        }
        v179 = main___scrollBG__build(v167->field_0 + 0x148, v167->field_38, v167->field_40) /* arguments inferred */;
        uint64_t v180 = *(uint64_t*)(*(uint64_t*)v42);
        if ((int64_t)v180 >= 0) {
            v179 = *(uint64_t*)v113;
            uint128_t v181 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v4, xmm0=0, src=v180);
            *(uint64_t*)(*(uint64_t*)v179 + 0x168) = v181;
        }
        uint64_t v182 = time_Now(v179) /* arguments inferred */;
        struct s_775a40_14 *v183 = (struct s_775a40_14 *)*(uint64_t*)v113;
        main___scrollBG__draw(v183->field_0 + 0x148, v183->field_30, v182) /* arguments inferred */;
        struct s_775a40_15 *v184 = (struct s_775a40_15 *)*(uint64_t*)v16;
        uint64_t v185 = main_savePNG(*(uint64_t*)(*(uint64_t*)v113 + 0x30), v184->field_0, v184->field_8) /* arguments inferred */;
        if (v185 == 0) {
            struct s_775a40_16 *v186 = (struct s_775a40_16 *)*(uint64_t*)v16;
            uint64_t v187 = v1 - 0xf8;
            *(uint64_t*)v187 = v186->field_0;
            uint64_t v188 = v186->field_8;
            *(uint64_t*)v128 = v188;
            runtime_printlock(v188) /* arguments inferred */;
            runtime_printstring(0x7ff2a3, 0xb) /* arguments inferred */;
            uint64_t v189 = runtime_printstring(*(uint64_t*)v187, *(uint64_t*)v128) /* arguments inferred */;
            uint64_t v190 = runtime_printnl(v189) /* arguments inferred */;
            runtime_printunlock(v190) /* arguments inferred */;
        } else {
            uint64_t v192;
            uint64_t v191 = ((uint64_t (*)())*(uint64_t*)(v185 + 0x18))(/* unknown arguments */&rbx=v192);
            uint64_t v193 = v1 - 0xf8;
            *(uint64_t*)v193 = v191;
            *(uint64_t*)v128 = v192;
            runtime_printlock(v191) /* arguments inferred */;
            runtime_printstring(0x803dce, 0x11) /* arguments inferred */;
            uint64_t v194 = runtime_printstring(*(uint64_t*)v193, *(uint64_t*)v128) /* arguments inferred */;
            uint64_t v195 = runtime_printnl(v194) /* arguments inferred */;
            runtime_printunlock(v195) /* arguments inferred */;
        }
        *(uint8_t*)v9 = 0;
        uint64_t v196 = *(uint64_t*)(*(uint64_t*)v8);
        return ((uint64_t (*)())v196)(v196) /* arguments inferred */;
    }
    if (v165) {
        v166 = main___app__run(*(uint64_t*)v113, v164, v163) /* arguments inferred */;
        *(uint8_t*)v9 = 0;
        return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v8))(v166) /* arguments inferred */;
    }
    uint64_t v197 = *(uint64_t*)v44;
    uint64_t v198 = *(uint64_t*)(v197 + 8);
    uint64_t v199 = *(uint64_t*)v197;
    if (v198 == 0) {
        if (v165) {
            v166 = main___app__run(*(uint64_t*)v113, v164, v163) /* arguments inferred */;
            *(uint8_t*)v9 = 0;
            return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v8))(v166) /* arguments inferred */;
        }
        struct s_775a40_28 *v200 = (struct s_775a40_28 *)*(uint64_t*)v18;
        struct s_775a40_29 *v201 = (struct s_775a40_29 *)*(uint64_t*)v20;
        struct s_775a40_30 *v202 = (struct s_775a40_30 *)*(uint64_t*)v22;
        struct s_775a40_31 *v203 = (struct s_775a40_31 *)*(uint64_t*)v24;
        uint64_t v204 = v200->field_0;
        uint64_t v205 = v200->field_8;
        uint64_t v206 = v201->field_0;
        uint64_t v207 = v201->field_8;
        uint64_t v208 = v202->field_0;
        uint64_t v209 = v202->field_8;
        uint64_t v210 = v203->field_8;
        *(uint64_t*)v6 = v203->field_0;
        *(uint64_t*)(v1 - 0x298) = v210;
        uint64_t v211 = main___app__snapshot(*(uint64_t*)v113, v164, v163, v204, v205, v206, v207, v208, v209) /* arguments inferred */;
        *(uint8_t*)v9 = 0;
        return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v8))(v211) /* arguments inferred */;
    }
    uint64_t v212 = *(uint64_t*)v113;
    uint64_t *v213 = *(uint64_t **)v212;
    v213[5] = v198;
    if (g_193bc50 != 0) {
        v212 = runtime_gcWriteBarrierDX(v212, v164, v162, v213 + 4 /* 0x20 bytes */) /* arguments inferred */;
        v197 = unknown_r12_776a00;
    } else {
        v213[4] = v199;
    }
    uint8_t *v214 = *(uint8_t **)v197;
    int64_t v215 = *(uint64_t*)(v197 + 8);
    if (v215 > 7) {
        if (v215 > 9) {
            if (v215 != 0xa) {
                if (v215 == 0xb && *(uint64_t*)v214 == 0x7473696c72616863 && *(uint16_t*)(v214 + 8) == 0x656e && v214[0xa] == 0x77) {
                    uint64_t *v216 = *(uint64_t **)v212;
                    v216[5] = 8;
                    if (g_193bc50 != 0) {
                        v212 = runtime_gcWriteBarrierDX(v212) /* arguments inferred */;
                    } else {
                        v216[4] = 0x7fd47e;
                    }
                    uint64_t *v217 = *(uint64_t **)v212;
                    v217[7] = 6;
                    if (g_193bc50 != 0) {
                        runtime_gcWriteBarrierDX(v212) /* arguments inferred */;
                    } else {
                        v217[6] = 0x7fc624;
                    }
                    struct s_775a40_24 *v218 = (struct s_775a40_24 *)runtime_newobject(0x7c4fc0) /* arguments inferred */;
                    v218->field_8 = 6;
                    v218->field_0 = 0x7fc624;
                    v218->field_10 = 0x4b;
                    v218->field_18 = 8;
                    v218->field_20 = 0;
                    v218->field_38 = 6;
                    v218->field_30 = 0x7fc62a;
                    v218->field_40 = 3;
                    v218->field_48 = 9;
                    v218->field_50 = 1;
                    v218->field_58 = 3;
                    v212 = *(uint64_t*)v113;
                    uint64_t *v219 = *(uint64_t **)v212;
                    v219[0x38] = v219[0x39] = 2;
                    if (g_193bc50 != 0) {
                        runtime_gcWriteBarrier(v218, v219, 0x7fc62a, v219 + 0x37 /* 0x1b8 bytes */) /* arguments inferred */;
                    } else {
                        v219[0x37] = (uint64_t)v218;
                    }
                    *(uint64_t*)(*(uint64_t*)v212 + 0x1d0) = 4;
                    uint64_t *v220 = *(uint64_t **)v212;
                    v220[0x40] = 6;
                    if (g_193bc50 != 0) {
                        runtime_gcWriteBarrierCX(v218, v219, 0x7fc62a, v220 + 0x3f /* 0x1f8 bytes */) /* arguments inferred */;
                        v212 = unknown_rdx_777680;
                    } else {
                        v220[0x3f] = 0x7fc62a;
                    }
                }
            } else if (*(uint64_t*)v214 == 0x7473696c72616863) {
                if (*(uint16_t*)(v214 + 8) == 0x6a79) {
                    uint64_t *v221 = *(uint64_t **)v212;
                    v221[5] = 8;
                    if (g_193bc50 != 0) {
                        v212 = runtime_gcWriteBarrierDX(v212) /* arguments inferred */;
                    } else {
                        v221[4] = 0x7fd47e;
                    }
                    uint64_t *v222 = *(uint64_t **)v212;
                    v222[7] = 6;
                    if (g_193bc50 != 0) {
                        runtime_gcWriteBarrierDX(v212) /* arguments inferred */;
                    } else {
                        v222[6] = 0x7fc624;
                    }
                    struct s_775a40_23 *v223 = (struct s_775a40_23 *)runtime_newobject(0x7c4fc0) /* arguments inferred */;
                    v223->field_8 = 6;
                    v223->field_0 = 0x7fc624;
                    v223->field_10 = 0x4b;
                    v223->field_18 = 8;
                    v223->field_20 = 0;
                    v223->field_38 = 6;
                    v223->field_30 = 0x7fc62a;
                    v223->field_40 = 3;
                    v223->field_48 = 9;
                    v223->field_50 = 1;
                    v212 = *(uint64_t*)v113;
                    uint64_t *v224 = *(uint64_t **)v212;
                    v224[0x38] = v224[0x39] = 2;
                    if (g_193bc50 != 0) {
                        runtime_gcWriteBarrier(v223, v224, 0x7fc624, v224 + 0x37 /* 0x1b8 bytes */) /* arguments inferred */;
                    } else {
                        v224[0x37] = (uint64_t)v223;
                    }
                    *(uint64_t*)(*(uint64_t*)v212 + 0x1d0) = 4;
                    uint64_t *v225 = *(uint64_t **)v212;
                    v225[0x40] = 6;
                    if (g_193bc50 != 0) {
                        runtime_gcWriteBarrierCX(v223, v224, 0x7fc624, v225 + 0x3f /* 0x1f8 bytes */) /* arguments inferred */;
                        v212 = unknown_rdx_7774e4;
                    } else {
                        v225[0x3f] = 0x7fc624;
                    }
                }
            }
        } else if (v215 != 8) {
            if (*(uint64_t*)v214 == 0x7473696c72616863 && v214[8] == 0x30) {
                uint64_t *v226 = *(uint64_t **)v212;
                v226[5] = 8;
                if (g_193bc50 != 0) {
                    v212 = runtime_gcWriteBarrierDX(v212) /* arguments inferred */;
                } else {
                    v226[4] = 0x7fd47e;
                }
                uint64_t *v227 = *(uint64_t **)v212;
                v227[7] = 6;
                if (g_193bc50 != 0) {
                    runtime_gcWriteBarrierDX(v212) /* arguments inferred */;
                } else {
                    v227[6] = 0x7fc624;
                }
                struct s_775a40_22 *v228 = (struct s_775a40_22 *)runtime_newobject(0x7c45a0) /* arguments inferred */;
                v228->field_8 = 6;
                v228->field_0 = 0x7fc624;
                v228->field_10 = 0x4b;
                v228->field_18 = 8;
                v212 = *(uint64_t*)v113;
                uint64_t *v229 = *(uint64_t **)v212;
                v229[0x38] = v229[0x39] = 1;
                if (g_193bc50 != 0) {
                    runtime_gcWriteBarrier(v228) /* arguments inferred */;
                } else {
                    v229[0x37] = (uint64_t)v228;
                }
                *(uint64_t*)(*(uint64_t*)v212 + 0x1d0) = 5;
                uint64_t *v230 = *(uint64_t **)v212;
                v230[0x40] = 0;
                if (g_193bc50 != 0) {
                    runtime_gcWriteBarrierR8(v228, &rcx=v212) /* arguments inferred */;
                } else {
                    v230[0x3f] = 0;
                }
            }
        } else if (*(uint64_t*)v214 == 0x7473696c72616863) {
            uint64_t *v231 = *(uint64_t **)v212;
            v231[7] = 6;
            if (g_193bc50 != 0) {
                runtime_gcWriteBarrierDX(v212) /* arguments inferred */;
            } else {
                v231[6] = 0x7fc624;
            }
            struct s_775a40_21 *v232 = (struct s_775a40_21 *)runtime_newobject(0x7c55c0) /* arguments inferred */;
            v232->field_8 = 6;
            v232->field_0 = 0x7fc624;
            v232->field_10 = 0x4b;
            v232->field_18 = 8;
            v232->field_38 = 6;
            v232->field_30 = 0x7fc61e;
            v232->field_40 = 0xc;
            v232->field_48 = 1;
            v232->field_68 = 6;
            v232->field_60 = 0x7fc62a;
            v232->field_70 = 3;
            v232->field_78 = 9;
            v212 = *(uint64_t*)v113;
            uint64_t *v233 = *(uint64_t **)v212;
            v233[0x38] = v233[0x39] = 3;
            if (g_193bc50 != 0) {
                runtime_gcWriteBarrier(v232, v233, 0x7fc624, v233 + 0x37 /* 0x1b8 bytes */) /* arguments inferred */;
            } else {
                v233[0x37] = (uint64_t)v232;
            }
            *(uint64_t*)(*(uint64_t*)v212 + 0x1d0) = 3;
            uint64_t *v234 = *(uint64_t **)v212;
            v234[0x40] = 6;
            if (g_193bc50 != 0) {
                runtime_gcWriteBarrierCX(v232, v233, 0x7fc624, v234 + 0x3f /* 0x1f8 bytes */) /* arguments inferred */;
                v212 = unknown_rdx_777227;
            } else {
                v234[0x3f] = 0x7fc624;
            }
        }
    } else if (v215 != 5) {
        if (v215 != 6) {
            if (v215 == 7 && *(uint32_t*)v214 == 0x61657263 && *(uint16_t*)(v214 + 4) == 0x6574 && v214[6] == 0x32) {
                uint64_t *v235 = *(uint64_t **)v212;
                v235[5] = 6;
                if (g_193bc50 != 0) {
                    v212 = runtime_gcWriteBarrierDX(v212) /* arguments inferred */;
                } else {
                    v235[4] = 0x7fc186;
                }
                *(uint64_t*)(*(uint64_t*)v212 + 0x1f0) = 3;
                *(uint64_t*)(v212 + 0x128) = 1;
                uint64_t *v236 = *(uint64_t **)v212;
                v236[7] = 6;
                if (g_193bc50 != 0) {
                    v212 = runtime_gcWriteBarrierDX(v212) /* arguments inferred */;
                } else {
                    v236[6] = 0x7fc624;
                }
            }
        } else if (*(uint32_t*)v214 == 0x61657263) {
            if (*(uint16_t*)(v214 + 4) == 0x6574) {
                uint64_t *v237 = *(uint64_t **)v212;
                v237[5] = 6;
                if (g_193bc50 != 0) {
                    v212 = runtime_gcWriteBarrierDX(v212) /* arguments inferred */;
                } else {
                    v237[4] = 0x7fc186;
                }
                *(uint64_t*)(*(uint64_t*)v212 + 0x1f0) = 1;
                *(uint64_t*)(v212 + 0x128) = 0;
                uint64_t *v238 = *(uint64_t **)v212;
                v238[7] = 6;
                if (g_193bc50 != 0) {
                    v212 = runtime_gcWriteBarrierDX(v212) /* arguments inferred */;
                } else {
                    v238[6] = 0x7fc624;
                }
            }
        }
    } else if (*(uint32_t*)v214 == 0x6c726f77) {
        if (v214[4] == 0x64) {
            uint64_t *v239 = *(uint64_t **)v212;
            v239[5] = 5;
            if (g_193bc50 != 0) {
                v212 = runtime_gcWriteBarrierDX(v212) /* arguments inferred */;
            } else {
                v239[4] = 0x7fbd2d;
            }
            *(uint64_t*)(*(uint64_t*)v212 + 0x98) = 1;
            v240 = *(uint64_t*)v212;
            *(uint64_t*)(v240 + 0x60) = 9;
            if (g_193bc50 != 0) {
                v212 = runtime_gcWriteBarrierBX(v212, 0x7fe05a) /* arguments inferred */;
                v240 = unknown_rdx_776ab1;
            } else {
                *(uint64_t*)(v240 + 0x58) = 0x7fe05a;
            }
            *(uint64_t*)(v240 + 0x68) = 0xc;
            struct s_775a40_17 *v241 = (struct s_775a40_17 *)*(uint64_t*)v212;
            v241->field_70 = 0xee;
            v241->field_78 = 0x104;
            struct s_775a40_18 *v242 = (struct s_775a40_18 *)*(uint64_t*)v212;
            v242->field_80 = 0x60;
            v242->field_88 = 0x78;
            *(uint64_t*)(*(uint64_t*)v212 + 0x90) = 1;
            *(uint32_t*)(*(uint64_t*)v212 + 0x50) = 0x2329;
            struct s_775a40_19 *v243 = (struct s_775a40_19 *)*(uint64_t*)v212;
            v243->field_a0 = v243->field_a8 = v243->field_b0 = 0;
            struct s_775a40_20 *v244 = (struct s_775a40_20 *)*(uint64_t*)v212;
            v244->field_b8 = v244->field_a0;
            v244->field_c0 = v244->field_a8;
            v244->field_c8 = v244->field_b0;
            *(uint64_t*)(*(uint64_t*)v212 + 0xd0) = g_aa9878;
            uint64_t v246;
            uint64_t v247;
            uint64_t v245 = time_Now(v212, &rbx=v246, &rcx=v247) /* arguments inferred */;
            uint64_t v248 = v1 - 0x208;
            *(uint64_t*)v248 = v245;
            uint64_t v249 = v1 - 0x210;
            *(uint64_t*)v249 = v246;
            uint64_t v250 = v1 - 0x118;
            *(uint64_t*)v250 = v247;
            uint64_t *v251 = (uint64_t *)runtime_newobject(0x7f1000) /* arguments inferred */;
            uint64_t v252 = v1 - 0x120;
            *(uint64_t*)v252 = (uint64_t)v251;
            *(uint32_t*)v251 = 0x232a;
            v251[1] = 4;
            v251[2] = g_aa9c20;
            v251[4] = g_aaa300;
            v251[0xb] = 9;
            v251[0xa] = 0x7fe0ea;
            v251[0xc] = 0xe;
            v251[6] = v251[7] = 0x12c;
            *(uint8_t*)(v251 + 0xd /* 0x68 bytes */) = 1;
            v251[5] = g_aaa1e0;
            v251[0xe] = *(uint64_t*)v248;
            v251[0xf] = *(uint64_t*)v249;
            if (g_193bc50 != 0) {
                runtime_gcWriteBarrierDX(v251) /* arguments inferred */;
            } else {
                v251[0x10] = *(uint64_t*)v250;
            }
            uint64_t v254;
            v253 = runtime_mapassign_fast32(0x7cdc00, *(uint64_t*)(*(uint64_t*)(*(uint64_t*)v113) + 0xe0), 0x232a, &rbx=v254) /* arguments inferred */;
            if (g_193bc50 != 0) {
                uint64_t v255 = *(uint64_t*)v252;
                runtime_gcWriteBarrier(v255) /* arguments inferred */;
                v253 = v255;
            } else {
                *(uint64_t*)v253 = *(uint64_t*)v252;
            }
            uint64_t v257;
            uint64_t v258;
            uint64_t v256 = time_Now(v253, /*?*/ v254, &rbx=v257, &rcx=v258) /* arguments inferred */;
            *(uint64_t*)v248 = v256;
            *(uint64_t*)v249 = v257;
            *(uint64_t*)v250 = v258;
            uint64_t *v259 = (uint64_t *)runtime_newobject(0x7f1000) /* arguments inferred */;
            *(uint64_t*)v252 = (uint64_t)v259;
            *(uint32_t*)v259 = 0x232b;
            v259[1] = 4;
            v259[2] = g_aaa448;
            v259[4] = g_aa9b48;
            v259[0xb] = 9;
            v259[0xa] = 0x7fe024;
            v259[0xc] = 0xb;
            v259[6] = v259[7] = 0xd2;
            *(uint8_t*)(v259 + 0xd /* 0x68 bytes */) = 1;
            v259[5] = g_aa95f8;
            v259[0xe] = *(uint64_t*)v248;
            v259[0xf] = *(uint64_t*)v249;
            if (g_193bc50 != 0) {
                runtime_gcWriteBarrierDX(v259) /* arguments inferred */;
            } else {
                v259[0x10] = *(uint64_t*)v250;
            }
            uint64_t v261;
            v260 = runtime_mapassign_fast32(0x7cdc00, *(uint64_t*)(*(uint64_t*)(*(uint64_t*)v113) + 0xe0), 0x232b, &rbx=v261) /* arguments inferred */;
            if (g_193bc50 != 0) {
                uint64_t v262 = *(uint64_t*)v252;
                runtime_gcWriteBarrier(v262) /* arguments inferred */;
                v260 = v262;
            } else {
                *(uint64_t*)v260 = *(uint64_t*)v252;
            }
            uint64_t v264;
            uint64_t v265;
            uint64_t v263 = time_Now(v260, /*?*/ v261, &rbx=v264, &rcx=v265) /* arguments inferred */;
            *(uint64_t*)v248 = v263;
            *(uint64_t*)v249 = v264;
            *(uint64_t*)v250 = v265;
            uint64_t *v266 = (uint64_t *)runtime_newobject(0x7f1000) /* arguments inferred */;
            *(uint64_t*)v252 = (uint64_t)v266;
            *(uint32_t*)v266 = 0x232c;
            v266[1] = 0x5a;
            v266[2] = g_aa9b28;
            v266[4] = g_aaa358;
            v266[6] = v266[7] = 0xb4;
            v266[0xb] = 6;
            v266[0xa] = 0x7fc75c;
            v266[0xc] = 9;
            *(uint8_t*)(v266 + 0xd /* 0x68 bytes */) = 1;
            v266[0xe] = *(uint64_t*)v248;
            v266[0xf] = *(uint64_t*)v249;
            if (g_193bc50 != 0) {
                runtime_gcWriteBarrierDX(v266) /* arguments inferred */;
            } else {
                v266[0x10] = *(uint64_t*)v250;
            }
            uint64_t v267 = runtime_mapassign_fast32(0x7cdc00, *(uint64_t*)(*(uint64_t*)(*(uint64_t*)v113) + 0xe0), 0x232c) /* arguments inferred */;
            if (g_193bc50 != 0) {
                runtime_gcWriteBarrierDX(v267) /* arguments inferred */;
            } else {
                *(uint64_t*)v267 = *(uint64_t*)v252;
            }
            uint64_t *v268 = *(uint64_t **)v113;
            uint32_t *v269 = *(uint32_t **)v268;
            v269[0x3c] = 0x232c;
            uint64_t v270 = main___game__logf(*v268, 0x814440, 0x24, 0x4c765e, v269) /* arguments inferred */;
            *(uint8_t*)(*(uint64_t*)(*(uint64_t*)v113) + 0xd8) = 1;
            uint64_t v271 = time_Now(v270) /* arguments inferred */;
            uint64_t v273;
            uint64_t v274;
            uint64_t v272 = time_Time_Add(v271, &rbx=v273, &rcx=v274) /* arguments inferred */;
            v212 = *(uint64_t*)v113;
            uint64_t *v275 = *(uint64_t **)v212;
            v275[0x26] = v272;
            v275[0x27] = v273;
            if (g_193bc50 != 0) {
                runtime_gcWriteBarrierCX(v272) /* arguments inferred */;
                v212 = unknown_rdx_776f5a;
            } else {
                v275[0x28] = v274;
            }
        }
    }
    int64_t v276 = *(uint64_t*)(*(uint64_t*)v46);
    if (v276 > 0) *(uint64_t*)(*(uint64_t*)v212 + 0x1e8) = v276;
    if (*(uint64_t*)(*(uint64_t*)v48 + 8) != 0) {
        main___app__render(/* unknown arguments */);
        uint64_t v277 = runtime_newobject(0x7c2cc0) /* arguments inferred */;
        uint64_t v278 = v1 - 0xe8;
        *(uint64_t*)v278 = v277;
        uint64_t v279 = runtime_newobject(0x7c2cc0) /* arguments inferred */;
        uint64_t v280 = v1 - 0xf0;
        *(uint64_t*)v280 = v279;
        v281 = runtime_newobject(0x7c3440) /* arguments inferred */;
        uint64_t v282 = v1 - 0xe0;
        *(uint128_t*)v282 = unknown_xmm15_7776fa;
        uint64_t v283 = v1 - 0xd0;
        *(uint128_t*)v283 = unknown_xmm15_7776fa;
        *(uint64_t*)v282 = 0x7bc780;
        *(uint64_t*)(v1 - 0xd8) = *(uint64_t*)v278;
        *(uint64_t*)v283 = 0x7bc780;
        uint64_t v284 = *(uint64_t*)v280;
        *(uint64_t*)(v1 - 0xc8) = v284;
        struct s_775a40_25 *v285 = (struct s_775a40_25 *)*(uint64_t*)v48;
        uint64_t v286 = v285->field_0;
        uint64_t v287 = v285->field_8;
        *(uint64_t*)(v281 + 8) = v287;
        if (g_193bc50 != 0) {
            v281 = runtime_gcWriteBarrierSI(v281, v287, v284, v281, v286) /* arguments inferred */;
        } else {
            *(uint64_t*)v281 = v286;
        }
        if (fmt_Fscanf(0xaab6a0, v281, 0x7fb742, 5, v282, 2, 2) /* arguments inferred */ == 2) {
            main___app__onClick(*(uint64_t*)v113, *(uint64_t*)(*(uint64_t*)v278), *(uint64_t*)(*(uint64_t*)v280)) /* arguments inferred */;
            uint64_t v289;
            uint64_t v288 = strconv_FormatInt(*(uint64_t*)(*(uint64_t*)v278), 0xa, &rbx=v289) /* arguments inferred */;
            uint64_t v290 = v1 - 0x1f8;
            *(uint64_t*)v290 = v288;
            uint64_t v291 = v1 - 0x240;
            *(uint64_t*)v291 = v289;
            uint64_t v292 = strconv_FormatInt(*(uint64_t*)(*(uint64_t*)v280), 0xa) /* arguments inferred */;
            uint64_t v293 = v1 - 0xa0;
            *(uint64_t*)(v1 - 0x2b0) = v7;
            uint64_t v295;
            uint64_t v294 = sub_462ad9(v292, &rbx=v295) /* arguments inferred */;
            *(uint64_t*)v293 = 0x800332;
            *(uint64_t*)(v1 - 0x98) = 0xd;
            *(uint64_t*)(v1 - 0x90) = *(uint64_t*)v290;
            *(uint64_t*)(v1 - 0x88) = *(uint64_t*)v291;
            *(uint64_t*)(v1 - 0x80) = 0x7fab6d;
            *(uint64_t*)(v1 - 0x78) = 1;
            *(uint64_t*)(v1 - 0x70) = v294;
            *(uint64_t*)(v1 - 0x68) = v295;
            *(uint64_t*)(v1 - 0x60) = 0x8014e9;
            *(uint64_t*)(v1 - 0x58) = 0xf;
            struct s_775a40_26 *v296 = (struct s_775a40_26 *)*(uint64_t*)(*(uint64_t*)v113);
            uint64_t v297 = v296->field_200;
            *(uint64_t*)(v1 - 0x50) = v296->field_1f8;
            *(uint64_t*)(v1 - 0x48) = v297;
            *(uint64_t*)(v1 - 0x40) = 0x8023cb;
            *(uint64_t*)(v1 - 0x38) = 0xf;
            struct s_775a40_27 *v298 = (struct s_775a40_27 *)*(uint64_t*)(*(uint64_t*)v113);
            uint64_t v299 = v298->field_228;
            *(uint64_t*)(v1 - 0x30) = v298->field_220;
            *(uint64_t*)(v1 - 0x28) = v299;
            *(uint64_t*)(v1 - 0x20) = 0x7fb19a;
            *(uint64_t*)(v1 - 0x18) = 3;
            uint64_t v301;
            uint64_t v300 = runtime_concatstrings(0, v293, 9, 9, 0x7fb19a, &rbx=v301) /* arguments inferred */;
            uint64_t v302 = v1 - 0xf8;
            *(uint64_t*)v302 = v300;
            *(uint64_t*)v128 = v301;
            runtime_printlock(v300) /* arguments inferred */;
            uint64_t v303 = runtime_printstring(*(uint64_t*)v302, *(uint64_t*)v128) /* arguments inferred */;
            uint64_t v304 = runtime_printnl(v303) /* arguments inferred */;
            runtime_printunlock(v304) /* arguments inferred */;
        }
    }
    *(uint128_t*)v6 = unknown_xmm15_776577;
    uint64_t v305 = main___app__snapshot(/* unknown arguments */);
    *(uint8_t*)v9 = 0;
    return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v8))(v305) /* arguments inferred */;
}
