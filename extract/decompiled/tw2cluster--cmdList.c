struct s_523c80_1 {
    uint8_t pad_0[0x18];
    uint64_t field_18;
    uint64_t field_20;
};
struct s_523c80_2 {
    uint8_t pad_0[0x30];
    uint64_t field_30;
    uint64_t field_38;
};
struct s_523c80_3 {
    uint8_t pad_0[0x40];
    uint64_t field_40;
    uint64_t field_48;
};
// assumes: go_internal_amd64 at 25 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main_cmdList(uint64_t rax) {
    extern uint64_t g_66b1a0;
    uint64_t v6, v29, v36, v37, v43, v44;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint128_t v5 = xmm15;
    while (true) {
        v6 = v1 - 0x188;
        if (v6 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_5241b4 + 8);
        v1 = unknown_rsp_5241b4;
        v2 = unknown_r14_5241b4;
        v3 = unknown_rbp_5241b4;
        v5 = unknown_xmm15_5241b4;
    }
    uint64_t v7 = v1 - 8;
    *(uint64_t*)v7 = v3;
    uint64_t v8 = v1 + 8;
    *(uint64_t*)v8 = v4;
    uint64_t v9 = v1 - 0x158;
    *(uint128_t*)v9 = v5;
    uint64_t v10 = *(uint64_t*)(v4 + 8);
    uint64_t v11 = runtime_convTstring(v10, *(uint64_t*)(v4 + 0x10), v10) /* arguments inferred */;
    *(uint64_t*)v9 = (uint64_t)&g_53b540;
    *(uint64_t*)(v1 - 0x150) = v11;
    fmt_Fprintf(&g_59d468, g_66b1a0, &g_5667f3, 0x12, v9, 1, 1) /* arguments inferred */;
    uint64_t v12 = v1 - 0x168;
    *(uint128_t*)v12 = unknown_xmm15_523d0c;
    struct s_523c80_1 *v13 = (struct s_523c80_1 *)*(uint64_t*)v8;
    uint64_t v14 = runtime_convTstring(v13->field_18, v13->field_20, v13) /* arguments inferred */;
    *(uint64_t*)v12 = (uint64_t)&g_53b540;
    *(uint64_t*)(v1 - 0x160) = v14;
    fmt_Fprintf(&g_59d468, g_66b1a0, &g_566805, 0x12, v12, 1, 1) /* arguments inferred */;
    uint64_t v15 = v1 - 0x178;
    *(uint128_t*)v15 = unknown_xmm15_523d71;
    struct s_523c80_2 *v16 = (struct s_523c80_2 *)*(uint64_t*)v8;
    uint64_t v17 = runtime_convTstring(v16->field_30, v16->field_38, v16) /* arguments inferred */;
    *(uint64_t*)v15 = (uint64_t)&g_53b540;
    *(uint64_t*)(v1 - 0x170) = v17;
    fmt_Fprintf(&g_59d468, g_66b1a0, &g_56632c, 0x11, v15, 1, 1) /* arguments inferred */;
    if (*(uint64_t*)(*(uint64_t*)v8 + 0x38) == 0) fmt_Fprintf(&g_59d468, g_66b1a0, &g_56e50d, 0x2f, 0, 0, 0) /* arguments inferred */;
    fmt_Fprintln(&g_59d468, g_66b1a0, 0, 0, 0) /* arguments inferred */;
    uint64_t v18 = *(uint64_t*)(*(uint64_t*)v8 + 0x48);
    *(uint128_t*)v6 = unknown_xmm15_523e28;
    uint64_t v19 = runtime_convT64(v18) /* arguments inferred */;
    *(uint64_t*)v6 = (uint64_t)&g_53ae00;
    *(uint64_t*)(v1 - 0x180) = v19;
    fmt_Fprintf(&g_59d468, g_66b1a0, &g_56de6d, 0x2d, v6, 1, 1) /* arguments inferred */;
    struct s_523c80_3 *v20 = (struct s_523c80_3 *)*(uint64_t*)v8;
    uint64_t v21 = v20->field_48;
    uint64_t v22 = v20->field_40;
    if (v21 == 0) return;
    uint64_t v23 = v1 - 0x1b0;
    *(uint64_t*)v23 = v21;
    uint64_t v24 = 0;
    while (true) {
        uint64_t v25 = v1 - 0x1b8;
        *(uint64_t*)v25 = v24;
        uint64_t v26 = v1 - 0x190;
        *(uint64_t*)v26 = v22;
        uint64_t v27 = v1 - 0xc8;
        uint64_t v28 = v1 - 0x218;
        *(uint64_t*)v28 = v7;
        v29 = sub_462b18(v24) /* arguments inferred */;
        uint64_t v30 = *(uint64_t*)v28;
        uint64_t v31 = v1 - 0xa0;
        if (*(uint32_t*)v31 != 0) {
            uint64_t v32 = v1 - 0x148;
            *(uint128_t*)v32 = unknown_xmm15_523ef2;
            uint64_t v33 = v1 - 0x138;
            *(uint128_t*)v33 = unknown_xmm15_523ef2;
            uint64_t v34 = runtime_convT32(*(uint32_t*)v31) /* arguments inferred */;
            *(uint64_t*)v32 = (uint64_t)&g_53b640;
            *(uint64_t*)(v1 - 0x140) = v34;
            uint64_t v35 = runtime_convTstring(*(uint64_t*)(v1 - 0x98), *(uint64_t*)(v1 - 0x90), (uint64_t)&g_53b640) /* arguments inferred */;
            *(uint64_t*)v33 = (uint64_t)&g_53b540;
            *(uint64_t*)(v1 - 0x130) = v35;
            v36 = fmt_Sprintf(&g_56424d, 0xa, v32, 2, 2, &rbx=v37) /* arguments inferred */;
            v21 = *(uint64_t*)v23;
            v29 = *(uint64_t*)v25;
        } else {
            v36 = 0;
            v37 = 0;
        }
        uint64_t v38 = v1 - 0x1c0;
        *(uint64_t*)v38 = v37;
        uint64_t v39 = v1 - 0x198;
        *(uint64_t*)v39 = v36;
        uint64_t v40 = *(uint64_t*)(v1 - 0x30);
        uint64_t v41 = *(uint64_t*)(v1 - 0x38);
        uint64_t v42 = *(uint64_t*)(v1 - 0x28);
        if (v40 != 0) {
            v29 = strings_Join(v41, v40, v42, &g_563059, 3, v21, v40, v41, v42, &rbx=v43) /* arguments inferred */;
            v44 = v29;
        } else {
            v44 = (uint64_t)&g_562f6f;
            v43 = 1;
        }
        uint64_t v45 = v1 - 0x1d0;
        *(uint64_t*)v45 = v43;
        uint64_t v46 = v1 - 0x1a8;
        *(uint64_t*)v46 = v44;
        uint64_t v47 = *(uint64_t*)(v1 - 0x10);
        uint64_t v48 = v1 - 0x1c8;
        *(uint64_t*)v48 = v47;
        uint64_t v49 = v1 - 0x1a0;
        *(uint64_t*)v49 = *(uint64_t*)(v1 - 0x18);
        uint64_t v50 = v1 - 0x128;
        *(uint64_t*)v28 = v30;
        sub_46280b(v29) /* arguments inferred */;
        v7 = *(uint64_t*)v28;
        uint64_t v51 = *(uint64_t*)v27 + 1;
        uint64_t v52 = runtime_convT64(v51, v51, v47) /* arguments inferred */;
        *(uint64_t*)v50 = (uint64_t)&g_53ae00;
        *(uint64_t*)(v1 - 0x120) = v52;
        uint64_t v53 = runtime_convTstring(*(uint64_t*)(v1 - 0xc0), *(uint64_t*)(v1 - 0xb8), (uint64_t)&g_53ae00) /* arguments inferred */;
        *(uint64_t*)(v1 - 0x118) = (uint64_t)&g_53b540;
        *(uint64_t*)(v1 - 0x110) = v53;
        uint64_t v54 = runtime_convTstring(*(uint64_t*)(v1 - 0xb0), *(uint64_t*)(v1 - 0xa8), (uint64_t)&g_53b540) /* arguments inferred */;
        *(uint64_t*)(v1 - 0x108) = (uint64_t)&g_53b540;
        *(uint64_t*)(v1 - 0x100) = v54;
        uint64_t v55 = runtime_concatstring2(0, *(uint64_t*)(v1 - 0x88), *(uint64_t*)(v1 - 0x80), *(uint64_t*)v39, *(uint64_t*)v38) /* arguments inferred */;
        uint64_t v56 = runtime_convTstring(v55) /* arguments inferred */;
        *(uint64_t*)(v1 - 0xf8) = (uint64_t)&g_53b540;
        *(uint64_t*)(v1 - 0xf0) = v56;
        uint64_t v57 = runtime_convTstring(*(uint64_t*)v46, *(uint64_t*)v45, (uint64_t)&g_53b540) /* arguments inferred */;
        *(uint64_t*)(v1 - 0xe8) = (uint64_t)&g_53b540;
        *(uint64_t*)(v1 - 0xe0) = v57;
        bool v58 = *(uint64_t*)v48 == 0;
        uint64_t v59 = runtime_convTstring((v58 ? (uint64_t)&g_56a6e2 : *(uint64_t*)v49), (v58 ? 0x1d : *(uint64_t*)v48), (uint64_t)&g_53b540) /* arguments inferred */;
        *(uint64_t*)(v1 - 0xd8) = (uint64_t)&g_53b540;
        *(uint64_t*)(v1 - 0xd0) = v59;
        fmt_Fprintf(&g_59d468, g_66b1a0, &g_56e0b6, 0x2e, v50, 6, 6) /* arguments inferred */;
        v24 = *(uint64_t*)v25 + 1;
        v21 = *(uint64_t*)v23;
        if ((int64_t)v21 <= (int64_t)v24) return;
        v22 = *(uint64_t*)v26 + 0xc0;
    }
}
