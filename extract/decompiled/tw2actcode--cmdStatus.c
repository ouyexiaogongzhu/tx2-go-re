// assumes: go_internal_amd64 at 44 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main_cmdStatus() {
    extern uint8_t g_de82ff;
    extern uint64_t g_d8ff70, g_d7c0a0, g_d7c0a8, g_d399b8, g_d399b0, g_d399c0, g_d91550, g_d91558, g_d91640, g_d91648, g_d8ff60;
    uint64_t v4, v11, v12, v15, v16, v17, v47, v83, v84;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    while (true) {
        v4 = v1 - 0x168;
        if (v4 > *(uint64_t*)(v2 + 0x10)) break;
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_8c0b61;
        v2 = unknown_r14_8c0b61;
        v3 = unknown_rbp_8c0b61;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = v1 - 0x10;
    *(uint64_t*)v5 = 0;
    uint64_t v6 = v1 - 0x1a9;
    *(uint8_t*)v6 = 0;
    uint8_t v7 = main_actCodeOn(/* unknown arguments */);
    uint64_t v8 = v1 - 0x1aa;
    *(uint8_t*)v8 = v7;
    uint64_t v9 = v1 - 0x150;
    *(uint128_t*)v9 = unknown_xmm15_8c03c0;
    *(uint64_t*)v9 = (uint64_t)&g_8e9340;
    *(uint64_t*)(v1 - 0x148) = (uint64_t)&g_a7cfa0;
    fmt_Fprintln(&g_a7e520, g_d8ff70, v9, 1, 1) /* arguments inferred */;
    uint8_t v10 = *(uint8_t*)v8;
    if (v10 == 0) {
        if ((uint8_t)tx2_internal_config_actCodeForceOff(v10) /* arguments inferred */ == 0) {
            v11 = g_d7c0a0;
            v12 = g_d7c0a8;
        } else {
            v11 = (uint64_t)&g_95d113;
            v12 = 0x17;
        }
        uint64_t v13 = v1 - 0xb0;
        *(uint128_t*)v13 = unknown_xmm15_8c04b1;
        uint64_t v14 = runtime_convTstring(v11, v12, v11) /* arguments inferred */;
        *(uint64_t*)v13 = (uint64_t)&g_8e9340;
        *(uint64_t*)(v1 - 0xa8) = v14;
        v15 = fmt_Fprintf(&g_a7e520, g_d8ff70, &g_96f19e, 0x42, v13, 1, 1) /* arguments inferred */;
    } else {
        if ((uint8_t)tx2_internal_config_actCodeForceOff(v10) /* arguments inferred */ == 0) {
            v16 = g_d7c0a0;
            v17 = g_d7c0a8;
        } else {
            v16 = (uint64_t)&g_95d113;
            v17 = 0x17;
        }
        uint64_t v18 = v1 - 0x160;
        *(uint128_t*)v18 = unknown_xmm15_8c0428;
        uint64_t v19 = runtime_convTstring(v16, v17, v16) /* arguments inferred */;
        *(uint64_t*)v18 = (uint64_t)&g_8e9340;
        *(uint64_t*)(v1 - 0x158) = v19;
        v15 = fmt_Fprintf(&g_a7e520, g_d8ff70, &g_970f83, 0x5c, v18, 1, 1) /* arguments inferred */;
    }
    uint64_t v20 = tx2_internal_config_actCodeForceOff(v15) /* arguments inferred */;
    if ((uint8_t)v20 != 0) {
        uint64_t v21 = v1 - 0xc0;
        *(uint128_t*)v21 = unknown_xmm15_8c0531;
        *(uint64_t*)v21 = (uint64_t)&g_8e9340;
        *(uint64_t*)(v1 - 0xb8) = (uint64_t)&g_a7cfb0;
        v20 = fmt_Fprintln(&g_a7e520, g_d8ff70, v21, 1, 1, (uint64_t)&g_a7cfb0) /* arguments inferred */;
    }
    uint64_t v22 = tx2_internal_config_AccountXMLPath(v20) /* arguments inferred */;
    uint64_t v23 = v1 - 0xd0;
    *(uint128_t*)v23 = unknown_xmm15_8c0585;
    uint64_t v24 = runtime_convTstring(v22) /* arguments inferred */;
    *(uint64_t*)v23 = (uint64_t)&g_8e9340;
    *(uint64_t*)(v1 - 0xc8) = v24;
    fmt_Fprintf(&g_a7e520, g_d8ff70, &g_953023, 0x10, v23, 1, 1) /* arguments inferred */;
    uint64_t v25 = v1 - 0x198;
    uint64_t v26 = g_d399b8;
    *(uint64_t*)v25 = g_d399b0;
    uint64_t v27 = v1 - 0x1a0;
    *(uint64_t*)v27 = g_d399c0;
    uint64_t v28 = v1 - 0x40;
    *(uint128_t*)v28 = unknown_xmm15_8c05da;
    uint64_t v29 = v1 - 0x30;
    *(uint128_t*)v29 = unknown_xmm15_8c05da;
    uint64_t v30 = v1 - 0x20;
    *(uint128_t*)v30 = unknown_xmm15_8c05da;
    uint64_t v31 = runtime_convT64(v26) /* arguments inferred */;
    *(uint64_t*)v28 = (uint64_t)&g_8e8a80;
    *(uint64_t*)(v1 - 0x38) = v31;
    uint64_t v32 = runtime_convT64(*(uint64_t*)v25) /* arguments inferred */;
    *(uint64_t*)v29 = (uint64_t)&g_8e8a80;
    *(uint64_t*)(v1 - 0x28) = v32;
    uint64_t v33 = runtime_convT64(*(uint64_t*)v27) /* arguments inferred */;
    *(uint64_t*)v30 = (uint64_t)&g_8e8a80;
    *(uint64_t*)(v1 - 0x18) = v33;
    fmt_Fprintf(&g_a7e520, g_d8ff70, &g_96c422, 0x33, v28, 3, 3) /* arguments inferred */;
    uint64_t v34 = v1 - 0xe0;
    *(uint128_t*)v34 = unknown_xmm15_8c06a7;
    uint64_t v35 = runtime_convTstring(g_d91550, g_d91558) /* arguments inferred */;
    *(uint64_t*)v34 = (uint64_t)&g_8e9340;
    *(uint64_t*)(v1 - 0xd8) = v35;
    fmt_Fprintf(&g_a7e520, g_d8ff70, &g_9544c9, 0x11, v34, 1, 1) /* arguments inferred */;
    uint64_t v36 = v1 - 0xa0;
    *(uint128_t*)v36 = unknown_xmm15_8c070a;
    uint64_t v37 = v1 - 0x90;
    *(uint128_t*)v37 = unknown_xmm15_8c070a;
    uint64_t v38 = v1 - 0x80;
    *(uint128_t*)v38 = unknown_xmm15_8c070a;
    uint64_t v39 = g_d91648;
    *(uint64_t*)v36 = g_d91640;
    *(uint64_t*)(v1 - 0x98) = v39;
    *(uint64_t*)v37 = (uint64_t)&g_949560;
    *(uint64_t*)(v1 - 0x88) = 3;
    *(uint64_t*)v38 = (uint64_t)&g_94dab5;
    *(uint64_t*)(v1 - 0x78) = 0xb;
    uint64_t v40 = path_filepath_Join(v36, 3, 3) /* arguments inferred */;
    uint64_t v41 = v1 - 0xf0;
    *(uint128_t*)v41 = unknown_xmm15_8c078e;
    uint64_t v42 = runtime_convTstring(v40) /* arguments inferred */;
    *(uint64_t*)v41 = (uint64_t)&g_8e9340;
    *(uint64_t*)(v1 - 0xe8) = v42;
    uint64_t v43 = fmt_Fprintf(&g_a7e520, g_d8ff70, &g_9544eb, 0x11, v41, 1, 1) /* arguments inferred */;
    if (g_de82ff == 0) {
        uint64_t v44 = tx2_internal_config_AccountXMLPath(v43) /* arguments inferred */;
        uint64_t v45 = v1 - 0x110;
        *(uint128_t*)v45 = unknown_xmm15_8c0851;
        uint64_t v46 = runtime_convTstring(v44) /* arguments inferred */;
        *(uint64_t*)v45 = (uint64_t)&g_8e9340;
        *(uint64_t*)(v1 - 0x108) = v46;
        v47 = fmt_Fprintf(&g_a7e520, g_d8ff70, &g_96f487, 0x44, v45, 1, 1) /* arguments inferred */;
    } else {
        uint64_t v48 = main_gmAddrText(v43) /* arguments inferred */;
        uint64_t v49 = v1 - 0x100;
        *(uint128_t*)v49 = unknown_xmm15_8c07f5;
        uint64_t v50 = runtime_convTstring(v48) /* arguments inferred */;
        *(uint64_t*)v49 = (uint64_t)&g_8e9340;
        *(uint64_t*)(v1 - 0xf8) = v50;
        v47 = fmt_Fprintf(&g_a7e520, g_d8ff70, &g_9702d6, 0x4d, v49, 1, 1) /* arguments inferred */;
    }
    uint64_t v51 = main_openDB(v47) /* arguments inferred */;
    uint64_t v52 = v1 - 0x120;
    *(uint128_t*)v52 = unknown_xmm15_8c08ac;
    *(uint64_t*)v52 = (uint64_t)main_cmdStatus_func1 /* 0x8c0b80 */;
    *(uint64_t*)(v1 - 0x118) = v51;
    *(uint64_t*)v5 = v52;
    *(uint8_t*)v6 = 1;
    uint64_t v53 = *(uint64_t*)(v51 + 0x10);
    uint64_t v54 = v1 - 0x170;
    *(uint64_t*)v54 = v53;
    uint64_t v57;
    uint64_t v56;
    uint64_t v55 = tx2_internal_store___Db__CountActCodes(v53, 1, v52, &rbx=v57, &rcx=v56) /* arguments inferred */;
    uint64_t v58 = v1 - 0x190;
    *(uint64_t*)v58 = v55;
    bool v59 = v57 == 0;
    if (!v59) {
        uint64_t v60 = v1 - 0x140;
        *(uint128_t*)v60 = unknown_xmm15_8c08f5;
        if (!v59) v57 = *(uint64_t*)(v57 + 8);
        *(uint64_t*)v60 = v57;
        *(uint64_t*)(v1 - 0x138) = v56;
        uint64_t v62;
        uint64_t v61;
        uint64_t v63;
        uint64_t v64;
        uint64_t v65;
        uint64_t v66;
        fmt_Fprintf(&g_a7e520, g_d8ff60, &g_95f55b, 0x19, v60, 1, 1, &rbx=v62, &rcx=v61, &rdi=v63, &rsi=v64, &r8=v65, &r9=v66) /* arguments inferred */;
        tx2_internal_console_Exit(1, /*?*/ v62, /*?*/ v61, /*?*/ v63, /*?*/ v64, /*?*/ v65, /*?*/ v66) /* arguments inferred */;
    }
    uint64_t v69;
    uint64_t v68;
    uint64_t v67 = tx2_internal_store___Db__CountActCodes(*(uint64_t*)v54, 0, &rbx=v69, &rcx=v68) /* arguments inferred */;
    uint64_t v70 = v1 - 0x180;
    *(uint64_t*)v70 = v67;
    bool v71 = v69 == 0;
    if (!v71) {
        uint64_t v72 = v1 - 0x140;
        *(uint128_t*)v72 = unknown_xmm15_8c0965;
        if (!v71) v69 = *(uint64_t*)(v69 + 8);
        *(uint64_t*)v72 = v69;
        *(uint64_t*)(v1 - 0x138) = v68;
        uint64_t v74;
        uint64_t v73;
        uint64_t v75;
        uint64_t v76;
        uint64_t v77;
        uint64_t v78;
        fmt_Fprintf(&g_a7e520, g_d8ff60, &g_95f55b, 0x19, v72, 1, 1, &rbx=v74, &rcx=v73, &rdi=v75, &rsi=v76, &r8=v77, &r9=v78) /* arguments inferred */;
        tx2_internal_console_Exit(1, /*?*/ v74, /*?*/ v73, /*?*/ v75, /*?*/ v76, /*?*/ v77, /*?*/ v78) /* arguments inferred */;
    }
    uint64_t v80;
    uint64_t v79 = tx2_internal_store___Db__ActCodeBatchAt(*(uint64_t*)v54, &rbx=v80) /* arguments inferred */;
    *(uint64_t*)v4 = v79;
    uint64_t v81 = v1 - 0x188;
    *(uint64_t*)v81 = v80;
    uint64_t v82;
    strings_TrimSpace(v79, &rbx=v82) /* arguments inferred */;
    if (v82 != 0) {
        v83 = *(uint64_t*)v81;
        v84 = *(uint64_t*)v4;
    } else {
        v83 = 3;
        v84 = (uint64_t)&g_94961d;
    }
    uint64_t v85 = v1 - 0x1a8;
    *(uint64_t*)v85 = v83;
    uint64_t v86 = v1 - 0x178;
    *(uint64_t*)v86 = v84;
    uint64_t v87 = v1 - 0x70;
    *(uint128_t*)v87 = unknown_xmm15_8c09e6;
    uint64_t v88 = v1 - 0x60;
    *(uint128_t*)v88 = unknown_xmm15_8c09e6;
    uint64_t v89 = v1 - 0x50;
    *(uint128_t*)v89 = unknown_xmm15_8c09e6;
    uint64_t v90 = runtime_convT64(*(uint64_t*)v58) /* arguments inferred */;
    *(uint64_t*)v87 = (uint64_t)&g_8e8a80;
    *(uint64_t*)(v1 - 0x68) = v90;
    uint64_t v91 = runtime_convT64(*(uint64_t*)v70) /* arguments inferred */;
    *(uint64_t*)v88 = (uint64_t)&g_8e8a80;
    *(uint64_t*)(v1 - 0x58) = v91;
    uint64_t v92 = runtime_convTstring(*(uint64_t*)v86, *(uint64_t*)v85, (uint64_t)&g_8e8a80) /* arguments inferred */;
    *(uint64_t*)v89 = (uint64_t)&g_8e9340;
    *(uint64_t*)(v1 - 0x48) = v92;
    uint64_t v93;
    fmt_Fprintf(&g_a7e520, g_d8ff70, &g_96b020, 0x2f, v87, 3, 3, &r9=v93) /* arguments inferred */;
    if (*(uint8_t*)v8 != 0 && *(uint64_t*)v58 == 0) {
        uint64_t v94 = v1 - 0x130;
        *(uint128_t*)v94 = unknown_xmm15_8c0ac7;
        *(uint64_t*)v94 = 0x8e9340;
        *(uint64_t*)(v1 - 0x128) = 0xa7cfc0;
        fmt_Fprintln(0xa7e520, g_d8ff70, v94, 1, 1, *(uint64_t*)v58, /*?*/ v93) /* arguments inferred */;
    }
    *(uint8_t*)v6 = 0;
    uint64_t v95 = *(uint64_t*)(*(uint64_t*)v5);
    ((uint64_t (*)())v95)(v95) /* arguments inferred */;
}
