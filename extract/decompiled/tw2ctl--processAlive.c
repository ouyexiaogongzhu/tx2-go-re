// assumes: go_internal_amd64 at 5 calls with inferred arguments
uint64_t main_processAlive(uint64_t rax) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_524153 + 8);
        v1 = unknown_rsp_524153;
        v2 = unknown_r14_524153;
        v3 = unknown_rbp_524153;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = v1 - 0x10;
    *(uint64_t*)v5 = 0;
    uint64_t v6 = v1 - 0x21;
    *(uint8_t*)v6 = 0;
    uint64_t v7 = v1 - 0x22;
    *(uint8_t*)v7 = 0;
    uint64_t v8;
    uint64_t v9 = syscall_OpenProcess(0x100000, 0, v4, &rbx=v8) /* arguments inferred */;
    if (v8 != 0) {
        *(uint8_t*)v7 = 0;
        return 0;
    }
    uint64_t v10 = v1 - 0x20;
    *(uint128_t*)v10 = unknown_xmm15_524098;
    *(uint64_t*)v10 = (uint64_t)main_processAlive_func1 /* 0x524180 */;
    *(uint64_t*)(v1 - 0x18) = v9;
    *(uint64_t*)v5 = v10;
    *(uint8_t*)v6 = 1;
    uint64_t v11;
    uint32_t v12 = syscall_WaitForSingleObject(v9, 0x64, v10, &rbx=v11) /* arguments inferred */;
    if (v11 == 0) {
        *(uint8_t*)v7 = v12 == 0x102;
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
