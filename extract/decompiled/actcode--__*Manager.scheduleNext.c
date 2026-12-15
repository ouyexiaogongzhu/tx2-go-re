struct s_7d47e0_1 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
};
// assumes: go_internal_amd64 at 22 calls with inferred arguments
uint64_t tx2_internal_actcode___Manager__scheduleNext(uint64_t rax) {
    extern uint32_t g_19d7cc0;
    uint64_t v5, v22, v23, v24;
    uint32_t *v38;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    while (true) {
        v5 = v1 - 0x50;
        if (v5 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_7d4b80 + 8);
        v1 = unknown_rsp_7d4b80;
        v2 = unknown_r14_7d4b80;
        v3 = unknown_rbp_7d4b80;
    }
    *(uint64_t*)(v1 - 8) = v3;
    if (*(uint32_t*)(v4 + 0x48) != 0) return;
    uint64_t v6 = v1 + 8;
    *(uint64_t*)v6 = v4;
    uint64_t v9;
    uint64_t v8;
    uint64_t v7 = time_Now(v4, &rbx=v9, &rcx=v8) /* arguments inferred */;
    *(uint64_t*)v5 = v7;
    uint64_t v10 = v1 - 0x58;
    *(uint64_t*)v10 = v9;
    uint64_t v11 = v1 - 0x38;
    *(uint64_t*)v11 = v8;
    uint64_t v12 = time_Time_date(v7) /* arguments inferred */;
    uint64_t v13 = v1 - 0x90;
    *(uint64_t*)v13 = v12;
    uint64_t v14;
    time_Time_date(*(uint64_t*)v5, *(uint64_t*)v10, *(uint64_t*)v11, 1, &rbx=v14) /* arguments inferred */;
    uint64_t v15 = v1 - 0x78;
    *(uint64_t*)v15 = v14;
    time_Time_date(*(uint64_t*)v5, *(uint64_t*)v10, *(uint64_t*)v11, 1) /* arguments inferred */;
    uint64_t v18;
    uint64_t v17;
    uint64_t v16 = time_Date(*(uint64_t*)v13, *(uint64_t*)v15, &rbx=v18, &rcx=v17) /* arguments inferred */;
    uint64_t v19 = v1 - 0x60;
    *(uint64_t*)v19 = v16;
    uint64_t v20 = v1 - 0x68;
    *(uint64_t*)v20 = v18;
    uint64_t v21 = v1 - 0x30;
    *(uint64_t*)v21 = v17;
    if ((uint8_t)time_Time_After(v16) /* arguments inferred */ == 0) {
        v22 = time_Time_Add(*(uint64_t*)v19, *(uint64_t*)v20, *(uint64_t*)v21, 0x4e94914f0000, &rbx=v24, &rcx=v23) /* arguments inferred */;
    } else {
        v24 = *(uint64_t*)v20;
        v22 = *(uint64_t*)v19;
        v23 = *(uint64_t*)v21;
    }
    uint64_t v25 = v1 - 0x88;
    *(uint64_t*)v25 = v22;
    uint64_t v26 = v1 - 0x48;
    *(uint64_t*)v26 = v23;
    uint64_t v27 = v1 - 0x80;
    *(uint64_t*)v27 = v24;
    uint64_t v28 = time_Time_Sub(v22) /* arguments inferred */;
    uint64_t v29 = v1 - 0x70;
    *(uint64_t*)v29 = v28;
    uint32_t *v30 = *(uint32_t **)v6;
    uint32_t *v31 = v30 + 0x13 /* 0x4c bytes */;
    uint32_t v32 = *v31;
    bool v33 = v32 == 0;
    *v31 = v33 ? 1 : v32;
    uint64_t v34 = v1 - 0x40;
    *(uint64_t*)v34 = (uint64_t)v31;
    if (!v33) {
        sync___Mutex__lockSlow(v31) /* arguments inferred */;
        v28 = *(uint64_t*)v29;
        v30 = *(uint32_t **)v6;
    }
    uint64_t *v35 = *(uint64_t **)(v30 + 0x16 /* 0x58 bytes */);
    if (v35 != 0) {
        if (v35[4] == 0) {
            runtime_gopanic(&g_c42c20, &g_1011000, v28) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        time_stopTimer(v35 + 1 /* 8 bytes */) /* arguments inferred */;
    }
    uint64_t v36 = runtime_newobject(&g_c6dfc0) /* arguments inferred */;
    *(uint64_t*)v36 = (uint64_t)tx2_internal_actcode___Manager__tick_fm /* 0x7d6260 */;
    if (g_19d7cc0 != 0) {
        v36 = runtime_gcWriteBarrierCX(v36) /* arguments inferred */;
    } else {
        *(uint64_t*)(v36 + 8) = *(uint64_t*)v6;
    }
    uint64_t v37 = time_AfterFunc(*(uint64_t*)v29, v36) /* arguments inferred */;
    if (g_19d7cc0 != 0) {
        v38 = *(uint32_t **)v6;
        runtime_gcWriteBarrier(v37) /* arguments inferred */;
    } else {
        v38 = *(uint32_t **)v6;
        *(uint64_t*)(v38 + 0x16 /* 0x58 bytes */) = v37;
    }
    uint32_t *v39 = v38 + 0x13 /* 0x4c bytes */;
    uint32_t v40 = *v39;
    *v39 = v40 - 1;
    uint32_t v41 = v40 - 1;
    if (v41 != 0) sync___Mutex__unlockSlow(*(uint64_t*)v34, v41) /* arguments inferred */;
    uint64_t v42 = time_Time_Format(*(uint64_t*)v25, *(uint64_t*)v27, *(uint64_t*)v26, &g_ce3c6d, 0x13) /* arguments inferred */;
    uint64_t v43 = v1 - 0x28;
    *(uint128_t*)v43 = unknown_xmm15_7d4a7a;
    uint64_t v44 = v1 - 0x18;
    *(uint128_t*)v44 = unknown_xmm15_7d4a7a;
    uint64_t v45 = runtime_convTstring(v42) /* arguments inferred */;
    *(uint64_t*)v43 = (uint64_t)&g_c42c20;
    *(uint64_t*)(v1 - 0x20) = v45;
    uint64_t v46 = *(uint64_t*)v29;
    int64_t v47 = (uint64_t)(((__int128)(int64_t)0x44b82fa09b5a52cc * (__int128)(int64_t)(v46)) >> 64);
    uint64_t v48 = runtime_convT64(v46 - (v46 - ((uint64_t)(v47 >> 28) - (uint64_t)((int64_t)v46 >> 63)) * 0x3b9aca00)) /* arguments inferred */;
    *(uint64_t*)v44 = (uint64_t)&g_c9d680;
    *(uint64_t*)(v1 - 0x10) = v48;
    uint64_t v49 = fmt_Sprintf(&g_d0eb6c, 0x30, v43, 2, 2) /* arguments inferred */;
    struct s_7d47e0_1 *v50 = (struct s_7d47e0_1 *)*(uint64_t*)v6;
    return ((uint64_t (*)())*(uint64_t*)(v50->field_8 + 0x20))(v50->field_10, v49) /* arguments inferred */;
}
