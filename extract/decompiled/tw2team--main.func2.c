struct s_509f20_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_509f20_2 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 56 calls with inferred arguments
uint64_t main_main_func2(uint64_t rax) {
    uint8_t v73;
    uint32_t v115;
    uint64_t v69, v70, v71, v72, v89, v101, v117, v118, v136, v137;
    flags_t v134;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdx;
    uint64_t v5 = rax;
    uint128_t v6 = xmm15;
    while (v1 - 0x7c0 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v5;
        runtime_morestack(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_50af7a + 8);
        v1 = unknown_rsp_50af7a;
        v2 = unknown_r14_50af7a;
        v3 = unknown_rbp_50af7a;
        v4 = unknown_rdx_50af7a;
        v6 = unknown_xmm15_50af7a;
    }
    uint64_t v7 = v1 - 0x840;
    uint64_t v8 = v1 - 8;
    *(uint64_t*)v8 = v3;
    uint64_t v9 = *(uint64_t*)(v4 + 0x10);
    uint64_t v10 = *(uint64_t*)(v4 + 0x28);
    uint64_t v11 = *(uint64_t*)(v4 + 0x18);
    uint32_t v12 = *(uint32_t*)(v4 + 0x20);
    uint64_t v13 = *(uint64_t*)(v4 + 0x90);
    uint64_t v14 = *(uint64_t*)(v4 + 8);
    uint8_t v15 = *(uint8_t*)v5;
    if (v15 == 0x30) {
        uint64_t v16 = v1 - 0x748;
        *(uint64_t*)v16 = v13;
        uint64_t v17 = tx2_internal_cluster___Envelop__AsShutdown(v5, v10, v9) /* arguments inferred */;
        uint64_t v18 = runtime_concatstring2(0, 0x543ad5, 0x15, v17) /* arguments inferred */;
        ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v16))(v18) /* arguments inferred */;
        return;
    }
    uint64_t v19 = v1 - 0x710;
    *(uint64_t*)v19 = v14;
    uint64_t v20 = v1 - 0x708;
    *(uint64_t*)v20 = v9;
    uint64_t v21 = v1 - 0x750;
    *(uint64_t*)v21 = v11;
    uint64_t v22 = v1 - 0x784;
    *(uint32_t*)v22 = v12;
    uint64_t v23 = v1 - 0x738;
    *(uint64_t*)v23 = v10;
    if (v15 != 0x42) {
        if (v15 != 0x43) return;
        uint32_t v25;
        uint8_t v24;
        uint64_t v26 = tx2_internal_cluster___Envelop__AsTeamReq(v5, v10, v9, &rbx=v25, &rcx=v24) /* arguments inferred */;
        if (v24 == 0) return v26;
        uint64_t *v27 = *(uint64_t **)v19;
        *v27 = *v27 + 1;
        uint64_t v28 = v1 - 0x6f0;
        *(uint128_t*)v28 = unknown_xmm15_50a476;
        struct s_509f20_2 *v29 = (struct s_509f20_2 *)*(uint64_t*)v20;
        if (v29->field_0 == 0 || v29->field_0 == 0x688038) {
            *(uint128_t*)v28 = unknown_xmm15_50a476;
        } else {
            uint64_t v30 = v29->field_8;
            *(uint64_t*)v28 = v29->field_0;
            *(uint64_t*)(v1 - 0x6e8) = v30;
        }
        uint64_t v31 = *(uint64_t*)(v1 - 0x6e8);
        if (*(uint64_t*)v28 == 0) return v26;
        uint64_t v32 = v1 - 0x77c;
        *(uint32_t*)v32 = v25;
        uint64_t v33 = v1 - 0x760;
        *(uint64_t*)v33 = *(uint64_t*)v28;
        uint64_t v34 = v1 - 0x728;
        *(uint64_t*)v34 = v31;
        uint32_t v35;
        uint64_t v37;
        uint64_t v36 = tx2_internal_team___Registry__RosterOf(*(uint64_t*)v21, *(uint32_t*)v22, *(uint64_t*)v28, &rbx=v35, &rdi=v37) /* arguments inferred */;
        uint64_t v38 = v1 - 0x780;
        *(uint32_t*)v38 = v35;
        uint64_t v39 = v1 - 0x758;
        *(uint64_t*)v39 = v37;
        uint64_t v40 = tx2_internal_cluster_TeamRoster_Encode(v36) /* arguments inferred */;
        if (*(uint64_t*)v33 != 0x532e20) {
            runtime_panicdottypeE(*(uint64_t*)v33, 0x532e20, 0x51d660) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v41 = tx2_internal_cluster___Node__Send(*(uint64_t*)v34, v40) /* arguments inferred */;
        if (v41 != 0) {
            return tx2_internal_logg___Logger__Error(*(uint64_t*)v23, 0x54038d, 0xf, v41) /* arguments inferred */;
        }
        uint64_t *v42 = (uint64_t *)(*(uint64_t*)v19 + 0x10);
        *v42 = *v42 + 1;
        uint64_t v43 = v1 - 0x6b8;
        *(uint128_t*)v43 = unknown_xmm15_50a562;
        uint64_t v44 = v1 - 0x6a8;
        *(uint128_t*)v44 = unknown_xmm15_50a562;
        uint64_t v45 = v1 - 0x698;
        *(uint128_t*)v45 = unknown_xmm15_50a562;
        uint64_t v46 = runtime_convT32(*(uint32_t*)v32) /* arguments inferred */;
        *(uint64_t*)v43 = 0x519ac0;
        *(uint64_t*)(v1 - 0x6b0) = v46;
        uint64_t v47 = runtime_convT64(*(uint64_t*)v39) /* arguments inferred */;
        *(uint64_t*)v44 = 0x519300;
        *(uint64_t*)(v1 - 0x6a0) = v47;
        uint64_t v48 = runtime_convT32(*(uint32_t*)v38) /* arguments inferred */;
        *(uint64_t*)v45 = 0x519ac0;
        *(uint64_t*)(v1 - 0x690) = v48;
        uint64_t v49 = fmt_Sprintf(0x54c05f, 0x53, v43, 3, 3) /* arguments inferred */;
        tx2_internal_logg___Logger__Info(*(uint64_t*)v23, v49) /* arguments inferred */;
        return;
    }
    uint64_t v50 = v1 - 0x718;
    *(uint64_t*)v50 = v4;
    uint64_t v51 = v1 - 0x160;
    *(uint128_t*)v51 = v6;
    uint64_t v52 = v1 - 0x178;
    uint64_t v53 = v1 - 0x850;
    *(uint64_t*)v53 = v8;
    uint64_t v54 = sub_462114(v5, v10, v9, v52, v11, v12, v13, v14, v15) /* arguments inferred */;
    uint64_t v55 = *(uint64_t*)v53;
    uint64_t v56 = tx2_internal_cluster___Envelop__AsTeamAsk(v54) /* arguments inferred */;
    *(uint64_t*)v51 = *(uint64_t*)v7;
    *(uint64_t*)v53 = v55;
    uint64_t v57 = sub_462454(v56) /* arguments inferred */;
    uint64_t v58 = *(uint64_t*)v51;
    *(uint64_t*)(v1 - 0x208) = v58;
    uint64_t v59 = v1 - 0x200;
    *(uint64_t*)v53 = *(uint64_t*)v53;
    uint64_t v60 = sub_462454(v57) /* arguments inferred */;
    uint64_t v61 = *(uint64_t*)v53;
    if ((uint8_t)v60 == 0) return v60;
    uint64_t *v62 = *(uint64_t **)v19;
    *v62 = *v62 + 1;
    uint64_t v63 = v1 - 0x700;
    *(uint128_t*)v63 = unknown_xmm15_50a04a;
    struct s_509f20_1 *v64 = (struct s_509f20_1 *)*(uint64_t*)v20;
    if (v64->field_0 == 0 || v64->field_0 == (uint64_t)&g_688038) {
        *(uint128_t*)v63 = unknown_xmm15_50a04a;
    } else {
        uint64_t v65 = v64->field_8;
        *(uint64_t*)v63 = v64->field_0;
        *(uint64_t*)(v1 - 0x6f8) = v65;
    }
    uint64_t v66 = *(uint64_t*)v63;
    uint64_t v67 = *(uint64_t*)(v1 - 0x6f8);
    if (v66 == 0) return v66;
    if (v66 != (uint64_t)&g_532e20) {
        runtime_panicdottypeE(v66, (uint64_t)&g_532e20, 0x51d660) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v68 = v1 - 0x730;
    *(uint64_t*)v68 = v67;
    if (*(uint8_t*)(*(uint64_t*)v50 + 0x30) == 0) {
        v69 = v1 - 0x2a0;
        *(uint128_t*)v69 = unknown_xmm15_50a04a;
        *(uint64_t*)v53 = v61;
        sub_462119(v66, (uint64_t)&g_532e20, v58, v1 - 0x2c8) /* arguments inferred */;
        v70 = *(uint64_t*)v53;
        *(uint64_t*)v69 = *(uint64_t*)(v1 - 0x1f8);
        *(uint64_t*)(v1 - 0x298) = *(uint64_t*)(v1 - 0x1f0);
        v71 = 1;
        v72 = 1;
        v73 = 0;
    } else {
        if (*(uint8_t*)v59 == 2) {
            uint64_t v74 = v1 - 0x170;
            v66 = tx2_internal_team___Registry__Profile(*(uint64_t*)v21, *(uint64_t*)v52, *(uint64_t*)v74) /* arguments inferred */;
            if ((uint8_t)v66 == 0) {
                uint64_t v75 = v1 - 0x6e0;
                *(uint128_t*)v75 = unknown_xmm15_50a120;
                uint64_t v76 = runtime_convTstring(*(uint64_t*)v52, *(uint64_t*)v74) /* arguments inferred */;
                *(uint64_t*)v75 = (uint64_t)&g_5199c0;
                *(uint64_t*)(v1 - 0x6d8) = v76;
                uint64_t v77;
                uint64_t v80;
                uint64_t v78;
                uint64_t v79 = fmt_Sprintf(&g_54c8d3, 0x81, v75, 1, 1, &rbx=v77, &rdi=v80, &rsi=v78) /* arguments inferred */;
                v66 = tx2_internal_logg___Logger__Info(*(uint64_t*)v23, v79, /*?*/ v77, /*?*/ v80, /*?*/ v78) /* arguments inferred */;
            }
        }
        *(uint64_t*)v53 = v61;
        uint64_t v81 = sub_462470(v66) /* arguments inferred */;
        *(uint64_t*)v53 = *(uint64_t*)v53;
        sub_462122(v81) /* arguments inferred */;
        uint64_t v82 = *(uint64_t*)v53;
        *(uint64_t*)(v1 - 0x5b8) = *(uint64_t*)(v1 - 0x4b8);
        *(uint64_t*)(v1 - 0x5b0) = *(uint64_t*)(v1 - 0x4b0);
        *(uint64_t*)(v1 - 0x5a8) = *(uint64_t*)(v1 - 0x4a8);
        *(uint32_t*)(v1 - 0x5a0) = *(uint32_t*)(v1 - 0x4a0);
        *(uint64_t*)(v1 - 0x598) = *(uint64_t*)(v1 - 0x498);
        *(uint64_t*)(v1 - 0x590) = *(uint64_t*)(v1 - 0x490);
        *(uint64_t*)(v1 - 0x588) = *(uint64_t*)(v1 - 0x488);
        *(uint64_t*)(v1 - 0x580) = *(uint64_t*)(v1 - 0x480);
        *(uint64_t*)(v1 - 0x578) = *(uint64_t*)(v1 - 0x478);
        *(uint64_t*)(v1 - 0x570) = *(uint64_t*)(v1 - 0x470);
        *(uint64_t*)(v1 - 0x568) = *(uint64_t*)(v1 - 0x468);
        *(uint64_t*)(v1 - 0x560) = *(uint64_t*)(v1 - 0x460);
        *(uint32_t*)(v1 - 0x558) = *(uint32_t*)(v1 - 0x458);
        uint64_t v83 = *(uint64_t*)(v1 - 0x450);
        *(uint64_t*)(v1 - 0x550) = v83;
        *(uint128_t*)(v1 - 0x548) = *(uint128_t*)(v1 - 0x448);
        uint64_t v85;
        uint64_t v84;
        uint64_t v86 = time_Now(v83, &rbx=v85, &rcx=v84) /* arguments inferred */;
        uint64_t v87 = v1 - 0x6d0;
        *(uint64_t*)v87 = v86;
        *(uint64_t*)(v1 - 0x6c8) = v85;
        *(uint64_t*)(v1 - 0x6c0) = v84;
        uint64_t v88 = *(uint64_t*)v87;
        v89 = (!((v88 >> 63) & 1)) ? v88 : (v88 << 1) >> 0x1f;
        uint64_t v90 = *(uint8_t*)v59;
        uint64_t v91 = *(uint64_t*)(v1 - 0x170);
        uint64_t v92 = *(uint32_t*)(v1 - 0x168);
        *(uint64_t*)v53 = v82;
        uint64_t v93 = *(uint64_t*)v52;
        uint64_t v94;
        sub_462470(v89, &rbx=v94) /* arguments inferred */;
        v70 = *(uint64_t*)v53;
        uint64_t v95 = (int32_t)((uint32_t)v88 & 0x3fffffff);
        int64_t v96 = (uint64_t)(((__int128)(int64_t)0x431bde82d7b634db * (__int128)(int64_t)(v95)) >> 64);
        v69 = tx2_internal_team___Registry__Do(*(uint64_t*)v21, v90, v93, v91, v92, (uint64_t)(v96 >> 18) - (uint64_t)((int64_t)v95 >> 63) + v94 * 0x3e8 - 0x3883122cd800, v90, v91, v92, &rbx=v71, &rdi=v73, &rsi=v72) /* arguments inferred */;
        v62 = *(uint64_t **)v19;
    }
    if (v72 != 0) {
        uint64_t *v97 = v62 + 1 /* 8 bytes */;
        *v97 = *v97 + 1;
    }
    uint64_t v98 = v1 - 0x770;
    *(uint64_t*)v98 = v72;
    if (v71 != 0) {
        uint64_t v99 = v1 - 0x768;
        *(uint64_t*)v99 = v71;
        uint64_t v100 = v1 - 0x789;
        *(uint8_t*)v100 = v73;
        v101 = 0;
        while (true) {
            uint64_t v102 = v1 - 0x758;
            *(uint64_t*)v102 = v101;
            uint64_t v103 = v1 - 0x720;
            *(uint64_t*)v103 = v69;
            uint64_t v104 = v1 - 0x338;
            *(uint64_t*)v104 = *(uint64_t*)v69;
            uint64_t v105 = v1 - 0x330;
            *(uint64_t*)v53 = v70;
            uint64_t v106 = sub_462462(v69) /* arguments inferred */;
            uint64_t v107 = v1 - 0x788;
            *(uint32_t*)v107 = *(uint32_t*)(v1 - 0x204);
            *(uint64_t*)v53 = *(uint64_t*)v53;
            sub_462122(v106) /* arguments inferred */;
            uint64_t v108 = *(uint64_t*)v53;
            uint64_t v109;
            uint64_t v110 = tx2_internal_team___Registry__Profile(*(uint64_t*)v21, *(uint64_t*)v104, *(uint64_t*)v105, &rcx=v109) /* arguments inferred */;
            *(uint64_t*)v53 = v108;
            uint64_t v111 = sub_462470(v110) /* arguments inferred */;
            *(uint64_t*)v53 = *(uint64_t*)v53;
            uint8_t v112 = sub_462470(v111) /* arguments inferred */;
            uint64_t v113 = *(uint64_t*)v53;
            if (v112 != 0) {
                uint32_t v114 = main_mapIDForSpace(*(uint64_t*)v68, *(uint32_t*)(v1 - 0x3d8), /*?*/ v109) /* arguments inferred */;
                v115 = (uint64_t)(v114 != 0 ? v114 : *(uint32_t*)v107);
            } else {
                v115 = *(uint32_t*)v107;
            }
            uint64_t v116 = *(uint64_t*)v98;
            if ((int64_t)v116 > 6) {
                if ((int64_t)v116 > 0xa) {
                    if ((int64_t)v116 > 0xc) {
                        if (v116 != 0xd) {
                            if (v116 != 0xe) {
                                v117 = 0xc;
                                v118 = (uint64_t)&g_53ef4a;
                            } else {
                                v117 = 0x15;
                                v118 = (uint64_t)&g_543aab;
                            }
                        } else {
                            v117 = 0x39;
                            v118 = (uint64_t)&g_54b25d;
                        }
                    } else if (v116 != 0xb) {
                        v117 = 0x1b;
                        v118 = (uint64_t)&g_5460dc;
                    } else {
                        v117 = 0x15;
                        v118 = (uint64_t)&g_543a2d;
                    }
                } else if ((int64_t)v116 > 8) {
                    if (v116 != 9) {
                        v117 = 0x21;
                        v118 = (uint64_t)&g_547c0a;
                    } else {
                        v117 = 0x21;
                        v118 = (uint64_t)&g_547be9;
                    }
                } else if (v116 != 7) {
                    v117 = 0x18;
                    v118 = (uint64_t)&g_5450bd;
                } else {
                    v117 = 0x1b;
                    v118 = (uint64_t)&g_5460c1;
                }
            } else if ((int64_t)v116 > 2) {
                if ((int64_t)v116 > 4) {
                    if (v116 != 5) {
                        v117 = 0xf;
                        v118 = (uint64_t)&g_54047d;
                    } else {
                        v117 = 0x2a;
                        v118 = (uint64_t)&g_549714;
                    }
                } else if (v116 != 3) {
                    v117 = 0x30;
                    v118 = (uint64_t)&g_54a5e0;
                } else {
                    v117 = 0x27;
                    v118 = (uint64_t)&g_548f1b;
                }
            } else if (v116 != 0) {
                if (v116 != 1) {
                    if (v116 != 2) {
                        v117 = 0xc;
                        v118 = (uint64_t)&g_53ef4a;
                    } else {
                        v117 = 0x12;
                        v118 = (uint64_t)&g_541cab;
                    }
                } else {
                    v117 = 0x15;
                    v118 = (uint64_t)&g_543b14;
                }
            } else {
                v117 = 0;
                v118 = 0;
            }
            uint64_t v119 = v1 - 0x538;
            *(uint64_t*)v53 = v113;
            uint64_t v120 = sub_462470(v116, v118, v117, v119, v1 - 0x320) /* arguments inferred */;
            *(uint64_t*)v53 = *(uint64_t*)v53;
            uint64_t v121 = sub_462122(v120) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x638) = *(uint64_t*)v119;
            *(uint64_t*)(v1 - 0x630) = *(uint64_t*)(v1 - 0x530);
            *(uint64_t*)(v1 - 0x628) = *(uint64_t*)(v1 - 0x528);
            *(uint32_t*)(v1 - 0x620) = *(uint32_t*)(v1 - 0x520);
            *(uint64_t*)(v1 - 0x618) = *(uint64_t*)(v1 - 0x518);
            *(uint64_t*)(v1 - 0x610) = *(uint64_t*)(v1 - 0x510);
            *(uint64_t*)(v1 - 0x608) = *(uint64_t*)(v1 - 0x508);
            *(uint64_t*)(v1 - 0x600) = *(uint64_t*)(v1 - 0x500);
            *(uint64_t*)(v1 - 0x5f8) = *(uint64_t*)(v1 - 0x4f8);
            *(uint64_t*)(v1 - 0x5f0) = *(uint64_t*)(v1 - 0x4f0);
            *(uint64_t*)(v1 - 0x5e8) = *(uint64_t*)(v1 - 0x4e8);
            *(uint64_t*)(v1 - 0x5e0) = *(uint64_t*)(v1 - 0x4e0);
            *(uint32_t*)(v1 - 0x5d8) = *(uint32_t*)(v1 - 0x4d8);
            *(uint64_t*)(v1 - 0x5d0) = *(uint64_t*)(v1 - 0x4d0);
            *(uint128_t*)(v1 - 0x5c8) = *(uint128_t*)(v1 - 0x4c8);
            *(uint64_t*)v53 = *(uint64_t*)v53;
            uint64_t v122;
            uint64_t v123 = sub_46210f(v121, &rbx=v122) /* arguments inferred */;
            *(uint32_t*)(v1 - 0xb8) = v115;
            *(uint64_t*)(v1 - 0xb0) = *(uint64_t*)v104;
            *(uint64_t*)(v1 - 0xa8) = *(uint64_t*)v105;
            *(uint8_t*)(v1 - 0xa0) = *(uint8_t*)(v1 - 0x328);
            *(uint8_t*)(v1 - 0x9f) = v123;
            *(uint64_t*)(v1 - 0x98) = v122;
            *(uint64_t*)(v1 - 0x90) = v117;
            *(uint64_t*)v53 = *(uint64_t*)v53;
            uint64_t v124 = sub_462470(v123) /* arguments inferred */;
            *(uint64_t*)v53 = *(uint64_t*)v53;
            uint64_t v125 = sub_462446(v124) /* arguments inferred */;
            v70 = *(uint64_t*)v53;
            uint64_t v126 = tx2_internal_cluster_TeamRst_Encode(v125) /* arguments inferred */;
            uint64_t v127;
            uint64_t v128 = tx2_internal_cluster___Node__Send(*(uint64_t*)v68, v126, &rbx=v127) /* arguments inferred */;
            if (v128 != 0) {
                tx2_internal_logg___Logger__Error(*(uint64_t*)v23, 0x543a42, 0x15, v128, /*?*/ v127) /* arguments inferred */;
            } else {
                uint64_t *v129 = (uint64_t *)(*(uint64_t*)v19 + 0x18);
                *v129 = *v129 + 1;
            }
            v101 = *(uint64_t*)v102 + 1;
            if ((int64_t)*(uint64_t*)v99 <= (int64_t)v101) break;
            v69 = *(uint64_t*)v103 + 0x98;
        }
        v72 = *(uint64_t*)v98;
        v73 = *(uint8_t*)v100;
    }
    if (v73 != 0) {
        uint64_t v130 = tx2_internal_team___Registry__RosterOf(*(uint64_t*)v21, *(uint32_t*)v22) /* arguments inferred */;
        uint64_t v131 = tx2_internal_cluster_TeamRoster_Encode(v130) /* arguments inferred */;
        uint64_t v132;
        uint64_t v133 = tx2_internal_cluster___Node__Send(*(uint64_t*)v68, v131, &rbx=v132) /* arguments inferred */;
        if (v133 != 0) {
            tx2_internal_logg___Logger__Error(*(uint64_t*)v23, 0x541d17, 0x12, v133, /*?*/ v132) /* arguments inferred */;
            v72 = *(uint64_t*)v98;
            v134 = __flags_x86_logic_and64(v72, v72);
        } else {
            uint64_t *v135 = (uint64_t *)(*(uint64_t*)v19 + 0x10);
            *v135 = *v135 + 1;
            v72 = *(uint64_t*)v98;
            v134 = __flags_x86_logic_and64(v72, v72);
        }
    } else {
        v134 = __flags_x86_logic_and64(v72, v72);
    }
    if (__x86_cond_e(v134)) {
        v136 = 0x53c72d;
        v137 = 2;
    } else if ((int64_t)v72 > 6) {
        if ((int64_t)v72 > 0xa) {
            if ((int64_t)v72 > 0xc) {
                if (v72 != 0xd) {
                    if (v72 != 0xe) {
                        v136 = 0x53ef4a;
                        v137 = 0xc;
                    } else {
                        v136 = 0x543aab;
                        v137 = 0x15;
                    }
                } else {
                    v136 = 0x54b25d;
                    v137 = 0x39;
                }
            } else if (v72 != 0xb) {
                v136 = 0x5460dc;
                v137 = 0x1b;
            } else {
                v136 = 0x543a2d;
                v137 = 0x15;
            }
        } else if ((int64_t)v72 > 8) {
            if (v72 != 9) {
                v136 = 0x547c0a;
                v137 = 0x21;
            } else {
                v136 = 0x547be9;
                v137 = 0x21;
            }
        } else if (v72 != 7) {
            v136 = 0x5450bd;
            v137 = 0x18;
        } else {
            v136 = 0x5460c1;
            v137 = 0x1b;
        }
    } else if ((int64_t)v72 > 2) {
        if ((int64_t)v72 > 4) {
            if (v72 != 5) {
                v136 = 0x54047d;
                v137 = 0xf;
            } else {
                v136 = 0x549714;
                v137 = 0x2a;
            }
        } else if (v72 != 3) {
            v136 = 0x54a5e0;
            v137 = 0x30;
        } else {
            v136 = 0x548f1b;
            v137 = 0x27;
        }
    } else if (v72 != 1) {
        if (v72 != 2) {
            v136 = 0x53ef4a;
            v137 = 0xc;
        } else {
            v136 = 0x541cab;
            v137 = 0x12;
        }
    } else {
        v136 = 0x543b14;
        v137 = 0x15;
    }
    uint64_t v138 = v1 - 0x740;
    *(uint64_t*)v138 = v136;
    uint64_t v139 = v1 - 0x778;
    *(uint64_t*)v139 = v137;
    uint64_t v140 = main_teamOpName(*(uint8_t*)v59) /* arguments inferred */;
    uint64_t v141 = v1 - 0x688;
    *(uint64_t*)v53 = v70;
    uint64_t v142 = sub_462130(v140) /* arguments inferred */;
    uint64_t v143 = runtime_convTstring(v142) /* arguments inferred */;
    *(uint64_t*)v141 = 0x5199c0;
    *(uint64_t*)(v1 - 0x680) = v143;
    uint64_t v144 = runtime_convTstring(*(uint64_t*)(v1 - 0x1f8), *(uint64_t*)(v1 - 0x1f0), 0x5199c0) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x678) = 0x5199c0;
    *(uint64_t*)(v1 - 0x670) = v144;
    *(uint64_t*)(v1 - 0x668) = 0x519b40;
    *(uint64_t*)(v1 - 0x660) = (uint64_t)*(uint8_t*)v59 * 8 + 0x622f80;
    uint64_t v145 = runtime_convTstring(*(uint64_t*)v52, *(uint64_t*)(v1 - 0x170), 0x5199c0) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x658) = 0x5199c0;
    *(uint64_t*)(v1 - 0x650) = v145;
    uint64_t v146 = runtime_convTstring(*(uint64_t*)v138, *(uint64_t*)v139, 0x5199c0) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x648) = 0x5199c0;
    *(uint64_t*)(v1 - 0x640) = v146;
    uint64_t v147 = fmt_Sprintf(0x54973e, 0x2b, v141, 5, 5) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v23, v147) /* arguments inferred */;
    return;
}
