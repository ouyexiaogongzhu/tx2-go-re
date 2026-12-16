struct s_51c3c0_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
struct s_51c3c0_2 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint8_t pad_18[0x28];
    uint64_t field_40;
    uint64_t field_48;
};
struct s_51c3c0_3 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
};
struct s_51c3c0_4 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
};
struct s_51c3c0_5 {
    uint8_t pad_0[0x50];
    uint64_t field_50;
    uint64_t field_58;
};
// assumes: go_internal_amd64 at 30 calls with inferred arguments
struct s_51c3c0_2 *main_parseTopo(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint32_t g_6c06f0;
    uint8_t v59;
    uint64_t v7, v23, v25, v53, v68, v69, v70;
    flags_t v26;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    uint64_t v6 = rcx;
    while (true) {
        v7 = v1 - 0xa0;
        if (v7 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_51c9f9 + 8);
        v5 = *(uint64_t*)(unknown_rsp_51c9f9 + 0x10);
        v6 = *(uint64_t*)(unknown_rsp_51c9f9 + 0x18);
        v1 = unknown_rsp_51c9f9;
        v2 = unknown_r14_51c9f9;
        v3 = unknown_rbp_51c9f9;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v8 = v1 + 8;
    *(uint64_t*)v8 = v4;
    uint64_t v9 = v1 + 0x10;
    *(uint64_t*)v9 = v5;
    uint64_t v10 = runtime_newobject(&g_558580, v5, v6) /* arguments inferred */;
    uint64_t v11 = v1 - 0x70;
    *(uint64_t*)v11 = v10;
    uint64_t v13;
    uint64_t v14;
    uint64_t v12 = runtime_slicebytetostring(0, *(uint64_t*)v8, *(uint64_t*)v9, &rbx=v13, &rcx=v14) /* arguments inferred */;
    *(uint64_t*)v7 = v12;
    uint64_t v15 = v1 - 0xe0;
    *(uint64_t*)v15 = v13;
    struct s_51c3c0_1 *v16 = (struct s_51c3c0_1 *)runtime_newobject(&g_54fd20, /*?*/ v13, /*?*/ v14) /* arguments inferred */;
    v16->field_8 = *(uint64_t*)v15;
    if (g_6c06f0 != 0) {
        v16 = (struct s_51c3c0_1 *)runtime_gcWriteBarrierCX(v16) /* arguments inferred */;
    } else {
        v16->field_0 = *(uint64_t*)v7;
    }
    uint64_t v17 = v1 - 0xa8;
    *(uint64_t*)v17 = (uint64_t)v16;
    v16->field_10 = 0;
    v16->field_18 = 0xffffffffffffffff;
    uint64_t v18 = runtime_newobject(&g_559280) /* arguments inferred */;
    *(uint64_t*)v18 = (uint64_t)&g_59d588;
    if (g_6c06f0 != 0) {
        v18 = runtime_gcWriteBarrierDX(v18) /* arguments inferred */;
    } else {
        *(uint64_t*)(v18 + 8) = *(uint64_t*)v17;
    }
    uint64_t v20;
    uint64_t v19 = encoding_json___Decoder__Decode(v18, &g_536bc0, *(uint64_t*)v11, &rbx=v20) /* arguments inferred */;
    if (v19 != 0) {
        uint64_t v21 = v1 - 0x98;
        *(uint64_t*)v21 = v20;
        uint64_t v22 = v1 - 0xd0;
        *(uint64_t*)v22 = v19;
        uint64_t v24;
        v23 = runtime_slicebytetostring(0, *(uint64_t*)v8, *(uint64_t*)v9, &rbx=v24) /* arguments inferred */;
        if ((int64_t)v24 > 0x190) {
            v23 = runtime_concatstring2(0, v23, 0x190, &g_5631f1, 3) /* arguments inferred */;
            v25 = *(uint64_t*)v22;
            v26 = __flags_x86_logic_and64(v25, v25);
        } else {
            v25 = *(uint64_t*)v22;
            v26 = __flags_x86_logic_and64(v25, v25);
        }
        uint64_t v27 = v1 - 0x58;
        *(uint128_t*)v27 = unknown_xmm15_51c60e;
        uint64_t v28 = v1 - 0x48;
        *(uint128_t*)v28 = unknown_xmm15_51c60e;
        if (!__x86_cond_e(v26)) v25 = *(uint64_t*)(v25 + 8);
        *(uint64_t*)v27 = v25;
        *(uint64_t*)(v1 - 0x50) = *(uint64_t*)v21;
        uint64_t v29 = runtime_convTstring(v23) /* arguments inferred */;
        *(uint64_t*)v28 = (uint64_t)&g_53b540;
        *(uint64_t*)(v1 - 0x40) = v29;
        fmt_Errorf(&g_56fca2, 0x46, v27, 2, 2) /* arguments inferred */;
        return 0;
    }
    struct s_51c3c0_2 *v30 = (struct s_51c3c0_2 *)*(uint64_t*)v11;
    if (v30->field_0 != 1) {
        uint64_t v31 = v1 - 0x58;
        *(uint128_t*)v31 = unknown_xmm15_51c4ca;
        uint64_t v32 = v1 - 0x48;
        *(uint128_t*)v32 = unknown_xmm15_51c4ca;
        uint64_t v33 = runtime_convT64(v30->field_0) /* arguments inferred */;
        *(uint64_t*)v31 = (uint64_t)&g_53ae00;
        *(uint64_t*)(v1 - 0x50) = v33;
        *(uint64_t*)v32 = (uint64_t)&g_53ae00;
        *(uint64_t*)(v1 - 0x40) = (uint64_t)&g_59c7f8;
        fmt_Errorf(&g_570a97, 0x9c, v31, 2, 2) /* arguments inferred */;
        return 0;
    }
    uint64_t v34 = v30->field_48;
    if (v34 == 0) {
        uint64_t v35 = v1 - 0x68;
        *(uint128_t*)v35 = unknown_xmm15_51c4ca;
        uint64_t v36 = v30->field_8;
        uint64_t v37 = runtime_convTstring(v36, v30->field_10, v36) /* arguments inferred */;
        *(uint64_t*)v35 = (uint64_t)&g_53b540;
        *(uint64_t*)(v1 - 0x60) = v37;
        fmt_Errorf(&g_56fbd0, 0x46, v35, 1, 1) /* arguments inferred */;
        return 0;
    }
    uint64_t v38 = v1 - 0xb0;
    *(uint64_t*)v38 = v34;
    uint64_t v39 = 0;
    uint64_t v40 = 0;
    uint64_t v41 = 0;
    uint64_t v42 = 0;
    while ((int64_t)v40 < (int64_t)v34) {
        uint64_t v43 = v30->field_40;
        uint64_t v44 = v30->field_48;
        if (v40 >= v44) {
            runtime_panicIndex(v40, v39, v44, v41) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v45 = v1 - 0xc8;
        *(uint64_t*)v45 = v39;
        uint64_t v46 = v1 - 0x90;
        *(uint64_t*)v46 = v41;
        uint64_t v47 = v1 - 0xd8;
        *(uint64_t*)v47 = v40;
        uint64_t v48 = v1 - 0x78;
        *(uint64_t*)v48 = v43;
        uint64_t v49 = v1 - 0xc0;
        *(uint64_t*)v49 = v42;
        uint64_t v50 = (v40 + v40 * 2) << 6;
        uint64_t v51 = v1 - 0xb8;
        *(uint64_t*)v51 = v50;
        uint64_t *v52 = (uint64_t *)(v50 + v43);
        uint64_t v54;
        uint64_t v55;
        v53 = strings_TrimSpace(v52[0xa], v52[0xb], v40, v41, &rbx=v54, &rdi=v55) /* arguments inferred */;
        if (v54 != 0) {
            struct s_51c3c0_3 *v56 = (struct s_51c3c0_3 *)(*(uint64_t*)v51 + *(uint64_t*)v48);
            uint64_t v57;
            uint64_t v58;
            v53 = strings_TrimSpace(v56->field_8, v56->field_10, *(uint64_t*)v48, /*?*/ v55, &rbx=v57, &rcx=v58) /* arguments inferred */;
            v59 = (v58 & 0xffffffffffffff00) | (v57 == 0);
        } else {
            v59 = 1;
        }
        if (v59 != 0) {
            uint64_t v60 = v1 - 0x38;
            *(uint128_t*)v60 = unknown_xmm15_51c750;
            uint64_t v61 = v1 - 0x28;
            *(uint128_t*)v61 = unknown_xmm15_51c750;
            uint64_t v62 = v1 - 0x18;
            *(uint128_t*)v62 = unknown_xmm15_51c750;
            uint64_t v63 = runtime_convT64(*(uint64_t*)v47) /* arguments inferred */;
            *(uint64_t*)v60 = (uint64_t)&g_53ae00;
            *(uint64_t*)(v1 - 0x30) = v63;
            struct s_51c3c0_4 *v64 = (struct s_51c3c0_4 *)(*(uint64_t*)v51 + *(uint64_t*)v48);
            uint64_t v65 = runtime_convTstring(v64->field_8, v64->field_10, (uint64_t)&g_53ae00) /* arguments inferred */;
            *(uint64_t*)v61 = (uint64_t)&g_53b540;
            *(uint64_t*)(v1 - 0x20) = v65;
            struct s_51c3c0_5 *v66 = (struct s_51c3c0_5 *)(*(uint64_t*)v51 + *(uint64_t*)v48);
            uint64_t v67 = runtime_convTstring(v66->field_50, v66->field_58, (uint64_t)&g_53b540) /* arguments inferred */;
            *(uint64_t*)v62 = (uint64_t)&g_53b540;
            *(uint64_t*)(v1 - 0x10) = v67;
            v68 = fmt_Sprintf(&g_56684f, 0x13, v60, 3, 3, &rbx=v69) /* arguments inferred */;
            v70 = *(uint64_t*)v45;
            v39 = v70 + 1;
            v42 = *(uint64_t*)v49;
            if (v42 < v39) {
                uint64_t v71 = v1 - 0x88;
                *(uint64_t*)v71 = v68;
                *(uint64_t*)v51 = v69;
                uint64_t v72;
                v41 = runtime_growslice(&g_53b540, *(uint64_t*)v46, v70, v42, v39, &rbx=v72, &rcx=v42) /* arguments inferred */;
                v39 = v72 + 1;
                v69 = *(uint64_t*)v51;
                v68 = *(uint64_t*)v71;
                v70 = *(uint64_t*)v45;
            } else {
                v41 = *(uint64_t*)v46;
            }
            uint64_t v73 = v41 + (v70 << 4);
            *(uint64_t*)(v73 + 8) = v69;
            if (g_6c06f0 != 0) {
                runtime_gcWriteBarrier(v68) /* arguments inferred */;
            } else {
                *(uint64_t*)v73 = v68;
            }
        } else {
            uint64_t v74 = *(uint64_t*)v48 + *(uint64_t*)v51 + 0x88;
            if (*(uint64_t*)v74 == 0) {
                *(uint64_t*)(v1 - 0x80) = v74;
                uint64_t v75 = runtime_makemap_small(v53) /* arguments inferred */;
                if (g_6c06f0 != 0) {
                    runtime_gcWriteBarrier(v75) /* arguments inferred */;
                } else {
                    *(uint64_t*)(*(uint64_t*)v48 + *(uint64_t*)v51 + 0x88) = v75;
                }
            }
            v39 = *(uint64_t*)v45;
            v42 = *(uint64_t*)v49;
            v41 = *(uint64_t*)v46;
        }
        v40 = *(uint64_t*)v47 + 1;
        v34 = *(uint64_t*)v38;
        v30 = (struct s_51c3c0_2 *)*(uint64_t*)v11;
    }
    if (v39 == 0) return v30;
    uint64_t v76 = strings_Join(v41, v39) /* arguments inferred */;
    uint64_t v77 = v1 - 0x68;
    *(uint128_t*)v77 = unknown_xmm15_51c967;
    uint64_t v78 = runtime_convTstring(v76) /* arguments inferred */;
    *(uint64_t*)v77 = (uint64_t)&g_53b540;
    *(uint64_t*)(v1 - 0x60) = v78;
    fmt_Errorf(&g_56d0ae, 0x27, v77, 1, 1) /* arguments inferred */;
    return 0;
}
