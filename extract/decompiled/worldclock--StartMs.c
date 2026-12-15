// assumes: go_internal_amd64 at 18 calls with inferred arguments
uint64_t tx2_internal_worldclock_StartMs() {
    extern uint8_t g_19d6c09;
    extern uint32_t g_19d77f8;
    extern uint64_t g_19d77e8, g_19d7800;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint128_t v4 = xmm15;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_8214c2;
        v2 = unknown_r14_8214c2;
        v3 = unknown_rbp_8214c2;
        v4 = unknown_xmm15_8214c2;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = v1 - 0x10;
    *(uint64_t*)v5 = 0;
    uint64_t v6 = v1 - 0x41;
    *(uint8_t*)v6 = 0;
    uint64_t v7 = v1 - 0x40;
    *(uint64_t*)v7 = 0;
    uint32_t v8 = g_19d77f8;
    bool v9 = v8 == 0;
    g_19d77f8 = v9 ? 1 : v8;
    if (!v9) {
        sync___Mutex__lockSlow(&g_19d77f8) /* arguments inferred */;
        v4 = unknown_xmm15_821253;
    }
    uint64_t v10 = v1 - 0x38;
    *(uint128_t*)v10 = v4;
    *(uint64_t*)v10 = (uint64_t)tx2_internal_worldclock_StartMs_func1 /* 0x8214e0 */;
    *(uint64_t*)(v1 - 0x30) = (uint64_t)&g_19d77f8;
    *(uint64_t*)v5 = v10;
    *(uint8_t*)v6 = 1;
    if (g_19d6c09 != 0 && (int64_t)g_19d77e8 > 0) {
        *(uint64_t*)v7 = g_19d77e8;
        *(uint8_t*)v6 = 0;
        uint64_t v11 = *(uint64_t*)(*(uint64_t*)v5);
        ((uint64_t (*)())v11)(v11) /* arguments inferred */;
        return *(uint64_t*)v7;
    }
    if (g_19d7800 != 0) {
        *(uint64_t*)v7 = g_19d7800;
        *(uint8_t*)v6 = 0;
        uint64_t v12 = *(uint64_t*)(*(uint64_t*)v5);
        ((uint64_t (*)())v12)(v12) /* arguments inferred */;
        return *(uint64_t*)v7;
    }
    uint64_t v15;
    uint64_t v14;
    uint64_t v13 = os_Getenv(&g_ce26c6, 0x12, g_19d7800, &rbx=v15, &rcx=v14) /* arguments inferred */;
    uint64_t v17;
    uint64_t v16 = strings_TrimSpace(v13, /*?*/ v15, /*?*/ v14, &rbx=v17) /* arguments inferred */;
    if (v17 != 0) {
        uint64_t v19;
        int64_t v18 = strconv_ParseInt(v16, &rbx=v19) /* arguments inferred */;
        if (v19 == 0 && v18 > 0) {
            g_19d7800 = v18;
            *(uint64_t*)v7 = v18;
            *(uint8_t*)v6 = 0;
            uint64_t v20 = *(uint64_t*)(*(uint64_t*)v5);
            ((uint64_t (*)())v20)(v20) /* arguments inferred */;
            return *(uint64_t*)v7;
        }
    }
    uint64_t v22;
    uint64_t v21 = os_Getenv(&g_ce0889, 0x11, &rbx=v22) /* arguments inferred */;
    if (v22 != 1 || *(uint8_t*)v21 != 0x30) {
        uint64_t v24;
        uint64_t v23 = os_Getenv(&g_cdcdef, 0xf, &rbx=v24) /* arguments inferred */;
        if (v24 != 1 || *(uint8_t*)v23 != 0x31) {
            uint8_t v25;
            v21 = tx2_internal_worldclock_loadPersisted(v23, /*?*/ v24, &rbx=v25) /* arguments inferred */;
            if (v25 != 0) {
                g_19d7800 = v21;
                *(uint64_t*)v7 = v21;
                *(uint8_t*)v6 = 0;
                uint64_t v26 = *(uint64_t*)(*(uint64_t*)v5);
                ((uint64_t (*)())v26)(v26) /* arguments inferred */;
                return *(uint64_t*)v7;
            }
        } else {
            uint64_t v27 = tx2_internal_worldclock_ClockFile(v23) /* arguments inferred */;
            v21 = os_Remove(v27) /* arguments inferred */;
        }
    }
    uint64_t v30;
    uint64_t v29;
    uint64_t v28 = time_Now(v21, &rbx=v30, &rcx=v29) /* arguments inferred */;
    uint64_t v31 = v1 - 0x28;
    *(uint64_t*)v31 = v28;
    *(uint64_t*)(v1 - 0x20) = v30;
    *(uint64_t*)(v1 - 0x18) = v29;
    uint64_t v32 = *(uint64_t*)v31;
    if (!!((v32 >> 63) & 1)) v30 = ((v32 << 1) >> 0x1f) + 0xdd7b17f80;
    uint64_t v33 = (int32_t)((uint32_t)v32 & 0x3fffffff);
    int64_t v34 = (uint64_t)(((__int128)(int64_t)0x431bde82d7b634db * (__int128)(int64_t)(v33)) >> 64);
    uint64_t v35 = v30 * 0x3e8 + ((uint64_t)(v34 >> 18) - (uint64_t)((int64_t)v33 >> 63)) - 0x3883122cd800;
    g_19d7800 = v35;
    uint64_t v38;
    uint64_t v37;
    uint64_t v36 = os_Getenv(&g_ce0889, 0x11, v35, &rbx=v38, &rcx=v37) /* arguments inferred */;
    if (v38 != 1 || *(uint8_t*)v36 != 0x30) tx2_internal_worldclock_savePersisted(g_19d7800, /*?*/ v38, /*?*/ v37) /* arguments inferred */;
    *(uint64_t*)v7 = g_19d7800;
    *(uint8_t*)v6 = 0;
    uint64_t v39 = *(uint64_t*)(*(uint64_t*)v5);
    ((uint64_t (*)())v39)(v39) /* arguments inferred */;
    return *(uint64_t*)v7;
}
