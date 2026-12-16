struct s_62dac0_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_62dac0_2 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 30 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main_mStartSetChar(uint64_t rax) {
    extern uint32_t g_bf69a0;
    extern uint64_t g_bf65d0, g_bf65c0, g_bf6568, g_bf6618;
    uint64_t v22, v25, v26, v35, v36, v40;
    struct s_62dac0_1 *v27;
    struct s_62dac0_2 *v37;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    while (v1 - 0x50 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_62dfe0 + 8);
        v1 = unknown_rsp_62dfe0;
        v2 = unknown_r14_62dfe0;
        v3 = unknown_rbp_62dfe0;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = v1 + 8;
    *(uint64_t*)v5 = v4;
    uint64_t v6 = main_getText(g_bf65d0) /* arguments inferred */;
    uint64_t v8;
    uint64_t v7 = strings_TrimSpace(v6, &rbx=v8) /* arguments inferred */;
    if (v8 == 0) {
        if (g_bf6618 != 0) main_setText(g_bf6618, &g_6a8809, 0x36) /* arguments inferred */;
        return;
    }
    uint64_t v9 = v1 - 0xa0;
    *(uint64_t*)v9 = v8;
    uint64_t v10 = v1 - 0x30;
    *(uint64_t*)v10 = v7;
    uint64_t v11 = main_getText(g_bf65c0) /* arguments inferred */;
    uint64_t v13;
    uint64_t v12 = strings_TrimSpace(v11, &rbx=v13) /* arguments inferred */;
    uint64_t v14 = v1 - 0x28;
    *(uint64_t*)v14 = v12;
    uint64_t v15 = v1 - 0x98;
    *(uint64_t*)v15 = v13;
    uint64_t v16 = main_getText(g_bf6568) /* arguments inferred */;
    uint64_t v18;
    uint64_t v17 = strings_TrimSpace(v16, &rbx=v18) /* arguments inferred */;
    bool v19 = *(uint64_t*)v15 != 0;
    if (!v19 && v18 == 0) {
        if (g_bf6618 != 0) main_setText(g_bf6618, &g_6a94bd, 0x3c) /* arguments inferred */;
        return;
    }
    uint64_t v20 = v1 - 0x18;
    *(uint64_t*)v20 = v17;
    uint64_t v21 = v1 - 0x88;
    *(uint64_t*)v21 = v18;
    if (v19) {
        v22 = runtime_newobject(&g_64d180) /* arguments inferred */;
        uint64_t v23 = *(uint64_t*)v15;
        uint64_t v24 = *(uint64_t*)v14;
        v25 = 0;
        while (true) {
            if ((int64_t)v23 <= (int64_t)v25) {
                v18 = *(uint64_t*)v21;
                v26 = 0;
                v27 = 0;
                break;
            }
            uint8_t v28 = (uint32_t)*(uint8_t*)(v24 + v25) - 0x30;
            if (v28 > 9) {
                v27 = (struct s_62dac0_1 *)runtime_newobject(&g_663c80, v25, v23) /* arguments inferred */;
                v27->field_8 = 0x12;
                v27->field_0 = (uint64_t)&g_69b40a;
                v18 = *(uint64_t*)v21;
                v26 = 0x710fc0;
                v22 = 0;
                break;
            }
            uint64_t v29 = *(uint64_t*)v22;
            uint64_t v30 = v29 + v29 * 4;
            uint64_t v31 = v28 + v30 * 2;
            *(uint64_t*)v22 = v31;
            if ((int64_t)v31 > 0x77359400) {
                v27 = (struct s_62dac0_1 *)runtime_newobject(&g_663c80, v25, v23, v30, v31) /* arguments inferred */;
                v27->field_8 = 0xc;
                v27->field_0 = (uint64_t)&g_699170;
                v18 = *(uint64_t*)v21;
                v26 = 0x710fc0;
                v22 = 0;
                break;
            }
            v25 = v25 + 1;
        }
    } else {
        v26 = 0;
        v22 = 0;
        v27 = 0;
    }
    if (v26 != 0) {
        uint64_t v32 = ((uint64_t (*)())*(uint64_t*)(v26 + 0x18))(v27) /* arguments inferred */;
        uint64_t v33 = runtime_concatstring2(v1 - 0x60, &g_69caec, 0x15, v32) /* arguments inferred */;
        if (g_bf6618 != 0) main_setText(g_bf6618, v33) /* arguments inferred */;
        return;
    }
    uint64_t v34 = v1 - 0x40;
    *(uint64_t*)v34 = v22;
    if (v18 == 0) {
        v35 = 0;
        v36 = 0;
        v37 = 0;
    } else {
        v36 = runtime_newobject(&g_64d180) /* arguments inferred */;
        uint64_t v38 = *(uint64_t*)v21;
        uint64_t v39 = *(uint64_t*)v20;
        v40 = 0;
        while (true) {
            if ((int64_t)v38 <= (int64_t)v40) {
                v35 = 0;
                v37 = 0;
                break;
            }
            uint8_t v41 = (uint32_t)*(uint8_t*)(v40 + v39) - 0x30;
            if (v41 > 9) {
                v37 = (struct s_62dac0_2 *)runtime_newobject(&g_663c80, v40, v38) /* arguments inferred */;
                v37->field_8 = 0x12;
                v37->field_0 = (uint64_t)&g_69b40a;
                v35 = 0x710fc0;
                v36 = 0;
                break;
            }
            uint64_t v42 = *(uint64_t*)v36;
            uint64_t v43 = v42 + v42 * 4;
            uint64_t v44 = v41 + v43 * 2;
            *(uint64_t*)v36 = v44;
            if ((int64_t)v44 > 0x77359400) {
                v37 = (struct s_62dac0_2 *)runtime_newobject(&g_663c80, v40, v38, v43, v44) /* arguments inferred */;
                v37->field_8 = 0xc;
                v37->field_0 = (uint64_t)&g_699170;
                v35 = 0x710fc0;
                v36 = 0;
                break;
            }
            v40 = v40 + 1;
        }
    }
    if (v35 != 0) {
        uint64_t v45 = *(uint64_t*)(v35 + 0x18);
        uint64_t v46 = ((uint64_t (*)())v45)(v37, v37, v45) /* arguments inferred */;
        uint64_t v47 = runtime_concatstring2(v1 - 0x80, &g_69cb01, 0x15, v46) /* arguments inferred */;
        if (g_bf6618 != 0) main_setText(g_bf6618, v47) /* arguments inferred */;
        return;
    }
    uint64_t v48 = v1 - 0x10;
    *(uint64_t*)v48 = v36;
    uint64_t v51;
    uint64_t v50;
    uint64_t v53;
    uint8_t v52;
    uint64_t v49 = main_sharedTarget(v35, v37, v36, &rbx=v51, &rcx=v50, &rdi=v53, &rsi=v52) /* arguments inferred */;
    if (v52 == 0) return;
    uint64_t v54 = v1 - 0x38;
    *(uint64_t*)v54 = v50;
    uint64_t v55 = v1 - 0xa8;
    *(uint64_t*)v55 = v53;
    uint64_t v56 = v1 - 0x20;
    *(uint64_t*)v56 = v49;
    uint64_t v57 = v1 - 0x90;
    *(uint64_t*)v57 = v51;
    uint64_t v59;
    uint8_t v58 = main_mTakeBusy(&g_69cad7, 0x15, &rbx=v59) /* arguments inferred */;
    if (v58 == 0) return;
    uint64_t *v60 = (uint64_t *)runtime_newobject(&g_683aa0, /*?*/ v59) /* arguments inferred */;
    *v60 = (uint64_t)main_mStartSetChar_func1 /* 0x62e000 */;
    v60[2] = *(uint64_t*)v57;
    if (g_bf69a0 != 0) {
        v60 = (uint64_t *)runtime_gcWriteBarrierCX(v60) /* arguments inferred */;
    } else {
        v60[1] = *(uint64_t*)v56;
    }
    v60[4] = *(uint64_t*)v55;
    if (g_bf69a0 != 0) {
        v60 = (uint64_t *)runtime_gcWriteBarrierCX(v60) /* arguments inferred */;
    } else {
        v60[3] = *(uint64_t*)v54;
    }
    v60[6] = *(uint64_t*)v9;
    if (g_bf69a0 != 0) {
        uint64_t v61 = runtime_gcWriteBarrierCX(v60) /* arguments inferred */;
        uint64_t v62 = runtime_gcWriteBarrierCX(v61) /* arguments inferred */;
        v60 = (uint64_t *)runtime_gcWriteBarrierCX(v62) /* arguments inferred */;
    } else {
        v60[5] = *(uint64_t*)v10;
        v60[7] = *(uint64_t*)v34;
        v60[8] = *(uint64_t*)v48;
    }
    v60[9] = *(uint64_t*)v5;
    runtime_newproc(v60) /* arguments inferred */;
}
