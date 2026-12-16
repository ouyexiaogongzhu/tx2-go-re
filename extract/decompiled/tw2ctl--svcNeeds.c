struct s_520560_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_520560_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_520560_3 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 20 calls with inferred arguments
uint64_t main_svcNeeds(uint64_t rax) {
    extern uint32_t g_6bb370;
    uint64_t v6, v19, v35, v37, v39, v40, v42, v51, v52, v54, v55, v57, v70;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint128_t v5 = xmm15;
    while (true) {
        v6 = v1 - 0x1a8;
        if (v6 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 0x58) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_520ae3 + 0x58);
        v1 = unknown_rsp_520ae3;
        v2 = unknown_r14_520ae3;
        v3 = unknown_rbp_520ae3;
        v5 = unknown_xmm15_520ae3;
    }
    uint64_t v7 = v1 - 8;
    *(uint64_t*)v7 = v3;
    uint64_t v8 = v1 + 0x58;
    *(uint64_t*)v8 = v4;
    uint64_t v9 = v1 - 0x170;
    *(uint128_t*)v9 = v5;
    uint64_t v10 = v1 - 0x160;
    *(uint128_t*)v10 = v5;
    *(uint128_t*)(v1 - 0x150) = v5;
    uint64_t v11 = v1 - 0xa0;
    *(uint128_t*)v11 = v5;
    uint64_t v12 = v1 - 0x238;
    *(uint64_t*)v12 = v7;
    uint64_t v13 = sub_462019(v4) /* arguments inferred */;
    uint64_t v14 = *(uint64_t*)v12;
    *(uint64_t*)v10 = v11;
    *(uint32_t*)(v1 - 0x164) = runtime_fastrand(v13) /* arguments inferred */;
    uint64_t *v15 = *(uint64_t **)v8;
    uint64_t v16 = v15[5];
    uint64_t v17 = v15[4];
    if (v16 != 0) {
        uint64_t v18 = v1 - 0x1b8;
        *(uint64_t*)v18 = v16;
        v19 = 0;
        while (true) {
            uint64_t v20 = v1 - 0x1c0;
            *(uint64_t*)v20 = v19;
            uint64_t v21 = v1 - 0x190;
            *(uint64_t*)v21 = v17;
            uint64_t v22 = v1 - 0xf0;
            *(uint64_t*)v12 = v14;
            sub_46239a(v15, v19) /* arguments inferred */;
            v14 = *(uint64_t*)v12;
            uint64_t v23 = v1 - 0xb8;
            uint8_t v24;
            v15 = (uint64_t *)runtime_mapaccess2(&g_53de60, v9, v23, &rbx=v24) /* arguments inferred */;
            if (v24 == 0) {
                uint64_t v25 = v1 - 0x198;
                *(uint64_t*)v25 = *(uint64_t*)v22;
                uint64_t v26 = v1 - 0x1c8;
                *(uint64_t*)v26 = *(uint64_t*)(v1 - 0xe8);
                v15 = (uint64_t *)runtime_mapassign(&g_53de60, v9, v23) /* arguments inferred */;
                v15[1] = *(uint64_t*)v26;
                if (g_6bb370 != 0) {
                    v15 = (uint64_t *)runtime_gcWriteBarrierDX(v15) /* arguments inferred */;
                } else {
                    *v15 = *(uint64_t*)v25;
                }
            }
            v19 = *(uint64_t*)v20 + 1;
            if ((int64_t)*(uint64_t*)v18 <= (int64_t)v19) break;
            v17 = *(uint64_t*)v21 + 0x50;
        }
        v15 = *(uint64_t **)v8;
    }
    uint64_t v27 = v1 - 0x188;
    *(uint64_t*)v27 = 0;
    uint64_t v28 = v1 - 0x180;
    *(uint128_t*)v28 = unknown_xmm15_5205e4;
    uint64_t v29 = v1 + 0x40;
    if (*(uint8_t*)v29 == 5 || *(uint8_t*)v29 == 0xa) return 0;
    uint64_t v30 = v1 + 8;
    *(uint64_t*)v12 = v14;
    if (*(uint64_t*)(sub_46239a(v15) /* arguments inferred */ + 0x50) != 0) {
        uint8_t v31 = *(uint8_t*)(v1 - 0x108);
        if (v31 != 4 && v31 != 7 && v31 != 0xa) {
            uint64_t v32 = v1 - 0x1e1;
            *(uint8_t*)v32 = 4;
            uint8_t v34;
            struct s_520560_1 *v33 = (struct s_520560_1 *)runtime_mapaccess2(&g_53de60, v9, v32, &rbx=v34) /* arguments inferred */;
            v35 = v33->field_0;
            uint64_t v36 = v1 - 0x1a0;
            *(uint64_t*)v36 = v35;
            v37 = v33->field_8;
            uint64_t v38 = v1 - 0x1d0;
            *(uint64_t*)v38 = v37;
            if (v34 == 0) {
                v39 = 0;
            } else if (*(uint64_t*)(v1 + 0x10) == v37) {
                v39 = (uint32_t)runtime_memequal(v35, *(uint64_t*)v30, v37) /* arguments inferred */ ^ 1;
                v37 = *(uint64_t*)v38;
                v35 = *(uint64_t*)v36;
            } else {
                v39 = 1;
            }
            if ((uint8_t)v39 != 0) {
                v40 = *(uint64_t*)v28;
                uint64_t v41 = v40 + 1;
                v42 = *(uint64_t*)v27;
                uint64_t v43 = v1 - 0x178;
                if (*(uint64_t*)v43 < v41) {
                    uint64_t v44;
                    v39 = runtime_growslice(&g_537260, v42, v40, *(uint64_t*)v43, v41, v40, &rbx=v40, &rcx=v44) /* arguments inferred */;
                    *(uint64_t*)v43 = v44;
                    *(uint64_t*)v27 = v39;
                    v37 = *(uint64_t*)v38;
                    v35 = *(uint64_t*)v36;
                    v42 = v39;
                }
                uint64_t v45 = v40 + 1;
                *(uint64_t*)v28 = v45;
                uint64_t v46 = v40 << 4;
                uint64_t *v47 = (uint64_t *)(v42 + v46);
                v47[1] = v37;
                if (g_6bb370 != 0) {
                    runtime_gcWriteBarrierDX(v39, v42, v37, v47, v45, v46) /* arguments inferred */;
                } else {
                    *v47 = v35;
                }
            }
        }
    }
    if (*(uint8_t*)v29 != 4 && *(uint8_t*)v29 != 1) {
        uint64_t v48 = v1 - 0x1e1;
        *(uint8_t*)v48 = 1;
        uint8_t v50;
        struct s_520560_2 *v49 = (struct s_520560_2 *)runtime_mapaccess2(&g_53de60, v9, v48, &rbx=v50) /* arguments inferred */;
        v51 = v49->field_0;
        *(uint64_t*)v6 = v51;
        v52 = v49->field_8;
        uint64_t v53 = v1 - 0x1d8;
        *(uint64_t*)v53 = v52;
        if (v50 == 0) {
            v54 = 0;
        } else if (*(uint64_t*)(v1 + 0x10) == v52) {
            v54 = (uint32_t)runtime_memequal(v51, *(uint64_t*)v30, v52) /* arguments inferred */ ^ 1;
            v52 = *(uint64_t*)v53;
            v51 = *(uint64_t*)v6;
        } else {
            v54 = 1;
        }
        if ((uint8_t)v54 != 0) {
            v55 = *(uint64_t*)v28;
            uint64_t v56 = v55 + 1;
            v57 = *(uint64_t*)v27;
            uint64_t v58 = v1 - 0x178;
            if (*(uint64_t*)v58 < v56) {
                uint64_t v59;
                v54 = runtime_growslice(&g_537260, v57, v55, *(uint64_t*)v58, v56, v55, &rbx=v55, &rcx=v59) /* arguments inferred */;
                *(uint64_t*)v58 = v59;
                *(uint64_t*)v27 = v54;
                v52 = *(uint64_t*)v53;
                v51 = *(uint64_t*)v6;
                v57 = v54;
            }
            uint64_t v60 = v55 + 1;
            *(uint64_t*)v28 = v60;
            uint64_t v61 = v55 << 4;
            uint64_t *v62 = (uint64_t *)(v57 + v61);
            v62[1] = v52;
            if (g_6bb370 != 0) {
                runtime_gcWriteBarrierDX(v54, v57, v52, v62, v60, v61) /* arguments inferred */;
            } else {
                *v62 = v51;
            }
        }
    }
    if (*(uint8_t*)v29 != 2) return *(uint64_t*)v27;
    uint64_t v63 = v1 - 0x1e1;
    *(uint8_t*)v63 = 6;
    uint8_t v65;
    struct s_520560_3 *v64 = (struct s_520560_3 *)runtime_mapaccess2(&g_53de60, v9, v63, &rbx=v65) /* arguments inferred */;
    uint64_t v66 = v64->field_0;
    uint64_t v67 = v1 - 0x1b0;
    *(uint64_t*)v67 = v66;
    uint64_t v68 = v64->field_8;
    uint64_t v69 = v1 - 0x1e0;
    *(uint64_t*)v69 = v68;
    if (v65 == 0) {
        v70 = 0;
    } else if (*(uint64_t*)(v1 + 0x10) == v68) {
        v70 = (uint32_t)runtime_memequal(v66, *(uint64_t*)v30, v68) /* arguments inferred */ ^ 1;
        v68 = *(uint64_t*)v69;
        v66 = *(uint64_t*)v67;
    } else {
        v70 = 1;
    }
    if ((uint8_t)v70 == 0) return *(uint64_t*)v27;
    uint64_t v71 = *(uint64_t*)v28;
    uint64_t v72 = v71 + 1;
    uint64_t v73 = *(uint64_t*)v27;
    uint64_t v74 = v1 - 0x178;
    if (*(uint64_t*)v74 < v72) {
        uint64_t v75;
        v70 = runtime_growslice(&g_537260, v73, v71, *(uint64_t*)v74, v72, v71, &rbx=v71, &rcx=v75) /* arguments inferred */;
        *(uint64_t*)v74 = v75;
        *(uint64_t*)v27 = v70;
        v68 = *(uint64_t*)v69;
        v66 = *(uint64_t*)v67;
        v73 = v70;
    }
    uint64_t v76 = v71 + 1;
    *(uint64_t*)v28 = v76;
    uint64_t v77 = v71 << 4;
    uint64_t *v78 = (uint64_t *)(v73 + v77);
    v78[1] = v68;
    if (g_6bb370 != 0) {
        runtime_gcWriteBarrierDX(v70, v73, v68, v78, v76, v77) /* arguments inferred */;
        return *(uint64_t*)v27;
    }
    *v78 = v66;
    return *(uint64_t*)v27;
}
