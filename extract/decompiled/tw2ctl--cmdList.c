struct s_526340_1 {
    uint8_t pad_0[0x10];
    uint64_t field_10;
    uint64_t field_18;
};
struct s_526340_2 {
    uint8_t pad_0[0x20];
    uint64_t field_20;
    uint64_t field_28;
    uint8_t pad_30[8];
    uint64_t field_38;
};
struct s_526340_3 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_526340_4 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 30 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main_cmdList(uint64_t rax) {
    extern uint32_t g_6bb370;
    extern uint64_t g_664f30;
    uint64_t v6, v22, v26, v34, v35, v49, v58, v60, v61, v62;
    int64_t v46;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint128_t v5 = xmm15;
    while (true) {
        v6 = v1 - 0x1c0;
        if (v6 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_526a00 + 8);
        v1 = unknown_rsp_526a00;
        v2 = unknown_r14_526a00;
        v3 = unknown_rbp_526a00;
        v5 = unknown_xmm15_526a00;
    }
    uint64_t v7 = v1 - 8;
    *(uint64_t*)v7 = v3;
    uint64_t v8 = v1 + 8;
    *(uint64_t*)v8 = v4;
    uint64_t v9 = v1 - 0x158;
    *(uint128_t*)v9 = v5;
    uint64_t v10 = *(uint64_t*)v4;
    uint64_t v11 = runtime_convTstring(v10, *(uint64_t*)(v4 + 8), v10) /* arguments inferred */;
    *(uint64_t*)v9 = (uint64_t)&g_537260;
    *(uint64_t*)(v1 - 0x150) = v11;
    fmt_Fprintf(&g_597538, g_664f30, &g_5615e9, 0xf, v9, 1, 1) /* arguments inferred */;
    uint64_t v12 = v1 - 0x168;
    *(uint128_t*)v12 = unknown_xmm15_5263cb;
    struct s_526340_1 *v13 = (struct s_526340_1 *)*(uint64_t*)v8;
    uint64_t v14 = runtime_convTstring(v13->field_10, v13->field_18, v13) /* arguments inferred */;
    *(uint64_t*)v12 = (uint64_t)&g_537260;
    *(uint64_t*)(v1 - 0x160) = v14;
    fmt_Fprintf(&g_597538, g_664f30, &g_562e54, 0x12, v12, 1, 1) /* arguments inferred */;
    uint64_t v15 = v1 - 0x178;
    uint64_t v16 = *(uint64_t*)(*(uint64_t*)v8 + 0x28);
    *(uint128_t*)v15 = unknown_xmm15_526430;
    uint64_t v17 = runtime_convT64(v16) /* arguments inferred */;
    *(uint64_t*)v15 = (uint64_t)&g_536b20;
    *(uint64_t*)(v1 - 0x170) = v17;
    fmt_Fprintf(&g_597538, g_664f30, &g_56a417, 0x26, v15, 1, 1) /* arguments inferred */;
    struct s_526340_2 *v18 = (struct s_526340_2 *)*(uint64_t*)v8;
    uint64_t v19 = v18->field_28;
    uint64_t v20 = v18->field_20;
    if (v19 != 0) {
        uint64_t v21 = v1 - 0x1c8;
        *(uint64_t*)v21 = v19;
        v22 = 0;
        while (true) {
            uint64_t v23 = v1 - 0x1a0;
            *(uint64_t*)v23 = v20;
            uint64_t v24 = v1 - 0x108;
            uint64_t v25 = v1 - 0x250;
            *(uint64_t*)v25 = v7;
            v26 = sub_46239a(v22) /* arguments inferred */;
            uint64_t v27 = *(uint64_t*)v25;
            uint64_t v28 = v1 - 0xcc;
            if (*(uint32_t*)v28 != 0) {
                uint64_t v29 = v1 - 0x1e0;
                *(uint64_t*)v29 = v26;
                uint64_t v30 = v1 - 0x128;
                *(uint128_t*)v30 = unknown_xmm15_5267ee;
                uint64_t v31 = v1 - 0x118;
                *(uint128_t*)v31 = unknown_xmm15_5267ee;
                uint64_t v32 = runtime_convT32(*(uint32_t*)v28) /* arguments inferred */;
                *(uint64_t*)v30 = (uint64_t)&g_537360;
                *(uint64_t*)(v1 - 0x120) = v32;
                uint64_t v33 = runtime_convTstring(*(uint64_t*)(v1 - 0xc8), *(uint64_t*)(v1 - 0xc0), (uint64_t)&g_537360) /* arguments inferred */;
                *(uint64_t*)v31 = (uint64_t)&g_537260;
                *(uint64_t*)(v1 - 0x110) = v33;
                v34 = fmt_Sprintf(&g_561607, 0xf, v30, 2, 2, &rbx=v35) /* arguments inferred */;
                v26 = *(uint64_t*)v29;
            } else {
                v35 = 0;
                v34 = 0;
            }
            uint64_t v36 = v1 - 0x1d8;
            *(uint64_t*)v36 = v35;
            uint64_t v37 = v1 - 0x1a8;
            *(uint64_t*)v37 = v34;
            uint64_t v38 = v1 - 0xb8;
            *(uint64_t*)v25 = v27;
            uint64_t v39 = sub_462030(v26) /* arguments inferred */;
            v7 = *(uint64_t*)v25;
            uint64_t v40 = v1 - 0x1d0;
            *(uint64_t*)v40 = v39 + 1;
            uint64_t v41 = runtime_convT64(v39 + 1) /* arguments inferred */;
            *(uint64_t*)v38 = (uint64_t)&g_536b20;
            *(uint64_t*)(v1 - 0xb0) = v41;
            uint64_t v42 = runtime_convTstring(*(uint64_t*)v24, *(uint64_t*)(v1 - 0x100), (uint64_t)&g_536b20) /* arguments inferred */;
            *(uint64_t*)(v1 - 0xa8) = (uint64_t)&g_537260;
            *(uint64_t*)(v1 - 0xa0) = v42;
            *(uint64_t*)(v1 - 0x98) = (uint64_t)&g_53b940;
            *(uint64_t*)(v1 - 0x90) = (uint64_t)*(uint8_t*)(v1 - 0xd0) * 8 + 0x655620;
            uint64_t v43 = runtime_convTstring(*(uint64_t*)(v1 - 0xf8), *(uint64_t*)(v1 - 0xf0), (uint64_t)&g_537260) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x88) = (uint64_t)&g_537260;
            *(uint64_t*)(v1 - 0x80) = v43;
            uint64_t v44 = runtime_convTstring(*(uint64_t*)v37, *(uint64_t*)v36, (uint64_t)&g_537260) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x78) = (uint64_t)&g_537260;
            *(uint64_t*)(v1 - 0x70) = v44;
            fmt_Fprintf(&g_597538, g_664f30, &g_564c51, 0x16, v38, 5, 5) /* arguments inferred */;
            if ((int64_t)*(uint64_t*)v21 <= (int64_t)*(uint64_t*)v40) break;
            v20 = *(uint64_t*)v23 + 0x50;
            v22 = *(uint64_t*)v40;
        }
        v18 = (struct s_526340_2 *)*(uint64_t*)v8;
    }
    uint64_t *v45 = v18->field_38;
    v46 = (v45 == 0) ? 0 : *v45;
    if (v46 <= 0) return;
    uint64_t v47 = v1 - 0x188;
    *(uint128_t*)v47 = unknown_xmm15_526491;
    *(uint64_t*)v47 = (uint64_t)&g_537260;
    *(uint64_t*)(v1 - 0x180) = (uint64_t)&g_596c08;
    fmt_Fprintln(&g_597538, g_664f30, v47, 1, 1, (uint64_t)&g_596c08) /* arguments inferred */;
    uint64_t *v48 = *(uint64_t **)(*(uint64_t*)v8 + 0x38);
    v49 = (v48 == 0) ? 0 : *v48;
    uint64_t v50 = v1 - 0x1f8;
    *(uint64_t*)v50 = v49;
    uint64_t v51 = runtime_makeslice(&g_537260, 0, v49) /* arguments inferred */;
    uint64_t v52 = v1 - 0x190;
    *(uint64_t*)v52 = v51;
    uint64_t v53 = v1 - 0x68;
    uint64_t v54 = *(uint64_t*)(*(uint64_t*)v8 + 0x38);
    *(uint64_t*)(v1 - 0x250) = v7;
    sub_46202b(v51, v54) /* arguments inferred */;
    runtime_mapiterinit(&g_53dd40) /* arguments inferred */;
    uint64_t v55 = *(uint64_t*)v50;
    uint64_t v56 = *(uint64_t*)v52;
    uint64_t v57 = 0;
    while (true) {
        v58 = v1 - 0x200;
        *(uint64_t*)v58 = v57;
        struct s_526340_3 *v59 = (struct s_526340_3 *)*(uint64_t*)v53;
        if (v59 == 0) break;
        v60 = v59->field_0;
        v61 = v59->field_8;
        v62 = v57 + 1;
        if (v55 < v62) {
            uint64_t v63 = v1 - 0x1e8;
            *(uint64_t*)v63 = v61;
            uint64_t v64 = v1 - 0x1b0;
            *(uint64_t*)v64 = v60;
            uint64_t v65;
            v56 = runtime_growslice(&g_537260, v56, v57, v55, v62, v61, v60, &rbx=v65, &rcx=v55) /* arguments inferred */;
            v62 = v65 + 1;
            v61 = *(uint64_t*)v63;
            v60 = *(uint64_t*)v64;
            v57 = *(uint64_t*)v58;
        }
        *(uint64_t*)v6 = v56;
        *(uint64_t*)v58 = v62;
        *(uint64_t*)v50 = v55;
        uint64_t v66 = v57 << 4;
        uint64_t *v67 = (uint64_t *)(v56 + v66);
        v67[1] = v61;
        if (g_6bb370 != 0) {
            runtime_gcWriteBarrierR9(v66) /* arguments inferred */;
        } else {
            *v67 = v60;
        }
        runtime_mapiternext(v53) /* arguments inferred */;
        v57 = *(uint64_t*)v58;
        v55 = *(uint64_t*)v50;
        v56 = *(uint64_t*)v6;
    }
    uint64_t v68 = v1 - 0x198;
    *(uint64_t*)v68 = v56;
    uint64_t v70;
    uint64_t v69 = runtime_convTslice(v56, v57, v55, &rcx=v70) /* arguments inferred */;
    sort_Sort(&g_5979e0, v69, /*?*/ v70) /* arguments inferred */;
    if (*(uint64_t*)v58 == 0) return;
    uint64_t v71 = *(uint64_t*)v68;
    uint64_t v72 = 0;
    while (true) {
        uint64_t v73 = v1 - 0x1c8;
        *(uint64_t*)v73 = v72;
        *(uint64_t*)v68 = v71;
        uint64_t v74 = *(uint64_t*)v71;
        uint64_t v75 = v1 - 0x1b8;
        *(uint64_t*)v75 = v74;
        uint64_t v76 = *(uint64_t*)(v71 + 8);
        uint64_t v77 = v1 - 0x1f0;
        *(uint64_t*)v77 = v76;
        uint64_t v78 = v1 - 0x148;
        *(uint128_t*)v78 = unknown_xmm15_5266a2;
        uint64_t v79 = v1 - 0x138;
        *(uint128_t*)v79 = unknown_xmm15_5266a2;
        uint64_t v80 = runtime_convTstring(v74, v76, v72) /* arguments inferred */;
        *(uint64_t*)v78 = (uint64_t)&g_537260;
        *(uint64_t*)(v1 - 0x140) = v80;
        struct s_526340_4 *v81 = (struct s_526340_4 *)runtime_mapaccess1_faststr(&g_53dd40, *(uint64_t*)(*(uint64_t*)v8 + 0x38), *(uint64_t*)v75, *(uint64_t*)v77) /* arguments inferred */;
        uint64_t v82 = runtime_convTstring(v81->field_0, v81->field_8, v81->field_0) /* arguments inferred */;
        *(uint64_t*)v79 = (uint64_t)&g_537260;
        *(uint64_t*)(v1 - 0x130) = v82;
        fmt_Fprintf(&g_597538, g_664f30, &g_55ea87, 8, v78, 2, 2) /* arguments inferred */;
        v72 = *(uint64_t*)v73 + 1;
        if ((int64_t)*(uint64_t*)v58 <= (int64_t)v72) break;
        v71 = *(uint64_t*)v68 + 0x10;
    }
}
