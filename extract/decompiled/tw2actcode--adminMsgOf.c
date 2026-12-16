struct s_8bf6c0_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_8bf6c0_2 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 11 calls with inferred arguments
uint64_t main_adminMsgOf(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    uint64_t v6 = rcx;
    while (v1 - 0x78 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_8bf856 + 8);
        v4 = *(uint64_t*)(unknown_rsp_8bf856 + 0x10);
        v6 = *(uint64_t*)(unknown_rsp_8bf856 + 0x18);
        v1 = unknown_rsp_8bf856;
        v2 = unknown_r14_8bf856;
        v3 = unknown_rbp_8bf856;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v7 = v1 + 0x10;
    *(uint64_t*)v7 = v4;
    uint64_t v8 = v1 + 8;
    *(uint64_t*)v8 = v5;
    uint64_t v9 = v1 + 0x18;
    *(uint64_t*)v9 = v6;
    uint64_t v10 = runtime_newobject(&g_9034c0, v4, v6) /* arguments inferred */;
    uint64_t v11 = v1 - 0x10;
    *(uint64_t*)v11 = v10;
    *(uint64_t*)v10 = 0;
    if (encoding_json_Unmarshal(*(uint64_t*)v8, *(uint64_t*)v7, *(uint64_t*)v9, &g_8e2d80, v10) /* arguments inferred */ != 0) return (uint64_t)&g_951bd4;
    struct s_8bf6c0_1 *v12 = (struct s_8bf6c0_1 *)*(uint64_t*)v11;
    uint64_t v13;
    strings_TrimSpace(v12->field_0, v12->field_8, v12, &rbx=v13) /* arguments inferred */;
    if (v13 == 0) return (uint64_t)&g_951bd4;
    struct s_8bf6c0_2 *v14 = (struct s_8bf6c0_2 *)*(uint64_t*)v11;
    uint64_t v15 = strings_TrimSpace(v14->field_0, v14->field_8, v14) /* arguments inferred */;
    uint64_t v16;
    uint64_t v17 = strings_Replace(v15, &rbx=v16) /* arguments inferred */;
    uint64_t v18 = v1 - 0x18;
    *(uint64_t*)v18 = v17;
    uint64_t v19 = v1 - 0xc0;
    *(uint64_t*)v19 = v16;
    if ((int64_t)runtime_countrunes(v17) /* arguments inferred */ <= 0x78) return *(uint64_t*)v18;
    uint64_t v21;
    uint64_t v20 = runtime_stringtoslicerune(v1 - 0x98, *(uint64_t*)v18, *(uint64_t*)v19, &rcx=v21) /* arguments inferred */;
    if (v21 < 0x78) {
        runtime_panicSliceAcap(v20) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v22 = runtime_slicerunetostring(v1 - 0xb8, v20, 0x78) /* arguments inferred */;
    return runtime_concatstring2(0, v22) /* arguments inferred */;
}
