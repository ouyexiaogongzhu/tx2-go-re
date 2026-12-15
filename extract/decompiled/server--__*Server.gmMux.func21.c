struct s_a0ae00_1 {
    uint8_t pad_0[0x40];
    uint64_t field_40;
    uint64_t field_48;
};
struct s_a0ae00_2 {
    uint64_t field_0;
    uint64_t field_8;
    uint8_t pad_10[8];
    uint64_t field_18;
    uint8_t pad_20[0x18];
    uint8_t field_38;
    uint8_t pad_39[7];
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint8_t field_58;
};
struct s_a0ae00_3 {
    uint32_t field_0;
    uint16_t field_4;
    uint8_t field_6;
};
struct s_a0ae00_4 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint8_t field_28;
    uint8_t pad_29[7];
    uint64_t field_30;
    uint8_t field_38;
    uint8_t pad_39[7];
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint8_t field_58;
};
// assumes: go_internal_amd64 at 41 calls with inferred arguments
uint64_t tx2_internal_server___Server__gmMux_func21(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint32_t g_19d7cc0;
    extern uint64_t g_1015d98;
    uint64_t v40, v41, v42, v43, v44;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    uint64_t v6 = rdx;
    uint64_t v7 = rcx;
    uint128_t v8 = xmm15;
    while (v1 - 0x208 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v7;
        runtime_morestack(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_a0b696 + 8);
        v5 = *(uint64_t*)(unknown_rsp_a0b696 + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_a0b696 + 0x18);
        v1 = unknown_rsp_a0b696;
        v2 = unknown_r14_a0b696;
        v3 = unknown_rbp_a0b696;
        v6 = unknown_rdx_a0b696;
        v8 = unknown_xmm15_a0b696;
    }
    uint64_t v9 = v1 - 0x288;
    uint64_t v10 = v1 - 8;
    *(uint64_t*)v10 = v3;
    *(uint64_t*)(v1 + 8) = v4;
    uint64_t v11 = v1 + 0x10;
    *(uint64_t*)v11 = v5;
    uint64_t v12 = v1 - 0x170;
    *(uint64_t*)v12 = v4;
    uint64_t v13 = *(uint64_t*)(v6 + 0x10);
    uint64_t v14 = v1 - 0x1a0;
    *(uint64_t*)v14 = *(uint64_t*)(v6 + 8);
    uint32_t *v15 = *(uint32_t **)v7;
    if (*(uint64_t*)(v7 + 8) != 4 || *v15 != 0x54534f50) {
        uint64_t v16 = v1 - 0x70;
        *(uint128_t*)v16 = v8;
        *(uint64_t*)(v1 - 0x298) = v10;
        sub_46562b(v4, v5, v7, v1 - 0x88, v13, v15) /* arguments inferred */;
        *(uint64_t*)(v1 - 0x68) = (uint64_t)&g_cdc200;
        *(uint64_t*)(v1 - 0x60) = 0xe;
        uint64_t v17 = runtime_convT(&g_cac620, v16, (uint64_t)&g_cdc200) /* arguments inferred */;
        uint64_t v18 = *(uint64_t*)(*(uint64_t*)v14);
        return ((uint64_t (*)())v18)(*(uint64_t*)v12, *(uint64_t*)v11, 0x195, &g_cac620, v17, v18) /* arguments inferred */;
    }
    uint64_t v19 = v1 + 0x18;
    *(uint64_t*)v19 = v7;
    uint64_t v20 = v1 - 0x198;
    *(uint64_t*)v20 = v13;
    uint64_t v21 = runtime_newobject(&g_cadce0, v5, v7) /* arguments inferred */;
    uint64_t v22 = v1 - 0x168;
    *(uint64_t*)v22 = v21;
    struct s_a0ae00_1 *v23 = (struct s_a0ae00_1 *)*(uint64_t*)v19;
    uint64_t v24 = v1 - 0x190;
    *(uint64_t*)v24 = v23->field_48;
    uint64_t v25 = v1 - 0x1c0;
    *(uint64_t*)v25 = v23->field_40;
    uint64_t *v26 = (uint64_t *)runtime_newobject(&g_c970e0) /* arguments inferred */;
    *v26 = *(uint64_t*)v12;
    if (g_19d7cc0 != 0) {
        v26 = (uint64_t *)runtime_gcWriteBarrierDX(v26) /* arguments inferred */;
    } else {
        v26[1] = *(uint64_t*)v11;
    }
    v26[2] = *(uint64_t*)v25;
    if (g_19d7cc0 != 0) {
        v26 = (uint64_t *)runtime_gcWriteBarrierSI(v26) /* arguments inferred */;
    } else {
        v26[3] = *(uint64_t*)v24;
    }
    uint64_t v27 = v1 - 0x178;
    *(uint64_t*)v27 = (uint64_t)v26;
    v26[4] = 0x100000;
    uint64_t v29;
    uint64_t v28 = runtime_convI2I(&g_c65060, &g_1013338, &rbx=v29) /* arguments inferred */;
    uint64_t v30 = v1 - 0x180;
    *(uint64_t*)v30 = v28;
    uint64_t v31 = runtime_newobject(&g_caeaa0, /*?*/ v29) /* arguments inferred */;
    *(uint64_t*)v31 = *(uint64_t*)v30;
    if (g_19d7cc0 != 0) {
        v31 = runtime_gcWriteBarrierDX(v31) /* arguments inferred */;
    } else {
        *(uint64_t*)(v31 + 8) = *(uint64_t*)v27;
    }
    uint64_t v32 = encoding_json___Decoder__Decode(v31, &g_c36080, *(uint64_t*)v22) /* arguments inferred */;
    if (v32 != 0) {
        uint64_t v33 = g_1015d98;
        uint64_t v34 = v1 - 0x70;
        *(uint64_t*)v34 = v33;
        *(uint64_t*)(v1 - 0x298) = v10;
        sub_46598c(v32) /* arguments inferred */;
        uint64_t v35 = runtime_convT(&g_cac620, v34, v33) /* arguments inferred */;
        uint64_t v36 = *(uint64_t*)(*(uint64_t*)v14);
        return ((uint64_t (*)())v36)(*(uint64_t*)v12, *(uint64_t*)v11, 0x190, &g_cac620, v35, v36) /* arguments inferred */;
    }
    struct s_a0ae00_2 *v37 = (struct s_a0ae00_2 *)*(uint64_t*)v22;
    struct s_a0ae00_3 *v38 = (struct s_a0ae00_3 *)v37->field_0;
    uint64_t v39 = v37->field_8;
    if (v39 != 4) {
        if (v39 != 6) {
            if (v39 != 7 || v38->field_0 != 0x73726570 || v38->field_4 != 0x7369 || v38->field_6 != 0x74) {
                v40 = v37->field_18;
                v41 = v1 - 0x1a8;
                *(uint64_t*)v41 = v40;
                *(uint128_t*)(v1 - 0x150) = unknown_xmm15_a0b040;
                *(uint128_t*)(v1 - 0x140) = unknown_xmm15_a0b040;
                v42 = runtime_convTstring(v37->field_0, v37->field_8, v40, v39, v38) /* arguments inferred */;
                *(uint64_t*)(v1 - 0x150) = (uint64_t)&g_c42c20;
                *(uint64_t*)(v1 - 0x148) = v42;
                v43 = runtime_convT64(*(uint64_t*)v41) /* arguments inferred */;
                *(uint64_t*)(v1 - 0x140) = (uint64_t)&g_c42360;
                *(uint64_t*)(v1 - 0x138) = v43;
                v44 = fmt_Sprintf(&g_cebff8, 0x16, v1 - 0x150, 2, 2) /* arguments inferred */;
            } else {
                uint64_t v45 = v37->field_18;
                *(uint128_t*)(v1 - 0x150) = unknown_xmm15_a0b040;
                *(uint128_t*)(v1 - 0x140) = unknown_xmm15_a0b040;
                uint64_t v46 = runtime_convT64(v45) /* arguments inferred */;
                *(uint64_t*)(v1 - 0x150) = (uint64_t)&g_c42360;
                *(uint64_t*)(v1 - 0x148) = v46;
                uint64_t v47 = *(uint8_t*)(*(uint64_t*)v22 + 0x28);
                *(uint64_t*)(v1 - 0x140) = (uint64_t)&g_c40d60;
                *(uint64_t*)(v1 - 0x138) = v47 * 8 + 0x1401900;
                v44 = fmt_Sprintf(&g_d09841, 0x2b, v1 - 0x150, 2, 2) /* arguments inferred */;
            }
        } else {
            if (v38->field_0 != 0x656c6564 || v38->field_4 != 0x6574) {
                if (v38->field_0 != 0x67696568 || v38->field_4 != 0x7468) {
                    if (v38->field_0 != 0x72746170 || v38->field_4 != 0x6c6f) {
                        v40 = v37->field_18;
                        v41 = v1 - 0x1a8;
                        *(uint64_t*)v41 = v40;
                        *(uint128_t*)(v1 - 0x150) = unknown_xmm15_a0b040;
                        *(uint128_t*)(v1 - 0x140) = unknown_xmm15_a0b040;
                        v42 = runtime_convTstring(v37->field_0, v37->field_8, v40, v39, v38) /* arguments inferred */;
                        *(uint64_t*)(v1 - 0x150) = (uint64_t)&g_c42c20;
                        *(uint64_t*)(v1 - 0x148) = v42;
                        v43 = runtime_convT64(*(uint64_t*)v41) /* arguments inferred */;
                        *(uint64_t*)(v1 - 0x140) = (uint64_t)&g_c42360;
                        *(uint64_t*)(v1 - 0x138) = v43;
                        v44 = fmt_Sprintf(&g_cebff8, 0x16, v1 - 0x150, 2, 2) /* arguments inferred */;
                    } else {
                        uint64_t v48 = v1 - 0x150;
                        uint64_t v49 = v37->field_18;
                        *(uint128_t*)v48 = unknown_xmm15_a0b040;
                        uint64_t v50 = v1 - 0x140;
                        *(uint128_t*)v50 = unknown_xmm15_a0b040;
                        uint64_t v51 = runtime_convT64(v49) /* arguments inferred */;
                        *(uint64_t*)v48 = (uint64_t)&g_c42360;
                        *(uint64_t*)(v1 - 0x148) = v51;
                        uint64_t v52 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v22 + 0x30)) /* arguments inferred */;
                        *(uint64_t*)v50 = (uint64_t)&g_c415a0;
                        *(uint64_t*)(v1 - 0x138) = v52;
                        v44 = fmt_Sprintf(&g_d0b9df, 0x2d, v48, 2, 2) /* arguments inferred */;
                    }
                } else if (v37->field_58 == 0) {
                    uint64_t v53 = v1 - 0x1a8;
                    *(uint64_t*)v53 = v37->field_18;
                    uint64_t v54 = v1 - 0x150;
                    *(uint128_t*)v54 = unknown_xmm15_a0b040;
                    uint64_t v55 = v1 - 0x140;
                    *(uint128_t*)v55 = unknown_xmm15_a0b040;
                    uint64_t v56 = runtime_convT64(v37->field_50) /* arguments inferred */;
                    *(uint64_t*)v54 = (uint64_t)&g_c415a0;
                    *(uint64_t*)(v1 - 0x148) = v56;
                    uint64_t v57 = runtime_convT64(*(uint64_t*)v53) /* arguments inferred */;
                    *(uint64_t*)v55 = (uint64_t)&g_c42360;
                    *(uint64_t*)(v1 - 0x138) = v57;
                    v44 = fmt_Sprintf(&g_d03e03, 0x26, v54, 2, 2) /* arguments inferred */;
                } else {
                    uint64_t v58 = v1 - 0x1a8;
                    *(uint64_t*)v58 = v37->field_18;
                    uint64_t v59 = v1 - 0x150;
                    *(uint128_t*)v59 = unknown_xmm15_a0b040;
                    uint64_t v60 = v1 - 0x140;
                    *(uint128_t*)v60 = unknown_xmm15_a0b040;
                    uint64_t v61 = runtime_convT64(v37->field_50) /* arguments inferred */;
                    *(uint64_t*)v59 = (uint64_t)&g_c415a0;
                    *(uint64_t*)(v1 - 0x148) = v61;
                    uint64_t v62 = runtime_convT64(*(uint64_t*)v58) /* arguments inferred */;
                    *(uint64_t*)v60 = (uint64_t)&g_c42360;
                    *(uint64_t*)(v1 - 0x138) = v62;
                    v44 = fmt_Sprintf(&g_d09816, 0x2b, v59, 2, 2) /* arguments inferred */;
                }
            } else {
                uint64_t v63 = v1 - 0x160;
                uint64_t v64 = v37->field_18;
                *(uint128_t*)v63 = unknown_xmm15_a0b040;
                uint64_t v65 = runtime_convT64(v64) /* arguments inferred */;
                *(uint64_t*)v63 = (uint64_t)&g_c42360;
                *(uint64_t*)(v1 - 0x158) = v65;
                v44 = fmt_Sprintf(&g_ce58c7, 0x13, v63, 1, 1) /* arguments inferred */;
            }
        }
    } else if (v38->field_0 != 0x74736572) {
        v40 = v37->field_18;
        v41 = v1 - 0x1a8;
        *(uint64_t*)v41 = v40;
        *(uint128_t*)(v1 - 0x150) = unknown_xmm15_a0b040;
        *(uint128_t*)(v1 - 0x140) = unknown_xmm15_a0b040;
        v42 = runtime_convTstring(v37->field_0, v37->field_8, v40, v39, v38) /* arguments inferred */;
        *(uint64_t*)(v1 - 0x150) = (uint64_t)&g_c42c20;
        *(uint64_t*)(v1 - 0x148) = v42;
        v43 = runtime_convT64(*(uint64_t*)v41) /* arguments inferred */;
        *(uint64_t*)(v1 - 0x140) = (uint64_t)&g_c42360;
        *(uint64_t*)(v1 - 0x138) = v43;
        v44 = fmt_Sprintf(&g_cebff8, 0x16, v1 - 0x150, 2, 2) /* arguments inferred */;
    } else {
        uint64_t v66 = v37->field_18;
        uint64_t v67 = v1 - 0x1a8;
        *(uint64_t*)v67 = v66;
        uint64_t v69;
        uint64_t v68 = tx2_internal_server_restWindowDesc(v37->field_38, v37->field_40, v37->field_48, v39, v66, &rbx=v69) /* arguments inferred */;
        uint64_t v70 = v1 - 0x188;
        *(uint64_t*)v70 = v68;
        uint64_t v71 = v1 - 0x1b0;
        *(uint64_t*)v71 = v69;
        uint64_t v72 = v1 - 0x150;
        *(uint128_t*)v72 = unknown_xmm15_a0b08e;
        uint64_t v73 = v1 - 0x140;
        *(uint128_t*)v73 = unknown_xmm15_a0b08e;
        uint64_t v74 = runtime_convT64(*(uint64_t*)v67) /* arguments inferred */;
        *(uint64_t*)v72 = (uint64_t)&g_c42360;
        *(uint64_t*)(v1 - 0x148) = v74;
        uint64_t v75 = runtime_convTstring(*(uint64_t*)v70, *(uint64_t*)v71) /* arguments inferred */;
        *(uint64_t*)v73 = (uint64_t)&g_c42c20;
        *(uint64_t*)(v1 - 0x138) = v75;
        v44 = fmt_Sprintf(&g_d0186b, 0x24, v72, 2, 2) /* arguments inferred */;
    }
    tx2_internal_server___Server__gmNoteWrite(*(uint64_t*)v20, v44) /* arguments inferred */;
    struct s_a0ae00_4 *v76 = (struct s_a0ae00_4 *)*(uint64_t*)v22;
    uint64_t v77 = v76->field_0;
    uint64_t v78 = v76->field_8;
    uint64_t v79 = v76->field_10;
    uint64_t v80 = v76->field_18;
    uint64_t v81 = v76->field_20;
    uint64_t v82 = v76->field_28;
    uint64_t v83 = v76->field_38;
    uint64_t v84 = v76->field_40;
    uint8_t v85 = v76->field_58;
    *(uint64_t*)v9 = v76->field_48;
    *(uint8_t*)(v1 - 0x280) = v85;
    uint64_t v86 = tx2_internal_server___Server__gmBatchSpawned(*(uint64_t*)v20, v77, v78, v79, v80, v81, v82, v83, v84) /* arguments inferred */;
    uint64_t v87 = v1 - 0x298;
    *(uint64_t*)v87 = v10;
    uint64_t v88 = sub_46598c(v86) /* arguments inferred */;
    uint64_t v89 = v1 - 0x1b8;
    *(uint64_t*)v89 = *(uint8_t*)(v1 - 0x130);
    *(uint64_t*)v87 = *(uint64_t*)v87;
    sub_46598c(v88) /* arguments inferred */;
    uint64_t v90 = runtime_convT(&g_cac500, v1 - 0xd0) /* arguments inferred */;
    uint64_t v91 = *(uint64_t*)(*(uint64_t*)v14);
    return ((uint64_t (*)())v91)(*(uint64_t*)v12, *(uint64_t*)v11, (uint64_t)(*(uint64_t*)v89 != 0 ? 0xc8 : 0x190), &g_cac500, v90, v90, v91) /* arguments inferred */;
}
