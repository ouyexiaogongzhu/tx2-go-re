// assumes: go_internal_amd64 at 6 calls with inferred arguments
uint64_t main___app__setupSession_func3() {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack(/* unknown arguments */);
        v1 = unknown_rsp_777e80;
        v2 = unknown_r14_777e80;
        v3 = unknown_rbp_777e80;
        v4 = unknown_rdx_777e80;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = v1 - 0x10;
    *(uint64_t*)v5 = 0;
    uint64_t v6 = v1 - 0x49;
    *(uint8_t*)v6 = 0;
    uint64_t v7 = v1 - 0x48;
    *(uint64_t*)v7 = *(uint64_t*)(v4 + 8);
    uint64_t v8 = time_NewTicker(0x4c4b400) /* arguments inferred */;
    uint64_t v9 = v1 - 0x38;
    *(uint128_t*)v9 = unknown_xmm15_777dd7;
    *(uint64_t*)v9 = (uint64_t)main___app__setupSession_func3_1 /* 0x777ea0 */;
    *(uint64_t*)(v1 - 0x30) = v8;
    *(uint64_t*)v5 = v9;
    *(uint8_t*)v6 = 1;
    uint64_t v10 = *(uint64_t*)v8;
    uint64_t v11 = v1 - 0x40;
    *(uint64_t*)v11 = v10;
    uint64_t v12 = v1 - 0x28;
    *(uint128_t*)v12 = unknown_xmm15_777dd7;
    *(uint64_t*)(v1 - 0x18) = 0;
    while (true) {
        uint64_t v14;
        uint8_t v13 = runtime_chanrecv2(v10, v12, &rbx=v14) /* arguments inferred */;
        if (v13 == 0) break;
        *(uint64_t*)v12 = 0;
        *(uint128_t*)(v1 - 0x20) = unknown_xmm15_777e25;
        if ((uint8_t)tx2_internal_miniclient___Session__isInWorld(*(uint64_t*)v7, /*?*/ v14) /* arguments inferred */ != 0) tx2_internal_miniclient___Session__SendAvatarUpdate(*(uint64_t*)v7) /* arguments inferred */;
        v10 = *(uint64_t*)v11;
    }
    *(uint8_t*)v6 = 0;
    uint64_t v15 = *(uint64_t*)(*(uint64_t*)v5);
    return ((uint64_t (*)())v15)(v15) /* arguments inferred */;
}
