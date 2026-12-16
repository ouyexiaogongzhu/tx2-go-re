// assumes: go_internal_amd64 at 16 calls with inferred arguments
uint64_t main___app__doLogin(uint64_t *rax, uint64_t rbx) {
    extern uint32_t g_193bc50;
    uint64_t *v6;
    uint64_t *v21;
    uint64_t *v22;
    uint64_t *v23;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t *v4 = rax;
    uint64_t v5 = rbx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = (uint64_t)v4;
        *(uint8_t*)(v1 + 0x10) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t **)(unknown_rsp_77dac0 + 8);
        v5 = *(uint8_t*)(unknown_rsp_77dac0 + 0x10);
        v1 = unknown_rsp_77dac0;
        v2 = unknown_r14_77dac0;
        v3 = unknown_rbp_77dac0;
    }
    *(uint64_t*)(v1 - 8) = v3;
    if (v4[0x45] == 0) {
        v6 = *(uint64_t **)v4;
        v6[9] = 0x12;
        if (g_193bc50 != 0) {
            runtime_gcWriteBarrier((uint64_t)&g_805be4, v5) /* arguments inferred */;
            return (uint64_t)&g_805be4;
        }
        v6[8] = (uint64_t)&g_805be4;
        return (uint64_t)v6;
    }
    uint64_t v7 = v1 + 8;
    *(uint64_t*)v7 = (uint64_t)v4;
    uint64_t v8 = v1 + 0x10;
    *(uint8_t*)v8 = v5;
    uint64_t v9 = v4[0xb];
    uint64_t v11;
    uint64_t v10 = main_getText(v9, v5, v9, &rbx=v11) /* arguments inferred */;
    uint64_t v12 = v1 - 0x20;
    *(uint64_t*)v12 = v10;
    uint64_t v13 = v1 - 0x38;
    *(uint64_t*)v13 = v11;
    uint64_t v15;
    uint64_t v14 = main_getText(*(uint64_t*)(*(uint64_t*)v7 + 0x60), &rbx=v15) /* arguments inferred */;
    uint64_t v16 = v1 - 0x18;
    *(uint64_t*)v16 = v14;
    uint64_t v17 = v1 - 0x30;
    *(uint64_t*)v17 = v15;
    uint64_t v19;
    uint64_t v18 = main_getText(*(uint64_t*)(*(uint64_t*)v7 + 0x68), &rbx=v19) /* arguments inferred */;
    uint64_t v20 = *(uint64_t*)v13;
    if (v20 == 0) {
        v21 = *(uint64_t **)(*(uint64_t*)v7);
        v21[9] = 0x12;
        if (g_193bc50 != 0) {
            runtime_gcWriteBarrier((uint64_t)&g_805c08) /* arguments inferred */;
            return (uint64_t)&g_805c08;
        }
        v21[8] = (uint64_t)&g_805c08;
        return (uint64_t)v21;
    }
    if (*(uint64_t*)v17 == 0) {
        v22 = *(uint64_t **)(*(uint64_t*)v7);
        v22[9] = 0x12;
        if (g_193bc50 != 0) {
            runtime_gcWriteBarrier((uint64_t)&g_805b8a) /* arguments inferred */;
            return (uint64_t)&g_805b8a;
        }
        v22[8] = (uint64_t)&g_805b8a;
        return (uint64_t)v22;
    }
    if (*(uint8_t*)v8 != 0 && v19 == 0) {
        v23 = *(uint64_t **)(*(uint64_t*)v7);
        v23[9] = 0x15;
        if (g_193bc50 != 0) {
            runtime_gcWriteBarrier((uint64_t)&g_80a1b1) /* arguments inferred */;
            return (uint64_t)&g_80a1b1;
        }
        v23[8] = (uint64_t)&g_80a1b1;
        return (uint64_t)v23;
    }
    uint64_t v24 = *(uint64_t*)v7;
    uint64_t *v25 = *(uint64_t **)v24;
    v25[9] = 0;
    if (g_193bc50 != 0) {
        v18 = runtime_gcWriteBarrierR9(v18, &rbx=v19, &rcx=v20, &r8=v24) /* arguments inferred */;
    } else {
        v25[8] = 0;
    }
    uint64_t v26 = v1 - 0x10;
    *(uint64_t*)v26 = v18;
    uint64_t v27 = v1 - 0x28;
    *(uint64_t*)v27 = v19;
    uint64_t *v28 = *(uint64_t **)v24;
    v28[7] = v20;
    if (g_193bc50 != 0) {
        runtime_gcWriteBarrierR9(v18, &r8=v24) /* arguments inferred */;
    } else {
        v28[6] = *(uint64_t*)v12;
    }
    tx2_internal_miniclient___Session__StartLogin(*(uint64_t*)(v24 + 0x228)) /* arguments inferred */;
    uint64_t *v29 = (uint64_t *)runtime_newobject(&g_7e61e0) /* arguments inferred */;
    *v29 = (uint64_t)main___app__doLogin_func1 /* 0x77dae0 */;
    if (g_193bc50 != 0) {
        v29 = (uint64_t *)runtime_gcWriteBarrierCX(v29) /* arguments inferred */;
    } else {
        v29[1] = *(uint64_t*)v7;
    }
    v29[3] = *(uint64_t*)v17;
    if (g_193bc50 != 0) {
        v29 = (uint64_t *)runtime_gcWriteBarrierCX(v29) /* arguments inferred */;
    } else {
        v29[2] = *(uint64_t*)v16;
    }
    v29[5] = *(uint64_t*)v27;
    if (g_193bc50 != 0) {
        v29 = (uint64_t *)runtime_gcWriteBarrierCX(v29) /* arguments inferred */;
    } else {
        v29[4] = *(uint64_t*)v26;
    }
    *(uint8_t*)(v29 + 6 /* 0x30 bytes */) = *(uint8_t*)v8;
    return runtime_newproc(v29) /* arguments inferred */;
}
