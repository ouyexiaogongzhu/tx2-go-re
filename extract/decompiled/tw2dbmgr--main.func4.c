struct s_77e7a0_1 {
    uint8_t pad_0[0xa0];
    uint64_t field_a0;
    uint64_t field_a8;
    uint64_t field_b0;
    uint64_t field_b8;
    uint64_t field_c0;
};
struct s_77e7a0_2 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 23 calls with inferred arguments
uint64_t main_main_func4() {
    uint64_t v5, v42, v46, v57;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdx;
    while (true) {
        v5 = v1 - 0x128;
        if (v5 > *(uint64_t*)(v2 + 0x10)) break;
        runtime_morestack(/* unknown arguments */);
        v1 = unknown_rsp_77ed80;
        v2 = unknown_r14_77ed80;
        v3 = unknown_rbp_77ed80;
        v4 = unknown_rdx_77ed80;
    }
    uint64_t v6 = v1 - 8;
    *(uint64_t*)v6 = v3;
    uint64_t v7 = v1 - 0x10;
    *(uint64_t*)v7 = 0;
    uint64_t v8 = v1 - 0x169;
    *(uint8_t*)v8 = 0;
    uint64_t v9 = *(uint64_t*)(v4 + 0x10);
    uint64_t v10 = v1 - 0xd8;
    *(uint64_t*)v10 = v9;
    uint64_t v11 = *(uint64_t*)(v4 + 0x18);
    uint64_t v12 = v1 - 0xf0;
    *(uint64_t*)v12 = v11;
    uint64_t v13 = *(uint64_t*)(v4 + 0x20);
    uint64_t v14 = v1 - 0x158;
    *(uint64_t*)v14 = v13;
    uint64_t v15 = *(uint64_t*)(v4 + 0x28);
    uint64_t v16 = v1 - 0xe0;
    *(uint64_t*)v16 = v15;
    uint64_t v17 = *(uint64_t*)(v4 + 0x30);
    uint64_t v18 = v1 - 0xe8;
    *(uint64_t*)v18 = v17;
    uint64_t v19 = *(uint64_t*)(v4 + 0x38);
    uint64_t v20 = v1 - 0x100;
    *(uint64_t*)v20 = v19;
    uint64_t v21 = v1 - 0xf8;
    *(uint64_t*)v21 = *(uint64_t*)(v4 + 8);
    uint64_t v22 = time_NewTicker(0x77359400, v11, v9, v15, v13, v17, v19) /* arguments inferred */;
    uint64_t v23 = v1 - 0x108;
    *(uint64_t*)v23 = v22;
    uint64_t v24 = v1 - 0xc0;
    *(uint128_t*)v24 = unknown_xmm15_77e833;
    *(uint64_t*)v24 = (uint64_t)main_main_func4_1 /* 0x77eda0 */;
    *(uint64_t*)(v1 - 0xb8) = v22;
    *(uint64_t*)v7 = v24;
    *(uint8_t*)v8 = 1;
    while (true) {
        uint64_t v25 = v1 - 0xb0;
        uint64_t v26 = *(uint64_t*)v22;
        *(uint128_t*)v25 = unknown_xmm15_77e833;
        uint64_t v27 = v1 - 0xa0;
        *(uint128_t*)v27 = unknown_xmm15_77e833;
        *(uint64_t*)v27 = v26;
        *(uint64_t*)v25 = *(uint64_t*)v20;
        uint64_t v28 = runtime_selectgo(v25, v1 - 0x110, 0, 0, 2, 1) /* arguments inferred */;
        if (v28 == 0) break;
        if (v28 != 1) {
            return runtime_deferreturn(v28) /* arguments inferred */;
        }
        struct s_77e7a0_1 *v29 = (struct s_77e7a0_1 *)*(uint64_t*)v21;
        uint64_t v30 = v29->field_a0;
        uint64_t v31 = v1 - 0x118;
        *(uint64_t*)v31 = v30;
        uint64_t v32 = v1 - 0x120;
        *(uint64_t*)v32 = v29->field_a8;
        uint64_t v33 = v29->field_b0;
        *(uint64_t*)v5 = v33;
        uint64_t v34 = v29->field_b8;
        uint64_t v35 = v1 - 0x130;
        *(uint64_t*)v35 = v34;
        uint64_t v36 = v29->field_c0;
        uint64_t v37 = v1 - 0x138;
        *(uint64_t*)v37 = v36;
        uint64_t v39;
        uint64_t v38;
        uint64_t v41;
        uint64_t v40;
        v42 = tx2_internal_remotedb___Server__WBufStats(v29, v33, v30, v36, v34, &rbx=v39, &rcx=v38, &rdi=v41, &rsi=v40) /* arguments inferred */;
        uint64_t v43 = v1 - 0xd0;
        *(uint128_t*)v43 = unknown_xmm15_77e938;
        struct s_77e7a0_2 *v44 = (struct s_77e7a0_2 *)*(uint64_t*)v10;
        if (v44->field_0 == 0 || v44->field_0 == (uint64_t)&g_b51803) {
            *(uint128_t*)v43 = unknown_xmm15_77e938;
        } else {
            uint64_t v45 = v44->field_8;
            *(uint64_t*)v43 = v44->field_0;
            *(uint64_t*)(v1 - 0xc8) = v45;
        }
        v46 = *(uint64_t*)(v1 - 0xc8);
        uint64_t v47 = *(uint64_t*)v43;
        if (v47 != (uint64_t)&g_7bcd20) v46 = 0;
        uint64_t v48 = v1 - 0x140;
        *(uint64_t*)v48 = v39;
        uint64_t v49 = v1 - 0x150;
        *(uint64_t*)v49 = v38;
        uint64_t v50 = v1 - 0x148;
        *(uint64_t*)v50 = v41;
        uint64_t v51 = v1 - 0x168;
        *(uint64_t*)v51 = v40;
        if (v47 == (uint64_t)&g_7bcd20 && v46 != 0) {
            uint64_t v52 = v1 - 0x160;
            *(uint64_t*)v52 = v42;
            uint64_t v53 = v1 - 0x90;
            *(uint128_t*)v53 = unknown_xmm15_77e938;
            uint64_t v54 = v1 - 0x80;
            *(uint128_t*)v54 = unknown_xmm15_77e938;
            uint64_t v55 = v1 - 0x70;
            *(uint128_t*)v55 = unknown_xmm15_77e938;
            *(uint8_t*)v53 = 4;
            *(uint64_t*)(v1 - 0x88) = *(uint64_t*)v12;
            *(uint64_t*)v54 = *(uint64_t*)v14;
            *(uint64_t*)v55 = *(uint64_t*)v31;
            tx2_internal_cluster___Node__ReportStats(v46, *(uint8_t*)v53, *(uint64_t*)v12, *(uint64_t*)v14, 0, *(uint64_t*)v31, 0, (uint64_t)&g_b51803, v46) /* arguments inferred */;
            v42 = *(uint64_t*)v52;
        }
        uint64_t v56 = *(uint64_t*)(*(uint64_t*)v16);
        *(uint64_t*)(*(uint64_t*)v16) = v56 + 1;
        uint64_t v58;
        __x86_wide_multiply_bits64_signed__rax__rdx(rax=0x8888888888888889, src=v56 + 1, &v57, &v58);
        uint64_t v59 = (uint64_t)((int64_t)(v58 + v56 + 1) >> 3) - (uint64_t)((int64_t)(v56 + 1) >> 63);
        if ((v59 << 4) - v59 == v56 + 1 && *(uint64_t*)(*(uint64_t*)v21 + 0x80) != 0) {
            uint64_t v60 = v1 - 0x60;
            uint64_t v61 = v1 - 0x1b8;
            *(uint64_t*)v61 = v6;
            sub_463110(v57) /* arguments inferred */;
            v6 = *(uint64_t*)v61;
            uint64_t v62 = runtime_convT64(v42) /* arguments inferred */;
            *(uint64_t*)v60 = (uint64_t)&g_794380;
            *(uint64_t*)(v1 - 0x58) = v62;
            uint64_t v63 = runtime_convT64(*(uint64_t*)v48) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x50) = (uint64_t)&g_794380;
            *(uint64_t*)(v1 - 0x48) = v63;
            uint64_t v64 = runtime_convT64(*(uint64_t*)v49) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x40) = (uint64_t)&g_794380;
            *(uint64_t*)(v1 - 0x38) = v64;
            uint64_t v65 = runtime_convT64(*(uint64_t*)v50) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x30) = (uint64_t)&g_794380;
            *(uint64_t*)(v1 - 0x28) = v65;
            uint64_t v66 = runtime_convT64(*(uint64_t*)v51) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x20) = (uint64_t)&g_794380;
            *(uint64_t*)(v1 - 0x18) = v66;
            uint64_t v67;
            uint64_t v69;
            uint64_t v68;
            uint64_t v70 = fmt_Sprintf(&g_7e7cef, 0x4d, v60, 5, 5, &rbx=v67, &rdi=v69, &rsi=v68) /* arguments inferred */;
            v57 = tx2_internal_logg___Logger__Info(*(uint64_t*)v18, v70, /*?*/ v67, /*?*/ v69, /*?*/ v68) /* arguments inferred */;
        }
        if ((int64_t)*(uint64_t*)v35 > 0 || (int64_t)*(uint64_t*)v37 > 0) {
            uint64_t v71 = v1 - 0x60;
            uint64_t v72 = v1 - 0x1b8;
            *(uint64_t*)v72 = v6;
            sub_463110(v57) /* arguments inferred */;
            v6 = *(uint64_t*)v72;
            uint64_t v73 = runtime_convT64(*(uint64_t*)v31) /* arguments inferred */;
            *(uint64_t*)v71 = (uint64_t)&g_794380;
            *(uint64_t*)(v1 - 0x58) = v73;
            uint64_t v74 = runtime_convT64(*(uint64_t*)v32) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x50) = (uint64_t)&g_794380;
            *(uint64_t*)(v1 - 0x48) = v74;
            uint64_t v75 = runtime_convT64(*(uint64_t*)v5) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x40) = (uint64_t)&g_794380;
            *(uint64_t*)(v1 - 0x38) = v75;
            uint64_t v76 = runtime_convT64(*(uint64_t*)v35) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x30) = (uint64_t)&g_794380;
            *(uint64_t*)(v1 - 0x28) = v76;
            uint64_t v77 = runtime_convT64(*(uint64_t*)v37) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x20) = (uint64_t)&g_794380;
            *(uint64_t*)(v1 - 0x18) = v77;
            uint64_t v78;
            uint64_t v80;
            uint64_t v79;
            uint64_t v81 = fmt_Sprintf(&g_7e7bbc, 0x4c, v71, 5, 5, &rbx=v78, &rdi=v80, &rsi=v79) /* arguments inferred */;
            tx2_internal_logg___Logger__Info(*(uint64_t*)v18, v81, /*?*/ v78, /*?*/ v80, /*?*/ v79) /* arguments inferred */;
        }
        v22 = *(uint64_t*)v23;
    }
    *(uint8_t*)v8 = 0;
    uint64_t v82 = *(uint64_t*)(*(uint64_t*)v7);
    return ((uint64_t (*)())v82)(v82) /* arguments inferred */;
}
