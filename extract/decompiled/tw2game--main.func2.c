struct s_517240_1 {
    uint64_t field_0;
    uint8_t pad_8[8];
    uint64_t field_10;
};
struct s_517240_2 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 19 calls with inferred arguments
uint64_t main_main_func2(uint64_t rax) {
    extern uint64_t g_641b48;
    uint64_t v6, v50;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdx;
    uint64_t v5 = rax;
    while (true) {
        v6 = v1 - 0x70;
        if (v6 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v5;
        runtime_morestack(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_5176ba + 8);
        v1 = unknown_rsp_5176ba;
        v2 = unknown_r14_5176ba;
        v3 = unknown_rbp_5176ba;
        v4 = unknown_rdx_5176ba;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v7 = *(uint64_t*)(v4 + 0x20);
    uint64_t v8 = *(uint64_t*)(v4 + 0x10);
    uint64_t v9 = *(uint64_t*)(v4 + 0x18);
    uint64_t v10 = *(uint64_t*)(v4 + 0x28);
    uint64_t v11 = *(uint64_t*)(v4 + 0x30);
    uint64_t v12 = *(uint64_t*)(v4 + 8);
    uint8_t v13 = *(uint8_t*)v5;
    if (v13 == 0x30) {
        uint64_t v14 = v1 - 0xa0;
        *(uint64_t*)v14 = v11;
        uint64_t v15 = tx2_internal_cluster___Envelop__AsShutdown(v5, v8, v7, v11, v9, v13) /* arguments inferred */;
        uint64_t v16 = runtime_concatstring2(0, &g_5511df, 0x15, v15) /* arguments inferred */;
        ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v14))(v16) /* arguments inferred */;
        return;
    }
    if (v13 != 0x40) return;
    uint64_t v17 = v1 - 0x80;
    *(uint64_t*)v17 = v12;
    uint64_t v18 = v1 - 0x98;
    *(uint64_t*)v18 = v8;
    uint64_t v19 = v1 - 0x78;
    *(uint64_t*)v19 = v9;
    uint64_t v20 = v1 - 0xc0;
    *(uint64_t*)v20 = v7;
    uint64_t v21 = v1 - 0xb8;
    *(uint64_t*)v21 = v10;
    uint32_t v23;
    uint8_t v22;
    uint64_t v24 = tx2_internal_cluster___Envelop__AsWorldClockReq(v5, v8, v7, v11, v9, v13, &rbx=v23, &rcx=v22) /* arguments inferred */;
    if (v22 == 0) return v24;
    struct s_517240_1 *v25 = (struct s_517240_1 *)*(uint64_t*)v17;
    v25->field_0 = v25->field_0 + 1;
    if (v23 == 0) {
        v25->field_10 = v25->field_10 + 1;
        uint64_t v26 = v1 - 0x60;
        uint64_t v27 = v25->field_10;
        *(uint128_t*)v26 = unknown_xmm15_5172b1;
        uint64_t v28 = runtime_convT64(v27) /* arguments inferred */;
        *(uint64_t*)v26 = (uint64_t)&g_5256c0;
        *(uint64_t*)(v1 - 0x58) = v28;
        uint64_t v29 = fmt_Sprintf(&g_55a151, 0x57, v26, 1, 1) /* arguments inferred */;
        return tx2_internal_logg___Logger__Info(*(uint64_t*)v18, v29) /* arguments inferred */;
    }
    *(uint128_t*)v6 = unknown_xmm15_5172b1;
    struct s_517240_2 *v30 = (struct s_517240_2 *)*(uint64_t*)v19;
    if (v30->field_0 == 0 || v30->field_0 == (uint64_t)&g_6a03f8) {
        *(uint128_t*)v6 = unknown_xmm15_5172b1;
    } else {
        uint64_t v31 = v30->field_8;
        *(uint64_t*)v6 = v30->field_0;
        *(uint64_t*)(v1 - 0x68) = v31;
    }
    uint64_t v32 = *(uint64_t*)v6;
    uint64_t v33 = *(uint64_t*)(v1 - 0x68);
    if (v32 == 0) return v32;
    uint64_t v34 = v1 - 0x90;
    *(uint64_t*)v34 = v33;
    uint64_t v35 = v1 - 0xb0;
    *(uint64_t*)v35 = v32;
    uint64_t v36 = v1 - 0xc4;
    *(uint32_t*)v36 = v23;
    uint64_t v38;
    uint64_t v37;
    uint64_t v39 = time_Now(v32, &rbx=v38, &rcx=v37) /* arguments inferred */;
    uint64_t v40 = v1 - 0x50;
    *(uint64_t*)v40 = v39;
    *(uint64_t*)(v1 - 0x48) = v38;
    *(uint64_t*)(v1 - 0x40) = v37;
    uint64_t v41 = *(uint64_t*)v40;
    if (!!((v41 >> 63) & 1)) v38 = ((v41 << 1) >> 0x1f) + 0xdd7b17f80;
    uint64_t v42 = (int32_t)((uint32_t)v41 & 0x3fffffff);
    int64_t v43 = (uint64_t)(((__int128)(int64_t)0x431bde82d7b634db * (__int128)(int64_t)(v42)) >> 64);
    uint64_t v44 = tx2_internal_cluster_WorldClockAck_Encode(*(uint32_t*)v36, *(uint64_t*)v20, (uint64_t)(v43 >> 18) - (uint64_t)((int64_t)v42 >> 63) + v38 * 0x3e8 - 0x3883122cd800) /* arguments inferred */;
    if (*(uint64_t*)v35 != (uint64_t)&g_540a20) {
        runtime_panicdottypeE(*(uint64_t*)v35, (uint64_t)&g_540a20, &g_529920) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v45 = tx2_internal_cluster___Node__Send(*(uint64_t*)v34, v44) /* arguments inferred */;
    if (v45 != 0) {
        return tx2_internal_logg___Logger__Error(*(uint64_t*)v18, &g_551161, 0x15, v45) /* arguments inferred */;
    }
    uint64_t *v46 = (uint64_t *)(*(uint64_t*)v17 + 8);
    *v46 = *v46 + 1;
    int64_t v47 = (uint64_t)(((__int128)(int64_t)0x4189374bc6a7ef9e * (__int128)(int64_t)(*(uint64_t*)v20)) >> 64);
    uint64_t v48 = (uint64_t)(v47 >> 8) - (uint64_t)((int64_t)*(uint64_t*)v20 >> 63);
    uint64_t v49 = (*(uint64_t*)v20 - v48 * 0x3e8) * 0xf4240;
    if (v49 < 0x3b9aca00) {
        v50 = v49;
    } else {
        int64_t v51 = (uint64_t)(((__int128)(int64_t)0x44b82fa09b5a52cc * (__int128)(int64_t)(v49)) >> 64);
        v50 = (uint64_t)((int64_t)v49 >> 63);
        uint64_t v52 = (uint64_t)(v51 >> 28) - v50;
        uint64_t v53 = v48 + v52;
        uint64_t v54 = v49 - v52 * 0x3b9aca00;
        bool v55 = (int64_t)v54 < 0;
        v48 = v55 ? v53 - 1 : v53;
        v49 = v55 ? v54 + 0x3b9aca00 : v54;
    }
    uint64_t v56;
    uint64_t v57 = time_Time_Format((int32_t)v49, v48 + 0xe7791f700, g_641b48, &g_54f442, 0x13, v50, v49, v48, &rbx=v56) /* arguments inferred */;
    uint64_t v58 = v1 - 0x88;
    *(uint64_t*)v58 = v57;
    uint64_t v59 = v1 - 0xa8;
    *(uint64_t*)v59 = v56;
    uint64_t v60 = v1 - 0x38;
    *(uint128_t*)v60 = unknown_xmm15_5174d0;
    uint64_t v61 = v1 - 0x28;
    *(uint128_t*)v61 = unknown_xmm15_5174d0;
    uint64_t v62 = v1 - 0x18;
    *(uint128_t*)v62 = unknown_xmm15_5174d0;
    uint64_t v63 = runtime_convT32(*(uint32_t*)v36) /* arguments inferred */;
    *(uint64_t*)v60 = (uint64_t)&g_525dc0;
    *(uint64_t*)(v1 - 0x30) = v63;
    uint64_t v64 = runtime_convTstring(*(uint64_t*)v58, *(uint64_t*)v59) /* arguments inferred */;
    *(uint64_t*)v61 = (uint64_t)&g_525cc0;
    *(uint64_t*)(v1 - 0x20) = v64;
    uint64_t v65 = runtime_convT64(*(uint64_t*)v21) /* arguments inferred */;
    *(uint64_t*)v62 = (uint64_t)&g_524fc0;
    *(uint64_t*)(v1 - 0x10) = v65;
    uint64_t v66 = fmt_Sprintf(&g_559c4b, 0x4c, v60, 3, 3) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v18, v66) /* arguments inferred */;
    return;
}
