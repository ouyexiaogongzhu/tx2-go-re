struct s_62ca80_1 {
    uint8_t pad_0[0x40];
    uint64_t field_40;
    uint64_t field_48;
};
struct s_62ca80_2 {
    uint8_t field_0;
    uint8_t pad_1[7];
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
};
struct s_62ca80_3 {
    uint8_t pad_0[0x20];
    uint64_t field_20;
    uint64_t field_28;
};
// assumes: go_internal_amd64 at 23 calls with inferred arguments; 1 store overwritten before any read not shown
uint64_t main_fetchChars(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    extern uint32_t g_bf69a0;
    uint64_t v9, v61, v62, v72, v73;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rdi;
    uint64_t v6 = rcx;
    uint128_t v7 = xmm15;
    uint64_t v8 = rbx;
    while (true) {
        v9 = v1 - 0xb8;
        if (v9 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v8;
        *(uint64_t*)(v1 + 0x18) = v6;
        *(uint64_t*)(v1 + 0x20) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_62d175 + 8);
        v8 = *(uint64_t*)(unknown_rsp_62d175 + 0x10);
        v6 = *(uint64_t*)(unknown_rsp_62d175 + 0x18);
        v5 = *(uint64_t*)(unknown_rsp_62d175 + 0x20);
        v1 = unknown_rsp_62d175;
        v2 = unknown_r14_62d175;
        v3 = unknown_rbp_62d175;
        v7 = unknown_xmm15_62d175;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 8) = v4;
    uint64_t v10 = v1 - 0x10;
    *(uint64_t*)v10 = 0;
    uint64_t v11 = v1 + 0x20;
    *(uint64_t*)v11 = v5;
    uint64_t v12 = v1 + 0x18;
    *(uint64_t*)v12 = v6;
    uint64_t v13 = v1 - 0xf9;
    *(uint8_t*)v13 = 0;
    uint64_t v14 = v1 - 0x60;
    *(uint64_t*)v14 = 0;
    uint64_t v15 = v1 - 0x58;
    *(uint128_t*)v15 = v7;
    uint64_t v16 = v1 - 0x70;
    *(uint128_t*)v16 = v7;
    uint64_t v19;
    uint64_t v18;
    uint64_t v17 = main_normalizeBase(v4, v8, v6, v5, &rbx=v19, &rcx=v18) /* arguments inferred */;
    if (v18 != 0) {
        uint64_t v21;
        uint64_t v20 = ((uint64_t (*)())*(uint64_t*)(v18 + 0x18))(/* unknown arguments */&rbx=v21);
        *(uint64_t*)v14 = 0;
        *(uint128_t*)v15 = unknown_xmm15_62d0c5;
        *(uint64_t*)v16 = v20;
        *(uint64_t*)(v1 - 0x68) = v21;
        return *(uint64_t*)v14;
    }
    uint64_t v22 = v1 - 0xc8;
    *(uint64_t*)v22 = v19;
    uint64_t v23 = v1 - 0x88;
    *(uint64_t*)v23 = v17;
    uint64_t v24 = net_url_escape(*(uint64_t*)v12, *(uint64_t*)v11, 6) /* arguments inferred */;
    uint64_t v26;
    uint64_t v25 = runtime_concatstring3(0, *(uint64_t*)v23, *(uint64_t*)v22, &g_69a1f2, 0x10, v24, &rbx=v26) /* arguments inferred */;
    *(uint64_t*)v9 = v25;
    uint64_t v27 = v1 - 0xf0;
    *(uint64_t*)v27 = v26;
    uint64_t v28 = runtime_newobject(&g_67b0a0) /* arguments inferred */;
    *(uint64_t*)(v28 + 0x28) = 0x2540be400;
    uint64_t v30;
    struct s_62ca80_1 *v29 = (struct s_62ca80_1 *)net_http___Client__Get(v28, *(uint64_t*)v9, *(uint64_t*)v27, &rbx=v30) /* arguments inferred */;
    if (v30 != 0) {
        *(uint64_t*)v14 = 0;
        *(uint128_t*)v15 = unknown_xmm15_62cb8a;
        *(uint64_t*)v16 = (uint64_t)&g_6aac49;
        *(uint64_t*)(v1 - 0x68) = 0x55;
        return *(uint64_t*)v14;
    }
    uint64_t v31 = v1 - 0xa0;
    *(uint64_t*)v31 = (uint64_t)v29;
    uint64_t v32 = v1 - 0x48;
    uint64_t v33 = v29->field_40;
    uint64_t v34 = v29->field_48;
    *(uint128_t*)v32 = unknown_xmm15_62cb8a;
    uint64_t v35 = v1 - 0x38;
    *(uint64_t*)v32 = (uint64_t)main_fetchChars_func1 /* 0x62d1a0 */;
    *(uint64_t*)(v1 - 0x40) = v33;
    *(uint64_t*)v35 = v34;
    *(uint64_t*)v10 = v32;
    *(uint8_t*)v13 = 1;
    uint64_t v36 = v29->field_48;
    uint64_t v37 = v1 - 0x98;
    *(uint64_t*)v37 = v36;
    uint64_t v40;
    uint64_t v39;
    uint64_t v38 = runtime_convI2I(&g_6602c0, v29->field_40, v36, &rbx=v40, &rcx=v39) /* arguments inferred */;
    uint64_t v41 = v1 - 0x80;
    *(uint64_t*)v41 = v38;
    uint64_t *v42 = (uint64_t *)runtime_newobject(&g_66b080, /*?*/ v40, /*?*/ v39) /* arguments inferred */;
    *v42 = *(uint64_t*)v41;
    if (g_bf69a0 != 0) {
        v42 = (uint64_t *)runtime_gcWriteBarrierCX(v42) /* arguments inferred */;
    } else {
        v42[1] = *(uint64_t*)v37;
    }
    v42[2] = 0x400000;
    uint64_t v45;
    uint64_t v44;
    uint64_t v43 = io_ReadAll(&g_711020, v42, &rbx=v45, &rcx=v44) /* arguments inferred */;
    uint64_t v46 = v1 - 0x90;
    *(uint64_t*)v46 = v43;
    uint64_t v47 = v1 - 0xd8;
    *(uint64_t*)v47 = v45;
    uint64_t v48 = v1 - 0xd0;
    *(uint64_t*)v48 = v44;
    uint64_t v49 = runtime_newobject(&g_66fe80) /* arguments inferred */;
    uint64_t v50 = v1 - 0x78;
    *(uint64_t*)v50 = v49;
    encoding_json_Unmarshal(*(uint64_t*)v46, *(uint64_t*)v47, *(uint64_t*)v48, &g_648960, v49) /* arguments inferred */;
    uint64_t v51 = *(uint64_t*)(*(uint64_t*)v31 + 0x10);
    if (v51 == 0xc8) {
        struct s_62ca80_2 *v52 = (struct s_62ca80_2 *)*(uint64_t*)v50;
        if (v52->field_0 != 0) {
            uint64_t v53 = v52->field_10;
            uint64_t v54 = v52->field_18;
            *(uint64_t*)v14 = v52->field_8;
            *(uint64_t*)v15 = v53;
            *(uint64_t*)(v1 - 0x50) = v54;
            *(uint128_t*)v16 = unknown_xmm15_62ccb1;
            *(uint8_t*)v13 = 0;
            uint64_t v55 = *(uint64_t*)(*(uint64_t*)v10);
            ((uint64_t (*)())v55)(v55, v53, v54) /* arguments inferred */;
            return *(uint64_t*)v14;
        }
        uint64_t v56 = v52->field_20;
        uint64_t v57 = v1 - 0xa8;
        *(uint64_t*)v57 = v56;
        uint64_t v58 = v52->field_28;
        uint64_t v59 = v1 - 0xe0;
        *(uint64_t*)v59 = v58;
        uint64_t v60;
        strings_TrimSpace(v56, v58, v52, &rbx=v60) /* arguments inferred */;
        if (v60 != 0) {
            v61 = *(uint64_t*)v59;
            v62 = *(uint64_t*)v57;
        } else {
            v61 = 0x18;
            v62 = (uint64_t)&g_69e225;
        }
        *(uint64_t*)v14 = 0;
        *(uint128_t*)v15 = unknown_xmm15_62cd00;
        *(uint64_t*)v16 = v62;
        *(uint64_t*)(v1 - 0x68) = v61;
        *(uint8_t*)v13 = 0;
        uint64_t v63 = *(uint64_t*)(*(uint64_t*)v10);
        ((uint64_t (*)())v63)(v63) /* arguments inferred */;
        return *(uint64_t*)v14;
    }
    if (v51 == 0x191) {
        *(uint64_t*)v14 = 0;
        *(uint128_t*)v15 = unknown_xmm15_62ccb1;
        *(uint64_t*)v16 = (uint64_t)&g_69914c;
        *(uint64_t*)(v1 - 0x68) = 0xc;
        *(uint8_t*)v13 = 0;
        uint64_t v64 = *(uint64_t*)(*(uint64_t*)v10);
        ((uint64_t (*)())v64)(v64) /* arguments inferred */;
        return *(uint64_t*)v14;
    }
    if (v51 == 0x194) {
        *(uint64_t*)v14 = 0;
        *(uint128_t*)v15 = unknown_xmm15_62ccb1;
        *(uint64_t*)v16 = (uint64_t)&g_6aaea4;
        *(uint64_t*)(v1 - 0x68) = 0x59;
        *(uint8_t*)v13 = 0;
        uint64_t v65 = *(uint64_t*)(*(uint64_t*)v10);
        ((uint64_t (*)())v65)(v65) /* arguments inferred */;
        return *(uint64_t*)v14;
    }
    struct s_62ca80_3 *v66 = (struct s_62ca80_3 *)*(uint64_t*)v50;
    uint64_t v67 = v66->field_20;
    uint64_t v68 = v1 - 0xb0;
    *(uint64_t*)v68 = v67;
    uint64_t v69 = v66->field_28;
    uint64_t v70 = v1 - 0xe8;
    *(uint64_t*)v70 = v69;
    uint64_t v71;
    strings_TrimSpace(v67, v69, v66, &rbx=v71) /* arguments inferred */;
    if (v71 != 0) {
        v72 = *(uint64_t*)v70;
        v73 = *(uint64_t*)v68;
    } else {
        v72 = 0xf;
        v73 = (uint64_t)&g_69a173;
    }
    uint64_t v74 = v1 - 0xc0;
    *(uint64_t*)v74 = v73;
    uint64_t v75 = v1 - 0xf8;
    *(uint64_t*)v75 = v72;
    uint64_t v76 = v1 - 0x30;
    *(uint128_t*)v76 = unknown_xmm15_62ce4a;
    uint64_t v77 = v1 - 0x20;
    *(uint128_t*)v77 = unknown_xmm15_62ce4a;
    uint64_t v78 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v31 + 0x10)) /* arguments inferred */;
    *(uint64_t*)v76 = (uint64_t)&g_64d180;
    *(uint64_t*)(v1 - 0x28) = v78;
    uint64_t v79 = runtime_convTstring(*(uint64_t*)v74, *(uint64_t*)v75, (uint64_t)&g_64d180) /* arguments inferred */;
    *(uint64_t*)v77 = (uint64_t)&g_64d980;
    *(uint64_t*)(v1 - 0x18) = v79;
    uint64_t v81;
    uint64_t v80 = fmt_Sprintf(&g_698cc0, 0xc, v76, 2, 2, &rbx=v81) /* arguments inferred */;
    *(uint64_t*)v14 = 0;
    *(uint128_t*)v15 = unknown_xmm15_62cef8;
    *(uint64_t*)v16 = v80;
    *(uint64_t*)(v1 - 0x68) = v81;
    *(uint8_t*)v13 = 0;
    ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v10))(v80) /* arguments inferred */;
    return *(uint64_t*)v14;
}
