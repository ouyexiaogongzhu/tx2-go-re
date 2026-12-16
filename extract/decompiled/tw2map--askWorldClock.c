// assumes: go_internal_amd64 at 18 calls with inferred arguments; 2 stores overwritten before any read not shown; the return value is not shown: every call in the image (2 sites) overwrites the result registers before reading them
void main_askWorldClock(uint64_t rax, uint64_t rbx) {
    uint64_t v6, v19, v21;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    while (true) {
        v6 = v1 - 0xd0;
        if (v6 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_af420f + 8);
        v5 = *(uint64_t*)(unknown_rsp_af420f + 0x10);
        v1 = unknown_rsp_af420f;
        v2 = unknown_r14_af420f;
        v3 = unknown_rbp_af420f;
    }
    uint64_t v7 = v1 - 8;
    *(uint64_t*)v7 = v3;
    if (v4 == 0) return;
    uint64_t v8 = v1 - 0xf8;
    *(uint64_t*)v8 = v5;
    uint64_t v9 = v1 + 8;
    *(uint64_t*)v9 = v4;
    uint64_t v11;
    uint64_t v12;
    uint64_t v10 = tx2_internal_cluster___Node__ServiceOf(v4, 6, &rbx=v11, &rcx=v12) /* arguments inferred */;
    if (v11 == 0) {
        tx2_internal_logg___Logger__Info(*(uint64_t*)v8, &g_c13bca, 0xa7) /* arguments inferred */;
        return;
    }
    uint64_t v13 = v1 - 0xa8;
    uint64_t v14 = v1 - 0x160;
    *(uint64_t*)v14 = v7;
    uint64_t v16;
    uint64_t v15 = sub_46589a(v10, &rbx=v16) /* arguments inferred */;
    uint64_t v17 = *(uint64_t*)v14;
    uint64_t v18 = ((uint32_t)(uint64_t)((int64_t)(0 - (v12 - 1)) >> 63) & 0x50) + v15;
    if (v16 != 1) {
        v19 = 0;
        while (true) {
            uint64_t v20 = v1 - 0x58;
            *(uint64_t*)v14 = v17;
            v21 = sub_46589a(v19) /* arguments inferred */;
            v17 = *(uint64_t*)v14;
            uint32_t v22 = *(uint32_t*)v20;
            if (*(uint32_t*)v13 > v22) {
                *(uint64_t*)v14 = v17;
                v21 = sub_46589a(v21, v22, v18, v13, v20) /* arguments inferred */;
                v17 = *(uint64_t*)v14;
            }
            v19 = v21 + 1;
            if ((int64_t)v19 >= (int64_t)(v16 - 1)) break;
            v18 = v18 + 0x50;
        }
    }
    uint32_t v23 = tx2_internal_cluster___Node__ID(*(uint64_t*)v9) /* arguments inferred */;
    uint64_t v24 = v1 - 0x10c;
    *(uint32_t*)v24 = v23;
    uint64_t v25 = v1 - 0x110;
    *(uint32_t*)v25 = *(uint32_t*)v13;
    uint64_t v26 = runtime_makeslice(&g_b2b580, 0, 0xc) /* arguments inferred */;
    uint64_t v27 = v1 - 0xe0;
    uint64_t v28 = v1 - 0xd8;
    *(uint128_t*)v28 = unknown_xmm15_af3f74;
    *(uint64_t*)v27 = v26;
    *(uint64_t*)v6 = 0xc;
    *(uint64_t*)v28 = 1;
    *(uint8_t*)v26 = 0x40;
    uint64_t v29 = *(uint64_t*)v28;
    uint64_t v30 = *(uint64_t*)v27;
    uint64_t v31 = v29 + 4;
    if (*(uint64_t*)v6 < v31) {
        uint64_t v32;
        v30 = runtime_growslice(&g_b2b580, v30, v29, *(uint64_t*)v6, v31, &rbx=v29, &rcx=v32) /* arguments inferred */;
        *(uint64_t*)v6 = v32;
        *(uint64_t*)v27 = v30;
    }
    *(uint64_t*)v28 = v29 + 4;
    *(uint32_t*)(v30 + v29) = __byte_swap_lane_bits32_32(*(uint32_t*)v25);
    uint64_t v33 = *(uint64_t*)v28;
    uint64_t v34 = *(uint64_t*)v27;
    uint64_t v35 = v33 + 4;
    if (*(uint64_t*)v6 < v35) {
        uint64_t v36;
        v34 = runtime_growslice(&g_b2b580, v34, v33, *(uint64_t*)v6, v35, &rbx=v33, &rcx=v36) /* arguments inferred */;
        *(uint64_t*)v6 = v36;
        *(uint64_t*)v27 = v34;
    }
    *(uint64_t*)v28 = v33 + 4;
    *(uint32_t*)(v34 + v33) = __byte_swap_lane_bits32_32(*(uint32_t*)v24);
    uint64_t v38;
    uint64_t v37 = tx2_internal_cluster___Node__Send(*(uint64_t*)v9, *(uint64_t*)v27, *(uint64_t*)v28, *(uint64_t*)v6, &rbx=v38) /* arguments inferred */;
    if (v37 == 0) {
        uint64_t v39 = v1 - 0xc8;
        *(uint128_t*)v39 = unknown_xmm15_af4064;
        uint64_t v40 = v1 - 0xb8;
        *(uint128_t*)v40 = unknown_xmm15_af4064;
        uint64_t v41 = runtime_convTstring(*(uint64_t*)(v1 - 0xa0), *(uint64_t*)(v1 - 0x98)) /* arguments inferred */;
        *(uint64_t*)v39 = (uint64_t)&g_b2b340;
        *(uint64_t*)(v1 - 0xc0) = v41;
        uint64_t v42 = runtime_convT32(*(uint32_t*)v13) /* arguments inferred */;
        *(uint64_t*)v40 = (uint64_t)&g_b2b500;
        *(uint64_t*)(v1 - 0xb0) = v42;
        uint64_t v43 = fmt_Sprintf(&g_bf853f, 0x50, v39, 2, 2) /* arguments inferred */;
        tx2_internal_logg___Logger__Info(*(uint64_t*)v8, v43) /* arguments inferred */;
        return;
    }
    *(uint64_t*)(v1 - 0x100) = v38;
    *(uint64_t*)(v1 - 0x108) = v37;
    uint64_t v44 = v1 - 0xf0;
    *(uint128_t*)v44 = unknown_xmm15_af4064;
    uint64_t v45 = runtime_convT32(*(uint32_t*)v13) /* arguments inferred */;
    *(uint64_t*)v44 = (uint64_t)&g_b2b500;
    *(uint64_t*)(v1 - 0xe8) = v45;
    uint64_t v46 = fmt_Sprintf(&g_bf1c4c, 0x44, v44, 1, 1) /* arguments inferred */;
    tx2_internal_logg___Logger__Error(*(uint64_t*)v8, v46) /* arguments inferred */;
}
