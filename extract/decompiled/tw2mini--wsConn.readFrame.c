struct s_881780_1 {
    uint8_t field_0;
    uint8_t field_1;
};
struct s_881780_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_881780_3 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 13 calls with inferred arguments
uint64_t main___wsConn__readFrame(uint64_t rax) {
    uint64_t v28;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_881b2c + 8);
        v1 = unknown_rsp_881b2c;
        v2 = unknown_r14_881b2c;
        v3 = unknown_rbp_881b2c;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = v1 + 8;
    *(uint64_t*)v5 = v4;
    uint64_t v6 = runtime_newobject(&g_8a3220) /* arguments inferred */;
    uint64_t v7 = v1 - 0x20;
    *(uint64_t*)v7 = v6;
    uint64_t v8;
    io_ReadAtLeast(&g_a27ae0, *(uint64_t*)(*(uint64_t*)v5 + 0x10), v6, 2, 2, 2, &rbx=v8) /* arguments inferred */;
    if (v8 != 0) return 0;
    struct s_881780_1 *v9 = (struct s_881780_1 *)*(uint64_t*)v7;
    uint8_t v10 = v9->field_0;
    uint8_t v11 = (v10 & 0x80) != 0;
    uint64_t v12 = (v8 & 0xffffffffffffff00) | v11;
    uint64_t v13 = v1 - 0x39;
    *(uint8_t*)v13 = v11;
    *(uint8_t*)(v1 - 0x3a) = v10 & 0xf;
    uint8_t v14 = v9->field_1;
    uint64_t v15 = v1 - 0x3b;
    *(uint8_t*)v15 = v14;
    uint64_t v16 = (uint32_t)v14 & 0x7f;
    if (v16 == 0x7e) {
        uint64_t v17 = runtime_newobject(&g_8a3220, v12, v16) /* arguments inferred */;
        uint64_t v18 = v1 - 0x10;
        *(uint64_t*)v18 = v17;
        uint64_t v19;
        io_ReadAtLeast(&g_a27ae0, *(uint64_t*)(*(uint64_t*)v5 + 0x10), v17, 2, 2, 2, &rbx=v19) /* arguments inferred */;
        if (v19 != 0) return *(uint8_t*)v13;
        v16 = (uint64_t)__rotate_left16(*(uint16_t*)(*(uint64_t*)v18), 8);
        v12 = *(uint8_t*)v13;
    } else if (v16 == 0x7f) {
        uint64_t v20 = runtime_newobject(&g_8a45a0, v12, v16) /* arguments inferred */;
        uint64_t v21 = v1 - 0x18;
        *(uint64_t*)v21 = v20;
        uint64_t v22;
        io_ReadAtLeast(&g_a27ae0, *(uint64_t*)(*(uint64_t*)v5 + 0x10), v20, 8, 8, 8, &rbx=v22) /* arguments inferred */;
        if (v22 != 0) return *(uint8_t*)v13;
        v16 = __byte_swap_lane_bits64_64(*(uint64_t*)(*(uint64_t*)v21));
        if (v16 > 0x1000000) {
            struct s_881780_2 *v23 = (struct s_881780_2 *)runtime_newobject(&g_8bb120) /* arguments inferred */;
            v23->field_8 = 0xf;
            v23->field_0 = (uint64_t)&g_8fb50a;
            return *(uint8_t*)v13;
        }
        v12 = *(uint8_t*)v13;
    }
    if ((int64_t)v16 > 0x1000000) {
        struct s_881780_3 *v24 = (struct s_881780_3 *)runtime_newobject(&g_8bb120, v12, v16) /* arguments inferred */;
        v24->field_8 = 0xf;
        v24->field_0 = (uint64_t)&g_8fb50a;
        return *(uint8_t*)v13;
    }
    uint64_t v25 = v1 - 0x38;
    *(uint64_t*)v25 = v16;
    uint64_t v26 = runtime_newobject(&g_8a3b20, v12, v16) /* arguments inferred */;
    uint64_t v27 = v1 - 0x28;
    *(uint64_t*)v27 = v26;
    if ((*(uint8_t*)v15 & 0x80) != 0 && (io_ReadAtLeast(&g_a27ae0, *(uint64_t*)(*(uint64_t*)v5 + 0x10), v26, 4, 4, 4, &rbx=v28) /* arguments inferred */, v28 != 0)) return *(uint8_t*)v13;
    uint64_t v29 = runtime_makeslice(&g_8a0fa0, *(uint64_t*)v25, *(uint64_t*)v25) /* arguments inferred */;
    uint64_t v30 = v1 - 0x30;
    *(uint64_t*)v30 = v29;
    uint64_t v31;
    io_ReadAtLeast(&g_a27ae0, *(uint64_t*)(*(uint64_t*)v5 + 0x10), v29, *(uint64_t*)v25, *(uint64_t*)v25, *(uint64_t*)v25, &rbx=v31) /* arguments inferred */;
    if (v31 != 0) return *(uint8_t*)v13;
    if ((*(uint8_t*)v15 & 0x80) == 0) return *(uint8_t*)v13;
    uint64_t v32 = *(uint64_t*)v30;
    uint8_t *v33 = *(uint8_t **)v27;
    int64_t v34 = *(uint64_t*)v25;
    uint64_t v35 = 0;
    while ((int64_t)v35 < v34) {
        uint8_t *v36 = (uint8_t *)(v35 + v32);
        *v36 = *v36 ^ v33[(uint64_t)((uint32_t)v35 & 3)];
        v35 = v35 + 1;
    }
    return *(uint8_t*)v13;
}
