struct s_6283e0_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_6283e0_2 {
    uint8_t pad_0[0x50];
    uint64_t field_50;
    uint64_t field_58;
};
struct s_6283e0_3 {
    uint8_t pad_0[1];
    uint8_t field_1;
    uint8_t pad_2[0x3e];
    uint64_t field_40;
    uint64_t field_48;
};
struct s_6283e0_4 {
    uint8_t pad_0[0x30];
    uint64_t field_30;
    uint64_t field_38;
};
// assumes: go_internal_amd64 at 31 calls with inferred arguments
uint64_t main_applyResult() {
    extern uint32_t g_bf6484, g_bf6518, g_bf69a0;
    extern uint64_t g_bf6520, g_b9f110, g_b9f0b0, g_ba0a68, g_ba0a70, g_ba0a60, g_bf6548, g_b9f1b0, g_bf6560;
    uint64_t v4, v13, v23, v35, v36, v37, v57, v58, v68, v69, v78, v79;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    while (true) {
        v4 = v1 - 0x188;
        if (v4 > *(uint64_t*)(v2 + 0x10)) break;
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_628ad5;
        v2 = unknown_r14_628ad5;
        v3 = unknown_rbp_628ad5;
    }
    uint64_t v5 = v1 - 8;
    *(uint64_t*)v5 = v3;
    g_bf6484 = 0;
    struct s_6283e0_1 *v6 = (struct s_6283e0_1 *)runtime_newobject(&g_64f560) /* arguments inferred */;
    v6->field_0 = g_bf6520;
    v6->field_8 = 1;
    syscall___LazyProc__Call(g_b9f110, v6, 2, 2) /* arguments inferred */;
    uint32_t v7 = g_bf6518;
    bool v8 = v7 == 0;
    g_bf6518 = v8 ? 1 : v7;
    if (!v8) sync___Mutex__lockSlow(&g_bf6518) /* arguments inferred */;
    uint64_t v9 = g_b9f0b0;
    uint64_t v10 = v1 - 0x130;
    *(uint64_t*)v10 = v9;
    uint32_t v11 = g_bf6518;
    g_bf6518 = v11 - 1;
    uint32_t v12 = v11 - 1;
    if (v12 != 0) {
        sync___Mutex__unlockSlow(&g_bf6518, v12, 0xbf6518) /* arguments inferred */;
        v9 = *(uint64_t*)v10;
    }
    if (v9 == 0) {
        v13 = g_bf6560;
        if (v13 == 0) return v13;
        return main_setText(v13, &g_69a155, 0xf) /* arguments inferred */;
    }
    uint64_t v14 = *(uint64_t*)(v9 + 0x58);
    uint64_t v15 = v1 - 0x180;
    *(uint64_t*)v15 = v14;
    uint64_t v16 = runtime_makeslice(&g_6823a0, v14, v14) /* arguments inferred */;
    uint64_t v17 = *(uint64_t*)v15;
    g_ba0a68 = v17;
    g_ba0a70 = v17;
    if (g_bf69a0 != 0) {
        runtime_gcWriteBarrier(v16) /* arguments inferred */;
    } else {
        g_ba0a60 = v16;
    }
    struct s_6283e0_2 *v18 = (struct s_6283e0_2 *)*(uint64_t*)v10;
    runtime_typedslicecopy(&g_6823a0, g_ba0a60, v17, v18->field_50, v18->field_58) /* arguments inferred */;
    uint64_t v19 = runtime_convTslice(g_ba0a60, g_ba0a68, g_ba0a70) /* arguments inferred */;
    sort_SliceStable(&g_64a920, v19, &g_6c6ca0) /* arguments inferred */;
    uint64_t v20 = v1 - 0x1a0;
    *(uint64_t*)v20 = g_bf6548;
    uint64_t *v21 = (uint64_t *)runtime_newobject(&g_64faa0) /* arguments inferred */;
    *v21 = *(uint64_t*)v20;
    v21[1] = 0x1009;
    *(uint128_t*)(v21 + 2 /* 0x10 bytes */) = unknown_xmm15_628570;
    syscall___LazyProc__Call(g_b9f1b0, v21, 4, 4) /* arguments inferred */;
    uint64_t v22 = g_ba0a60;
    if (g_ba0a68 != 0) {
        *(uint64_t*)v15 = g_ba0a68;
        v23 = 0;
        while (true) {
            uint64_t v24 = v1 - 0x1a8;
            *(uint64_t*)v24 = v23;
            uint64_t v25 = v1 - 0x118;
            *(uint64_t*)v25 = v22;
            uint64_t v26 = *(uint64_t*)v22;
            uint64_t v27 = v1 - 0x100;
            *(uint64_t*)v27 = v26;
            uint64_t v28 = v1 - 0xf8;
            *(uint128_t*)v28 = *(uint128_t*)(v22 + 8);
            uint64_t v29 = v1 - 0xe8;
            *(uint128_t*)v29 = *(uint128_t*)(v22 + 0x18);
            uint64_t v30 = v1 - 0xd8;
            *(uint128_t*)v30 = *(uint128_t*)(v22 + 0x28);
            *(uint128_t*)(v1 - 0xc8) = *(uint128_t*)(v22 + 0x38);
            if (*(uint8_t*)(v1 - 0xf0) != 0) {
                uint64_t v31 = v1 - 0x138;
                *(uint64_t*)v31 = *(uint64_t*)v29;
                uint64_t v32 = *(uint64_t*)(v1 - 0xe0);
                uint64_t v33 = v1 - 0x1b0;
                *(uint64_t*)v33 = v32;
                uint64_t v34;
                strings_TrimSpace(*(uint64_t*)v29, v32, v26, &rbx=v34) /* arguments inferred */;
                if (v34 != 0) {
                    v35 = *(uint64_t*)v33;
                    v36 = *(uint64_t*)v31;
                } else {
                    v36 = (uint64_t)&g_6991a0;
                    v35 = 0xc;
                }
                v23 = *(uint64_t*)v24;
                v37 = (uint64_t)&g_697fee;
            } else {
                v35 = 3;
                v37 = (uint64_t)&g_698009;
                v36 = (uint64_t)&g_696bf8;
            }
            uint64_t v38 = v1 - 0x158;
            *(uint64_t*)v38 = v37;
            uint64_t v39 = v1 - 0x1d0;
            *(uint64_t*)v39 = v35;
            uint64_t v40 = v1 - 0x160;
            *(uint64_t*)v40 = v36;
            uint64_t v41 = v1 - 0x110;
            *(uint128_t*)v41 = unknown_xmm15_6285a0;
            uint64_t v42 = v23 + 1;
            uint64_t v43 = v1 - 0x190;
            *(uint64_t*)v43 = v42;
            uint64_t v44 = runtime_convT64(v42, v37, v35) /* arguments inferred */;
            *(uint64_t*)v41 = (uint64_t)&g_64d180;
            *(uint64_t*)(v1 - 0x108) = v44;
            uint64_t v46;
            uint64_t v45 = fmt_Sprintf(&g_696978, 2, v41, 1, 1, &rbx=v46) /* arguments inferred */;
            uint64_t v47 = v1 - 0x120;
            *(uint64_t*)v47 = v45;
            uint64_t v48 = v1 - 0x198;
            *(uint64_t*)v48 = v46;
            uint64_t v50;
            uint64_t v49 = main_prettyCode(*(uint64_t*)v27, *(uint64_t*)v28, *(uint64_t*)v27, &rbx=v50) /* arguments inferred */;
            uint64_t v51 = v1 - 0x128;
            *(uint64_t*)v51 = v49;
            uint64_t v52 = v1 - 0x178;
            *(uint64_t*)v52 = v50;
            uint64_t v53 = v1 - 0x140;
            *(uint64_t*)v53 = *(uint64_t*)v30;
            uint64_t v54 = *(uint64_t*)(v1 - 0xd0);
            uint64_t v55 = v1 - 0x1b8;
            *(uint64_t*)v55 = v54;
            uint64_t v56;
            strings_TrimSpace(*(uint64_t*)v30, v54, *(uint64_t*)v30, &rbx=v56) /* arguments inferred */;
            if (v56 != 0) {
                v57 = *(uint64_t*)v55;
                v58 = *(uint64_t*)v53;
            } else {
                v58 = (uint64_t)&g_696bf8;
                v57 = 3;
            }
            uint64_t v59 = v1 - 0xb8;
            uint64_t v60 = v1 - 0x218;
            *(uint64_t*)v60 = v5;
            uint64_t v61 = sub_463430(v57) /* arguments inferred */;
            v5 = *(uint64_t*)v60;
            *(uint64_t*)v59 = *(uint64_t*)v47;
            *(uint64_t*)(v1 - 0xb0) = *(uint64_t*)v48;
            *(uint64_t*)(v1 - 0xa8) = *(uint64_t*)v51;
            *(uint64_t*)(v1 - 0xa0) = *(uint64_t*)v52;
            *(uint64_t*)(v1 - 0x98) = *(uint64_t*)v38;
            *(uint64_t*)(v1 - 0x90) = 9;
            *(uint64_t*)(v1 - 0x88) = *(uint64_t*)v40;
            *(uint64_t*)(v1 - 0x80) = *(uint64_t*)v39;
            *(uint64_t*)(v1 - 0x78) = v58;
            *(uint64_t*)(v1 - 0x70) = v61;
            main_lvInsertRow(g_bf6548, *(uint64_t*)v24, v59, 5, 5) /* arguments inferred */;
            if ((int64_t)*(uint64_t*)v15 <= (int64_t)*(uint64_t*)v43) break;
            v22 = *(uint64_t*)v25 + 0x48;
            v23 = *(uint64_t*)v43;
        }
    }
    struct s_6283e0_3 *v62 = (struct s_6283e0_3 *)*(uint64_t*)v10;
    *(uint64_t*)v4 = v62->field_1;
    uint64_t v63 = v62->field_40;
    uint64_t v64 = v1 - 0x148;
    *(uint64_t*)v64 = v63;
    uint64_t v65 = v62->field_48;
    uint64_t v66 = v1 - 0x1c0;
    *(uint64_t*)v66 = v65;
    uint64_t v67;
    strings_TrimSpace(v63, v65, v62, &rbx=v67) /* arguments inferred */;
    if (v67 != 0) {
        v68 = *(uint64_t*)v66;
        v69 = *(uint64_t*)v64;
    } else {
        v69 = (uint64_t)&g_697ff7;
        v68 = 9;
    }
    uint64_t v70 = v1 - 0x1d8;
    *(uint64_t*)v70 = v68;
    uint64_t v71 = v1 - 0x168;
    *(uint64_t*)v71 = v69;
    struct s_6283e0_4 *v72 = (struct s_6283e0_4 *)*(uint64_t*)v10;
    uint64_t v73 = v72->field_30;
    uint64_t v74 = v1 - 0x150;
    *(uint64_t*)v74 = v73;
    uint64_t v75 = v72->field_38;
    uint64_t v76 = v1 - 0x1c8;
    *(uint64_t*)v76 = v75;
    uint64_t v77;
    strings_TrimSpace(v73, v75, v69, &rbx=v77) /* arguments inferred */;
    if (v77 != 0) {
        v78 = *(uint64_t*)v76;
        v79 = *(uint64_t*)v74;
    } else {
        v79 = (uint64_t)&g_696bf8;
        v78 = 3;
    }
    uint64_t v80 = v1 - 0x1e0;
    *(uint64_t*)v80 = v78;
    uint64_t v81 = v1 - 0x170;
    *(uint64_t*)v81 = v79;
    uint64_t v82 = v1 - 0x68;
    *(uint64_t*)(v1 - 0x218) = v5;
    sub_46342b(v78) /* arguments inferred */;
    uint64_t v83 = runtime_convTstring(*(uint64_t*)v71, *(uint64_t*)v70, v79) /* arguments inferred */;
    *(uint64_t*)v82 = (uint64_t)&g_64d980;
    *(uint64_t*)(v1 - 0x60) = v83;
    uint64_t v84 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v10 + 0x28)) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x58) = (uint64_t)&g_64d180;
    *(uint64_t*)(v1 - 0x50) = v84;
    uint64_t v85 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v10 + 0x18)) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x48) = (uint64_t)&g_64d180;
    *(uint64_t*)(v1 - 0x40) = v85;
    uint64_t v86 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v10 + 0x20)) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x38) = (uint64_t)&g_64d180;
    *(uint64_t*)(v1 - 0x30) = v86;
    uint64_t v87 = runtime_convTstring(*(uint64_t*)v81, *(uint64_t*)v80, (uint64_t)&g_64d180) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x28) = (uint64_t)&g_64d980;
    *(uint64_t*)(v1 - 0x20) = v87;
    uint64_t v88 = runtime_convTstring((uint64_t)(*(uint64_t*)v4 != 0 ? (uint64_t)&g_697370 : (uint64_t)&g_697346), 6, (uint64_t)&g_64d980) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x18) = (uint64_t)&g_64d980;
    *(uint64_t*)(v1 - 0x10) = v88;
    uint64_t v89 = fmt_Sprintf(&g_6ab385, 0x70, v82, 6, 6) /* arguments inferred */;
    if (g_bf6560 == 0) return v89;
    return main_setText(g_bf6560, v89) /* arguments inferred */;
}
