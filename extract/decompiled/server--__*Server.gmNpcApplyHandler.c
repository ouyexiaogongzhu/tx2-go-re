struct s_a18100_1 {
    uint8_t pad_0[0x40];
    uint64_t field_40;
    uint64_t field_48;
};
struct s_a18100_2 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
struct s_a18100_3 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
};
struct s_a18100_4 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
};
struct s_a18100_5 {
    uint64_t field_0;
    uint8_t pad_8[0x40];
    uint8_t field_48;
};
// assumes: go_internal_amd64 at 37 calls with inferred arguments
uint64_t tx2_internal_server___Server__gmNpcApplyHandler(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    extern uint32_t g_19d7cc0;
    uint64_t v37, v40, v41, v45, v46, v50, v51;
    struct s_a18100_2 *v38;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rcx;
    uint64_t v6 = rdi;
    uint64_t v7 = rax;
    while (v1 - 0x1f0 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v7;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v5;
        *(uint64_t*)(v1 + 0x20) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v7 = *(uint64_t*)(unknown_rsp_a188f9 + 8);
        v4 = *(uint64_t*)(unknown_rsp_a188f9 + 0x10);
        v5 = *(uint64_t*)(unknown_rsp_a188f9 + 0x18);
        v6 = *(uint64_t*)(unknown_rsp_a188f9 + 0x20);
        v1 = unknown_rsp_a188f9;
        v2 = unknown_r14_a188f9;
        v3 = unknown_rbp_a188f9;
    }
    uint64_t v8 = v1 - 8;
    *(uint64_t*)v8 = v3;
    *(uint64_t*)(v1 + 0x10) = v4;
    uint64_t v9 = v1 - 0x158;
    *(uint64_t*)v9 = v4;
    uint64_t v10 = v1 + 0x18;
    *(uint64_t*)v10 = v5;
    uint32_t *v11 = *(uint32_t **)v6;
    if (*(uint64_t*)(v6 + 8) != 4 || *v11 != 0x54534f50) {
        *(uint64_t*)(v1 - 0x280) = v8;
        sub_465630(v7, v4, v5, v1 - 0xf8) /* arguments inferred */;
        *(uint64_t*)(v1 - 0xc0) = (uint64_t)&g_cdc200;
        *(uint64_t*)(v1 - 0xb8) = 0xe;
        uint64_t v12 = runtime_convT(&g_ca5e60, v1 - 0xc8, (uint64_t)&g_cdc200) /* arguments inferred */;
        return tx2_internal_server_gmWriteJSON(*(uint64_t*)v9, *(uint64_t*)v10, 0x195, &g_ca5e60, v12) /* arguments inferred */;
    }
    uint64_t v13 = v1 + 0x20;
    *(uint64_t*)v13 = v6;
    uint64_t v14 = v1 + 8;
    *(uint64_t*)v14 = v7;
    uint64_t v15 = runtime_newobject(&g_cade20, v4, v5, v6) /* arguments inferred */;
    uint64_t v16 = v1 - 0x150;
    *(uint64_t*)v16 = v15;
    struct s_a18100_1 *v17 = (struct s_a18100_1 *)*(uint64_t*)v13;
    uint64_t v18 = v1 - 0x178;
    *(uint64_t*)v18 = v17->field_48;
    uint64_t v19 = v1 - 0x1c0;
    *(uint64_t*)v19 = v17->field_40;
    uint64_t *v20 = (uint64_t *)runtime_newobject(&g_c970e0) /* arguments inferred */;
    *v20 = *(uint64_t*)v9;
    if (g_19d7cc0 != 0) {
        v20 = (uint64_t *)runtime_gcWriteBarrierDX(v20) /* arguments inferred */;
    } else {
        v20[1] = *(uint64_t*)v10;
    }
    v20[2] = *(uint64_t*)v19;
    if (g_19d7cc0 != 0) {
        v20 = (uint64_t *)runtime_gcWriteBarrierSI(v20) /* arguments inferred */;
    } else {
        v20[3] = *(uint64_t*)v18;
    }
    uint64_t v21 = v1 - 0x160;
    *(uint64_t*)v21 = (uint64_t)v20;
    v20[4] = 0x10000;
    uint64_t v22;
    uint64_t v23 = runtime_convI2I(&g_c65060, &g_1013338, &rbx=v22) /* arguments inferred */;
    uint64_t v24 = v1 - 0x168;
    *(uint64_t*)v24 = v23;
    uint64_t v25 = runtime_newobject(&g_caeaa0, /*?*/ v22) /* arguments inferred */;
    *(uint64_t*)v25 = *(uint64_t*)v24;
    if (g_19d7cc0 != 0) {
        v25 = runtime_gcWriteBarrierDX(v25) /* arguments inferred */;
    } else {
        *(uint64_t*)(v25 + 8) = *(uint64_t*)v21;
    }
    uint64_t v26 = encoding_json___Decoder__Decode(v25, &g_c366c0, *(uint64_t*)v16) /* arguments inferred */;
    if (v26 != 0) {
        *(uint64_t*)(v1 - 0x280) = v8;
        sub_46599a(v26) /* arguments inferred */;
        uint64_t v27 = runtime_convT(&g_ca5e60, v1 - 0xc8) /* arguments inferred */;
        return tx2_internal_server_gmWriteJSON(*(uint64_t*)v9, *(uint64_t*)v10, 0x190, &g_ca5e60, v27) /* arguments inferred */;
    }
    struct s_a18100_3 *v28 = (struct s_a18100_3 *)*(uint64_t*)v16;
    if ((int64_t)v28->field_0 <= 0) {
        *(uint64_t*)(v1 - 0x280) = v8;
        sub_46599a(v26) /* arguments inferred */;
        uint64_t v29 = runtime_convT(&g_ca5e60, v1 - 0xc8, v28) /* arguments inferred */;
        return tx2_internal_server_gmWriteJSON(*(uint64_t*)v9, *(uint64_t*)v10, 0x190, &g_ca5e60, v29) /* arguments inferred */;
    }
    uint64_t v30 = v1 - 0x148;
    *(uint128_t*)v30 = unknown_xmm15_a18309;
    uint64_t v31 = v1 - 0x138;
    *(uint128_t*)v31 = unknown_xmm15_a18309;
    uint64_t v32 = v1 - 0x128;
    *(uint128_t*)v32 = unknown_xmm15_a18309;
    uint64_t v33 = v28->field_10;
    *(uint64_t*)v30 = v28->field_8;
    uint64_t v34 = v1 - 0x140;
    *(uint64_t*)v34 = v33;
    *(uint64_t*)v31 = v28->field_18;
    uint64_t v35 = v1 - 0x130;
    *(uint64_t*)v35 = v28->field_20;
    *(uint64_t*)v32 = v28->field_28;
    uint64_t v36 = v28->field_30;
    if (v36 != 0) {
        if (v28->field_38 == 0 || v28->field_40 == 0) {
            *(uint64_t*)(v1 - 0x280) = v8;
            sub_46599a(v26) /* arguments inferred */;
            v37 = runtime_convT(&g_ca5e60, v1 - 0xc8, v28) /* arguments inferred */;
            return tx2_internal_server_gmWriteJSON(*(uint64_t*)v9, *(uint64_t*)v10, 0x190, &g_ca5e60, v37) /* arguments inferred */;
        }
        v38 = (struct s_a18100_2 *)runtime_newobject(&g_c46860) /* arguments inferred */;
        v28 = (struct s_a18100_3 *)*(uint64_t*)v16;
        v38->field_0 = *(uint64_t*)(v28->field_30);
        v38->field_8 = *(uint64_t*)(v28->field_38);
        v38->field_10 = *(uint64_t*)(v28->field_40);
        *(uint64_t*)(v1 - 0x120) = (uint64_t)v38;
    } else if (v28->field_38 == 0) {
        if (v28->field_40 != 0) {
            if (v36 == 0 || v28->field_38 == 0 || v28->field_40 == 0) {
                *(uint64_t*)(v1 - 0x280) = v8;
                sub_46599a(v26) /* arguments inferred */;
                v37 = runtime_convT(&g_ca5e60, v1 - 0xc8, v28) /* arguments inferred */;
                return tx2_internal_server_gmWriteJSON(*(uint64_t*)v9, *(uint64_t*)v10, 0x190, &g_ca5e60, v37) /* arguments inferred */;
            }
            v38 = (struct s_a18100_2 *)runtime_newobject(&g_c46860) /* arguments inferred */;
            v28 = (struct s_a18100_3 *)*(uint64_t*)v16;
            v38->field_0 = *(uint64_t*)(v28->field_30);
            v38->field_8 = *(uint64_t*)(v28->field_38);
            v38->field_10 = *(uint64_t*)(v28->field_40);
            *(uint64_t*)(v1 - 0x120) = (uint64_t)v38;
        }
    } else {
        if (v36 == 0 || v28->field_38 == 0 || v28->field_40 == 0) {
            *(uint64_t*)(v1 - 0x280) = v8;
            sub_46599a(v26) /* arguments inferred */;
            v37 = runtime_convT(&g_ca5e60, v1 - 0xc8, v28) /* arguments inferred */;
            return tx2_internal_server_gmWriteJSON(*(uint64_t*)v9, *(uint64_t*)v10, 0x190, &g_ca5e60, v37) /* arguments inferred */;
        }
        v38 = (struct s_a18100_2 *)runtime_newobject(&g_c46860) /* arguments inferred */;
        v28 = (struct s_a18100_3 *)*(uint64_t*)v16;
        v38->field_0 = *(uint64_t*)(v28->field_30);
        v38->field_8 = *(uint64_t*)(v28->field_38);
        v38->field_10 = *(uint64_t*)(v28->field_40);
        *(uint64_t*)(v1 - 0x120) = (uint64_t)v38;
    }
    uint64_t *v39 = v28->field_18;
    if (v39 != 0) {
        v40 = runtime_convT64(*v39) /* arguments inferred */;
        v28 = (struct s_a18100_3 *)*(uint64_t*)v16;
        v41 = (uint64_t)&g_c42360;
    } else {
        v40 = (uint64_t)&g_10111a0;
        v41 = (uint64_t)&g_c42c20;
    }
    uint64_t v42 = v1 - 0x180;
    *(uint64_t*)v42 = v40;
    uint64_t v43 = v1 - 0x1c8;
    *(uint64_t*)v43 = v41;
    uint64_t *v44 = v28->field_20;
    if (v44 != 0) {
        v45 = runtime_convT64(*v44, v44, v28) /* arguments inferred */;
        v28 = (struct s_a18100_3 *)*(uint64_t*)v16;
        v41 = *(uint64_t*)v43;
        v46 = (uint64_t)&g_c42360;
    } else {
        v46 = (uint64_t)&g_c42c20;
        v45 = (uint64_t)&g_10111a0;
    }
    uint64_t v47 = v1 - 0x188;
    *(uint64_t*)v47 = v45;
    uint64_t v48 = v1 - 0x1d0;
    *(uint64_t*)v48 = v46;
    uint64_t *v49 = v28->field_28;
    if (v49 != 0) {
        v41 = runtime_convT64(*v49, v46, v28) /* arguments inferred */;
        v28 = (struct s_a18100_3 *)*(uint64_t*)v16;
        v50 = (uint64_t)&g_c415a0;
        v51 = v41;
    } else {
        v50 = (uint64_t)&g_c42c20;
        v51 = (uint64_t)&g_10111a0;
    }
    uint64_t v52 = v1 - 0x190;
    *(uint64_t*)v52 = v51;
    uint64_t v53 = v1 - 0x1d8;
    *(uint64_t*)v53 = v50;
    uint64_t v54 = v1 - 0x120;
    uint64_t v55 = v1 - 0x1b8;
    *(uint64_t*)v55 = *(uint64_t*)v54;
    uint64_t v56 = v1 - 0x78;
    uint64_t v57 = v1 - 0x280;
    *(uint64_t*)v57 = v8;
    sub_465626(v41) /* arguments inferred */;
    uint64_t v58 = v28->field_0;
    uint64_t v59 = *(uint64_t*)v57;
    uint64_t v60 = runtime_convT64(v58, v58, v28) /* arguments inferred */;
    *(uint64_t*)v56 = (uint64_t)&g_c42360;
    *(uint64_t*)(v1 - 0x70) = v60;
    struct s_a18100_4 *v61 = (struct s_a18100_4 *)*(uint64_t*)v16;
    uint64_t v62 = runtime_convTstring(v61->field_8, v61->field_10, v61) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x68) = (uint64_t)&g_c42c20;
    *(uint64_t*)(v1 - 0x60) = v62;
    *(uint64_t*)(v1 - 0x58) = *(uint64_t*)v43;
    *(uint64_t*)(v1 - 0x50) = *(uint64_t*)v42;
    *(uint64_t*)(v1 - 0x48) = *(uint64_t*)v48;
    *(uint64_t*)(v1 - 0x40) = *(uint64_t*)v47;
    *(uint64_t*)(v1 - 0x38) = *(uint64_t*)v53;
    *(uint64_t*)(v1 - 0x30) = *(uint64_t*)v52;
    *(uint64_t*)(v1 - 0x28) = (uint64_t)&g_c40d60;
    *(uint64_t*)(v1 - 0x20) = (uint64_t)(*(uint64_t*)v55 != 0) * 8 + 0x1401900;
    uint64_t v63 = *(uint8_t*)(*(uint64_t*)v16 + 0x48);
    *(uint64_t*)(v1 - 0x18) = (uint64_t)&g_c40d60;
    *(uint64_t*)(v1 - 0x10) = v63 * 8 + 0x1401900;
    uint64_t v64 = fmt_Sprintf(&g_d3a9f8, 0x63, v56, 7, 7) /* arguments inferred */;
    tx2_internal_server___Server__gmNoteWrite(*(uint64_t*)v14, v64) /* arguments inferred */;
    struct s_a18100_5 *v65 = (struct s_a18100_5 *)*(uint64_t*)v16;
    uint64_t v66 = tx2_internal_server___Server__gmNpcApply(*(uint64_t*)v14, v65->field_0, *(uint64_t*)v30, *(uint64_t*)v34, *(uint64_t*)v31, *(uint64_t*)v35, *(uint64_t*)v32, *(uint64_t*)v54, v65->field_48) /* arguments inferred */;
    *(uint64_t*)v57 = v59;
    uint64_t v67 = sub_46599a(v66) /* arguments inferred */;
    uint64_t v68 = *(uint64_t*)v57;
    *(uint64_t*)v55 = *(uint8_t*)(v1 - 0x118);
    uint64_t v69 = *(uint64_t*)(*(uint64_t*)v14);
    if (v69 != 0) {
        uint64_t v70 = v1 - 0x170;
        *(uint64_t*)v70 = v69;
        uint64_t v71;
        uint64_t v72;
        uint64_t v74;
        uint64_t v73 = runtime_concatstring2(v1 - 0x1b0, &g_cedc1f, 0x17, *(uint64_t*)(v1 - 0x110), *(uint64_t*)(v1 - 0x108), &rbx=v71, &rdi=v72, &rsi=v74) /* arguments inferred */;
        v67 = tx2_internal_logg___Logger__Info(*(uint64_t*)v70, v73, /*?*/ v71, /*?*/ v72, /*?*/ v74) /* arguments inferred */;
    }
    *(uint64_t*)v57 = v68;
    sub_46599a(v67) /* arguments inferred */;
    uint64_t v75 = runtime_convT(&g_ca5e60, v1 - 0xc8) /* arguments inferred */;
    return tx2_internal_server_gmWriteJSON(*(uint64_t*)v9, *(uint64_t*)v10, (uint64_t)(*(uint64_t*)v55 != 0 ? 0xc8 : 0x190), &g_ca5e60, v75) /* arguments inferred */;
}
