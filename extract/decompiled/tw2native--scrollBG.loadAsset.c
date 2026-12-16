struct s_78c2e0_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
};
struct s_78c2e0_2 {
    uint8_t pad_0[0x20];
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};
struct s_78c2e0_3 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
// assumes: go_internal_amd64 at 25 calls with inferred arguments
uint64_t main___scrollBG__loadAsset(uint64_t rax, uint64_t rbx) {
    extern uint8_t g_193afa6;
    extern uint32_t g_193bc50;
    extern uint64_t g_18dae38, g_18dae30, g_18dae40, g_18e4428;
    uint64_t v6, v60, v62, v71, v79;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    while (true) {
        v6 = v1 - 0x90;
        if (v6 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_78c858 + 8);
        v4 = *(uint64_t*)(unknown_rsp_78c858 + 0x10);
        v1 = unknown_rsp_78c858;
        v2 = unknown_r14_78c858;
        v3 = unknown_rbp_78c858;
    }
    uint64_t v7 = v1 - 0x110;
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v8 = g_18dae38;
    uint64_t v9 = g_18dae30;
    uint64_t v10 = g_18dae40;
    if (v8 == 0 || (int64_t)*(uint64_t*)(v4 + 8) < 2) return 0;
    uint64_t v11 = v1 + 0x10;
    *(uint64_t*)v11 = v4;
    uint64_t v12 = v1 + 8;
    *(uint64_t*)v12 = v5;
    uint64_t v13 = v1 - 0x78;
    *(uint64_t*)v13 = v10;
    uint64_t v14 = v1 - 0x80;
    *(uint64_t*)v14 = v8;
    uint64_t v15 = v1 - 0x28;
    *(uint64_t*)v15 = v9;
    struct s_78c2e0_1 *v16 = (struct s_78c2e0_1 *)runtime_newobject(&g_7dc680, v4, v8) /* arguments inferred */;
    v16->field_8 = *(uint64_t*)v14;
    v16->field_10 = *(uint64_t*)v13;
    if (g_193bc50 != 0) {
        v16 = (struct s_78c2e0_1 *)runtime_gcWriteBarrierCX(v16) /* arguments inferred */;
    } else {
        v16->field_0 = *(uint64_t*)v15;
    }
    uint64_t v17 = v1 - 0x50;
    *(uint64_t*)v17 = (uint64_t)v16;
    v16->field_18 = 0;
    v16->field_20 = 0xffffffffffffffff;
    uint64_t v18 = runtime_newobject(&g_7f43e0) /* arguments inferred */;
    uint64_t v20;
    uint64_t v19;
    uint64_t v22;
    uint64_t v21 = image_jpeg___decoder__decode(v18, &g_aab540, *(uint64_t*)v17, 0, &rbx=v20, &rcx=v19, &rdi=v22) /* arguments inferred */;
    if (v19 != 0) {
        uint64_t v23 = v1 - 0x18;
        *(uint128_t*)v23 = unknown_xmm15_78c3e8;
        if (v19 != 0) v19 = *(uint64_t*)(v19 + 8);
        *(uint64_t*)v23 = v19;
        *(uint64_t*)(v1 - 0x10) = v22;
        if (g_193afa6 != 0) {
            uint64_t v24 = runtime_concatstring3(v1 - 0x70, &g_7fc0a2, 6, &g_8071d9, 0x13, &g_aaa5a0, 1) /* arguments inferred */;
            fmt_Fprintf(&g_aab880, g_18e4428, v24) /* arguments inferred */;
        }
        return 0;
    }
    uint64_t v25 = v1 - 0x20;
    *(uint64_t*)v25 = v20;
    uint64_t v26 = v1 - 0x30;
    *(uint64_t*)v26 = v21;
    uint64_t v28;
    uint64_t v27;
    uint64_t v30;
    uint64_t v29 = ((uint64_t (*)())*(uint64_t*)(v21 + 0x20))(/* unknown arguments */&rbx=v28, &rcx=v27, &rdi=v30);
    *(uint64_t*)v13 = v29;
    *(uint64_t*)v14 = v28;
    uint64_t v31 = v27 - v29;
    *(uint64_t*)v6 = v31;
    bool v32 = (int64_t)v31 < 0;
    uint64_t v33 = v30 - v28;
    uint64_t v34 = v1 - 0x98;
    *(uint64_t*)v34 = v33;
    bool v35 = (int64_t)v33 < 0;
    uint64_t v36 = v35 ? v33 : 0;
    struct s_78c2e0_2 *v37 = (struct s_78c2e0_2 *)image_NewRGBA((v32 ? v31 : 0), v36, (v32 ? 0 : v31), (v35 ? 0 : v33), v36, 0) /* arguments inferred */;
    uint64_t v38 = v1 - 0x48;
    *(uint64_t*)v38 = (uint64_t)v37;
    uint64_t v39 = v37->field_20;
    uint64_t v40 = v37->field_28;
    uint64_t v41 = v37->field_30;
    uint64_t v42 = v37->field_38;
    *(uint64_t*)v7 = *(uint64_t*)v13;
    *(uint64_t*)(v1 - 0x108) = *(uint64_t*)v14;
    *(uint128_t*)(v1 - 0x100) = unknown_xmm15_78c466;
    *(uint128_t*)(v1 - 0xf0) = unknown_xmm15_78c466;
    image_draw_DrawMask(&g_aac7d8, v37, v39, v40, v41, v42, *(uint64_t*)v26, *(uint64_t*)v25, 1) /* arguments inferred */;
    uint64_t v43 = *(uint64_t*)v6;
    *(uint64_t*)(*(uint64_t*)v12 + 0x18) = v43;
    uint64_t v44 = *(uint64_t*)(*(uint64_t*)v11 + 8);
    uint64_t v45 = v1 - 0x88;
    *(uint64_t*)v45 = v44;
    uint64_t v46 = (v44 * v43) << 2;
    *(uint64_t*)v13 = v46;
    uint64_t v48;
    uint64_t v47;
    uint64_t v49 = runtime_makeslice(&g_7c35c0, v46, v46, &rbx=v48, &rcx=v47) /* arguments inferred */;
    uint64_t v50 = v1 - 0x38;
    *(uint64_t*)v50 = v49;
    uint64_t *v51 = (uint64_t *)runtime_newobject(&g_7e46c0, /*?*/ v48, /*?*/ v47) /* arguments inferred */;
    *v51 = *(uint64_t*)v6;
    v51[1] = *(uint64_t*)v45;
    uint64_t v52 = *(uint64_t*)v13;
    v51[3] = v52;
    v51[4] = v52;
    if (g_193bc50 != 0) {
        v51 = (uint64_t *)runtime_gcWriteBarrierDX(v51) /* arguments inferred */;
    } else {
        v51[2] = *(uint64_t*)v50;
    }
    uint64_t v53 = v1 - 0x40;
    *(uint64_t*)v53 = (uint64_t)v51;
    main___canvas__buildPaper(v51) /* arguments inferred */;
    uint64_t v54 = *(uint64_t*)v6;
    uint64_t *v55 = *(uint64_t **)v11;
    uint64_t *v56 = *(uint64_t **)v53;
    struct s_78c2e0_3 *v57 = (struct s_78c2e0_3 *)*(uint64_t*)v38;
    uint64_t v58 = *(uint64_t*)v34;
    uint64_t v59 = 0;
    while (true) {
        v60 = v55[1];
        if ((int64_t)v59 >= (int64_t)v60) break;
        uint64_t v61 = v59 * v58;
        if (v60 == 0xffffffffffffffff) {
            v62 = 0 - v61;
        } else {
            v62 = (uint64_t)((int64_t)v61 / (int64_t)(v60));
        }
        uint64_t v63 = v62 * v57->field_18;
        if (v57->field_8 < v63) {
            runtime_panicSliceB(v63, v57, v57->field_8, v55, v58, v57->field_0, v59, v56, v57->field_10) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v64 = v57->field_8 - v63;
        uint64_t v65 = v57->field_0 + ((uint64_t)((int64_t)(v63 - v57->field_10) >> 63) & v63);
        uint64_t v66 = v56[3];
        uint64_t v67 = v56[2];
        uint64_t v68 = v56[4];
        uint64_t v69 = (v59 * v54) << 2;
        if (v66 < v69) {
            runtime_panicSliceB(v69, v57, v66, v55, v58, v65, v59, v56, v66) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v70 = v66 - v69;
        v71 = 0;
        while ((int64_t)v71 < (int64_t)v54) {
            uint64_t v72 = v71 << 2;
            if (v64 <= v72 + 2) {
                runtime_panicIndex(v72 + 2, v57, v64, v55, v58, v65, v59, v56, v70) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint8_t *v73 = (uint8_t *)(v71 * 4);
            uint8_t *v74 = (uint8_t *)(v65 + (uint64_t)v73);
            uint8_t v75 = v74[2];
            if (v72 >= v70) {
                runtime_panicIndex(v72, v57, v70, v55, v58, v65, v59, v75, v70) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint8_t *v76 = v73 + (v67 + ((uint64_t)((int64_t)(v69 - v68) >> 63) & v69));
            *v76 = v75;
            if (v64 <= v72 + 1) {
                runtime_panicIndex(v72 + 1, v57, v64, v55, v72 + 1, v65, v59, v75, v70) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint8_t v77 = v74[1];
            if (v70 <= v72 + 1) {
                runtime_panicIndex(v72 + 1, v57, v70, v55, v72 + 1, v65, v59, v77, v70) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            v76[1] = v77;
            if (v72 >= v64) {
                runtime_panicIndex(v72, v57, v64, v55, v76 + 1, v65, v59, v77, v70) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint8_t v78 = *v74;
            if (v70 <= v72 + 2) {
                runtime_panicIndex(v72 + 2, v57, v70, v55, v78, v65, v59, v77, v70) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            v76[2] = v78;
            if (v70 <= v72 + 3) {
                runtime_panicIndex(v72 + 3, v57, v70, v55, v78, v65, v59, v76 + 2, v70) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            v76[3] = 0xff;
            v71 = v71 + 1;
            v58 = *(uint64_t*)v34;
            v56 = *(uint64_t **)v53;
        }
        v59 = v59 + 1;
    }
    if (g_193bc50 != 0) {
        v79 = *(uint64_t*)v12;
        runtime_gcWriteBarrier(v56, v57, v54, v79, v58, v60) /* arguments inferred */;
        v59 = v79;
    } else {
        v79 = *(uint64_t*)v12;
        *(uint64_t*)v79 = (uint64_t)v56;
    }
    main___scrollBG__buildFront(v79, v56, v79, v59, v58, v60) /* arguments inferred */;
    return 1;
}
