struct s_8b5d40_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
};
struct s_8b5d40_2 {
    uint8_t pad_0[0x40];
    uint64_t field_40;
    uint64_t field_48;
};
struct s_8b5d40_3 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 31 calls with inferred arguments; 1 store overwritten before any read not shown
uint64_t main___gmServer__postOne(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8, uint64_t r9, uint64_t r10) {
    extern uint32_t g_e0ff30;
    extern uint64_t g_db68d8;
    uint64_t v12;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = r10;
    uint64_t v6 = r9;
    uint64_t v7 = rbx;
    uint64_t v8 = rcx;
    uint64_t v9 = rdi;
    uint64_t v10 = rsi;
    uint64_t v11 = r8;
    while (true) {
        v12 = v1 - 0x80;
        if (v12 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 0x20) = v4;
        *(uint32_t*)(v1 + 0x28) = v7;
        *(uint64_t*)(v1 + 0x30) = v8;
        *(uint64_t*)(v1 + 0x38) = v9;
        *(uint64_t*)(v1 + 0x40) = v10;
        *(uint64_t*)(v1 + 0x48) = v11;
        *(uint64_t*)(v1 + 0x50) = v6;
        *(uint64_t*)(v1 + 0x58) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_8b6320 + 0x20);
        v7 = *(uint32_t*)(unknown_rsp_8b6320 + 0x28);
        v8 = *(uint64_t*)(unknown_rsp_8b6320 + 0x30);
        v9 = *(uint64_t*)(unknown_rsp_8b6320 + 0x38);
        v10 = *(uint64_t*)(unknown_rsp_8b6320 + 0x40);
        v11 = *(uint64_t*)(unknown_rsp_8b6320 + 0x48);
        v6 = *(uint64_t*)(unknown_rsp_8b6320 + 0x50);
        v5 = *(uint64_t*)(unknown_rsp_8b6320 + 0x58);
        v1 = unknown_rsp_8b6320;
        v2 = unknown_r14_8b6320;
        v3 = unknown_rbp_8b6320;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v13 = v1 - 0x10;
    *(uint64_t*)v13 = 0;
    uint64_t v14 = v1 + 0x20;
    *(uint64_t*)v14 = v4;
    uint64_t v15 = v1 + 0x58;
    *(uint64_t*)v15 = v5;
    uint64_t v16 = v1 + 0x50;
    *(uint64_t*)v16 = v6;
    uint64_t v17 = v1 - 0xc1;
    *(uint8_t*)v17 = 0;
    uint64_t v18 = v1 + 0x28;
    *(uint32_t*)v18 = v7;
    uint64_t v19 = v1 + 0x30;
    *(uint64_t*)v19 = v8;
    uint64_t v20 = v1 + 0x38;
    *(uint64_t*)v20 = v9;
    uint64_t v21 = v1 + 0x40;
    *(uint64_t*)v21 = v10;
    uint64_t v22 = v1 + 0x48;
    *(uint64_t*)v22 = v11;
    uint64_t v23 = v1 - 0xc0;
    *(uint64_t*)v23 = 0;
    uint64_t v24 = v1 - 0xb0;
    *(uint64_t*)v24 = 0;
    struct s_8b5d40_1 *v25 = (struct s_8b5d40_1 *)runtime_newobject(&g_91c380, v7, v8, v9, v10, v11, v6, v5) /* arguments inferred */;
    v25->field_8 = *(uint64_t*)(v1 + 0x10);
    v25->field_10 = *(uint64_t*)(v1 + 0x18);
    if (g_e0ff30 != 0) {
        v25 = (struct s_8b5d40_1 *)runtime_gcWriteBarrierDX(v25) /* arguments inferred */;
    } else {
        v25->field_0 = *(uint64_t*)(v1 + 8);
    }
    *(uint64_t*)(v1 - 0xa8) = (uint64_t)v25;
    v25->field_18 = 0;
    v25->field_20 = 0xffffffffffffffff;
    uint64_t v26 = v1 - 0x68;
    *(uint64_t*)v26 = *(uint64_t*)(*(uint64_t*)v14 + 8);
    uint64_t v27 = runtime_concatstring2(0, *(uint64_t*)v21, *(uint64_t*)v22, *(uint64_t*)v16, *(uint64_t*)v15) /* arguments inferred */;
    uint64_t v29;
    uint64_t v28 = net_http___Client__Post(*(uint64_t*)v26, v27, &rbx=v29) /* arguments inferred */;
    if (v29 != 0) {
        uint64_t v30 = runtime_makemap_small(v28) /* arguments inferred */;
        uint64_t v31 = v1 - 0x70;
        *(uint64_t*)v31 = v30;
        uint64_t *v32 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, v30, &g_94c153, 2) /* arguments inferred */;
        *v32 = (uint64_t)&g_8ea1c0;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierCX(v32) /* arguments inferred */;
        } else {
            v32[1] = (uint64_t)&g_d81120;
        }
        uint64_t v33 = v1 - 0x40;
        *(uint128_t*)v33 = unknown_xmm15_8b5ec0;
        uint64_t v34 = v1 - 0x30;
        *(uint128_t*)v34 = unknown_xmm15_8b5ec0;
        uint64_t v35 = v1 - 0x20;
        *(uint128_t*)v35 = unknown_xmm15_8b5ec0;
        uint64_t v36 = runtime_convTstring(*(uint64_t*)v21, *(uint64_t*)v22) /* arguments inferred */;
        *(uint64_t*)v33 = (uint64_t)&g_8ec380;
        *(uint64_t*)(v1 - 0x38) = v36;
        uint64_t v37 = runtime_convT32(*(uint32_t*)v18) /* arguments inferred */;
        *(uint64_t*)v34 = (uint64_t)&g_8ec4c0;
        *(uint64_t*)(v1 - 0x28) = v37;
        uint64_t v38 = runtime_convTstring(*(uint64_t*)v19, *(uint64_t*)v20, (uint64_t)&g_8ec4c0) /* arguments inferred */;
        *(uint64_t*)v35 = (uint64_t)&g_8ec380;
        *(uint64_t*)(v1 - 0x18) = v38;
        uint64_t v39 = fmt_Sprintf(&g_97065c, 0x3a, v33, 3, 3) /* arguments inferred */;
        uint64_t v40 = runtime_convTstring(v39) /* arguments inferred */;
        uint64_t v41 = v1 - 0x78;
        *(uint64_t*)v41 = v40;
        uint64_t *v42 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v31, &g_94c540, 3) /* arguments inferred */;
        *v42 = (uint64_t)&g_8ec380;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierCX(v42) /* arguments inferred */;
        } else {
            v42[1] = *(uint64_t*)v41;
        }
        *(uint64_t*)v23 = 0x1f6;
        *(uint64_t*)v24 = *(uint64_t*)v31;
        return *(uint64_t*)v23;
    }
    uint64_t v43 = v1 - 0xa0;
    *(uint64_t*)v43 = v28;
    uint64_t v44 = v1 - 0x58;
    uint64_t v45 = *(uint64_t*)(v28 + 0x40);
    uint64_t v46 = *(uint64_t*)(v28 + 0x48);
    *(uint128_t*)v44 = unknown_xmm15_8b5e8b;
    uint64_t v47 = v1 - 0x48;
    *(uint64_t*)v44 = (uint64_t)main___gmServer__postOne_func1 /* 0x8b6360 */;
    *(uint64_t*)(v1 - 0x50) = v45;
    *(uint64_t*)v47 = v46;
    *(uint64_t*)v13 = v44;
    *(uint8_t*)v17 = 1;
    uint64_t v48 = runtime_newobject(&g_8fd7e0, (uint64_t)main___gmServer__postOne_func1 /* 0x8b6360 */, v44) /* arguments inferred */;
    uint64_t v49 = v1 - 0x60;
    *(uint64_t*)v49 = v48;
    struct s_8b5d40_2 *v50 = (struct s_8b5d40_2 *)*(uint64_t*)v43;
    uint64_t v51 = v1 - 0x98;
    *(uint64_t*)v51 = v50->field_48;
    uint64_t v53;
    uint64_t v54;
    uint64_t v52 = runtime_convI2I(&g_905540, v50->field_40, v50, &rbx=v53, &rcx=v54) /* arguments inferred */;
    *(uint64_t*)v12 = v52;
    uint64_t v55 = runtime_newobject(&g_9141c0, /*?*/ v53, /*?*/ v54) /* arguments inferred */;
    *(uint64_t*)v55 = *(uint64_t*)v12;
    if (g_e0ff30 != 0) {
        v55 = runtime_gcWriteBarrierCX(v55) /* arguments inferred */;
    } else {
        *(uint64_t*)(v55 + 8) = *(uint64_t*)v51;
    }
    uint64_t v56 = v1 - 0x88;
    *(uint64_t*)v56 = v55;
    *(uint64_t*)(v55 + 0x10) = 0x100000;
    uint64_t v57 = runtime_newobject(&g_9386a0) /* arguments inferred */;
    *(uint64_t*)v57 = (uint64_t)&g_aabd20;
    if (g_e0ff30 != 0) {
        v57 = runtime_gcWriteBarrierDX(v57) /* arguments inferred */;
    } else {
        *(uint64_t*)(v57 + 8) = *(uint64_t*)v56;
    }
    uint64_t v58 = encoding_json___Decoder__Decode(v57, &g_8e3840, *(uint64_t*)v49) /* arguments inferred */;
    uint64_t *v59 = *(uint64_t **)v49;
    if (*v59 == 0) {
        uint64_t v60 = runtime_makemap_small(v58) /* arguments inferred */;
        uint64_t v61 = v1 - 0x90;
        *(uint64_t*)v61 = v60;
        uint64_t v62 = v1 - 0xb8;
        *(uint64_t*)v62 = *(uint64_t*)(*(uint64_t*)v43 + 0x10);
        uint64_t *v63 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, v60, &g_94c153, 2) /* arguments inferred */;
        *v63 = (uint64_t)&g_8ea1c0;
        uint64_t v64 = (uint64_t)(*(uint64_t*)v62 == 0xc8) * 8 + 0xd81120;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierCX(v63) /* arguments inferred */;
        } else {
            v63[1] = v64;
        }
        struct s_8b5d40_3 *v65 = (struct s_8b5d40_3 *)runtime_mapaccess1_fast64(&g_8fc7c0, g_db68d8, *(uint64_t*)(*(uint64_t*)v43 + 0x10)) /* arguments inferred */;
        uint64_t v66 = runtime_convTstring(v65->field_0, v65->field_8) /* arguments inferred */;
        uint64_t v67 = v1 - 0x78;
        *(uint64_t*)v67 = v66;
        uint64_t *v68 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v61, &g_94c540, 3) /* arguments inferred */;
        *v68 = (uint64_t)&g_8ec380;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrier(*(uint64_t*)v67) /* arguments inferred */;
            v59 = *(uint64_t **)v49;
            runtime_gcWriteBarrier(*(uint64_t*)v61) /* arguments inferred */;
        } else {
            v68[1] = *(uint64_t*)v67;
            v59 = *(uint64_t **)v49;
            *v59 = *(uint64_t*)v61;
        }
    }
    uint64_t v69 = *v59;
    *(uint64_t*)v23 = *(uint64_t*)(*(uint64_t*)v43 + 0x10);
    *(uint64_t*)v24 = v69;
    *(uint8_t*)v17 = 0;
    uint64_t v70 = *(uint64_t*)(*(uint64_t*)v13);
    ((uint64_t (*)())v70)(v70) /* arguments inferred */;
    return *(uint64_t*)v23;
}
