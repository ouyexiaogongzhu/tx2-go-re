struct s_77a220_1 {
    uint32_t field_0;
    uint32_t field_4;
    uint32_t field_8;
    uint32_t field_c;
};
// assumes: go_internal_amd64 at 4 calls with inferred arguments; the return value is not shown: every call in the image (2 sites) overwrites the result registers before reading them
void main___app__drawLabelAt(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rcx;
    uint64_t v5 = rdi;
    uint64_t v6 = rbx;
    uint64_t v7 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 0x58) = v7;
        *(uint64_t*)(v1 + 0x60) = v6;
        *(uint64_t*)(v1 + 0x68) = v4;
        *(uint64_t*)(v1 + 0x70) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v7 = *(uint64_t*)(unknown_rsp_77a357 + 0x58);
        v6 = *(uint64_t*)(unknown_rsp_77a357 + 0x60);
        v4 = *(uint64_t*)(unknown_rsp_77a357 + 0x68);
        v5 = *(uint64_t*)(unknown_rsp_77a357 + 0x70);
        v1 = unknown_rsp_77a357;
        v2 = unknown_r14_77a357;
        v3 = unknown_rbp_77a357;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v8 = v1 + 0x68;
    *(uint64_t*)v8 = v4;
    uint64_t v9 = v1 + 0x70;
    *(uint64_t*)v9 = v5;
    uint64_t v10 = v1 - 0x10;
    *(uint64_t*)v10 = v6;
    struct s_77a220_1 *v11 = (struct s_77a220_1 *)runtime_newobject(&g_7e4780, v6, v4, v5) /* arguments inferred */;
    if (*(uint8_t*)(v1 + 0x35) == 0) {
        uint64_t v12 = *(uint64_t*)(v1 + 0x20);
        uint64_t v13 = *(uint64_t*)v8;
        uint64_t v14 = v13 + *(uint64_t*)(v1 + 0x18);
        uint64_t v15 = *(uint64_t*)(v1 + 0x28);
        v11->field_0 = v14;
        uint64_t v16 = *(uint64_t*)v9;
        v11->field_4 = v16 + v12;
        v11->field_8 = v14 + 0x258;
        v11->field_c = v16 + (v12 + v15) + 8;
        main_drawText(*(uint64_t*)v10, *(uint64_t*)(v1 + 8), *(uint64_t*)(v1 + 0x10), v11, 0x124, v14 + 0x258, v13, v16, v15) /* arguments inferred */;
    } else {
        uint64_t v17 = *(uint64_t*)v8;
        uint64_t v18 = v17 + *(uint64_t*)(v1 + 0x18);
        uint64_t v19 = *(uint64_t*)(v1 + 0x20);
        uint64_t v20 = *(uint64_t*)(v1 + 0x28);
        v11->field_0 = v18 - 0xc8;
        uint64_t v21 = *(uint64_t*)v9;
        v11->field_4 = v21 + v19;
        v11->field_8 = v18 + 0xc8;
        v11->field_c = v21 + (v19 + v20) + 8;
        main_drawText(*(uint64_t*)v10, *(uint64_t*)(v1 + 8), *(uint64_t*)(v1 + 0x10), v11, 0x125, v17, v21, v19, v20) /* arguments inferred */;
    }
}
