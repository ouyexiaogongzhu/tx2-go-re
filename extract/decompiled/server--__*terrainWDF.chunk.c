// assumes: go_internal_amd64 at 8 calls with inferred arguments
uint64_t tx2_internal_server___terrainWDF__chunk(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint32_t g_19d7cc0;
    uint64_t v27;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rcx;
    uint64_t v5 = rbx;
    uint64_t v6 = rax;
    uint128_t v7 = xmm15;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v6;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v6 = *(uint64_t*)(unknown_rsp_b51663 + 8);
        v5 = *(uint64_t*)(unknown_rsp_b51663 + 0x10);
        v4 = *(uint64_t*)(unknown_rsp_b51663 + 0x18);
        v1 = unknown_rsp_b51663;
        v2 = unknown_r14_b51663;
        v3 = unknown_rbp_b51663;
        v7 = unknown_xmm15_b51663;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v8 = v1 - 0x10;
    *(uint64_t*)v8 = 0;
    uint64_t v9 = v1 + 0x18;
    *(uint64_t*)v9 = v4;
    uint64_t v10 = v1 + 0x10;
    *(uint64_t*)v10 = v5;
    uint64_t v11 = v1 + 8;
    *(uint64_t*)v11 = v6;
    uint64_t v12 = v1 - 0x59;
    *(uint8_t*)v12 = 0;
    uint64_t v13 = v1 - 0x38;
    *(uint64_t*)v13 = 0;
    uint64_t v14 = v1 - 0x58;
    *(uint128_t*)v14 = v7;
    *(uint64_t*)v14 = v5;
    *(uint64_t*)(v1 - 0x50) = v4;
    uint64_t v15 = v6 + 0x20;
    uint32_t v16 = *(uint32_t*)v15;
    bool v17 = v16 == 0;
    *(uint32_t*)v15 = v17 ? 1 : v16;
    if (!v17) {
        uint64_t v18 = v1 - 0x30;
        *(uint64_t*)v18 = v15;
        sync___Mutex__lockSlow(v15, v5, v4) /* arguments inferred */;
        v15 = *(uint64_t*)v18;
        v6 = *(uint64_t*)v11;
        v7 = unknown_xmm15_b51520;
    }
    uint64_t v19 = v1 - 0x20;
    *(uint128_t*)v19 = v7;
    *(uint64_t*)v19 = (uint64_t)tx2_internal_server___terrainWDF__chunk_func1 /* 0xb51680 */;
    *(uint64_t*)(v1 - 0x18) = v15;
    *(uint64_t*)v8 = v19;
    *(uint8_t*)v12 = 1;
    uint64_t v20 = v1 - 0x48;
    *(uint128_t*)v20 = *(uint128_t*)v14;
    uint8_t v21;
    uint64_t v22 = runtime_mapaccess2(&g_c574a0, *(uint64_t*)(v6 + 0x28), v20, &rbx=v21) /* arguments inferred */;
    if (v21 != 0) {
        *(uint64_t*)v13 = *(uint64_t*)v22;
        *(uint8_t*)v12 = 0;
        uint64_t v23 = *(uint64_t*)(*(uint64_t*)v8);
        ((uint64_t (*)())v23)(v23) /* arguments inferred */;
        return *(uint64_t*)v13;
    }
    uint64_t v24 = tx2_internal_server___terrainWDF__readChunk(*(uint64_t*)v11, *(uint64_t*)v10, *(uint64_t*)v9) /* arguments inferred */;
    uint64_t v25 = v1 - 0x28;
    *(uint64_t*)v25 = v24;
    *(uint128_t*)v20 = *(uint128_t*)v14;
    uint64_t v26 = runtime_mapassign(&g_c574a0, *(uint64_t*)(*(uint64_t*)v11 + 0x28), v20) /* arguments inferred */;
    if (g_19d7cc0 != 0) {
        v27 = *(uint64_t*)v25;
        runtime_gcWriteBarrier(v27) /* arguments inferred */;
    } else {
        v27 = *(uint64_t*)v25;
        *(uint64_t*)v26 = v27;
    }
    *(uint64_t*)v13 = v27;
    *(uint8_t*)v12 = 0;
    uint64_t v28 = *(uint64_t*)(*(uint64_t*)v8);
    ((uint64_t (*)())v28)(v28) /* arguments inferred */;
    return *(uint64_t*)v13;
}
