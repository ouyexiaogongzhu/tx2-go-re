struct s_524dc0_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_524dc0_2 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 28 calls with inferred arguments; the return value is not shown: every call in the image (2 sites) overwrites the result registers before reading them
void main_cmdStop(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint64_t g_664f30, g_65c730, g_65c738;
    uint8_t v43;
    uint64_t v7, v23, v33, v35, v36, v42;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rcx;
    uint64_t v6 = rbx;
    while (true) {
        v7 = v1 - 0xe0;
        if (v7 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v6;
        *(uint64_t*)(v1 + 0x18) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_525360 + 8);
        v6 = *(uint64_t*)(unknown_rsp_525360 + 0x10);
        v5 = *(uint64_t*)(unknown_rsp_525360 + 0x18);
        v1 = unknown_rsp_525360;
        v2 = unknown_r14_525360;
        v3 = unknown_rbp_525360;
    }
    uint64_t v8 = v1 - 8;
    *(uint64_t*)v8 = v3;
    uint64_t v9 = v1 + 8;
    *(uint64_t*)v9 = v4;
    uint64_t v10 = v1 + 0x18;
    *(uint64_t*)v10 = v5;
    uint64_t v11 = v1 + 0x10;
    *(uint64_t*)v11 = v6;
    uint64_t v12 = *(uint64_t*)(v4 + 0x18);
    uint64_t v15;
    uint64_t v14;
    uint64_t v13 = main_sendShutdown(*(uint64_t*)(v4 + 0x10), v12, &g_560ca4, 0xe, v12, &rbx=v15, &rcx=v14) /* arguments inferred */;
    if (v15 != 0) {
        uint64_t v16 = v1 - 0xd8;
        *(uint128_t*)v16 = unknown_xmm15_524e20;
        if (v15 != 0) v15 = *(uint64_t*)(v15 + 8);
        *(uint64_t*)v16 = v15;
        *(uint64_t*)(v1 - 0xd0) = v14;
        fmt_Fprintf(&g_597538, g_664f30, &g_56cc21, 0x3b, v16, 1, 1) /* arguments inferred */;
    } else if ((int64_t)v13 > 0) {
        uint64_t v17 = v1 - 0xa8;
        *(uint128_t*)v17 = unknown_xmm15_524e20;
        uint64_t v18 = v1 - 0x98;
        *(uint128_t*)v18 = unknown_xmm15_524e20;
        uint64_t v19 = runtime_convT64(v13) /* arguments inferred */;
        *(uint64_t*)v17 = (uint64_t)&g_536b20;
        *(uint64_t*)(v1 - 0xa0) = v19;
        uint64_t v20 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v9 + 0x40)) /* arguments inferred */;
        *(uint64_t*)v18 = (uint64_t)&g_536b20;
        *(uint64_t*)(v1 - 0x90) = v20;
        uint64_t v21 = fmt_Fprintf(&g_597538, g_664f30, &g_56d40a, 0x49, v17, 2, 2) /* arguments inferred */;
        uint64_t v22 = time_Now(v21) /* arguments inferred */;
        uint64_t v25;
        uint64_t v24;
        v23 = time_Time_Add(v22, &rbx=v25, &rcx=v24) /* arguments inferred */;
        *(uint64_t*)(v1 - 0x100) = v23;
        *(uint64_t*)(v1 - 0x108) = v25;
        *(uint64_t*)(v1 - 0xf0) = v24;
        while (true) {
            uint64_t v26 = time_Now(v23) /* arguments inferred */;
            if ((uint8_t)time_Time_Before(v26) /* arguments inferred */ == 0) break;
            uint64_t v29;
            uint64_t v28;
            uint64_t v27 = main_aliveCount(*(uint64_t*)v9, *(uint64_t*)v11, *(uint64_t*)v10, &rbx=v29, &rcx=v28) /* arguments inferred */;
            if (v27 == 0) break;
            v23 = time_Sleep(0x8f0d180, /*?*/ v29, /*?*/ v28) /* arguments inferred */;
        }
    }
    uint64_t *v30 = *(uint64_t **)v9;
    uint64_t v31 = v30[5];
    uint64_t v32 = v30[4];
    if (v31 == 0) {
        v33 = 0;
    } else {
        uint64_t v34 = v1 - 0x110;
        *(uint64_t*)v34 = v31;
        v35 = *(uint64_t*)v10;
        v36 = 0;
        v33 = 0;
        while (true) {
            uint64_t v37 = v1 - 0x118;
            *(uint64_t*)v37 = v36;
            uint64_t v38 = v1 - 0xf8;
            *(uint64_t*)v38 = v32;
            uint64_t v39 = v1 - 0x120;
            *(uint64_t*)v39 = v33;
            uint64_t v40 = v1 - 0x58;
            uint64_t v41 = v1 - 0x170;
            *(uint64_t*)v41 = v8;
            v42 = sub_46239a(v36) /* arguments inferred */;
            v8 = *(uint64_t*)v41;
            if (v35 == 0) {
                v43 = 0;
            } else {
                uint64_t v44 = *(uint64_t*)(v1 - 0x50);
                if (v35 == v44) {
                    v43 = runtime_memequal(*(uint64_t*)v40, *(uint64_t*)v11, v44) /* arguments inferred */ ^ 1;
                    v33 = *(uint64_t*)v39;
                    v30 = *(uint64_t **)v9;
                    v31 = *(uint64_t*)v34;
                    v32 = *(uint64_t*)v38;
                    v35 = *(uint64_t*)v10;
                    v42 = *(uint64_t*)v37;
                } else {
                    v43 = 1;
                }
            }
            if (v43 == 0) {
                uint64_t v45 = v1 - 0x50;
                uint8_t v47;
                uint64_t v46 = main_readPID(*v30, v30[1], *(uint64_t*)v40, *(uint64_t*)v45, &rbx=v47) /* arguments inferred */;
                if (v47 != 0) {
                    uint64_t v48 = v1 - 0x128;
                    *(uint64_t*)v48 = v46;
                    if ((uint8_t)main_processAlive(v46) /* arguments inferred */ == 0) {
                        struct s_524dc0_2 *v49 = (struct s_524dc0_2 *)*(uint64_t*)v9;
                        main_clearPID(v49->field_0, v49->field_8, *(uint64_t*)v40, *(uint64_t*)v45) /* arguments inferred */;
                        uint64_t v50 = v1 - 0xc8;
                        *(uint128_t*)v50 = unknown_xmm15_525224;
                        uint64_t v51 = v1 - 0xb8;
                        *(uint128_t*)v51 = unknown_xmm15_525224;
                        uint64_t v52 = runtime_convTstring(*(uint64_t*)v40, *(uint64_t*)v45) /* arguments inferred */;
                        *(uint64_t*)v50 = (uint64_t)&g_537260;
                        *(uint64_t*)(v1 - 0xc0) = v52;
                        uint64_t v53 = runtime_convT64(*(uint64_t*)v48) /* arguments inferred */;
                        *(uint64_t*)v51 = (uint64_t)&g_536b20;
                        *(uint64_t*)(v1 - 0xb0) = v53;
                        fmt_Fprintf(&g_597538, g_664f30, &g_568736, 0x20, v50, 2, 2) /* arguments inferred */;
                        v42 = *(uint64_t*)v37;
                        v30 = *(uint64_t **)v9;
                        v31 = *(uint64_t*)v34;
                        v32 = *(uint64_t*)v38;
                        v35 = *(uint64_t*)v10;
                        v33 = *(uint64_t*)v39;
                    } else {
                        uint64_t v55;
                        uint64_t v54 = os_findProcess(*(uint64_t*)v48, &rbx=v55) /* arguments inferred */;
                        if (v55 == 0) os___Process__signal(v54, g_65c730, g_65c738) /* arguments inferred */;
                        struct s_524dc0_1 *v56 = (struct s_524dc0_1 *)*(uint64_t*)v9;
                        main_clearPID(v56->field_0, v56->field_8, *(uint64_t*)v40, *(uint64_t*)v45) /* arguments inferred */;
                        uint64_t v57 = v1 - 0x88;
                        *(uint128_t*)v57 = unknown_xmm15_52510c;
                        uint64_t v58 = v1 - 0x78;
                        *(uint128_t*)v58 = unknown_xmm15_52510c;
                        uint64_t v59 = v1 - 0x68;
                        *(uint128_t*)v59 = unknown_xmm15_52510c;
                        uint64_t v60 = runtime_convTstring(*(uint64_t*)v40, *(uint64_t*)v45) /* arguments inferred */;
                        *(uint64_t*)v57 = (uint64_t)&g_537260;
                        *(uint64_t*)(v1 - 0x80) = v60;
                        uint64_t v61 = runtime_convT64(*(uint64_t*)v48) /* arguments inferred */;
                        *(uint64_t*)v58 = (uint64_t)&g_536b20;
                        *(uint64_t*)(v1 - 0x70) = v61;
                        uint64_t v62 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v9 + 0x40)) /* arguments inferred */;
                        *(uint64_t*)v59 = (uint64_t)&g_536b20;
                        *(uint64_t*)(v1 - 0x60) = v62;
                        fmt_Fprintf(&g_597538, g_664f30, &g_56d163, 0x42, v57, 3, 3) /* arguments inferred */;
                        v33 = *(uint64_t*)v39 + 1;
                        v42 = *(uint64_t*)v37;
                        v30 = *(uint64_t **)v9;
                        v31 = *(uint64_t*)v34;
                        v32 = *(uint64_t*)v38;
                        v35 = *(uint64_t*)v10;
                    }
                } else {
                    v42 = *(uint64_t*)v37;
                    v30 = *(uint64_t **)v9;
                    v31 = *(uint64_t*)v34;
                    v32 = *(uint64_t*)v38;
                    v35 = *(uint64_t*)v10;
                    v33 = *(uint64_t*)v39;
                }
            }
            v36 = v42 + 1;
            if ((int64_t)v31 <= (int64_t)v36) break;
            v32 = v32 + 0x50;
        }
    }
    if (v33 == 0) {
        uint64_t v63 = v1 - 0xe8;
        *(uint128_t*)v63 = unknown_xmm15_524e20;
        *(uint64_t*)v63 = (uint64_t)&g_537260;
        *(uint64_t*)v7 = (uint64_t)&g_596be8;
        fmt_Fprintln(&g_597538, g_664f30, v63, 1, 1, v31, v32) /* arguments inferred */;
    }
}
