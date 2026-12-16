// assumes: go_internal_amd64 at 11 calls with inferred arguments
uint64_t main___app__doCreate(uint64_t rax) {
    extern uint32_t g_193bc50;
    uint64_t v8;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_77ddb4 + 8);
        v1 = unknown_rsp_77ddb4;
        v2 = unknown_r14_77ddb4;
        v3 = unknown_rbp_77ddb4;
    }
    *(uint64_t*)(v1 - 8) = v3;
    if (*(uint64_t*)(v4 + 0x228) == 0) {
        return main___app__noteOn(v4, &g_8160ab, 0x2c) /* arguments inferred */;
    }
    uint64_t v5 = v1 + 8;
    *(uint64_t*)v5 = v4;
    uint64_t v7;
    uint64_t v6 = main_getText(*(uint64_t*)(v4 + 0x70), &rbx=v7) /* arguments inferred */;
    if (v7 == 0) {
        v8 = *(uint64_t*)v5;
        uint64_t *v9 = *(uint64_t **)v8;
        v9[9] = 0x15;
        if (g_193bc50 != 0) {
            v8 = runtime_gcWriteBarrierDX(v8) /* arguments inferred */;
        } else {
            v9[8] = (uint64_t)&g_80a1c6;
        }
        return main___app__noteOn(v8, &g_8150f5, 0x27) /* arguments inferred */;
    }
    uint64_t v10 = *(uint64_t*)v5;
    uint64_t *v11 = *(uint64_t **)v10;
    v11[9] = 0;
    if (g_193bc50 != 0) {
        v6 = runtime_gcWriteBarrierDX(v6, &rbx=v7, &rcx=v10) /* arguments inferred */;
    } else {
        v11[8] = 0;
    }
    uint64_t *v12 = *(uint64_t **)v10;
    v12[0x3c] = v7;
    if (g_193bc50 != 0) {
        runtime_gcWriteBarrier(v6) /* arguments inferred */;
    } else {
        v12[0x3b] = v6;
    }
    uint64_t v13 = v1 - 0x18;
    *(uint64_t*)v13 = v7;
    uint64_t v14 = v1 - 0x10;
    *(uint64_t*)v14 = v6;
    *(uint64_t*)(v10 + 0x140) = v7;
    if (g_193bc50 != 0) {
        runtime_gcWriteBarrier(v6) /* arguments inferred */;
    } else {
        *(uint64_t*)(v10 + 0x138) = v6;
    }
    uint64_t v17;
    uint64_t v16;
    uint64_t v15 = time_Now(v6, &rbx=v17, &rcx=v16) /* arguments inferred */;
    uint64_t v18 = *(uint64_t*)v5;
    *(uint64_t*)(v18 + 0x148) = v15;
    *(uint64_t*)(v18 + 0x150) = v17;
    if (g_193bc50 != 0) {
        runtime_gcWriteBarrierCX(v15) /* arguments inferred */;
        v18 = unknown_rdx_77dd45;
    } else {
        *(uint64_t*)(v18 + 0x158) = v16;
    }
    uint64_t v19 = *(uint64_t*)(*(uint64_t*)v18 + 0x1f0);
    return tx2_internal_miniclient___Session__SendCreate(*(uint64_t*)(v18 + 0x228), *(uint64_t*)v14, *(uint64_t*)v13, (v19 - 1 > 2 ? 1 : v19), *(uint64_t*)(v18 + 0x128), 1) /* arguments inferred */;
}
