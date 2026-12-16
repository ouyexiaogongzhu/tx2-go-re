struct s_780340_1 {
    uint8_t pad_0[0xa8];
    uint64_t field_a8;
    uint8_t pad_b0[8];
    uint64_t field_b8;
};
struct s_780340_2 {
    uint8_t pad_0[0x228];
    uint64_t field_228;
    uint64_t field_230;
    uint64_t field_238;
    uint64_t field_240;
};
struct s_780340_3 {
    uint8_t pad_0[0x220];
    uint64_t field_220;
    uint64_t field_228;
};
struct s_780340_4 {
    uint64_t field_0;
    uint8_t pad_8[0xb8];
    uint64_t field_c0;
    uint64_t field_c8;
    uint64_t field_d0;
};
struct s_780340_5 {
    uint8_t pad_0[0x38];
    uint64_t field_38;
    uint8_t pad_40[0x68];
    uint64_t field_a8;
    uint64_t field_b0;
    uint64_t field_b8;
};
// assumes: go_internal_amd64 at 12 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main___app__createHeader(uint64_t rax) {
    extern uint32_t g_193bc50;
    uint64_t v22, v23;
    struct s_780340_4 *v20;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    while (v1 - 0x70 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_780620 + 8);
        v1 = unknown_rsp_780620;
        v2 = unknown_r14_780620;
        v3 = unknown_rbp_780620;
    }
    uint64_t v5 = v1 - 8;
    *(uint64_t*)v5 = v3;
    uint64_t v6 = v1 + 8;
    *(uint64_t*)v6 = v4;
    uint64_t v7 = v1 - 0x58;
    uint64_t v8 = v1 - 0x100;
    *(uint64_t*)v8 = v5;
    uint64_t *v9 = (uint64_t *)sub_462e5a(v4) /* arguments inferred */;
    uint64_t v10 = *(uint64_t*)v8;
    uint64_t v11 = v9[7];
    *(uint64_t*)(v1 - 0x48) = (uint64_t)((int64_t)((v11 >> 0x3f) + v11) >> 1);
    uint64_t v12 = v9[0x16];
    uint64_t v13 = v12 + 1;
    uint64_t *v14 = v9 + 0x15 /* 0xa8 bytes */;
    uint64_t v15 = *v14;
    uint64_t v16 = v9[0x17];
    *(uint64_t*)(v1 - 0xb0) = (uint64_t)v14;
    if (v16 < v13) {
        uint64_t v17;
        v15 = runtime_growslice(&g_7ef1e0, v15, v12, v16, v13, &rbx=v12, &rcx=v17) /* arguments inferred */;
        struct s_780340_1 *v18 = (struct s_780340_1 *)*(uint64_t*)v6;
        v18->field_b8 = v17;
        if (g_193bc50 != 0) {
            runtime_gcWriteBarrier(v15) /* arguments inferred */;
        } else {
            v18->field_a8 = v15;
        }
        v9 = *(uint64_t **)v6;
    }
    v9[0x16] = v12 + 1;
    uint64_t v19 = v15 + ((v12 + v12 * 4) << 4);
    if (g_193bc50 != 0) {
        runtime_typedmemmove(&g_7ef1e0, v19, v7, v19) /* arguments inferred */;
        v20 = (struct s_780340_4 *)*(uint64_t*)v6;
    } else {
        *(uint64_t*)v8 = v10;
        v20 = (struct s_780340_4 *)sub_462e5a(v9, v15) /* arguments inferred */;
        v10 = *(uint64_t*)v8;
    }
    struct s_780340_2 *v21 = (struct s_780340_2 *)v20->field_0;
    if (v21->field_228 == 0) {
        v22 = 0x2f;
        v23 = (uint64_t)&g_8168b7;
    } else {
        uint64_t v24 = v21->field_240;
        if ((uint8_t)time_Time_Before(v20->field_c0, v20->field_c8, v20->field_d0, v21->field_230, v21->field_238, v24, v21) /* arguments inferred */ == 0) {
            v20 = (struct s_780340_4 *)*(uint64_t*)v6;
            v22 = 0x2f;
            v23 = (uint64_t)&g_8168b7;
        } else {
            v20 = (struct s_780340_4 *)*(uint64_t*)v6;
            struct s_780340_3 *v25 = (struct s_780340_3 *)v20->field_0;
            v23 = v25->field_220;
            v22 = v25->field_228;
        }
    }
    uint64_t v26 = v1 - 0xa8;
    *(uint64_t*)v8 = v10;
    struct s_780340_5 *v27 = (struct s_780340_5 *)sub_462e5a(v20) /* arguments inferred */;
    uint64_t v28 = *(uint64_t*)v8;
    *(uint64_t*)v26 = v23;
    *(uint64_t*)(v1 - 0xa0) = v22;
    uint64_t v29 = v27->field_38;
    uint64_t v30 = (uint64_t)((int64_t)((v29 >> 0x3f) + v29) >> 1);
    *(uint64_t*)(v1 - 0x98) = v30;
    uint64_t v31 = v27->field_b0;
    uint64_t v32 = v27->field_b8;
    uint64_t v33 = v31 + 1;
    uint64_t v34 = v27->field_a8;
    if (v32 < v33) {
        uint64_t v35;
        v34 = runtime_growslice(&g_7ef1e0, v34, v31, v32, v33, v30, v29, &rbx=v31, &rcx=v35) /* arguments inferred */;
        v27 = (struct s_780340_5 *)*(uint64_t*)v6;
        v27->field_b8 = v35;
        if (g_193bc50 != 0) {
            runtime_gcWriteBarrier(v34) /* arguments inferred */;
        } else {
            v27->field_a8 = v34;
        }
    }
    v27->field_b0 = v31 + 1;
    uint64_t v36 = v34 + ((v31 + v31 * 4) << 4);
    if (g_193bc50 != 0) {
        runtime_typedmemmove(&g_7ef1e0, v36, v26, v36) /* arguments inferred */;
    } else {
        *(uint64_t*)v8 = v28;
        sub_462e5a(v27, v34) /* arguments inferred */;
    }
}
