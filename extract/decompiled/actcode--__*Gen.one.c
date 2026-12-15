struct s_7d3980_1 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
};
// assumes: go_internal_amd64 at 14 calls with inferred arguments
uint64_t tx2_internal_actcode___Gen__one(uint32_t *rax, uint64_t rbx) {
    uint8_t v54;
    uint64_t v7, v25, v26, v38, v44, v50, v51, v55, v58;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint32_t *v4 = rax;
    uint64_t v5 = rbx;
    uint128_t v6 = xmm15;
    while (true) {
        v7 = v1 - 0x68;
        if (v7 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = (uint64_t)v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint32_t **)(unknown_rsp_7d3e30 + 8);
        v5 = *(uint64_t*)(unknown_rsp_7d3e30 + 0x10);
        v1 = unknown_rsp_7d3e30;
        v2 = unknown_r14_7d3e30;
        v3 = unknown_rbp_7d3e30;
        v6 = unknown_xmm15_7d3e30;
    }
    uint64_t v8 = v1 - 0xe8;
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v9 = v1 + 8;
    *(uint64_t*)v9 = (uint64_t)v4;
    uint64_t v10 = v1 + 0x10;
    *(uint64_t*)v10 = v5;
    uint32_t v11 = *v4;
    bool v12 = v11 == 0;
    *v4 = v12 ? 1 : v11;
    if (!v12) {
        sync___Mutex__lockSlow(v4, v5, v4) /* arguments inferred */;
        v4 = *(uint32_t **)v9;
        v5 = *(uint64_t*)v10;
        v6 = unknown_xmm15_7d39ce;
    }
    uint32_t *v13 = v4 + 6 /* 0x18 bytes */;
    uint32_t v14 = *v13 + 1;
    uint64_t v15 = v1 - 0xa4;
    *(uint32_t*)v15 = v14;
    *v13 = v14;
    uint32_t v16 = *v4;
    *v4 = v16 - 1;
    if (v16 != 1) {
        sync___Mutex__unlockSlow(v4, v16 - 1, v4) /* arguments inferred */;
        v4 = *(uint32_t **)v9;
        v5 = *(uint64_t*)v10;
        v6 = unknown_xmm15_7d3a04;
    }
    uint64_t v17 = v1 - 0x28;
    *(uint128_t*)v17 = v6;
    uint64_t v18 = v1 - 0x18;
    *(uint128_t*)v18 = v6;
    *(uint64_t*)v17 = v17;
    uint64_t v19 = ((uint64_t)((int64_t)(v5 + 0xf) >> 63) >> 0x3c) + v5 + 0xf;
    if ((int64_t)v5 < 0) {
        runtime_gopanic(&g_c42c20, &g_1010f30, v4) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v20 = v1 - 0x10;
    if ((int64_t)v5 > (int64_t)(*(uint64_t*)v20 - *(uint64_t*)v18)) {
        uint64_t v21 = v1 - 0x80;
        *(uint64_t*)v21 = v19;
        uint64_t v22 = v1 - 0x98;
        *(uint64_t*)v22 = *(uint64_t*)v18;
        uint64_t v23 = v5 + *(uint64_t*)v20 * 2;
        uint64_t v24 = v1 - 0x90;
        *(uint64_t*)v24 = v23;
        v25 = runtime_makeslice(&g_c42ea0, *(uint64_t*)v18, v23) /* arguments inferred */;
        v26 = *(uint64_t*)v22;
        uint64_t v27 = (int64_t)*(uint64_t*)v18 < (int64_t)v26 ? *(uint64_t*)v18 : v26;
        uint64_t v28 = v1 - 0x20;
        if (v25 != *(uint64_t*)v28) {
            *(uint64_t*)v7 = v25;
            runtime_memmove(v25, *(uint64_t*)v28, v27) /* arguments inferred */;
            v25 = *(uint64_t*)v7;
            v26 = *(uint64_t*)v22;
        }
        *(uint64_t*)v18 = v26;
        *(uint64_t*)v20 = *(uint64_t*)v24;
        *(uint64_t*)v28 = v25;
        v4 = *(uint32_t **)v9;
        v5 = *(uint64_t*)v10;
        v19 = *(uint64_t*)v21;
    }
    uint64_t v29 = (uint64_t)((int64_t)v19 >> 4);
    uint64_t v30 = v1 - 0x88;
    *(uint64_t*)v30 = v29;
    int64_t v31 = 0;
    while (v31 < (int64_t)v29) {
        uint64_t v32 = v1 - 0xa0;
        *(uint64_t*)v32 = v31;
        uint64_t v34;
        uint64_t v35;
        uint64_t v33 = runtime_newobject(&g_c444c0, v5, v4, &rbx=v34, &rcx=v35) /* arguments inferred */;
        uint64_t v36 = v1 - 0x60;
        *(uint64_t*)v36 = v33;
        uint64_t v39;
        uint64_t v37 = time_Now(v33, /*?*/ v34, /*?*/ v35, &rbx=v38, &rcx=v39) /* arguments inferred */;
        uint64_t v40 = v1 - 0x40;
        *(uint64_t*)v40 = v37;
        *(uint64_t*)(v1 - 0x38) = v38;
        *(uint64_t*)(v1 - 0x30) = v39;
        uint64_t v41 = *(uint64_t*)v40;
        if (!!((v41 >> 63) & 1)) v38 = ((v41 << 1) >> 0x1f) + 0xdd7b17f80;
        uint32_t *v42 = *(uint32_t **)v36;
        *(uint64_t*)v42 = (uint64_t)(int32_t)((uint32_t)v41 & 0x3fffffff) + v38 * 0x3b9aca00 - 0x5e4dfc14c2e60000;
        v42[2] = *(uint32_t*)v15;
        uint64_t v43 = *(uint64_t*)v32;
        v42[3] = v43;
        uint64_t v45;
        crypto_rand_Read(v42 + 3 /* 0xc bytes */, 4, 4, v42, 0xa1b203eb3d1a0000, v43, &rbx=v44, &rcx=v45) /* arguments inferred */;
        if (v44 != 0) {
            uint64_t v46 = v1 - 0x50;
            *(uint128_t*)v46 = unknown_xmm15_7d3c07;
            if (v44 != 0) v44 = *(uint64_t*)(v44 + 8);
            *(uint64_t*)v46 = v44;
            *(uint64_t*)(v1 - 0x48) = v45;
            fmt_Errorf(&g_cf665e, 0x1c, v46, 1, 1) /* arguments inferred */;
            return 0;
        }
        uint64_t v47 = runtime_newobject(&g_c444c0) /* arguments inferred */;
        uint64_t v48 = v1 - 0x58;
        *(uint64_t*)v48 = v47;
        struct s_7d3980_1 *v49 = (struct s_7d3980_1 *)*(uint64_t*)v9;
        ((uint64_t (*)())*(uint64_t*)(v49->field_8 + 0x28))(v49->field_10, v47, 0x10, 0x10, *(uint64_t*)v36, 0x10, 0x10, v47) /* arguments inferred */;
        *(uint128_t*)(v1 - 0x78) = *(uint128_t*)(*(uint64_t*)v48);
        v50 = *(uint64_t*)v10;
        v51 = 0;
        while ((int64_t)v51 < 0x10) {
            uint8_t v52 = *(uint8_t*)(v8 + v51 + 0x70);
            if ((int64_t)*(uint64_t*)v18 >= (int64_t)v50) break;
            uint8_t v53 = *(uint8_t*)((uint64_t)(uint8_t)(v52 >> 3) + 0xcfb115);
            v54 = v53;
            if (*(uint64_t*)v17 == 0) {
                *(uint64_t*)v17 = v17;
            } else if (*(uint64_t*)v17 != v17) {
                runtime_gopanic(&g_c42c20, &g_1010f20, v50) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            v55 = *(uint64_t*)v18;
            uint64_t v56 = v55 + 1;
            uint64_t v57 = v1 - 0x20;
            v58 = *(uint64_t*)v57;
            if (*(uint64_t*)v20 < v56) {
                uint64_t v59 = v1 - 0x80;
                *(uint64_t*)v59 = v51;
                uint64_t v60 = v1 - 0xa5;
                *(uint8_t*)v60 = v53;
                uint64_t v61;
                v58 = runtime_growslice(&g_c42ea0, v58, v55, *(uint64_t*)v20, v56, v55, v17, &rbx=v55, &rcx=v61) /* arguments inferred */;
                *(uint64_t*)v20 = v61;
                *(uint64_t*)v57 = v58;
                v50 = *(uint64_t*)v10;
                v54 = *(uint8_t*)v60;
                v51 = *(uint64_t*)v59;
            }
            *(uint64_t*)v18 = v55 + 1;
            *(uint8_t*)(v58 + v55) = v54;
            v51 = v51 + 1;
        }
        v31 = *(uint64_t*)v32 + 1;
        v4 = *(uint32_t **)v9;
        v5 = *(uint64_t*)v10;
        v29 = *(uint64_t*)v30;
    }
    return *(uint64_t*)(v1 - 0x20);
}
