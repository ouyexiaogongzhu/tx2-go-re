// assumes: go_internal_amd64 at 7 calls with inferred arguments
uint64_t main___wsClient__send(uint64_t rax, uint64_t rbx) {
    uint64_t v6;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    while (true) {
        v6 = v1 - 0x10;
        if (v6 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_8800a1 + 8);
        v5 = *(uint64_t*)(unknown_rsp_8800a1 + 0x10);
        v1 = unknown_rsp_8800a1;
        v2 = unknown_r14_8800a1;
        v3 = unknown_rbp_8800a1;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)v6 = 0;
    uint64_t v7 = v1 + 8;
    *(uint64_t*)v7 = v4;
    uint64_t v8 = v1 - 0x61;
    *(uint8_t*)v8 = 0;
    uint64_t v11;
    uint64_t v10;
    uint64_t v9 = encoding_json_Marshal(&g_8af4e0, v5, &rbx=v11, &rdi=v10) /* arguments inferred */;
    if (v10 != 0) return v9;
    uint64_t v12 = *(uint64_t*)v7;
    uint64_t v13 = v12 + 0x10;
    uint32_t v14 = *(uint32_t*)v13;
    bool v15 = v14 == 0;
    *(uint32_t*)v13 = v15 ? 1 : v14;
    if (!v15) {
        uint64_t v16 = v1 - 0x28;
        *(uint64_t*)v16 = v9;
        *(uint64_t*)(v1 - 0x60) = v11;
        uint64_t v17 = v1 - 0x38;
        *(uint64_t*)v17 = v13;
        sync___Mutex__lockSlow(v13) /* arguments inferred */;
        v13 = *(uint64_t*)v17;
        v9 = *(uint64_t*)v16;
        v12 = *(uint64_t*)v7;
    }
    uint64_t v18 = v1 - 0x20;
    *(uint128_t*)v18 = unknown_xmm15_87ff89;
    *(uint64_t*)v18 = (uint64_t)main___wsClient__send_func1 /* 0x8800c0 */;
    *(uint64_t*)(v1 - 0x18) = v13;
    *(uint64_t*)v6 = v18;
    *(uint8_t*)v8 = 1;
    uint64_t v19 = v1 - 0x30;
    *(uint64_t*)v19 = *(uint64_t*)v12;
    uint64_t v20 = runtime_slicebytetostring(v1 - 0x58, v9) /* arguments inferred */;
    uint64_t v21 = runtime_stringtoslicebyte(0, v20) /* arguments inferred */;
    uint64_t v22 = main___wsConn__writeFrame(*(uint64_t*)v19, 1, v21) /* arguments inferred */;
    *(uint8_t*)v8 = 0;
    return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v6))(v22) /* arguments inferred */;
}
