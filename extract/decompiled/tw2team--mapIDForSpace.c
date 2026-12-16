// assumes: go_internal_amd64 at 3 calls with inferred arguments
uint64_t main_mapIDForSpace(uint64_t rax, uint64_t rbx) {
    uint64_t v18;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint32_t v4 = rbx;
    uint64_t v5 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v5;
        *(uint32_t*)(v1 + 0x10) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_50b540 + 8);
        v4 = *(uint32_t*)(unknown_rsp_50b540 + 0x10);
        v1 = unknown_rsp_50b540;
        v2 = unknown_r14_50b540;
        v3 = unknown_rbp_50b540;
    }
    uint64_t v6 = v1 - 8;
    *(uint64_t*)v6 = v3;
    uint64_t v7 = v1 + 0x10;
    *(uint32_t*)v7 = v4;
    uint64_t v8;
    uint64_t v9 = tx2_internal_cluster___Node__ServiceOf(v5, 2, &rbx=v8) /* arguments inferred */;
    if (v8 == 0) return 0;
    uint64_t v10 = 0;
    while (true) {
        uint64_t v11 = v1 - 0x58;
        uint64_t v12 = v1 - 0x78;
        *(uint64_t*)v12 = v6;
        uint64_t v13;
        uint64_t v14 = sub_46249a(v9, &rbx=v13) /* arguments inferred */;
        v6 = *(uint64_t*)v12;
        uint32_t *v15 = *(uint32_t **)(v1 - 0x30);
        uint64_t v16 = *(uint64_t*)(v1 - 0x28);
        uint32_t v17 = *(uint32_t*)v7;
        v18 = 0;
        while ((int64_t)v18 < (int64_t)v16) {
            if (v15[v18] == v17) return *(uint32_t*)v11;
            v18 = v18 + 1;
        }
        v10 = v10 + 1;
        if ((int64_t)v13 <= (int64_t)v10) return 0;
        v9 = v14 + 0x50;
    }
}
