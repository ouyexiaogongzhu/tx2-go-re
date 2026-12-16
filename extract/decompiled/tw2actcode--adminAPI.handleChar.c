struct s_8bca20_1 {
    uint8_t pad_0[0x10];
    uint64_t field_10;
    uint64_t field_18;
};
struct s_8bca20_2 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
};
struct s_8bca20_3 {
    uint8_t pad_0[0x10];
    uint64_t field_10;
    uint64_t field_18;
};
struct s_8bca20_4 {
    uint8_t pad_0[0x10];
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
};
// assumes: go_internal_amd64 at 41 calls with inferred arguments
uint64_t main___adminAPI__handleChar(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    extern uint32_t g_de8f20;
    uint64_t v8;
    struct s_8bca20_4 *v51;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rcx;
    uint64_t v5 = rbx;
    uint64_t v6 = rdi;
    uint64_t v7 = rax;
    while (true) {
        v8 = v1 - 0x50;
        if (v8 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v7;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v4;
        *(uint64_t*)(v1 + 0x20) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v7 = *(uint64_t*)(unknown_rsp_8bd133 + 8);
        v5 = *(uint64_t*)(unknown_rsp_8bd133 + 0x10);
        v4 = *(uint64_t*)(unknown_rsp_8bd133 + 0x18);
        v6 = *(uint64_t*)(unknown_rsp_8bd133 + 0x20);
        v1 = unknown_rsp_8bd133;
        v2 = unknown_r14_8bd133;
        v3 = unknown_rbp_8bd133;
    }
    uint64_t v9 = v1 - 0xd0;
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v10 = v1 + 0x18;
    *(uint64_t*)v10 = v4;
    uint64_t v11 = v1 + 0x10;
    *(uint64_t*)v11 = v5;
    uint32_t *v12 = *(uint32_t **)v6;
    if (*(uint64_t*)(v6 + 8) == 4 && *v12 == 0x54534f50) {
        uint64_t v13 = v1 - 0x20;
        *(uint64_t*)v13 = v7;
        uint64_t v14 = v1 + 0x20;
        *(uint64_t*)v14 = v6;
        uint64_t v16;
        uint64_t v15;
        uint8_t v17;
        uint64_t v18 = main_readAdminBody(v5, v4, v6, v6, &rbx=v16, &rcx=v15, &rdi=v17) /* arguments inferred */;
        if (v17 == 0) return v18;
        uint64_t v19 = v1 - 0x58;
        *(uint64_t*)v19 = v15;
        uint64_t v20 = v1 - 0x60;
        *(uint64_t*)v20 = v16;
        uint64_t v21 = v1 - 0x48;
        *(uint64_t*)v21 = v18;
        uint64_t v22 = runtime_newobject(&g_925a00) /* arguments inferred */;
        uint64_t v23 = v1 - 0x10;
        *(uint64_t*)v23 = v22;
        uint64_t v24 = encoding_json_Unmarshal(*(uint64_t*)v21, *(uint64_t*)v20, *(uint64_t*)v19, &g_8e09c0, v22) /* arguments inferred */;
        if (v24 != 0) {
            uint64_t v25 = runtime_makemap_small(v24) /* arguments inferred */;
            uint64_t v26 = v1 - 0x28;
            *(uint64_t*)v26 = v25;
            uint64_t *v27 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, v25, &g_9491a7, 2) /* arguments inferred */;
            *v27 = (uint64_t)&g_8e7280;
            if (g_de8f20 != 0) {
                runtime_gcWriteBarrierDX(v27) /* arguments inferred */;
            } else {
                v27[1] = (uint64_t)&g_d53d60;
            }
            uint64_t *v28 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, *(uint64_t*)v26, &g_949572, 3) /* arguments inferred */;
            *v28 = (uint64_t)&g_8e9340;
            if (g_de8f20 != 0) {
                runtime_gcWriteBarrierDX(v28) /* arguments inferred */;
            } else {
                v28[1] = (uint64_t)&g_a7d040;
            }
            return main_writeQueryJSON(*(uint64_t*)v11, *(uint64_t*)v10, 0x190, &g_8fa040, *(uint64_t*)v26) /* arguments inferred */;
        }
        struct s_8bca20_1 *v29 = (struct s_8bca20_1 *)*(uint64_t*)v23;
        uint64_t v30;
        uint64_t v31 = strings_TrimSpace(v29->field_10, v29->field_18, v29, &rbx=v30) /* arguments inferred */;
        if (v30 == 0) {
            uint64_t v32 = runtime_makemap_small(v31) /* arguments inferred */;
            uint64_t v33 = v1 - 0x40;
            *(uint64_t*)v33 = v32;
            uint64_t *v34 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, v32, &g_9491a7, 2) /* arguments inferred */;
            *v34 = (uint64_t)&g_8e7280;
            if (g_de8f20 != 0) {
                runtime_gcWriteBarrierDX(v34) /* arguments inferred */;
            } else {
                v34[1] = (uint64_t)&g_d53d60;
            }
            uint64_t *v35 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, *(uint64_t*)v33, &g_949572, 3) /* arguments inferred */;
            *v35 = (uint64_t)&g_8e9340;
            if (g_de8f20 != 0) {
                runtime_gcWriteBarrierDX(v35) /* arguments inferred */;
            } else {
                v35[1] = (uint64_t)&g_a7d0d0;
            }
            return main_writeQueryJSON(*(uint64_t*)v11, *(uint64_t*)v10, 0x190, &g_8fa040, *(uint64_t*)v33) /* arguments inferred */;
        }
        struct s_8bca20_2 *v36 = (struct s_8bca20_2 *)*(uint64_t*)v23;
        if (v36->field_20 == 0 && v36->field_28 == 0) {
            uint64_t v37 = runtime_makemap_small(v31) /* arguments inferred */;
            uint64_t v38 = v1 - 0x38;
            *(uint64_t*)v38 = v37;
            uint64_t *v39 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, v37, &g_9491a7, 2) /* arguments inferred */;
            *v39 = (uint64_t)&g_8e7280;
            if (g_de8f20 != 0) {
                runtime_gcWriteBarrierDX(v39) /* arguments inferred */;
            } else {
                v39[1] = (uint64_t)&g_d53d60;
            }
            uint64_t *v40 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, *(uint64_t*)v38, &g_949572, 3) /* arguments inferred */;
            *v40 = (uint64_t)&g_8e9340;
            if (g_de8f20 != 0) {
                runtime_gcWriteBarrierDX(v40) /* arguments inferred */;
            } else {
                v40[1] = (uint64_t)&g_a7d0e0;
            }
            return main_writeQueryJSON(*(uint64_t*)v11, *(uint64_t*)v10, 0x190, &g_8fa040, *(uint64_t*)v38) /* arguments inferred */;
        }
        uint64_t v41 = v36->field_10;
        uint64_t v42 = v36->field_0;
        uint64_t v43 = v36->field_8;
        uint64_t v44 = v36->field_18;
        *(uint64_t*)v9 = v41;
        uint64_t v45 = v1 - 0xc8;
        *(uint64_t*)v45 = v44;
        uint64_t v46 = main___adminAPI__passWithPassword(*(uint64_t*)v13, *(uint64_t*)v11, *(uint64_t*)v10, *(uint64_t*)v14, v42, v43, &g_94c8fc, 9, v41) /* arguments inferred */;
        if ((uint8_t)v46 == 0) return v46;
        *(uint64_t*)v8 = runtime_makemap_small(v46) /* arguments inferred */;
        struct s_8bca20_3 *v47 = (struct s_8bca20_3 *)*(uint64_t*)v23;
        uint64_t v48 = runtime_convTstring(v47->field_10, v47->field_18, v47) /* arguments inferred */;
        uint64_t v49 = v1 - 0x30;
        *(uint64_t*)v49 = v48;
        uint64_t *v50 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, *(uint64_t*)v8, &g_949b15, 4) /* arguments inferred */;
        *v50 = (uint64_t)&g_8e9340;
        if (g_de8f20 != 0) {
            runtime_gcWriteBarrierDX(v50) /* arguments inferred */;
        } else {
            v50[1] = *(uint64_t*)v49;
        }
        v51 = (struct s_8bca20_4 *)*(uint64_t*)v23;
        uint64_t *v52 = v51->field_20;
        if (v52 != 0) {
            *(uint64_t*)v49 = runtime_convT64(*v52) /* arguments inferred */;
            uint64_t *v53 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, *(uint64_t*)v8, &g_94a10e, 5) /* arguments inferred */;
            *v53 = (uint64_t)&g_8e8a80;
            if (g_de8f20 != 0) {
                runtime_gcWriteBarrierDX(v53) /* arguments inferred */;
            } else {
                v53[1] = *(uint64_t*)v49;
            }
            v51 = (struct s_8bca20_4 *)*(uint64_t*)v23;
        }
        uint64_t *v54 = v51->field_28;
        if (v54 != 0) {
            *(uint64_t*)v49 = runtime_convT64(*v54) /* arguments inferred */;
            uint64_t *v55 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, *(uint64_t*)v8, &g_9499a5, 4) /* arguments inferred */;
            *v55 = (uint64_t)&g_8e8a80;
            if (g_de8f20 != 0) {
                runtime_gcWriteBarrierDX(v55) /* arguments inferred */;
            } else {
                v55[1] = *(uint64_t*)v49;
            }
            v51 = (struct s_8bca20_4 *)*(uint64_t*)v23;
        }
        uint64_t v56 = v51->field_10;
        uint64_t v57 = v51->field_18;
        *(uint64_t*)v9 = (uint64_t)&g_8fa040;
        *(uint64_t*)v45 = *(uint64_t*)v8;
        *(uint64_t*)(v1 - 0xc0) = (uint64_t)&g_94c8fc;
        *(uint64_t*)(v1 - 0xb8) = 9;
        *(uint64_t*)(v1 - 0xb0) = v56;
        *(uint64_t*)(v1 - 0xa8) = v57;
        return main___adminAPI__forward(*(uint64_t*)v13, *(uint64_t*)v11, *(uint64_t*)v10, *(uint64_t*)v14, &g_9498c5, 4, &g_953077, 0x11, v56) /* arguments inferred */;
    }
    uint64_t v58 = runtime_makemap_small(v7, v5, v4, v6) /* arguments inferred */;
    uint64_t v59 = v1 - 0x18;
    *(uint64_t*)v59 = v58;
    uint64_t *v60 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, v58, &g_9491a7, 2) /* arguments inferred */;
    *v60 = (uint64_t)&g_8e7280;
    if (g_de8f20 != 0) {
        runtime_gcWriteBarrierDX(v60) /* arguments inferred */;
    } else {
        v60[1] = (uint64_t)&g_d53d60;
    }
    uint64_t *v61 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, *(uint64_t*)v59, &g_949572, 3) /* arguments inferred */;
    *v61 = (uint64_t)&g_8e9340;
    if (g_de8f20 != 0) {
        runtime_gcWriteBarrierDX(v61) /* arguments inferred */;
    } else {
        v61[1] = (uint64_t)&g_a7cf50;
    }
    return main_writeQueryJSON(*(uint64_t*)v11, *(uint64_t*)v10, 0x195, &g_8fa040, *(uint64_t*)v59) /* arguments inferred */;
}
