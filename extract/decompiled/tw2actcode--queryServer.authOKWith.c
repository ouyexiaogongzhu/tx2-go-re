struct s_8c4e00_1 {
    struct s_8c4e00_2 *field_0;
    uint64_t field_8;
};
struct s_8c4e00_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c4e00_3 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
};
// assumes: go_internal_amd64 at 6 calls with inferred arguments
uint64_t main___queryServer__authOKWith(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    uint64_t v21;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rcx;
    uint64_t v5 = rax;
    uint64_t v6 = rdi;
    uint64_t v7 = rbx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v7;
        *(uint64_t*)(v1 + 0x18) = v4;
        *(uint64_t*)(v1 + 0x20) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_8c4f87 + 8);
        v7 = *(uint64_t*)(unknown_rsp_8c4f87 + 0x10);
        v4 = *(uint64_t*)(unknown_rsp_8c4f87 + 0x18);
        v6 = *(uint64_t*)(unknown_rsp_8c4f87 + 0x20);
        v1 = unknown_rsp_8c4f87;
        v2 = unknown_r14_8c4f87;
        v3 = unknown_rbp_8c4f87;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 0x18) = v4;
    if (*(uint8_t*)(v5 + 0x18) != 0) return 1;
    uint64_t v8 = v1 + 8;
    *(uint64_t*)v8 = v5;
    if (v6 == 0) {
        uint64_t v9 = v1 + 0x10;
        *(uint64_t*)v9 = v7;
        uint64_t v10 = net_url___URL__Query(*(uint64_t*)(v7 + 0x10), v7, v4, v6) /* arguments inferred */;
        if (v10 != 0) {
            struct s_8c4e00_1 *v11 = (struct s_8c4e00_1 *)runtime_mapaccess1_faststr(&g_928ee0, v10, &g_94bd04, 8) /* arguments inferred */;
            struct s_8c4e00_2 *v12 = v11->field_0;
            if (v11->field_8 != 0) {
                v6 = v12->field_8;
                v4 = v12->field_0;
            } else {
                v6 = 0;
                v4 = 0;
            }
        } else {
            v6 = 0;
            v4 = 0;
        }
        v7 = *(uint64_t*)v9;
    }
    if (v6 == 0) v4 = net_textproto_MIMEHeader_Get(*(uint64_t*)(v7 + 0x38), &g_954c91, 0x12, v6, &rbx=v6) /* arguments inferred */;
    if (v6 == 0) return 0;
    uint64_t v14;
    uint64_t v13 = runtime_stringtoslicebyte(v1 - 0x30, v4, &rbx=v14) /* arguments inferred */;
    uint64_t v15 = v1 - 0x10;
    *(uint64_t*)v15 = v13;
    uint64_t v16 = v1 - 0x58;
    *(uint64_t*)v16 = v14;
    struct s_8c4e00_3 *v17 = (struct s_8c4e00_3 *)*(uint64_t*)v8;
    uint64_t v19;
    uint64_t v18 = runtime_stringtoslicebyte(v1 - 0x50, v17->field_8, v17->field_10, &rbx=v19) /* arguments inferred */;
    int64_t v20 = *(uint64_t*)v16;
    if (v19 != v20) {
        v21 = 0;
        return (v21 & 0xffffffffffffff00) | (v21 == 1);
    }
    uint64_t v22 = *(uint64_t*)v15;
    uint64_t v23 = 0;
    uint32_t v24 = 0;
    while (v20 > (int64_t)v23) {
        v24 = v24 | (*(uint8_t*)(v23 + v22) ^ (uint32_t)*(uint8_t*)(v18 + v23));
        v23 = v23 + 1;
    }
    v21 = ((uint8_t)v24 + 0xffffffff) >> 0x1f;
    return (v21 & 0xffffffffffffff00) | (v21 == 1);
}
