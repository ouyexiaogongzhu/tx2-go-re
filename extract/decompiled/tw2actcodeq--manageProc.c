struct s_629300_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_629300_2 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
// assumes: go_internal_amd64 at 27 calls with inferred arguments
uint64_t main_manageProc(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    extern uint32_t g_bf648c;
    extern uint64_t g_bf65a8, g_bf6618, g_bf6570, g_bf6580, g_bf65d8, g_bf65e8, g_b9f1b0, g_bf65f0, g_bf6590, g_bf6598, g_b9f0f0;
    uint64_t v19;
    struct s_629300_2 *v13;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rdi;
    uint64_t v6 = rcx;
    uint64_t v7 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v7;
        *(uint32_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v6;
        *(uint64_t*)(v1 + 0x20) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v7 = *(uint64_t*)(unknown_rsp_6296ca + 8);
        v4 = *(uint32_t*)(unknown_rsp_6296ca + 0x10);
        v6 = *(uint64_t*)(unknown_rsp_6296ca + 0x18);
        v5 = *(uint64_t*)(unknown_rsp_6296ca + 0x20);
        v1 = unknown_rsp_6296ca;
        v2 = unknown_r14_6296ca;
        v3 = unknown_rbp_6296ca;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint32_t v8 = v4;
    uint64_t v9 = v1 + 0x10;
    *(uint32_t*)v9 = v8;
    uint64_t v10 = v1 + 0x20;
    *(uint64_t*)v10 = v5;
    uint64_t v11 = v1 + 0x18;
    *(uint64_t*)v11 = v6;
    uint64_t v12 = v1 + 8;
    *(uint64_t*)v12 = v7;
    if (v8 > 0x111) {
        if (v8 <= 0x800c) {
            if (v8 == 0x800b) {
                main_mApplyChars(v7, v4, v6, v5) /* arguments inferred */;
                return 0;
            }
            if (v8 != 0x800c) {
                v13 = (struct s_629300_2 *)runtime_newobject(&g_64faa0, v4, v6, v5) /* arguments inferred */;
                v13->field_0 = *(uint64_t*)v12;
                v13->field_8 = *(uint32_t*)v9;
                v13->field_10 = *(uint64_t*)v11;
                v13->field_18 = *(uint64_t*)v10;
                return syscall___LazyProc__Call(g_b9f0f0, v13, 4, 4) /* arguments inferred */;
            }
            main_mApplyChars(v7, v4, v6, v5) /* arguments inferred */;
            return 0;
        }
        if (v8 == 0x800d) {
            main_mApplyAct(v7, v4, v6, v5) /* arguments inferred */;
            return 0;
        }
        if (v8 == 0x800e) {
            main_mApplyAct(v7, v4, v6, v5) /* arguments inferred */;
            return 0;
        }
        if (v8 != 0x800f) {
            v13 = (struct s_629300_2 *)runtime_newobject(&g_64faa0, v4, v6, v5) /* arguments inferred */;
            v13->field_0 = *(uint64_t*)v12;
            v13->field_8 = *(uint32_t*)v9;
            v13->field_10 = *(uint64_t*)v11;
            v13->field_18 = *(uint64_t*)v10;
            return syscall___LazyProc__Call(g_b9f0f0, v13, 4, 4) /* arguments inferred */;
        }
        main_mRefreshItems(v7, v4, v6, v5) /* arguments inferred */;
        return 0;
    }
    if (v8 <= 2) {
        if (v8 != 1) {
            if (v8 != 2) {
                v13 = (struct s_629300_2 *)runtime_newobject(&g_64faa0, v4, v6, v5) /* arguments inferred */;
                v13->field_0 = *(uint64_t*)v12;
                v13->field_8 = *(uint32_t*)v9;
                v13->field_10 = *(uint64_t*)v11;
                v13->field_18 = *(uint64_t*)v10;
                return syscall___LazyProc__Call(g_b9f0f0, v13, 4, 4) /* arguments inferred */;
            }
            g_bf648c = 0;
            g_bf65a8 = 0;
            return 0;
        }
        uint64_t v14;
        uint64_t v16;
        uint64_t v15;
        main_buildManageControls(v7, v4, v6, v5, &rbx=v14, &rcx=v16, &rdi=v15) /* arguments inferred */;
        main_layoutManage(*(uint64_t*)v12, /*?*/ v14, /*?*/ v16, /*?*/ v15) /* arguments inferred */;
        if (g_bf6618 != 0) main_setText(g_bf6618, &g_6ab6db, 0x9a) /* arguments inferred */;
        struct s_629300_1 *v17 = (struct s_629300_1 *)runtime_newobject(&g_665f80) /* arguments inferred */;
        v17->field_0 = (uint64_t)main_manageProc_func1 /* 0x629700 */;
        v17->field_8 = *(uint64_t*)v12;
        runtime_newproc(v17) /* arguments inferred */;
        return 0;
    }
    if (v8 == 5) {
        main_layoutManage(v7, v4, v6, v5) /* arguments inferred */;
        return 0;
    }
    if (v8 == 0x4e) {
        if (v5 == 0 || *(uint32_t*)(v5 + 0x10) != 0xfffffffe) return 0;
        uint64_t v18 = *(uint64_t*)v5;
        if (g_bf6570 == v18) {
            main_mPickChar(v7, v4, v18, v5) /* arguments inferred */;
            return 0;
        }
        if (g_bf6580 == v18) {
            main_mPickItem(v7, 1, v18, v5) /* arguments inferred */;
            return 0;
        }
        if (g_bf65d8 != v18) return 0;
        main_mPickItem(v7, 0, v18, v5) /* arguments inferred */;
        return 0;
    }
    if (v8 != 0x111) {
        v13 = (struct s_629300_2 *)runtime_newobject(&g_64faa0, v4, v6, v5) /* arguments inferred */;
        v13->field_0 = *(uint64_t*)v12;
        v13->field_8 = *(uint32_t*)v9;
        v13->field_10 = *(uint64_t*)v11;
        v13->field_18 = *(uint64_t*)v10;
        return syscall___LazyProc__Call(g_b9f0f0, v13, 4, 4) /* arguments inferred */;
    }
    if ((uint16_t)(v6 >> 0x10) != 1) {
        v19 = (uint16_t)v6;
        if ((int64_t)v19 > 0x7d6) {
            if (v19 == 0x7d8) {
                main_mRefreshItems(v7, v4, v19, v5) /* arguments inferred */;
                return 0;
            }
            if (v19 == 0x7de) main_mStartGive(v7, v4, v19, v5) /* arguments inferred */;
            return 0;
        }
        if (v19 == 0x7d2) {
            main_mStartFetchChars(v7, v4, v19, v5) /* arguments inferred */;
            return 0;
        }
        if (v19 == 0x7d6) main_mStartSetChar(v7, v4, v19, v5) /* arguments inferred */;
        return 0;
    }
    uint64_t v20 = (uint16_t)v6;
    if (v20 == 0x7dc) {
        uint64_t v21 = g_bf6590;
        uint64_t v22 = v1 - 0x10;
        *(uint64_t*)v22 = v21;
        uint64_t *v23 = (uint64_t *)runtime_newobject(&g_64faa0, v4, v21, v5) /* arguments inferred */;
        *v23 = *(uint64_t*)v22;
        v23[1] = 0x147;
        *(uint128_t*)(v23 + 2 /* 0x10 bytes */) = unknown_xmm15_629507;
        g_bf6598 = (int32_t)syscall___LazyProc__Call(g_b9f1b0, v23, 4, 4) /* arguments inferred */;
        main_mRefreshItems(*(uint64_t*)v12) /* arguments inferred */;
        return 0;
    }
    if (v20 != 0x7dd) {
        v19 = (uint16_t)v6;
        if ((int64_t)v19 > 0x7d6) {
            if (v19 == 0x7d8) {
                main_mRefreshItems(v7, v4, v19, v5) /* arguments inferred */;
                return 0;
            }
            if (v19 == 0x7de) main_mStartGive(v7, v4, v19, v5) /* arguments inferred */;
            return 0;
        }
        if (v19 == 0x7d2) {
            main_mStartFetchChars(v7, v4, v19, v5) /* arguments inferred */;
            return 0;
        }
        if (v19 == 0x7d6) main_mStartSetChar(v7, v4, v19, v5) /* arguments inferred */;
        return 0;
    }
    uint64_t v24 = g_bf65e8;
    uint64_t v25 = v1 - 0x18;
    *(uint64_t*)v25 = v24;
    uint64_t *v26 = (uint64_t *)runtime_newobject(&g_64faa0, v4, v24, v5) /* arguments inferred */;
    *v26 = *(uint64_t*)v25;
    v26[1] = 0x147;
    *(uint128_t*)(v26 + 2 /* 0x10 bytes */) = unknown_xmm15_6294a0;
    g_bf65f0 = (int32_t)syscall___LazyProc__Call(g_b9f1b0, v26, 4, 4) /* arguments inferred */;
    main_mRefreshItems(*(uint64_t*)v12) /* arguments inferred */;
    return 0;
}
