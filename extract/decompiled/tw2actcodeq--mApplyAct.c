// assumes: go_internal_amd64 at 8 calls with inferred arguments; the return value is not shown: every call in the image (2 sites) overwrites the result registers before reading them
void main_mApplyAct() {
    extern uint8_t g_bf644f;
    extern uint32_t g_bf6488, g_bf65c8;
    extern uint64_t g_b9ffc0, g_b9ffc8, g_bf6618;
    uint64_t v4, v19, v20;
    flags_t v16;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    while (true) {
        v4 = v1 - 8;
        if (v4 > *(uint64_t*)(v2 + 0x10)) break;
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_62f4d7;
        v2 = unknown_r14_62f4d7;
        v3 = unknown_rbp_62f4d7;
    }
    *(uint64_t*)v4 = v3;
    g_bf6488 = 0;
    uint32_t v5 = g_bf65c8;
    bool v6 = v5 == 0;
    g_bf65c8 = v6 ? 1 : v5;
    if (!v6) sync___Mutex__lockSlow(&g_bf65c8) /* arguments inferred */;
    uint64_t v7 = g_b9ffc0;
    uint64_t v8 = v1 - 0x10;
    *(uint64_t*)v8 = v7;
    uint64_t v9 = g_b9ffc8;
    uint64_t v10 = v1 - 0x58;
    *(uint64_t*)v10 = v9;
    uint8_t v11 = g_bf644f;
    flags_t v12 = __flags_x86_logic_and8(v11, v11);
    uint32_t v13 = g_bf65c8;
    g_bf65c8 = v13 - 1;
    uint32_t v14 = v13 - 1;
    if (v14 != 0) {
        uint64_t v15 = v1 - 0x59;
        *(uint8_t*)v15 = v11;
        sync___Mutex__unlockSlow(&g_bf65c8, v14) /* arguments inferred */;
        v7 = *(uint64_t*)v8;
        v9 = *(uint64_t*)v10;
        v16 = __flags_x86_logic_and8(*(uint8_t*)v15, *(uint8_t*)v15);
    } else {
        v16 = v12;
    }
    if (!__x86_cond_e(v16)) {
        uint64_t v17 = runtime_concatstring2(v1 - 0x30, &g_696e0d, 4, v7, v9) /* arguments inferred */;
        if (g_bf6618 != 0) main_setText(g_bf6618, v17) /* arguments inferred */;
        return;
    }
    uint64_t v18;
    strings_TrimSpace(v7, v9, &rbx=v18) /* arguments inferred */;
    if (v18 != 0) {
        v19 = *(uint64_t*)v10;
        v20 = *(uint64_t*)v8;
    } else {
        v19 = 0xc;
        v20 = (uint64_t)&g_699188;
    }
    uint64_t v21 = runtime_concatstring2(v1 - 0x50, &g_696e11, 4, v20, v19) /* arguments inferred */;
    if (g_bf6618 != 0) main_setText(g_bf6618, v21) /* arguments inferred */;
}
