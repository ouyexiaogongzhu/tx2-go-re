struct s_8baa20_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8baa20_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8baa20_3 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8baa20_4 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
struct s_8baa20_5 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8baa20_6 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8baa20_7 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8baa20_8 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
// assumes: go_internal_amd64 at 31 calls with inferred arguments
uint64_t main___gmServer__mux_func20_1(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi) {
    extern uint32_t g_e0ff30;
    extern uint64_t g_db68d8;
    uint64_t v12, v52, v53, v55, v56, v60, v61, v68, v69, v71, v72, v85, v86, v87, v88, v92, v94, v101, v103;
    struct s_8baa20_4 *v100;
    struct s_8baa20_6 *v50;
    struct s_8baa20_7 *v57;
    struct s_8baa20_8 *v70;
    uint64_t *v80;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint128_t v4 = xmm15;
    uint32_t v5 = rax;
    uint64_t v6 = rbx;
    uint64_t v7 = rcx;
    uint64_t v8 = rdi;
    uint64_t v9 = rsi;
    uint64_t v10 = rdx;
    uint64_t v11 = mxcsr;
    while (true) {
        v12 = v1 - 0xe0;
        if (v12 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint32_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v6;
        *(uint64_t*)(v1 + 0x18) = v7;
        *(uint64_t*)(v1 + 0x20) = v8;
        *(uint64_t*)(v1 + 0x28) = v9;
        runtime_morestack(/* unknown arguments */);
        v5 = *(uint32_t*)(unknown_rsp_8bb240 + 8);
        v6 = *(uint64_t*)(unknown_rsp_8bb240 + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_8bb240 + 0x18);
        v8 = *(uint64_t*)(unknown_rsp_8bb240 + 0x20);
        v9 = *(uint64_t*)(unknown_rsp_8bb240 + 0x28);
        v1 = unknown_rsp_8bb240;
        v2 = unknown_r14_8bb240;
        v3 = unknown_rbp_8bb240;
        v4 = unknown_xmm15_8bb240;
        v10 = unknown_rdx_8bb240;
        v11 = unknown_mxcsr_8bb240;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v13 = v1 - 0x18;
    *(uint128_t*)v13 = v4;
    uint64_t v14 = v1 - 0x105;
    *(uint8_t*)v14 = 0;
    uint64_t v15 = v1 + 8;
    *(uint32_t*)v15 = v5;
    uint64_t v16 = v1 + 0x10;
    *(uint64_t*)v16 = v6;
    uint64_t v17 = v1 + 0x18;
    *(uint64_t*)v17 = v7;
    uint64_t v18 = v1 + 0x20;
    *(uint64_t*)v18 = v8;
    uint64_t v19 = v1 + 0x28;
    *(uint64_t*)v19 = v9;
    uint64_t v20 = v1 - 0xa8;
    *(uint64_t*)v20 = *(uint64_t*)(v10 + 0x50);
    uint64_t v21 = v1 - 0xa0;
    *(uint64_t*)v21 = *(uint64_t*)(v10 + 0x68);
    uint64_t v22 = v1 - 0x98;
    *(uint64_t*)v22 = *(uint64_t*)(v10 + 0x30);
    uint64_t v23 = v1 - 0x80;
    *(uint64_t*)v23 = *(uint64_t*)(v10 + 0x60);
    uint64_t v24 = v1 - 0x78;
    *(uint64_t*)v24 = *(uint64_t*)(v10 + 0x58);
    uint64_t v25 = v1 - 0x90;
    uint64_t v26 = *(uint64_t*)(v10 + 0x10);
    uint64_t v27 = *(uint64_t*)(v10 + 0x18);
    uint64_t v28 = *(uint64_t*)(v10 + 0x20);
    uint64_t v29 = *(uint64_t*)(v10 + 0x28);
    *(uint64_t*)v25 = *(uint64_t*)(v10 + 0x38);
    uint64_t v30 = v1 - 0x70;
    *(uint64_t*)v30 = *(uint64_t*)(v10 + 0x40);
    uint64_t v31 = v1 - 0x88;
    *(uint64_t*)v31 = *(uint64_t*)(v10 + 0x48);
    uint64_t v32 = v1 - 0x58;
    uint64_t v33 = *(uint64_t*)(v10 + 8);
    *(uint128_t*)v32 = v4;
    *(uint64_t*)v32 = (uint64_t)main___gmServer__mux_func20_1_1 /* 0x8bb2e0 */;
    *(uint64_t*)(v1 - 0x50) = v33;
    uint64_t v34 = v1 - 0x10;
    *(uint64_t*)v34 = v32;
    *(uint8_t*)v14 = 1;
    uint64_t v35 = v1 - 0x104;
    *(uint32_t*)v35 = *(uint32_t*)v15;
    *(uint64_t*)v12 = *(uint64_t*)v17;
    uint64_t v36 = v1 - 0xb0;
    *(uint64_t*)v36 = *(uint64_t*)v18;
    *(uint64_t*)(v1 - 0x160) = v27;
    *(uint64_t*)(v1 - 0x158) = v28;
    *(uint64_t*)(v1 - 0x150) = v29;
    uint64_t v38;
    uint64_t v37 = main___gmServer__postOne(v26, *(uint32_t*)v35, *(uint64_t*)v16, *(uint64_t*)v12, *(uint64_t*)v36, *(uint64_t*)v19, &g_950eda, 0xc, *(uint64_t*)v16, &rbx=v38) /* arguments inferred */;
    uint64_t v39 = v1 - 0xe8;
    *(uint64_t*)v39 = v37;
    uint64_t v40 = v1 - 0xd0;
    *(uint64_t*)v40 = v38;
    uint32_t *v41 = *(uint32_t **)v22;
    uint32_t v42 = *v41;
    bool v43 = v42 == 0;
    *v41 = v43 ? 1 : v42;
    if (!v43) {
        sync___Mutex__lockSlow(v41) /* arguments inferred */;
        v37 = *(uint64_t*)v39;
        v41 = *(uint32_t **)v22;
    }
    uint64_t v44 = v1 - 0x68;
    *(uint128_t*)v44 = unknown_xmm15_8baba0;
    *(uint64_t*)v44 = (uint64_t)main___gmServer__mux_func20_1_2 /* 0x8bb280 */;
    *(uint64_t*)(v1 - 0x60) = (uint64_t)v41;
    *(uint64_t*)v13 = v44;
    *(uint8_t*)v14 = 3;
    if (v37 == 0x1f6) {
        *(uint8_t*)v14 = 1;
        uint64_t v45 = *(uint64_t*)(*(uint64_t*)v13);
        ((uint64_t (*)())v45)(v45) /* arguments inferred */;
        *(uint8_t*)v14 = 0;
        uint64_t v46 = *(uint64_t*)(*(uint64_t*)v34);
        return ((uint64_t (*)())v46)(v46) /* arguments inferred */;
    }
    uint64_t *v47 = *(uint64_t **)v25;
    *v47 = *v47 + 1;
    struct s_8baa20_1 *v48 = (struct s_8baa20_1 *)runtime_mapaccess1_faststr(&g_8fd7e0) /* arguments inferred */;
    uint8_t *v49 = v48->field_8;
    if (v48->field_0 != (uint64_t)&g_8ea1c0 || *v49 == 0) {
        v50 = (struct s_8baa20_6 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v40, &g_94c540, 3, (uint64_t)&g_8ea1c0) /* arguments inferred */;
        struct s_8baa20_5 *v51 = (struct s_8baa20_5 *)v50->field_8;
        if (v50->field_0 != (uint64_t)&g_8ec380) {
            v52 = 0;
            v53 = 0;
        } else {
            v52 = v51->field_0;
            v53 = v51->field_8;
        }
        if (v53 == 0) {
            v50 = (struct s_8baa20_6 *)runtime_mapaccess1_fast64(&g_8fc7c0, g_db68d8, *(uint64_t*)v39) /* arguments inferred */;
            v52 = v50->field_0;
            v53 = v50->field_8;
        }
        uint64_t *v54 = *(uint64_t **)v24;
        v55 = *v54;
        if (v55 != 0) {
            v56 = *(uint64_t*)v39;
            if (v56 - 0x190 < 0x64) {
                v55 = v55 - 0x190;
                if (v55 >= 0x64) {
                    *v54 = v56;
                    v57 = (struct s_8baa20_7 *)*(uint64_t*)v23;
                    v57->field_8 = v53;
                    if (g_e0ff30 != 0) {
                        runtime_gcWriteBarrierR8(v50, v55, v54, v57, (uint64_t)&g_8ec380, v52, v53, v56, &r8=v52, &r9=v53, &r10=v56) /* arguments inferred */;
                    } else {
                        v57->field_0 = v52;
                    }
                }
            }
        } else {
            v56 = *(uint64_t*)v39;
            *v54 = v56;
            v57 = (struct s_8baa20_7 *)*(uint64_t*)v23;
            v57->field_8 = v53;
            if (g_e0ff30 != 0) {
                runtime_gcWriteBarrierR8(v50, v55, v54, v57, (uint64_t)&g_8ec380, v52, v53, v56, &r8=v52, &r9=v53, &r10=v56) /* arguments inferred */;
            } else {
                v57->field_0 = v52;
            }
        }
        uint64_t v58 = v1 - 0xf8;
        *(uint64_t*)v58 = v53;
        uint64_t v59 = v1 - 0xd8;
        *(uint64_t*)v59 = v52;
        if (v56 != 0x193 && v56 != 0x1ad) {
            *(uint8_t*)v14 = 1;
            v60 = *(uint64_t*)(*(uint64_t*)v13);
            ((uint64_t (*)())v60)(v60) /* arguments inferred */;
            *(uint8_t*)v14 = 0;
            v61 = *(uint64_t*)(*(uint64_t*)v34);
            return ((uint64_t (*)())v61)(v61) /* arguments inferred */;
        }
        uint64_t v62 = v1 - 0x48;
        *(uint128_t*)v62 = unknown_xmm15_8bad40;
        uint64_t v63 = v1 - 0x38;
        *(uint128_t*)v63 = unknown_xmm15_8bad40;
        uint64_t v64 = v1 - 0x28;
        *(uint128_t*)v64 = unknown_xmm15_8bad40;
        uint64_t v65 = runtime_convT32(*(uint32_t*)v15) /* arguments inferred */;
        *(uint64_t*)v62 = (uint64_t)&g_8ec4c0;
        *(uint64_t*)(v1 - 0x40) = v65;
        uint64_t v66 = runtime_convTstring(*(uint64_t*)v16, *(uint64_t*)v17, (uint64_t)&g_8ec4c0) /* arguments inferred */;
        *(uint64_t*)v63 = (uint64_t)&g_8ec380;
        *(uint64_t*)(v1 - 0x30) = v66;
        uint64_t v67 = runtime_convTstring(*(uint64_t*)v59, *(uint64_t*)v58, (uint64_t)&g_8ec380) /* arguments inferred */;
        *(uint64_t*)v64 = (uint64_t)&g_8ec380;
        *(uint64_t*)(v1 - 0x20) = v67;
        v68 = fmt_Sprintf(&g_9533a2, 0xe, v62, 3, 3, &rbx=v69) /* arguments inferred */;
        v70 = (struct s_8baa20_8 *)*(uint64_t*)v21;
        v71 = v70->field_8;
        v72 = v70->field_0;
        uint64_t v73 = v70->field_10;
        uint64_t v74 = v71 + 1;
        if (v73 < v74) {
            *(uint64_t*)v36 = v68;
            *(uint64_t*)v12 = v69;
            uint64_t v75;
            v72 = runtime_growslice(&g_8ec380, v72, v71, v73, v74, v74, &rbx=v71, &rcx=v75) /* arguments inferred */;
            v70 = (struct s_8baa20_8 *)*(uint64_t*)v21;
            v70->field_10 = v75;
            if (g_e0ff30 != 0) {
                runtime_gcWriteBarrier(v72) /* arguments inferred */;
            } else {
                v70->field_0 = v72;
            }
            v68 = *(uint64_t*)v36;
            v69 = *(uint64_t*)v12;
        }
        v70->field_8 = v71 + 1;
        uint64_t v76 = v72 + (v71 << 4);
        *(uint64_t*)(v76 + 8) = v69;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrier(v68) /* arguments inferred */;
        } else {
            *(uint64_t*)v76 = v68;
        }
        *(uint8_t*)v14 = 1;
        v60 = *(uint64_t*)(*(uint64_t*)v13);
        ((uint64_t (*)())v60)(v60) /* arguments inferred */;
        *(uint8_t*)v14 = 0;
        v61 = *(uint64_t*)(*(uint64_t*)v34);
        return ((uint64_t (*)())v61)(v61) /* arguments inferred */;
    }
    uint64_t *v77 = *(uint64_t **)v30;
    *v77 = *v77 + 1;
    struct s_8baa20_2 *v78 = (struct s_8baa20_2 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v40, &g_94d8ed, 6, (uint64_t)&g_8ea1c0) /* arguments inferred */;
    uint64_t *v79 = v78->field_8;
    if (v78->field_0 != (uint64_t)&g_8eab00) {
        v80 = &g_8eab00;
    } else {
        uint64_t v81 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v11, src=(uint64_t)*v79);
        v80 = *(uint64_t **)v31;
        *v80 = *v80 + v81;
    }
    struct s_8baa20_3 *v82 = (struct s_8baa20_3 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v40, &g_94cb97, 4, v80) /* arguments inferred */;
    uint64_t *v83 = v82->field_8;
    bool v84 = v82->field_0 != (uint64_t)&g_8e84c0;
    if (v84) {
        v85 = 0;
        v86 = 0;
    } else {
        v85 = *v83;
        v86 = v83[1];
    }
    if (v84 || v86 == 0) {
        *(uint8_t*)v14 = 1;
        v87 = *(uint64_t*)(*(uint64_t*)v13);
        ((uint64_t (*)())v87)(v87) /* arguments inferred */;
        *(uint8_t*)v14 = 0;
        v88 = *(uint64_t*)(*(uint64_t*)v34);
        return ((uint64_t (*)())v88)(v88) /* arguments inferred */;
    }
    uint64_t v89 = v1 - 0x100;
    *(uint64_t*)v89 = v86;
    uint64_t v90 = 0;
    while (true) {
        *(uint64_t*)v12 = v90;
        uint64_t v91 = v1 - 0xb8;
        *(uint64_t*)v91 = v85;
        v92 = *(uint64_t*)(v85 + 8);
        uint64_t v93 = v1 - 0xc8;
        *(uint64_t*)v93 = v92;
        v94 = *(uint64_t*)v85;
        uint64_t v95 = v1 - 0xf0;
        *(uint64_t*)v95 = v94;
        if (v94 == (uint64_t)&g_8fd7e0) {
            uint64_t v96 = runtime_convT32(*(uint32_t*)v15) /* arguments inferred */;
            uint64_t v97 = v1 - 0xc0;
            *(uint64_t*)v97 = v96;
            uint64_t *v98 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v93, &g_94d221, 5) /* arguments inferred */;
            *v98 = (uint64_t)&g_8ec4c0;
            if (g_e0ff30 != 0) {
                runtime_gcWriteBarrierDX(v98) /* arguments inferred */;
            } else {
                v98[1] = *(uint64_t*)v97;
            }
            *(uint64_t*)v97 = runtime_convTstring(*(uint64_t*)v16, *(uint64_t*)v17) /* arguments inferred */;
            uint64_t *v99 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v93, &g_94f77c, 9) /* arguments inferred */;
            *v99 = (uint64_t)&g_8ec380;
            if (g_e0ff30 != 0) {
                runtime_gcWriteBarrierR8(v99) /* arguments inferred */;
            } else {
                v99[1] = *(uint64_t*)v97;
            }
            v90 = *(uint64_t*)v12;
            v85 = *(uint64_t*)v91;
            v86 = *(uint64_t*)v89;
            v92 = *(uint64_t*)v93;
            v94 = *(uint64_t*)v95;
        }
        v100 = (struct s_8baa20_4 *)*(uint64_t*)v20;
        v101 = v100->field_8;
        uint64_t v102 = v101 + 1;
        v103 = v100->field_0;
        uint64_t v104 = v100->field_10;
        if (v104 < v102) {
            uint64_t v105;
            v103 = runtime_growslice(&g_8f6560, v103, v101, v104, v102, v85, &rbx=v101, &rcx=v105) /* arguments inferred */;
            v100 = (struct s_8baa20_4 *)*(uint64_t*)v20;
            v100->field_10 = v105;
            if (g_e0ff30 != 0) {
                runtime_gcWriteBarrier(v103) /* arguments inferred */;
            } else {
                v100->field_0 = v103;
            }
            v85 = *(uint64_t*)v91;
            v86 = *(uint64_t*)v89;
            v92 = *(uint64_t*)v93;
            v94 = *(uint64_t*)v95;
            v90 = *(uint64_t*)v12;
        }
        v100->field_8 = v101 + 1;
        uint64_t v106 = v103 + (v101 << 4);
        *(uint64_t*)v106 = v94;
        if (g_e0ff30 != 0) {
            v90 = runtime_gcWriteBarrierR8(v90, v103, v85, v106 + 8, &rcx=v85, &r9=v86) /* arguments inferred */;
        } else {
            *(uint64_t*)(v106 + 8) = v92;
        }
        v90 = v90 + 1;
        if ((int64_t)v86 <= (int64_t)v90) {
            *(uint8_t*)v14 = 1;
            v87 = *(uint64_t*)(*(uint64_t*)v13);
            ((uint64_t (*)())v87)(v87) /* arguments inferred */;
            *(uint8_t*)v14 = 0;
            v88 = *(uint64_t*)(*(uint64_t*)v34);
            return ((uint64_t (*)())v88)(v88) /* arguments inferred */;
        }
        v85 = v85 + 0x10;
    }
}
