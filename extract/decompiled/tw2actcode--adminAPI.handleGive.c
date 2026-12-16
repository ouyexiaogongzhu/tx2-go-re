struct s_8bd160_1 {
    uint8_t pad_0[0x10];
    uint64_t field_10;
    uint64_t field_18;
};
struct s_8bd160_2 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
};
struct s_8bd160_3 {
    uint8_t pad_0[0x10];
    uint64_t field_10;
    uint64_t field_18;
};
struct s_8bd160_4 {
    uint8_t pad_0[0x10];
    uint64_t field_10;
    uint64_t field_18;
};
// assumes: go_internal_amd64 at 41 calls with inferred arguments
uint64_t main___adminAPI__handleGive(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    extern uint32_t g_de8f20;
    uint64_t v8;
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
        v7 = *(uint64_t*)(unknown_rsp_8bd860 + 8);
        v5 = *(uint64_t*)(unknown_rsp_8bd860 + 0x10);
        v4 = *(uint64_t*)(unknown_rsp_8bd860 + 0x18);
        v6 = *(uint64_t*)(unknown_rsp_8bd860 + 0x20);
        v1 = unknown_rsp_8bd860;
        v2 = unknown_r14_8bd860;
        v3 = unknown_rbp_8bd860;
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
        *(uint64_t*)v8 = v18;
        uint64_t v21 = runtime_newobject(&g_925ac0) /* arguments inferred */;
        uint64_t v22 = v1 - 0x10;
        *(uint64_t*)v22 = v21;
        uint64_t v23 = encoding_json_Unmarshal(*(uint64_t*)v8, *(uint64_t*)v20, *(uint64_t*)v19, &g_8e0a00, v21) /* arguments inferred */;
        if (v23 != 0) {
            uint64_t v24 = runtime_makemap_small(v23) /* arguments inferred */;
            uint64_t v25 = v1 - 0x28;
            *(uint64_t*)v25 = v24;
            uint64_t *v26 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, v24, &g_9491a7, 2) /* arguments inferred */;
            *v26 = (uint64_t)&g_8e7280;
            if (g_de8f20 != 0) {
                runtime_gcWriteBarrierDX(v26) /* arguments inferred */;
            } else {
                v26[1] = (uint64_t)&g_d53d60;
            }
            uint64_t *v27 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, *(uint64_t*)v25, &g_949572, 3) /* arguments inferred */;
            *v27 = (uint64_t)&g_8e9340;
            if (g_de8f20 != 0) {
                runtime_gcWriteBarrierDX(v27) /* arguments inferred */;
            } else {
                v27[1] = (uint64_t)&g_a7d040;
            }
            return main_writeQueryJSON(*(uint64_t*)v11, *(uint64_t*)v10, 0x190, &g_8fa040, *(uint64_t*)v25) /* arguments inferred */;
        }
        struct s_8bd160_1 *v28 = (struct s_8bd160_1 *)*(uint64_t*)v22;
        uint64_t v29;
        uint64_t v30 = strings_TrimSpace(v28->field_10, v28->field_18, v28, &rbx=v29) /* arguments inferred */;
        if (v29 == 0) {
            uint64_t v31 = runtime_makemap_small(v30) /* arguments inferred */;
            uint64_t v32 = v1 - 0x48;
            *(uint64_t*)v32 = v31;
            uint64_t *v33 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, v31, &g_9491a7, 2) /* arguments inferred */;
            *v33 = (uint64_t)&g_8e7280;
            if (g_de8f20 != 0) {
                runtime_gcWriteBarrierDX(v33) /* arguments inferred */;
            } else {
                v33[1] = (uint64_t)&g_d53d60;
            }
            uint64_t *v34 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, *(uint64_t*)v32, &g_949572, 3) /* arguments inferred */;
            *v34 = (uint64_t)&g_8e9340;
            if (g_de8f20 != 0) {
                runtime_gcWriteBarrierDX(v34) /* arguments inferred */;
            } else {
                v34[1] = (uint64_t)&g_a7d0d0;
            }
            return main_writeQueryJSON(*(uint64_t*)v11, *(uint64_t*)v10, 0x190, &g_8fa040, *(uint64_t*)v32) /* arguments inferred */;
        }
        struct s_8bd160_2 *v35 = (struct s_8bd160_2 *)*(uint64_t*)v22;
        if ((int64_t)v35->field_20 <= 0) {
            uint64_t v36 = runtime_makemap_small(v30) /* arguments inferred */;
            uint64_t v37 = v1 - 0x30;
            *(uint64_t*)v37 = v36;
            uint64_t *v38 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, v36, &g_9491a7, 2) /* arguments inferred */;
            *v38 = (uint64_t)&g_8e7280;
            if (g_de8f20 != 0) {
                runtime_gcWriteBarrierDX(v38) /* arguments inferred */;
            } else {
                v38[1] = (uint64_t)&g_d53d60;
            }
            uint64_t *v39 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, *(uint64_t*)v37, &g_949572, 3) /* arguments inferred */;
            *v39 = (uint64_t)&g_8e9340;
            if (g_de8f20 != 0) {
                runtime_gcWriteBarrierDX(v39) /* arguments inferred */;
            } else {
                v39[1] = (uint64_t)&g_a7cf00;
            }
            return main_writeQueryJSON(*(uint64_t*)v11, *(uint64_t*)v10, 0x190, &g_8fa040, *(uint64_t*)v37) /* arguments inferred */;
        }
        uint64_t v40 = v35->field_10;
        uint64_t v41 = v35->field_0;
        uint64_t v42 = v35->field_8;
        uint64_t v43 = v35->field_18;
        *(uint64_t*)v9 = v40;
        uint64_t v44 = v1 - 0xc8;
        *(uint64_t*)v44 = v43;
        uint64_t v45 = main___adminAPI__passWithPassword(*(uint64_t*)v13, *(uint64_t*)v11, *(uint64_t*)v10, *(uint64_t*)v14, v41, v42, &g_94ac6f, 6, v40) /* arguments inferred */;
        if ((uint8_t)v45 == 0) return v45;
        uint64_t v46 = runtime_makemap_small(v45) /* arguments inferred */;
        uint64_t v47 = v1 - 0x38;
        *(uint64_t*)v47 = v46;
        struct s_8bd160_3 *v48 = (struct s_8bd160_3 *)*(uint64_t*)v22;
        uint64_t v49 = runtime_convTstring(v48->field_10, v48->field_18, v48) /* arguments inferred */;
        uint64_t v50 = v1 - 0x40;
        *(uint64_t*)v50 = v49;
        uint64_t *v51 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, *(uint64_t*)v47, &g_949b15, 4) /* arguments inferred */;
        *v51 = (uint64_t)&g_8e9340;
        if (g_de8f20 != 0) {
            runtime_gcWriteBarrierCX(v51) /* arguments inferred */;
        } else {
            v51[1] = *(uint64_t*)v50;
        }
        *(uint64_t*)v50 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v22 + 0x20)) /* arguments inferred */;
        uint64_t *v52 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, *(uint64_t*)v47, &g_94a90f, 6) /* arguments inferred */;
        *v52 = (uint64_t)&g_8e8a80;
        if (g_de8f20 != 0) {
            runtime_gcWriteBarrierDX(v52) /* arguments inferred */;
        } else {
            v52[1] = *(uint64_t*)v50;
        }
        *(uint64_t*)v50 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v22 + 0x28)) /* arguments inferred */;
        uint64_t *v53 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, *(uint64_t*)v47, &g_949f92, 5) /* arguments inferred */;
        *v53 = (uint64_t)&g_8e8a80;
        if (g_de8f20 != 0) {
            runtime_gcWriteBarrierDX(v53) /* arguments inferred */;
        } else {
            v53[1] = *(uint64_t*)v50;
        }
        struct s_8bd160_4 *v54 = (struct s_8bd160_4 *)*(uint64_t*)v22;
        uint64_t v55 = v54->field_10;
        uint64_t v56 = v54->field_18;
        *(uint64_t*)v9 = (uint64_t)&g_8fa040;
        *(uint64_t*)v44 = *(uint64_t*)v47;
        *(uint64_t*)(v1 - 0xc0) = (uint64_t)&g_94ac6f;
        *(uint64_t*)(v1 - 0xb8) = 6;
        *(uint64_t*)(v1 - 0xb0) = v55;
        *(uint64_t*)(v1 - 0xa8) = v56;
        return main___adminAPI__forward(*(uint64_t*)v13, *(uint64_t*)v11, *(uint64_t*)v10, *(uint64_t*)v14, &g_9498c5, 4, &g_94e0de, 0xc, v55) /* arguments inferred */;
    }
    uint64_t v57 = runtime_makemap_small(v7, v5, v4, v6) /* arguments inferred */;
    uint64_t v58 = v1 - 0x18;
    *(uint64_t*)v58 = v57;
    uint64_t *v59 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, v57, &g_9491a7, 2) /* arguments inferred */;
    *v59 = (uint64_t)&g_8e7280;
    if (g_de8f20 != 0) {
        runtime_gcWriteBarrierDX(v59) /* arguments inferred */;
    } else {
        v59[1] = (uint64_t)&g_d53d60;
    }
    uint64_t *v60 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, *(uint64_t*)v58, &g_949572, 3) /* arguments inferred */;
    *v60 = (uint64_t)&g_8e9340;
    if (g_de8f20 != 0) {
        runtime_gcWriteBarrierDX(v60) /* arguments inferred */;
    } else {
        v60[1] = (uint64_t)&g_a7cf50;
    }
    return main_writeQueryJSON(*(uint64_t*)v11, *(uint64_t*)v10, 0x195, &g_8fa040, *(uint64_t*)v58) /* arguments inferred */;
}
