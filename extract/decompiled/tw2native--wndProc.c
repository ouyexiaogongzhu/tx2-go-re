struct s_77a380_1 {
    uint8_t pad_0[0x30];
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint8_t pad_48[0x1c8];
    uint64_t field_210;
    uint64_t field_218;
};
struct s_77a380_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_77a380_3 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_77a380_4 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_77a380_5 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_77a380_6 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
// assumes: go_internal_amd64 at 23 calls with inferred arguments
uint64_t main_wndProc(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    extern uint64_t g_18e3e50, g_18e3d38, g_18e3db8, g_18e3ec8, g_18e3e98, g_18e3d80;
    extern struct s_77a380_1 *g_18e3f18;
    struct s_77a380_6 *v20;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdi;
    uint64_t v5 = rax;
    uint64_t v6 = rcx;
    uint64_t v7 = rbx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v7;
        *(uint64_t*)(v1 + 0x18) = v6;
        *(uint64_t*)(v1 + 0x20) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_77a768 + 8);
        v7 = *(uint64_t*)(unknown_rsp_77a768 + 0x10);
        v6 = *(uint64_t*)(unknown_rsp_77a768 + 0x18);
        v4 = *(uint64_t*)(unknown_rsp_77a768 + 0x20);
        v1 = unknown_rsp_77a768;
        v2 = unknown_r14_77a768;
        v3 = unknown_rbp_77a768;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v8 = v1 + 0x20;
    *(uint64_t*)v8 = v4;
    uint64_t v9 = v1 + 8;
    *(uint64_t*)v9 = v5;
    uint64_t v10 = v1 + 0x18;
    *(uint64_t*)v10 = v6;
    uint64_t v11 = v1 + 0x10;
    *(uint64_t*)v11 = v7;
    struct s_77a380_1 *v12 = g_18e3f18;
    uint64_t v13 = v1 - 0x28;
    *(uint64_t*)v13 = (uint64_t)v12;
    if (v7 <= 0x14) {
        if (v7 > 5) {
            if (v7 == 0xf) {
                uint64_t v14 = runtime_newobject(&g_7e9d40, v7, v6, v4) /* arguments inferred */;
                uint64_t v15 = v1 - 0x10;
                *(uint64_t*)v15 = v14;
                uint64_t v16 = v1 - 0x18;
                *(uint64_t*)v16 = v14;
                struct s_77a380_2 *v17 = (struct s_77a380_2 *)runtime_newobject(&g_7c5260) /* arguments inferred */;
                v17->field_0 = *(uint64_t*)v9;
                v17->field_8 = *(uint64_t*)v16;
                syscall___LazyProc__Call(g_18e3d38, v17, 2, 2) /* arguments inferred */;
                uint64_t v18 = v1 - 0x20;
                *(uint64_t*)v18 = *(uint64_t*)v15;
                struct s_77a380_3 *v19 = (struct s_77a380_3 *)runtime_newobject(&g_7c5260) /* arguments inferred */;
                v19->field_0 = *(uint64_t*)v9;
                v19->field_8 = *(uint64_t*)v18;
                syscall___LazyProc__Call(g_18e3db8, v19, 2, 2) /* arguments inferred */;
                return 0;
            }
            if (v7 == 0x14) return 1;
            v20 = (struct s_77a380_6 *)runtime_newobject(&g_7c5c20, v7, v6, v4) /* arguments inferred */;
            v20->field_0 = *(uint64_t*)v9;
            v20->field_8 = *(uint64_t*)v11;
            v20->field_10 = *(uint64_t*)v10;
            v20->field_18 = *(uint64_t*)v8;
            return syscall___LazyProc__Call(g_18e3d80, v20, 4, 4) /* arguments inferred */;
        }
        if (v7 == 2) {
            uint64_t v21 = runtime_newobject(&g_7c4960, v7, v6, v4) /* arguments inferred */;
            syscall___LazyProc__Call(g_18e3e50, v21, 1, 1) /* arguments inferred */;
            return 0;
        }
        if (v7 != 5) {
            v20 = (struct s_77a380_6 *)runtime_newobject(&g_7c5c20, v7, v6, v4) /* arguments inferred */;
            v20->field_0 = *(uint64_t*)v9;
            v20->field_8 = *(uint64_t*)v11;
            v20->field_10 = *(uint64_t*)v10;
            v20->field_18 = *(uint64_t*)v8;
            return syscall___LazyProc__Call(g_18e3d80, v20, 4, 4) /* arguments inferred */;
        }
        if (v12 == 0) return 0;
        uint16_t v22 = v4;
        if (v22 == 0) return 0;
        uint64_t v23 = v4 >> 0x10;
        if ((uint16_t)v23 == 0) return 0;
        if (v12->field_38 == v22 && v12->field_40 == (uint16_t)v23) return 0;
        v12->field_38 = v22;
        v12->field_40 = (uint16_t)v23;
        main___canvas__resize(v12->field_30, v22, (uint16_t)v23, v23) /* arguments inferred */;
        main___app__createDIB(*(uint64_t*)v13) /* arguments inferred */;
        main___app__layoutEdits(*(uint64_t*)v13) /* arguments inferred */;
        return 0;
    }
    if (v7 <= 0x113) {
        if (v7 != 0x100) {
            if (v7 != 0x113) {
                v20 = (struct s_77a380_6 *)runtime_newobject(&g_7c5c20, v7, v6, v4) /* arguments inferred */;
                v20->field_0 = *(uint64_t*)v9;
                v20->field_8 = *(uint64_t*)v11;
                v20->field_10 = *(uint64_t*)v10;
                v20->field_18 = *(uint64_t*)v8;
                return syscall___LazyProc__Call(g_18e3d80, v20, 4, 4) /* arguments inferred */;
            }
            if (v12 != 0) {
                main___app__render(v12, v7, v6, v4) /* arguments inferred */;
                main___app__liveTick(*(uint64_t*)v13) /* arguments inferred */;
                main___app__shotWin(*(uint64_t*)v13) /* arguments inferred */;
            }
            return 0;
        }
        if (v12 == 0 || v6 != 0x1b) return 0;
        uint64_t v24 = runtime_newobject(&g_7c4960, v7, v6, v4) /* arguments inferred */;
        syscall___LazyProc__Call(g_18e3e50, v24, 1, 1) /* arguments inferred */;
        return 0;
    }
    if (v7 == 0x133) {
        if (v12 == 0) return 0;
        struct s_77a380_4 *v25 = (struct s_77a380_4 *)runtime_newobject(&g_7c5260, v7, v6, v4) /* arguments inferred */;
        v25->field_0 = *(uint64_t*)v10;
        v25->field_8 = 0x27211d;
        syscall___LazyProc__Call(g_18e3ec8, v25, 2, 2) /* arguments inferred */;
        struct s_77a380_5 *v26 = (struct s_77a380_5 *)runtime_newobject(&g_7c5260) /* arguments inferred */;
        v26->field_0 = *(uint64_t*)v10;
        v26->field_8 = 0xdbe9ef;
        syscall___LazyProc__Call(g_18e3e98, v26, 2, 2) /* arguments inferred */;
        return *(uint64_t*)(*(uint64_t*)v13 + 0x130);
    }
    if (v7 == 0x200) {
        if (v12 != 0) {
            v12->field_210 = (uint16_t)v4;
            v12->field_218 = (uint16_t)(v4 >> 0x10);
        }
        return 0;
    }
    if (v7 != 0x201) {
        v20 = (struct s_77a380_6 *)runtime_newobject(&g_7c5c20, v7, v6, v4) /* arguments inferred */;
        v20->field_0 = *(uint64_t*)v9;
        v20->field_8 = *(uint64_t*)v11;
        v20->field_10 = *(uint64_t*)v10;
        v20->field_18 = *(uint64_t*)v8;
        return syscall___LazyProc__Call(g_18e3d80, v20, 4, 4) /* arguments inferred */;
    }
    if (v12 != 0) {
        uint64_t v27 = (uint16_t)v4;
        v12->field_210 = v27;
        uint64_t v28 = v4 >> 0x10;
        uint64_t v29 = (uint16_t)v28;
        v12->field_218 = v29;
        main___app__onClick(v12, v12->field_210, v29, v28, v27) /* arguments inferred */;
    }
    return 0;
}
