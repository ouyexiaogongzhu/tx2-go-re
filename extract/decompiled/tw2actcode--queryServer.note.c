struct s_8c5200_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
struct s_8c5200_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c5200_3 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
// assumes: go_internal_amd64 at 17 calls with inferred arguments; the return value is not shown: every call in the image (4 sites) overwrites the result registers before reading them
void main___queryServer__note(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    extern uint32_t g_de8f20;
    uint8_t v29;
    uint64_t v9;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdi;
    uint64_t v5 = rcx;
    uint64_t v6 = rbx;
    uint64_t v7 = rax;
    uint128_t v8 = xmm15;
    while (true) {
        v9 = v1 - 0x98;
        if (v9 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v7;
        *(uint64_t*)(v1 + 0x10) = v6;
        *(uint64_t*)(v1 + 0x18) = v5;
        *(uint64_t*)(v1 + 0x20) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v7 = *(uint64_t*)(unknown_rsp_8c552a + 8);
        v6 = *(uint64_t*)(unknown_rsp_8c552a + 0x10);
        v5 = *(uint64_t*)(unknown_rsp_8c552a + 0x18);
        v4 = *(uint64_t*)(unknown_rsp_8c552a + 0x20);
        v1 = unknown_rsp_8c552a;
        v2 = unknown_r14_8c552a;
        v3 = unknown_rbp_8c552a;
        v8 = unknown_xmm15_8c552a;
    }
    uint64_t v10 = v1 - 8;
    *(uint64_t*)v10 = v3;
    uint64_t v11 = v1 - 0x10;
    *(uint64_t*)v11 = 0;
    uint64_t v12 = v1 + 0x20;
    *(uint64_t*)v12 = v4;
    uint64_t v13 = v1 + 0x18;
    *(uint64_t*)v13 = v5;
    uint64_t v14 = v1 - 0x88;
    *(uint64_t*)v14 = v6;
    uint64_t v15 = v1 - 0xe1;
    *(uint8_t*)v15 = 0;
    uint64_t v16 = v7 + 0x1c;
    uint32_t v17 = *(uint32_t*)v16;
    bool v18 = v17 == 0;
    *(uint32_t*)v16 = v18 ? 1 : v17;
    if (!v18) {
        uint64_t v19 = v1 - 0xb8;
        *(uint64_t*)v19 = v16;
        sync___Mutex__lockSlow(v16, v6, v5, v4, v18) /* arguments inferred */;
        v16 = *(uint64_t*)v19;
        v8 = unknown_xmm15_8c5276;
    }
    uint64_t v20 = v1 - 0x80;
    *(uint128_t*)v20 = v8;
    *(uint64_t*)v20 = (uint64_t)main___queryServer__note_func1 /* 0x8c5560 */;
    *(uint64_t*)(v1 - 0x78) = v16;
    *(uint64_t*)v11 = v20;
    *(uint8_t*)v15 = 1;
    uint64_t v22;
    uint64_t v21;
    uint64_t v23 = time_Now(v20, &rbx=v22, &rcx=v21) /* arguments inferred */;
    uint64_t v24 = v1 - 0xc0;
    *(uint64_t*)v24 = v23;
    uint64_t v25 = v1 - 0xc8;
    *(uint64_t*)v25 = v22;
    uint64_t v26 = v1 - 0x90;
    *(uint64_t*)v26 = v21;
    struct s_8c5200_1 *v27 = (struct s_8c5200_1 *)*(uint64_t*)runtime_mapaccess1_faststr(&g_8f98c0, *(uint64_t*)v14, *(uint64_t*)v13, *(uint64_t*)v12) /* arguments inferred */;
    if (v27 != 0) {
        uint64_t v28 = v1 - 0xa8;
        *(uint64_t*)v28 = (uint64_t)v27;
        v29 = time_Time_Before(*(uint64_t*)v24, *(uint64_t*)v25, *(uint64_t*)v26, v27->field_8, v27->field_10, v27->field_18) /* arguments inferred */;
        v27 = (struct s_8c5200_1 *)*(uint64_t*)v28;
    } else {
        v29 = 0;
    }
    if (v29 != 0) {
        v27->field_0 = v27->field_0 + 1;
        *(uint8_t*)v15 = 0;
        uint64_t v30 = *(uint64_t*)(*(uint64_t*)v11);
        ((uint64_t (*)())v30)(v30) /* arguments inferred */;
        return;
    }
    uint64_t v33;
    uint64_t v32;
    uint64_t v31;
    uint64_t v34 = time_Time_Add(*(uint64_t*)v24, *(uint64_t*)v25, *(uint64_t*)v26, 0xdf8475800, &rbx=v33, &rcx=v32, &rdi=v31) /* arguments inferred */;
    uint64_t v35 = v1 - 0xd0;
    *(uint64_t*)v35 = v34;
    uint64_t v36 = v1 - 0xd8;
    *(uint64_t*)v36 = v33;
    *(uint64_t*)v9 = v32;
    uint64_t *v37 = (uint64_t *)runtime_newobject(&g_910da0, /*?*/ v33, /*?*/ v32, /*?*/ v31) /* arguments inferred */;
    uint64_t v38 = v1 - 0xa0;
    *(uint64_t*)v38 = (uint64_t)v37;
    *v37 = 1;
    v37[1] = *(uint64_t*)v35;
    v37[2] = *(uint64_t*)v36;
    if (g_de8f20 != 0) {
        runtime_gcWriteBarrierDX(v37) /* arguments inferred */;
    } else {
        v37[3] = *(uint64_t*)v9;
    }
    uint64_t v39 = runtime_mapassign_faststr(&g_8f98c0, *(uint64_t*)v14, *(uint64_t*)v13, *(uint64_t*)v12) /* arguments inferred */;
    if (g_de8f20 != 0) {
        v39 = runtime_gcWriteBarrierDX(v39) /* arguments inferred */;
    } else {
        *(uint64_t*)v39 = *(uint64_t*)v38;
    }
    uint64_t v40 = v1 - 0x70;
    *(uint64_t*)(v1 - 0x128) = v10;
    sub_46346b(v39) /* arguments inferred */;
    runtime_mapiterinit(&g_8f98c0, *(uint64_t*)v14, v40) /* arguments inferred */;
    while (true) {
        struct s_8c5200_2 *v41 = (struct s_8c5200_2 *)*(uint64_t*)v40;
        if (v41 == 0) break;
        struct s_8c5200_3 *v42 = (struct s_8c5200_3 *)*(uint64_t*)(*(uint64_t*)(v1 - 0x68));
        uint64_t v43 = v41->field_0;
        uint64_t v44 = v1 - 0xb0;
        *(uint64_t*)v44 = v43;
        uint64_t v45 = v41->field_8;
        uint64_t v46 = v1 - 0xe0;
        *(uint64_t*)v46 = v45;
        if ((uint8_t)time_Time_After(*(uint64_t*)v24, *(uint64_t*)v25, *(uint64_t*)v26, v42->field_8, v42->field_10, v42->field_18, v45, v43) /* arguments inferred */ != 0) runtime_mapdelete_faststr(&g_8f98c0, *(uint64_t*)v14, *(uint64_t*)v44, *(uint64_t*)v46) /* arguments inferred */;
        runtime_mapiternext(v40) /* arguments inferred */;
    }
    *(uint8_t*)v15 = 0;
    uint64_t v47 = *(uint64_t*)(*(uint64_t*)v11);
    ((uint64_t (*)())v47)(v47) /* arguments inferred */;
}
