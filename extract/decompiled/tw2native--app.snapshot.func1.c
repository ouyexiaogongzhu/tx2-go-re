// assumes: go_internal_amd64 at 8 calls with inferred arguments
uint64_t main___app__snapshot_func1(uint64_t rax, uint64_t rbx) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    uint64_t v6 = rdx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        runtime_morestack(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_77ed78 + 8);
        v5 = *(uint64_t*)(unknown_rsp_77ed78 + 0x10);
        v1 = unknown_rsp_77ed78;
        v2 = unknown_r14_77ed78;
        v3 = unknown_rbp_77ed78;
        v6 = unknown_rdx_77ed78;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v7 = v1 + 8;
    *(uint64_t*)v7 = v4;
    *(uint64_t*)(v1 + 0x10) = v5;
    uint64_t v8 = *(uint64_t*)(v6 + 8);
    uint64_t v9 = v1 - 0x18;
    *(uint64_t*)v9 = v8;
    uint64_t v10 = time_Now(v4, v5, v8) /* arguments inferred */;
    uint64_t v12;
    uint64_t v13;
    uint64_t v11 = time_Time_Add(v10, &rbx=v12, &rcx=v13) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x20) = v11;
    *(uint64_t*)(v1 - 0x28) = v12;
    *(uint64_t*)(v1 - 0x10) = v13;
    do {
        uint64_t v14 = time_Now(v11) /* arguments inferred */;
        if ((uint8_t)time_Time_Before(v14) /* arguments inferred */ == 0) return 0;
        main___app__render(*(uint64_t*)v9) /* arguments inferred */;
        uint64_t v15 = time_Sleep(0x2625a00) /* arguments inferred */;
        v11 = ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v7))(v15) /* arguments inferred */;
    } while ((uint8_t)v11 == 0);
    return 1;
}
