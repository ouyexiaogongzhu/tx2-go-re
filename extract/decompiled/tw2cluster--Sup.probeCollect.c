struct s_527e80_1 {
    uint8_t pad_0[0xd0];
    uint32_t field_d0;
    uint8_t pad_d4[4];
    uint64_t field_d8;
    uint64_t field_e0;
    uint64_t field_e8;
    uint8_t field_f0;
    uint8_t pad_f1[7];
    uint64_t field_f8;
    uint8_t pad_100[8];
    uint8_t field_108;
    uint8_t pad_109[0x1f];
    uint64_t field_128;
};
struct s_527e80_2 {
    uint8_t pad_0[0x100];
    uint64_t field_100;
    uint8_t pad_108[8];
    uint64_t field_110;
    uint64_t field_118;
    uint8_t field_120;
};
// assumes: go_internal_amd64 at 5 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main___Sup__probeCollect(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdi;
    uint64_t v5 = rax;
    uint64_t v6 = rbx;
    uint64_t v7 = rcx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v6;
        *(uint64_t*)(v1 + 0x18) = v7;
        *(uint64_t*)(v1 + 0x20) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_528043 + 8);
        v6 = *(uint64_t*)(unknown_rsp_528043 + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_528043 + 0x18);
        v4 = *(uint64_t*)(unknown_rsp_528043 + 0x20);
        v1 = unknown_rsp_528043;
        v2 = unknown_r14_528043;
        v3 = unknown_rbp_528043;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 0x20) = v4;
    uint64_t v8 = v1 + 8;
    *(uint64_t*)v8 = v5;
    uint64_t v9 = v1 - 0x10;
    *(uint64_t*)v9 = v4;
    uint64_t v10 = v1 - 0x30;
    *(uint64_t*)v10 = v6;
    uint64_t v11 = v1 - 0x38;
    *(uint64_t*)v11 = v7;
    while (true) {
        if ((uint8_t)runtime_selectnbrecv(v1 - 0x28, *(uint64_t*)(v5 + 0x158), v7) /* arguments inferred */ == 0) break;
        uint32_t v12 = *(uint32_t*)(v1 - 0x24);
        uint64_t v13 = v1 - 0x44;
        *(uint32_t*)v13 = v12;
        uint64_t v14 = v1 - 0x40;
        *(uint64_t*)v14 = *(uint32_t*)(v1 - 0x20);
        uint8_t v15 = *(uint8_t*)(v1 - 0x1c);
        uint64_t v16 = v1 - 0x45;
        *(uint8_t*)v16 = v15;
        uint64_t *v17 = *(uint64_t **)v8;
        uint64_t v18 = runtime_mapaccess1_fast32(&g_541fa0, v17[0x2c], v12, v17, v15) /* arguments inferred */;
        if (*(uint64_t*)v18 != 0) {
            uint64_t v19 = v1 - 0x18;
            *(uint64_t*)v19 = *(uint64_t*)v18;
            runtime_mapdelete_fast32(&g_541fa0, *(uint64_t*)(*(uint64_t*)v8 + 0x160), *(uint32_t*)v13) /* arguments inferred */;
            struct s_527e80_1 *v20 = (struct s_527e80_1 *)*(uint64_t*)v19;
            v20->field_f0 = 0;
            v20->field_d0 = 0;
            v20->field_f8 = 0;
            v20->field_108 = 1;
            v20->field_128 = v20->field_128 + 1;
            uint64_t v21 = time_Time_Sub(*(uint64_t*)v10, *(uint64_t*)v11, *(uint64_t*)v9, v20->field_d8, v20->field_e0, v20->field_e8) /* arguments inferred */;
            int64_t v22 = (uint64_t)(((__int128)(int64_t)0x431bde82d7b634db * (__int128)(int64_t)(v21)) >> 64);
            struct s_527e80_2 *v23 = (struct s_527e80_2 *)*(uint64_t*)v19;
            v23->field_110 = (uint64_t)(v22 >> 18) - (uint64_t)((int64_t)v21 >> 63);
            v23->field_120 = (*(uint8_t*)v16 & 1) != 0;
            uint64_t v24 = *(uint64_t*)v14;
            v23->field_118 = v24;
            if (v23->field_120 == 0) {
                v5 = *(uint64_t*)v8;
                v23->field_100 = 0;
            } else {
                v5 = *(uint64_t*)v8;
                uint64_t v25 = *(uint64_t*)(v5 + 0x68);
                if ((int64_t)v25 <= 0 || (int64_t)v25 > (int64_t)v24) {
                    v23->field_100 = 0;
                } else {
                    v23->field_100 = v23->field_100 + 1;
                }
            }
        } else {
            v5 = *(uint64_t*)v8;
        }
        v7 = v5;
    }
}
