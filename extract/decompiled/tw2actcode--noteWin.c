struct s_8be3e0_1 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
struct s_8be3e0_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8be3e0_3 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
// assumes: go_internal_amd64 at 14 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main_noteWin(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint32_t g_de8f20;
    uint64_t v7;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rcx;
    uint64_t v5 = rbx;
    uint64_t v6 = rax;
    while (true) {
        v7 = v1 - 0x70;
        if (v7 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v6;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v6 = *(uint64_t*)(unknown_rsp_8be648 + 8);
        v5 = *(uint64_t*)(unknown_rsp_8be648 + 0x10);
        v4 = *(uint64_t*)(unknown_rsp_8be648 + 0x18);
        v1 = unknown_rsp_8be648;
        v2 = unknown_r14_8be648;
        v3 = unknown_rbp_8be648;
    }
    uint64_t v8 = v1 - 8;
    *(uint64_t*)v8 = v3;
    uint64_t v9 = v1 + 0x18;
    *(uint64_t*)v9 = v4;
    uint64_t v10 = v1 + 0x10;
    *(uint64_t*)v10 = v5;
    *(uint64_t*)v7 = v6;
    uint64_t v12;
    uint64_t v11;
    uint64_t v13 = time_Now(v6, v5, v4, &rbx=v12, &rcx=v11) /* arguments inferred */;
    uint64_t v14 = v1 - 0xa0;
    *(uint64_t*)v14 = v13;
    uint64_t v15 = v1 - 0xa8;
    *(uint64_t*)v15 = v12;
    uint64_t v16 = v1 - 0x78;
    *(uint64_t*)v16 = v11;
    struct s_8be3e0_1 *v17 = (struct s_8be3e0_1 *)*(uint64_t*)runtime_mapaccess1_faststr(&g_8f98c0, *(uint64_t*)v7, *(uint64_t*)v10, *(uint64_t*)v9) /* arguments inferred */;
    if (v17 != 0) {
        uint64_t v18 = v1 - 0x90;
        *(uint64_t*)v18 = (uint64_t)v17;
        if ((uint8_t)time_Time_Before(*(uint64_t*)v14, *(uint64_t*)v15, *(uint64_t*)v16, v17->field_8, v17->field_10, v17->field_18) /* arguments inferred */ != 0) {
            uint64_t *v19 = *(uint64_t **)v18;
            *v19 = *v19 + 1;
            return;
        }
    }
    uint64_t v21;
    uint64_t v20;
    uint64_t v23;
    uint64_t v22 = time_Time_Add(*(uint64_t*)v14, *(uint64_t*)v15, *(uint64_t*)v16, 0xdf8475800, &rbx=v21, &rcx=v20, &rdi=v23) /* arguments inferred */;
    uint64_t v24 = v1 - 0xb0;
    *(uint64_t*)v24 = v22;
    uint64_t v25 = v1 - 0xb8;
    *(uint64_t*)v25 = v21;
    uint64_t v26 = v1 - 0x80;
    *(uint64_t*)v26 = v20;
    uint64_t *v27 = (uint64_t *)runtime_newobject(&g_910da0, /*?*/ v21, /*?*/ v20, /*?*/ v23) /* arguments inferred */;
    uint64_t v28 = v1 - 0x88;
    *(uint64_t*)v28 = (uint64_t)v27;
    *v27 = 1;
    v27[1] = *(uint64_t*)v24;
    v27[2] = *(uint64_t*)v25;
    if (g_de8f20 != 0) {
        runtime_gcWriteBarrierDX(v27) /* arguments inferred */;
    } else {
        v27[3] = *(uint64_t*)v26;
    }
    uint64_t v29 = runtime_mapassign_faststr(&g_8f98c0, *(uint64_t*)v7, *(uint64_t*)v10, *(uint64_t*)v9) /* arguments inferred */;
    if (g_de8f20 != 0) {
        v29 = runtime_gcWriteBarrierDX(v29) /* arguments inferred */;
    } else {
        *(uint64_t*)v29 = *(uint64_t*)v28;
    }
    uint64_t v30 = v1 - 0x68;
    *(uint64_t*)(v1 - 0x100) = v8;
    sub_46346b(v29) /* arguments inferred */;
    runtime_mapiterinit(&g_8f98c0, *(uint64_t*)v7, v30) /* arguments inferred */;
    while (true) {
        struct s_8be3e0_2 *v31 = (struct s_8be3e0_2 *)*(uint64_t*)v30;
        if (v31 == 0) break;
        struct s_8be3e0_3 *v32 = (struct s_8be3e0_3 *)*(uint64_t*)(*(uint64_t*)(v1 - 0x60));
        uint64_t v33 = v31->field_0;
        uint64_t v34 = v1 - 0x98;
        *(uint64_t*)v34 = v33;
        uint64_t v35 = v1 - 0xc0;
        *(uint64_t*)v35 = v31->field_8;
        if ((uint8_t)time_Time_After(*(uint64_t*)v14, *(uint64_t*)v15, *(uint64_t*)v16, v32->field_8, v32->field_10, v32->field_18, v32, v33) /* arguments inferred */ != 0) runtime_mapdelete_faststr(&g_8f98c0, *(uint64_t*)v7, *(uint64_t*)v34, *(uint64_t*)v35) /* arguments inferred */;
        runtime_mapiternext(v30) /* arguments inferred */;
    }
}
