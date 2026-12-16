struct s_8bf2e0_1 {
    uint8_t pad_0[0xb0];
    uint64_t field_b0;
    uint64_t field_b8;
};
struct s_8bf2e0_2 {
    uint8_t pad_0[0xb0];
    uint64_t field_b0;
    uint64_t field_b8;
};
struct s_8bf2e0_3 {
    uint8_t pad_0[0x20];
    uint64_t field_20;
    uint64_t field_28;
};
struct s_8bf2e0_4 {
    uint8_t pad_0[0x20];
    uint64_t field_20;
    uint64_t field_28;
};
// assumes: go_internal_amd64 at 18 calls with inferred arguments; the return value is not shown: every call in the image (5 sites) overwrites the result registers before reading them
void main___adminAPI__audit(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8) {
    extern uint64_t g_d8ff70, g_d8ff60;
    uint64_t v10, v30, v31;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    uint64_t v6 = rsi;
    uint64_t v7 = r8;
    uint64_t v8 = rcx;
    uint64_t v9 = rdi;
    while (true) {
        v10 = v1 - 0x88;
        if (v10 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v8;
        *(uint64_t*)(v1 + 0x20) = v9;
        *(uint64_t*)(v1 + 0x28) = v6;
        *(uint64_t*)(v1 + 0x30) = v7;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_8bf68c + 8);
        v5 = *(uint64_t*)(unknown_rsp_8bf68c + 0x10);
        v8 = *(uint64_t*)(unknown_rsp_8bf68c + 0x18);
        v9 = *(uint64_t*)(unknown_rsp_8bf68c + 0x20);
        v6 = *(uint64_t*)(unknown_rsp_8bf68c + 0x28);
        v7 = *(uint64_t*)(unknown_rsp_8bf68c + 0x30);
        v1 = unknown_rsp_8bf68c;
        v2 = unknown_r14_8bf68c;
        v3 = unknown_rbp_8bf68c;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v11 = v1 + 8;
    *(uint64_t*)v11 = v4;
    uint64_t v12 = v1 + 0x10;
    *(uint64_t*)v12 = v5;
    uint64_t v13 = v1 + 0x28;
    *(uint64_t*)v13 = v6;
    uint64_t v14 = v1 + 0x30;
    *(uint64_t*)v14 = v7;
    uint64_t v15 = v1 + 0x18;
    *(uint64_t*)v15 = v8;
    uint64_t v16 = v1 + 0x20;
    *(uint64_t*)v16 = v9;
    uint64_t v17 = time_Now(v4, v5, v8, v9, v6, v7) /* arguments inferred */;
    uint64_t v19;
    uint64_t v18 = time_Time_Format(v17, &rbx=v19) /* arguments inferred */;
    uint64_t v20 = v1 - 0x80;
    *(uint64_t*)v20 = v18;
    uint64_t v21 = v1 - 0xb0;
    *(uint64_t*)v21 = v19;
    struct s_8bf2e0_1 *v22 = (struct s_8bf2e0_1 *)*(uint64_t*)v12;
    uint64_t v24;
    uint64_t v25;
    uint64_t v23 = net_SplitHostPort(v22->field_b0, v22->field_b8, v22, &rbx=v24, &rsi=v25) /* arguments inferred */;
    if (v25 != 0) {
        struct s_8bf2e0_2 *v26 = (struct s_8bf2e0_2 *)*(uint64_t*)v12;
        v23 = v26->field_b0;
        v24 = v26->field_b8;
    }
    uint64_t v27 = v1 - 0xc8;
    *(uint64_t*)v27 = v24;
    uint64_t v28 = v1 - 0xa0;
    *(uint64_t*)v28 = v23;
    uint64_t v29;
    strings_TrimSpace(*(uint64_t*)v13, *(uint64_t*)v14, &rbx=v29) /* arguments inferred */;
    if (v29 != 0) {
        v30 = *(uint64_t*)v14;
        v31 = *(uint64_t*)v13;
    } else {
        v30 = 3;
        v31 = (uint64_t)&g_94961d;
    }
    uint64_t v32 = v1 - 0xd0;
    *(uint64_t*)v32 = v30;
    uint64_t v33 = v1 - 0xa8;
    *(uint64_t*)v33 = v31;
    uint64_t v34 = v1 - 0x48;
    *(uint128_t*)v34 = unknown_xmm15_8bf3b5;
    uint64_t v35 = v1 - 0x38;
    *(uint128_t*)v35 = unknown_xmm15_8bf3b5;
    uint64_t v36 = v1 - 0x28;
    *(uint128_t*)v36 = unknown_xmm15_8bf3b5;
    uint64_t v37 = v1 - 0x18;
    *(uint128_t*)v37 = unknown_xmm15_8bf3b5;
    uint64_t v38 = runtime_convTstring(*(uint64_t*)v20, *(uint64_t*)v21, v31) /* arguments inferred */;
    *(uint64_t*)v34 = (uint64_t)&g_8e9340;
    *(uint64_t*)(v1 - 0x40) = v38;
    uint64_t v39 = runtime_convTstring(*(uint64_t*)v28, *(uint64_t*)v27, (uint64_t)&g_8e9340) /* arguments inferred */;
    *(uint64_t*)v35 = (uint64_t)&g_8e9340;
    *(uint64_t*)(v1 - 0x30) = v39;
    uint64_t v40 = runtime_convTstring(*(uint64_t*)v15, *(uint64_t*)v16, (uint64_t)&g_8e9340) /* arguments inferred */;
    *(uint64_t*)v36 = (uint64_t)&g_8e9340;
    *(uint64_t*)(v1 - 0x20) = v40;
    uint64_t v41 = runtime_convTstring(*(uint64_t*)v33, *(uint64_t*)v32, (uint64_t)&g_8e9340) /* arguments inferred */;
    *(uint64_t*)v37 = (uint64_t)&g_8e9340;
    *(uint64_t*)(v1 - 0x10) = v41;
    uint64_t v43;
    uint64_t v42 = fmt_Sprintf(&g_94e0ae, 0xc, v34, 4, 4, &rbx=v43) /* arguments inferred */;
    uint64_t v44 = v1 - 0x98;
    *(uint64_t*)v44 = v42;
    uint64_t v45 = v1 - 0xc0;
    *(uint64_t*)v45 = v43;
    uint64_t v46 = v1 - 0x78;
    *(uint128_t*)v46 = unknown_xmm15_8bf4ca;
    uint64_t v47 = runtime_concatstring2(0, &g_94d348, 0xa, v42) /* arguments inferred */;
    uint64_t v48 = runtime_convTstring(v47) /* arguments inferred */;
    *(uint64_t*)v46 = (uint64_t)&g_8e9340;
    *(uint64_t*)(v1 - 0x70) = v48;
    fmt_Fprint(&g_a7e520, g_d8ff70, v46, 1, 1) /* arguments inferred */;
    struct s_8bf2e0_3 *v49 = (struct s_8bf2e0_3 *)*(uint64_t*)v11;
    if (v49->field_28 == 0) return;
    uint64_t v51;
    uint64_t v52;
    uint64_t v50 = os_OpenFile(v49->field_20, v49->field_28, 0x441, 0x1a4, &rbx=v51, &rcx=v52) /* arguments inferred */;
    if (v51 == 0) {
        uint64_t v53 = v1 - 0x90;
        *(uint64_t*)v53 = v50;
        os___File__WriteString(v50, *(uint64_t*)v44, *(uint64_t*)v45) /* arguments inferred */;
        uint64_t *v54 = *(uint64_t **)v53;
        if (v54 != 0) os___file__close(*v54) /* arguments inferred */;
        return;
    }
    *(uint64_t*)v10 = v52;
    uint64_t v55 = v1 - 0xb8;
    *(uint64_t*)v55 = v51;
    uint64_t v56 = v1 - 0x68;
    *(uint128_t*)v56 = unknown_xmm15_8bf562;
    uint64_t v57 = v1 - 0x58;
    *(uint128_t*)v57 = unknown_xmm15_8bf562;
    struct s_8bf2e0_4 *v58 = (struct s_8bf2e0_4 *)*(uint64_t*)v11;
    uint64_t v59 = runtime_convTstring(v58->field_20, v58->field_28, v58) /* arguments inferred */;
    *(uint64_t*)v56 = (uint64_t)&g_8e9340;
    *(uint64_t*)(v1 - 0x60) = v59;
    uint64_t v60 = *(uint64_t*)v55;
    if (v60 != 0) v60 = *(uint64_t*)(v60 + 8);
    *(uint64_t*)v57 = v60;
    *(uint64_t*)(v1 - 0x50) = *(uint64_t*)v10;
    fmt_Fprintf(&g_a7e520, g_d8ff60, &g_9680aa, 0x27, v56, 2, 2) /* arguments inferred */;
}
