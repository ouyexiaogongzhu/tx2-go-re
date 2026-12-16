struct s_8bd500_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bd500_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bd500_3 {
    uint64_t field_0;
    struct s_8bd500_4 *field_8;
};
struct s_8bd500_4 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bd500_5 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bd500_6 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bd500_7 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bd500_8 {
    uint64_t field_0;
    struct s_8bd500_9 *field_8;
};
struct s_8bd500_9 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bd500_10 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 19 calls with inferred arguments
uint64_t main___gmServer__mux_func18_1(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi) {
    extern uint32_t g_e0ff30;
    uint64_t v12, v46, v47, v59, v60, v69, v70, v75, v76, v82, v83, v84, v86;
    uint64_t *v64;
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
        v12 = v1 - 0xc0;
        if (v12 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint32_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v6;
        *(uint64_t*)(v1 + 0x18) = v7;
        *(uint64_t*)(v1 + 0x20) = v8;
        *(uint64_t*)(v1 + 0x28) = v9;
        runtime_morestack(/* unknown arguments */);
        v5 = *(uint32_t*)(unknown_rsp_8bdae7 + 8);
        v6 = *(uint64_t*)(unknown_rsp_8bdae7 + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_8bdae7 + 0x18);
        v8 = *(uint64_t*)(unknown_rsp_8bdae7 + 0x20);
        v9 = *(uint64_t*)(unknown_rsp_8bdae7 + 0x28);
        v1 = unknown_rsp_8bdae7;
        v2 = unknown_r14_8bdae7;
        v3 = unknown_rbp_8bdae7;
        v4 = unknown_xmm15_8bdae7;
        v10 = unknown_rdx_8bdae7;
        v11 = unknown_mxcsr_8bdae7;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v13 = v1 - 0x18;
    *(uint128_t*)v13 = v4;
    uint64_t v14 = v1 - 0xe1;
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
    uint64_t v20 = v1 - 0x98;
    *(uint64_t*)v20 = *(uint64_t*)(v10 + 0x50);
    uint64_t v21 = v1 - 0x88;
    *(uint64_t*)v21 = *(uint64_t*)(v10 + 0x30);
    uint64_t v22 = v1 - 0x80;
    *(uint64_t*)v22 = *(uint64_t*)(v10 + 0x48);
    uint64_t v23 = v1 - 0x78;
    *(uint64_t*)v23 = *(uint64_t*)(v10 + 0x58);
    uint64_t v24 = *(uint64_t*)(v10 + 0x18);
    uint64_t v25 = v1 - 0x70;
    uint64_t v26 = *(uint64_t*)(v10 + 0x10);
    uint64_t v27 = *(uint64_t*)(v10 + 0x20);
    uint64_t v28 = *(uint64_t*)(v10 + 0x28);
    *(uint64_t*)v25 = *(uint64_t*)(v10 + 0x38);
    uint64_t v29 = v1 - 0x90;
    *(uint64_t*)v29 = *(uint64_t*)(v10 + 0x40);
    uint64_t v30 = v1 - 0x58;
    uint64_t v31 = *(uint64_t*)(v10 + 8);
    *(uint128_t*)v30 = v4;
    *(uint64_t*)v30 = (uint64_t)main___gmServer__mux_func18_1_1 /* 0x8bdb80 */;
    *(uint64_t*)(v1 - 0x50) = v31;
    uint64_t v32 = v1 - 0x10;
    *(uint64_t*)v32 = v30;
    *(uint8_t*)v14 = 1;
    uint64_t v33 = v1 - 0xc8;
    *(uint64_t*)v33 = *(uint64_t*)v17;
    uint64_t v34 = v1 - 0xa0;
    *(uint64_t*)v34 = *(uint64_t*)v18;
    *(uint64_t*)(v1 - 0x140) = v24;
    *(uint64_t*)(v1 - 0x138) = v27;
    *(uint64_t*)(v1 - 0x130) = v28;
    uint64_t v35;
    main___gmServer__postOne(v26, *(uint32_t*)v15, *(uint64_t*)v16, *(uint64_t*)v33, *(uint64_t*)v34, *(uint64_t*)v19, &g_955a55, 0x11, v24, &rbx=v35) /* arguments inferred */;
    uint64_t v36 = v1 - 0xb0;
    *(uint64_t*)v36 = v35;
    uint32_t *v37 = *(uint32_t **)v21;
    uint32_t v38 = *v37;
    bool v39 = v38 == 0;
    *v37 = v39 ? 1 : v38;
    if (!v39) {
        sync___Mutex__lockSlow(v37) /* arguments inferred */;
        v37 = *(uint32_t **)v21;
    }
    uint64_t v40 = v1 - 0x68;
    *(uint128_t*)v40 = unknown_xmm15_8bd657;
    *(uint64_t*)v40 = (uint64_t)main___gmServer__mux_func18_1_2 /* 0x8bdb20 */;
    *(uint64_t*)(v1 - 0x60) = (uint64_t)v37;
    *(uint64_t*)v13 = v40;
    *(uint8_t*)v14 = 3;
    struct s_8bd500_1 *v41 = (struct s_8bd500_1 *)runtime_mapaccess1_faststr(&g_8fd7e0) /* arguments inferred */;
    uint8_t *v42 = v41->field_8;
    if (v41->field_0 != (uint64_t)&g_8ea1c0 || *v42 == 0) {
        uint64_t *v43 = *(uint64_t **)v23;
        if (v43[1] == 0) {
            struct s_8bd500_8 *v44 = (struct s_8bd500_8 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v36, &g_94c540, 3, v43) /* arguments inferred */;
            struct s_8bd500_9 *v45 = v44->field_8;
            if (v44->field_0 != (uint64_t)&g_8ec380) {
                v46 = 0;
                v47 = 0;
            } else {
                v47 = v45->field_0;
                v46 = v45->field_8;
            }
            if (v46 != 0) {
                uint64_t v48 = v1 - 0xd0;
                *(uint64_t*)v48 = v46;
                uint64_t v49 = v1 - 0xb8;
                *(uint64_t*)v49 = v47;
                uint64_t v50 = v1 - 0x48;
                *(uint128_t*)v50 = unknown_xmm15_8bd86b;
                uint64_t v51 = v1 - 0x38;
                *(uint128_t*)v51 = unknown_xmm15_8bd86b;
                uint64_t v52 = v1 - 0x28;
                *(uint128_t*)v52 = unknown_xmm15_8bd86b;
                uint64_t v53 = runtime_convT32(*(uint32_t*)v15, v46, v47) /* arguments inferred */;
                *(uint64_t*)v50 = (uint64_t)&g_8ec4c0;
                *(uint64_t*)(v1 - 0x40) = v53;
                uint64_t v54 = runtime_convTstring(*(uint64_t*)v16, *(uint64_t*)v17, (uint64_t)&g_8ec4c0) /* arguments inferred */;
                *(uint64_t*)v51 = (uint64_t)&g_8ec380;
                *(uint64_t*)(v1 - 0x30) = v54;
                uint64_t v55 = runtime_convTstring(*(uint64_t*)v49, *(uint64_t*)v48, (uint64_t)&g_8ec380) /* arguments inferred */;
                *(uint64_t*)v52 = (uint64_t)&g_8ec380;
                *(uint64_t*)(v1 - 0x20) = v55;
                uint64_t v57;
                uint64_t v56 = fmt_Sprintf(&g_959ac0, 0x13, v50, 3, 3, &rbx=v57) /* arguments inferred */;
                struct s_8bd500_10 *v58 = (struct s_8bd500_10 *)*(uint64_t*)v23;
                v58->field_8 = v57;
                if (g_e0ff30 != 0) {
                    runtime_gcWriteBarrier(v56) /* arguments inferred */;
                } else {
                    v58->field_0 = v56;
                }
            }
        }
        *(uint8_t*)v14 = 1;
        v59 = *(uint64_t*)(*(uint64_t*)v13);
        ((uint64_t (*)())v59)(v59) /* arguments inferred */;
        *(uint8_t*)v14 = 0;
        v60 = *(uint64_t*)(*(uint64_t*)v32);
        return ((uint64_t (*)())v60)(v60) /* arguments inferred */;
    }
    uint64_t *v61 = *(uint64_t **)v25;
    *v61 = *v61 + 1;
    struct s_8bd500_2 *v62 = (struct s_8bd500_2 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v36, &g_94e409, 7, (uint64_t)&g_8ea1c0) /* arguments inferred */;
    uint64_t *v63 = v62->field_8;
    if (v62->field_0 != (uint64_t)&g_8eab00) {
        v64 = &g_8eab00;
    } else {
        uint64_t v65 = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v11, src=(uint64_t)*v63);
        v64 = *(uint64_t **)v29;
        *v64 = *v64 + v65;
    }
    struct s_8bd500_3 *v66 = (struct s_8bd500_3 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v36, &g_94c540, 3, v64) /* arguments inferred */;
    struct s_8bd500_4 *v67 = v66->field_8;
    bool v68 = v66->field_0 != (uint64_t)&g_8ec380;
    if (v68) {
        v69 = 0;
        v70 = 0;
    } else {
        v70 = v67->field_0;
        v69 = v67->field_8;
    }
    if (!v68 && v69 != 0) {
        struct s_8bd500_5 *v71 = (struct s_8bd500_5 *)*(uint64_t*)v22;
        if (v71->field_8 == 0) {
            v71->field_8 = v69;
            if (g_e0ff30 != 0) {
                runtime_gcWriteBarrierR8(v66) /* arguments inferred */;
            } else {
                v71->field_0 = v70;
            }
        }
    }
    struct s_8bd500_6 *v72 = (struct s_8bd500_6 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v36, &g_94d2df, 5) /* arguments inferred */;
    uint64_t *v73 = v72->field_8;
    bool v74 = v72->field_0 != (uint64_t)&g_8e84c0;
    if (v74) {
        v75 = 0;
        v76 = 0;
    } else {
        v75 = *v73;
        v76 = v73[1];
    }
    if (v74 || v76 == 0) {
        *(uint8_t*)v14 = 1;
        v59 = *(uint64_t*)(*(uint64_t*)v13);
        ((uint64_t (*)())v59)(v59) /* arguments inferred */;
        *(uint8_t*)v14 = 0;
        v60 = *(uint64_t*)(*(uint64_t*)v32);
        return ((uint64_t (*)())v60)(v60) /* arguments inferred */;
    }
    uint64_t v77 = v1 - 0xe0;
    *(uint64_t*)v77 = v76;
    uint64_t v78 = *(uint64_t*)v20;
    uint64_t v79 = 0;
    while (true) {
        struct s_8bd500_7 *v80 = (struct s_8bd500_7 *)*(uint64_t*)(v75 + 8);
        bool v81 = *(uint64_t*)v75 != (uint64_t)&g_8ec380;
        if (v81) {
            v82 = 0;
            v83 = 0;
        } else {
            v83 = v80->field_0;
            v82 = v80->field_8;
        }
        if (!v81 && v82 != 0) {
            v84 = *(uint64_t*)(v78 + 8);
            uint64_t v85 = v84 + 1;
            v86 = *(uint64_t*)v78;
            uint64_t v87 = *(uint64_t*)(v78 + 0x10);
            if (v87 < v85) {
                *(uint64_t*)v33 = v79;
                uint64_t v88 = v1 - 0xa8;
                *(uint64_t*)v88 = v75;
                uint64_t v89 = v1 - 0xd8;
                *(uint64_t*)v89 = v82;
                *(uint64_t*)v12 = v83;
                uint64_t v90;
                v86 = runtime_growslice((uint64_t)&g_8ec380, v86, v84, v87, v85, v75, &rbx=v84, &rcx=v90) /* arguments inferred */;
                v78 = *(uint64_t*)v20;
                *(uint64_t*)(v78 + 0x10) = v90;
                if (g_e0ff30 != 0) {
                    runtime_gcWriteBarrier(v86) /* arguments inferred */;
                } else {
                    *(uint64_t*)v78 = v86;
                }
                v75 = *(uint64_t*)v88;
                v76 = *(uint64_t*)v77;
                v82 = *(uint64_t*)v89;
                v83 = *(uint64_t*)v12;
                v79 = *(uint64_t*)v33;
            }
            *(uint64_t*)(v78 + 8) = v84 + 1;
            uint64_t v91 = v86 + (v84 << 4);
            *(uint64_t*)(v91 + 8) = v82;
            if (g_e0ff30 != 0) {
                v79 = runtime_gcWriteBarrierR8(v79, v86, v75, v91, &rcx=v75, &r9=v76, &r10=v78) /* arguments inferred */;
            } else {
                *(uint64_t*)v91 = v83;
            }
        }
        v79 = v79 + 1;
        if ((int64_t)v76 <= (int64_t)v79) {
            *(uint8_t*)v14 = 1;
            v59 = *(uint64_t*)(*(uint64_t*)v13);
            ((uint64_t (*)())v59)(v59) /* arguments inferred */;
            *(uint8_t*)v14 = 0;
            v60 = *(uint64_t*)(*(uint64_t*)v32);
            return ((uint64_t (*)())v60)(v60) /* arguments inferred */;
        }
        v75 = v75 + 0x10;
    }
}
