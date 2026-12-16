// assumes: go_internal_amd64 at 10 calls with inferred arguments; 2 stores overwritten before any read not shown
uint64_t main_sendShutdown(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rcx;
    uint64_t v6 = rdi;
    uint128_t v7 = xmm15;
    uint64_t v8 = rbx;
    while (v1 - 0x88 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v8;
        *(uint64_t*)(v1 + 0x18) = v5;
        *(uint64_t*)(v1 + 0x20) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_525944 + 8);
        v8 = *(uint64_t*)(unknown_rsp_525944 + 0x10);
        v5 = *(uint64_t*)(unknown_rsp_525944 + 0x18);
        v6 = *(uint64_t*)(unknown_rsp_525944 + 0x20);
        v1 = unknown_rsp_525944;
        v2 = unknown_r14_525944;
        v3 = unknown_rbp_525944;
        v7 = unknown_xmm15_525944;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 8) = v4;
    uint64_t v9 = v1 - 0x10;
    *(uint64_t*)v9 = 0;
    uint64_t v10 = v1 + 0x18;
    *(uint64_t*)v10 = v5;
    uint64_t v11 = v1 + 0x20;
    *(uint64_t*)v11 = v6;
    uint64_t v12 = v1 - 0x81;
    *(uint8_t*)v12 = 0;
    uint64_t v13 = v1 - 0x80;
    *(uint64_t*)v13 = 0;
    uint64_t v14 = v1 - 0x48;
    *(uint128_t*)v14 = v7;
    *(uint128_t*)(v1 - 0x108) = *(uint128_t*)&g_597ba0;
    *(uint128_t*)(v1 - 0xf8) = *(uint128_t*)&g_597bb0;
    *(uint128_t*)(v1 - 0xe8) = *(uint128_t*)&g_597bc0;
    *(uint128_t*)(v1 - 0xd8) = *(uint128_t*)&g_597bd0;
    uint64_t v17;
    uint64_t v16;
    uint64_t v15 = tx2_internal_cluster_Dial(0, 0, v4, v8, 0, 0, 0, 0, v8, &rbx=v17, &rcx=v16) /* arguments inferred */;
    if (v17 != 0) {
        *(uint64_t*)v13 = 0;
        *(uint64_t*)v14 = v17;
        *(uint64_t*)(v1 - 0x40) = v16;
        return *(uint64_t*)v13;
    }
    uint64_t v18 = v1 - 0x58;
    *(uint64_t*)v18 = v15;
    uint64_t v19 = v1 - 0x38;
    *(uint128_t*)v19 = unknown_xmm15_5255f7;
    *(uint64_t*)v19 = (uint64_t)main_sendShutdown_func1 /* 0x525980 */;
    *(uint64_t*)(v1 - 0x30) = v15;
    *(uint64_t*)v9 = v19;
    *(uint8_t*)v12 = 1;
    uint64_t v20;
    tx2_internal_cluster___Node__Services(v15, &rbx=v20) /* arguments inferred */;
    uint64_t v21 = v1 - 0x60;
    *(uint64_t*)v21 = v20;
    uint64_t v22 = runtime_makeslice(&g_5373e0, 0, 0x10) /* arguments inferred */;
    uint64_t v23 = v1 - 0x28;
    uint64_t v24 = v1 - 0x20;
    *(uint128_t*)v24 = unknown_xmm15_525664;
    *(uint64_t*)v23 = v22;
    uint64_t v25 = v1 - 0x18;
    *(uint64_t*)v25 = 0x10;
    *(uint64_t*)v24 = 1;
    *(uint8_t*)v22 = 0x30;
    uint64_t v26 = *(uint64_t*)v21 - 1;
    uint64_t v27 = *(uint64_t*)v11;
    if ((int64_t)v27 > 0xffff) v27 = 0xffff;
    uint64_t v28 = v1 - 0x70;
    *(uint64_t*)v28 = v27;
    uint64_t v29 = v1 - 0x78;
    *(uint64_t*)v29 = (int64_t)v26 < 0 ? 0 : v26;
    uint64_t v30 = *(uint64_t*)v24;
    uint64_t v31 = *(uint64_t*)v23;
    uint64_t v32 = v30 + 2;
    if (*(uint64_t*)v25 < v32) {
        uint64_t v33;
        v31 = runtime_growslice(&g_5373e0, v31, v30, *(uint64_t*)v25, v32, v30, &rbx=v30, &rcx=v33) /* arguments inferred */;
        *(uint64_t*)v25 = v33;
        *(uint64_t*)v23 = v31;
        v27 = *(uint64_t*)v28;
    }
    *(uint64_t*)v24 = v30 + 2;
    *(uint16_t*)(v31 + v30) = __rotate_left16((uint16_t)v27, 8);
    uint64_t v34 = *(uint64_t*)v24;
    uint64_t v35 = v34 + v27;
    *(uint64_t*)v21 = v35;
    uint64_t v36 = *(uint64_t*)v25;
    uint64_t v37 = *(uint64_t*)v23;
    if (v36 < v35) {
        uint64_t v38 = v1 - 0x68;
        *(uint64_t*)v38 = v34;
        v37 = runtime_growslice(&g_5373e0, v37, v34, v36, v35, &rcx=v36) /* arguments inferred */;
        v34 = *(uint64_t*)v38;
        v27 = *(uint64_t*)v28;
    }
    uint64_t v39 = v1 - 0x68;
    *(uint64_t*)v39 = v36;
    uint64_t v40 = v1 - 0x50;
    *(uint64_t*)v40 = v37;
    runtime_memmove(v37 + v34, *(uint64_t*)v10, v27) /* arguments inferred */;
    *(uint64_t*)v24 = *(uint64_t*)v21;
    *(uint64_t*)v25 = *(uint64_t*)v39;
    *(uint64_t*)v23 = *(uint64_t*)v40;
    uint64_t v42;
    uint64_t v41 = tx2_internal_cluster___Node__Send(*(uint64_t*)v18, *(uint64_t*)v40, *(uint64_t*)v21, *(uint64_t*)v39, &rbx=v42) /* arguments inferred */;
    if (v41 == 0) {
        *(uint64_t*)v13 = *(uint64_t*)v29;
        *(uint128_t*)v14 = unknown_xmm15_52580e;
        *(uint8_t*)v12 = 0;
        uint64_t v43 = *(uint64_t*)(*(uint64_t*)v9);
        ((uint64_t (*)())v43)(v43) /* arguments inferred */;
        return *(uint64_t*)v13;
    }
    *(uint64_t*)v13 = 0;
    *(uint64_t*)v14 = v41;
    *(uint64_t*)(v1 - 0x40) = v42;
    *(uint8_t*)v12 = 0;
    uint64_t v44 = *(uint64_t*)(*(uint64_t*)v9);
    ((uint64_t (*)())v44)(v44) /* arguments inferred */;
    return *(uint64_t*)v13;
}
