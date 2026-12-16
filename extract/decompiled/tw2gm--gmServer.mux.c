// assumes: go_internal_amd64 at 103 calls with inferred arguments
uint64_t main___gmServer__mux(uint64_t rax) {
    extern uint32_t g_e0ff30;
    uint64_t v5, v36, v37, v42, v65, v66, v67, v68, v129;
    uint64_t *v41;
    uint64_t *v134;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    while (true) {
        v5 = v1 - 0xf8;
        if (v5 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_8b9191 + 8);
        v1 = unknown_rsp_8b9191;
        v2 = unknown_r14_8b9191;
        v3 = unknown_rbp_8b9191;
    }
    uint64_t v6 = v1 - 8;
    *(uint64_t*)v6 = v3;
    uint64_t v7 = v1 + 8;
    *(uint64_t*)v7 = v4;
    uint64_t v8 = runtime_newobject(&g_929aa0) /* arguments inferred */;
    uint64_t v9 = v1 - 0x140;
    *(uint64_t*)v9 = v8;
    net_http___ServeMux__Handle(v8, &g_94c348, 3, &g_aac720, &g_9c8190) /* arguments inferred */;
    uint64_t v10;
    uint64_t v11;
    uint64_t v12;
    uint64_t v13;
    net_http___ServeMux__Handle(*(uint64_t*)v9, &g_94c77b, 4, &g_aac720, &g_9c8190, &rbx=v10, &rcx=v11, &rdi=v12, &rsi=v13) /* arguments inferred */;
    uint64_t v14 = runtime_newobject(&g_90dc00, /*?*/ v10, /*?*/ v11, /*?*/ v12, /*?*/ v13) /* arguments inferred */;
    *(uint64_t*)v14 = (uint64_t)main___gmServer__mux_func2 /* 0x8c7940 */;
    if (g_e0ff30 != 0) {
        v14 = runtime_gcWriteBarrierDX(v14) /* arguments inferred */;
    } else {
        *(uint64_t*)(v14 + 8) = *(uint64_t*)v7;
    }
    if (v14 == 0) {
        runtime_gopanic(0x8ec380, 0xaaac50) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v15;
    uint64_t v16;
    uint64_t v17;
    uint64_t v18;
    net_http___ServeMux__Handle(*(uint64_t*)v9, &g_94e617, 8, &g_aac720, v14, &rbx=v15, &rcx=v16, &rdi=v17, &rsi=v18) /* arguments inferred */;
    uint64_t v19 = runtime_newobject(&g_90dc00, /*?*/ v15, /*?*/ v16, /*?*/ v17, /*?*/ v18) /* arguments inferred */;
    *(uint64_t*)v19 = (uint64_t)main___gmServer__mux_func3 /* 0x8c7120 */;
    if (g_e0ff30 != 0) {
        v19 = runtime_gcWriteBarrierDX(v19) /* arguments inferred */;
    } else {
        *(uint64_t*)(v19 + 8) = *(uint64_t*)v7;
    }
    if (v19 == 0) {
        runtime_gopanic(0x8ec380, 0xaaac50) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v20;
    uint64_t v21;
    uint64_t v22;
    uint64_t v23;
    net_http___ServeMux__Handle(*(uint64_t*)v9, &g_952666, 0xe, &g_aac720, v19, &rbx=v20, &rcx=v21, &rdi=v22, &rsi=v23) /* arguments inferred */;
    uint64_t v24 = runtime_newobject(&g_90dc00, /*?*/ v20, /*?*/ v21, /*?*/ v22, /*?*/ v23) /* arguments inferred */;
    *(uint64_t*)v24 = (uint64_t)main___gmServer__mux_func4 /* 0x8c6fc0 */;
    if (g_e0ff30 != 0) {
        v24 = runtime_gcWriteBarrierDX(v24) /* arguments inferred */;
    } else {
        *(uint64_t*)(v24 + 8) = *(uint64_t*)v7;
    }
    if (v24 == 0) {
        runtime_gopanic(0x8ec380, 0xaaac50) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v25;
    uint64_t v26;
    uint64_t v27;
    uint64_t v28;
    net_http___ServeMux__Handle(*(uint64_t*)v9, &g_951ad5, 0xd, &g_aac720, v24, &rbx=v25, &rcx=v26, &rdi=v27, &rsi=v28) /* arguments inferred */;
    uint64_t v29 = runtime_newobject(&g_90dc00, /*?*/ v25, /*?*/ v26, /*?*/ v27, /*?*/ v28) /* arguments inferred */;
    *(uint64_t*)v29 = (uint64_t)main___gmServer__mux_func5 /* 0x8c6ac0 */;
    if (g_e0ff30 != 0) {
        v29 = runtime_gcWriteBarrierDX(v29) /* arguments inferred */;
    } else {
        *(uint64_t*)(v29 + 8) = *(uint64_t*)v7;
    }
    if (v29 == 0) {
        runtime_gopanic(0x8ec380, 0xaaac50) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v30 = net_http___ServeMux__Handle(*(uint64_t*)v9, &g_9534b5, 0xf, &g_aac720, v29) /* arguments inferred */;
    uint64_t v31 = v1 - 0xd8;
    uint64_t v32 = v1 - 0x108;
    uint64_t v33 = v1 - 0x188;
    *(uint64_t*)v33 = v6;
    sub_463650(v30) /* arguments inferred */;
    uint64_t v34 = *(uint64_t*)v33;
    *(uint64_t*)v31 = (uint64_t)&g_953497;
    *(uint64_t*)(v1 - 0xd0) = 0xf;
    *(uint64_t*)(v1 - 0xc8) = (uint64_t)&g_952674;
    *(uint64_t*)(v1 - 0xc0) = 0xe;
    *(uint64_t*)(v1 - 0xb8) = (uint64_t)&g_95465f;
    *(uint64_t*)(v1 - 0xb0) = 0x10;
    *(uint64_t*)(v1 - 0xa8) = (uint64_t)&g_95466f;
    *(uint64_t*)(v1 - 0xa0) = 0x10;
    *(uint64_t*)(v1 - 0x98) = (uint64_t)&g_959bad;
    *(uint64_t*)(v1 - 0x90) = 0x14;
    uint64_t v35 = 0;
    while (true) {
        v36 = v1 - 0x148;
        *(uint64_t*)v36 = v35;
        v37 = v1 - 0x110;
        *(uint64_t*)v37 = v31;
        uint64_t v38 = v1 - 0x138;
        *(uint64_t*)v38 = *(uint64_t*)v31;
        uint64_t v39 = *(uint64_t*)(v31 + 8);
        uint64_t v40 = v1 - 0x150;
        *(uint64_t*)v40 = v39;
        v41 = (uint64_t *)runtime_newobject(&g_919a60, v39, v35) /* arguments inferred */;
        *v41 = (uint64_t)main___gmServer__mux_func6 /* 0x8c69c0 */;
        if (g_e0ff30 != 0) {
            v41 = (uint64_t *)runtime_gcWriteBarrierDX(v41) /* arguments inferred */;
        } else {
            v41[1] = *(uint64_t*)v7;
        }
        v41[3] = *(uint64_t*)v40;
        if (g_e0ff30 != 0) {
            v41 = (uint64_t *)runtime_gcWriteBarrierBX(v41, *(uint64_t*)v38) /* arguments inferred */;
        } else {
            v41[2] = *(uint64_t*)v38;
        }
        if (v41 == 0) {
            runtime_gopanic(0x8ec380, 0xaaac50) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        v42 = net_http___ServeMux__Handle(*(uint64_t*)v9) /* arguments inferred */;
        v35 = *(uint64_t*)v36 + 1;
        if ((int64_t)v35 >= 5) break;
        v31 = *(uint64_t*)v37 + 0x10;
    }
    uint64_t v43 = tx2_internal_server_gmMapImgHandler(v42) /* arguments inferred */;
    uint64_t v44;
    uint64_t v45;
    uint64_t v46;
    net_http___ServeMux__Handle(*(uint64_t*)v9, &g_95039f, 0xb, v43, &rbx=v44, &rcx=v45, &rdi=v46) /* arguments inferred */;
    uint64_t v47 = runtime_newobject(&g_90dc00, /*?*/ v44, /*?*/ v45, /*?*/ v46) /* arguments inferred */;
    *(uint64_t*)v47 = (uint64_t)main___gmServer__mux_func7 /* 0x8c65e0 */;
    if (g_e0ff30 != 0) {
        v47 = runtime_gcWriteBarrierDX(v47) /* arguments inferred */;
    } else {
        *(uint64_t*)(v47 + 8) = *(uint64_t*)v7;
    }
    if (v47 == 0) {
        runtime_gopanic(0x8ec380, 0xaaac50) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v48;
    uint64_t v49;
    uint64_t v50;
    uint64_t v51;
    net_http___ServeMux__Handle(*(uint64_t*)v9, &g_952682, 0xe, &g_aac720, v47, &rbx=v48, &rcx=v49, &rdi=v50, &rsi=v51) /* arguments inferred */;
    uint64_t v52 = runtime_newobject(&g_90dc00, /*?*/ v48, /*?*/ v49, /*?*/ v50, /*?*/ v51) /* arguments inferred */;
    uint64_t v53 = v1 - 0x118;
    *(uint64_t*)v53 = v52;
    *(uint64_t*)v52 = (uint64_t)main___gmServer__mux_func9 /* 0x8c6480 */;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierCX(v52) /* arguments inferred */;
    } else {
        *(uint64_t*)(v52 + 8) = *(uint64_t*)v7;
    }
    uint64_t v54 = runtime_newobject(&g_90dc00) /* arguments inferred */;
    uint64_t v55 = v1 - 0x120;
    *(uint64_t*)v55 = v54;
    *(uint64_t*)v54 = (uint64_t)main___gmServer__mux_func10 /* 0x8c6340 */;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierCX(v54) /* arguments inferred */;
    } else {
        *(uint64_t*)(v54 + 8) = *(uint64_t*)v7;
    }
    uint64_t *v56 = (uint64_t *)runtime_newobject(&g_92cec0) /* arguments inferred */;
    *v56 = (uint64_t)main___gmServer__mux_func11 /* 0x8c5f40 */;
    v56[1] = (uint64_t)&g_9c8198;
    if (g_e0ff30 != 0) {
        uint64_t v57 = runtime_gcWriteBarrierDX(v56) /* arguments inferred */;
        uint64_t v58 = runtime_gcWriteBarrierR8(v57) /* arguments inferred */;
        v56 = (uint64_t *)runtime_gcWriteBarrierR9(v58) /* arguments inferred */;
    } else {
        v56[2] = *(uint64_t*)v53;
        v56[3] = *(uint64_t*)v7;
        v56[4] = *(uint64_t*)v55;
    }
    uint64_t v59 = v1 - 0x128;
    *(uint64_t*)v59 = (uint64_t)v56;
    uint64_t v60 = v1 - 0x88;
    *(uint64_t*)v33 = v34;
    uint64_t v61 = sub_463642(v56) /* arguments inferred */;
    *(uint64_t*)v60 = (uint64_t)&g_951aef;
    *(uint64_t*)(v1 - 0x80) = 0xd;
    *(uint64_t*)(v1 - 0x78) = (uint64_t)&g_956f57;
    *(uint64_t*)(v1 - 0x70) = 0x12;
    *(uint64_t*)(v1 - 0x68) = (uint64_t)&g_95ce5a;
    *(uint64_t*)(v1 - 0x60) = 0x16;
    *(uint64_t*)(v1 - 0x58) = (uint64_t)&g_95e62b;
    *(uint64_t*)(v1 - 0x50) = 0x17;
    *(uint64_t*)(v1 - 0x48) = (uint64_t)&g_95ce70;
    *(uint64_t*)(v1 - 0x40) = 0x16;
    *(uint64_t*)(v1 - 0x38) = (uint64_t)&g_959bd5;
    *(uint64_t*)(v1 - 0x30) = 0x14;
    *(uint64_t*)(v1 - 0x28) = (uint64_t)&g_95b42c;
    *(uint64_t*)(v1 - 0x20) = 0x15;
    *(uint64_t*)(v1 - 0x18) = (uint64_t)&g_95ce86;
    *(uint64_t*)(v1 - 0x10) = 0x16;
    uint64_t v62 = 0;
    while (true) {
        uint64_t v63 = *(uint64_t*)v60;
        uint64_t v64 = *(uint64_t*)(v60 + 8);
        if (v61 == 0) {
            runtime_gopanic(0x8ec380, 0xaaac50) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        *(uint64_t*)v36 = v62;
        *(uint64_t*)v37 = v60;
        net_http___ServeMux__Handle(*(uint64_t*)v9, v63, v64, &g_aac720, v61, &rbx=v65, &rcx=v66, &rdi=v67, &rsi=v68) /* arguments inferred */;
        v62 = *(uint64_t*)v36 + 1;
        if ((int64_t)v62 >= 8) break;
        v60 = *(uint64_t*)v37 + 0x10;
        v61 = *(uint64_t*)v59;
    }
    uint64_t *v69 = (uint64_t *)runtime_newobject(&g_925d40, /*?*/ v65, /*?*/ v66, /*?*/ v67, /*?*/ v68) /* arguments inferred */;
    *v69 = (uint64_t)main___gmServer__mux_func12 /* 0x8c45a0 */;
    v69[1] = (uint64_t)&g_9c8198;
    if (g_e0ff30 != 0) {
        uint64_t v70 = runtime_gcWriteBarrierDX(v69) /* arguments inferred */;
        v69 = (uint64_t *)runtime_gcWriteBarrierR8(v70) /* arguments inferred */;
    } else {
        v69[2] = *(uint64_t*)v53;
        v69[3] = *(uint64_t*)v7;
    }
    if (v69 == 0) {
        runtime_gopanic(0x8ec380, 0xaaac50) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    net_http___ServeMux__Handle(*(uint64_t*)v9, &g_95b417, 0x15, &g_aac720, v69) /* arguments inferred */;
    uint64_t v71;
    uint64_t v72;
    uint64_t v73;
    uint64_t v74;
    net_http___ServeMux__Handle(*(uint64_t*)v9, &g_955a33, 0x11, &g_aac720, *(uint64_t*)v59, &rbx=v71, &rcx=v72, &rdi=v73, &rsi=v74) /* arguments inferred */;
    uint64_t v75 = runtime_newobject(&g_90dc00, /*?*/ v71, /*?*/ v72, /*?*/ v73, /*?*/ v74) /* arguments inferred */;
    *(uint64_t*)v75 = (uint64_t)main___gmServer__mux_func13 /* 0x8c34a0 */;
    if (g_e0ff30 != 0) {
        v75 = runtime_gcWriteBarrierDX(v75) /* arguments inferred */;
    } else {
        *(uint64_t*)(v75 + 8) = *(uint64_t*)v7;
    }
    if (v75 == 0) {
        runtime_gopanic(0x8ec380, 0xaaac50) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v76;
    uint64_t v77;
    uint64_t v78;
    uint64_t v79;
    net_http___ServeMux__Handle(*(uint64_t*)v9, &g_950ec2, 0xc, &g_aac720, v75, &rbx=v76, &rcx=v77, &rdi=v78, &rsi=v79) /* arguments inferred */;
    uint64_t *v80 = (uint64_t *)runtime_newobject(&g_92cec0, /*?*/ v76, /*?*/ v77, /*?*/ v78, /*?*/ v79) /* arguments inferred */;
    *v80 = (uint64_t)main___gmServer__mux_func14 /* 0x8c26a0 */;
    v80[1] = (uint64_t)&g_9c8198;
    if (g_e0ff30 != 0) {
        uint64_t v81 = runtime_gcWriteBarrierR8(v80) /* arguments inferred */;
        uint64_t v82 = runtime_gcWriteBarrierR9(v81) /* arguments inferred */;
        v80 = (uint64_t *)runtime_gcWriteBarrierR8(v82) /* arguments inferred */;
    } else {
        v80[2] = *(uint64_t*)v53;
        v80[3] = *(uint64_t*)v7;
        v80[4] = *(uint64_t*)v55;
    }
    if (v80 == 0) {
        runtime_gopanic(0x8ec380, 0xaaac50) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v83;
    uint64_t v84;
    uint64_t v85;
    uint64_t v86;
    net_http___ServeMux__Handle(*(uint64_t*)v9, &g_955a22, 0x11, &g_aac720, v80, &rbx=v83, &rcx=v84, &rdi=v85, &rsi=v86) /* arguments inferred */;
    uint64_t *v87 = (uint64_t *)runtime_newobject(&g_925c80, /*?*/ v83, /*?*/ v84, /*?*/ v85, /*?*/ v86) /* arguments inferred */;
    *v87 = (uint64_t)main___gmServer__mux_func15 /* 0x8bed20 */;
    if (g_e0ff30 != 0) {
        v87 = (uint64_t *)runtime_gcWriteBarrierDX(v87) /* arguments inferred */;
    } else {
        v87[1] = *(uint64_t*)v7;
    }
    v87[2] = (uint64_t)&g_9c8198;
    if (g_e0ff30 != 0) {
        v87 = (uint64_t *)runtime_gcWriteBarrierR9(v87) /* arguments inferred */;
    } else {
        v87[3] = *(uint64_t*)v53;
    }
    if (v87 == 0) {
        runtime_gopanic(0x8ec380, 0xaaac50) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v88;
    uint64_t v89;
    uint64_t v90;
    uint64_t v91;
    net_http___ServeMux__Handle(*(uint64_t*)v9, &g_9534a6, 0xf, &g_aac720, v87, &rbx=v88, &rcx=v89, &rdi=v90, &rsi=v91) /* arguments inferred */;
    uint64_t v92 = runtime_newobject(0x90dc00, /*?*/ v88, /*?*/ v89, /*?*/ v90, /*?*/ v91) /* arguments inferred */;
    *(uint64_t*)v92 = 0x8bdd60;
    if (g_e0ff30 != 0) {
        v92 = runtime_gcWriteBarrierDX(v92) /* arguments inferred */;
    } else {
        *(uint64_t*)(v92 + 8) = *(uint64_t*)v7;
    }
    if (v92 == 0) {
        runtime_gopanic(0x8ec380, 0xaaac50) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v93;
    uint64_t v94;
    uint64_t v95;
    uint64_t v96;
    net_http___ServeMux__Handle(*(uint64_t*)v9, 0x950ee6, 0xc, 0xaac720, v92, &rbx=v93, &rcx=v94, &rdi=v95, &rsi=v96) /* arguments inferred */;
    uint64_t v97 = runtime_newobject(0x90dc00, /*?*/ v93, /*?*/ v94, /*?*/ v95, /*?*/ v96) /* arguments inferred */;
    *(uint64_t*)v97 = 0x8bdbe0;
    if (g_e0ff30 != 0) {
        v97 = runtime_gcWriteBarrierDX(v97) /* arguments inferred */;
    } else {
        *(uint64_t*)(v97 + 8) = *(uint64_t*)v7;
    }
    if (v97 == 0) {
        runtime_gopanic(0x8ec380, 0xaaac50) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v98;
    uint64_t v99;
    uint64_t v100;
    uint64_t v101;
    net_http___ServeMux__Handle(*(uint64_t*)v9, 0x956f45, 0x12, 0xaac720, v97, &rbx=v98, &rcx=v99, &rdi=v100, &rsi=v101) /* arguments inferred */;
    uint64_t *v102 = (uint64_t *)runtime_newobject(0x925c80, /*?*/ v98, /*?*/ v99, /*?*/ v100, /*?*/ v101) /* arguments inferred */;
    *v102 = 0x8bc560;
    if (g_e0ff30 != 0) {
        v102 = (uint64_t *)runtime_gcWriteBarrierDX(v102) /* arguments inferred */;
    } else {
        v102[1] = *(uint64_t*)v7;
    }
    v102[2] = 0x9c8198;
    if (g_e0ff30 != 0) {
        v102 = (uint64_t *)runtime_gcWriteBarrierR9(v102) /* arguments inferred */;
    } else {
        v102[3] = *(uint64_t*)v53;
    }
    if (v102 == 0) {
        runtime_gopanic(0x8ec380, 0xaaac50) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v103;
    uint64_t v104;
    uint64_t v105;
    uint64_t v106;
    net_http___ServeMux__Handle(*(uint64_t*)v9, 0x955a55, 0x11, 0xaac720, v102, &rbx=v103, &rcx=v104, &rdi=v105, &rsi=v106) /* arguments inferred */;
    uint64_t *v107 = (uint64_t *)runtime_newobject(0x925c80, /*?*/ v103, /*?*/ v104, /*?*/ v105, /*?*/ v106) /* arguments inferred */;
    *v107 = 0x8bb340;
    if (g_e0ff30 != 0) {
        v107 = (uint64_t *)runtime_gcWriteBarrierDX(v107) /* arguments inferred */;
    } else {
        v107[1] = *(uint64_t*)v7;
    }
    v107[2] = 0x9c8198;
    if (g_e0ff30 != 0) {
        v107 = (uint64_t *)runtime_gcWriteBarrierR9(v107) /* arguments inferred */;
    } else {
        v107[3] = *(uint64_t*)v53;
    }
    if (v107 == 0) {
        runtime_gopanic(0x8ec380, 0xaaac50) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v108;
    uint64_t v109;
    uint64_t v110;
    uint64_t v111;
    net_http___ServeMux__Handle(*(uint64_t*)v9, 0x952658, 0xe, 0xaac720, v107, &rbx=v108, &rcx=v109, &rdi=v110, &rsi=v111) /* arguments inferred */;
    uint64_t *v112 = (uint64_t *)runtime_newobject(0x925c80, /*?*/ v108, /*?*/ v109, /*?*/ v110, /*?*/ v111) /* arguments inferred */;
    *v112 = 0x8b98c0;
    if (g_e0ff30 != 0) {
        v112 = (uint64_t *)runtime_gcWriteBarrierDX(v112) /* arguments inferred */;
    } else {
        v112[1] = *(uint64_t*)v7;
    }
    v112[2] = 0x9c8198;
    if (g_e0ff30 != 0) {
        v112 = (uint64_t *)runtime_gcWriteBarrierR9(v112) /* arguments inferred */;
    } else {
        v112[3] = *(uint64_t*)v53;
    }
    if (v112 == 0) {
        runtime_gopanic(0x8ec380, 0xaaac50) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v113;
    uint64_t v114;
    uint64_t v115;
    uint64_t v116;
    net_http___ServeMux__Handle(*(uint64_t*)v9, 0x950eda, 0xc, 0xaac720, v112, &rbx=v113, &rcx=v114, &rdi=v115, &rsi=v116) /* arguments inferred */;
    uint64_t *v117 = (uint64_t *)runtime_newobject(0x92cec0, /*?*/ v113, /*?*/ v114, /*?*/ v115, /*?*/ v116) /* arguments inferred */;
    *v117 = 0x8b9660;
    v117[1] = 0x9c8198;
    if (g_e0ff30 != 0) {
        uint64_t v118 = runtime_gcWriteBarrierR8(v117) /* arguments inferred */;
        uint64_t v119 = runtime_gcWriteBarrierR9(v118) /* arguments inferred */;
        v117 = (uint64_t *)runtime_gcWriteBarrierR8(v119) /* arguments inferred */;
    } else {
        v117[2] = *(uint64_t*)v53;
        v117[3] = *(uint64_t*)v7;
        v117[4] = *(uint64_t*)v55;
    }
    uint64_t v120 = v1 - 0x130;
    *(uint64_t*)v120 = (uint64_t)v117;
    *(uint128_t*)v32 = unknown_xmm15_8b8d98;
    *(uint128_t*)v5 = unknown_xmm15_8b8d98;
    uint64_t v121 = v1 - 0xe8;
    *(uint128_t*)v121 = unknown_xmm15_8b8d98;
    *(uint64_t*)v32 = 0x950ece;
    *(uint64_t*)(v1 - 0x100) = 0xc;
    *(uint64_t*)v5 = 0x955a44;
    *(uint64_t*)(v1 - 0xf0) = 0x11;
    *(uint64_t*)v121 = 0x951ae2;
    *(uint64_t*)(v1 - 0xe0) = 0xd;
    uint64_t v122 = 0;
    while (true) {
        uint64_t v123 = *(uint64_t*)v32;
        uint64_t v124 = *(uint64_t*)(v32 + 8);
        if (v117 == 0) break;
        *(uint64_t*)v36 = v122;
        *(uint64_t*)v37 = v32;
        uint64_t v125;
        uint64_t v126;
        uint64_t v127;
        uint64_t v128;
        net_http___ServeMux__Handle(*(uint64_t*)v9, v123, v124, 0xaac720, v117, &rbx=v125, &rcx=v126, &rdi=v127, &rsi=v128) /* arguments inferred */;
        v122 = *(uint64_t*)v36 + 1;
        if ((int64_t)v122 >= 3) {
            v129 = runtime_newobject(0x90dc00, /*?*/ v125, /*?*/ v126, /*?*/ v127, /*?*/ v128) /* arguments inferred */;
            *(uint64_t*)v129 = 0x8b94e0;
            if (g_e0ff30 != 0) {
                v129 = runtime_gcWriteBarrierDX(v129) /* arguments inferred */;
            } else {
                *(uint64_t*)(v129 + 8) = *(uint64_t*)v7;
            }
            if (v129 == 0) {
                runtime_gopanic(0x8ec380, 0xaaac50) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            uint64_t v130;
            uint64_t v131;
            uint64_t v132;
            uint64_t v133;
            net_http___ServeMux__Handle(*(uint64_t*)v9, 0x953488, 0xf, 0xaac720, v129, &rbx=v130, &rcx=v131, &rdi=v132, &rsi=v133) /* arguments inferred */;
            v134 = (uint64_t *)runtime_newobject(0x92cde0, /*?*/ v130, /*?*/ v131, /*?*/ v132, /*?*/ v133) /* arguments inferred */;
            *v134 = 0x8b91c0;
            if (g_e0ff30 != 0) {
                v134 = (uint64_t *)runtime_gcWriteBarrierDX(v134) /* arguments inferred */;
            } else {
                v134[1] = *(uint64_t*)v7;
            }
            v134[2] = 0x9c8198;
            if (g_e0ff30 != 0) {
                uint64_t v135 = runtime_gcWriteBarrierDX(v134) /* arguments inferred */;
                v134 = (uint64_t *)runtime_gcWriteBarrierDX(v135) /* arguments inferred */;
            } else {
                v134[3] = *(uint64_t*)v53;
                v134[4] = *(uint64_t*)v55;
            }
            if (v134 == 0) {
                runtime_gopanic(0x8ec380, 0xaaac50) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            net_http___ServeMux__Handle(*(uint64_t*)v9, 0x95b402, 0x15, 0xaac720, v134) /* arguments inferred */;
            return *(uint64_t*)v9;
        }
        v32 = *(uint64_t*)v37 + 0x10;
        v117 = *(uint64_t **)v120;
    }
    runtime_gopanic(0x8ec380, 0xaaac50, v32) /* arguments inferred */;
    __no_fallthrough(); /* inferred after call */
}
