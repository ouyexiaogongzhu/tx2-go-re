struct s_62e880_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
struct s_62e880_2 {
    uint8_t pad_0[0x40];
    uint64_t field_40;
    uint64_t field_48;
};
struct s_62e880_3 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
};
struct s_62e880_4 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
};
// assumes: go_internal_amd64 at 33 calls with inferred arguments; 1 store overwritten before any read not shown
uint64_t main_postJSON(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi) {
    extern uint32_t g_bf69a0;
    uint64_t v10, v63, v64, v65, v66, v67, v68, v70, v71, v72, v73, v74, v75, v76, v77, v78, v79, v80, v94, v95, v98;
    struct s_62e880_4 *v69;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rdi;
    uint64_t v6 = rcx;
    uint64_t v7 = rsi;
    uint128_t v8 = xmm15;
    uint64_t v9 = rbx;
    while (true) {
        v10 = v1 - 0xf0;
        if (v10 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v9;
        *(uint64_t*)(v1 + 0x18) = v6;
        *(uint64_t*)(v1 + 0x20) = v5;
        *(uint64_t*)(v1 + 0x28) = v7;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_62f0d5 + 8);
        v9 = *(uint64_t*)(unknown_rsp_62f0d5 + 0x10);
        v6 = *(uint64_t*)(unknown_rsp_62f0d5 + 0x18);
        v5 = *(uint64_t*)(unknown_rsp_62f0d5 + 0x20);
        v7 = *(uint64_t*)(unknown_rsp_62f0d5 + 0x28);
        v1 = unknown_rsp_62f0d5;
        v2 = unknown_r14_62f0d5;
        v3 = unknown_rbp_62f0d5;
        v8 = unknown_xmm15_62f0d5;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 8) = v4;
    uint64_t v11 = v1 - 0x10;
    *(uint64_t*)v11 = 0;
    uint64_t v12 = v1 + 0x20;
    *(uint64_t*)v12 = v5;
    uint64_t v13 = v1 + 0x18;
    *(uint64_t*)v13 = v6;
    uint64_t v14 = v1 - 0x58;
    *(uint64_t*)v14 = v7;
    uint64_t v15 = v1 - 0x131;
    *(uint8_t*)v15 = 0;
    uint64_t v16 = v1 - 0xd8;
    *(uint64_t*)v16 = 0;
    uint64_t v17 = v1 - 0x48;
    *(uint128_t*)v17 = v8;
    uint64_t v21;
    uint64_t v20;
    uint64_t v19;
    uint64_t v18 = main_normalizeBase(v4, v9, v6, v5, v7, &rbx=v21, &rcx=v20, &rdi=v19) /* arguments inferred */;
    if (v20 != 0) {
        *(uint64_t*)v16 = 0;
        *(uint64_t*)v17 = v20;
        *(uint64_t*)(v1 - 0x40) = v19;
        return *(uint64_t*)v16;
    }
    uint64_t v22 = v1 - 0xe8;
    *(uint64_t*)v22 = v21;
    uint64_t v23 = v1 - 0x70;
    *(uint64_t*)v23 = v18;
    uint64_t v25;
    uint64_t v24 = encoding_json_Marshal(&g_659de0, *(uint64_t*)v14, &rbx=v25) /* arguments inferred */;
    uint64_t v26 = v1 - 0x68;
    *(uint64_t*)v26 = v24;
    uint64_t v27 = v1 - 0xe0;
    *(uint64_t*)v27 = v25;
    uint64_t v28 = runtime_newobject(&g_67b0a0) /* arguments inferred */;
    uint64_t v29 = v1 - 0x80;
    *(uint64_t*)v29 = v28;
    *(uint64_t*)(v28 + 0x28) = 0x37e11d600;
    uint64_t v32;
    uint64_t v31;
    uint64_t v30 = runtime_slicebytetostring(0, *(uint64_t*)v26, *(uint64_t*)v27, &rbx=v32, &rcx=v31) /* arguments inferred */;
    uint64_t v33 = v1 - 0xa8;
    *(uint64_t*)v33 = v30;
    uint64_t v34 = v1 - 0x110;
    *(uint64_t*)v34 = v32;
    struct s_62e880_1 *v35 = (struct s_62e880_1 *)runtime_newobject(&g_673660, /*?*/ v32, /*?*/ v31) /* arguments inferred */;
    v35->field_8 = *(uint64_t*)v34;
    if (g_bf69a0 != 0) {
        v35 = (struct s_62e880_1 *)runtime_gcWriteBarrierDX(v35) /* arguments inferred */;
    } else {
        v35->field_0 = *(uint64_t*)v33;
    }
    *(uint64_t*)(v1 - 0xc0) = (uint64_t)v35;
    v35->field_10 = 0;
    v35->field_18 = 0xffffffffffffffff;
    uint64_t v36 = runtime_concatstring2(0, *(uint64_t*)v23, *(uint64_t*)v22, *(uint64_t*)v13, *(uint64_t*)v12) /* arguments inferred */;
    uint64_t v38;
    struct s_62e880_2 *v37 = (struct s_62e880_2 *)net_http___Client__Post(*(uint64_t*)v29, v36, &rbx=v38) /* arguments inferred */;
    if (v38 != 0) {
        uint64_t v39 = runtime_newobject(&g_663c80) /* arguments inferred */;
        *(uint64_t*)(v39 + 8) = 0x55;
        *(uint64_t*)v39 = (uint64_t)&g_6aac49;
        *(uint64_t*)v16 = 0;
        *(uint64_t*)v17 = (uint64_t)&g_710fc0;
        *(uint64_t*)(v1 - 0x40) = v39;
        return *(uint64_t*)v16;
    }
    uint64_t v40 = v1 - 0xa0;
    *(uint64_t*)v40 = (uint64_t)v37;
    uint64_t v41 = v1 - 0x28;
    uint64_t v42 = v37->field_40;
    uint64_t v43 = v37->field_48;
    *(uint128_t*)v41 = unknown_xmm15_62ea27;
    uint64_t v44 = v1 - 0x18;
    *(uint64_t*)v41 = (uint64_t)main_postJSON_func1 /* 0x62f100 */;
    *(uint64_t*)(v1 - 0x20) = v42;
    *(uint64_t*)v44 = v43;
    *(uint64_t*)v11 = v41;
    *(uint8_t*)v15 = 1;
    uint64_t v45 = v37->field_48;
    uint64_t v46 = v1 - 0x98;
    *(uint64_t*)v46 = v45;
    uint64_t v49;
    uint64_t v48;
    uint64_t v47 = runtime_convI2I(&g_6602c0, v37->field_40, v45, &rbx=v49, &rcx=v48) /* arguments inferred */;
    uint64_t v50 = v1 - 0x60;
    *(uint64_t*)v50 = v47;
    uint64_t *v51 = (uint64_t *)runtime_newobject(&g_66b080, /*?*/ v49, /*?*/ v48) /* arguments inferred */;
    *v51 = *(uint64_t*)v50;
    if (g_bf69a0 != 0) {
        v51 = (uint64_t *)runtime_gcWriteBarrierCX(v51) /* arguments inferred */;
    } else {
        v51[1] = *(uint64_t*)v46;
    }
    v51[2] = 0x100000;
    uint64_t v54;
    uint64_t v53;
    uint64_t v52 = io_ReadAll(&g_711020, v51, &rbx=v54, &rcx=v53) /* arguments inferred */;
    uint64_t v55 = v1 - 0x78;
    *(uint64_t*)v55 = v52;
    uint64_t v56 = v1 - 0xf8;
    *(uint64_t*)v56 = v54;
    *(uint64_t*)v10 = v53;
    uint64_t v57 = runtime_newobject(&g_684480) /* arguments inferred */;
    uint64_t v58 = v1 - 0x50;
    *(uint64_t*)v58 = v57;
    encoding_json_Unmarshal(*(uint64_t*)v55, *(uint64_t*)v56, *(uint64_t*)v10, &g_646aa0, v57) /* arguments inferred */;
    uint64_t *v59 = (uint64_t *)(*(uint64_t*)v40 + 0x10);
    uint64_t v60 = *v59;
    if ((int64_t)v60 <= 0x191) {
        if (v60 == 0xc8) {
            *(uint64_t*)v16 = *(uint64_t*)v58;
            *(uint128_t*)v17 = unknown_xmm15_62eb57;
            *(uint8_t*)v15 = 0;
            uint64_t v61 = *(uint64_t*)(*(uint64_t*)v11);
            ((uint64_t (*)())v61)(v61) /* arguments inferred */;
            return *(uint64_t*)v16;
        }
        if (v60 != 0x190) {
            if (v60 != 0x191) goto L_62ee98;
            uint64_t v62 = runtime_newobject(&g_663c80) /* arguments inferred */;
            *(uint64_t*)(v62 + 8) = 0xc;
            *(uint64_t*)v62 = (uint64_t)&g_69914c;
            *(uint64_t*)v16 = 0;
            *(uint64_t*)v17 = (uint64_t)&g_710fc0;
            *(uint64_t*)(v1 - 0x40) = v62;
            *(uint8_t*)v15 = 0;
            ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v11))(v62) /* arguments inferred */;
            return *(uint64_t*)v16;
        }
    } else if ((int64_t)v60 > 0x194) {
        if (v60 != 0x1ad) {
            if (v60 != 0x1f6) goto L_62ee98;
            v63 = v1 - 0x38;
            *(uint128_t*)v63 = unknown_xmm15_62eb57;
            v64 = runtime_convT64(*v59) /* arguments inferred */;
            *(uint64_t*)v63 = (uint64_t)&g_64d180;
            *(uint64_t*)(v1 - 0x30) = v64;
            v65 = fmt_Sprintf(&g_69754c, 7, v63, 1, 1, &rbx=v66) /* arguments inferred */;
            v67 = v1 - 0x88;
            *(uint64_t*)v67 = v65;
            v68 = v1 - 0x100;
            *(uint64_t*)v68 = v66;
            v69 = (struct s_62e880_4 *)*(uint64_t*)v58;
            v70 = v69->field_8;
            v71 = v1 - 0xb0;
            *(uint64_t*)v71 = v70;
            v72 = v69->field_10;
            v73 = v1 - 0x118;
            *(uint64_t*)v73 = v72;
            strings_TrimSpace(v70, v72, v69, &rbx=v74) /* arguments inferred */;
            if (v74 != 0) {
                v75 = *(uint64_t*)v71;
                v76 = *(uint64_t*)v73;
            } else {
                v75 = *(uint64_t*)v67;
                v76 = *(uint64_t*)v68;
            }
            v77 = v1 - 0x128;
            *(uint64_t*)v77 = v76;
            v78 = v1 - 0xc8;
            *(uint64_t*)v78 = v75;
            v79 = runtime_newobject(&g_663c80) /* arguments inferred */;
            *(uint64_t*)(v79 + 8) = *(uint64_t*)v77;
            if (g_bf69a0 != 0) {
                v79 = runtime_gcWriteBarrierCX(v79) /* arguments inferred */;
            } else {
                *(uint64_t*)v79 = *(uint64_t*)v78;
            }
            *(uint64_t*)v16 = *(uint64_t*)v58;
            *(uint64_t*)v17 = (uint64_t)&g_710fc0;
            *(uint64_t*)(v1 - 0x40) = v79;
            *(uint8_t*)v15 = 0;
            v80 = *(uint64_t*)(*(uint64_t*)v11);
            ((uint64_t (*)())v80)(v80) /* arguments inferred */;
            return *(uint64_t*)v16;
        }
    } else {
        if (v60 == 0x193) goto L_62ed4d;
        if (v60 == 0x194) {
            uint64_t v81 = runtime_newobject(&g_663c80) /* arguments inferred */;
            *(uint64_t*)(v81 + 8) = 0x47;
            *(uint64_t*)v81 = (uint64_t)&g_6aa289;
            *(uint64_t*)v16 = 0;
            *(uint64_t*)v17 = (uint64_t)&g_710fc0;
            *(uint64_t*)(v1 - 0x40) = v81;
            *(uint8_t*)v15 = 0;
            ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v11))(v81) /* arguments inferred */;
            return *(uint64_t*)v16;
        }
    L_62ee98:
        uint64_t v82 = v1 - 0x38;
        *(uint128_t*)v82 = unknown_xmm15_62eb57;
        uint64_t v83 = runtime_convT64(*v59) /* arguments inferred */;
        *(uint64_t*)v82 = (uint64_t)&g_64d180;
        *(uint64_t*)(v1 - 0x30) = v83;
        uint64_t v85;
        uint64_t v84 = fmt_Sprintf(&g_69754c, 7, v82, 1, 1, &rbx=v85) /* arguments inferred */;
        uint64_t v86 = v1 - 0x90;
        *(uint64_t*)v86 = v84;
        uint64_t v87 = v1 - 0x108;
        *(uint64_t*)v87 = v85;
        struct s_62e880_3 *v88 = (struct s_62e880_3 *)*(uint64_t*)v58;
        uint64_t v89 = v88->field_8;
        uint64_t v90 = v1 - 0xb8;
        *(uint64_t*)v90 = v89;
        uint64_t v91 = v88->field_10;
        uint64_t v92 = v1 - 0x120;
        *(uint64_t*)v92 = v91;
        uint64_t v93;
        strings_TrimSpace(v89, v91, v88, &rbx=v93) /* arguments inferred */;
        if (v93 != 0) {
            v94 = *(uint64_t*)v90;
            v95 = *(uint64_t*)v92;
        } else {
            v94 = *(uint64_t*)v86;
            v95 = *(uint64_t*)v87;
        }
        uint64_t v96 = v1 - 0x130;
        *(uint64_t*)v96 = v95;
        uint64_t v97 = v1 - 0xd0;
        *(uint64_t*)v97 = v94;
        v98 = runtime_newobject(&g_663c80) /* arguments inferred */;
        *(uint64_t*)(v98 + 8) = *(uint64_t*)v96;
        if (g_bf69a0 != 0) {
            v98 = runtime_gcWriteBarrierCX(v98) /* arguments inferred */;
        } else {
            *(uint64_t*)v98 = *(uint64_t*)v97;
        }
        *(uint64_t*)v16 = *(uint64_t*)v58;
        *(uint64_t*)v17 = (uint64_t)&g_710fc0;
        *(uint64_t*)(v1 - 0x40) = v98;
        *(uint8_t*)v15 = 0;
        uint64_t v99 = *(uint64_t*)(*(uint64_t*)v11);
        ((uint64_t (*)())v99)(v99) /* arguments inferred */;
        return *(uint64_t*)v16;
    }
L_62ed4d:
    v63 = v1 - 0x38;
    *(uint128_t*)v63 = unknown_xmm15_62eb57;
    v64 = runtime_convT64(*v59) /* arguments inferred */;
    *(uint64_t*)v63 = (uint64_t)&g_64d180;
    *(uint64_t*)(v1 - 0x30) = v64;
    v65 = fmt_Sprintf(&g_69754c, 7, v63, 1, 1, &rbx=v66) /* arguments inferred */;
    v67 = v1 - 0x88;
    *(uint64_t*)v67 = v65;
    v68 = v1 - 0x100;
    *(uint64_t*)v68 = v66;
    v69 = (struct s_62e880_4 *)*(uint64_t*)v58;
    v70 = v69->field_8;
    v71 = v1 - 0xb0;
    *(uint64_t*)v71 = v70;
    v72 = v69->field_10;
    v73 = v1 - 0x118;
    *(uint64_t*)v73 = v72;
    strings_TrimSpace(v70, v72, v69, &rbx=v74) /* arguments inferred */;
    if (v74 != 0) {
        v75 = *(uint64_t*)v71;
        v76 = *(uint64_t*)v73;
    } else {
        v75 = *(uint64_t*)v67;
        v76 = *(uint64_t*)v68;
    }
    v77 = v1 - 0x128;
    *(uint64_t*)v77 = v76;
    v78 = v1 - 0xc8;
    *(uint64_t*)v78 = v75;
    v79 = runtime_newobject(&g_663c80) /* arguments inferred */;
    *(uint64_t*)(v79 + 8) = *(uint64_t*)v77;
    if (g_bf69a0 != 0) {
        v79 = runtime_gcWriteBarrierCX(v79) /* arguments inferred */;
    } else {
        *(uint64_t*)v79 = *(uint64_t*)v78;
    }
    *(uint64_t*)v16 = *(uint64_t*)v58;
    *(uint64_t*)v17 = (uint64_t)&g_710fc0;
    *(uint64_t*)(v1 - 0x40) = v79;
    *(uint8_t*)v15 = 0;
    v80 = *(uint64_t*)(*(uint64_t*)v11);
    ((uint64_t (*)())v80)(v80) /* arguments inferred */;
    return *(uint64_t*)v16;
}
