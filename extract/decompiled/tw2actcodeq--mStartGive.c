struct s_62e220_1 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 24 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main_mStartGive(uint64_t rax) {
    extern uint8_t g_bf6450;
    extern uint32_t g_bf69a0;
    extern uint64_t g_bf65d0, g_bf6618, g_bf6608, g_bf6578;
    uint64_t v5, v15, v16, v18, v24;
    struct s_62e220_1 *v17;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    while (true) {
        v5 = v1 - 0x40;
        if (v5 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_62e640 + 8);
        v1 = unknown_rsp_62e640;
        v2 = unknown_r14_62e640;
        v3 = unknown_rbp_62e640;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v6 = v1 + 8;
    *(uint64_t*)v6 = v4;
    uint64_t v7 = main_getText(g_bf65d0) /* arguments inferred */;
    uint64_t v9;
    uint64_t v8 = strings_TrimSpace(v7, &rbx=v9) /* arguments inferred */;
    if (v9 == 0) {
        if (g_bf6618 != 0) main_setText(g_bf6618, &g_6a8809, 0x36) /* arguments inferred */;
        return;
    }
    if ((int64_t)g_bf6608 <= 0) {
        if (g_bf6618 != 0) main_setText(g_bf6618, &g_6a8e19, 0x38) /* arguments inferred */;
        return;
    }
    uint64_t v10 = v1 - 0x90;
    *(uint64_t*)v10 = v9;
    uint64_t v11 = v1 - 0x48;
    *(uint64_t*)v11 = v8;
    uint64_t v12 = main_getText(g_bf6578) /* arguments inferred */;
    uint64_t v14;
    uint64_t v13 = strings_TrimSpace(v12, &rbx=v14) /* arguments inferred */;
    if (v14 == 0) {
        v15 = 0;
        v16 = 0;
        v17 = 0;
    } else {
        v16 = v1 - 0x88;
        *(uint64_t*)v16 = 0;
        v18 = 0;
        while (true) {
            if ((int64_t)v14 <= (int64_t)v18) {
                v15 = 0;
                v17 = 0;
                break;
            }
            uint8_t v19 = (uint32_t)*(uint8_t*)(v13 + v18) - 0x30;
            if (v19 > 9) {
                v17 = (struct s_62e220_1 *)runtime_newobject(&g_663c80) /* arguments inferred */;
                v17->field_8 = 0x12;
                v17->field_0 = (uint64_t)&g_69b40a;
                v15 = 0x710fc0;
                v16 = 0;
                break;
            }
            uint64_t v20 = *(uint64_t*)v16;
            uint64_t v21 = v19 + (v20 + v20 * 4) * 2;
            *(uint64_t*)v16 = v21;
            if ((int64_t)v21 > 0x77359400) {
                v17 = (struct s_62e220_1 *)runtime_newobject(&g_663c80) /* arguments inferred */;
                v17->field_8 = 0xc;
                v17->field_0 = (uint64_t)&g_699170;
                v15 = 0x710fc0;
                v16 = 0;
                break;
            }
            v18 = v18 + 1;
        }
    }
    if (v15 != 0) {
        uint64_t v22 = ((uint64_t (*)())*(uint64_t*)(v15 + 0x18))(v17) /* arguments inferred */;
        uint64_t v23 = runtime_concatstring2(v1 - 0x70, &g_69cac2, 0x15, v22) /* arguments inferred */;
        if (g_bf6618 != 0) main_setText(g_bf6618, v23) /* arguments inferred */;
        return;
    }
    v24 = (v16 == 0) ? 1 : *(uint64_t*)v16;
    if ((int64_t)v24 <= 0) {
        if (g_bf6618 != 0) main_setText(g_bf6618, &g_699bf2, 0xe) /* arguments inferred */;
        return;
    }
    uint64_t v25 = v1 - 0x80;
    *(uint64_t*)v25 = v24;
    uint64_t v28;
    uint64_t v27;
    uint64_t v30;
    uint8_t v29;
    uint64_t v26 = main_sharedTarget(v15, &rbx=v28, &rcx=v27, &rdi=v30, &rsi=v29) /* arguments inferred */;
    if (v29 == 0) return;
    uint64_t v31 = v1 - 0x78;
    *(uint64_t*)v31 = v28;
    *(uint64_t*)v5 = v26;
    uint64_t v32 = v1 - 0x98;
    *(uint64_t*)v32 = v30;
    uint64_t v33 = v1 - 0x50;
    *(uint64_t*)v33 = v27;
    uint64_t v34 = v1 - 0x38;
    uint8_t v35 = g_bf6450;
    *(uint128_t*)v34 = unknown_xmm15_62e360;
    uint64_t v36 = v1 - 0x28;
    *(uint128_t*)v36 = unknown_xmm15_62e360;
    uint64_t v37 = v1 - 0x18;
    *(uint128_t*)v37 = unknown_xmm15_62e360;
    uint64_t v38 = runtime_convTstring((uint64_t)(v35 != 0 ? (uint64_t)&g_6973b2 : (uint64_t)&g_6973be), 6, (uint64_t)&g_6973b2) /* arguments inferred */;
    *(uint64_t*)v34 = (uint64_t)&g_64d980;
    *(uint64_t*)(v1 - 0x30) = v38;
    uint64_t v39 = runtime_convT64(g_bf6608) /* arguments inferred */;
    *(uint64_t*)v36 = (uint64_t)&g_64d180;
    *(uint64_t*)(v1 - 0x20) = v39;
    uint64_t v40 = runtime_convT64(*(uint64_t*)v25) /* arguments inferred */;
    *(uint64_t*)v37 = (uint64_t)&g_64d180;
    *(uint64_t*)(v1 - 0x10) = v40;
    uint64_t v41 = fmt_Sprintf(&g_69f8cd, 0x1b, v34, 3, 3) /* arguments inferred */;
    if ((uint8_t)main_mTakeBusy(v41) /* arguments inferred */ == 0) return;
    uint64_t *v42 = (uint64_t *)runtime_newobject(&g_680c80) /* arguments inferred */;
    *v42 = (uint64_t)main_mStartGive_func1 /* 0x62e660 */;
    v42[2] = *(uint64_t*)v31;
    if (g_bf69a0 != 0) {
        v42 = (uint64_t *)runtime_gcWriteBarrierCX(v42) /* arguments inferred */;
    } else {
        v42[1] = *(uint64_t*)v5;
    }
    v42[4] = *(uint64_t*)v32;
    if (g_bf69a0 != 0) {
        v42 = (uint64_t *)runtime_gcWriteBarrierCX(v42) /* arguments inferred */;
    } else {
        v42[3] = *(uint64_t*)v33;
    }
    v42[6] = *(uint64_t*)v10;
    if (g_bf69a0 != 0) {
        v42 = (uint64_t *)runtime_gcWriteBarrierCX(v42) /* arguments inferred */;
    } else {
        v42[5] = *(uint64_t*)v11;
    }
    v42[7] = *(uint64_t*)v25;
    v42[8] = *(uint64_t*)v6;
    runtime_newproc(v42) /* arguments inferred */;
}
