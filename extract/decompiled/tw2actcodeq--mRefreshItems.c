// assumes: go_internal_amd64 at 51 calls with inferred arguments; the return value is not shown: every call in the image (4 sites) overwrites the result registers before reading them
void main_mRefreshItems() {
    extern uint8_t g_bf6450;
    extern uint32_t g_bf68e8, g_bf69a0;
    extern uint64_t g_bf65f8, g_b9f958, g_bf6598, g_b960d0, g_b960d8, g_bf65f0, g_b960b0, g_b960b8, g_ba0a20, g_ba0a30, g_ba0a28, g_ba0a40, g_ba0a50, g_ba0a48, g_bf6580, g_bf65d8, g_bf6608, g_bf6588, g_bf65e0, g_bf65b0;
    uint64_t v16, v17, v18, v28, v30, v39, v40, v48, v73, v79, v80, v86, v87;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    while (v1 - 0x420 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_62bf65;
        v2 = unknown_r14_62bf65;
        v3 = unknown_rbp_62bf65;
    }
    uint64_t v4 = v1 - 0x4a0;
    uint64_t v5 = v1 - 8;
    *(uint64_t*)v5 = v3;
    uint64_t v6 = main_getText(g_bf65f8) /* arguments inferred */;
    uint64_t v8;
    uint64_t v7 = strings_TrimSpace(v6, &rbx=v8) /* arguments inferred */;
    uint64_t v9 = v1 - 0x368;
    *(uint64_t*)v9 = v7;
    uint64_t v10 = v1 - 0x3b8;
    *(uint64_t*)v10 = v8;
    uint64_t v12;
    uint64_t v11 = strings_ToLower(v7, &rbx=v12) /* arguments inferred */;
    uint64_t v13 = v1 - 0x370;
    *(uint64_t*)v13 = v11;
    uint64_t v14 = v1 - 0x3c0;
    *(uint64_t*)v14 = v12;
    uint32_t v15 = g_bf68e8;
    if (v15 == 0) {
        sync___Once__doSlow(&g_bf68e8, &g_6c72d0, v15) /* arguments inferred */;
        v11 = *(uint64_t*)v13;
    }
    v16 = (g_b9f958 == 0) ? 0 : *(uint64_t*)(g_b9f958);
    if (v16 == 0) {
        main_setText(g_bf65b0, 0x69f8e8, 0x1b) /* arguments inferred */;
        return;
    }
    v17 = ((int64_t)g_bf6598 < 0 || (int64_t)g_b960d8 <= (int64_t)g_bf6598) ? 0 : *(uint64_t*)(g_b960d0 + g_bf6598 * 8);
    *(uint64_t*)(v1 - 0x3d0) = v17;
    v18 = ((int64_t)g_bf65f0 < 0 || (int64_t)g_b960b8 <= (int64_t)g_bf65f0) ? 0xffffffffffffffff : *(uint64_t*)(g_b960b0 + g_bf65f0 * 8);
    uint64_t v19 = v1 - 0x3c8;
    *(uint64_t*)v19 = v18;
    uint64_t v20 = tx2_internal_itemdata_Equipments(v11) /* arguments inferred */;
    *(uint64_t*)v4 = *(uint64_t*)v13;
    *(uint64_t*)(v1 - 0x498) = *(uint64_t*)v14;
    *(uint64_t*)(v1 - 0x490) = *(uint64_t*)v19;
    uint64_t v22;
    uint64_t v23;
    uint64_t v21 = main_filterEquip(v20, &rbx=v22, &rcx=v23) /* arguments inferred */;
    g_ba0a28 = v22;
    g_ba0a30 = v23;
    if (g_bf69a0 != 0) {
        runtime_gcWriteBarrier(v21) /* arguments inferred */;
    } else {
        g_ba0a20 = v21;
    }
    uint64_t v25;
    uint64_t v24 = tx2_internal_itemdata_Props(v21, &rbx=v25) /* arguments inferred */;
    uint64_t v26 = g_ba0a40;
    uint64_t v27 = g_ba0a50;
    if (v25 == 0) {
        v28 = 0;
    } else {
        uint64_t v29 = v1 - 0x390;
        *(uint64_t*)v29 = v25;
        v30 = 0;
        v28 = 0;
        while (true) {
            uint64_t v31 = v1 - 0x378;
            *(uint64_t*)v31 = v30;
            uint64_t v32 = v1 - 0x350;
            *(uint64_t*)v32 = v24;
            uint64_t v33 = v1 - 0x398;
            *(uint64_t*)v33 = v27;
            uint64_t v34 = v1 - 0x3a0;
            *(uint64_t*)v34 = v28;
            uint64_t v35 = v1 - 0x360;
            *(uint64_t*)v35 = v26;
            uint64_t v36 = v1 - 0x218;
            uint64_t v37 = v1 - 0x4b0;
            *(uint64_t*)v37 = v5;
            uint64_t v38 = sub_463746(v24) /* arguments inferred */;
            *(uint64_t*)v37 = *(uint64_t*)v37;
            sub_463746(v38) /* arguments inferred */;
            v5 = *(uint64_t*)v37;
            if ((uint8_t)main_matchKw(*(uint64_t*)v9, *(uint64_t*)v10, *(uint64_t*)v13, *(uint64_t*)v14) /* arguments inferred */ == 0) {
                v27 = *(uint64_t*)v33;
                v28 = *(uint64_t*)v34;
                v26 = *(uint64_t*)v35;
            } else {
                v39 = *(uint64_t*)v34;
                v28 = v39 + 1;
                v27 = *(uint64_t*)v33;
                if (v27 < v28) {
                    uint64_t v41;
                    v40 = runtime_growslice(&g_68d880, *(uint64_t*)v35, v39, v27, v28, &rbx=v41, &rcx=v27) /* arguments inferred */;
                    v28 = v41 + 1;
                    v39 = *(uint64_t*)v34;
                } else {
                    v40 = *(uint64_t*)v35;
                }
                uint64_t v42 = v40 + v39 * 0xb0;
                if (g_bf69a0 != 0) {
                    uint64_t v43 = v1 - 0x358;
                    *(uint64_t*)v43 = v40;
                    uint64_t v44 = v1 - 0x380;
                    *(uint64_t*)v44 = v28;
                    uint64_t v45 = v1 - 0x388;
                    *(uint64_t*)v45 = v27;
                    runtime_typedmemmove(&g_68d880, v42, v36) /* arguments inferred */;
                    v26 = *(uint64_t*)v43;
                    v27 = *(uint64_t*)v45;
                    v28 = *(uint64_t*)v44;
                } else {
                    *(uint64_t*)v37 = v5;
                    v26 = sub_463746(v40, v42) /* arguments inferred */;
                    v5 = *(uint64_t*)v37;
                }
            }
            v30 = *(uint64_t*)v31 + 1;
            if ((int64_t)*(uint64_t*)v29 <= (int64_t)v30) break;
            v24 = *(uint64_t*)v32 + 0xb0;
        }
    }
    g_ba0a48 = v28;
    g_ba0a50 = v27;
    if (g_bf69a0 != 0) {
        runtime_gcWriteBarrierCX(v28) /* arguments inferred */;
    } else {
        g_ba0a40 = v26;
    }
    main_lvFillBegin(g_bf6580) /* arguments inferred */;
    uint64_t v46 = g_ba0a20;
    if (g_ba0a28 != 0) {
        uint64_t v47 = v1 - 0x378;
        *(uint64_t*)v47 = g_ba0a28;
        v48 = 0;
        while (true) {
            uint64_t v49 = v1 - 0x3a8;
            *(uint64_t*)v49 = v48;
            uint64_t v50 = v1 - 0x340;
            *(uint64_t*)v50 = v46;
            uint64_t v51 = v1 - 0x4b0;
            *(uint64_t*)v51 = v5;
            sub_463746(v48) /* arguments inferred */;
            uint64_t v52 = v1 - 0x308;
            *(uint128_t*)v52 = unknown_xmm15_62bb8a;
            uint64_t v53 = *(uint64_t*)v51;
            uint64_t v54 = runtime_convT64(*(uint64_t*)(v1 - 0xb8)) /* arguments inferred */;
            *(uint64_t*)v52 = (uint64_t)&g_64d180;
            *(uint64_t*)(v1 - 0x300) = v54;
            uint64_t v56;
            uint64_t v55 = fmt_Sprint(v52, 1, 1, &rbx=v56) /* arguments inferred */;
            uint64_t v57 = v1 - 0x338;
            *(uint64_t*)v57 = v55;
            uint64_t v58 = v1 - 0x380;
            *(uint64_t*)v58 = v56;
            uint64_t v59 = v1 - 0x318;
            *(uint128_t*)v59 = unknown_xmm15_62bbd3;
            uint64_t v60 = runtime_convT64(*(uint64_t*)(v1 - 0x68)) /* arguments inferred */;
            *(uint64_t*)v59 = (uint64_t)&g_64d180;
            *(uint64_t*)(v1 - 0x310) = v60;
            uint64_t v62;
            uint64_t v61 = fmt_Sprint(v59, 1, 1, &rbx=v62) /* arguments inferred */;
            uint64_t v63 = v1 - 0x348;
            *(uint64_t*)v63 = v61;
            uint64_t v64 = v1 - 0x388;
            *(uint64_t*)v64 = v62;
            uint64_t v65 = v1 - 0x328;
            *(uint128_t*)v65 = unknown_xmm15_62bc2c;
            uint64_t v66 = runtime_convT64(*(uint64_t*)(v1 - 0x70)) /* arguments inferred */;
            *(uint64_t*)v65 = (uint64_t)&g_64d180;
            *(uint64_t*)(v1 - 0x320) = v66;
            uint64_t v67 = fmt_Sprint(v65, 1, 1) /* arguments inferred */;
            uint64_t v68 = v1 - 0x268;
            *(uint64_t*)v51 = v53;
            uint64_t v70;
            uint64_t v69 = sub_463430(v67, &rbx=v70) /* arguments inferred */;
            v5 = *(uint64_t*)v51;
            *(uint64_t*)v68 = *(uint64_t*)v57;
            *(uint64_t*)(v1 - 0x260) = *(uint64_t*)v58;
            *(uint64_t*)(v1 - 0x258) = *(uint64_t*)(v1 - 0xb0);
            *(uint64_t*)(v1 - 0x250) = *(uint64_t*)(v1 - 0xa8);
            *(uint64_t*)(v1 - 0x248) = *(uint64_t*)(v1 - 0x38);
            *(uint64_t*)(v1 - 0x240) = *(uint64_t*)(v1 - 0x30);
            *(uint64_t*)(v1 - 0x238) = *(uint64_t*)v63;
            *(uint64_t*)(v1 - 0x230) = *(uint64_t*)v64;
            *(uint64_t*)(v1 - 0x228) = v69;
            *(uint64_t*)(v1 - 0x220) = v70;
            main_lvInsertRow(g_bf6580, *(uint64_t*)v49, v68, 5, 5) /* arguments inferred */;
            v48 = *(uint64_t*)v49 + 1;
            if ((int64_t)*(uint64_t*)v47 <= (int64_t)v48) break;
            v46 = *(uint64_t*)v50 + 0xb0;
        }
    }
    main_lvFillEnd(g_bf6580) /* arguments inferred */;
    main_lvFillBegin(g_bf65d8) /* arguments inferred */;
    uint64_t v71 = g_ba0a40;
    if (g_ba0a48 != 0) {
        uint64_t v72 = v1 - 0x378;
        *(uint64_t*)v72 = g_ba0a48;
        v73 = 0;
        while (true) {
            uint64_t v74 = v1 - 0x3b0;
            *(uint64_t*)v74 = v73;
            uint64_t v75 = v1 - 0x330;
            *(uint64_t*)v75 = v71;
            uint64_t v76 = v1 - 0x4b0;
            *(uint64_t*)v76 = v5;
            sub_463746(v73) /* arguments inferred */;
            v5 = *(uint64_t*)v76;
            uint64_t v77 = v1 - 0x328;
            *(uint128_t*)v77 = unknown_xmm15_62b9aa;
            uint64_t v78 = runtime_convT64(*(uint64_t*)(v1 - 0x168)) /* arguments inferred */;
            *(uint64_t*)v77 = (uint64_t)&g_64d180;
            *(uint64_t*)(v1 - 0x320) = v78;
            v79 = fmt_Sprint(v77, 1, 1, &rbx=v80) /* arguments inferred */;
            uint64_t v81 = *(uint64_t*)(v1 - 0x108);
            if ((int64_t)v81 > 1) {
                uint64_t v82 = v1 - 0x338;
                *(uint64_t*)v82 = v79;
                uint64_t v83 = v1 - 0x380;
                *(uint64_t*)v83 = v80;
                uint64_t v84 = v1 - 0x318;
                *(uint128_t*)v84 = unknown_xmm15_62b9f3;
                uint64_t v85 = runtime_convT64(v81) /* arguments inferred */;
                *(uint64_t*)v84 = (uint64_t)&g_64d180;
                *(uint64_t*)(v1 - 0x310) = v85;
                v86 = fmt_Sprint(v84, 1, 1, &rbx=v87) /* arguments inferred */;
                v79 = *(uint64_t*)v82;
                v80 = *(uint64_t*)v83;
            } else {
                v87 = 3;
                v86 = (uint64_t)&g_696bfb;
            }
            uint64_t v88 = v1 - 0x2a8;
            *(uint128_t*)v88 = unknown_xmm15_62b9f3;
            uint64_t v89 = v1 - 0x298;
            *(uint128_t*)v89 = unknown_xmm15_62b9f3;
            uint64_t v90 = v1 - 0x288;
            *(uint128_t*)v90 = unknown_xmm15_62b9f3;
            uint64_t v91 = v1 - 0x278;
            *(uint128_t*)v91 = unknown_xmm15_62b9f3;
            *(uint64_t*)v88 = v79;
            *(uint64_t*)(v1 - 0x2a0) = v80;
            *(uint64_t*)v89 = *(uint64_t*)(v1 - 0x160);
            *(uint64_t*)(v1 - 0x290) = *(uint64_t*)(v1 - 0x158);
            uint64_t v92 = *(uint64_t*)(v1 - 0x140);
            uint64_t v93 = *(uint64_t*)(v1 - 0x148);
            *(uint64_t*)v90 = v93;
            *(uint64_t*)(v1 - 0x280) = v92;
            *(uint64_t*)v91 = v86;
            *(uint64_t*)(v1 - 0x270) = v87;
            main_lvInsertRow(g_bf65d8, *(uint64_t*)v74, v88, 4, 4, v92, v93) /* arguments inferred */;
            v73 = *(uint64_t*)v74 + 1;
            if ((int64_t)*(uint64_t*)v72 <= (int64_t)v73) break;
            v71 = *(uint64_t*)v75 + 0xb0;
        }
    }
    main_lvFillEnd(g_bf65d8) /* arguments inferred */;
    g_bf6608 = 0;
    g_bf6450 = 0;
    uint64_t v94 = v1 - 0x328;
    uint64_t v95 = g_ba0a28;
    *(uint128_t*)v94 = unknown_xmm15_62b6c6;
    uint64_t v96 = runtime_convT64(v95) /* arguments inferred */;
    *(uint64_t*)v94 = (uint64_t)&g_64d180;
    uint64_t v97 = v1 - 0x320;
    *(uint64_t*)v97 = v96;
    uint64_t v98 = fmt_Sprintf(0x699699, 0xd, v94, 1, 1) /* arguments inferred */;
    main_setText(g_bf6588, v98) /* arguments inferred */;
    uint64_t v99 = g_ba0a48;
    *(uint128_t*)v94 = unknown_xmm15_62b740;
    uint64_t v100 = runtime_convT64(v99) /* arguments inferred */;
    *(uint64_t*)v94 = 0x64d180;
    *(uint64_t*)v97 = v100;
    uint64_t v101 = fmt_Sprintf(0x6996b3, 0xd, v94, 1, 1) /* arguments inferred */;
    main_setText(g_bf65e0, v101) /* arguments inferred */;
    if (*(uint64_t*)v10 != 0) {
        uint64_t v102 = g_ba0a28;
        *(uint64_t*)(v1 - 0x378) = g_ba0a48;
        uint64_t v103 = v1 - 0x2f8;
        *(uint128_t*)v103 = unknown_xmm15_62b7a8;
        uint64_t v104 = v1 - 0x2e8;
        *(uint128_t*)v104 = unknown_xmm15_62b7a8;
        uint64_t v105 = runtime_convT64(v102) /* arguments inferred */;
        *(uint64_t*)v103 = 0x64d180;
        *(uint64_t*)(v1 - 0x2f0) = v105;
        uint64_t v106 = runtime_convT64(*(uint64_t*)(v1 - 0x378)) /* arguments inferred */;
        *(uint64_t*)v104 = 0x64d180;
        *(uint64_t*)(v1 - 0x2e0) = v106;
        uint64_t v107 = fmt_Sprintf(0x6a0f0d, 0x1e, v103, 2, 2) /* arguments inferred */;
        main_setText(g_bf65b0, v107) /* arguments inferred */;
    } else {
        uint64_t v108 = g_ba0a28;
        uint64_t v109 = v1 - 0x378;
        *(uint64_t*)v109 = v108;
        uint64_t v110 = g_ba0a48;
        uint64_t v111 = v1 - 0x380;
        *(uint64_t*)v111 = v110;
        uint64_t v112 = v1 - 0x2d8;
        *(uint128_t*)v112 = unknown_xmm15_62b7a8;
        uint64_t v113 = v1 - 0x2c8;
        *(uint128_t*)v113 = unknown_xmm15_62b7a8;
        uint64_t v114 = v1 - 0x2b8;
        *(uint128_t*)v114 = unknown_xmm15_62b7a8;
        uint64_t v115 = runtime_convT64(v108 + v110) /* arguments inferred */;
        *(uint64_t*)v112 = 0x64d180;
        *(uint64_t*)(v1 - 0x2d0) = v115;
        uint64_t v116 = runtime_convT64(*(uint64_t*)v109) /* arguments inferred */;
        *(uint64_t*)v113 = 0x64d180;
        *(uint64_t*)(v1 - 0x2c0) = v116;
        uint64_t v117 = runtime_convT64(*(uint64_t*)v111) /* arguments inferred */;
        *(uint64_t*)v114 = 0x64d180;
        *(uint64_t*)(v1 - 0x2b0) = v117;
        uint64_t v118 = fmt_Sprintf(0x6a4f40, 0x28, v112, 3, 3) /* arguments inferred */;
        main_setText(g_bf65b0, v118) /* arguments inferred */;
    }
}
