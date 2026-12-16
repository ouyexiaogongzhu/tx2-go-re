struct s_528de0_1 {
    uint8_t pad_0[0x40];
    uint64_t field_40;
    uint64_t field_48;
};
// assumes: go_internal_amd64 at 21 calls with inferred arguments
uint64_t main_newSup(uint64_t rax, uint64_t rbx) {
    extern uint32_t g_6c06f0;
    uint64_t v6, v40, v41, v43, v44;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    while (true) {
        v6 = v1 - 0x28;
        if (v6 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 0x78) = v5;
        *(uint64_t*)(v1 + 0x80) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_529163 + 0x78);
        v4 = *(uint64_t*)(unknown_rsp_529163 + 0x80);
        v1 = unknown_rsp_529163;
        v2 = unknown_r14_529163;
        v3 = unknown_rbp_529163;
    }
    uint64_t v7 = v1 - 8;
    *(uint64_t*)v7 = v3;
    uint64_t v8 = v1 + 0x80;
    *(uint64_t*)v8 = v4;
    uint64_t v9 = v1 + 0x78;
    *(uint64_t*)v9 = v5;
    uint64_t v10;
    uint64_t v11 = runtime_makechan(&g_53a540, 0x100, &rbx=v10) /* arguments inferred */;
    uint64_t v12 = v1 - 0x20;
    *(uint64_t*)v12 = v11;
    uint64_t v13 = runtime_newobject(&g_55e540, /*?*/ v10) /* arguments inferred */;
    uint64_t v14 = v1 - 0x48;
    *(uint64_t*)v14 = v13;
    *(uint64_t*)(v1 - 0xb8) = v7;
    uint64_t *v15 = (uint64_t *)sub_462b5e(v13) /* arguments inferred */;
    if (g_6c06f0 != 0) {
        uint64_t v16 = runtime_gcWriteBarrierCX(v15) /* arguments inferred */;
        uint64_t v17 = runtime_gcWriteBarrierDX(v16) /* arguments inferred */;
        v15 = (uint64_t *)runtime_gcWriteBarrierDX(v17) /* arguments inferred */;
    } else {
        v15[0xe] = *(uint64_t*)v9;
        v15[0xf] = *(uint64_t*)v8;
        v15[0x2b] = *(uint64_t*)v12;
    }
    uint64_t v18 = runtime_makemap_small(v15) /* arguments inferred */;
    if (g_6c06f0 != 0) {
        runtime_gcWriteBarrier(v18) /* arguments inferred */;
    } else {
        *(uint64_t*)(*(uint64_t*)v14 + 0x160) = v18;
    }
    uint64_t v19 = *(uint64_t*)(*(uint64_t*)v9 + 0x48);
    uint64_t v20 = v1 - 0x50;
    *(uint64_t*)v20 = v19;
    uint64_t v21 = runtime_makeslice(&g_5433c0, 0, v19) /* arguments inferred */;
    uint64_t *v22 = *(uint64_t **)v14;
    v22[0x11] = 0;
    v22[0x12] = *(uint64_t*)v20;
    uint64_t *v23 = v22 + 0x10 /* 0x80 bytes */;
    if (g_6c06f0 != 0) {
        runtime_gcWriteBarrier(v21) /* arguments inferred */;
    } else {
        *v23 = v21;
    }
    *(uint64_t*)v6 = (uint64_t)v23;
    struct s_528de0_1 *v24 = (struct s_528de0_1 *)*(uint64_t*)v9;
    uint64_t v25 = v24->field_48;
    *(uint64_t*)v20 = v25;
    uint64_t v26 = 0;
    while ((int64_t)v26 < (int64_t)v25) {
        uint64_t v27 = v24->field_48;
        uint64_t v28 = v24->field_40;
        if (v26 >= v27) {
            runtime_panicIndex(v26, v28, v27, v23, v24, v25) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v29 = v1 - 0x30;
        *(uint64_t*)v29 = v28;
        uint64_t v30 = v1 - 0x68;
        *(uint64_t*)v30 = v26;
        uint64_t v31;
        uint64_t v35;
        uint64_t v33;
        uint64_t v34;
        uint64_t v36;
        uint64_t v32 = time_Now(v26, v28, v27, v23, v24, v25, &rbx=v31, &rcx=v35, &rdi=v33, &rsi=v34, &r8=v36) /* arguments inferred */;
        uint64_t v37 = v1 - 0x58;
        *(uint64_t*)v37 = v32;
        uint64_t v38 = v1 - 0x60;
        *(uint64_t*)v38 = v31;
        uint64_t v39 = v1 - 0x38;
        *(uint64_t*)v39 = v35;
        v40 = runtime_newobject(&g_55dc80, /*?*/ v31, /*?*/ v35, /*?*/ v33, /*?*/ v34, /*?*/ v36) /* arguments inferred */;
        v41 = *(uint64_t*)v30;
        uint64_t v42 = ((v41 + v41 * 2) << 6) + *(uint64_t*)v29;
        if (g_6c06f0 != 0) {
            v40 = runtime_gcWriteBarrierDX(v40, *(uint64_t*)v29, v41, v40, &rcx=v41) /* arguments inferred */;
        } else {
            *(uint64_t*)v40 = v42;
        }
        *(uint64_t*)(v40 + 0x20) = 0;
        *(uint64_t*)(v40 + 0x28) = *(uint64_t*)v37;
        *(uint64_t*)(v40 + 0x30) = *(uint64_t*)v38;
        if (g_6c06f0 != 0) {
            v40 = runtime_gcWriteBarrierDX(v40, &rcx=v41) /* arguments inferred */;
        } else {
            *(uint64_t*)(v40 + 0x38) = *(uint64_t*)v39;
        }
        v22 = *(uint64_t **)v14;
        v43 = v22[0x11];
        v44 = v22[0x10];
        uint64_t v45 = v22[0x12];
        uint64_t v46 = v43 + 1;
        if (v45 < v46) {
            uint64_t v47 = v1 - 0x40;
            *(uint64_t*)v47 = v40;
            uint64_t v48;
            v44 = runtime_growslice(&g_5433c0, v44, v43, v45, v46, v43, &rbx=v43, &rcx=v48) /* arguments inferred */;
            v22 = *(uint64_t **)v14;
            v22[0x12] = v48;
            if (g_6c06f0 != 0) {
                runtime_gcWriteBarrier(v44) /* arguments inferred */;
            } else {
                v22[0x10] = v44;
            }
            v41 = *(uint64_t*)v30;
            v40 = *(uint64_t*)v47;
        }
        v22[0x11] = v43 + 1;
        uint64_t v49 = v44 + v43 * 8;
        if (g_6c06f0 != 0) {
            runtime_gcWriteBarrier(v40, v44) /* arguments inferred */;
        } else {
            *(uint64_t*)v49 = v40;
        }
        v26 = v41 + 1;
        v25 = *(uint64_t*)v20;
        v24 = (struct s_528de0_1 *)*(uint64_t*)v9;
        v23 = *(uint64_t **)v6;
    }
    uint64_t v50 = runtime_convTslice(v22[0x10], v22[0x11], v22[0x12], v23, v24, v25) /* arguments inferred */;
    uint64_t v51 = v1 - 0x18;
    *(uint128_t*)v51 = unknown_xmm15_5290fa;
    *(uint64_t*)v51 = (uint64_t)main_newSup_func1 /* 0x529180 */;
    *(uint64_t*)(v1 - 0x10) = *(uint64_t*)v14;
    sort_Slice(&g_538a40, v50, v51) /* arguments inferred */;
    return *(uint64_t*)v14;
}
