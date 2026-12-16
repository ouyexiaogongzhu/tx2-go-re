// assumes: go_internal_amd64 at 5 calls with inferred arguments
uint64_t main___wsConn__Close(uint32_t *rax) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint32_t *v4 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = (uint64_t)v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint32_t **)(unknown_rsp_881f32 + 8);
        v1 = unknown_rsp_881f32;
        v2 = unknown_r14_881f32;
        v3 = unknown_rbp_881f32;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = v1 + 8;
    *(uint64_t*)v5 = (uint64_t)v4;
    uint32_t *v6 = v4 + 6 /* 0x18 bytes */;
    uint32_t v7 = *v6;
    bool v8 = v7 == 0;
    *v6 = v8 ? 1 : v7;
    if (!v8) {
        uint64_t v9 = v1 - 0x10;
        *(uint64_t*)v9 = (uint64_t)v6;
        sync___Mutex__lockSlow(v6) /* arguments inferred */;
        v6 = *(uint32_t **)v9;
        v4 = *(uint32_t **)v5;
    }
    uint32_t *v10 = v4 + 8 /* 0x20 bytes */;
    if (*(uint8_t*)v10 == 0) {
        *(uint8_t*)v10 = 1;
        uint32_t *v11 = v4 + 6 /* 0x18 bytes */;
        uint32_t v12 = *v11;
        *v11 = v12 - 1;
        uint32_t v13 = v12 - 1;
        if (v13 != 0) {
            sync___Mutex__unlockSlow(v6, v13, v4) /* arguments inferred */;
            v4 = *(uint32_t **)v5;
        }
        return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v4 + 0x18))(*(uint64_t*)(v4 + 2 /* 8 bytes */)) /* arguments inferred */;
    }
    uint32_t *v14 = v4 + 6 /* 0x18 bytes */;
    uint32_t v15 = *v14;
    *v14 = v15 - 1;
    uint32_t v16 = v15 - 1;
    if (v16 == 0) return (uint64_t)v6;
    return sync___Mutex__unlockSlow(v6, v16, v4) /* arguments inferred */;
}
