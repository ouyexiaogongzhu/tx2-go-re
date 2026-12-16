// assumes: go_internal_amd64 at 17 calls with inferred arguments
uint64_t main___app__setupSession(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    extern uint32_t g_193bc50;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    uint64_t v6 = rcx;
    uint64_t v7 = rdi;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v6;
        *(uint64_t*)(v1 + 0x20) = v7;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_777d78 + 8);
        v4 = *(uint64_t*)(unknown_rsp_777d78 + 0x10);
        v6 = *(uint64_t*)(unknown_rsp_777d78 + 0x18);
        v7 = *(uint64_t*)(unknown_rsp_777d78 + 0x20);
        v1 = unknown_rsp_777d78;
        v2 = unknown_r14_777d78;
        v3 = unknown_rbp_777d78;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 0x10) = v4;
    uint64_t v8 = v1 + 8;
    *(uint64_t*)v8 = v5;
    uint64_t v9;
    uint64_t v10 = tx2_internal_miniclient_New(v4, v6, v7, v7, &rbx=v9) /* arguments inferred */;
    if (v9 != 0) {
        uint64_t v11 = ((uint64_t (*)())*(uint64_t*)(v9 + 0x18))(/* unknown arguments */);
        uint64_t v12;
        uint64_t v13 = runtime_concatstring2(0, &g_80f8d0, 0x1a, v11, &rbx=v12) /* arguments inferred */;
        uint64_t *v14 = *(uint64_t **)(*(uint64_t*)v8);
        v14[9] = v12;
        if (g_193bc50 != 0) {
            runtime_gcWriteBarrier(v13) /* arguments inferred */;
        } else {
            v14[8] = v13;
        }
        return v13;
    }
    uint64_t *v15 = *(uint64_t **)v8;
    if (g_193bc50 != 0) {
        runtime_gcWriteBarrier(v10) /* arguments inferred */;
    } else {
        v15[0x45] = v10;
    }
    uint64_t v16 = v1 - 0x10;
    *(uint64_t*)v16 = v10;
    if (g_193bc50 != 0) {
        runtime_gcWriteBarrier(v10) /* arguments inferred */;
    } else {
        *(uint64_t*)(*v15) = v10;
    }
    uint64_t v17 = runtime_newobject(&g_7d51c0) /* arguments inferred */;
    *(uint64_t*)v17 = (uint64_t)main___app__setupSession_func1 /* 0x777fe0 */;
    if (g_193bc50 != 0) {
        v17 = runtime_gcWriteBarrierCX(v17) /* arguments inferred */;
    } else {
        *(uint64_t*)(v17 + 8) = *(uint64_t*)v16;
    }
    runtime_newproc(v17) /* arguments inferred */;
    uint64_t *v18 = (uint64_t *)runtime_newobject(&g_7db900) /* arguments inferred */;
    *v18 = (uint64_t)main___app__setupSession_func2 /* 0x777f00 */;
    if (g_193bc50 != 0) {
        uint64_t v19 = runtime_gcWriteBarrierCX(v18) /* arguments inferred */;
        v18 = (uint64_t *)runtime_gcWriteBarrierDX(v19) /* arguments inferred */;
    } else {
        v18[1] = *(uint64_t*)v16;
        v18[2] = *(uint64_t*)v8;
    }
    runtime_newproc(v18) /* arguments inferred */;
    uint64_t v20 = runtime_newobject(&g_7d51c0) /* arguments inferred */;
    *(uint64_t*)v20 = (uint64_t)main___app__setupSession_func3 /* 0x777da0 */;
    if (g_193bc50 != 0) {
        v20 = runtime_gcWriteBarrierCX(v20) /* arguments inferred */;
    } else {
        *(uint64_t*)(v20 + 8) = *(uint64_t*)v16;
    }
    return runtime_newproc(v20) /* arguments inferred */;
}
