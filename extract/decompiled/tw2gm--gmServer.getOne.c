struct s_8b5120_1 {
    uint8_t pad_0[0x10];
    uint64_t field_10;
    uint8_t pad_18[0x28];
    uint64_t field_40;
    uint64_t field_48;
};
struct s_8b5120_2 {
    uint8_t pad_0[0x40];
    uint64_t field_40;
    uint64_t field_48;
};
// assumes: go_internal_amd64 at 13 calls with inferred arguments; 1 store overwritten before any read not shown
uint64_t main___gmServer__getOne(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8, uint64_t r9, uint64_t r10) {
    extern uint32_t g_e0ff30;
    uint64_t v12;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = r9;
    uint32_t v5 = rbx;
    uint64_t v6 = rcx;
    uint64_t v7 = rdi;
    uint64_t v8 = rsi;
    uint64_t v9 = r8;
    uint64_t v10 = rax;
    uint64_t v11 = r10;
    while (true) {
        v12 = v1 - 0x10;
        if (v12 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v10;
        *(uint32_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v6;
        *(uint64_t*)(v1 + 0x20) = v7;
        *(uint64_t*)(v1 + 0x28) = v8;
        *(uint64_t*)(v1 + 0x30) = v9;
        *(uint64_t*)(v1 + 0x38) = v4;
        *(uint64_t*)(v1 + 0x40) = v11;
        runtime_morestack_noctxt(/* unknown arguments */);
        v10 = *(uint64_t*)(unknown_rsp_8b540e + 8);
        v5 = *(uint32_t*)(unknown_rsp_8b540e + 0x10);
        v6 = *(uint64_t*)(unknown_rsp_8b540e + 0x18);
        v7 = *(uint64_t*)(unknown_rsp_8b540e + 0x20);
        v8 = *(uint64_t*)(unknown_rsp_8b540e + 0x28);
        v9 = *(uint64_t*)(unknown_rsp_8b540e + 0x30);
        v4 = *(uint64_t*)(unknown_rsp_8b540e + 0x38);
        v11 = *(uint64_t*)(unknown_rsp_8b540e + 0x40);
        v1 = unknown_rsp_8b540e;
        v2 = unknown_r14_8b540e;
        v3 = unknown_rbp_8b540e;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 0x38) = v4;
    *(uint64_t*)v12 = 0;
    uint64_t v13 = v1 - 0x61;
    *(uint8_t*)v13 = 0;
    *(uint32_t*)(v1 + 0x10) = v5;
    *(uint64_t*)(v1 + 0x18) = v6;
    *(uint64_t*)(v1 + 0x20) = v7;
    uint64_t v14 = v1 + 0x28;
    *(uint64_t*)v14 = v8;
    uint64_t v15 = v1 + 0x30;
    *(uint64_t*)v15 = v9;
    uint64_t v16 = v1 - 0x60;
    *(uint64_t*)v16 = 0;
    uint64_t v17 = v1 - 0x62;
    *(uint8_t*)v17 = 0;
    uint64_t v18 = v1 - 0x38;
    *(uint64_t*)v18 = *(uint64_t*)(v10 + 8);
    uint64_t v19 = runtime_concatstring2(0, *(uint64_t*)v14, *(uint64_t*)v15, v4, v11, v9, v4, v11) /* arguments inferred */;
    uint64_t v20;
    struct s_8b5120_1 *v21 = (struct s_8b5120_1 *)net_http___Client__Get(*(uint64_t*)v18, v19, &rbx=v20) /* arguments inferred */;
    if (v20 != 0) {
        *(uint64_t*)v16 = 0;
        *(uint8_t*)v17 = 0;
        return *(uint64_t*)v16;
    }
    uint64_t v22 = v21->field_48;
    uint64_t v23 = v1 - 0x28;
    uint64_t v24 = v21->field_40;
    uint64_t v25 = v1 - 0x20;
    *(uint128_t*)v25 = unknown_xmm15_8b51c8;
    *(uint64_t*)v23 = (uint64_t)main___gmServer__getOne_func1 /* 0x8b5440 */;
    *(uint64_t*)v25 = v24;
    *(uint64_t*)(v1 - 0x18) = v22;
    *(uint64_t*)v12 = v23;
    *(uint8_t*)v13 = 1;
    if (v21->field_10 != 0xc8) {
        *(uint64_t*)v16 = 0;
        *(uint8_t*)v17 = 0;
        *(uint8_t*)v13 = 0;
        uint64_t v26 = *(uint64_t*)(*(uint64_t*)v12);
        ((uint64_t (*)())v26)(v26, v22, v23) /* arguments inferred */;
        return *(uint64_t*)v16;
    }
    uint64_t v27 = v1 - 0x58;
    *(uint64_t*)v27 = (uint64_t)v21;
    uint64_t v28 = runtime_newobject(&g_8fd7e0, v22, v23) /* arguments inferred */;
    uint64_t v29 = v1 - 0x30;
    *(uint64_t*)v29 = v28;
    struct s_8b5120_2 *v30 = (struct s_8b5120_2 *)*(uint64_t*)v27;
    uint64_t v31 = v1 - 0x50;
    *(uint64_t*)v31 = v30->field_48;
    uint64_t v32;
    uint64_t v33;
    uint64_t v34 = runtime_convI2I(&g_905540, v30->field_40, v30, &rbx=v32, &rcx=v33) /* arguments inferred */;
    uint64_t v35 = v1 - 0x40;
    *(uint64_t*)v35 = v34;
    uint64_t v36 = runtime_newobject(&g_9141c0, /*?*/ v32, /*?*/ v33) /* arguments inferred */;
    *(uint64_t*)v36 = *(uint64_t*)v35;
    if (g_e0ff30 != 0) {
        v36 = runtime_gcWriteBarrierCX(v36) /* arguments inferred */;
    } else {
        *(uint64_t*)(v36 + 8) = *(uint64_t*)v31;
    }
    uint64_t v37 = v1 - 0x48;
    *(uint64_t*)v37 = v36;
    *(uint64_t*)(v36 + 0x10) = 0x800000;
    uint64_t v38 = runtime_newobject(&g_9386a0) /* arguments inferred */;
    *(uint64_t*)v38 = (uint64_t)&g_aabd20;
    if (g_e0ff30 != 0) {
        v38 = runtime_gcWriteBarrierDX(v38) /* arguments inferred */;
    } else {
        *(uint64_t*)(v38 + 8) = *(uint64_t*)v37;
    }
    if (encoding_json___Decoder__Decode(v38, &g_8e3840, *(uint64_t*)v29) /* arguments inferred */ == 0) {
        *(uint64_t*)v16 = *(uint64_t*)(*(uint64_t*)v29);
        *(uint8_t*)v17 = 1;
        *(uint8_t*)v13 = 0;
        uint64_t v39 = *(uint64_t*)(*(uint64_t*)v12);
        ((uint64_t (*)())v39)(v39) /* arguments inferred */;
        return *(uint64_t*)v16;
    }
    *(uint64_t*)v16 = 0;
    *(uint8_t*)v17 = 0;
    *(uint8_t*)v13 = 0;
    uint64_t v40 = *(uint64_t*)(*(uint64_t*)v12);
    ((uint64_t (*)())v40)(v40) /* arguments inferred */;
    return *(uint64_t*)v16;
}
