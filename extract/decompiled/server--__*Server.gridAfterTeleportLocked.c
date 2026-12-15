struct s_944040_1 {
    uint8_t pad_0[0x18];
    uint64_t field_18;
    uint8_t pad_20[8];
    uint64_t field_28;
    uint8_t pad_30[0x64];
    uint32_t field_94;
    uint64_t field_98;
    uint64_t field_a0;
    uint64_t field_a8;
};
struct s_944040_2 {
    uint8_t pad_0[0x50];
    uint64_t field_50;
    uint64_t field_58;
};
struct s_944040_3 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_944040_4 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 23 calls with inferred arguments
uint64_t tx2_internal_server___Server__gridAfterTeleportLocked(uint64_t *rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    extern uint8_t g_1974431, g_1974430, g_19d6bed;
    extern uint32_t g_19d6cac, g_19d7cc0;
    uint8_t v12, v21, v27, v52;
    uint32_t v15, v23;
    uint64_t v16, v28, v53, v59, v67;
    flags_t v26, v49, v54;
    uint64_t *v48;
    uint64_t *v61;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rcx;
    uint64_t *v5 = rax;
    uint64_t v6 = rbx;
    uint64_t v7 = rdx;
    uint64_t v8 = rdi;
    while (v1 - 0xf8 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = (uint64_t)v5;
        *(uint64_t*)(v1 + 0x10) = v6;
        *(uint64_t*)(v1 + 0x18) = v4;
        *(uint64_t*)(v1 + 0x20) = v8;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t **)(unknown_rsp_9445f5 + 8);
        v6 = *(uint64_t*)(unknown_rsp_9445f5 + 0x10);
        v4 = *(uint64_t*)(unknown_rsp_9445f5 + 0x18);
        v8 = *(uint64_t*)(unknown_rsp_9445f5 + 0x20);
        v1 = unknown_rsp_9445f5;
        v2 = unknown_r14_9445f5;
        v3 = unknown_rbp_9445f5;
        v7 = 0;
    }
    uint64_t v9 = v1 - 8;
    *(uint64_t*)v9 = v3;
    uint64_t v10 = v1 + 0x18;
    *(uint64_t*)v10 = v4;
    bool v11 = v5 == 0;
    v12 = (v11) ? 1 : (v7 & 0xffffffffffffff00) | (v6 == 0);
    uint8_t v13 = v12;
    uint64_t v14 = v1 - 0x149;
    *(uint8_t*)v14 = v13;
    if (v13 == 0) {
        v15 = (v11 || v5[0x31] == 0) ? 0 : g_1974431;
        *(uint8_t*)v14 = v15 ^ 1;
    }
    if (*(uint8_t*)v14 != 0) return 0;
    if (v6 == 0) {
        v16 = 0;
    } else {
        v16 = *(uint64_t*)(v6 + 0x28);
        if (v16 == 0) v16 = *(uint64_t*)(v6 + 0x18);
    }
    if ((uint32_t)v16 == 0) return 0;
    uint64_t v17 = v1 + 0x20;
    *(uint64_t*)v17 = v8;
    *(uint64_t*)v10 = v4;
    uint64_t v18 = v1 + 0x10;
    *(uint64_t*)v18 = v6;
    uint64_t v19 = v1 + 8;
    *(uint64_t*)v19 = (uint64_t)v5;
    if (*(uint8_t*)(v6 + 0x30) != 0) {
        uint32_t v20 = tx2_internal_server___Server__eidRotateAllowed(v5, v6, v4, v8) /* arguments inferred */;
        *(uint8_t*)v14 = v20;
        v4 = *(uint64_t*)v10;
        v6 = *(uint64_t*)v18;
        v8 = *(uint64_t*)v17;
        v21 = v20;
        v5 = *(uint64_t **)v19;
    } else {
        v21 = 0;
    }
    if (v21 != 0) {
        uint64_t v22 = v5[0x31];
        v23 = tx2_internal_server___playerGrid__rotateOne(v22, v6, v22, v8) /* arguments inferred */;
        uint8_t v24 = v23;
        if (v24 != 0) {
            uint64_t v25 = v1 - 0x14c;
            *(uint8_t*)v25 = v24;
            tx2_internal_server___Server__teamRefreshWireLocked(*(uint64_t*)v19, *(uint64_t*)v18) /* arguments inferred */;
            v6 = *(uint64_t*)v18;
            v23 = *(uint8_t*)v25;
            v26 = __flags_x86_logic_and64(v6, v6);
        } else {
            v6 = *(uint64_t*)v18;
            v26 = __flags_x86_logic_and64(v6, v6);
        }
        v4 = *(uint64_t*)v10;
        v8 = *(uint64_t*)v17;
        v27 = v23;
        v5 = *(uint64_t **)v19;
    } else {
        v26 = __flags_x86_logic_and64(v6, v6);
        v27 = 0;
    }
    if (__x86_cond_e(v26)) {
        v28 = 0;
    } else {
        v28 = *(uint64_t*)(v6 + 0x28);
        if (v28 == 0) v28 = *(uint64_t*)(v6 + 0x18);
    }
    uint64_t v29 = v1 - 0x13c;
    *(uint32_t*)v29 = v28;
    uint64_t v30 = v1 - 0x14c;
    *(uint8_t*)v30 = v27;
    uint64_t v31 = v5[0x31];
    uint64_t v32 = v1 - 0x118;
    *(uint64_t*)v32 = v31;
    uint64_t v33 = v31 + 0x10;
    uint32_t v34 = *(uint32_t*)v33;
    bool v35 = v34 == 0;
    *(uint32_t*)v33 = v35 ? 1 : v34;
    uint64_t v36 = v1 - 0x120;
    *(uint64_t*)v36 = v33;
    if (!v35) {
        sync___Mutex__lockSlow(v33, v6, v4, v8, v28, v31) /* arguments inferred */;
        v28 = *(uint32_t*)v29;
        v31 = *(uint64_t*)v32;
    }
    uint8_t v37;
    runtime_mapaccess2_fast32(&g_c5bbe0, *(uint64_t*)(v31 + 0x18), (uint32_t)v28, &rbx=v37) /* arguments inferred */;
    uint64_t v38 = v1 - 0x14b;
    *(uint8_t*)v38 = v37;
    runtime_mapdelete_fast32(&g_c5bca0, *(uint64_t*)(*(uint64_t*)v32 + 0x40), *(uint32_t*)v29) /* arguments inferred */;
    uint32_t *v39 = *(uint32_t **)v32;
    uint32_t *v40 = v39 + 4 /* 0x10 bytes */;
    uint32_t v41 = *v40;
    *v40 = v41 - 1;
    uint32_t v42 = v41 - 1;
    uint64_t v43 = v42;
    if (v42 != 0) {
        sync___Mutex__unlockSlow(*(uint64_t*)v36, v43, &rbx=v43) /* arguments inferred */;
        v39 = *(uint32_t **)v32;
    }
    struct s_944040_1 *v44 = (struct s_944040_1 *)*(uint64_t*)v18;
    uint64_t v45 = v44->field_98;
    uint64_t v46 = v44->field_a0;
    uint64_t v47 = v44->field_a8;
    if (*(uint8_t*)v38 != 0) {
        tx2_internal_aoi___Space__Move(*(uint64_t*)(v39 + 2 /* 8 bytes */), *(uint32_t*)v29, v44) /* arguments inferred */;
        v48 = *(uint64_t **)v18;
        v49 = __flags_x86_logic_and64((uint64_t)v48, (uint64_t)v48);
    } else {
        uint64_t *v50 = *(uint64_t **)v19;
        *(uint8_t*)v14 = v50 != 0;
        bool v51 = v50 == 0;
        if (!v51) {
            v43 = g_1974430;
            *(uint8_t*)v14 = g_1974430;
        }
        v52 = (*(uint8_t*)v14 == 0) ? 0 : (v43 & 0xffffffffffffff00) | (v50[0x2d] == 1);
        if (v52 == 0) {
            *(uint8_t*)v14 = v51;
            if (!v51) *(uint8_t*)v14 = v44 == 0;
            if (*(uint8_t*)v14 == 0) {
                if (g_19d6bed == 0) {
                    v53 = g_19d6cac;
                    v54 = __flags_x86_logic_and64((uint64_t)v44, (uint64_t)v44);
                } else {
                    v53 = v44->field_94;
                    v54 = __flags_x86_logic_and64((uint64_t)v44, (uint64_t)v44);
                }
            } else {
                v54 = __flags_x86_logic_and64((uint64_t)v44, (uint64_t)v44);
                v53 = 0;
            }
        } else {
            v54 = __flags_x86_logic_and64((uint64_t)v44, (uint64_t)v44);
            v53 = 0;
        }
        uint64_t v55 = v1 - 0x128;
        *(uint64_t*)v55 = v45;
        uint64_t v56 = v1 - 0x130;
        *(uint64_t*)v56 = v46;
        uint64_t v57 = v1 - 0x138;
        *(uint64_t*)v57 = v47;
        uint64_t v58 = v1 - 0x140;
        *(uint32_t*)v58 = v53;
        if (__x86_cond_e(v54)) {
            v59 = 0;
        } else {
            v59 = v44->field_28;
            if (v59 == 0) v59 = v44->field_18;
        }
        uint64_t v60 = v1 - 0x144;
        *(uint32_t*)v60 = v59;
        uint64_t v62;
        v61 = (uint64_t *)runtime_newobject(&g_cb73e0, v53, v44, v59, v39, &rsi=v62) /* arguments inferred */;
        *(uint32_t*)v61 = *(uint32_t*)v60;
        *(uint8_t*)((uint64_t)v61 + 4) = 1;
        struct s_944040_2 *v63 = (struct s_944040_2 *)*(uint64_t*)v18;
        uint64_t v64 = v63->field_50;
        uint64_t v65 = v63->field_58;
        v61[2] = v65;
        if (g_19d7cc0 != 0) {
            v61 = (uint64_t *)runtime_gcWriteBarrierDX(v61, v65, v63, v61 + 1 /* 8 bytes */, /*?*/ v62) /* arguments inferred */;
        } else {
            v61[1] = v64;
        }
        *(uint32_t*)(v61 + 3 /* 0x18 bytes */) = *(uint32_t*)v58;
        v61[4] = *(uint64_t*)v55;
        v61[5] = *(uint64_t*)v56;
        v61[6] = *(uint64_t*)v57;
        uint64_t v66 = *(uint64_t*)(*(uint64_t*)v32 + 8);
        tx2_internal_aoi___Space__Add(v66, v61, v66) /* arguments inferred */;
        v48 = *(uint64_t **)v18;
        v49 = __flags_x86_logic_and64((uint64_t)v48, (uint64_t)v48);
    }
    if (__x86_cond_e(v49)) {
        v67 = 0;
    } else {
        v67 = v48[5];
        if (v67 == 0) v67 = v48[3];
    }
    uint64_t v68 = v1 - 0x148;
    *(uint32_t*)v68 = v67;
    *(uint8_t*)v14 = *(uint8_t*)v30;
    uint64_t v69 = v1 - 0xe0;
    *(uint128_t*)v69 = unknown_xmm15_9443b2;
    uint64_t v70 = v1 - 0xd0;
    *(uint128_t*)v70 = unknown_xmm15_9443b2;
    uint64_t v71 = v1 - 0xc0;
    *(uint128_t*)v71 = unknown_xmm15_9443b2;
    uint64_t v72 = v1 - 0xb0;
    *(uint128_t*)v72 = unknown_xmm15_9443b2;
    uint64_t v73 = runtime_convTstring(v48[0xa], v48[0xb], v48) /* arguments inferred */;
    *(uint64_t*)v69 = (uint64_t)&g_c42c20;
    *(uint64_t*)(v1 - 0xd8) = v73;
    uint64_t v74 = runtime_convTstring(*(uint64_t*)v10, *(uint64_t*)v17, (uint64_t)&g_c42c20) /* arguments inferred */;
    *(uint64_t*)v70 = (uint64_t)&g_c42c20;
    *(uint64_t*)(v1 - 0xc8) = v74;
    uint64_t v75 = runtime_convT32(*(uint32_t*)v68) /* arguments inferred */;
    *(uint64_t*)v71 = (uint64_t)&g_c423e0;
    *(uint64_t*)(v1 - 0xb8) = v75;
    uint64_t v76 = v1 - 0x110;
    *(uint128_t*)v76 = unknown_xmm15_944475;
    uint64_t v77 = v1 - 0x100;
    *(uint128_t*)v77 = unknown_xmm15_944475;
    *(uint128_t*)(v1 - 0xf0) = unknown_xmm15_944475;
    uint64_t v78 = v1 - 0xa0;
    *(uint128_t*)v78 = unknown_xmm15_944475;
    *(uint64_t*)(v1 - 0x188) = v9;
    uint64_t v79 = sub_465619(v75) /* arguments inferred */;
    *(uint64_t*)v77 = v78;
    *(uint32_t*)(v1 - 0x104) = runtime_fastrand(v79) /* arguments inferred */;
    uint64_t v80 = v1 - 0x14a;
    *(uint8_t*)v80 = 1;
    struct s_944040_3 *v81 = (struct s_944040_3 *)runtime_mapassign(&g_c576e0, v76, v80) /* arguments inferred */;
    v81->field_8 = 0x30;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierDX(v81) /* arguments inferred */;
    } else {
        v81->field_0 = (uint64_t)&g_d0f19c;
    }
    struct s_944040_4 *v82 = (struct s_944040_4 *)runtime_mapaccess1(&g_c576e0, v76, v14) /* arguments inferred */;
    uint64_t v83 = runtime_convTstring(v82->field_0, v82->field_8) /* arguments inferred */;
    *(uint64_t*)v72 = (uint64_t)&g_c42c20;
    *(uint64_t*)(v1 - 0xa8) = v83;
    uint64_t v84 = fmt_Sprintf(&g_d4cba7, 0x86, v69, 4, 4) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)(*(uint64_t*)v19), v84) /* arguments inferred */;
    return 1;
}
