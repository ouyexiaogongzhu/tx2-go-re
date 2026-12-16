struct s_52b200_1 {
    uint8_t pad_0[0x18];
    uint64_t field_18;
    uint64_t field_20;
};
struct s_52b200_2 {
    uint8_t pad_0[0x18];
    uint64_t field_18;
    uint64_t field_20;
};
// assumes: go_internal_amd64 at 20 calls with inferred arguments
uint64_t main___Sup__reap(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi) {
    extern uint32_t g_6c06f0;
    extern uint64_t g_59c778;
    uint64_t v11, v23, v30, v42, v43;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rsi;
    uint64_t v5 = rbx;
    uint64_t v6 = rax;
    uint64_t v7 = rdi;
    uint64_t v8 = rcx;
    uint128_t v9 = xmm15;
    uint64_t v10 = mxcsr;
    while (true) {
        v11 = v1 - 0x58;
        if (v11 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v6;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v8;
        *(uint64_t*)(v1 + 0x20) = v7;
        *(uint64_t*)(v1 + 0x28) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v6 = *(uint64_t*)(unknown_rsp_52b6f5 + 8);
        v5 = *(uint64_t*)(unknown_rsp_52b6f5 + 0x10);
        v8 = *(uint64_t*)(unknown_rsp_52b6f5 + 0x18);
        v7 = *(uint64_t*)(unknown_rsp_52b6f5 + 0x20);
        v4 = *(uint64_t*)(unknown_rsp_52b6f5 + 0x28);
        v1 = unknown_rsp_52b6f5;
        v2 = unknown_r14_52b6f5;
        v3 = unknown_rbp_52b6f5;
        v9 = unknown_xmm15_52b6f5;
        v10 = unknown_mxcsr_52b6f5;
    }
    uint64_t v12 = v1 - 8;
    *(uint64_t*)v12 = v3;
    *(uint64_t*)(v1 + 0x28) = v4;
    uint64_t v13 = *(uint64_t*)(v5 + 0x10);
    if (v13 == 0) return 0;
    uint64_t v14 = v1 + 8;
    *(uint64_t*)v14 = v6;
    uint64_t v15 = v1 + 0x10;
    *(uint64_t*)v15 = v5;
    uint64_t v16 = v1 - 0x60;
    *(uint64_t*)v16 = v4;
    uint64_t v17 = v1 - 0x78;
    *(uint64_t*)v17 = v7;
    uint64_t v18 = v1 - 0x80;
    *(uint64_t*)v18 = v8;
    *(uint128_t*)v11 = v9;
    uint64_t v19 = runtime_selectnbrecv(v11, v13, v8, v7, v4) /* arguments inferred */;
    if ((uint8_t)v19 == 0) return 0;
    uint64_t v20 = *(uint64_t*)v11;
    uint64_t v21 = *(uint64_t*)(v1 - 0x50);
    if (g_6c06f0 != 0) {
        uint64_t v22 = runtime_gcWriteBarrierR9(v19) /* arguments inferred */;
        runtime_gcWriteBarrierR9(v22, &rsi=v21, &r8=v23) /* arguments inferred */;
        v20 = unknown_rdx_52b2c0;
    } else {
        v23 = *(uint64_t*)v15;
        *(uint128_t*)(v23 + 8) = unknown_xmm15_52b26e;
    }
    *(uint64_t*)(v23 + 0x20) = 0;
    uint64_t v24 = *(uint64_t*)v18;
    *(uint64_t*)(v23 + 0x28) = v24;
    uint64_t v25 = *(uint64_t*)v17;
    *(uint64_t*)(v23 + 0x30) = v25;
    if (g_6c06f0 != 0) {
        v24 = runtime_gcWriteBarrierCX(v24, v25, *(uint64_t*)v16, v23 + 0x38, &rsi=v21, &r8=v23) /* arguments inferred */;
        v20 = unknown_rdx_52b300;
    } else {
        *(uint64_t*)(v23 + 0x38) = *(uint64_t*)v16;
    }
    *(uint64_t*)(v23 + 0x40) = 0;
    *(uint128_t*)(v23 + 0x80) = unknown_xmm15_52b26e;
    if (g_6c06f0 != 0) {
        v24 = runtime_gcWriteBarrierR9(v24, &rsi=v21, &r8=v23) /* arguments inferred */;
        v20 = unknown_rdx_52b335;
    } else {
        *(uint64_t*)(v23 + 0x90) = 0;
    }
    uint64_t v26 = v1 - 0x70;
    *(uint64_t*)v26 = v21;
    uint64_t v27 = v1 - 0xa0;
    *(uint64_t*)v27 = v20;
    uint32_t v28 = *(uint32_t*)(v23 + 0xd0);
    if (v28 != 0) {
        runtime_mapdelete_fast32(&g_541fa0, *(uint64_t*)(*(uint64_t*)v14 + 0x160), v28) /* arguments inferred */;
        v24 = *(uint64_t*)v18;
        v23 = *(uint64_t*)v15;
    }
    uint64_t v29 = v23 + 0xd0;
    if (g_6c06f0 != 0) {
        runtime_typedmemclr(&g_55a680, v29) /* arguments inferred */;
        v30 = *(uint64_t*)v18;
        v23 = *(uint64_t*)v15;
    } else {
        *(uint64_t*)(v1 - 0xe8) = v12;
        v30 = sub_46280b(v24) /* arguments inferred */;
    }
    uint64_t v31 = v23 + 0x60;
    uint64_t v32 = *(uint64_t*)v31 + 1;
    *(uint64_t*)v31 = v32;
    struct s_52b200_1 *v33 = (struct s_52b200_1 *)*(uint64_t*)v14;
    uint64_t v34 = v33->field_18 * 0xf4240;
    uint64_t v35 = 1;
    while ((int64_t)v35 < (int64_t)((int64_t)v32 < 1 ? 1 : v32)) {
        v34 = v34 << 1;
        if ((int64_t)v34 >= (int64_t)(v33->field_20 * 0xf4240)) break;
        v35 = v35 + 1;
    }
    uint64_t v36;
    uint64_t v38;
    uint64_t v37 = time_Time_Add(v30, &rbx=v36, &rcx=v38) /* arguments inferred */;
    uint64_t v39 = *(uint64_t*)v15;
    *(uint64_t*)(v39 + 0x68) = v37;
    *(uint64_t*)(v39 + 0x70) = v36;
    if (g_6c06f0 != 0) {
        runtime_gcWriteBarrierCX(v37) /* arguments inferred */;
        v39 = unknown_rdx_52b4a2;
    } else {
        *(uint64_t*)(v39 + 0x78) = v38;
    }
    uint64_t *v40 = *(uint64_t **)v27;
    if (v40 != 0) {
        uint64_t v41 = ((uint64_t (*)())v40[3])(*(uint64_t*)v26) /* arguments inferred */;
        v43 = runtime_concatstring3(0, &g_5659a8, 0xf, v41, &rbx=v42) /* arguments inferred */;
        v39 = *(uint64_t*)v15;
    } else {
        v42 = 0x18;
        v43 = (uint64_t)&g_568c48;
    }
    uint64_t v44 = v1 - 0x98;
    *(uint64_t*)v44 = v42;
    uint64_t v45 = v1 - 0x68;
    *(uint64_t*)v45 = v43;
    uint64_t v46 = main___Svc__label(*(uint64_t*)v39) /* arguments inferred */;
    uint64_t v47 = *(uint64_t*)(*(uint64_t*)v15 + 0x60);
    struct s_52b200_2 *v48 = (struct s_52b200_2 *)*(uint64_t*)v14;
    uint64_t v49 = v48->field_18 * 0xf4240;
    uint64_t v50 = 1;
    while ((int64_t)v50 < (int64_t)((int64_t)v47 < 1 ? 1 : v47)) {
        v49 = v49 << 1;
        if ((int64_t)v49 >= (int64_t)(v48->field_20 * 0xf4240)) break;
        v50 = v50 + 1;
    }
    uint64_t v51 = v1 - 0x90;
    *(uint64_t*)v51 = v49;
    uint64_t v52 = v1 - 0x88;
    *(uint64_t*)v52 = v48->field_20;
    uint64_t v53 = v1 - 0x48;
    *(uint128_t*)v53 = unknown_xmm15_52b508;
    uint64_t v54 = v1 - 0x38;
    *(uint128_t*)v54 = unknown_xmm15_52b508;
    uint64_t v55 = v1 - 0x28;
    *(uint128_t*)v55 = unknown_xmm15_52b508;
    uint64_t v56 = v1 - 0x18;
    *(uint128_t*)v56 = unknown_xmm15_52b508;
    uint64_t v57 = runtime_convTstring(v46) /* arguments inferred */;
    *(uint64_t*)v53 = (uint64_t)&g_53b540;
    *(uint64_t*)(v1 - 0x40) = v57;
    uint64_t v58 = runtime_convTstring(*(uint64_t*)v45, *(uint64_t*)v44, (uint64_t)&g_53b540) /* arguments inferred */;
    *(uint64_t*)v54 = (uint64_t)&g_53b540;
    *(uint64_t*)(v1 - 0x30) = v58;
    uint64_t v59 = *(uint64_t*)v52 * 0xf4240;
    uint64_t v60 = (int64_t)*(uint64_t*)v51 > (int64_t)v59 ? v59 : *(uint64_t*)v51;
    int64_t v61 = (uint64_t)(((__int128)(int64_t)0x44b82fa09b5a52cc * (__int128)(int64_t)(v60)) >> 64);
    uint64_t v62 = (uint64_t)(v61 >> 28) - (uint64_t)((int64_t)v60 >> 63);
    uint128_t v63 = __x86_float_bits64_integer_bits64_from_signed__xmm0(mxcsr=v10, xmm0=0, src=v62);
    uint128_t v64 = __x86_float_bits64_integer_bits64_from_signed__xmm1(mxcsr=v10, xmm1=0, src=v60 - v62 * 0x3b9aca00);
    uint128_t v65 = __x86_float_bits64_divide__xmm1(mxcsr=v10, xmm1=v64, src=(uint64_t)g_59c778);
    uint128_t v66 = __x86_float_bits64_add__xmm0(mxcsr=v10, xmm0=v63, src=(uint64_t)v65);
    uint64_t v67 = runtime_convT64(v66) /* arguments inferred */;
    *(uint64_t*)v55 = (uint64_t)&g_53a700;
    *(uint64_t*)(v1 - 0x20) = v67;
    uint64_t v68 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v15 + 0x60)) /* arguments inferred */;
    *(uint64_t*)v56 = (uint64_t)&g_53ae00;
    *(uint64_t*)(v1 - 0x10) = v68;
    uint64_t v69 = fmt_Sprintf(&g_56fe08, 0x4b, v53, 4, 4) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)(*(uint64_t*)v14 + 0x78), v69) /* arguments inferred */;
    return 1;
}
