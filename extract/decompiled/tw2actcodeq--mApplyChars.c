// assumes: go_internal_amd64 at 25 calls with inferred arguments
uint64_t main_mApplyChars() {
    extern uint32_t g_bf6488, g_bf65c8, g_bf69a0;
    extern uint64_t g_ba0a08, g_ba0a00, g_b9ffc8, g_b9ffc0, g_ba0a10, g_ba09e8, g_ba09f0, g_ba09e0, g_bf6570, g_b9f1b0, g_bf6618;
    uint64_t v4, v21, v26, v27, v52, v53, v61, v62, v77;
    flags_t v25;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    while (true) {
        v4 = v1 - 0x178;
        if (v4 > *(uint64_t*)(v2 + 0x10)) break;
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_62d7c5;
        v2 = unknown_r14_62d7c5;
        v3 = unknown_rbp_62d7c5;
    }
    uint64_t v5 = v1 - 8;
    *(uint64_t*)v5 = v3;
    g_bf6488 = 0;
    uint32_t v6 = g_bf65c8;
    bool v7 = v6 == 0;
    uint64_t v8 = v7 ? 0 : (uint64_t)v6;
    g_bf65c8 = v7 ? 1 : v6;
    if (!v7) v8 = sync___Mutex__lockSlow(&g_bf65c8) /* arguments inferred */;
    uint64_t v9 = g_ba0a08;
    uint64_t v10 = v1 - 0x1b0;
    *(uint64_t*)v10 = v9;
    uint64_t v11 = g_ba0a00;
    uint64_t v12 = v1 - 0x138;
    *(uint64_t*)v12 = v11;
    uint64_t v13 = g_b9ffc8;
    uint64_t v14 = g_b9ffc0;
    uint64_t v15 = g_ba0a10;
    uint32_t v16 = g_bf65c8;
    g_bf65c8 = v16 - 1;
    uint32_t v17 = v16 - 1;
    if (v17 != 0) {
        uint64_t v18 = v1 - 0x130;
        *(uint64_t*)v18 = v14;
        uint64_t v19 = v1 - 0x1a8;
        *(uint64_t*)v19 = v15;
        uint64_t v20 = v1 - 0x1a0;
        *(uint64_t*)v20 = v13;
        v8 = sync___Mutex__unlockSlow(&g_bf65c8, v17) /* arguments inferred */;
        v13 = *(uint64_t*)v20;
        v14 = *(uint64_t*)v18;
        v9 = *(uint64_t*)v10;
        v11 = *(uint64_t*)v12;
        v15 = *(uint64_t*)v19;
    }
    if (v13 != 0) {
        v21 = runtime_concatstring2(v4, &g_69805a, 9, v14, v13, v9, v11, v15) /* arguments inferred */;
        if (g_bf6618 == 0) return v21;
        return main_setText(g_bf6618, v21) /* arguments inferred */;
    }
    g_ba09e8 = v9;
    g_ba09f0 = v15;
    if (g_bf69a0 != 0) {
        runtime_gcWriteBarrierR9(v8) /* arguments inferred */;
    } else {
        g_ba09e0 = v11;
    }
    uint64_t v22 = v1 - 0x190;
    *(uint64_t*)v22 = g_bf6570;
    uint64_t *v23 = (uint64_t *)runtime_newobject(&g_64faa0) /* arguments inferred */;
    *v23 = *(uint64_t*)v22;
    v23[1] = 0x1009;
    *(uint128_t*)(v23 + 2 /* 0x10 bytes */) = unknown_xmm15_62d32e;
    syscall___LazyProc__Call(g_b9f1b0, v23, 4, 4) /* arguments inferred */;
    uint64_t v24 = *(uint64_t*)v10;
    if (v24 == 0) {
        v25 = __flags_x86_logic_and64(v24, v24);
    } else {
        v26 = *(uint64_t*)v12;
        v27 = 0;
        while (true) {
            uint64_t v28 = v1 - 0x198;
            *(uint64_t*)v28 = v27;
            uint64_t v29 = v1 - 0x118;
            *(uint64_t*)v29 = v26;
            uint64_t v30 = *(uint64_t*)v26;
            uint64_t v31 = v1 - 0xc0;
            *(uint64_t*)v31 = v30;
            uint64_t v32 = v1 - 0xb8;
            uint64_t v33 = v1 - 0x208;
            *(uint64_t*)v33 = v5;
            sub_46379a(v24, v30, v26, v32, v26 + 8) /* arguments inferred */;
            uint64_t v34 = *(uint64_t*)v33;
            uint64_t v35 = v1 - 0x100;
            *(uint128_t*)v35 = unknown_xmm15_62d4ad;
            uint64_t v36 = runtime_convT64(*(uint64_t*)(v1 - 0xb0)) /* arguments inferred */;
            *(uint64_t*)v35 = (uint64_t)&g_64d180;
            *(uint64_t*)(v1 - 0xf8) = v36;
            uint64_t v38;
            uint64_t v37 = fmt_Sprint(v35, 1, 1, &rbx=v38) /* arguments inferred */;
            uint64_t v39 = v1 - 0x120;
            *(uint64_t*)v39 = v37;
            uint64_t v40 = v1 - 0x180;
            *(uint64_t*)v40 = v38;
            uint64_t v41 = v1 - 0x110;
            *(uint128_t*)v41 = unknown_xmm15_62d4f3;
            uint64_t v42 = runtime_convT64(*(uint64_t*)(v1 - 0xa8)) /* arguments inferred */;
            *(uint64_t*)v41 = (uint64_t)&g_64d180;
            *(uint64_t*)(v1 - 0x108) = v42;
            uint64_t v44;
            uint64_t v43 = fmt_Sprint(v41, 1, 1, &rbx=v44) /* arguments inferred */;
            uint64_t v45 = v1 - 0x128;
            *(uint64_t*)v45 = v43;
            uint64_t v46 = v1 - 0x188;
            *(uint64_t*)v46 = v44;
            uint64_t v47 = *(uint64_t*)(v1 - 0xa0);
            uint64_t v48 = v1 - 0x140;
            *(uint64_t*)v48 = v47;
            uint64_t v49 = *(uint64_t*)(v1 - 0x98);
            uint64_t v50 = v1 - 0x1b8;
            *(uint64_t*)v50 = v49;
            uint64_t v51;
            strings_TrimSpace(v47, v49, v47, &rbx=v51) /* arguments inferred */;
            if (v51 != 0) {
                v52 = *(uint64_t*)v50;
                v53 = *(uint64_t*)v48;
            } else {
                v52 = 3;
                v53 = (uint64_t)&g_696bf8;
            }
            uint64_t v54 = v1 - 0x1c8;
            *(uint64_t*)v54 = v52;
            uint64_t v55 = v1 - 0x150;
            *(uint64_t*)v55 = v53;
            uint64_t v56 = *(uint64_t*)(v1 - 0x90);
            uint64_t v57 = v1 - 0x148;
            *(uint64_t*)v57 = v56;
            uint64_t v58 = *(uint64_t*)(v1 - 0x88);
            uint64_t v59 = v1 - 0x1c0;
            *(uint64_t*)v59 = v58;
            uint64_t v60;
            strings_TrimSpace(v56, v58, v53, &rbx=v60) /* arguments inferred */;
            if (v60 != 0) {
                v61 = *(uint64_t*)v59;
                v62 = *(uint64_t*)v57;
            } else {
                v61 = 3;
                v62 = (uint64_t)&g_696bf8;
            }
            uint64_t v63 = v1 - 0x1d0;
            *(uint64_t*)v63 = v61;
            uint64_t v64 = v1 - 0x158;
            *(uint64_t*)v64 = v62;
            uint64_t v65 = v1 - 0xf0;
            *(uint128_t*)v65 = unknown_xmm15_62d5cd;
            uint64_t v66 = v1 - 0xe0;
            *(uint128_t*)v66 = unknown_xmm15_62d5cd;
            uint64_t v67 = v1 - 0xd0;
            *(uint128_t*)v67 = unknown_xmm15_62d5cd;
            uint64_t v68 = runtime_convT64(*(uint64_t*)(v1 - 0x80)) /* arguments inferred */;
            *(uint64_t*)v65 = (uint64_t)&g_64c500;
            *(uint64_t*)(v1 - 0xe8) = v68;
            uint64_t v69 = runtime_convT64(*(uint64_t*)(v1 - 0x78)) /* arguments inferred */;
            *(uint64_t*)v66 = (uint64_t)&g_64c500;
            *(uint64_t*)(v1 - 0xd8) = v69;
            uint64_t v70 = runtime_convT64(*(uint64_t*)(v1 - 0x70)) /* arguments inferred */;
            *(uint64_t*)v67 = (uint64_t)&g_64c500;
            *(uint64_t*)(v1 - 0xc8) = v70;
            uint64_t v71 = fmt_Sprintf(&g_699722, 0xe, v65, 3, 3) /* arguments inferred */;
            uint64_t v72 = v1 - 0x68;
            *(uint64_t*)v33 = v34;
            uint64_t v74;
            uint64_t v73 = sub_46342b(v71, &rbx=v74) /* arguments inferred */;
            v5 = *(uint64_t*)v33;
            *(uint64_t*)v72 = *(uint64_t*)v31;
            *(uint64_t*)(v1 - 0x60) = *(uint64_t*)v32;
            *(uint64_t*)(v1 - 0x58) = *(uint64_t*)v39;
            *(uint64_t*)(v1 - 0x50) = *(uint64_t*)v40;
            *(uint64_t*)(v1 - 0x48) = *(uint64_t*)v45;
            *(uint64_t*)(v1 - 0x40) = *(uint64_t*)v46;
            *(uint64_t*)(v1 - 0x38) = *(uint64_t*)v55;
            *(uint64_t*)(v1 - 0x30) = *(uint64_t*)v54;
            *(uint64_t*)(v1 - 0x28) = *(uint64_t*)v64;
            *(uint64_t*)(v1 - 0x20) = *(uint64_t*)v63;
            *(uint64_t*)(v1 - 0x18) = v73;
            *(uint64_t*)(v1 - 0x10) = v74;
            main_lvInsertRow(g_bf6570, *(uint64_t*)v28, v72, 6, 6) /* arguments inferred */;
            v27 = *(uint64_t*)v28 + 1;
            v24 = *(uint64_t*)v10;
            if ((int64_t)v24 <= (int64_t)v27) break;
            v26 = *(uint64_t*)v29 + 0x58;
        }
        v25 = __flags_x86_logic_and64(v24, v24);
    }
    if (__x86_cond_ne(v25)) {
        uint64_t v75 = v1 - 0x110;
        *(uint128_t*)v75 = unknown_xmm15_62d360;
        uint64_t v76 = runtime_convT64(v24) /* arguments inferred */;
        *(uint64_t*)v75 = (uint64_t)&g_64d180;
        *(uint64_t*)(v1 - 0x108) = v76;
        v77 = fmt_Sprintf(&g_6a7f8b, 0x33, v75, 1, 1) /* arguments inferred */;
        if (g_bf6618 == 0) return v77;
        return main_setText(g_bf6618, v77) /* arguments inferred */;
    }
    uint64_t v78 = g_bf6618;
    if (v78 == 0) return v78;
    return main_setText(v78, &g_6ab2b6, 0x65) /* arguments inferred */;
}
