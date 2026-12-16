struct s_529b40_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_529b40_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_529b40_3 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_529b40_4 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_529b40_5 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 27 calls with inferred arguments
uint64_t main_buildEnv(uint64_t rax) {
    extern uint32_t g_6c06f0;
    uint64_t v6, v18, v46, v48, v49, v50, v72, v75, v76;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint128_t v5 = xmm15;
    while (true) {
        v6 = v1 - 0x220;
        if (v6 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_52a0ab + 8);
        v1 = unknown_rsp_52a0ab;
        v2 = unknown_r14_52a0ab;
        v3 = unknown_rbp_52a0ab;
        v5 = unknown_xmm15_52a0ab;
    }
    uint64_t v7 = v1 - 8;
    *(uint64_t*)v7 = v3;
    uint64_t v8 = v1 - 0x1b0;
    *(uint64_t*)v8 = v4;
    uint64_t v9 = v1 - 0x1a8;
    *(uint128_t*)v9 = v5;
    uint64_t v10 = v1 - 0x198;
    *(uint128_t*)v10 = v5;
    *(uint128_t*)(v1 - 0x188) = v5;
    uint64_t v11 = v1 - 0x2b0;
    *(uint64_t*)v11 = v7;
    uint64_t v12 = sub_4627cb(v4) /* arguments inferred */;
    uint64_t v13 = *(uint64_t*)v11;
    *(uint64_t*)v10 = v1 - 0x118;
    uint64_t v14 = runtime_fastrand(v12) /* arguments inferred */;
    *(uint32_t*)(v1 - 0x19c) = v14;
    uint64_t v16;
    uint64_t v15 = syscall_Environ(v14, &rbx=v16) /* arguments inferred */;
    if (v16 != 0) {
        uint64_t v17 = v1 - 0x260;
        *(uint64_t*)v17 = v16;
        v18 = 0;
        while (true) {
            uint64_t v19 = v1 - 0x208;
            *(uint64_t*)v19 = v18;
            uint64_t v20 = v1 - 0x1d0;
            *(uint64_t*)v20 = v15;
            uint64_t v21 = *(uint64_t*)(v15 + 8);
            uint64_t v22 = v1 - 0x240;
            *(uint64_t*)v22 = v21;
            uint64_t v23 = *(uint64_t*)v15;
            uint64_t v24 = v1 - 0x1f0;
            *(uint64_t*)v24 = v23;
            v15 = strings_Index(v23, v21, &g_562f79, 1) /* arguments inferred */;
            if ((int64_t)v15 > 0) {
                if (v15 > *(uint64_t*)v22) {
                    runtime_panicSliceAlen(v15) /* arguments inferred */;
                    __no_fallthrough(); /* inferred after call */
                }
                uint64_t v25 = v15 + 1;
                if (*(uint64_t*)v22 < v25) {
                    runtime_panicSliceB(v25) /* arguments inferred */;
                    __no_fallthrough(); /* inferred after call */
                }
                uint64_t v26 = v1 - 0x218;
                *(uint64_t*)v26 = v15;
                uint64_t v27 = v1 - 0x210;
                *(uint64_t*)v27 = v25;
                v15 = runtime_mapassign_faststr(&g_541dc0, v9, *(uint64_t*)v24, v15, v25) /* arguments inferred */;
                uint64_t v28 = *(uint64_t*)v22 - *(uint64_t*)v26 - 1;
                *(uint64_t*)(v15 + 8) = v28;
                uint64_t v29 = *(uint64_t*)v24 + (*(uint64_t*)v27 & (uint64_t)((int64_t)(0 - v28) >> 63));
                if (g_6c06f0 != 0) {
                    v15 = runtime_gcWriteBarrierDX(v15) /* arguments inferred */;
                } else {
                    *(uint64_t*)v15 = v29;
                }
            }
            v18 = *(uint64_t*)v19 + 1;
            if ((int64_t)*(uint64_t*)v17 <= (int64_t)v18) break;
            v15 = *(uint64_t*)v20 + 0x10;
        }
    }
    uint64_t v30 = v1 - 0x178;
    *(uint64_t*)v11 = v13;
    sub_46280b(v15) /* arguments inferred */;
    uint64_t v31 = *(uint64_t*)v11;
    runtime_mapiterinit(&g_541dc0, *(uint64_t*)v8, v30) /* arguments inferred */;
    while (true) {
        struct s_529b40_1 *v32 = (struct s_529b40_1 *)*(uint64_t*)v30;
        if (v32 == 0) break;
        struct s_529b40_2 *v33 = (struct s_529b40_2 *)*(uint64_t*)(v1 - 0x170);
        uint64_t v34 = v33->field_0;
        uint64_t v35 = v1 - 0x200;
        *(uint64_t*)v35 = v34;
        uint64_t v36 = v1 - 0x258;
        uint64_t v37 = v32->field_0;
        uint64_t v38 = v32->field_8;
        *(uint64_t*)v36 = v33->field_8;
        struct s_529b40_3 *v39 = (struct s_529b40_3 *)runtime_mapassign_faststr(&g_541dc0, v9, v37, v38, v33, v34) /* arguments inferred */;
        v39->field_8 = *(uint64_t*)v36;
        if (g_6c06f0 != 0) {
            runtime_gcWriteBarrierCX(v39) /* arguments inferred */;
        } else {
            v39->field_0 = *(uint64_t*)v35;
        }
        runtime_mapiternext(v30) /* arguments inferred */;
    }
    uint64_t v40 = v1 - 0x230;
    *(uint64_t*)v40 = *(uint64_t*)v9;
    uint64_t v41 = runtime_makeslice(&g_53b540, 0, *(uint64_t*)v9) /* arguments inferred */;
    uint64_t v42 = v1 - 0x1b8;
    *(uint64_t*)v42 = v41;
    *(uint64_t*)v11 = v31;
    sub_46280b(v41) /* arguments inferred */;
    runtime_mapiterinit(&g_541dc0, v9, v30) /* arguments inferred */;
    uint64_t v43 = *(uint64_t*)v40;
    uint64_t v44 = *(uint64_t*)v42;
    uint64_t v45 = 0;
    while (true) {
        v46 = v1 - 0x238;
        *(uint64_t*)v46 = v45;
        struct s_529b40_4 *v47 = (struct s_529b40_4 *)*(uint64_t*)v30;
        if (v47 == 0) break;
        v48 = v47->field_0;
        v49 = v47->field_8;
        v50 = v45 + 1;
        if (v43 < v50) {
            *(uint64_t*)v6 = v49;
            uint64_t v51 = v1 - 0x1d8;
            *(uint64_t*)v51 = v48;
            uint64_t v52;
            v44 = runtime_growslice(&g_53b540, v44, v45, v43, v50, v49, v48, &rbx=v52, &rcx=v43) /* arguments inferred */;
            v50 = v52 + 1;
            v49 = *(uint64_t*)v6;
            v48 = *(uint64_t*)v51;
            v45 = *(uint64_t*)v46;
        }
        uint64_t v53 = v1 - 0x1e8;
        *(uint64_t*)v53 = v44;
        *(uint64_t*)v46 = v50;
        *(uint64_t*)v40 = v43;
        uint64_t v54 = v45 << 4;
        uint64_t *v55 = (uint64_t *)(v44 + v54);
        v55[1] = v49;
        if (g_6c06f0 != 0) {
            runtime_gcWriteBarrierR9(v54) /* arguments inferred */;
        } else {
            *v55 = v48;
        }
        runtime_mapiternext(v30) /* arguments inferred */;
        v45 = *(uint64_t*)v46;
        v43 = *(uint64_t*)v40;
        v44 = *(uint64_t*)v53;
    }
    uint64_t v56 = v1 - 0x1c0;
    *(uint64_t*)v56 = v44;
    uint64_t v57 = runtime_convTslice(v44, v45, v43) /* arguments inferred */;
    sort_Sort(&g_59daa8, v57) /* arguments inferred */;
    uint64_t v58 = runtime_makeslice(&g_53b540, 0, *(uint64_t*)v46) /* arguments inferred */;
    uint64_t v59 = *(uint64_t*)v46;
    if (v59 == 0) return v58;
    uint64_t v60 = *(uint64_t*)v56;
    int64_t v61 = 0;
    uint64_t v62 = 0;
    while (true) {
        uint64_t v63 = v1 - 0x248;
        *(uint64_t*)v63 = v59;
        uint64_t v64 = v1 - 0x250;
        *(uint64_t*)v64 = v62;
        uint64_t v65 = v1 - 0x1f8;
        *(uint64_t*)v65 = v58;
        uint64_t v66 = v1 - 0x208;
        *(uint64_t*)v66 = v61;
        *(uint64_t*)v56 = v60;
        uint64_t v67 = *(uint64_t*)v60;
        uint64_t v68 = v1 - 0x1e0;
        *(uint64_t*)v68 = v67;
        uint64_t v69 = *(uint64_t*)(v60 + 8);
        uint64_t v70 = v1 - 0x228;
        *(uint64_t*)v70 = v69;
        struct s_529b40_5 *v71 = (struct s_529b40_5 *)runtime_mapaccess1_faststr(&g_541dc0, v9, v67, v69, v62, v67) /* arguments inferred */;
        uint64_t v73;
        uint64_t v74;
        v72 = runtime_concatstring3(0, *(uint64_t*)v68, *(uint64_t*)v70, &g_562f79, 1, v71->field_0, v71->field_8, &rbx=v75, &r8=v73, &r9=v74) /* arguments inferred */;
        v76 = *(uint64_t*)v64;
        v62 = v76 + 1;
        v59 = *(uint64_t*)v63;
        if (v59 < v62) {
            uint64_t v77 = v1 - 0x1c8;
            *(uint64_t*)v77 = v72;
            uint64_t v78 = v1 - 0x210;
            *(uint64_t*)v78 = v75;
            uint64_t v79;
            v58 = runtime_growslice(&g_53b540, *(uint64_t*)v65, v76, v59, v62, /*?*/ v73, /*?*/ v74, &rbx=v79, &rcx=v59) /* arguments inferred */;
            v62 = v79 + 1;
            v75 = *(uint64_t*)v78;
            v72 = *(uint64_t*)v77;
            v76 = *(uint64_t*)v64;
        } else {
            v58 = *(uint64_t*)v65;
        }
        uint64_t v80 = v58 + (v76 << 4);
        *(uint64_t*)(v80 + 8) = v75;
        if (g_6c06f0 != 0) {
            runtime_gcWriteBarrier(v72) /* arguments inferred */;
        } else {
            *(uint64_t*)v80 = v72;
        }
        v61 = *(uint64_t*)v66 + 1;
        if ((int64_t)*(uint64_t*)v46 <= v61) return v58;
        v60 = *(uint64_t*)v56 + 0x10;
    }
}
