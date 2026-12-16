struct s_799ea0_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
};
struct s_799ea0_2 {
    uint8_t pad_0[0x20];
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};
// assumes: go_internal_amd64 at 24 calls with inferred arguments
uint64_t main_decodePNG(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint8_t g_193afa6;
    extern uint32_t g_193bc50;
    extern uint64_t g_18e4428;
    uint64_t v7, v60;
    uint64_t *v23;
    uint64_t *v48;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rcx;
    uint64_t v6 = rax;
    while (true) {
        v7 = v1 - 0x90;
        if (v7 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v6;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v6 = *(uint64_t*)(unknown_rsp_79a3e2 + 8);
        v4 = *(uint64_t*)(unknown_rsp_79a3e2 + 0x10);
        v5 = *(uint64_t*)(unknown_rsp_79a3e2 + 0x18);
        v1 = unknown_rsp_79a3e2;
        v2 = unknown_r14_79a3e2;
        v3 = unknown_rbp_79a3e2;
    }
    uint64_t v8 = v1 - 0x110;
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v9 = v1 + 0x10;
    *(uint64_t*)v9 = v4;
    uint64_t v10 = v1 + 0x18;
    *(uint64_t*)v10 = v5;
    uint64_t v11 = v1 + 8;
    *(uint64_t*)v11 = v6;
    struct s_799ea0_1 *v12 = (struct s_799ea0_1 *)runtime_newobject(&g_7dc680, v4, v5) /* arguments inferred */;
    v12->field_8 = *(uint64_t*)v9;
    v12->field_10 = *(uint64_t*)v10;
    if (g_193bc50 != 0) {
        v12 = (struct s_799ea0_1 *)runtime_gcWriteBarrierCX(v12) /* arguments inferred */;
    } else {
        v12->field_0 = *(uint64_t*)v11;
    }
    v12->field_18 = 0;
    v12->field_20 = 0xffffffffffffffff;
    uint64_t v13;
    uint64_t v14;
    uint64_t v16;
    uint64_t v15 = image_png_Decode(&g_aab540, v12, &rbx=v13, &rcx=v14, &rdi=v16) /* arguments inferred */;
    if (v14 != 0) {
        uint64_t v17 = v1 - 0x18;
        *(uint128_t*)v17 = unknown_xmm15_799f45;
        if (v14 != 0) v14 = *(uint64_t*)(v14 + 8);
        *(uint64_t*)v17 = v14;
        *(uint64_t*)(v1 - 0x10) = v16;
        if (g_193afa6 != 0) {
            uint64_t v18 = runtime_concatstring3(v1 - 0x68, &g_7fc0a2, 6, &g_80397d, 0x11, &g_aaa5a0, 1) /* arguments inferred */;
            fmt_Fprintf(&g_aab880, g_18e4428, v18) /* arguments inferred */;
        }
        uint64_t v19;
        uint64_t v20;
        uint64_t v21 = runtime_makeslice(&g_7c35c0, 4, 4, &rbx=v19, &rcx=v20) /* arguments inferred */;
        uint64_t v22 = v1 - 0x28;
        *(uint64_t*)v22 = v21;
        v23 = (uint64_t *)runtime_newobject(&g_7e46c0, /*?*/ v19, /*?*/ v20) /* arguments inferred */;
        *v23 = 1;
        v23[1] = 1;
        v23[3] = 4;
        v23[4] = 4;
        if (g_193bc50 != 0) {
            v23 = (uint64_t *)runtime_gcWriteBarrierCX(v23) /* arguments inferred */;
        } else {
            v23[2] = *(uint64_t*)v22;
        }
        uint64_t v24 = v1 - 0x38;
        *(uint64_t*)v24 = (uint64_t)v23;
        main___canvas__buildPaper(v23) /* arguments inferred */;
        return *(uint64_t*)v24;
    }
    uint64_t v25 = v1 - 0x48;
    *(uint64_t*)v25 = v13;
    uint64_t v26 = v1 - 0x20;
    *(uint64_t*)v26 = v15;
    uint64_t v27;
    uint64_t v28;
    uint64_t v30;
    uint64_t v29 = ((uint64_t (*)())*(uint64_t*)(v15 + 0x20))(/* unknown arguments */&rbx=v27, &rcx=v28, &rdi=v30);
    uint64_t v31 = v1 - 0x70;
    *(uint64_t*)v31 = v29;
    uint64_t v32 = v1 - 0x78;
    *(uint64_t*)v32 = v27;
    uint64_t v33 = v28 - v29;
    *(uint64_t*)v7 = v33;
    uint64_t v34 = v30 - v27;
    uint64_t v35 = v1 - 0x98;
    *(uint64_t*)v35 = v34;
    uint64_t v36 = (v34 * v33) << 2;
    uint64_t v37 = v1 - 0x80;
    *(uint64_t*)v37 = v36;
    uint64_t v38;
    uint64_t v39;
    uint64_t v41;
    uint64_t v40 = runtime_makeslice(&g_7c35c0, v36, v36, v36, &rbx=v38, &rcx=v39, &rdi=v41) /* arguments inferred */;
    uint64_t v42 = v1 - 0x28;
    *(uint64_t*)v42 = v40;
    uint64_t *v43 = (uint64_t *)runtime_newobject(&g_7e46c0, /*?*/ v38, /*?*/ v39, /*?*/ v41) /* arguments inferred */;
    uint64_t v44 = *(uint64_t*)v7;
    *v43 = v44;
    uint64_t v45 = *(uint64_t*)v35;
    v43[1] = v45;
    uint64_t v46 = *(uint64_t*)v37;
    v43[3] = v46;
    v43[4] = v46;
    if (g_193bc50 != 0) {
        v43 = (uint64_t *)runtime_gcWriteBarrierSI(v43, v45, v44, v43 + 2 /* 0x10 bytes */, *(uint64_t*)v42, &rbx=v45, &rcx=v44) /* arguments inferred */;
    } else {
        v43[2] = *(uint64_t*)v42;
    }
    uint64_t v47 = *(uint64_t*)v26;
    v48 = (v47 != (uint64_t)&g_aac3d8) ? 0 : *(uint64_t **)v25;
    if (v47 != (uint64_t)&g_aac3d8) {
        uint64_t v49 = v1 - 0x30;
        *(uint64_t*)v49 = (uint64_t)v43;
        bool v50 = (int64_t)v44 < 0;
        bool v51 = (int64_t)v45 < 0;
        struct s_799ea0_2 *v52 = (struct s_799ea0_2 *)image_NewNRGBA((v50 ? v44 : 0), (v51 ? v45 : 0), (v50 ? 0 : v44), (v51 ? 0 : v45), (uint64_t)&g_aac3d8) /* arguments inferred */;
        uint64_t v53 = v1 - 0x40;
        *(uint64_t*)v53 = (uint64_t)v52;
        uint64_t v54 = v52->field_20;
        uint64_t v55 = v52->field_28;
        uint64_t v56 = v52->field_30;
        uint64_t v57 = v52->field_38;
        *(uint64_t*)v8 = *(uint64_t*)v31;
        *(uint64_t*)(v1 - 0x108) = *(uint64_t*)v32;
        *(uint128_t*)(v1 - 0x100) = unknown_xmm15_79a079;
        *(uint128_t*)(v1 - 0xf0) = unknown_xmm15_79a079;
        image_draw_DrawMask(&g_aac768, v52, v54, v55, v56, v57, *(uint64_t*)v26, *(uint64_t*)v25, 1) /* arguments inferred */;
        v43 = *(uint64_t **)v49;
        v44 = *(uint64_t*)v7;
        v45 = *(uint64_t*)v35;
        v48 = *(uint64_t **)v53;
    }
    uint64_t v58 = 0;
    while ((int64_t)v58 < (int64_t)v45) {
        uint64_t v59 = v1 - 0x88;
        *(uint64_t*)v59 = v58;
        v60 = 0;
        while ((int64_t)v60 < (int64_t)v44) {
            uint64_t v61 = v58 * v44 + v60;
            uint64_t *v62 = v48 + 1 /* 8 bytes */;
            uint64_t v63 = *v48;
            uint64_t v64 = (v58 - v48[5]) * v48[3];
            uint64_t v65 = v60 - v48[4];
            uint64_t v66 = v64 + v65 * 4;
            if (*v62 <= v66 + 2) {
                runtime_panicIndex(v66 + 2, v48, *v62) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint64_t *v67 = v43 + 3 /* 0x18 bytes */;
            uint64_t *v68 = v43 + 2 /* 0x10 bytes */;
            uint64_t v69 = *v68;
            uint8_t v70 = *(uint8_t*)(v66 + v63 + 2);
            if (*v67 <= (v61 << 2)) {
                runtime_panicIndex(v61 << 2, v48, *v67, v69, v65, v64, v61, v70, *v67) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint64_t v71 = v61 * 4;
            *(uint8_t*)(v69 + v71) = v70;
            uint64_t v72 = *v48;
            if (*v62 <= v66 + 1) {
                runtime_panicIndex(v66 + 1, v48, *v62, *v62, v65, v64, v61, v72, v66 + 1) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint64_t v73 = *v68;
            uint64_t v74 = (v61 << 2) + 1;
            uint8_t v75 = *(uint8_t*)(v66 + v72 + 1);
            if (*v67 <= v74) {
                runtime_panicIndex(v74, v48, *v67, *v67, v65, v64, v61, v75, v73) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            *(uint8_t*)(v73 + v71 + 1) = v75;
            uint64_t v76 = *v48;
            if (*v62 <= v66) {
                runtime_panicIndex(v66, v48, *v62, *v62, v65, v64, v61, v76, v73) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint64_t v77 = *v68;
            uint64_t v78 = (v61 << 2) + 2;
            uint8_t v79 = *(uint8_t*)(v76 + v66);
            if (*v67 <= v78) {
                runtime_panicIndex(v78, v48, *v67, *v67, v65, v64, v61, v79, v77) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            *(uint8_t*)(v77 + v71 + 2) = v79;
            uint64_t v80 = *v48;
            if (*v62 <= v66 + 3) {
                runtime_panicIndex(v66 + 3, v48, *v62, *v62, v66 + 3, v64, v61, v80, v77) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint64_t v81 = (v61 << 2) + 3;
            uint8_t v82 = *(uint8_t*)(v66 + v80 + 3);
            if (*v67 <= v81) {
                runtime_panicIndex(v81, v48, *v67, *v68, *v67, v82, v61, v80, v77) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            *(uint8_t*)(*v68 + v71 + 3) = v82;
            v60 = v60 + 1;
            v58 = *(uint64_t*)v59;
            v45 = *(uint64_t*)v35;
        }
        v58 = v58 + 1;
    }
    return (uint64_t)v43;
}
