// assumes: go_internal_amd64 at 6 calls with inferred arguments
uint64_t main_main_func1() {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_625ff0;
        v2 = unknown_r14_625ff0;
        v3 = unknown_rbp_625ff0;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5;
    uint64_t v4 = runtime_gorecover(v1 + 8, &rbx=v5) /* arguments inferred */;
    if (v4 == 0) return v4;
    uint64_t v6 = v1 - 0x38;
    *(uint64_t*)v6 = v4;
    uint64_t v7 = v1 - 0x30;
    *(uint64_t*)v7 = v5;
    uint64_t v8 = runtime_debug_Stack(v4) /* arguments inferred */;
    uint64_t v9 = v1 - 0x28;
    *(uint128_t*)v9 = unknown_xmm15_625f74;
    uint64_t v10 = v1 - 0x18;
    *(uint128_t*)v10 = unknown_xmm15_625f74;
    *(uint64_t*)v9 = *(uint64_t*)v6;
    *(uint64_t*)(v1 - 0x20) = *(uint64_t*)v7;
    uint64_t v11 = runtime_convTslice(v8) /* arguments inferred */;
    *(uint64_t*)v10 = (uint64_t)&g_64b5a0;
    *(uint64_t*)(v1 - 0x10) = v11;
    uint64_t v12 = fmt_Sprintf(&g_69f903, 0x1b, v9, 2, 2) /* arguments inferred */;
    return main_messageBox(0, v12) /* arguments inferred */;
}
