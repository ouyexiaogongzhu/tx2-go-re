struct s_62c400_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
struct s_62c400_2 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
struct s_62c400_3 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
// assumes: go_internal_amd64 at 18 calls with inferred arguments; the return value is not shown: every call in the image (2 sites) overwrites the result registers before reading them
void main_mPickItem(uint64_t rax, uint64_t rbx) {
    extern uint8_t g_bf6450;
    extern uint64_t g_ba0a40, g_ba0a48, g_bf65d8, g_ba0a20, g_ba0a28, g_bf6580, g_b9f1b0, g_bf6608, g_bf6618;
    uint64_t v6;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    while (true) {
        v6 = v1 - 0xd8;
        if (v6 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v5;
        *(uint8_t*)(v1 + 0x10) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_62c783 + 8);
        v4 = *(uint8_t*)(unknown_rsp_62c783 + 0x10);
        v1 = unknown_rsp_62c783;
        v2 = unknown_r14_62c783;
        v3 = unknown_rbp_62c783;
    }
    uint64_t v7 = v1 - 8;
    *(uint64_t*)v7 = v3;
    uint8_t v8 = v4;
    uint64_t v9 = v1 + 0x10;
    *(uint8_t*)v9 = v8;
    uint64_t v10 = g_ba0a40;
    uint64_t v11 = g_ba0a48;
    uint64_t v12 = g_bf65d8;
    if (v8 != 0) {
        v10 = g_ba0a20;
        v11 = g_ba0a28;
        v12 = g_bf6580;
    }
    uint64_t v13 = v1 - 0x128;
    *(uint64_t*)v13 = v12;
    uint64_t v14 = v1 - 0x130;
    *(uint64_t*)v14 = v11;
    *(uint64_t*)(v1 - 0x110) = v10;
    struct s_62c400_1 *v15 = (struct s_62c400_1 *)runtime_newobject(&g_64faa0, v4, v10) /* arguments inferred */;
    v15->field_0 = *(uint64_t*)v13;
    v15->field_8 = 0x100c;
    v15->field_10 = 0xffffffffffffffff;
    v15->field_18 = 2;
    uint64_t v16 = syscall___LazyProc__Call(g_b9f1b0, v15, 4, 4) /* arguments inferred */;
    uint64_t v17 = (int32_t)v16;
    if ((int64_t)v17 < 0 || (int64_t)*(uint64_t*)v14 <= (int64_t)v17) return;
    uint64_t v18 = v1 - 0xb8;
    uint64_t v19 = v1 - 0x168;
    *(uint64_t*)v19 = v7;
    sub_463746(v16) /* arguments inferred */;
    uint64_t v20 = *(uint64_t*)v19;
    g_bf6608 = *(uint64_t*)v18;
    uint8_t v21 = *(uint8_t*)v9;
    g_bf6450 = v21;
    if (v21 == 0) {
        uint64_t v22 = v1 - 0x120;
        *(uint64_t*)v22 = g_bf6580;
        uint64_t v23 = runtime_newobject(&g_68c1a0) /* arguments inferred */;
        *(uint64_t*)v23 = 8;
        *(uint64_t*)v19 = v20;
        uint64_t v24 = sub_46379a(v23) /* arguments inferred */;
        uint64_t v25 = v1 - 0x108;
        *(uint64_t*)v25 = v24;
        struct s_62c400_3 *v26 = (struct s_62c400_3 *)runtime_newobject(&g_64faa0) /* arguments inferred */;
        v26->field_0 = *(uint64_t*)v22;
        v26->field_8 = 0x102b;
        v26->field_10 = 0xffffffffffffffff;
        v26->field_18 = *(uint64_t*)v25;
        syscall___LazyProc__Call(g_b9f1b0, v26, 4, 4) /* arguments inferred */;
    } else {
        uint64_t v27 = v1 - 0x118;
        *(uint64_t*)v27 = g_bf65d8;
        uint64_t v28 = runtime_newobject(&g_68c1a0) /* arguments inferred */;
        *(uint64_t*)v28 = 8;
        *(uint64_t*)v19 = v20;
        uint64_t v29 = sub_46379a(v28) /* arguments inferred */;
        uint64_t v30 = v1 - 0x100;
        *(uint64_t*)v30 = v29;
        struct s_62c400_2 *v31 = (struct s_62c400_2 *)runtime_newobject(&g_64faa0) /* arguments inferred */;
        v31->field_0 = *(uint64_t*)v27;
        v31->field_8 = 0x102b;
        v31->field_10 = 0xffffffffffffffff;
        v31->field_18 = *(uint64_t*)v30;
        syscall___LazyProc__Call(g_b9f1b0, v31, 4, 4) /* arguments inferred */;
    }
    uint64_t v32 = v1 - 0xf8;
    *(uint128_t*)v32 = unknown_xmm15_62c5c0;
    uint64_t v33 = v1 - 0xe8;
    *(uint128_t*)v33 = unknown_xmm15_62c5c0;
    *(uint128_t*)v6 = unknown_xmm15_62c5c0;
    uint64_t v34 = v1 - 0xc8;
    *(uint128_t*)v34 = unknown_xmm15_62c5c0;
    uint64_t v35 = runtime_convTstring((uint64_t)(*(uint8_t*)v9 != 0 ? (uint64_t)&g_6973b2 : (uint64_t)&g_6973be), 6, (uint64_t)&g_6973b2) /* arguments inferred */;
    *(uint64_t*)v32 = (uint64_t)&g_64d980;
    *(uint64_t*)(v1 - 0xf0) = v35;
    uint64_t v36 = runtime_convTstring(*(uint64_t*)(v1 - 0xb0), *(uint64_t*)(v1 - 0xa8), (uint64_t)&g_64d980) /* arguments inferred */;
    *(uint64_t*)v33 = (uint64_t)&g_64d980;
    *(uint64_t*)(v1 - 0xe0) = v36;
    uint64_t v37 = runtime_convT64(*(uint64_t*)v18) /* arguments inferred */;
    *(uint64_t*)v6 = (uint64_t)&g_64d180;
    *(uint64_t*)(v1 - 0xd0) = v37;
    uint64_t v38 = runtime_convT64(*(uint64_t*)(v1 - 0x68)) /* arguments inferred */;
    *(uint64_t*)v34 = (uint64_t)&g_64d180;
    *(uint64_t*)(v1 - 0xc0) = v38;
    uint64_t v39 = fmt_Sprintf(&g_6aada0, 0x56, v32, 4, 4) /* arguments inferred */;
    if (g_bf6618 != 0) main_setText(g_bf6618, v39) /* arguments inferred */;
}
