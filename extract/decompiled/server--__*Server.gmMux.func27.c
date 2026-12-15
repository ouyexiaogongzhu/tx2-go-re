struct s_a05f40_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_a05f40_2 {
    uint8_t pad_0[0x40];
    uint64_t field_40;
    uint64_t field_48;
};
struct s_a05f40_3 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint8_t pad_30[0x48];
    uint8_t field_78;
};
struct s_a05f40_4 {
    uint8_t pad_0[0x30];
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t field_60;
    uint64_t field_68;
    uint64_t field_70;
};
// assumes: go_internal_amd64 at 219 calls with inferred arguments
uint64_t tx2_internal_server___Server__gmMux_func27(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint32_t g_19d7cc0;
    uint8_t v258, v266, v275;
    uint64_t v9, v47, v51, v65, v69, v73, v74, v135, v138, v139, v140, v158, v159, v161, v190, v207, v208, v214, v215, v256, v271, v282;
    flags_t v283;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rcx;
    uint64_t v6 = rbx;
    uint64_t v7 = rdx;
    uint64_t v8 = mxcsr;
    while (true) {
        v9 = v1 - 0x5d8;
        if (v9 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v6;
        *(uint64_t*)(v1 + 0x18) = v5;
        runtime_morestack(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_a08823 + 8);
        v6 = *(uint64_t*)(unknown_rsp_a08823 + 0x10);
        v5 = *(uint64_t*)(unknown_rsp_a08823 + 0x18);
        v1 = unknown_rsp_a08823;
        v2 = unknown_r14_a08823;
        v3 = unknown_rbp_a08823;
        v7 = unknown_rdx_a08823;
        v8 = unknown_mxcsr_a08823;
    }
    uint64_t v10 = v1 - 0x658;
    uint64_t v11 = v1 - 8;
    *(uint64_t*)v11 = v3;
    *(uint64_t*)(v1 + 8) = v4;
    uint64_t v12 = v1 + 0x18;
    *(uint64_t*)v12 = v5;
    uint64_t v13 = v1 + 0x10;
    *(uint64_t*)v13 = v6;
    uint64_t v14 = v1 - 0x420;
    *(uint64_t*)v14 = v4;
    uint64_t v15 = v1 - 0x478;
    *(uint64_t*)v15 = *(uint64_t*)(v7 + 0x10);
    uint64_t v16 = v1 - 0x480;
    *(uint64_t*)v16 = *(uint64_t*)(v7 + 8);
    uint64_t v19;
    uint8_t v18;
    uint64_t v21;
    uint64_t v20;
    uint64_t v22;
    uint64_t v23;
    uint64_t v17 = tx2_internal_server_RateMulMetaInfo(v4, v6, v5, &rbx=v19, &rcx=v18, &rdi=v21, &rsi=v20, &r8=v22, &r9=v23) /* arguments inferred */;
    uint128_t v24 = __result_xmm0();
    uint128_t v25 = __result_xmm1();
    uint128_t v26 = __result_xmm2();
    uint128_t v27 = __result_xmm3();
    uint128_t v28 = __result_xmm4();
    uint128_t v29 = __result_xmm5();
    uint128_t v30 = __result_xmm6();
    uint128_t v31 = __result_xmm7();
    uint128_t v32 = __result_xmm8();
    uint128_t v33 = __result_xmm9();
    uint128_t v34 = __result_xmm10();
    *(uint64_t*)(v1 - 0x2e8) = v24;
    *(uint64_t*)(v1 - 0x2e0) = v25;
    *(uint64_t*)(v1 - 0x2d8) = v26;
    *(uint64_t*)(v1 - 0x2d0) = v27;
    *(uint64_t*)(v1 - 0x2c8) = v28;
    *(uint64_t*)(v1 - 0x2c0) = v29;
    *(uint64_t*)(v1 - 0x2b8) = v30;
    *(uint64_t*)(v1 - 0x2b0) = v31;
    *(uint64_t*)(v1 - 0x2a8) = v32;
    *(uint64_t*)(v1 - 0x2a0) = v33;
    *(uint64_t*)(v1 - 0x298) = v34;
    *(uint64_t*)(v1 - 0x290) = v17;
    uint64_t v35 = v1 - 0x288;
    *(uint64_t*)v35 = v19;
    *(uint8_t*)(v1 - 0x280) = v18;
    *(uint64_t*)(v1 - 0x278) = v21;
    *(uint64_t*)(v1 - 0x270) = v20;
    *(uint64_t*)(v1 - 0x268) = v22;
    *(uint64_t*)(v1 - 0x260) = v23;
    uint64_t v36 = v1 - 0x378;
    uint64_t v37 = v1 - 0x668;
    *(uint64_t*)v37 = v11;
    sub_465962(v17) /* arguments inferred */;
    uint64_t v38 = *(uint64_t*)v37;
    struct s_a05f40_1 *v39 = (struct s_a05f40_1 *)*(uint64_t*)v12;
    uint8_t *v40 = v39->field_0;
    uint64_t v41 = v39->field_8;
    if (v41 == 3 && *(uint16_t*)v40 == 0x4547 && v40[2] == 0x54) {
        uint64_t v42 = v1 - 0x3a8;
        *(uint128_t*)v42 = unknown_xmm15_a0606a;
        uint64_t v43 = v1 - 0x398;
        *(uint128_t*)v43 = unknown_xmm15_a0606a;
        uint64_t v44 = v1 - 0x388;
        *(uint128_t*)v44 = unknown_xmm15_a0606a;
        *(uint64_t*)v42 = (uint64_t)&g_cd320f;
        *(uint64_t*)(v1 - 0x3a0) = 6;
        *(uint64_t*)v43 = (uint64_t)&g_cd3401;
        *(uint64_t*)(v1 - 0x390) = 6;
        *(uint64_t*)v44 = (uint64_t)&g_cd300b;
        *(uint64_t*)(v1 - 0x380) = 6;
        uint64_t v45 = runtime_makemap_small((uint64_t)&g_cd300b) /* arguments inferred */;
        uint64_t v46 = v1 - 0x428;
        *(uint64_t*)v46 = v45;
        v47 = runtime_mapassign_faststr(&g_c5a920, v45, &g_cd08cc, 2) /* arguments inferred */;
        *(uint64_t*)v47 = (uint64_t)&g_c40d60;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrier((uint64_t)&g_1401908) /* arguments inferred */;
            v47 = (uint64_t)&g_1401908;
        } else {
            *(uint64_t*)(v47 + 8) = (uint64_t)&g_1401908;
        }
        tx2_internal_server_ExpMultiplier(v47) /* arguments inferred */;
        uint128_t v48 = __result_xmm0();
        uint64_t v49 = runtime_convT64(v48) /* arguments inferred */;
        uint64_t v50 = v1 - 0x430;
        *(uint64_t*)v50 = v49;
        v51 = runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v46, &g_cd0ce8, 3) /* arguments inferred */;
        *(uint64_t*)v51 = (uint64_t)&g_c415a0;
        if (g_19d7cc0 != 0) {
            v51 = *(uint64_t*)v50;
            runtime_gcWriteBarrier(v51) /* arguments inferred */;
        } else {
            *(uint64_t*)(v51 + 8) = *(uint64_t*)v50;
        }
        tx2_internal_server_DropMultiplier(v51) /* arguments inferred */;
        uint128_t v52 = __result_xmm0();
        *(uint64_t*)v50 = runtime_convT64(v52) /* arguments inferred */;
        uint64_t *v53 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v46, &g_cd151e, 4) /* arguments inferred */;
        *v53 = (uint64_t)&g_c415a0;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierDX(v53) /* arguments inferred */;
        } else {
            v53[1] = *(uint64_t*)v50;
        }
        tx2_internal_server_AtkMultiplierOf(0) /* arguments inferred */;
        uint128_t v54 = __result_xmm0();
        *(uint64_t*)v50 = runtime_convT64(v54) /* arguments inferred */;
        uint64_t *v55 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v46, &g_cd0c94, 3) /* arguments inferred */;
        *v55 = (uint64_t)&g_c415a0;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierDX(v55) /* arguments inferred */;
        } else {
            v55[1] = *(uint64_t*)v50;
        }
        *(uint64_t*)v50 = runtime_convT64(*(uint64_t*)(v1 - 0x360)) /* arguments inferred */;
        uint64_t *v56 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v46, &g_cd2819, 6) /* arguments inferred */;
        *v56 = (uint64_t)&g_c415a0;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierDX(v56) /* arguments inferred */;
        } else {
            v56[1] = *(uint64_t*)v50;
        }
        *(uint64_t*)v50 = runtime_convT64(*(uint64_t*)(v1 - 0x358)) /* arguments inferred */;
        uint64_t *v57 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v46, &g_cd2759, 6) /* arguments inferred */;
        *v57 = (uint64_t)&g_c415a0;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierDX(v57) /* arguments inferred */;
        } else {
            v57[1] = *(uint64_t*)v50;
        }
        tx2_internal_server_HpMultiplierOf(0) /* arguments inferred */;
        uint128_t v58 = __result_xmm0();
        *(uint64_t*)v50 = runtime_convT64(v58) /* arguments inferred */;
        uint64_t *v59 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v46, &g_cd0896, 2) /* arguments inferred */;
        *v59 = (uint64_t)&g_c415a0;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierDX(v59) /* arguments inferred */;
        } else {
            v59[1] = *(uint64_t*)v50;
        }
        *(uint64_t*)v50 = runtime_convT64(*(uint64_t*)(v1 - 0x350)) /* arguments inferred */;
        uint64_t *v60 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v46, &g_cd1dd3, 5) /* arguments inferred */;
        *v60 = (uint64_t)&g_c415a0;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierDX(v60) /* arguments inferred */;
        } else {
            v60[1] = *(uint64_t*)v50;
        }
        *(uint64_t*)v50 = runtime_convT64(*(uint64_t*)(v1 - 0x348)) /* arguments inferred */;
        uint64_t *v61 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v46, &g_cd1ed2, 5) /* arguments inferred */;
        *v61 = (uint64_t)&g_c415a0;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierDX(v61) /* arguments inferred */;
        } else {
            v61[1] = *(uint64_t*)v50;
        }
        tx2_internal_server_DodgeMultiplierOf(0) /* arguments inferred */;
        uint128_t v62 = __result_xmm0();
        *(uint64_t*)v50 = runtime_convT64(v62) /* arguments inferred */;
        uint64_t *v63 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v46, &g_cd1df6, 5) /* arguments inferred */;
        *v63 = (uint64_t)&g_c415a0;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierDX(v63) /* arguments inferred */;
        } else {
            v63[1] = *(uint64_t*)v50;
        }
        *(uint64_t*)v50 = runtime_convT64(*(uint64_t*)(v1 - 0x340)) /* arguments inferred */;
        uint64_t *v64 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v46, &g_cd49de, 8) /* arguments inferred */;
        *v64 = (uint64_t)&g_c415a0;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierDX(v64) /* arguments inferred */;
        } else {
            v64[1] = *(uint64_t*)v50;
        }
        *(uint64_t*)v50 = runtime_convT64(*(uint64_t*)(v1 - 0x338)) /* arguments inferred */;
        v65 = runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v46, &g_cd49f6, 8) /* arguments inferred */;
        *(uint64_t*)v65 = (uint64_t)&g_c415a0;
        if (g_19d7cc0 != 0) {
            v65 = *(uint64_t*)v50;
            runtime_gcWriteBarrier(v65) /* arguments inferred */;
        } else {
            *(uint64_t*)(v65 + 8) = *(uint64_t*)v50;
        }
        tx2_internal_server_ChaAtkMultiplier(v65) /* arguments inferred */;
        uint128_t v66 = __result_xmm0();
        *(uint64_t*)v50 = runtime_convT64(v66) /* arguments inferred */;
        uint64_t *v67 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v46, &g_cd3c74, 7) /* arguments inferred */;
        *v67 = (uint64_t)&g_c415a0;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierDX(v67) /* arguments inferred */;
        } else {
            v67[1] = *(uint64_t*)v50;
        }
        *(uint64_t*)v50 = runtime_convT64(*(uint64_t*)(v1 - 0x330)) /* arguments inferred */;
        uint64_t *v68 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v46, &g_cd6a4a, 0xa) /* arguments inferred */;
        *v68 = (uint64_t)&g_c415a0;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierDX(v68) /* arguments inferred */;
        } else {
            v68[1] = *(uint64_t*)v50;
        }
        *(uint64_t*)v50 = runtime_convT64(*(uint64_t*)(v1 - 0x328)) /* arguments inferred */;
        v69 = runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v46, &g_cd69d2, 0xa) /* arguments inferred */;
        *(uint64_t*)v69 = (uint64_t)&g_c415a0;
        if (g_19d7cc0 != 0) {
            v69 = *(uint64_t*)v50;
            runtime_gcWriteBarrier(v69) /* arguments inferred */;
        } else {
            *(uint64_t*)(v69 + 8) = *(uint64_t*)v50;
        }
        tx2_internal_server_atkMulSnapshot(v69) /* arguments inferred */;
        uint64_t v70 = v1 - 0x4a0;
        *(uint64_t*)v70 = *(uint64_t*)v10;
        uint64_t v71 = v1 - 0x650;
        uint64_t v72 = v1 - 0x498;
        *(uint128_t*)v72 = *(uint128_t*)v71;
        *(uint64_t*)v50 = runtime_convTnoptr(&g_c46860, v70) /* arguments inferred */;
        v73 = runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v46, &g_cd489e, 8) /* arguments inferred */;
        *(uint64_t*)v73 = (uint64_t)&g_c46860;
        if (g_19d7cc0 != 0) {
            v73 = *(uint64_t*)v50;
            runtime_gcWriteBarrier(v73) /* arguments inferred */;
        } else {
            *(uint64_t*)(v73 + 8) = *(uint64_t*)v50;
        }
        tx2_internal_server_hpMulSnapshot(v73) /* arguments inferred */;
        *(uint64_t*)v70 = *(uint64_t*)v10;
        *(uint128_t*)v72 = *(uint128_t*)v71;
        *(uint64_t*)v50 = runtime_convTnoptr(&g_c46860, v70) /* arguments inferred */;
        v74 = runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v46, &g_cd3da1, 7) /* arguments inferred */;
        *(uint64_t*)v74 = (uint64_t)&g_c46860;
        if (g_19d7cc0 != 0) {
            v74 = *(uint64_t*)v50;
            runtime_gcWriteBarrier(v74) /* arguments inferred */;
        } else {
            *(uint64_t*)(v74 + 8) = *(uint64_t*)v50;
        }
        tx2_internal_server_dodgeMulSnapshot(v74) /* arguments inferred */;
        *(uint64_t*)v70 = *(uint64_t*)v10;
        *(uint128_t*)v72 = *(uint128_t*)v71;
        *(uint64_t*)v50 = runtime_convTnoptr(&g_c46860, v70) /* arguments inferred */;
        uint64_t *v75 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v46, &g_cd6a5e, 0xa) /* arguments inferred */;
        *v75 = (uint64_t)&g_c46860;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierCX(v75) /* arguments inferred */;
        } else {
            v75[1] = *(uint64_t*)v50;
        }
        *(uint64_t*)v50 = runtime_convT(&g_c46920, v42) /* arguments inferred */;
        uint64_t *v76 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v46, &g_cd586a, 9) /* arguments inferred */;
        *v76 = 0xc46920;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierCX(v76) /* arguments inferred */;
        } else {
            v76[1] = *(uint64_t*)v50;
        }
        *(uint64_t*)v50 = runtime_convT64(*(uint64_t*)v36) /* arguments inferred */;
        uint64_t *v77 = (uint64_t *)runtime_mapassign_faststr(0xc5a920, *(uint64_t*)v46, 0xcd281f, 6) /* arguments inferred */;
        *v77 = 0xc415a0;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierDX(v77) /* arguments inferred */;
        } else {
            v77[1] = *(uint64_t*)v50;
        }
        *(uint64_t*)v50 = runtime_convT64(*(uint64_t*)(v1 - 0x370)) /* arguments inferred */;
        uint64_t *v78 = (uint64_t *)runtime_mapassign_faststr(0xc5a920, *(uint64_t*)v46, 0xcd3ce4, 7) /* arguments inferred */;
        *v78 = 0xc415a0;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierDX(v78) /* arguments inferred */;
        } else {
            v78[1] = *(uint64_t*)v50;
        }
        *(uint64_t*)v50 = runtime_convT64(*(uint64_t*)(v1 - 0x368)) /* arguments inferred */;
        uint64_t *v79 = (uint64_t *)runtime_mapassign_faststr(0xc5a920, *(uint64_t*)v46, 0xcd0d39, 3) /* arguments inferred */;
        *v79 = 0xc415a0;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierCX(v79) /* arguments inferred */;
        } else {
            v79[1] = *(uint64_t*)v50;
        }
        *(uint64_t*)v50 = runtime_convTstring(*(uint64_t*)(v1 - 0x320), *(uint64_t*)(v1 - 0x318)) /* arguments inferred */;
        uint64_t *v80 = (uint64_t *)runtime_mapassign_faststr(0xc5a920, *(uint64_t*)v46, 0xcd1562, 4) /* arguments inferred */;
        *v80 = 0xc42c20;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierDX(v80) /* arguments inferred */;
        } else {
            v80[1] = *(uint64_t*)v50;
        }
        *(uint64_t*)v50 = runtime_convTstring(*(uint64_t*)(v1 - 0x2f8), *(uint64_t*)(v1 - 0x2f0)) /* arguments inferred */;
        uint64_t *v81 = (uint64_t *)runtime_mapassign_faststr(0xc5a920, *(uint64_t*)v46, 0xcd4a26, 8) /* arguments inferred */;
        *v81 = 0xc42c20;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierDX(v81) /* arguments inferred */;
        } else {
            v81[1] = *(uint64_t*)v50;
        }
        uint64_t v82 = v1 - 0x538;
        *(uint64_t*)v82 = *(uint8_t*)(v1 - 0x310);
        uint64_t *v83 = (uint64_t *)runtime_mapassign_faststr(0xc5a920, *(uint64_t*)v46, 0xcd29ab, 6) /* arguments inferred */;
        *v83 = 0xc40d60;
        uint64_t v84 = *(uint64_t*)v82 * 8 + 0x1401900;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierDX(v83) /* arguments inferred */;
        } else {
            v83[1] = v84;
        }
        *(uint64_t*)v50 = runtime_convTstring(*(uint64_t*)(v1 - 0x308), *(uint64_t*)(v1 - 0x300)) /* arguments inferred */;
        uint64_t *v85 = (uint64_t *)runtime_mapassign_faststr(0xc5a920, *(uint64_t*)v46, 0xcd3e34, 7) /* arguments inferred */;
        *v85 = 0xc42c20;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierR8(v85) /* arguments inferred */;
        } else {
            v85[1] = *(uint64_t*)v50;
        }
        uint64_t v86 = *(uint64_t*)(*(uint64_t*)v16);
        return ((uint64_t (*)())v86)(*(uint64_t*)v14, *(uint64_t*)v13, 0xc8, 0xc5a920, *(uint64_t*)v46, v86) /* arguments inferred */;
    }
    if (v41 != 4 || *(uint32_t*)v40 != 0x54534f50) {
        uint64_t v87 = runtime_makemap_small(v39) /* arguments inferred */;
        uint64_t v88 = v1 - 0x438;
        *(uint64_t*)v88 = v87;
        uint64_t *v89 = (uint64_t *)runtime_mapassign_faststr(0xc5a920, v87, 0xcd08cc, 2) /* arguments inferred */;
        *v89 = 0xc40d60;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierDX(v89) /* arguments inferred */;
        } else {
            v89[1] = 0x1401900;
        }
        uint64_t *v90 = (uint64_t *)runtime_mapassign_faststr(0xc5a920, *(uint64_t*)v88, 0xcd0d42, 3) /* arguments inferred */;
        *v90 = 0xc42c20;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierR8(v90) /* arguments inferred */;
        } else {
            v90[1] = 0x1011160;
        }
        uint64_t v91 = *(uint64_t*)(*(uint64_t*)v16);
        return ((uint64_t (*)())v91)(*(uint64_t*)v14, *(uint64_t*)v13, 0x195, 0xc5a920, *(uint64_t*)v88, v91) /* arguments inferred */;
    }
    uint64_t v92 = runtime_newobject(0xcafd60) /* arguments inferred */;
    uint64_t v93 = v1 - 0x400;
    *(uint64_t*)v93 = v92;
    struct s_a05f40_2 *v94 = (struct s_a05f40_2 *)*(uint64_t*)v12;
    uint64_t v95 = v1 - 0x470;
    *(uint64_t*)v95 = v94->field_48;
    uint64_t v96 = v1 - 0x588;
    *(uint64_t*)v96 = v94->field_40;
    uint64_t *v97 = (uint64_t *)runtime_newobject(0xc970e0) /* arguments inferred */;
    *v97 = *(uint64_t*)v14;
    if (g_19d7cc0 != 0) {
        v97 = (uint64_t *)runtime_gcWriteBarrierDX(v97) /* arguments inferred */;
    } else {
        v97[1] = *(uint64_t*)v13;
    }
    v97[2] = *(uint64_t*)v96;
    if (g_19d7cc0 != 0) {
        v97 = (uint64_t *)runtime_gcWriteBarrierSI(v97) /* arguments inferred */;
    } else {
        v97[3] = *(uint64_t*)v95;
    }
    uint64_t v98 = v1 - 0x440;
    *(uint64_t*)v98 = (uint64_t)v97;
    v97[4] = 0x10000;
    uint64_t v100;
    uint64_t v99 = runtime_convI2I(0xc65060, 0x1013338, &rbx=v100) /* arguments inferred */;
    uint64_t v101 = v1 - 0x448;
    *(uint64_t*)v101 = v99;
    uint64_t v102 = runtime_newobject(0xcaeaa0, /*?*/ v100) /* arguments inferred */;
    *(uint64_t*)v102 = *(uint64_t*)v101;
    if (g_19d7cc0 != 0) {
        v102 = runtime_gcWriteBarrierDX(v102) /* arguments inferred */;
    } else {
        *(uint64_t*)(v102 + 8) = *(uint64_t*)v98;
    }
    uint64_t v103 = encoding_json___Decoder__Decode(v102, 0xc36380, *(uint64_t*)v93) /* arguments inferred */;
    if (v103 != 0) {
        uint64_t v104 = runtime_makemap_small(v103) /* arguments inferred */;
        uint64_t v105 = v1 - 0x450;
        *(uint64_t*)v105 = v104;
        uint64_t *v106 = (uint64_t *)runtime_mapassign_faststr(0xc5a920, v104, 0xcd08cc, 2) /* arguments inferred */;
        *v106 = 0xc40d60;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierDX(v106) /* arguments inferred */;
        } else {
            v106[1] = 0x1401900;
        }
        uint64_t *v107 = (uint64_t *)runtime_mapassign_faststr(0xc5a920, *(uint64_t*)v105, 0xcd0d42, 3) /* arguments inferred */;
        *v107 = 0xc42c20;
        if (g_19d7cc0 != 0) {
            runtime_gcWriteBarrierR8(v107) /* arguments inferred */;
        } else {
            v107[1] = 0x10110f0;
        }
        uint64_t v108 = *(uint64_t*)(*(uint64_t*)v16);
        return ((uint64_t (*)())v108)(*(uint64_t*)v14, *(uint64_t*)v13, 0x190, 0xc5a920, *(uint64_t*)v105, v108) /* arguments inferred */;
    }
    uint64_t v109 = tx2_internal_server_ExpMultiplier(v103) /* arguments inferred */;
    uint128_t v110 = __result_xmm0();
    uint64_t v111 = v1 - 0x5a0;
    *(uint64_t*)v111 = v110;
    tx2_internal_server_DropMultiplier(v109) /* arguments inferred */;
    uint128_t v112 = __result_xmm0();
    uint64_t v113 = v1 - 0x598;
    *(uint64_t*)v113 = v112;
    uint64_t v114 = runtime_newobject(0xc46860) /* arguments inferred */;
    uint64_t v115 = v1 - 0x408;
    *(uint64_t*)v115 = v114;
    uint64_t v116 = runtime_newobject(0xc46860) /* arguments inferred */;
    uint64_t v117 = v1 - 0x418;
    *(uint64_t*)v117 = v116;
    uint64_t v118 = runtime_newobject(0xc46860) /* arguments inferred */;
    uint64_t v119 = v1 - 0x410;
    *(uint64_t*)v119 = v118;
    tx2_internal_server_atkMulSnapshot(v118) /* arguments inferred */;
    uint64_t v120 = v1 - 0x4a0;
    *(uint64_t*)v120 = *(uint64_t*)v10;
    uint64_t v121 = v1 - 0x650;
    uint64_t v122 = v1 - 0x498;
    *(uint128_t*)v122 = *(uint128_t*)v121;
    tx2_internal_server_hpMulSnapshot(*(uint64_t*)v10) /* arguments inferred */;
    uint64_t v123 = v1 - 0x4b8;
    *(uint64_t*)v123 = *(uint64_t*)v10;
    uint64_t v124 = v1 - 0x4b0;
    *(uint128_t*)v124 = *(uint128_t*)v121;
    tx2_internal_server_dodgeMulSnapshot(*(uint64_t*)v10) /* arguments inferred */;
    uint64_t v125 = v1 - 0x4d0;
    *(uint64_t*)v125 = *(uint64_t*)v10;
    uint64_t v126 = v1 - 0x4c8;
    *(uint128_t*)v126 = *(uint128_t*)v121;
    uint64_t *v127 = *(uint64_t **)v115;
    *v127 = *(uint64_t*)v120;
    *(uint128_t*)(v127 + 1 /* 8 bytes */) = *(uint128_t*)v122;
    uint64_t *v128 = *(uint64_t **)v117;
    *v128 = *(uint64_t*)v123;
    *(uint128_t*)(v128 + 1 /* 8 bytes */) = *(uint128_t*)v124;
    uint64_t v129 = *(uint64_t*)v125;
    uint64_t *v130 = *(uint64_t **)v119;
    *v130 = v129;
    *(uint128_t*)(v130 + 1 /* 8 bytes */) = *(uint128_t*)v126;
    uint64_t v131;
    tx2_internal_server_ChaAtkMultiplier(v129, v130, v127, &rbx=v131) /* arguments inferred */;
    struct s_a05f40_3 *v132 = (struct s_a05f40_3 *)*(uint64_t*)v93;
    if (v132->field_78 != 0) {
        uint64_t v133 = *(uint64_t*)v119;
        uint64_t v134 = *(uint64_t*)v117;
        v131 = *(uint64_t*)v115;
        v135 = 0;
        while ((int64_t)v135 < 3) {
            uint64_t v136 = v135 * 8;
            *(uint64_t*)(v131 + v136) = *(uint64_t*)(v1 - 0x360);
            *(uint64_t*)(v134 + v136) = *(uint64_t*)(v1 - 0x350);
            *(uint64_t*)(v133 + v136) = *(uint64_t*)(v1 - 0x340);
            v135 = v135 + 1;
        }
    }
    uint64_t *v137 = v132->field_28;
    if (v132->field_10 != 0) {
        v137 = *(uint64_t **)v115;
        v138 = 0;
        while ((int64_t)v138 < 3) {
            v131 = v132->field_10;
            v137[v138] = *(uint64_t*)v131;
            v138 = v138 + 1;
        }
    }
    if (v132->field_18 != 0) {
        v137 = *(uint64_t **)v117;
        v139 = 0;
        while ((int64_t)v139 < 3) {
            v131 = v132->field_18;
            v137[v139] = *(uint64_t*)v131;
            v139 = v139 + 1;
        }
    }
    if (v132->field_20 != 0) {
        v137 = *(uint64_t **)v119;
        v140 = 0;
        while ((int64_t)v140 < 3) {
            v131 = v132->field_20;
            v137[v140] = *(uint64_t*)v131;
            v140 = v140 + 1;
        }
    }
    uint64_t v141 = v1 - 0x258;
    *(uint64_t*)v37 = v38;
    struct s_a05f40_4 *v142 = (struct s_a05f40_4 *)sub_465619(v132, v131, v137, v35) /* arguments inferred */;
    uint128_t v143 = __result_xmm0();
    uint128_t v144 = __result_xmm1();
    uint128_t v145 = __result_xmm2();
    uint64_t v146 = *(uint64_t*)v37;
    uint64_t v147 = v142->field_38;
    uint64_t v148 = v142->field_40;
    *(uint64_t*)v141 = v142->field_30;
    *(uint64_t*)(v1 - 0x250) = v147;
    *(uint64_t*)(v1 - 0x248) = v148;
    uint64_t v149 = *(uint64_t*)v115;
    *(uint64_t*)(v1 - 0x240) = v149;
    *(uint64_t*)(v1 - 0x238) = 0xcd489e;
    *(uint64_t*)(v1 - 0x230) = 8;
    uint64_t v150 = v142->field_50;
    uint64_t v151 = v142->field_58;
    *(uint64_t*)(v1 - 0x228) = v142->field_48;
    *(uint64_t*)(v1 - 0x220) = v150;
    *(uint64_t*)(v1 - 0x218) = v151;
    uint64_t v152 = *(uint64_t*)v117;
    *(uint64_t*)(v1 - 0x210) = v152;
    *(uint64_t*)(v1 - 0x208) = 0xcd3da1;
    *(uint64_t*)(v1 - 0x200) = 7;
    uint64_t v153 = v142->field_68;
    uint64_t v154 = v142->field_70;
    *(uint64_t*)(v1 - 0x1f8) = v142->field_60;
    *(uint64_t*)(v1 - 0x1f0) = v153;
    *(uint64_t*)(v1 - 0x1e8) = v154;
    uint64_t v155 = *(uint64_t*)v119;
    *(uint64_t*)(v1 - 0x1e0) = v155;
    *(uint64_t*)(v1 - 0x1d8) = 0xcd6a5e;
    *(uint64_t*)(v1 - 0x1d0) = 0xa;
    uint64_t v156 = 0;
    while (true) {
        uint64_t v157 = v1 - 0x3d8;
        *(uint128_t*)v157 = *(uint128_t*)v141;
        *(uint128_t*)(v1 - 0x3c8) = *(uint128_t*)(v141 + 0x10);
        v158 = v1 - 0x3b8;
        *(uint128_t*)v158 = *(uint128_t*)(v141 + 0x20);
        v159 = *(uint64_t*)v157;
        int64_t v160 = *(uint64_t*)(v1 - 0x3d0);
        if (v159 != 0) {
            if (v160 != 3) break;
            v161 = 0;
            while ((int64_t)v161 < v160) {
                uint64_t v162 = v161 * 8;
                uint64_t *v163 = *(uint64_t **)(v159 + v162);
                if (v163 != 0) *(uint64_t*)(*(uint64_t*)(v1 - 0x3c0) + v162) = *v163;
                v161 = v161 + 1;
            }
        }
        v156 = v156 + 1;
        if ((int64_t)v156 >= 3) {
            uint64_t v164 = v1 - 0x590;
            *(uint64_t*)v164 = v143;
            *(uint64_t*)v113 = v144;
            *(uint64_t*)v111 = v145;
            uint64_t v165 = v1 - 0x1c8;
            *(uint64_t*)v37 = v146;
            sub_46560b(v142, v152, v149, v165, 0xcd3da1, v155, 0xcd6a5e, v156, v159) /* arguments inferred */;
            uint128_t v166 = __result_xmm2();
            uint64_t v167 = *(uint64_t*)v37;
            uint64_t v168 = runtime_convT64(v166) /* arguments inferred */;
            *(uint64_t*)v165 = 0xc415a0;
            *(uint64_t*)(v1 - 0x1c0) = v168;
            uint64_t v169 = runtime_convT64(*(uint64_t*)v113) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x1b8) = 0xc415a0;
            *(uint64_t*)(v1 - 0x1b0) = v169;
            uint64_t v170 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v115)) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x1a8) = 0xc415a0;
            *(uint64_t*)(v1 - 0x1a0) = v170;
            uint64_t v171 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v117)) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x198) = 0xc415a0;
            *(uint64_t*)(v1 - 0x190) = v171;
            uint64_t v172 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v119)) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x188) = 0xc415a0;
            *(uint64_t*)(v1 - 0x180) = v172;
            uint64_t v173 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v115 + 8)) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x178) = 0xc415a0;
            *(uint64_t*)(v1 - 0x170) = v173;
            uint64_t v174 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v117 + 8)) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x168) = 0xc415a0;
            *(uint64_t*)(v1 - 0x160) = v174;
            uint64_t v175 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v119 + 8)) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x158) = 0xc415a0;
            *(uint64_t*)(v1 - 0x150) = v175;
            uint64_t v176 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v115 + 0x10)) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x148) = 0xc415a0;
            *(uint64_t*)(v1 - 0x140) = v176;
            uint64_t v177 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v117 + 0x10)) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x138) = 0xc415a0;
            *(uint64_t*)(v1 - 0x130) = v177;
            uint64_t v178 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v119 + 0x10)) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x128) = 0xc415a0;
            *(uint64_t*)(v1 - 0x120) = v178;
            uint64_t v179 = runtime_convT64(*(uint64_t*)v164) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x118) = 0xc415a0;
            *(uint64_t*)(v1 - 0x110) = v179;
            uint64_t v181;
            uint64_t v180 = fmt_Sprintf(0xd56afd, 0xa7, v165, 0xc, 0xc, &rbx=v181) /* arguments inferred */;
            bool v182 = *(uint8_t*)(*(uint64_t*)v93 + 0x78) != 0;
            uint64_t v183 = tx2_internal_server___Server__gmNoteWrite(*(uint64_t*)v15, (v182 ? 0xd3fb09 : v180), (v182 ? 0x6c : v181)) /* arguments inferred */;
            uint64_t v184 = tx2_internal_server_hpMulSnapshot(v183) /* arguments inferred */;
            uint64_t v185 = v1 - 0x530;
            *(uint64_t*)v185 = *(uint64_t*)v10;
            uint64_t v186 = v1 - 0x528;
            *(uint128_t*)v186 = *(uint128_t*)v121;
            uint64_t *v187 = *(uint64_t **)v115;
            *(uint64_t*)v10 = *v187;
            *(uint128_t*)v121 = *(uint128_t*)(v187 + 1 /* 8 bytes */);
            uint64_t *v188 = *(uint64_t **)v117;
            *(uint64_t*)(v1 - 0x640) = *v188;
            *(uint128_t*)(v1 - 0x638) = *(uint128_t*)(v188 + 1 /* 8 bytes */);
            uint64_t *v189 = *(uint64_t **)v119;
            *(uint64_t*)(v1 - 0x628) = *v189;
            *(uint128_t*)(v1 - 0x620) = *(uint128_t*)(v189 + 1 /* 8 bytes */);
            uint64_t v191;
            v190 = tx2_internal_server_SetAllMultipliers(v184, v189, v187, &rbx=v191) /* arguments inferred */;
            uint128_t v192 = __result_xmm0();
            uint128_t v193 = __result_xmm1();
            uint128_t v194 = __result_xmm2();
            uint64_t v195 = v1 - 0x568;
            *(uint64_t*)v195 = v192;
            uint64_t v196 = v1 - 0x560;
            *(uint64_t*)v196 = v193;
            uint64_t v197 = v1 - 0x558;
            *(uint64_t*)v197 = v194;
            uint64_t v198 = v1 - 0x570;
            *(uint64_t*)v198 = v190;
            uint64_t v199 = v1 - 0x460;
            *(uint64_t*)v199 = v191;
            *(uint64_t*)v125 = *(uint64_t*)(v1 - 0x610);
            *(uint128_t*)v126 = *(uint128_t*)(v1 - 0x608);
            *(uint64_t*)v123 = *(uint64_t*)(v1 - 0x5f8);
            *(uint128_t*)v124 = *(uint128_t*)(v1 - 0x5f0);
            *(uint64_t*)v120 = *(uint64_t*)(v1 - 0x5e0);
            *(uint128_t*)v122 = *(uint128_t*)v9;
            uint64_t v200 = v1 - 0x4e8;
            *(uint64_t*)v200 = *(uint64_t*)v125;
            uint64_t v201 = v1 - 0x4e0;
            *(uint128_t*)v201 = *(uint128_t*)v126;
            uint64_t v202 = v1 - 0x518;
            *(uint64_t*)v202 = *(uint64_t*)v123;
            uint64_t v203 = v1 - 0x510;
            *(uint128_t*)v203 = *(uint128_t*)v124;
            uint64_t v204 = v1 - 0x500;
            *(uint64_t*)v204 = *(uint64_t*)v120;
            uint64_t v205 = v1 - 0x4f8;
            *(uint128_t*)v205 = *(uint128_t*)v122;
            *(uint64_t*)v120 = *(uint64_t*)v202;
            *(uint128_t*)v122 = *(uint128_t*)v203;
            *(uint64_t*)v123 = *(uint64_t*)v185;
            *(uint128_t*)v124 = *(uint128_t*)v186;
            flags_t v206 = __x86_float_bits64_compare_unordered__flags(mxcsr=v8, xmm4=(uint128_t)*(uint64_t*)v123, src=(uint64_t)*(uint64_t*)v120);
            if (__x86_cond_ne(v206) || __x86_cond_p(v206)) {
                v207 = tx2_internal_server___Server__applyMonHpMulToAll(*(uint64_t*)v15, &rbx=v208) /* arguments inferred */;
                v190 = *(uint64_t*)v198;
            } else {
                flags_t v209 = __x86_float_bits64_compare_unordered__flags(mxcsr=v8, xmm4=(uint128_t)*(uint64_t*)v124, src=(uint64_t)*(uint64_t*)v122);
                if (__x86_cond_ne(v209) || __x86_cond_p(v209)) {
                    v207 = tx2_internal_server___Server__applyMonHpMulToAll(*(uint64_t*)v15, &rbx=v208) /* arguments inferred */;
                    v190 = *(uint64_t*)v198;
                } else {
                    flags_t v210 = __x86_float_bits64_compare_unordered__flags(mxcsr=v8, xmm4=(uint128_t)*(uint64_t*)(v1 - 0x4a8), src=(uint64_t)*(uint64_t*)(v1 - 0x490));
                    if (__x86_cond_ne(v210) || !__x86_cond_np(v210)) {
                        v207 = tx2_internal_server___Server__applyMonHpMulToAll(*(uint64_t*)v15, &rbx=v208) /* arguments inferred */;
                        v190 = *(uint64_t*)v198;
                    } else {
                        v208 = 0;
                        v207 = 0;
                    }
                }
            }
            uint64_t v211 = v1 - 0x580;
            *(uint64_t*)v211 = v208;
            uint64_t v212 = v1 - 0x578;
            *(uint64_t*)v212 = v207;
            if (v190 != 0) {
                uint64_t v213 = ((uint64_t (*)())*(uint64_t*)(v190 + 0x18))(/* unknown arguments */);
                v190 = runtime_concatstring2(0, 0xd01ba7, 0x24, v213, &rbx=v214) /* arguments inferred */;
                v215 = v190;
            } else {
                v214 = 9;
                v215 = 0xcd5e88;
            }
            uint64_t v216 = v1 - 0x5a8;
            *(uint64_t*)v216 = v214;
            uint64_t v217 = v1 - 0x488;
            *(uint64_t*)v217 = v215;
            uint64_t v218 = v1 - 0x108;
            *(uint64_t*)v37 = v167;
            sub_4655f4(v190) /* arguments inferred */;
            uint128_t v219 = __result_xmm0();
            uint64_t v220 = v1 - 0x540;
            *(uint64_t*)v220 = v219;
            uint64_t v221 = runtime_convT64(v219) /* arguments inferred */;
            *(uint64_t*)v218 = 0xc415a0;
            *(uint64_t*)(v1 - 0x100) = v221;
            uint64_t v222 = v1 - 0x548;
            *(uint64_t*)v222 = *(uint64_t*)v196;
            uint64_t v223 = runtime_convT64(*(uint64_t*)v196) /* arguments inferred */;
            *(uint64_t*)(v1 - 0xf8) = 0xc415a0;
            *(uint64_t*)(v1 - 0xf0) = v223;
            uint64_t v224 = runtime_convT64(*(uint64_t*)v200) /* arguments inferred */;
            *(uint64_t*)(v1 - 0xe8) = 0xc415a0;
            *(uint64_t*)(v1 - 0xe0) = v224;
            uint64_t v225 = runtime_convT64(*(uint64_t*)v201) /* arguments inferred */;
            *(uint64_t*)(v1 - 0xd8) = 0xc415a0;
            *(uint64_t*)(v1 - 0xd0) = v225;
            uint64_t v226 = runtime_convT64(*(uint64_t*)(v1 - 0x4d8)) /* arguments inferred */;
            *(uint64_t*)(v1 - 0xc8) = 0xc415a0;
            *(uint64_t*)(v1 - 0xc0) = v226;
            uint64_t v227 = runtime_convT64(*(uint64_t*)v202) /* arguments inferred */;
            *(uint64_t*)(v1 - 0xb8) = 0xc415a0;
            *(uint64_t*)(v1 - 0xb0) = v227;
            uint64_t v228 = runtime_convT64(*(uint64_t*)v203) /* arguments inferred */;
            *(uint64_t*)(v1 - 0xa8) = 0xc415a0;
            *(uint64_t*)(v1 - 0xa0) = v228;
            uint64_t v229 = runtime_convT64(*(uint64_t*)(v1 - 0x508)) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x98) = 0xc415a0;
            *(uint64_t*)(v1 - 0x90) = v229;
            uint64_t v230 = runtime_convT64(*(uint64_t*)v204) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x88) = 0xc415a0;
            *(uint64_t*)(v1 - 0x80) = v230;
            uint64_t v231 = runtime_convT64(*(uint64_t*)v205) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x78) = 0xc415a0;
            *(uint64_t*)(v1 - 0x70) = v231;
            uint64_t v232 = runtime_convT64(*(uint64_t*)(v1 - 0x4f0)) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x68) = 0xc415a0;
            *(uint64_t*)(v1 - 0x60) = v232;
            uint64_t v233 = v1 - 0x550;
            *(uint64_t*)v233 = *(uint64_t*)v197;
            uint64_t v234 = runtime_convT64(*(uint64_t*)v197) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x58) = 0xc415a0;
            *(uint64_t*)(v1 - 0x50) = v234;
            uint64_t v235 = runtime_convT64(*(uint64_t*)v212) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x48) = 0xc42360;
            *(uint64_t*)(v1 - 0x40) = v235;
            uint64_t v236 = runtime_convT64(*(uint64_t*)v211) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x38) = 0xc42360;
            *(uint64_t*)(v1 - 0x30) = v236;
            uint64_t v237 = v1 - 0x2f8;
            uint64_t v238 = v1 - 0x2f0;
            uint64_t v239 = runtime_convTstring(*(uint64_t*)v237, *(uint64_t*)v238, 0xc42360) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x28) = 0xc42c20;
            *(uint64_t*)(v1 - 0x20) = v239;
            uint64_t v240 = runtime_convTstring(*(uint64_t*)v217, *(uint64_t*)v216, 0xc42c20) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x18) = 0xc42c20;
            *(uint64_t*)(v1 - 0x10) = v240;
            uint64_t v241 = fmt_Sprintf(0xd61f8e, 0xf3, v218, 0x10, 0x10) /* arguments inferred */;
            uint64_t v242 = tx2_internal_logg___Logger__Info(*(uint64_t*)(*(uint64_t*)v15), v241) /* arguments inferred */;
            uint64_t v243 = runtime_makemap_small(v242) /* arguments inferred */;
            uint64_t v244 = v1 - 0x468;
            *(uint64_t*)v244 = v243;
            uint64_t *v245 = (uint64_t *)runtime_mapassign_faststr(0xc5a920, v243, 0xcd08cc, 2) /* arguments inferred */;
            *v245 = 0xc40d60;
            if (g_19d7cc0 != 0) {
                runtime_gcWriteBarrierDX(v245) /* arguments inferred */;
            } else {
                v245[1] = 0x1401908;
            }
            uint64_t v246 = runtime_convT64(*(uint64_t*)v220) /* arguments inferred */;
            uint64_t v247 = v1 - 0x430;
            *(uint64_t*)v247 = v246;
            uint64_t *v248 = (uint64_t *)runtime_mapassign_faststr(0xc5a920, *(uint64_t*)v244, 0xcd0ce8, 3) /* arguments inferred */;
            *v248 = 0xc415a0;
            if (g_19d7cc0 != 0) {
                runtime_gcWriteBarrierDX(v248) /* arguments inferred */;
            } else {
                v248[1] = *(uint64_t*)v247;
            }
            *(uint64_t*)v247 = runtime_convT64(*(uint64_t*)v222) /* arguments inferred */;
            uint64_t *v249 = (uint64_t *)runtime_mapassign_faststr(0xc5a920, *(uint64_t*)v244, 0xcd151e, 4) /* arguments inferred */;
            *v249 = 0xc415a0;
            if (g_19d7cc0 != 0) {
                runtime_gcWriteBarrierDX(v249) /* arguments inferred */;
            } else {
                v249[1] = *(uint64_t*)v247;
            }
            *(uint64_t*)v247 = runtime_convT64(*(uint64_t*)v200) /* arguments inferred */;
            uint64_t *v250 = (uint64_t *)runtime_mapassign_faststr(0xc5a920, *(uint64_t*)v244, 0xcd0c94, 3) /* arguments inferred */;
            *v250 = 0xc415a0;
            if (g_19d7cc0 != 0) {
                runtime_gcWriteBarrierDX(v250) /* arguments inferred */;
            } else {
                v250[1] = *(uint64_t*)v247;
            }
            *(uint64_t*)v247 = runtime_convT64(*(uint64_t*)v202) /* arguments inferred */;
            uint64_t *v251 = (uint64_t *)runtime_mapassign_faststr(0xc5a920, *(uint64_t*)v244, 0xcd0896, 2) /* arguments inferred */;
            *v251 = 0xc415a0;
            if (g_19d7cc0 != 0) {
                runtime_gcWriteBarrierDX(v251) /* arguments inferred */;
            } else {
                v251[1] = *(uint64_t*)v247;
            }
            *(uint64_t*)v247 = runtime_convT64(*(uint64_t*)v204) /* arguments inferred */;
            uint64_t *v252 = (uint64_t *)runtime_mapassign_faststr(0xc5a920, *(uint64_t*)v244, 0xcd1df6, 5) /* arguments inferred */;
            *v252 = 0xc415a0;
            if (g_19d7cc0 != 0) {
                runtime_gcWriteBarrierDX(v252) /* arguments inferred */;
            } else {
                v252[1] = *(uint64_t*)v247;
            }
            *(uint64_t*)v247 = runtime_convT64(*(uint64_t*)v233) /* arguments inferred */;
            uint64_t *v253 = (uint64_t *)runtime_mapassign_faststr(0xc5a920, *(uint64_t*)v244, 0xcd3c74, 7) /* arguments inferred */;
            *v253 = 0xc415a0;
            if (g_19d7cc0 != 0) {
                runtime_gcWriteBarrierCX(v253) /* arguments inferred */;
            } else {
                v253[1] = *(uint64_t*)v247;
            }
            *(uint64_t*)v123 = *(uint64_t*)v200;
            *(uint128_t*)v124 = *(uint128_t*)v201;
            *(uint64_t*)v247 = runtime_convTnoptr(0xc46860, v123, *(uint64_t*)v200) /* arguments inferred */;
            uint64_t *v254 = (uint64_t *)runtime_mapassign_faststr(0xc5a920, *(uint64_t*)v244, 0xcd489e, 8) /* arguments inferred */;
            *v254 = 0xc46860;
            if (g_19d7cc0 != 0) {
                runtime_gcWriteBarrierDX(v254) /* arguments inferred */;
            } else {
                v254[1] = *(uint64_t*)v247;
            }
            *(uint64_t*)v123 = *(uint64_t*)v202;
            *(uint128_t*)v124 = *(uint128_t*)v203;
            *(uint64_t*)v247 = runtime_convTnoptr(/* unknown arguments */);
            uint64_t *v255 = (uint64_t *)runtime_mapassign_faststr(0xc5a920, *(uint64_t*)v244, 0xcd3da1, 7) /* arguments inferred */;
            *v255 = 0xc46860;
            if (g_19d7cc0 != 0) {
                runtime_gcWriteBarrierDX(v255) /* arguments inferred */;
            } else {
                v255[1] = *(uint64_t*)v247;
            }
            *(uint64_t*)v123 = *(uint64_t*)v204;
            *(uint128_t*)v124 = *(uint128_t*)v205;
            *(uint64_t*)v247 = runtime_convTnoptr(/* unknown arguments */);
            v256 = runtime_mapassign_faststr(0xc5a920, *(uint64_t*)v244, 0xcd6a5e, 0xa) /* arguments inferred */;
            *(uint64_t*)v256 = 0xc46860;
            if (g_19d7cc0 != 0) {
                v256 = runtime_gcWriteBarrierDX(v256) /* arguments inferred */;
            } else {
                *(uint64_t*)(v256 + 8) = *(uint64_t*)v247;
            }
            flags_t v257 = __x86_float_bits64_compare_unordered__flags(mxcsr=v8, xmm0=(uint128_t)*(uint64_t*)v111, src=(uint64_t)*(uint64_t*)v195);
            if (__x86_cond_ne(v257) || !__x86_cond_np(v257)) {
                v258 = 1;
            } else {
                flags_t v259 = __x86_float_bits64_compare_unordered__flags(mxcsr=v8, xmm0=(uint128_t)*(uint64_t*)v113, src=(uint64_t)*(uint64_t*)v196);
                if (__x86_cond_ne(v259) || !__x86_cond_np(v259)) {
                    v258 = 1;
                } else {
                    *(uint64_t*)v123 = *(uint64_t*)v200;
                    *(uint128_t*)v124 = *(uint128_t*)v201;
                    uint64_t v260 = *(uint64_t*)v115;
                    *(uint64_t*)v120 = *(uint64_t*)v260;
                    *(uint128_t*)v122 = *(uint128_t*)(v260 + 8);
                    flags_t v261 = __x86_float_bits64_compare_unordered__flags(mxcsr=v8, xmm1=(uint128_t)*(uint64_t*)v120, src=(uint64_t)*(uint64_t*)v123);
                    if (__x86_cond_ne(v261) || __x86_cond_p(v261)) {
                        v258 = 1;
                    } else {
                        flags_t v262 = __x86_float_bits64_compare_unordered__flags(mxcsr=v8, xmm1=(uint128_t)*(uint64_t*)v122, src=(uint64_t)*(uint64_t*)v124);
                        if (__x86_cond_ne(v262) || !__x86_cond_np(v262)) {
                            v258 = 1;
                        } else {
                            flags_t v263 = __x86_float_bits64_compare_unordered__flags(mxcsr=v8, xmm1=(uint128_t)*(uint64_t*)(v1 - 0x490), src=(uint64_t)*(uint64_t*)(v1 - 0x4a8));
                            v256 = (v256 & 0xffffffffffffff00) | (uint8_t)__x86_cond_p(v263);
                            v258 = (uint32_t)((v260 & 0xffffffffffffff00) | (uint8_t)__x86_cond_ne(v263)) | v256;
                        }
                    }
                }
            }
            if (v258 == 0) {
                *(uint64_t*)v120 = *(uint64_t*)v202;
                *(uint128_t*)v122 = *(uint128_t*)v203;
                uint64_t v264 = *(uint64_t*)v117;
                *(uint64_t*)v123 = *(uint64_t*)v264;
                *(uint128_t*)v124 = *(uint128_t*)(v264 + 8);
                flags_t v265 = __x86_float_bits64_compare_unordered__flags(mxcsr=v8, xmm1=(uint128_t)*(uint64_t*)v123, src=(uint64_t)*(uint64_t*)v120);
                if (__x86_cond_ne(v265) || __x86_cond_p(v265)) {
                    v266 = 1;
                } else {
                    flags_t v267 = __x86_float_bits64_compare_unordered__flags(mxcsr=v8, xmm1=(uint128_t)*(uint64_t*)v124, src=(uint64_t)*(uint64_t*)v122);
                    if (__x86_cond_ne(v267) || !__x86_cond_np(v267)) {
                        v266 = 1;
                    } else {
                        flags_t v268 = __x86_float_bits64_compare_unordered__flags(mxcsr=v8, xmm1=(uint128_t)*(uint64_t*)(v1 - 0x4a8), src=(uint64_t)*(uint64_t*)(v1 - 0x490));
                        v256 = (v256 & 0xffffffffffffff00) | (uint8_t)__x86_cond_p(v268);
                        v266 = (uint32_t)((v264 & 0xffffffffffffff00) | (uint8_t)__x86_cond_ne(v268)) | v256;
                    }
                }
            } else {
                v266 = 1;
            }
            if (v266 == 0) {
                *(uint64_t*)v123 = *(uint64_t*)v204;
                *(uint128_t*)v124 = *(uint128_t*)v205;
                uint64_t v269 = *(uint64_t*)v119;
                *(uint64_t*)v120 = *(uint64_t*)v269;
                *(uint128_t*)v122 = *(uint128_t*)(v269 + 8);
                flags_t v270 = __x86_float_bits64_compare_unordered__flags(mxcsr=v8, xmm1=(uint128_t)*(uint64_t*)v120, src=(uint64_t)*(uint64_t*)v123);
                if (__x86_cond_ne(v270) || __x86_cond_p(v270)) {
                    v271 = 1;
                } else {
                    flags_t v272 = __x86_float_bits64_compare_unordered__flags(mxcsr=v8, xmm1=(uint128_t)*(uint64_t*)v122, src=(uint64_t)*(uint64_t*)v124);
                    if (__x86_cond_ne(v272) || !__x86_cond_np(v272)) {
                        v271 = 1;
                    } else {
                        flags_t v273 = __x86_float_bits64_compare_unordered__flags(mxcsr=v8, xmm1=(uint128_t)*(uint64_t*)(v1 - 0x490), src=(uint64_t)*(uint64_t*)(v1 - 0x4a8));
                        v256 = (v256 & 0xffffffffffffff00) | (uint8_t)__x86_cond_p(v273);
                        v271 = (uint32_t)((v269 & 0xffffffffffffff00) | (uint8_t)__x86_cond_ne(v273)) | (uint32_t)v256;
                    }
                }
                if ((uint8_t)v271 == 0) {
                    flags_t v274 = __x86_float_bits64_compare_unordered__flags(mxcsr=v8, xmm0=(uint128_t)*(uint64_t*)v164, src=(uint64_t)*(uint64_t*)v197);
                    v275 = (uint32_t)((v271 & 0xffffffffffffff00) | (uint8_t)__x86_cond_ne(v274)) | (uint32_t)((v256 & 0xffffffffffffff00) | (uint8_t)__x86_cond_p(v274));
                } else {
                    v275 = 1;
                }
            } else {
                v275 = 1;
            }
            uint64_t v276 = v1 - 0x5a9;
            *(uint8_t*)v276 = v275;
            uint64_t *v277 = (uint64_t *)runtime_mapassign_faststr(0xc5a920, *(uint64_t*)v244, 0xcd3c89, 7) /* arguments inferred */;
            *v277 = 0xc40d60;
            uint64_t v278 = (uint64_t)*(uint8_t*)v276 * 8 + 0x1401900;
            if (g_19d7cc0 != 0) {
                runtime_gcWriteBarrierDX(v277) /* arguments inferred */;
            } else {
                v277[1] = v278;
            }
            *(uint64_t*)v247 = runtime_convT64(*(uint64_t*)v212) /* arguments inferred */;
            uint64_t *v279 = (uint64_t *)runtime_mapassign_faststr(0xc5a920, *(uint64_t*)v244, 0xcd57da, 9) /* arguments inferred */;
            *v279 = 0xc42360;
            if (g_19d7cc0 != 0) {
                runtime_gcWriteBarrierDX(v279) /* arguments inferred */;
            } else {
                v279[1] = *(uint64_t*)v247;
            }
            *(uint64_t*)v247 = runtime_convT64(*(uint64_t*)v211) /* arguments inferred */;
            uint64_t *v280 = (uint64_t *)runtime_mapassign_faststr(0xc5a920, *(uint64_t*)v244, 0xcd6b76, 0xa) /* arguments inferred */;
            *v280 = 0xc42360;
            if (g_19d7cc0 != 0) {
                runtime_gcWriteBarrierCX(v280) /* arguments inferred */;
            } else {
                v280[1] = *(uint64_t*)v247;
            }
            *(uint64_t*)v247 = runtime_convTstring(*(uint64_t*)v237, *(uint64_t*)v238) /* arguments inferred */;
            uint64_t *v281 = (uint64_t *)runtime_mapassign_faststr(0xc5a920, *(uint64_t*)v244, 0xcd4a26, 8) /* arguments inferred */;
            *v281 = 0xc42c20;
            if (g_19d7cc0 != 0) {
                runtime_gcWriteBarrierR8(v281) /* arguments inferred */;
                v282 = *(uint64_t*)v198;
                v283 = __flags_x86_logic_and64(v282, v282);
            } else {
                v281[1] = *(uint64_t*)v247;
                v282 = *(uint64_t*)v198;
                v283 = __flags_x86_logic_and64(v282, v282);
            }
            if (!__x86_cond_e(v283)) {
                uint64_t v284 = ((uint64_t (*)())*(uint64_t*)(v282 + 0x18))(*(uint64_t*)v199) /* arguments inferred */;
                *(uint64_t*)v247 = runtime_convTstring(v284) /* arguments inferred */;
                uint64_t *v285 = (uint64_t *)runtime_mapassign_faststr(0xc5a920, *(uint64_t*)v244, 0xcd3fd8, 7) /* arguments inferred */;
                *v285 = 0xc42c20;
                if (g_19d7cc0 != 0) {
                    runtime_gcWriteBarrierDX(v285) /* arguments inferred */;
                } else {
                    v285[1] = *(uint64_t*)v247;
                }
                uint64_t v286 = ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v198 + 0x18))(*(uint64_t*)v199) /* arguments inferred */;
                uint64_t v287 = runtime_concatstring2(0, 0xd22ebd, 0x48, v286) /* arguments inferred */;
                *(uint64_t*)v247 = runtime_convTstring(v287) /* arguments inferred */;
                uint64_t *v288 = (uint64_t *)runtime_mapassign_faststr(0xc5a920, *(uint64_t*)v244, 0xcd0d42, 3) /* arguments inferred */;
                *v288 = 0xc42c20;
                if (g_19d7cc0 != 0) {
                    runtime_gcWriteBarrierR8(v288) /* arguments inferred */;
                } else {
                    v288[1] = *(uint64_t*)v247;
                }
            }
            uint64_t v289 = *(uint64_t*)(*(uint64_t*)v16);
            return ((uint64_t (*)())v289)(*(uint64_t*)v14, *(uint64_t*)v13, 0xc8, 0xc5a920, *(uint64_t*)v244, v289) /* arguments inferred */;
        }
        v141 = v141 + 0x30;
    }
    uint64_t v291;
    uint64_t v292;
    uint64_t v293;
    uint64_t v294;
    uint64_t v295;
    uint64_t v290 = runtime_makemap_small(v142, v152, v149, v141, 0xcd3da1, v155, 0xcd6a5e, v156, v159, &rsi=v291, &r8=v292, &r9=v293, &r10=v294, &r11=v295) /* arguments inferred */;
    uint64_t v296 = v1 - 0x458;
    *(uint64_t*)v296 = v290;
    uint64_t *v297 = (uint64_t *)runtime_mapassign_faststr(0xc5a920, v290, 0xcd08cc, 2, /*?*/ v291, /*?*/ v292, /*?*/ v293, /*?*/ v294, /*?*/ v295) /* arguments inferred */;
    *v297 = 0xc40d60;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierCX(v297) /* arguments inferred */;
    } else {
        v297[1] = 0x1401900;
    }
    uint64_t v298 = v1 - 0x3f8;
    *(uint128_t*)v298 = unknown_xmm15_a0738e;
    uint64_t v299 = v1 - 0x3e8;
    *(uint128_t*)v299 = unknown_xmm15_a0738e;
    uint64_t v300 = runtime_convTstring(*(uint64_t*)v158, *(uint64_t*)(v1 - 0x3b0)) /* arguments inferred */;
    *(uint64_t*)v298 = 0xc42c20;
    *(uint64_t*)(v1 - 0x3f0) = v300;
    *(uint64_t*)v299 = 0xc42360;
    *(uint64_t*)(v1 - 0x3e0) = 0x100fbe8;
    uint64_t v301 = fmt_Sprintf(0xd16795, 0x39, v298, 2, 2) /* arguments inferred */;
    uint64_t v302 = runtime_convTstring(v301) /* arguments inferred */;
    uint64_t v303 = v1 - 0x430;
    *(uint64_t*)v303 = v302;
    uint64_t *v304 = (uint64_t *)runtime_mapassign_faststr(0xc5a920, *(uint64_t*)v296, 0xcd0d42, 3) /* arguments inferred */;
    *v304 = 0xc42c20;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierR8(v304) /* arguments inferred */;
    } else {
        v304[1] = *(uint64_t*)v303;
    }
    uint64_t v305 = *(uint64_t*)(*(uint64_t*)v16);
    return ((uint64_t (*)())v305)(*(uint64_t*)v14, *(uint64_t*)v13, 0x190, 0xc5a920, *(uint64_t*)v296, v305) /* arguments inferred */;
}
