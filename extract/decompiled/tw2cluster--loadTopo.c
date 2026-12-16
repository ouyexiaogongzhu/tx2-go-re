struct s_51c000_1 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
};
// assumes: go_internal_amd64 at 17 calls with inferred arguments
uint64_t main_loadTopo(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    extern uint32_t g_6c06f0;
    uint64_t v9, v17, v18, v19, v55;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    uint64_t v6 = rdi;
    uint64_t v7 = rcx;
    uint128_t v8 = xmm15;
    while (true) {
        v9 = v1 - 0x90;
        if (v9 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v7;
        *(uint64_t*)(v1 + 0x20) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_51c389 + 8);
        v4 = *(uint64_t*)(unknown_rsp_51c389 + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_51c389 + 0x18);
        v6 = *(uint64_t*)(unknown_rsp_51c389 + 0x20);
        v1 = unknown_rsp_51c389;
        v2 = unknown_r14_51c389;
        v3 = unknown_rbp_51c389;
        v8 = unknown_xmm15_51c389;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v10 = v1 + 0x10;
    *(uint64_t*)v10 = v4;
    uint64_t v11 = v1 + 8;
    *(uint64_t*)v11 = v5;
    uint64_t v12 = v1 + 0x20;
    *(uint64_t*)v12 = v6;
    uint64_t v13 = v1 + 0x18;
    *(uint64_t*)v13 = v7;
    uint64_t v14 = v1 - 0x68;
    *(uint128_t*)v14 = v8;
    uint64_t v15 = v1 - 0x58;
    *(uint128_t*)v15 = v8;
    *(uint64_t*)v14 = (uint64_t)&g_563379;
    *(uint64_t*)(v1 - 0x60) = 4;
    *(uint64_t*)v15 = (uint64_t)&g_563635;
    *(uint64_t*)(v1 - 0x50) = 6;
    uint64_t v16;
    strings_TrimSpace(v7, v6, v7, v6, &rbx=v16) /* arguments inferred */;
    if (v16 != 0) {
        v14 = runtime_growslice(&g_53b540, v14, 2, 2, 4, &rbx=v17, &rcx=v18) /* arguments inferred */;
        *(uint64_t*)(v14 + 0x28) = 6;
        if (g_6c06f0 != 0) {
            v14 = runtime_gcWriteBarrierDX(v14, &rbx=v17, &rcx=v18) /* arguments inferred */;
        } else {
            *(uint64_t*)(v14 + 0x20) = (uint64_t)&g_56362f;
        }
        *(uint64_t*)(v14 + 0x38) = *(uint64_t*)v12;
        if (g_6c06f0 != 0) {
            v14 = runtime_gcWriteBarrierDX(v14, &rbx=v17, &rcx=v18) /* arguments inferred */;
        } else {
            *(uint64_t*)(v14 + 0x30) = *(uint64_t*)v13;
        }
        v19 = v17 + 2;
    } else {
        v18 = 2;
        v19 = 2;
    }
    uint64_t v20 = v1 - 0xc0;
    *(uint64_t*)v20 = v18;
    uint64_t v21 = v1 - 0xc8;
    *(uint64_t*)v21 = v19;
    uint64_t v22 = v1 - 0x88;
    *(uint64_t*)v22 = v14;
    uint64_t v23;
    uint64_t v26;
    uint64_t v25;
    uint64_t v24 = os_exec_Command(*(uint64_t*)v11, *(uint64_t*)v10, v14, v19, &rbx=v23, &rcx=v26, &rdi=v25) /* arguments inferred */;
    uint64_t v27 = v1 - 0x98;
    *(uint64_t*)v27 = v24;
    uint64_t v28 = runtime_newobject(&g_54b8a0, /*?*/ v23, /*?*/ v26, /*?*/ v25) /* arguments inferred */;
    *(uint64_t*)v9 = v28;
    *(uint64_t*)(v28 + 8) = 0;
    uint64_t *v29 = *(uint64_t **)v27;
    v29[0xe] = (uint64_t)&g_59d568;
    if (g_6c06f0 != 0) {
        runtime_gcWriteBarrier(v28) /* arguments inferred */;
    } else {
        v29[0xf] = v28;
    }
    uint64_t v31;
    uint64_t v32;
    uint64_t v30 = os_exec___Cmd__Output(v29, &rdi=v31, &rsi=v32) /* arguments inferred */;
    if (v31 == 0) {
        return main_parseTopo(v30) /* arguments inferred */;
    }
    uint64_t v33 = v1 - 0xa0;
    *(uint64_t*)v33 = v32;
    uint64_t v34 = v1 - 0xd0;
    *(uint64_t*)v34 = v31;
    uint64_t v35;
    uint64_t v36 = path_filepath_Base(*(uint64_t*)v11, *(uint64_t*)v10, &rbx=v35) /* arguments inferred */;
    uint64_t v37 = v1 - 0x70;
    *(uint64_t*)v37 = v36;
    uint64_t v38 = v1 - 0xa8;
    *(uint64_t*)v38 = v35;
    uint64_t v39;
    uint64_t v40 = strings_Join(*(uint64_t*)v22, *(uint64_t*)v21, *(uint64_t*)v20, &g_562f68, 1, &rbx=v39) /* arguments inferred */;
    uint64_t v41 = v1 - 0x78;
    *(uint64_t*)v41 = v40;
    uint64_t v42 = v1 - 0xb0;
    *(uint64_t*)v42 = v39;
    struct s_51c000_1 *v43 = (struct s_51c000_1 *)*(uint64_t*)v9;
    uint64_t v44;
    uint64_t v45 = strings_TrimSpace(v43->field_8, v43->field_10, v43->field_10, &rbx=v44) /* arguments inferred */;
    uint64_t v46 = v1 - 0x80;
    *(uint64_t*)v46 = v45;
    uint64_t v47 = v1 - 0xb8;
    *(uint64_t*)v47 = v44;
    uint64_t v48 = v1 - 0x48;
    *(uint128_t*)v48 = unknown_xmm15_51c248;
    uint64_t v49 = v1 - 0x38;
    *(uint128_t*)v49 = unknown_xmm15_51c248;
    uint64_t v50 = v1 - 0x28;
    *(uint128_t*)v50 = unknown_xmm15_51c248;
    uint64_t v51 = v1 - 0x18;
    *(uint128_t*)v51 = unknown_xmm15_51c248;
    uint64_t v52 = runtime_convTstring(*(uint64_t*)v37, *(uint64_t*)v38) /* arguments inferred */;
    *(uint64_t*)v48 = (uint64_t)&g_53b540;
    *(uint64_t*)(v1 - 0x40) = v52;
    uint64_t v53 = runtime_convTstring(*(uint64_t*)v41, *(uint64_t*)v42, (uint64_t)&g_53b540) /* arguments inferred */;
    *(uint64_t*)v49 = (uint64_t)&g_53b540;
    *(uint64_t*)(v1 - 0x30) = v53;
    uint64_t v54 = *(uint64_t*)v34;
    v55 = (v54 == 0) ? v54 : *(uint64_t*)(v54 + 8);
    *(uint64_t*)v50 = v55;
    *(uint64_t*)(v1 - 0x20) = *(uint64_t*)v33;
    uint64_t v56 = runtime_convTstring(*(uint64_t*)v46, *(uint64_t*)v47, *(uint64_t*)v33, v55) /* arguments inferred */;
    *(uint64_t*)v51 = (uint64_t)&g_53b540;
    *(uint64_t*)(v1 - 0x10) = v56;
    fmt_Errorf(&g_56d087, 0x27, v48, 4, 4) /* arguments inferred */;
    return 0;
}
