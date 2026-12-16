// assumes: go_internal_amd64 at 9 calls with inferred arguments
uint64_t main___app__doLogin_func1() {
    uint64_t v21;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack(/* unknown arguments */);
        v1 = unknown_rsp_77dbe4;
        v2 = unknown_r14_77dbe4;
        v3 = unknown_rbp_77dbe4;
        v4 = unknown_rdx_77dbe4;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = *(uint64_t*)(v4 + 0x10);
    uint64_t v6 = v1 - 0x28;
    *(uint64_t*)v6 = v5;
    uint64_t v7 = *(uint64_t*)(v4 + 0x18);
    uint64_t v8 = v1 - 0x48;
    *(uint64_t*)v8 = v7;
    uint64_t v9 = *(uint64_t*)(v4 + 0x20);
    uint64_t v10 = v1 - 0x20;
    *(uint64_t*)v10 = v9;
    uint64_t v11 = *(uint64_t*)(v4 + 0x28);
    uint64_t v12 = v1 - 0x40;
    *(uint64_t*)v12 = v11;
    uint8_t v13 = *(uint8_t*)(v4 + 0x30);
    uint64_t v14 = v1 - 0x49;
    *(uint8_t*)v14 = v13;
    uint64_t v15 = v1 - 0x18;
    *(uint64_t*)v15 = *(uint64_t*)(v4 + 8);
    uint64_t v16 = time_Now(v5, v9, v7, v13, v11) /* arguments inferred */;
    uint64_t v19;
    uint64_t v18;
    uint64_t v17 = time_Time_Add(v16, &rbx=v19, &rcx=v18) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x30) = v17;
    *(uint64_t*)(v1 - 0x38) = v19;
    *(uint64_t*)(v1 - 0x10) = v18;
    while (true) {
        uint64_t v20 = time_Now(v17) /* arguments inferred */;
        v21 = time_Time_Before(v20) /* arguments inferred */;
        if ((uint8_t)v21 == 0) break;
        if ((uint32_t)tx2_internal_miniclient___Session__channelKey(*(uint64_t*)(*(uint64_t*)v15 + 0x228)) /* arguments inferred */ != 0) {
            time_Sleep(0x7270e00) /* arguments inferred */;
            return tx2_internal_miniclient___Session__SendAccountLogin(*(uint64_t*)(*(uint64_t*)v15 + 0x228), *(uint64_t*)v6, *(uint64_t*)v8, *(uint64_t*)v10, *(uint64_t*)v12, *(uint8_t*)v14) /* arguments inferred */;
        }
        v17 = time_Sleep(0x5f5e100) /* arguments inferred */;
    }
    return v21;
}
