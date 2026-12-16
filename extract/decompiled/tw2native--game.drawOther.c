struct s_789ca0_1 {
    uint32_t field_0;
    uint8_t pad_4[0x4c];
    uint64_t field_50;
    uint64_t field_58;
    uint8_t pad_60[8];
    uint8_t field_68;
};
struct s_789ca0_2 {
    uint8_t pad_0[0x50];
    uint64_t field_50;
    uint64_t field_58;
    uint64_t field_60;
};
struct s_789ca0_3 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
// assumes: go_internal_amd64 at 13 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main___game__drawOther(uint64_t rax, uint64_t rbx, struct s_789ca0_1 *rcx, uint64_t rdi) {
    extern uint32_t g_193bc50;
    extern uint64_t g_aa95b8, g_aa9480, g_18e3d20;
    uint32_t v42;
    uint64_t v12, v37, v39, v40, v65;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    struct s_789ca0_1 *v4 = rcx;
    uint64_t v5 = rdi;
    uint128_t v6 = xmm1;
    uint128_t v7 = xmm0;
    uint64_t v8 = rbx;
    uint128_t v9 = xmm15;
    uint64_t v10 = mxcsr;
    uint64_t v11 = rax;
    while (true) {
        v12 = v1 - 0x170;
        if (v12 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v11;
        *(uint64_t*)(v1 + 0x10) = v8;
        *(uint64_t*)(v1 + 0x18) = (uint64_t)v4;
        *(uint64_t*)(v1 + 0x20) = v7;
        *(uint64_t*)(v1 + 0x28) = v6;
        *(uint64_t*)(v1 + 0x30) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v11 = *(uint64_t*)(unknown_rsp_78a1f5 + 8);
        v8 = *(uint64_t*)(unknown_rsp_78a1f5 + 0x10);
        v4 = (struct s_789ca0_1 *)*(uint64_t*)(unknown_rsp_78a1f5 + 0x18);
        v7 = (uint128_t)*(uint64_t*)(unknown_rsp_78a1f5 + 0x20);
        v6 = (uint128_t)*(uint64_t*)(unknown_rsp_78a1f5 + 0x28);
        v5 = *(uint64_t*)(unknown_rsp_78a1f5 + 0x30);
        v1 = unknown_rsp_78a1f5;
        v2 = unknown_r14_78a1f5;
        v3 = unknown_rbp_78a1f5;
        v9 = unknown_xmm15_78a1f5;
        v10 = unknown_mxcsr_78a1f5;
    }
    uint64_t v13 = v1 - 0x1f0;
    uint64_t v14 = v1 - 8;
    *(uint64_t*)v14 = v3;
    uint64_t v15 = v1 + 0x18;
    *(uint64_t*)v15 = (uint64_t)v4;
    uint64_t v16 = v1 + 0x30;
    *(uint64_t*)v16 = v5;
    uint64_t v17 = v1 + 0x28;
    *(uint64_t*)v17 = v6;
    uint64_t v18 = v1 + 0x20;
    *(uint64_t*)v18 = v7;
    uint64_t v19 = v1 - 0x60;
    *(uint64_t*)v19 = v8;
    uint64_t v20 = v1 - 0x140;
    *(uint128_t*)v20 = v9;
    uint64_t v21 = v1 - 0x130;
    *(uint64_t*)v21 = 0xbff0000000000000;
    *(uint64_t*)(v1 - 0x128) = 0x3ff0000000000000;
    uint64_t v22 = v1 - 0x120;
    *(uint64_t*)v22 = 0x3fed70a3d70a3d71;
    uint64_t v23 = v1 - 0x118;
    *(uint64_t*)v23 = 0;
    uint32_t v24 = v4->field_0;
    uint64_t v25 = (uint64_t)v24 * 0x51d07eaf;
    uint64_t v26 = __x86_rotate_carry_bits64__rdx(rdx=((uint64_t)v24 << 0x20) + v25, flags=__flags_x86_add_add64((uint64_t)v24 << 0x20, v25));
    uint128_t v27 = __x86_float_bits64_integer_bits64_from_signed__xmm2(mxcsr=v10, xmm2=0, src=(uint64_t)(v24 - (uint32_t)(v26 >> 0x26) * 0x61));
    uint128_t v28 = __x86_float_bits64_multiply__xmm3(mxcsr=v10, xmm3=(uint128_t)g_aa95b8, src=(uint64_t)v27);
    uint64_t v29 = ((uint64_t)v24 * 0x9d89d89e) >> 0x23;
    uint64_t v30 = (uint32_t)(v29 + v29 * 2);
    uint64_t v31 = v24 - (uint32_t)(v29 + v30 * 4);
    uint128_t v32 = __x86_float_bits64_integer_bits64_from_signed__xmm2(mxcsr=v10, xmm2=0, src=v31);
    uint128_t v33 = __x86_float_bits64_multiply__xmm4(mxcsr=v10, xmm4=(uint128_t)g_aa9480, src=(uint64_t)v32);
    uint128_t v34 = __x86_float_bits64_add__xmm3(mxcsr=v10, xmm3=v28, src=(uint64_t)v33);
    *(uint64_t*)v20 = v34;
    *(uint8_t*)v23 = v4->field_68 ^ 1;
    uint64_t v35 = v4->field_58;
    uint64_t v36 = v4->field_50;
    if (v35 == 0) {
        v37 = 1;
    } else {
        *(uint64_t*)v12 = v35;
        uint64_t v38 = v1 - 0x68;
        *(uint64_t*)v38 = v36;
        v39 = 0;
        v40 = 0;
        while ((int64_t)v39 < (int64_t)v35) {
            uint8_t v41 = *(uint8_t*)(v36 + v39);
            v42 = v41;
            if (v41 >= 0x80) {
                uint64_t v43 = v1 - 0x168;
                *(uint64_t*)v43 = v40;
                uint32_t v44 = runtime_decoderune(v36, v35, &rbx=v39) /* arguments inferred */;
                v35 = *(uint64_t*)v12;
                v5 = *(uint64_t*)v16;
                v40 = *(uint64_t*)v43;
                v42 = v44;
                v36 = *(uint64_t*)v38;
                v9 = unknown_xmm15_78a160;
            } else {
                v39 = v39 + 1;
            }
            v40 = (uint16_t)((uint64_t)(int32_t)v42 + v40 * 0x83);
        }
        v31 = (uint64_t)((int64_t)v40 >> 63) >> 0x3d;
        v30 = (uint64_t)((int64_t)(v31 + v40) >> 3) << 3;
        v37 = v40 - v30 + 1;
    }
    uint64_t v45 = v1 - 0x110;
    *(uint128_t*)v45 = v9;
    uint64_t v46 = v1 - 0x108;
    *(uint128_t*)v46 = v9;
    uint64_t v47 = v1 - 0xf8;
    *(uint128_t*)v47 = v9;
    uint64_t v48 = v1 - 0xe8;
    *(uint128_t*)v48 = v9;
    uint8_t v49;
    uint64_t v50 = runtime_mapaccess2_fast64(&g_7cce20, g_18e3d20, v37, v5, v30, v31, &rbx=v49) /* arguments inferred */;
    uint64_t v51 = v1 - 0xa0;
    *(uint64_t*)v51 = *(uint64_t*)v50;
    uint64_t v52 = v1 - 0x98;
    *(uint128_t*)v52 = *(uint128_t*)(v50 + 8);
    uint64_t v53 = v1 - 0x88;
    *(uint128_t*)v53 = *(uint128_t*)(v50 + 0x18);
    uint64_t v54 = v1 - 0x78;
    *(uint128_t*)v54 = *(uint128_t*)(v50 + 0x28);
    uint64_t v55 = v1 - 0xd8;
    *(uint64_t*)v55 = *(uint64_t*)v51;
    uint64_t v56 = v1 - 0xd0;
    *(uint128_t*)v56 = *(uint128_t*)v52;
    uint64_t v57 = v1 - 0xc0;
    *(uint128_t*)v57 = *(uint128_t*)v53;
    uint64_t v58 = v1 - 0xb0;
    *(uint128_t*)v58 = *(uint128_t*)v54;
    if (v49 == 0) {
        uint64_t v59 = runtime_mapaccess1_fast64(&g_7cce20, g_18e3d20, 1) /* arguments inferred */;
        *(uint64_t*)v45 = *(uint64_t*)v59;
        *(uint128_t*)v46 = *(uint128_t*)(v59 + 8);
        *(uint128_t*)v47 = *(uint128_t*)(v59 + 0x18);
        *(uint128_t*)v48 = *(uint128_t*)(v59 + 0x28);
    } else {
        *(uint64_t*)v45 = *(uint64_t*)v55;
        *(uint128_t*)v46 = *(uint128_t*)v56;
        *(uint128_t*)v47 = *(uint128_t*)v57;
        *(uint128_t*)v48 = *(uint128_t*)v58;
    }
    *(uint128_t*)v13 = *(uint128_t*)v20;
    *(uint128_t*)(v1 - 0x1e0) = *(uint128_t*)v21;
    *(uint128_t*)(v1 - 0x1d0) = *(uint128_t*)v22;
    uint64_t v60 = *(uint64_t*)v47;
    uint64_t v61 = *(uint8_t*)(v1 - 0xf0);
    main_drawAvatar(*(uint64_t*)v19, *(uint32_t*)v45, *(uint32_t*)(v1 - 0x10c), *(uint32_t*)v46, *(uint32_t*)(v1 - 0x104), *(uint64_t*)(v1 - 0x100), v60, v61) /* arguments inferred */;
    struct s_789ca0_2 *v62 = (struct s_789ca0_2 *)*(uint64_t*)v15;
    uint64_t v63 = v62->field_60;
    if ((int64_t)v63 > 0) {
        uint64_t v64 = strconv_FormatInt(v63, 0xa) /* arguments inferred */;
        v65 = runtime_concatstring3(v1 - 0x160, &g_7fc768, 6, v64) /* arguments inferred */;
        v62 = (struct s_789ca0_2 *)*(uint64_t*)v15;
    } else {
        v65 = 0;
    }
    uint64_t v66 = v1 - 0x58;
    uint64_t v67 = v1 - 0x200;
    *(uint64_t*)v67 = v14;
    uint64_t v68 = sub_462e5a(v65) /* arguments inferred */;
    uint64_t v69 = *(uint64_t*)v67;
    uint64_t v70;
    uint64_t v71 = runtime_concatstring2(0, v62->field_50, v62->field_58, v68, &rbx=v70) /* arguments inferred */;
    *(uint64_t*)v66 = v71;
    *(uint64_t*)(v1 - 0x50) = v70;
    *(uint64_t*)(v1 - 0x48) = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v10, src=(uint64_t)*(uint64_t*)v18);
    *(uint64_t*)(v1 - 0x40) = __x86_float_bits64_integer_bits64_to_signed_truncate__rdx(mxcsr=v10, src=(uint64_t)*(uint64_t*)v17) - 0x3e;
    struct s_789ca0_3 *v72 = (struct s_789ca0_3 *)*(uint64_t*)v16;
    uint64_t v73 = v72->field_8;
    uint64_t v74 = v72->field_10;
    uint64_t v75 = v73 + 1;
    uint64_t v76 = v72->field_0;
    if (v74 < v75) {
        uint64_t v77;
        v76 = runtime_growslice(&g_7ef1e0, v76, v73, v74, v75, &rbx=v73, &rcx=v77) /* arguments inferred */;
        v72 = (struct s_789ca0_3 *)*(uint64_t*)v16;
        v72->field_10 = v77;
        if (g_193bc50 != 0) {
            runtime_gcWriteBarrier(v76) /* arguments inferred */;
        } else {
            v72->field_0 = v76;
        }
        v71 = v76;
    }
    v72->field_8 = v73 + 1;
    uint64_t v78 = v76 + ((v73 + v73 * 4) << 4);
    if (g_193bc50 != 0) {
        runtime_typedmemmove(&g_7ef1e0, v78, v66, v78) /* arguments inferred */;
    } else {
        *(uint64_t*)v67 = v69;
        sub_462e5a(v71, v76) /* arguments inferred */;
    }
}
