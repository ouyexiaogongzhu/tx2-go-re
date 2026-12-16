struct s_62d7e0_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
// assumes: go_internal_amd64 at 18 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main_mPickChar() {
    extern uint64_t g_bf6570, g_b9f1b0, g_ba09e0, g_ba09e8, g_bf65d0, g_bf65c0, g_bf6568, g_bf6618;
    uint64_t v4, v25, v26;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    while (true) {
        v4 = v1 - 0x80;
        if (v4 > *(uint64_t*)(v2 + 0x10)) break;
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_62daae;
        v2 = unknown_r14_62daae;
        v3 = unknown_rbp_62daae;
    }
    uint64_t v5 = v1 - 8;
    *(uint64_t*)v5 = v3;
    uint64_t v6 = v1 - 0xc8;
    *(uint64_t*)v6 = g_bf6570;
    struct s_62d7e0_1 *v7 = (struct s_62d7e0_1 *)runtime_newobject(&g_64faa0) /* arguments inferred */;
    v7->field_0 = *(uint64_t*)v6;
    v7->field_8 = 0x100c;
    v7->field_10 = 0xffffffffffffffff;
    v7->field_18 = 2;
    uint64_t v8 = syscall___LazyProc__Call(g_b9f1b0, v7, 4, 4) /* arguments inferred */;
    uint64_t v9 = (int32_t)v8;
    if ((int64_t)v9 < 0 || (int64_t)g_ba09e8 <= (int64_t)v9) return;
    uint64_t v10 = v1 - 0x60;
    *(uint64_t*)v10 = *(uint64_t*)(g_ba09e0 + v9 * 0x58);
    uint64_t v11 = v1 - 0x58;
    *(uint64_t*)(v1 - 0x110) = v5;
    sub_46379a(v8) /* arguments inferred */;
    main_setText(g_bf65d0, *(uint64_t*)v10, *(uint64_t*)v11) /* arguments inferred */;
    uint64_t v12 = v1 - 0xb0;
    *(uint128_t*)v12 = unknown_xmm15_62d8cf;
    uint64_t v13 = v1 - 0x50;
    uint64_t v14 = runtime_convT64(*(uint64_t*)v13) /* arguments inferred */;
    *(uint64_t*)v12 = (uint64_t)&g_64d180;
    uint64_t v15 = v1 - 0xa8;
    *(uint64_t*)v15 = v14;
    uint64_t v16 = fmt_Sprint(v12, 1, 1) /* arguments inferred */;
    main_setText(g_bf65c0, v16) /* arguments inferred */;
    *(uint128_t*)v12 = unknown_xmm15_62d91a;
    uint64_t v17 = v1 - 0x48;
    uint64_t v18 = runtime_convT64(*(uint64_t*)v17) /* arguments inferred */;
    *(uint64_t*)v12 = (uint64_t)&g_64d180;
    *(uint64_t*)v15 = v18;
    uint64_t v19 = fmt_Sprint(v12, 1, 1) /* arguments inferred */;
    main_setText(g_bf6568, v19) /* arguments inferred */;
    uint64_t v20 = *(uint64_t*)(v1 - 0x40);
    uint64_t v21 = v1 - 0xb8;
    *(uint64_t*)v21 = v20;
    uint64_t v22 = *(uint64_t*)(v1 - 0x38);
    uint64_t v23 = v1 - 0xd0;
    *(uint64_t*)v23 = v22;
    uint64_t v24;
    strings_TrimSpace(v20, v22, &rbx=v24) /* arguments inferred */;
    if (v24 != 0) {
        v25 = *(uint64_t*)v23;
        v26 = *(uint64_t*)v21;
    } else {
        v26 = (uint64_t)&g_698000;
        v25 = 9;
    }
    uint64_t v27 = v1 - 0xd8;
    *(uint64_t*)v27 = v25;
    uint64_t v28 = v1 - 0xc0;
    *(uint64_t*)v28 = v26;
    uint64_t v29 = v1 - 0xa0;
    *(uint128_t*)v29 = unknown_xmm15_62d984;
    uint64_t v30 = v1 - 0x90;
    *(uint128_t*)v30 = unknown_xmm15_62d984;
    *(uint128_t*)v4 = unknown_xmm15_62d984;
    uint64_t v31 = v1 - 0x70;
    *(uint128_t*)v31 = unknown_xmm15_62d984;
    uint64_t v32 = runtime_convTstring(*(uint64_t*)v10, *(uint64_t*)v11, v26) /* arguments inferred */;
    *(uint64_t*)v29 = (uint64_t)&g_64d980;
    *(uint64_t*)(v1 - 0x98) = v32;
    uint64_t v33 = runtime_convTstring(*(uint64_t*)v28, *(uint64_t*)v27, (uint64_t)&g_64d980) /* arguments inferred */;
    *(uint64_t*)v30 = (uint64_t)&g_64d980;
    *(uint64_t*)(v1 - 0x88) = v33;
    uint64_t v34 = runtime_convT64(*(uint64_t*)v13) /* arguments inferred */;
    *(uint64_t*)v4 = (uint64_t)&g_64d180;
    *(uint64_t*)(v1 - 0x78) = v34;
    uint64_t v35 = runtime_convT64(*(uint64_t*)v17) /* arguments inferred */;
    *(uint64_t*)v31 = (uint64_t)&g_64d180;
    *(uint64_t*)(v1 - 0x68) = v35;
    uint64_t v36 = fmt_Sprintf(&g_6aaba0, 0x54, v29, 4, 4) /* arguments inferred */;
    if (g_bf6618 != 0) main_setText(g_bf6618, v36) /* arguments inferred */;
}
