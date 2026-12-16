struct s_5259e0_1 {
    uint8_t pad_0[0x10];
    uint64_t field_10;
    uint64_t field_18;
};
struct s_5259e0_2 {
    uint64_t field_0;
    uint64_t field_8;
    uint8_t pad_10[0x10];
    uint64_t field_20;
    uint64_t field_28;
};
// assumes: go_internal_amd64 at 37 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main_cmdStatus(uint64_t rax) {
    extern uint64_t g_664f30;
    uint64_t v40, v41, v46, v51, v52, v71;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint128_t v5 = xmm15;
    while (v1 - 0x238 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_52625a + 8);
        v1 = unknown_rsp_52625a;
        v2 = unknown_r14_52625a;
        v3 = unknown_rbp_52625a;
        v5 = unknown_xmm15_52625a;
    }
    uint64_t v6 = v1 - 8;
    *(uint64_t*)v6 = v3;
    uint64_t v7 = v1 - 0x10;
    *(uint64_t*)v7 = 0;
    uint64_t v8 = v1 + 8;
    *(uint64_t*)v8 = v4;
    uint64_t v9 = v1 - 0x231;
    *(uint8_t*)v9 = 0;
    uint64_t v10 = v1 - 0x1a0;
    *(uint128_t*)v10 = v5;
    uint64_t v11 = *(uint64_t*)(v4 + 0x10);
    uint64_t v12 = runtime_convTstring(v11, *(uint64_t*)(v4 + 0x18), v11) /* arguments inferred */;
    *(uint64_t*)v10 = (uint64_t)&g_537260;
    *(uint64_t*)(v1 - 0x198) = v12;
    fmt_Fprintf(&g_597538, g_664f30, &g_566356, 0x18, v10, 1, 1) /* arguments inferred */;
    struct s_5259e0_1 *v13 = (struct s_5259e0_1 *)*(uint64_t*)v8;
    uint64_t v14 = v13->field_10;
    uint64_t v15 = v13->field_18;
    *(uint128_t*)(v1 - 0x2b8) = *(uint128_t*)&g_597be0;
    *(uint128_t*)(v1 - 0x2a8) = *(uint128_t*)&g_597bf0;
    *(uint128_t*)(v1 - 0x298) = *(uint128_t*)&g_597c00;
    *(uint128_t*)(v1 - 0x288) = *(uint128_t*)&g_597c10;
    uint64_t v18;
    uint64_t v17;
    uint64_t v16 = tx2_internal_cluster_Dial(0, 0, v14, v15, 0, 0, 0, 0, &rbx=v18, &rcx=v17) /* arguments inferred */;
    uint64_t v19 = v1 - 0x1f8;
    *(uint64_t*)v19 = v16;
    bool v20 = v18 == 0;
    if (!v20) {
        uint64_t v21 = v1 - 0x1b0;
        *(uint128_t*)v21 = unknown_xmm15_525ae0;
        if (!v20) v18 = *(uint64_t*)(v18 + 8);
        *(uint64_t*)v21 = v18;
        *(uint64_t*)(v1 - 0x1a8) = v17;
        uint64_t v23;
        uint64_t v22;
        uint64_t v24;
        uint64_t v25;
        uint64_t v26;
        uint64_t v27;
        fmt_Fprintf(&g_597538, g_664f30, &g_56b78c, 0x2e, v21, 1, 1, &rbx=v23, &rcx=v22, &rdi=v24, &rsi=v25, &r8=v26, &r9=v27) /* arguments inferred */;
        tx2_internal_console_Exit(1, /*?*/ v23, /*?*/ v22, /*?*/ v24, /*?*/ v25, /*?*/ v26, /*?*/ v27) /* arguments inferred */;
        v16 = *(uint64_t*)v19;
    }
    uint64_t v28 = v1 - 0x1c0;
    *(uint128_t*)v28 = unknown_xmm15_525ae0;
    *(uint64_t*)v28 = (uint64_t)main_cmdStatus_func2 /* 0x5262e0 */;
    *(uint64_t*)(v1 - 0x1b8) = v16;
    *(uint64_t*)v7 = v28;
    *(uint8_t*)v9 = 1;
    time_Sleep(0xbebc200) /* arguments inferred */;
    uint64_t v31;
    uint64_t v30;
    uint64_t v29 = tx2_internal_cluster___Node__Services(*(uint64_t*)v19, &rbx=v31, &rcx=v30) /* arguments inferred */;
    uint64_t v32 = v1 - 0x200;
    *(uint64_t*)v32 = v29;
    uint64_t v33 = v1 - 0x230;
    *(uint64_t*)v33 = v31;
    uint64_t v34 = v1 - 0x228;
    *(uint64_t*)v34 = v30;
    uint64_t v35 = v1 - 0x1d0;
    *(uint128_t*)v35 = unknown_xmm15_525ba1;
    uint64_t v36 = runtime_convT64(/* unknown arguments */);
    *(uint64_t*)v35 = (uint64_t)&g_536b20;
    *(uint64_t*)(v1 - 0x1c8) = v36;
    fmt_Fprintf(&g_597538, g_664f30, &g_565d71, 0x17, v35, 1, 1) /* arguments inferred */;
    uint64_t v37 = runtime_convTslice(*(uint64_t*)v32, *(uint64_t*)v33, *(uint64_t*)v34) /* arguments inferred */;
    uint64_t v38 = v1 - 0x160;
    *(uint128_t*)v38 = unknown_xmm15_525c2e;
    uint64_t v39 = v1 - 0x150;
    *(uint128_t*)v39 = unknown_xmm15_525c2e;
    *(uint64_t*)v38 = (uint64_t)main_cmdStatus_func1 /* 0x526280 */;
    *(uint64_t*)(v1 - 0x158) = *(uint64_t*)v32;
    *(uint64_t*)v39 = *(uint64_t*)v33;
    *(uint64_t*)(v1 - 0x148) = *(uint64_t*)v34;
    sort_Slice(&g_535a60, v37, v38) /* arguments inferred */;
    if (*(uint64_t*)v33 != 0) {
        v40 = *(uint64_t*)v32;
        v41 = 0;
        while (true) {
            uint64_t v42 = v1 - 0x208;
            *(uint64_t*)v42 = v41;
            uint64_t v43 = v1 - 0x1e0;
            *(uint64_t*)v43 = v40;
            uint64_t v44 = v1 - 0xb0;
            uint64_t v45 = v1 - 0x2c8;
            *(uint64_t*)v45 = v6;
            v46 = sub_46239a(v40) /* arguments inferred */;
            uint64_t v47 = *(uint64_t*)v45;
            uint64_t v48 = v1 - 0x80;
            if (*(uint64_t*)v48 != 0) {
                uint64_t v49 = v1 - 0x190;
                *(uint128_t*)v49 = unknown_xmm15_525fca;
                uint64_t v50 = runtime_convTslice(*(uint64_t*)(v1 - 0x88), *(uint64_t*)v48, *(uint64_t*)(v1 - 0x78)) /* arguments inferred */;
                *(uint64_t*)v49 = (uint64_t)&g_535ba0;
                *(uint64_t*)(v1 - 0x188) = v50;
                v51 = fmt_Sprintf(&g_55e7b6, 7, v49, 1, 1, &rbx=v52) /* arguments inferred */;
                v46 = *(uint64_t*)v43;
            } else {
                v52 = 0;
                v51 = 0;
            }
            uint64_t v53 = v1 - 0x68;
            if ((int64_t)*(uint64_t*)v53 > 0) {
                uint64_t v54 = v1 - 0x218;
                *(uint64_t*)v54 = v52;
                uint64_t v55 = v1 - 0x1f0;
                *(uint64_t*)v55 = v51;
                uint64_t v56 = v1 - 0x190;
                *(uint128_t*)v56 = unknown_xmm15_525fca;
                uint64_t v57 = runtime_convT64(*(uint64_t*)v53) /* arguments inferred */;
                *(uint64_t*)v56 = (uint64_t)&g_536b20;
                *(uint64_t*)(v1 - 0x188) = v57;
                uint64_t v59;
                uint64_t v58 = fmt_Sprintf(&g_55f2f7, 0xa, v56, 1, 1, &rbx=v59) /* arguments inferred */;
                v46 = runtime_concatstring2(0, *(uint64_t*)v55, *(uint64_t*)v54, v58, /*?*/ v59, &rbx=v52) /* arguments inferred */;
                v51 = v46;
            }
            uint64_t v60 = v1 - 0x1e8;
            *(uint64_t*)v60 = v51;
            uint64_t v61 = v1 - 0x210;
            *(uint64_t*)v61 = v52;
            uint64_t v62 = v1 - 0x60;
            *(uint64_t*)v45 = v47;
            sub_462030(v46) /* arguments inferred */;
            v6 = *(uint64_t*)v45;
            uint64_t v63 = runtime_convT32(*(uint32_t*)v44) /* arguments inferred */;
            *(uint64_t*)v62 = (uint64_t)&g_537360;
            *(uint64_t*)(v1 - 0x58) = v63;
            *(uint64_t*)(v1 - 0x50) = (uint64_t)&g_53b940;
            *(uint64_t*)(v1 - 0x48) = (uint64_t)*(uint8_t*)(v1 - 0xac) * 8 + 0x655620;
            uint64_t v64 = runtime_convTstring(*(uint64_t*)(v1 - 0xa8), *(uint64_t*)(v1 - 0xa0), (uint64_t)&g_537360) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x40) = (uint64_t)&g_537260;
            *(uint64_t*)(v1 - 0x38) = v64;
            uint64_t v65 = runtime_convTstring(*(uint64_t*)(v1 - 0x98), *(uint64_t*)(v1 - 0x90), (uint64_t)&g_537260) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x30) = (uint64_t)&g_537260;
            *(uint64_t*)(v1 - 0x28) = v65;
            uint64_t v66 = runtime_convTstring(*(uint64_t*)v60, *(uint64_t*)v61, (uint64_t)&g_537260) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x20) = (uint64_t)&g_537260;
            *(uint64_t*)(v1 - 0x18) = v66;
            fmt_Fprintf(&g_597538, g_664f30, &g_5669f9, 0x1a, v62, 5, 5) /* arguments inferred */;
            v41 = *(uint64_t*)v42 + 1;
            if ((int64_t)*(uint64_t*)v33 <= (int64_t)v41) break;
            v40 = *(uint64_t*)v43 + 0x50;
        }
    }
    uint64_t v67 = v1 - 0x170;
    *(uint128_t*)v67 = unknown_xmm15_525c96;
    *(uint64_t*)v67 = (uint64_t)&g_537260;
    *(uint64_t*)(v1 - 0x168) = (uint64_t)&g_596bf8;
    fmt_Fprintln(&g_597538, g_664f30, v67, 1, 1, (uint64_t)&g_596bf8) /* arguments inferred */;
    struct s_5259e0_2 *v68 = (struct s_5259e0_2 *)*(uint64_t*)v8;
    uint64_t v69 = v68->field_28;
    uint64_t v70 = v68->field_20;
    if (v69 == 0) {
        *(uint8_t*)v9 = 0;
        v71 = *(uint64_t*)(*(uint64_t*)v7);
        ((uint64_t (*)())v71)(v71) /* arguments inferred */;
        return;
    }
    uint64_t v72 = v1 - 0x208;
    *(uint64_t*)v72 = v69;
    uint64_t v73 = 0;
    while (true) {
        uint64_t v74 = v1 - 0x210;
        *(uint64_t*)v74 = v73;
        uint64_t v75 = v1 - 0x1d8;
        *(uint64_t*)v75 = v70;
        uint64_t v76 = v1 - 0x100;
        uint64_t v77 = v1 - 0x2c8;
        *(uint64_t*)v77 = v6;
        sub_46239a(v73) /* arguments inferred */;
        v6 = *(uint64_t*)v77;
        uint64_t v78 = v1 - 0xf8;
        uint8_t v80;
        uint64_t v79 = main_readPID(v68->field_0, v68->field_8, *(uint64_t*)v76, *(uint64_t*)v78, &rbx=v80) /* arguments inferred */;
        if (v80 == 0) {
            uint64_t v81 = v1 - 0x180;
            *(uint128_t*)v81 = unknown_xmm15_525dad;
            uint64_t v82 = runtime_convTstring(*(uint64_t*)v76, *(uint64_t*)v78) /* arguments inferred */;
            *(uint64_t*)v81 = (uint64_t)&g_537260;
            *(uint64_t*)(v1 - 0x178) = v82;
            fmt_Fprintf(&g_597538, g_664f30, &g_566a13, 0x1a, v81, 1, 1) /* arguments inferred */;
        } else {
            uint64_t v83 = v1 - 0x220;
            *(uint64_t*)v83 = v79;
            if ((uint8_t)main_processAlive(v79) /* arguments inferred */ == 0) {
                uint64_t v84 = v1 - 0x140;
                *(uint128_t*)v84 = unknown_xmm15_525dc2;
                uint64_t v85 = v1 - 0x130;
                *(uint128_t*)v85 = unknown_xmm15_525dc2;
                uint64_t v86 = runtime_convTstring(*(uint64_t*)v76, *(uint64_t*)v78) /* arguments inferred */;
                *(uint64_t*)v84 = (uint64_t)&g_537260;
                *(uint64_t*)(v1 - 0x138) = v86;
                uint64_t v87 = runtime_convT64(*(uint64_t*)v83) /* arguments inferred */;
                *(uint64_t*)v85 = (uint64_t)&g_536b20;
                *(uint64_t*)(v1 - 0x128) = v87;
                fmt_Fprintf(&g_597538, g_664f30, &g_56c4cb, 0x35, v84, 2, 2) /* arguments inferred */;
            } else {
                uint64_t v88 = v1 - 0x120;
                *(uint128_t*)v88 = unknown_xmm15_525dc2;
                uint64_t v89 = v1 - 0x110;
                *(uint128_t*)v89 = unknown_xmm15_525dc2;
                uint64_t v90 = runtime_convTstring(*(uint64_t*)v76, *(uint64_t*)v78) /* arguments inferred */;
                *(uint64_t*)v88 = (uint64_t)&g_537260;
                *(uint64_t*)(v1 - 0x118) = v90;
                uint64_t v91 = runtime_convT64(*(uint64_t*)v83) /* arguments inferred */;
                *(uint64_t*)v89 = (uint64_t)&g_536b20;
                *(uint64_t*)(v1 - 0x108) = v91;
                fmt_Fprintf(&g_597538, g_664f30, &g_566f27, 0x1b, v88, 2, 2) /* arguments inferred */;
            }
        }
        v73 = *(uint64_t*)v74 + 1;
        if ((int64_t)*(uint64_t*)v72 <= (int64_t)v73) {
            *(uint8_t*)v9 = 0;
            v71 = *(uint64_t*)(*(uint64_t*)v7);
            ((uint64_t (*)())v71)(v71) /* arguments inferred */;
            return;
        }
        v70 = *(uint64_t*)v75 + 0x50;
        v68 = (struct s_5259e0_2 *)*(uint64_t*)v8;
    }
}
