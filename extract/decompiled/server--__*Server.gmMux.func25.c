struct s_a08c60_1 {
    uint8_t pad_0[0x40];
    uint64_t field_40;
    uint64_t field_48;
};
struct s_a08c60_2 {
    uint8_t pad_0[0x30];
    uint8_t field_30;
    uint8_t pad_31[7];
    uint64_t field_38;
    uint64_t field_40;
};
struct s_a08c60_3 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint32_t field_18;
    uint8_t pad_1c[4];
    uint64_t field_20;
    uint64_t field_28;
    uint8_t field_30;
    uint8_t pad_31[7];
    uint64_t field_38;
    uint64_t field_40;
};
// assumes: go_internal_amd64 at 34 calls with inferred arguments
uint64_t tx2_internal_server___Server__gmMux_func25(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint32_t g_19d7cc0;
    extern uint64_t g_197e270;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    uint64_t v6 = rdx;
    uint64_t v7 = rcx;
    while (v1 - 0x210 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v7;
        runtime_morestack(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_a09362 + 8);
        v5 = *(uint64_t*)(unknown_rsp_a09362 + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_a09362 + 0x18);
        v1 = unknown_rsp_a09362;
        v2 = unknown_r14_a09362;
        v3 = unknown_rbp_a09362;
        v6 = unknown_rdx_a09362;
    }
    uint64_t v8 = v1 - 8;
    *(uint64_t*)v8 = v3;
    *(uint64_t*)(v1 + 8) = v4;
    uint64_t v9 = v1 - 0x1a0;
    *(uint64_t*)v9 = v4;
    uint64_t v10 = v1 + 0x10;
    *(uint64_t*)v10 = v5;
    uint64_t v11 = *(uint64_t*)(v6 + 0x10);
    uint64_t v12 = v1 - 0x1c8;
    *(uint64_t*)v12 = *(uint64_t*)(v6 + 8);
    uint32_t *v13 = *(uint32_t **)v7;
    if (*(uint64_t*)(v7 + 8) != 4 || *v13 != 0x54534f50) {
        *(uint64_t*)(v1 - 0x2a0) = v8;
        sub_465630(v4, v5, v7, v1 - 0x118, v11, v13) /* arguments inferred */;
        *(uint64_t*)(v1 - 0xe0) = (uint64_t)&g_cdc200;
        *(uint64_t*)(v1 - 0xd8) = 0xe;
        uint64_t v14 = runtime_convT(&g_ca94a0, v1 - 0xe8, (uint64_t)&g_cdc200) /* arguments inferred */;
        uint64_t v15 = *(uint64_t*)(*(uint64_t*)v12);
        return ((uint64_t (*)())v15)(*(uint64_t*)v9, *(uint64_t*)v10, 0x195, &g_ca94a0, v14, v15) /* arguments inferred */;
    }
    uint64_t v16 = v1 + 0x18;
    *(uint64_t*)v16 = v7;
    uint64_t v17 = v1 - 0x1c0;
    *(uint64_t*)v17 = v11;
    uint64_t v18 = runtime_newobject(&g_caa460, v5, v7) /* arguments inferred */;
    uint64_t v19 = v1 - 0x198;
    *(uint64_t*)v19 = v18;
    struct s_a08c60_1 *v20 = (struct s_a08c60_1 *)*(uint64_t*)v16;
    uint64_t v21 = v1 - 0x1b8;
    *(uint64_t*)v21 = v20->field_48;
    uint64_t v22 = v1 - 0x1e8;
    *(uint64_t*)v22 = v20->field_40;
    uint64_t *v23 = (uint64_t *)runtime_newobject(&g_c970e0) /* arguments inferred */;
    *v23 = *(uint64_t*)v9;
    if (g_19d7cc0 != 0) {
        v23 = (uint64_t *)runtime_gcWriteBarrierDX(v23) /* arguments inferred */;
    } else {
        v23[1] = *(uint64_t*)v10;
    }
    v23[2] = *(uint64_t*)v22;
    if (g_19d7cc0 != 0) {
        v23 = (uint64_t *)runtime_gcWriteBarrierSI(v23) /* arguments inferred */;
    } else {
        v23[3] = *(uint64_t*)v21;
    }
    uint64_t v24 = v1 - 0x1a8;
    *(uint64_t*)v24 = (uint64_t)v23;
    v23[4] = 0x10000;
    uint64_t v26;
    uint64_t v25 = runtime_convI2I(&g_c65060, &g_1013338, &rbx=v26) /* arguments inferred */;
    uint64_t v27 = v1 - 0x1b0;
    *(uint64_t*)v27 = v25;
    uint64_t v28 = runtime_newobject(&g_caeaa0, /*?*/ v26) /* arguments inferred */;
    *(uint64_t*)v28 = *(uint64_t*)v27;
    if (g_19d7cc0 != 0) {
        v28 = runtime_gcWriteBarrierDX(v28) /* arguments inferred */;
    } else {
        *(uint64_t*)(v28 + 8) = *(uint64_t*)v24;
    }
    uint64_t v29 = encoding_json___Decoder__Decode(v28, &g_c36740, *(uint64_t*)v19) /* arguments inferred */;
    if (v29 != 0) {
        *(uint64_t*)(v1 - 0x2a0) = v8;
        sub_46599a(v29) /* arguments inferred */;
        uint64_t v30 = runtime_convT(&g_ca94a0, v1 - 0xe8) /* arguments inferred */;
        uint64_t v31 = *(uint64_t*)(*(uint64_t*)v12);
        return ((uint64_t (*)())v31)(*(uint64_t*)v9, *(uint64_t*)v10, 0x190, &g_ca94a0, v30, v31) /* arguments inferred */;
    }
    uint64_t v32 = *(uint64_t*)(*(uint64_t*)v19);
    uint64_t v33 = v1 - 0x1e0;
    *(uint64_t*)v33 = v32;
    uint8_t v35;
    uint64_t v34 = runtime_mapaccess2_fast64(&g_c58b20, g_197e270, v32, &rbx=v35) /* arguments inferred */;
    uint64_t v36 = *(uint64_t*)v34;
    uint64_t v37 = *(uint64_t*)(v34 + 8);
    if (v35 == 0) {
        uint64_t v38 = v1 - 0x190;
        *(uint128_t*)v38 = unknown_xmm15_a08ecf;
        uint64_t v39 = runtime_convT64(*(uint64_t*)v33) /* arguments inferred */;
        *(uint64_t*)v38 = (uint64_t)&g_c42360;
        *(uint64_t*)(v1 - 0x188) = v39;
        v34 = fmt_Sprintf(&g_cd6fa4, 0xa, v38, 1, 1, &rbx=v37) /* arguments inferred */;
        v36 = v34;
    }
    uint64_t v40 = v1 - 0x1f0;
    *(uint64_t*)v40 = v37;
    uint64_t v41 = v1 - 0x1d0;
    *(uint64_t*)v41 = v36;
    uint64_t v42 = v1 - 0x98;
    uint64_t v43 = v1 - 0x2a0;
    *(uint64_t*)v43 = v8;
    sub_465619(v34) /* arguments inferred */;
    uint64_t v44 = *(uint64_t*)v43;
    uint64_t v45 = runtime_convT32(*(uint32_t*)(*(uint64_t*)v19 + 0x18)) /* arguments inferred */;
    *(uint64_t*)v42 = (uint64_t)&g_c42e20;
    *(uint64_t*)(v1 - 0x90) = v45;
    uint64_t v46 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v19)) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x88) = (uint64_t)&g_c42360;
    *(uint64_t*)(v1 - 0x80) = v46;
    uint64_t v47 = runtime_convTstring(*(uint64_t*)v41, *(uint64_t*)v40, (uint64_t)&g_c42360) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x78) = (uint64_t)&g_c42c20;
    *(uint64_t*)(v1 - 0x70) = v47;
    uint64_t v48 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v19 + 8)) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x68) = (uint64_t)&g_c42360;
    *(uint64_t*)(v1 - 0x60) = v48;
    uint64_t v49 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v19 + 0x10)) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x58) = (uint64_t)&g_c42360;
    *(uint64_t*)(v1 - 0x50) = v49;
    uint64_t v50 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v19 + 0x20)) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x48) = (uint64_t)&g_c415a0;
    *(uint64_t*)(v1 - 0x40) = v50;
    uint64_t v51 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v19 + 0x28)) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x38) = (uint64_t)&g_c415a0;
    *(uint64_t*)(v1 - 0x30) = v51;
    struct s_a08c60_2 *v52 = (struct s_a08c60_2 *)*(uint64_t*)v19;
    uint64_t v53 = v52->field_30;
    *(uint64_t*)(v1 - 0x28) = (uint64_t)&g_c40d60;
    *(uint64_t*)(v1 - 0x20) = v53 * 8 + 0x1401900;
    uint64_t v54 = runtime_convTstring(v52->field_38, v52->field_40, v52) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x18) = (uint64_t)&g_c42c20;
    *(uint64_t*)(v1 - 0x10) = v54;
    uint64_t v55 = fmt_Sprintf(&g_d3799c, 0x5f, v42, 9, 9) /* arguments inferred */;
    tx2_internal_server___Server__gmNoteWrite(*(uint64_t*)v17, v55) /* arguments inferred */;
    uint64_t v56 = v1 - 0x180;
    *(uint128_t*)v56 = unknown_xmm15_a09121;
    uint64_t v57 = v1 - 0x178;
    *(uint128_t*)v57 = unknown_xmm15_a09121;
    uint64_t v58 = v1 - 0x168;
    *(uint128_t*)v58 = unknown_xmm15_a09121;
    uint64_t v59 = v1 - 0x158;
    *(uint128_t*)v59 = unknown_xmm15_a09121;
    uint64_t v60 = v1 - 0x148;
    *(uint128_t*)v60 = unknown_xmm15_a09121;
    struct s_a08c60_3 *v61 = (struct s_a08c60_3 *)*(uint64_t*)v19;
    *(uint64_t*)v56 = v61->field_0;
    *(uint64_t*)v57 = v61->field_8;
    uint64_t v62 = v1 - 0x170;
    *(uint64_t*)v62 = v61->field_10;
    *(uint32_t*)v58 = v61->field_18;
    *(uint64_t*)(v1 - 0x160) = v61->field_20;
    *(uint64_t*)v59 = v61->field_28;
    uint64_t v63 = v1 - 0x150;
    *(uint8_t*)v63 = v61->field_30;
    uint64_t v64 = v61->field_38;
    uint64_t v65 = v61->field_40;
    *(uint64_t*)v60 = v64;
    *(uint64_t*)(v1 - 0x140) = v65;
    uint64_t v66 = tx2_internal_server___Server__gmBotSpawn(*(uint64_t*)v17, *(uint64_t*)v56, *(uint64_t*)v57, *(uint64_t*)v62, *(uint32_t*)v58, *(uint8_t*)v63, v64, v65) /* arguments inferred */;
    *(uint64_t*)v43 = v44;
    uint64_t v67 = sub_46599a(v66) /* arguments inferred */;
    uint64_t v68 = *(uint8_t*)(v1 - 0x138);
    uint64_t v69 = v1 - 0x1d8;
    *(uint64_t*)v69 = v68;
    *(uint64_t*)v43 = *(uint64_t*)v43;
    sub_46599a(v67) /* arguments inferred */;
    uint64_t v70 = runtime_convT(&g_ca94a0, v1 - 0xe8, v68) /* arguments inferred */;
    uint64_t v71 = *(uint64_t*)(*(uint64_t*)v12);
    return ((uint64_t (*)())v71)(*(uint64_t*)v9, *(uint64_t*)v10, (uint64_t)(*(uint64_t*)v69 != 0 ? 0xc8 : 0x190), &g_ca94a0, v70, v71) /* arguments inferred */;
}
