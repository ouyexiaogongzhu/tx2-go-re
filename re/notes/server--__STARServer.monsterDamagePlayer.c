// assumes: go_internal_amd64 at 7 calls with inferred arguments
uint64_t tx2_internal_server___Server__monsterDamagePlayer(uint64_t rax, uint64_t rbx, uint64_t *rcx, uint64_t rdi) {
    extern uint8_t g_19d6b91;
    uint64_t v18;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t *v4 = rcx;
    uint64_t v5 = rbx;
    uint64_t v6 = rax;
    uint64_t v7 = rdi;
    uint128_t v8 = xmm15;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v6;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = (uint64_t)v4;
        *(uint32_t*)(v1 + 0x20) = v7;
        runtime_morestack_noctxt(/* unknown arguments */);
        v6 = *(uint64_t*)(unknown_rsp_a44fa6 + 8);
        v5 = *(uint64_t*)(unknown_rsp_a44fa6 + 0x10);
        v4 = *(uint64_t **)(unknown_rsp_a44fa6 + 0x18);
        v7 = *(uint32_t*)(unknown_rsp_a44fa6 + 0x20);
        v1 = unknown_rsp_a44fa6;
        v2 = unknown_r14_a44fa6;
        v3 = unknown_rbp_a44fa6;
        v8 = unknown_xmm15_a44fa6;
    }
    *(uint64_t*)(v1 - 8) = v3;
    if (v4 == 0) return 0;
    uint64_t v9 = v1 + 0x10;
    *(uint64_t*)v9 = v5;
    uint64_t v10 = v1 + 0x18;
    *(uint64_t*)v10 = (uint64_t)v4;
    uint64_t v11 = v1 - 0x20;
    *(uint64_t*)v11 = v6;
    uint64_t v12 = v4[0x2b];
    if ((int64_t)v12 < 1) {
        uint64_t v13 = v1 + 0x20;
        *(uint32_t*)v13 = v7;
        uint64_t v14 = tx2_internal_server_maxHPOfEntry(v4, v5, v4, v7) /* arguments inferred */;
        v12 = (int64_t)v14 < 1 ? 1 : v14;
        v4 = *(uint64_t **)v10;
        v5 = *(uint64_t*)v9;
        v7 = *(uint32_t*)v13;
        v6 = *(uint64_t*)v11;
        v8 = unknown_xmm15_a44e2d;
    }
    if ((int64_t)v12 <= 1 && g_19d6b91 == 0) return 0;
    uint32_t v15 = v7;
    uint32_t v16 = v15 < 1 ? 1 : v15;
    if (g_19d6b91 == 0) {
        uint64_t v17 = v12 - 1;
        v18 = (uint64_t)((int64_t)v16 > (int64_t)v17 ? (uint32_t)v17 : v16);
    } else {
        v18 = (uint64_t)((int64_t)v12 < (int64_t)v16 ? (uint32_t)v12 : v16);
    }
    uint32_t v19 = v18;
    uint64_t v20 = v1 - 0x24;
    *(uint32_t*)v20 = v19;
    v4[0x2b] = v12 - v19;
    if (v5 != 0) {
        uint64_t v21 = v1 - 0x18;
        *(uint128_t*)v21 = v8;
        uint64_t v22 = *(uint64_t*)(v5 + 0x10);
        uint64_t v23 = runtime_convTstring(*(uint64_t*)(v5 + 8), v22, v22, v18) /* arguments inferred */;
        *(uint64_t*)v21 = (uint64_t)&g_c42c20;
        *(uint64_t*)(v1 - 0x10) = v23;
        uint64_t v24;
        uint64_t v25 = fmt_Sprintf(&g_cdad24, 0xd, v21, 1, 1, &rbx=v24) /* arguments inferred */;
        uint64_t *v26 = *(uint64_t **)v10;
        tx2_internal_server___Server__wearEquipOnHit(*(uint64_t*)v11, v26[2], v26, *(uint64_t*)(*(uint64_t*)v9 + 0x18), v25, /*?*/ v24) /* arguments inferred */;
        v6 = *(uint64_t*)v11;
        v4 = *(uint64_t **)v10;
        v18 = *(uint32_t*)v20;
    }
    uint64_t *v27 = v4 + 0x2b /* 0x158 bytes */;
    if ((int64_t)*v27 > 0) {
        tx2_internal_server___Server__pushCombatOnHitBy(v6, v4[2], v4[3], v18) /* arguments inferred */;
    } else {
        *v27 = 0;
        tx2_internal_server___Server__playerDie(v6, v4[2], v4, &g_cd9697, 0xc) /* arguments inferred */;
    }
    return *(uint32_t*)v20;
}
