struct s_626000_1 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 44 calls with inferred arguments; 2 stores overwritten before any read not shown
uint64_t main_main() {
    extern uint32_t g_bf69a0;
    extern uint64_t g_b9f1d0, g_b9f160, g_b9f130, g_b9f170, g_b9f178, g_b9f1a8, g_bf6620, g_b9f1e8, g_b9f1f8, g_b9f128, g_b9f1f0, g_b9f100;
    uint64_t v55;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    while (v1 - 0xb8 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_6265a0;
        v2 = unknown_r14_6265a0;
        v3 = unknown_rbp_6265a0;
    }
    uint64_t v4 = v1 - 0x138;
    uint64_t v5 = v1 - 8;
    *(uint64_t*)v5 = v3;
    uint64_t v6 = v1 - 0x10;
    uint64_t v7 = v1 - 0xe1;
    *(uint64_t*)v6 = (uint64_t)&g_6c6ca8;
    *(uint8_t*)v7 = 1;
    runtime_LockOSThread((uint64_t)&g_6c6ca8) /* arguments inferred */;
    uint64_t v8 = syscall___LazyProc__Call(g_b9f1d0, 0, 0, 0) /* arguments inferred */;
    uint64_t v9 = main_acquireSingleInstance(v8) /* arguments inferred */;
    if ((uint8_t)v9 == 0) {
        *(uint8_t*)v7 = 0;
        return main_main_func1(v9) /* arguments inferred */;
    }
    uint64_t v10 = runtime_newobject(&g_666b00) /* arguments inferred */;
    *(uint64_t*)v10 = 0x100000008;
    uint64_t v11 = v1 - 0x78;
    *(uint64_t*)v11 = v10;
    uint64_t v12 = runtime_newobject(&g_64ee40) /* arguments inferred */;
    *(uint64_t*)v12 = *(uint64_t*)v11;
    syscall___LazyProc__Call(g_b9f160, v12, 1, 1) /* arguments inferred */;
    uint64_t v13 = runtime_newobject(&g_64ee40) /* arguments inferred */;
    uint64_t v15;
    uint64_t v16;
    uint64_t v14 = syscall___LazyProc__Call(g_b9f130, v13, 1, 1, &rcx=v15, &rdi=v16) /* arguments inferred */;
    uint64_t v17 = v1 - 0xd8;
    *(uint64_t*)v17 = v14;
    uint64_t v19;
    uint64_t v20;
    uint64_t v18 = syscall_UTF16FromString(&g_69b074, 0x12, /*?*/ v15, /*?*/ v16, &rbx=v19, &rdi=v20) /* arguments inferred */;
    if (v20 == 0) {
        if (v19 == 0) {
            runtime_panicIndex(0) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
    } else {
        v18 = 0;
    }
    uint64_t v21 = v1 - 0xa0;
    *(uint64_t*)v21 = v18;
    uint64_t v23;
    uint64_t v24;
    uint64_t v22 = syscall_UTF16FromString(&g_6a390f, 0x24, &rbx=v23, &rdi=v24) /* arguments inferred */;
    if (v24 == 0) {
        if (v23 == 0) {
            runtime_panicIndex(0) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
    } else {
        v22 = 0;
    }
    *(uint64_t*)(v1 - 0xa8) = v22;
    uint64_t v25 = runtime_newobject(&g_64f560) /* arguments inferred */;
    *(uint64_t*)(v25 + 8) = 0x7f00;
    uint64_t v26 = syscall___LazyProc__Call(g_b9f170, v25, 2, 2) /* arguments inferred */;
    uint64_t v27 = v1 - 0xd0;
    *(uint64_t*)v27 = v26;
    uint64_t v28 = runtime_newobject(&g_64f560) /* arguments inferred */;
    *(uint64_t*)(v28 + 8) = 0x7f00;
    uint64_t v29 = syscall___LazyProc__Call(g_b9f178, v28, 2, 2) /* arguments inferred */;
    uint64_t v30 = v1 - 0xe0;
    *(uint64_t*)v30 = v29;
    uint64_t v31 = runtime_newobject(&g_68a200) /* arguments inferred */;
    uint64_t v32 = v1 - 0x70;
    *(uint64_t*)v32 = v31;
    uint64_t v33 = syscall_compileCallback(&g_65b260, &g_6c6cc8, 1) /* arguments inferred */;
    uint64_t v34 = v1 - 0x60;
    uint64_t v35 = v1 - 0x148;
    *(uint64_t*)v35 = v5;
    uint64_t v36 = sub_46379a(v33) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x58) = v36;
    *(uint64_t*)(v1 - 0x48) = *(uint64_t*)v17;
    *(uint64_t*)(v1 - 0x40) = *(uint64_t*)v30;
    *(uint64_t*)(v1 - 0x38) = *(uint64_t*)v27;
    *(uint64_t*)(v1 - 0x20) = *(uint64_t*)v21;
    *(uint64_t*)(v1 - 0x18) = *(uint64_t*)v30;
    if (g_bf69a0 != 0) {
        runtime_typedmemmove(&g_68a200, *(uint64_t*)v32, v34) /* arguments inferred */;
    } else {
        *(uint64_t*)v35 = *(uint64_t*)v35;
        sub_46379a(v36) /* arguments inferred */;
    }
    uint64_t v37 = v1 - 0x80;
    *(uint64_t*)v37 = *(uint64_t*)v32;
    uint64_t v38 = runtime_newobject(&g_64ee40) /* arguments inferred */;
    *(uint64_t*)v38 = *(uint64_t*)v37;
    uint64_t v40;
    uint64_t v39 = syscall___LazyProc__Call(g_b9f1a8, v38, 1, 1, &rcx=v40) /* arguments inferred */;
    if (v39 == 0) {
        uint64_t v41 = ((uint64_t (*)())*(uint64_t*)(v40 + 0x18))(/* unknown arguments */);
        uint64_t v42 = runtime_concatstring2(v1 - 0xc8, &g_69e285, 0x18, v41) /* arguments inferred */;
        uint64_t v43 = main_messageBox(0, v42) /* arguments inferred */;
        *(uint8_t*)v7 = 0;
        return main_main_func1(v43) /* arguments inferred */;
    }
    *(uint32_t*)v4 = 0x244;
    *(uint128_t*)(v1 - 0x130) = unknown_xmm15_6262ed;
    uint64_t v44 = main_createWindow(0, &g_69b074, 0x12, &g_6a390f, 0x24, 0x10cf0000, 0x80000000, 0x80000000, 0x320) /* arguments inferred */;
    g_bf6620 = v44;
    if (v44 == 0) {
        uint64_t v45 = main_messageBox(0, &g_69b41c, 0x12, &g_6a390f, 0x24) /* arguments inferred */;
        *(uint8_t*)v7 = 0;
        return main_main_func1(v45) /* arguments inferred */;
    }
    struct s_626000_1 *v46 = (struct s_626000_1 *)runtime_newobject(&g_64f560) /* arguments inferred */;
    v46->field_0 = g_bf6620;
    v46->field_8 = 5;
    syscall___LazyProc__Call(g_b9f1e8, v46, 2, 2) /* arguments inferred */;
    uint64_t v47 = runtime_newobject(&g_64ee40) /* arguments inferred */;
    *(uint64_t*)v47 = g_bf6620;
    uint64_t v48;
    uint64_t v49;
    uint64_t v50;
    syscall___LazyProc__Call(g_b9f1f8, v47, 1, 1, &rbx=v48, &rcx=v49, &rdi=v50) /* arguments inferred */;
    uint64_t v51 = runtime_newobject(&g_6824a0, /*?*/ v48, /*?*/ v49, /*?*/ v50) /* arguments inferred */;
    uint64_t v52 = v1 - 0x68;
    *(uint64_t*)v52 = v51;
    while (true) {
        uint64_t v53 = v1 - 0x88;
        *(uint64_t*)v53 = v51;
        uint64_t *v54 = (uint64_t *)runtime_newobject(&g_64faa0) /* arguments inferred */;
        *v54 = *(uint64_t*)v53;
        *(uint128_t*)(v54 + 1 /* 8 bytes */) = unknown_xmm15_626516;
        v54[3] = 0;
        v55 = syscall___LazyProc__Call(g_b9f128, v54, 4, 4) /* arguments inferred */;
        if ((int32_t)v55 <= 0) break;
        uint64_t v56 = v1 - 0x90;
        *(uint64_t*)v56 = *(uint64_t*)v52;
        uint64_t v57 = runtime_newobject(&g_64ee40) /* arguments inferred */;
        *(uint64_t*)v57 = *(uint64_t*)v56;
        syscall___LazyProc__Call(g_b9f1f0, v57, 1, 1) /* arguments inferred */;
        uint64_t v58 = v1 - 0x98;
        *(uint64_t*)v58 = *(uint64_t*)v52;
        uint64_t v59 = runtime_newobject(&g_64ee40) /* arguments inferred */;
        *(uint64_t*)v59 = *(uint64_t*)v58;
        syscall___LazyProc__Call(g_b9f100, v59, 1, 1) /* arguments inferred */;
        v51 = *(uint64_t*)v52;
    }
    *(uint8_t*)v7 = 0;
    return main_main_func1(v55) /* arguments inferred */;
}
