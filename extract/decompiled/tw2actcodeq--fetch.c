struct s_627840_1 {
    uint8_t pad_0[0x40];
    uint64_t field_40;
    uint64_t field_48;
};
struct s_627840_2 {
    uint8_t field_0;
    uint8_t pad_1[0x67];
    uint64_t field_68;
    uint64_t field_70;
};
struct s_627840_3 {
    uint8_t pad_0[0x68];
    uint64_t field_68;
    uint64_t field_70;
};
// assumes: go_internal_amd64 at 30 calls with inferred arguments; 1 store overwritten before any read not shown
uint64_t main_fetch(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    extern uint32_t g_bf69a0;
    uint64_t v9, v65, v66, v69, v78, v79;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdi;
    uint64_t v5 = rcx;
    uint64_t v6 = rbx;
    uint64_t v7 = rax;
    uint128_t v8 = xmm15;
    while (true) {
        v9 = v1 - 0xc8;
        if (v9 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v7;
        *(uint64_t*)(v1 + 0x10) = v6;
        *(uint64_t*)(v1 + 0x18) = v5;
        *(uint64_t*)(v1 + 0x20) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v7 = *(uint64_t*)(unknown_rsp_627fcf + 8);
        v6 = *(uint64_t*)(unknown_rsp_627fcf + 0x10);
        v5 = *(uint64_t*)(unknown_rsp_627fcf + 0x18);
        v4 = *(uint64_t*)(unknown_rsp_627fcf + 0x20);
        v1 = unknown_rsp_627fcf;
        v2 = unknown_r14_627fcf;
        v3 = unknown_rbp_627fcf;
        v8 = unknown_xmm15_627fcf;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v10 = v1 - 0x10;
    *(uint64_t*)v10 = 0;
    uint64_t v11 = v1 + 0x20;
    *(uint64_t*)v11 = v4;
    uint64_t v12 = v1 + 0x18;
    *(uint64_t*)v12 = v5;
    uint64_t v13 = v1 + 0x10;
    *(uint64_t*)v13 = v6;
    uint64_t v14 = v1 + 8;
    *(uint64_t*)v14 = v7;
    uint64_t v15 = v1 - 0x109;
    *(uint8_t*)v15 = 0;
    *(uint64_t*)v9 = 0;
    uint64_t v16 = v1 - 0x68;
    *(uint128_t*)v16 = v8;
    uint64_t v19;
    uint64_t v18;
    uint64_t v17;
    uint64_t v20 = main_normalizeBase(v7, v6, v5, v4, &rbx=v19, &rcx=v18, &rdi=v17) /* arguments inferred */;
    if (v18 != 0) {
        *(uint64_t*)v9 = 0;
        *(uint64_t*)v16 = v18;
        *(uint64_t*)(v1 - 0x60) = v17;
        return *(uint64_t*)v9;
    }
    uint64_t v21 = v1 - 0xd0;
    *(uint64_t*)v21 = v19;
    uint64_t v22 = v1 - 0x80;
    *(uint64_t*)v22 = v20;
    uint64_t v23 = net_url_escape(*(uint64_t*)v12, *(uint64_t*)v11, 6) /* arguments inferred */;
    uint64_t v24;
    uint64_t v25 = runtime_concatstring3(0, *(uint64_t*)v22, *(uint64_t*)v21, &g_69ae46, 0x12, v23, &rbx=v24) /* arguments inferred */;
    uint64_t v26 = v1 - 0xb0;
    *(uint64_t*)v26 = v25;
    uint64_t v27 = v1 - 0xf8;
    *(uint64_t*)v27 = v24;
    uint64_t v28 = runtime_newobject(&g_67b0a0) /* arguments inferred */;
    *(uint64_t*)(v28 + 0x28) = 0x1dcd65000;
    uint64_t v29;
    struct s_627840_1 *v30 = (struct s_627840_1 *)net_http___Client__Get(v28, *(uint64_t*)v26, *(uint64_t*)v27, &rbx=v29) /* arguments inferred */;
    if (v29 != 0) {
        uint64_t v31 = v1 - 0x58;
        *(uint128_t*)v31 = unknown_xmm15_62794a;
        uint64_t v32 = runtime_convTstring(*(uint64_t*)v14, *(uint64_t*)v13) /* arguments inferred */;
        *(uint64_t*)v31 = (uint64_t)&g_64d980;
        *(uint64_t*)(v1 - 0x50) = v32;
        uint64_t v33;
        uint64_t v34 = fmt_Errorf(&g_6aadf6, 0x56, v31, 1, 1, &rbx=v33) /* arguments inferred */;
        *(uint64_t*)v9 = 0;
        *(uint64_t*)v16 = v34;
        *(uint64_t*)(v1 - 0x60) = v33;
        return *(uint64_t*)v9;
    }
    uint64_t v35 = v1 - 0x98;
    *(uint64_t*)v35 = (uint64_t)v30;
    uint64_t v36 = v1 - 0x48;
    uint64_t v37 = v30->field_40;
    uint64_t v38 = v30->field_48;
    *(uint128_t*)v36 = unknown_xmm15_62794a;
    uint64_t v39 = v1 - 0x38;
    *(uint64_t*)v36 = (uint64_t)main_fetch_func1 /* 0x628000 */;
    *(uint64_t*)(v1 - 0x40) = v37;
    *(uint64_t*)v39 = v38;
    *(uint64_t*)v10 = v36;
    *(uint8_t*)v15 = 1;
    uint64_t v40 = v30->field_48;
    uint64_t v41 = v1 - 0x90;
    *(uint64_t*)v41 = v40;
    uint64_t v43;
    uint64_t v42;
    uint64_t v44 = runtime_convI2I(&g_6602c0, v30->field_40, v40, &rbx=v43, &rcx=v42) /* arguments inferred */;
    uint64_t v45 = v1 - 0x78;
    *(uint64_t*)v45 = v44;
    uint64_t *v46 = (uint64_t *)runtime_newobject(&g_66b080, /*?*/ v43, /*?*/ v42) /* arguments inferred */;
    *v46 = *(uint64_t*)v45;
    if (g_bf69a0 != 0) {
        v46 = (uint64_t *)runtime_gcWriteBarrierCX(v46) /* arguments inferred */;
    } else {
        v46[1] = *(uint64_t*)v41;
    }
    v46[2] = 0x100000;
    uint64_t v48;
    uint64_t v47;
    uint64_t v49 = io_ReadAll(&g_711020, v46, &rbx=v48, &rcx=v47) /* arguments inferred */;
    uint64_t v50 = v1 - 0x88;
    *(uint64_t*)v50 = v49;
    uint64_t v51 = v1 - 0xe0;
    *(uint64_t*)v51 = v48;
    uint64_t v52 = v1 - 0xd8;
    *(uint64_t*)v52 = v47;
    uint64_t v53 = runtime_newobject(&g_687f40) /* arguments inferred */;
    uint64_t v54 = v1 - 0x70;
    *(uint64_t*)v54 = v53;
    encoding_json_Unmarshal(*(uint64_t*)v50, *(uint64_t*)v51, *(uint64_t*)v52, &g_646c60, v53) /* arguments inferred */;
    uint64_t v55 = *(uint64_t*)(*(uint64_t*)v35 + 0x10);
    if ((int64_t)v55 > 0x191) {
        if (v55 == 0x194) {
            uint64_t v56 = runtime_newobject(&g_663c80) /* arguments inferred */;
            *(uint64_t*)(v56 + 8) = 0x58;
            *(uint64_t*)v56 = (uint64_t)&g_6aae4c;
            *(uint64_t*)v9 = 0;
            *(uint64_t*)v16 = (uint64_t)&g_710fc0;
            *(uint64_t*)(v1 - 0x60) = v56;
            *(uint8_t*)v15 = 0;
            ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v10))(v56) /* arguments inferred */;
            return *(uint64_t*)v9;
        }
        if (v55 == 0x1ad) {
            uint64_t v57 = runtime_newobject(&g_663c80) /* arguments inferred */;
            *(uint64_t*)(v57 + 8) = 0x2d;
            *(uint64_t*)v57 = (uint64_t)&g_6a6634;
            *(uint64_t*)v9 = 0;
            *(uint64_t*)v16 = (uint64_t)&g_710fc0;
            *(uint64_t*)(v1 - 0x60) = v57;
            *(uint8_t*)v15 = 0;
            ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v10))(v57) /* arguments inferred */;
            return *(uint64_t*)v9;
        }
    } else {
        if (v55 == 0xc8) {
            struct s_627840_2 *v58 = (struct s_627840_2 *)*(uint64_t*)v54;
            if (v58->field_0 != 0) {
                *(uint64_t*)v9 = (uint64_t)v58;
                *(uint128_t*)v16 = unknown_xmm15_627a71;
                *(uint8_t*)v15 = 0;
                uint64_t v59 = *(uint64_t*)(*(uint64_t*)v10);
                ((uint64_t (*)())v59)(v59) /* arguments inferred */;
                return *(uint64_t*)v9;
            }
            uint64_t v60 = v58->field_68;
            uint64_t v61 = v1 - 0xa0;
            *(uint64_t*)v61 = v60;
            uint64_t v62 = v58->field_70;
            uint64_t v63 = v1 - 0xe8;
            *(uint64_t*)v63 = v62;
            uint64_t v64;
            strings_TrimSpace(v60, v62, v58, &rbx=v64) /* arguments inferred */;
            if (v64 != 0) {
                v65 = *(uint64_t*)v61;
                v66 = *(uint64_t*)v63;
            } else {
                v66 = 0x1b;
                v65 = (uint64_t)&g_69f8b2;
            }
            uint64_t v67 = v1 - 0x100;
            *(uint64_t*)v67 = v66;
            uint64_t v68 = v1 - 0xb8;
            *(uint64_t*)v68 = v65;
            v69 = runtime_newobject(&g_663c80) /* arguments inferred */;
            *(uint64_t*)(v69 + 8) = *(uint64_t*)v67;
            if (g_bf69a0 != 0) {
                v69 = runtime_gcWriteBarrierCX(v69) /* arguments inferred */;
            } else {
                *(uint64_t*)v69 = *(uint64_t*)v68;
            }
            *(uint64_t*)v9 = 0;
            *(uint64_t*)v16 = (uint64_t)&g_710fc0;
            *(uint64_t*)(v1 - 0x60) = v69;
            *(uint8_t*)v15 = 0;
            uint64_t v70 = *(uint64_t*)(*(uint64_t*)v10);
            ((uint64_t (*)())v70)(v70) /* arguments inferred */;
            return *(uint64_t*)v9;
        }
        if (v55 == 0x191) {
            uint64_t v71 = runtime_newobject(&g_663c80) /* arguments inferred */;
            *(uint64_t*)(v71 + 8) = 0xc;
            *(uint64_t*)v71 = (uint64_t)&g_69914c;
            *(uint64_t*)v9 = 0;
            *(uint64_t*)v16 = (uint64_t)&g_710fc0;
            *(uint64_t*)(v1 - 0x60) = v71;
            *(uint8_t*)v15 = 0;
            ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v10))(v71) /* arguments inferred */;
            return *(uint64_t*)v9;
        }
    }
    struct s_627840_3 *v72 = (struct s_627840_3 *)*(uint64_t*)v54;
    uint64_t v73 = v72->field_68;
    uint64_t v74 = v1 - 0xa8;
    *(uint64_t*)v74 = v73;
    uint64_t v75 = v72->field_70;
    uint64_t v76 = v1 - 0xf0;
    *(uint64_t*)v76 = v75;
    uint64_t v77;
    strings_TrimSpace(v73, v75, v72, &rbx=v77) /* arguments inferred */;
    if (v77 != 0) {
        v78 = *(uint64_t*)v76;
        v79 = *(uint64_t*)v74;
    } else {
        v79 = (uint64_t)&g_69a173;
        v78 = 0xf;
    }
    uint64_t v80 = v1 - 0x108;
    *(uint64_t*)v80 = v78;
    uint64_t v81 = v1 - 0xc0;
    *(uint64_t*)v81 = v79;
    uint64_t v82 = v1 - 0x30;
    *(uint128_t*)v82 = unknown_xmm15_627caa;
    uint64_t v83 = v1 - 0x20;
    *(uint128_t*)v83 = unknown_xmm15_627caa;
    uint64_t v84 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v35 + 0x10)) /* arguments inferred */;
    *(uint64_t*)v82 = (uint64_t)&g_64d180;
    *(uint64_t*)(v1 - 0x28) = v84;
    uint64_t v85 = runtime_convTstring(*(uint64_t*)v81, *(uint64_t*)v80, (uint64_t)&g_64d180) /* arguments inferred */;
    *(uint64_t*)v83 = (uint64_t)&g_64d980;
    *(uint64_t*)(v1 - 0x18) = v85;
    uint64_t v86;
    uint64_t v87 = fmt_Errorf(&g_6a0039, 0x1c, v82, 2, 2, &rbx=v86) /* arguments inferred */;
    *(uint64_t*)v9 = 0;
    *(uint64_t*)v16 = v87;
    *(uint64_t*)(v1 - 0x60) = v86;
    *(uint8_t*)v15 = 0;
    ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v10))(v87) /* arguments inferred */;
    return *(uint64_t*)v9;
}
