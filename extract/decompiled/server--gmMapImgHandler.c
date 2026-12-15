// assumes: go_internal_amd64 at 8 calls with inferred arguments
uint64_t tx2_internal_server_gmMapImgHandler() {
    extern uint32_t g_19d7cc0;
    extern uint64_t g_197f5e0, g_197f5e8;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint128_t v4 = xmm15;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_9ffa75;
        v2 = unknown_r14_9ffa75;
        v3 = unknown_rbp_9ffa75;
        v4 = unknown_xmm15_9ffa75;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = v1 - 0x28;
    *(uint128_t*)v5 = v4;
    uint64_t v6 = v1 - 0x18;
    *(uint128_t*)v6 = v4;
    uint64_t v7 = g_197f5e8;
    *(uint64_t*)v5 = g_197f5e0;
    *(uint64_t*)(v1 - 0x20) = v7;
    *(uint64_t*)v6 = (uint64_t)&g_cd29db;
    *(uint64_t*)(v1 - 0x10) = 6;
    uint64_t v8 = path_filepath_Join(v5, 2, 2) /* arguments inferred */;
    uint64_t v9 = runtime_convTstring(v8) /* arguments inferred */;
    uint64_t v10 = v1 - 0x30;
    *(uint64_t*)v10 = v9;
    uint64_t v11 = runtime_newobject(&g_c6bfc0) /* arguments inferred */;
    uint64_t v12 = v1 - 0x38;
    *(uint64_t*)v12 = v11;
    *(uint64_t*)v11 = (uint64_t)&g_1012300;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierCX(v11) /* arguments inferred */;
    } else {
        *(uint64_t*)(v11 + 8) = *(uint64_t*)v10;
    }
    uint64_t *v13 = (uint64_t *)runtime_newobject(&g_c6f3c0) /* arguments inferred */;
    *v13 = (uint64_t)tx2_internal_server_gmMapImgHandler_func1 /* 0x9ffa80 */;
    v13[1] = (uint64_t)&g_1011ca0;
    if (g_19d7cc0 != 0) {
        v13 = (uint64_t *)runtime_gcWriteBarrierDX(v13) /* arguments inferred */;
    } else {
        v13[2] = *(uint64_t*)v12;
    }
    return net_http_StripPrefix(&g_cd7184, 0xb, &g_1012320, v13) /* arguments inferred */;
}
