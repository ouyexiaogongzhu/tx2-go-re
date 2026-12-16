struct s_8c95e0_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c95e0_2 {
    uint64_t field_0;
    struct s_8c95e0_3 *field_8;
};
struct s_8c95e0_3 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c95e0_4 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c95e0_5 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c95e0_6 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c95e0_7 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c95e0_8 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8c95e0_9 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 23 calls with inferred arguments
uint64_t main_npcRowSig(uint64_t rax) {
    uint8_t v11;
    uint64_t v5, v12, v17, v18, v26, v27, v36, v37, v46, v47, v56, v57, v65, v66, v74;
    uint128_t v23, v33, v43, v53, v63, v72;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    while (true) {
        v5 = v1 - 0x118;
        if (v5 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_8c9c20 + 8);
        v1 = unknown_rsp_8c9c20;
        v2 = unknown_r14_8c9c20;
        v3 = unknown_rbp_8c9c20;
    }
    uint64_t v6 = v1 - 8;
    *(uint64_t*)v6 = v3;
    uint64_t v7 = v1 + 8;
    *(uint64_t*)v7 = v4;
    struct s_8c95e0_1 *v8 = (struct s_8c95e0_1 *)runtime_mapaccess1_faststr(&g_8fd7e0, v4, &g_950125, 0xa) /* arguments inferred */;
    uint8_t *v9 = v8->field_8;
    bool v10 = v8->field_0 != (uint64_t)&g_8ea1c0;
    v11 = (v10) ? 0 : *v9;
    v12 = (v10 || v11 == 0) ? (uint64_t)&g_aaa680 : (uint64_t)&g_aaa738;
    uint64_t v13 = v1 - 0x110;
    *(uint64_t*)v13 = v12;
    uint64_t v15;
    struct s_8c95e0_2 *v14 = (struct s_8c95e0_2 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v7, &g_94ffc7, 0xa, v9, (uint64_t)&g_8ea1c0, &r8=v15) /* arguments inferred */;
    struct s_8c95e0_3 *v16 = v14->field_8;
    if (v14->field_0 != (uint64_t)&g_8ec380) {
        v17 = 1;
        v18 = (uint64_t)&g_94c00f;
    } else {
        v18 = v16->field_0;
        v17 = v16->field_8;
    }
    uint64_t v19 = v1 - 0x148;
    *(uint64_t*)v19 = v17;
    *(uint64_t*)v5 = v18;
    struct s_8c95e0_4 *v20 = (struct s_8c95e0_4 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v7, &g_94dbd5, 6, v18, /*?*/ v15) /* arguments inferred */;
    uint64_t *v21 = v20->field_8;
    uint64_t v22 = v20->field_0;
    v23 = (v22 != (uint64_t)&g_8eab00) ? 0 : (uint128_t)*v21;
    if (v22 == (uint64_t)&g_8eab00) {
        uint64_t v24 = v1 - 0x108;
        *(uint128_t*)v24 = unknown_xmm15_8c96d6;
        uint64_t v25 = runtime_convT64(v23) /* arguments inferred */;
        *(uint64_t*)v24 = (uint64_t)&g_8eab00;
        *(uint64_t*)(v1 - 0x100) = v25;
        v26 = fmt_Sprintf(&g_94c72f, 4, v24, 1, 1, &rbx=v27) /* arguments inferred */;
    } else {
        v26 = (uint64_t)&g_94c00f;
        v27 = 1;
    }
    uint64_t v28 = v1 - 0x150;
    *(uint64_t*)v28 = v27;
    uint64_t v29 = v1 - 0x120;
    *(uint64_t*)v29 = v26;
    struct s_8c95e0_5 *v30 = (struct s_8c95e0_5 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v7, &g_94d12c, 5) /* arguments inferred */;
    uint64_t *v31 = v30->field_8;
    uint64_t v32 = v30->field_0;
    v33 = (v32 != (uint64_t)&g_8eab00) ? 0 : (uint128_t)*v31;
    if (v32 == (uint64_t)&g_8eab00) {
        uint64_t v34 = v1 - 0x108;
        *(uint128_t*)v34 = unknown_xmm15_8c9774;
        uint64_t v35 = runtime_convT64(v33) /* arguments inferred */;
        *(uint64_t*)v34 = (uint64_t)&g_8eab00;
        *(uint64_t*)(v1 - 0x100) = v35;
        v36 = fmt_Sprintf(&g_94c72f, 4, v34, 1, 1, &rbx=v37) /* arguments inferred */;
    } else {
        v36 = (uint64_t)&g_94c00f;
        v37 = 1;
    }
    uint64_t v38 = v1 - 0x158;
    *(uint64_t*)v38 = v37;
    uint64_t v39 = v1 - 0x128;
    *(uint64_t*)v39 = v36;
    struct s_8c95e0_6 *v40 = (struct s_8c95e0_6 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v7, &g_94d7bb, 6) /* arguments inferred */;
    uint64_t *v41 = v40->field_8;
    uint64_t v42 = v40->field_0;
    v43 = (v42 != (uint64_t)&g_8eab00) ? 0 : (uint128_t)*v41;
    if (v42 == (uint64_t)&g_8eab00) {
        uint64_t v44 = v1 - 0x108;
        *(uint128_t*)v44 = unknown_xmm15_8c9812;
        uint64_t v45 = runtime_convT64(v43) /* arguments inferred */;
        *(uint64_t*)v44 = (uint64_t)&g_8eab00;
        *(uint64_t*)(v1 - 0x100) = v45;
        v46 = fmt_Sprintf(&g_94c72f, 4, v44, 1, 1, &rbx=v47) /* arguments inferred */;
    } else {
        v46 = (uint64_t)&g_94c00f;
        v47 = 1;
    }
    uint64_t v48 = v1 - 0x160;
    *(uint64_t*)v48 = v47;
    uint64_t v49 = v1 - 0x130;
    *(uint64_t*)v49 = v46;
    struct s_8c95e0_7 *v50 = (struct s_8c95e0_7 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v7, &g_aaa6b8, 1) /* arguments inferred */;
    uint64_t *v51 = v50->field_8;
    uint64_t v52 = v50->field_0;
    v53 = (v52 != (uint64_t)&g_8eab00) ? 0 : (uint128_t)*v51;
    if (v52 == (uint64_t)&g_8eab00) {
        uint64_t v54 = v1 - 0x108;
        *(uint128_t*)v54 = unknown_xmm15_8c98b2;
        uint64_t v55 = runtime_convT64(v53) /* arguments inferred */;
        *(uint64_t*)v54 = (uint64_t)&g_8eab00;
        *(uint64_t*)(v1 - 0x100) = v55;
        v56 = fmt_Sprintf(&g_94c72f, 4, v54, 1, 1, &rbx=v57) /* arguments inferred */;
    } else {
        v56 = (uint64_t)&g_94c00f;
        v57 = 1;
    }
    uint64_t v58 = v1 - 0x168;
    *(uint64_t*)v58 = v57;
    uint64_t v59 = v1 - 0x138;
    *(uint64_t*)v59 = v56;
    struct s_8c95e0_8 *v60 = (struct s_8c95e0_8 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v7, &g_aaa6c0, 1) /* arguments inferred */;
    uint64_t *v61 = v60->field_8;
    uint64_t v62 = v60->field_0;
    v63 = (v62 != (uint64_t)&g_8eab00) ? 0 : (uint128_t)*v61;
    if (v62 == (uint64_t)&g_8eab00) {
        *(uint128_t*)(v1 - 0x108) = unknown_xmm15_8c9952;
        uint64_t v64 = runtime_convT64(v63) /* arguments inferred */;
        *(uint64_t*)(v1 - 0x108) = (uint64_t)&g_8eab00;
        *(uint64_t*)(v1 - 0x100) = v64;
        v65 = fmt_Sprintf(&g_94c72f, 4, v1 - 0x108, 1, 1, &rbx=v66) /* arguments inferred */;
    } else {
        v65 = (uint64_t)&g_94c00f;
        v66 = 1;
    }
    uint64_t v67 = v1 - 0x140;
    *(uint64_t*)v67 = v65;
    uint64_t v68 = v1 - 0x170;
    *(uint64_t*)v68 = v66;
    struct s_8c95e0_9 *v69 = (struct s_8c95e0_9 *)runtime_mapaccess1_faststr(&g_8fd7e0, *(uint64_t*)v7, &g_aaa658, 1) /* arguments inferred */;
    uint64_t *v70 = v69->field_8;
    uint64_t v71 = v69->field_0;
    v72 = (v71 != (uint64_t)&g_8eab00) ? 0 : (uint128_t)*v70;
    if (v71 == (uint64_t)&g_8eab00) {
        *(uint128_t*)(v1 - 0x108) = unknown_xmm15_8c99f2;
        uint64_t v73 = runtime_convT64(v72) /* arguments inferred */;
        *(uint64_t*)(v1 - 0x108) = (uint64_t)&g_8eab00;
        *(uint64_t*)(v1 - 0x100) = v73;
        v74 = fmt_Sprintf(&g_94c72f, 4, v1 - 0x108, 1, 1) /* arguments inferred */;
    } else {
        v74 = (uint64_t)&g_94c00f;
    }
    uint64_t v75 = v1 - 0xf8;
    *(uint64_t*)(v1 - 0x1a8) = v6;
    uint64_t v77;
    uint64_t v76 = sub_463618(v74, &rbx=v77) /* arguments inferred */;
    *(uint64_t*)v75 = *(uint64_t*)v5;
    *(uint64_t*)(v1 - 0xf0) = *(uint64_t*)v19;
    *(uint64_t*)(v1 - 0xe8) = (uint64_t)&g_aaa708;
    *(uint64_t*)(v1 - 0xe0) = 1;
    *(uint64_t*)(v1 - 0xd8) = *(uint64_t*)v29;
    *(uint64_t*)(v1 - 0xd0) = *(uint64_t*)v28;
    *(uint64_t*)(v1 - 0xc8) = (uint64_t)&g_aaa708;
    *(uint64_t*)(v1 - 0xc0) = 1;
    *(uint64_t*)(v1 - 0xb8) = *(uint64_t*)v39;
    *(uint64_t*)(v1 - 0xb0) = *(uint64_t*)v38;
    *(uint64_t*)(v1 - 0xa8) = (uint64_t)&g_aaa708;
    *(uint64_t*)(v1 - 0xa0) = 1;
    *(uint64_t*)(v1 - 0x98) = *(uint64_t*)v49;
    *(uint64_t*)(v1 - 0x90) = *(uint64_t*)v48;
    *(uint64_t*)(v1 - 0x88) = (uint64_t)&g_aaa708;
    *(uint64_t*)(v1 - 0x80) = 1;
    *(uint64_t*)(v1 - 0x78) = *(uint64_t*)v59;
    *(uint64_t*)(v1 - 0x70) = *(uint64_t*)v58;
    *(uint64_t*)(v1 - 0x68) = (uint64_t)&g_aaa708;
    *(uint64_t*)(v1 - 0x60) = 1;
    *(uint64_t*)(v1 - 0x58) = *(uint64_t*)v67;
    *(uint64_t*)(v1 - 0x50) = *(uint64_t*)v68;
    *(uint64_t*)(v1 - 0x48) = (uint64_t)&g_aaa708;
    *(uint64_t*)(v1 - 0x40) = 1;
    *(uint64_t*)(v1 - 0x38) = v76;
    *(uint64_t*)(v1 - 0x30) = v77;
    *(uint64_t*)(v1 - 0x28) = (uint64_t)&g_aaa708;
    *(uint64_t*)(v1 - 0x20) = 1;
    *(uint64_t*)(v1 - 0x18) = *(uint64_t*)v13;
    *(uint64_t*)(v1 - 0x10) = 1;
    return runtime_concatstrings(0, v75, 0xf, 0xf, *(uint64_t*)v68) /* arguments inferred */;
}
