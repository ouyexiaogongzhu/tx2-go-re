struct s_4ffd60_1 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 19 calls with inferred arguments
uint64_t main_handleFwd(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    uint64_t v7, v59, v60;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rcx;
    uint64_t v6 = rax;
    while (true) {
        v7 = v1 - 0xc8;
        if (v7 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 0x58) = v6;
        *(uint64_t*)(v1 + 0x60) = v4;
        *(uint64_t*)(v1 + 0x68) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v6 = *(uint64_t*)(unknown_rsp_500267 + 0x58);
        v4 = *(uint64_t*)(unknown_rsp_500267 + 0x60);
        v5 = *(uint64_t*)(unknown_rsp_500267 + 0x68);
        v1 = unknown_rsp_500267;
        v2 = unknown_r14_500267;
        v3 = unknown_rbp_500267;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v8 = v1 + 0x60;
    *(uint64_t*)v8 = v4;
    uint64_t v9 = v1 + 0x68;
    *(uint64_t*)v9 = v5;
    uint64_t v10 = v1 - 0xe0;
    *(uint64_t*)v10 = v6;
    *(uint64_t*)v5 = *(uint64_t*)v5 + 1;
    uint64_t v11 = v1 + 0x38;
    uint64_t v12 = *(uint8_t*)v11;
    if ((int64_t)v12 < 8) {
        uint64_t *v13 = (uint64_t *)(v5 + v12 * 8 + 0x18);
        *v13 = *v13 + 1;
    }
    uint64_t v14 = v1 + 0x40;
    uint64_t v15 = v1 + 0x48;
    uint64_t v16;
    uint64_t v17 = runtime_stringtoslicebyte(0, *(uint64_t*)v14, *(uint64_t*)v15, &rbx=v16) /* arguments inferred */;
    uint64_t v18;
    uint64_t v19 = tx2_internal_textenc_DecodeGBK(v17, /*?*/ v16, &rbx=v18) /* arguments inferred */;
    uint64_t v20 = v1 - 0xd8;
    *(uint128_t*)v20 = unknown_xmm15_4ffde0;
    struct s_4ffd60_1 *v21 = (struct s_4ffd60_1 *)*(uint64_t*)v8;
    if (v21->field_0 == 0 || v21->field_0 == (uint64_t)&g_691b3a) {
        *(uint128_t*)v20 = unknown_xmm15_4ffde0;
    } else {
        uint64_t v22 = v21->field_8;
        *(uint64_t*)v20 = v21->field_0;
        *(uint64_t*)(v1 - 0xd0) = v22;
    }
    uint64_t v23 = *(uint64_t*)(v1 - 0xd0);
    if (*(uint64_t*)v20 == 0) return v19;
    if (*(uint64_t*)v20 != (uint64_t)&g_527ac0) {
        runtime_panicdottypeE(*(uint64_t*)v20, (uint64_t)&g_527ac0, &g_511fc0, (uint64_t)&g_527ac0, v23) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v24 = v1 - 0xe8;
    *(uint64_t*)v24 = v23;
    uint64_t v25 = v1 - 0xf0;
    *(uint64_t*)v25 = v19;
    uint64_t v26 = v1 - 0x100;
    *(uint64_t*)v26 = v18;
    uint64_t v27;
    tx2_internal_cluster___Node__ServiceOf(v23, 2, &rbx=v27) /* arguments inferred */;
    if (v27 == 0) {
        uint64_t *v28 = (uint64_t *)(*(uint64_t*)v9 + 0x10);
        *v28 = *v28 + 1;
        uint64_t v29 = v1 - 0xb8;
        *(uint128_t*)v29 = unknown_xmm15_4ffe60;
        uint64_t v30 = v1 - 0xa8;
        *(uint128_t*)v30 = unknown_xmm15_4ffe60;
        uint64_t v31 = v1 - 0x98;
        *(uint128_t*)v31 = unknown_xmm15_4ffe60;
        *(uint64_t*)v29 = (uint64_t)&g_514e40;
        uint64_t v32 = (uint64_t)*(uint8_t*)v11 * 8 + 0x612100;
        *(uint64_t*)(v1 - 0xb0) = v32;
        uint64_t v33 = runtime_convTstring(*(uint64_t*)(v1 + 0x10), *(uint64_t*)(v1 + 0x18), v32) /* arguments inferred */;
        *(uint64_t*)v30 = (uint64_t)&g_50e5c0;
        *(uint64_t*)(v1 - 0xa0) = v33;
        uint64_t v34 = runtime_convTstring(*(uint64_t*)v25, *(uint64_t*)v26, (uint64_t)&g_50e5c0) /* arguments inferred */;
        *(uint64_t*)v31 = (uint64_t)&g_50e5c0;
        *(uint64_t*)(v1 - 0x90) = v34;
        uint64_t v35 = fmt_Sprintf(&g_53fca0, 0x4f, v29, 3, 3) /* arguments inferred */;
        return tx2_internal_logg___Logger__Info(*(uint64_t*)v10, v35) /* arguments inferred */;
    }
    uint64_t v36 = v1 - 0x88;
    *(uint128_t*)v36 = unknown_xmm15_4ffe60;
    uint64_t v37 = v1 - 0x78;
    *(uint128_t*)v37 = unknown_xmm15_4ffe60;
    uint64_t v38 = v1 - 0x68;
    *(uint128_t*)v38 = unknown_xmm15_4ffe60;
    uint64_t v39 = v1 - 0x58;
    *(uint128_t*)v39 = unknown_xmm15_4ffe60;
    *(uint8_t*)v36 = *(uint8_t*)v11;
    uint64_t v40 = v1 + 0x10;
    uint64_t v41 = v1 + 0x18;
    uint64_t v42 = v1 - 0x80;
    *(uint64_t*)v42 = *(uint64_t*)v40;
    *(uint64_t*)v37 = *(uint64_t*)v41;
    uint64_t v43 = v1 - 0x70;
    *(uint64_t*)v43 = *(uint64_t*)v14;
    *(uint64_t*)v38 = *(uint64_t*)v15;
    uint64_t v44 = *(uint64_t*)(v1 + 0x30);
    uint64_t v45 = v1 - 0x60;
    *(uint64_t*)v45 = *(uint64_t*)(v1 + 0x28);
    *(uint64_t*)v39 = v44;
    uint8_t v46 = *(uint8_t*)v11;
    if (v46 != 1 && (uint8_t)((uint32_t)v46 - 3) > 2) *(uint32_t*)(v1 - 0x50) = *(uint32_t*)(v1 + 0x50);
    uint64_t v47 = v1 - 0x50;
    uint64_t v48;
    uint64_t v49;
    uint64_t v51;
    uint64_t v53;
    uint64_t v54;
    uint64_t v55;
    uint64_t v52;
    uint64_t v50 = tx2_internal_cluster_ChatBcast_Encode(*(uint8_t*)v36, *(uint64_t*)v42, *(uint64_t*)v37, *(uint64_t*)v43, *(uint64_t*)v38, *(uint64_t*)v45, *(uint64_t*)v39, *(uint32_t*)v47, v44, &rbx=v48, &rcx=v49, &rsi=v51, &r8=v53, &r9=v54, &r10=v55, &r11=v52) /* arguments inferred */;
    uint64_t v56 = tx2_internal_cluster___Node__Send(*(uint64_t*)v24, v50, /*?*/ v48, /*?*/ v49, /*?*/ v51, /*?*/ v53, /*?*/ v54, /*?*/ v55, /*?*/ v52) /* arguments inferred */;
    if (v56 != 0) {
        return tx2_internal_logg___Logger__Error(*(uint64_t*)v10, &g_535cb7, 0x12, v56) /* arguments inferred */;
    }
    uint64_t *v57 = (uint64_t *)(*(uint64_t*)v9 + 8);
    *v57 = *v57 + 1;
    if (*(uint32_t*)v47 != 0) {
        *(uint128_t*)v7 = unknown_xmm15_4fff77;
        uint64_t v58 = runtime_convT32(*(uint32_t*)v47) /* arguments inferred */;
        *(uint64_t*)v7 = (uint64_t)&g_50e6c0;
        *(uint64_t*)(v1 - 0xc0) = v58;
        v60 = fmt_Sprintf(&g_5344e2, 0xf, v7, 1, 1, &rbx=v59) /* arguments inferred */;
    } else {
        v59 = 0xc;
        v60 = (uint64_t)&g_5330f8;
    }
    uint64_t v61 = v1 - 0x108;
    *(uint64_t*)v61 = v59;
    uint64_t v62 = v1 - 0xf8;
    *(uint64_t*)v62 = v60;
    uint64_t v63 = v1 - 0x48;
    *(uint128_t*)v63 = unknown_xmm15_4fff77;
    uint64_t v64 = v1 - 0x38;
    *(uint128_t*)v64 = unknown_xmm15_4fff77;
    uint64_t v65 = v1 - 0x28;
    *(uint128_t*)v65 = unknown_xmm15_4fff77;
    uint64_t v66 = v1 - 0x18;
    *(uint128_t*)v66 = unknown_xmm15_4fff77;
    *(uint64_t*)v63 = (uint64_t)&g_514e40;
    *(uint64_t*)(v1 - 0x40) = (uint64_t)*(uint8_t*)v11 * 8 + 0x612100;
    uint64_t v67 = runtime_convTstring(*(uint64_t*)v40, *(uint64_t*)v41, *(uint64_t*)v40) /* arguments inferred */;
    *(uint64_t*)v64 = (uint64_t)&g_50e5c0;
    *(uint64_t*)(v1 - 0x30) = v67;
    uint64_t v68 = runtime_convTstring(*(uint64_t*)v25, *(uint64_t*)v26, (uint64_t)&g_50e5c0) /* arguments inferred */;
    *(uint64_t*)v65 = (uint64_t)&g_50e5c0;
    *(uint64_t*)(v1 - 0x20) = v68;
    uint64_t v69 = runtime_convTstring(*(uint64_t*)v62, *(uint64_t*)v61, (uint64_t)&g_50e5c0) /* arguments inferred */;
    *(uint64_t*)v66 = (uint64_t)&g_50e5c0;
    *(uint64_t*)(v1 - 0x10) = v69;
    uint64_t v70 = fmt_Sprintf(&g_5344f1, 0x10, v63, 4, 4) /* arguments inferred */;
    return tx2_internal_logg___Logger__Info(*(uint64_t*)v10, v70) /* arguments inferred */;
}
