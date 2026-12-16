// assumes: go_internal_amd64 at 5 calls with inferred arguments
uint64_t main_procAlive(uint64_t rax) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_51db64 + 8);
        v1 = unknown_rsp_51db64;
        v2 = unknown_r14_51db64;
        v3 = unknown_rbp_51db64;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = v1 - 0x10;
    *(uint64_t*)v5 = 0;
    uint64_t v6 = v1 - 0x21;
    *(uint8_t*)v6 = 0;
    uint64_t v7 = v1 - 0x22;
    *(uint8_t*)v7 = 0;
    if ((int64_t)v4 <= 0) {
        *(uint8_t*)v7 = 0;
        return 0;
    }
    uint64_t v9;
    uint64_t v8 = syscall_OpenProcess(0x100000, 0, v4, &rbx=v9) /* arguments inferred */;
    if (v9 != 0) {
        *(uint8_t*)v7 = 0;
        return 0;
    }
    uint64_t v10 = v1 - 0x20;
    *(uint128_t*)v10 = unknown_xmm15_51daa1;
    *(uint64_t*)v10 = (uint64_t)main_procAlive_func1 /* 0x51db80 */;
    *(uint64_t*)(v1 - 0x18) = v8;
    *(uint64_t*)v5 = v10;
    *(uint8_t*)v6 = 1;
    uint64_t v12;
    uint32_t v11 = syscall_WaitForSingleObject(v8, 0, v10, &rbx=v12) /* arguments inferred */;
    if (v12 == 0) {
        *(uint8_t*)v7 = v11 == 0x102;
        *(uint8_t*)v6 = 0;
        uint64_t v13 = *(uint64_t*)(*(uint64_t*)v5);
        ((uint64_t (*)())v13)(v13) /* arguments inferred */;
        return *(uint8_t*)v7;
    }
    *(uint8_t*)v7 = 0;
    *(uint8_t*)v6 = 0;
    uint64_t v14 = *(uint64_t*)(*(uint64_t*)v5);
    ((uint64_t (*)())v14)(v14) /* arguments inferred */;
    return *(uint8_t*)v7;
}
