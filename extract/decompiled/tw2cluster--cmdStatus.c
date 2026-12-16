struct s_5241e0_1 {
    uint8_t pad_0[0x18];
    uint64_t field_18;
    uint64_t field_20;
};
struct s_5241e0_2 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
    uint8_t pad_18[0x28];
    uint64_t field_40;
    uint64_t field_48;
};
struct s_5241e0_3 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
};
struct s_5241e0_4 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
};
struct s_5241e0_5 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
};
// assumes: go_internal_amd64 at 25 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main_cmdStatus(uint64_t rax) {
    extern uint64_t g_66b1a0;
    uint8_t v44;
    uint64_t v6, v33, v35;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint128_t v5 = xmm15;
    while (true) {
        v6 = v1 - 0x178;
        if (v6 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_524804 + 8);
        v1 = unknown_rsp_524804;
        v2 = unknown_r14_524804;
        v3 = unknown_rbp_524804;
        v5 = unknown_xmm15_524804;
    }
    uint64_t v7 = v1 - 8;
    *(uint64_t*)v7 = v3;
    uint64_t v8 = v1 + 8;
    *(uint64_t*)v8 = v4;
    *(uint128_t*)v6 = v5;
    uint64_t v9 = *(uint64_t*)(v4 + 8);
    uint64_t v10 = runtime_convTstring(v9, *(uint64_t*)(v4 + 0x10), v9) /* arguments inferred */;
    *(uint64_t*)v6 = (uint64_t)&g_53b540;
    *(uint64_t*)(v1 - 0x170) = v10;
    fmt_Fprintf(&g_59d468, g_66b1a0, &g_5667f3, 0x12, v6, 1, 1) /* arguments inferred */;
    uint64_t v11 = v1 - 0x188;
    *(uint128_t*)v11 = unknown_xmm15_52426c;
    struct s_5241e0_1 *v12 = (struct s_5241e0_1 *)*(uint64_t*)v8;
    uint64_t v13 = runtime_convTstring(v12->field_18, v12->field_20, v12) /* arguments inferred */;
    *(uint64_t*)v11 = (uint64_t)&g_53b540;
    *(uint64_t*)(v1 - 0x180) = v13;
    uint64_t v14 = fmt_Fprintf(&g_59d468, g_66b1a0, &g_566ec4, 0x13, v11, 1, 1) /* arguments inferred */;
    uint64_t v15 = v1 - 0x58;
    uint64_t v16 = v1 - 0x88;
    uint64_t v17 = v1 - 0x208;
    *(uint64_t*)v17 = v7;
    sub_462810(v14) /* arguments inferred */;
    uint64_t v18 = *(uint64_t*)v17;
    *(uint64_t*)v15 = (uint64_t)&g_53b540;
    *(uint64_t*)(v1 - 0x50) = (uint64_t)&g_59cae8;
    *(uint64_t*)(v1 - 0x48) = (uint64_t)&g_53b540;
    *(uint64_t*)(v1 - 0x40) = (uint64_t)&g_59caf8;
    *(uint64_t*)(v1 - 0x38) = (uint64_t)&g_53b540;
    *(uint64_t*)(v1 - 0x30) = (uint64_t)&g_59cb08;
    *(uint64_t*)(v1 - 0x28) = (uint64_t)&g_53b540;
    *(uint64_t*)(v1 - 0x20) = (uint64_t)&g_59cb18;
    *(uint64_t*)(v1 - 0x18) = (uint64_t)&g_53b540;
    *(uint64_t*)(v1 - 0x10) = (uint64_t)&g_59cb28;
    fmt_Fprintf(&g_59d468, g_66b1a0, &g_568cc3, 0x19, v15, 5, 5) /* arguments inferred */;
    struct s_5241e0_2 *v19 = (struct s_5241e0_2 *)*(uint64_t*)v8;
    uint64_t v20 = v19->field_48;
    uint64_t v21 = v1 - 0x198;
    *(uint64_t*)v21 = v20;
    uint64_t v22 = 0;
    uint64_t v23 = 0;
    while ((int64_t)v22 < (int64_t)v20) {
        uint64_t v24 = v19->field_40;
        uint64_t v25 = v19->field_48;
        if (v22 >= v25) {
            runtime_panicIndex(v22, v23, v25) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v26 = v1 - 0x190;
        *(uint64_t*)v26 = v24;
        uint64_t v27 = v1 - 0x1a8;
        *(uint64_t*)v27 = v22;
        uint64_t v28 = v1 - 0x1b0;
        *(uint64_t*)v28 = v23;
        uint64_t v29 = (v22 + v22 * 2) << 6;
        uint64_t v30 = v1 - 0x1a0;
        *(uint64_t*)v30 = v29;
        uint64_t v31 = v19->field_8;
        uint64_t *v32 = (uint64_t *)(v29 + v24);
        uint64_t v34;
        uint64_t v36;
        uint64_t v37;
        uint64_t v38;
        uint64_t v39;
        v33 = main_readPID(v31, v19->field_10, v32[1], v32[2], v24, v31, v32[1], &rbx=v35, &rcx=v34, &rdi=v36, &rsi=v37, &r8=v38, &r9=v39) /* arguments inferred */;
        uint64_t v40 = v1 - 0x1b8;
        *(uint64_t*)v40 = v33;
        uint8_t v41 = v35;
        if (v41 != 0) {
            uint64_t v42 = v1 - 0x1b9;
            *(uint8_t*)v42 = v41;
            uint32_t v43 = main_procAlive(v33, /*?*/ v35, /*?*/ v34, /*?*/ v36, /*?*/ v37, /*?*/ v38, /*?*/ v39) /* arguments inferred */;
            v35 = *(uint8_t*)v42;
            v44 = v43;
            v33 = *(uint64_t*)v40;
        } else {
            v44 = 0;
        }
        if (v44 != 0) {
            uint64_t v45 = v1 - 0xa8;
            *(uint64_t*)v17 = v18;
            sub_462810(v33) /* arguments inferred */;
            v18 = *(uint64_t*)v17;
            struct s_5241e0_5 *v46 = (struct s_5241e0_5 *)(*(uint64_t*)v30 + *(uint64_t*)v26);
            uint64_t v47 = runtime_convTstring(v46->field_8, v46->field_10, *(uint64_t*)v26) /* arguments inferred */;
            *(uint64_t*)v45 = (uint64_t)&g_53b540;
            *(uint64_t*)(v1 - 0xa0) = v47;
            *(uint64_t*)(v1 - 0x98) = (uint64_t)&g_53b540;
            *(uint64_t*)(v1 - 0x90) = (uint64_t)&g_59c9c8;
            uint64_t v48 = runtime_convT64(*(uint64_t*)v40) /* arguments inferred */;
            *(uint64_t*)v16 = (uint64_t)&g_53ae00;
            *(uint64_t*)(v1 - 0x80) = v48;
            *(uint64_t*)(v1 - 0x78) = (uint64_t)&g_53b540;
            *(uint64_t*)(v1 - 0x70) = (uint64_t)&g_59c9d8;
            *(uint64_t*)(v1 - 0x68) = (uint64_t)&g_53b540;
            *(uint64_t*)(v1 - 0x60) = (uint64_t)&g_59c9e8;
            fmt_Fprintf(&g_59d468, g_66b1a0, &g_568caa, 0x19, v45, 5, 5) /* arguments inferred */;
            v23 = *(uint64_t*)v28 + 1;
        } else if ((uint8_t)v35 == 0) {
            uint64_t v49 = v1 - 0x148;
            *(uint64_t*)v17 = v18;
            sub_462810(v33) /* arguments inferred */;
            v18 = *(uint64_t*)v17;
            struct s_5241e0_4 *v50 = (struct s_5241e0_4 *)(*(uint64_t*)v30 + *(uint64_t*)v26);
            uint64_t v51 = runtime_convTstring(v50->field_8, v50->field_10, *(uint64_t*)v26) /* arguments inferred */;
            *(uint64_t*)v49 = (uint64_t)&g_53b540;
            *(uint64_t*)(v1 - 0x140) = v51;
            *(uint64_t*)(v1 - 0x138) = (uint64_t)&g_53b540;
            *(uint64_t*)(v1 - 0x130) = (uint64_t)&g_59c9f8;
            *(uint64_t*)(v1 - 0x128) = (uint64_t)&g_53b540;
            *(uint64_t*)(v1 - 0x120) = (uint64_t)&g_59ca28;
            *(uint64_t*)(v1 - 0x118) = (uint64_t)&g_53b540;
            *(uint64_t*)(v1 - 0x110) = (uint64_t)&g_59ca28;
            *(uint64_t*)(v1 - 0x108) = (uint64_t)&g_53b540;
            *(uint64_t*)(v1 - 0x100) = (uint64_t)&g_59ca38;
            fmt_Fprintf(&g_59d468, g_66b1a0, &g_568cc3, 0x19, v49, 5, 5) /* arguments inferred */;
            v23 = *(uint64_t*)v28;
        } else {
            uint64_t v52 = v1 - 0xf8;
            *(uint64_t*)v17 = v18;
            sub_462810(v33) /* arguments inferred */;
            v18 = *(uint64_t*)v17;
            struct s_5241e0_3 *v53 = (struct s_5241e0_3 *)(*(uint64_t*)v30 + *(uint64_t*)v26);
            uint64_t v54 = runtime_convTstring(v53->field_8, v53->field_10, *(uint64_t*)v26) /* arguments inferred */;
            *(uint64_t*)v52 = (uint64_t)&g_53b540;
            *(uint64_t*)(v1 - 0xf0) = v54;
            *(uint64_t*)(v1 - 0xe8) = (uint64_t)&g_53b540;
            *(uint64_t*)(v1 - 0xe0) = (uint64_t)&g_59c9f8;
            uint64_t v55 = runtime_convT64(*(uint64_t*)v40) /* arguments inferred */;
            *(uint64_t*)(v1 - 0xd8) = (uint64_t)&g_53ae00;
            *(uint64_t*)(v1 - 0xd0) = v55;
            *(uint64_t*)(v1 - 0xc8) = (uint64_t)&g_53b540;
            *(uint64_t*)(v1 - 0xc0) = (uint64_t)&g_59ca08;
            *(uint64_t*)(v1 - 0xb8) = (uint64_t)&g_53b540;
            *(uint64_t*)(v1 - 0xb0) = (uint64_t)&g_59ca18;
            fmt_Fprintf(&g_59d468, g_66b1a0, &g_568caa, 0x19, v52, 5, 5) /* arguments inferred */;
            v23 = *(uint64_t*)v28;
        }
        v22 = *(uint64_t*)v27 + 1;
        v20 = *(uint64_t*)v21;
        v19 = (struct s_5241e0_2 *)*(uint64_t*)v8;
    }
    uint64_t v56 = v19->field_48;
    *(uint64_t*)v21 = v56;
    uint64_t v57 = v1 - 0x168;
    *(uint128_t*)v57 = unknown_xmm15_524398;
    uint64_t v58 = v1 - 0x158;
    *(uint128_t*)v58 = unknown_xmm15_524398;
    uint64_t v59 = runtime_convT64(v23, v23, v56) /* arguments inferred */;
    *(uint64_t*)v57 = (uint64_t)&g_53ae00;
    *(uint64_t*)(v1 - 0x160) = v59;
    uint64_t v60 = runtime_convT64(*(uint64_t*)v21) /* arguments inferred */;
    *(uint64_t*)v58 = (uint64_t)&g_53ae00;
    *(uint64_t*)(v1 - 0x150) = v60;
    fmt_Fprintf(&g_59d468, g_66b1a0, &g_56a277, 0x1d, v57, 2, 2) /* arguments inferred */;
    fmt_Fprintf(&g_59d468, g_66b1a0, &g_570755, 0x77, 0, 0, 0) /* arguments inferred */;
}
