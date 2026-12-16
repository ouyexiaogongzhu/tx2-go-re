struct s_51dcc0_1 {
    uint8_t pad_0[0x18];
    uint64_t field_18;
    uint64_t field_20;
};
// assumes: go_internal_amd64 at 14 calls with inferred arguments
uint64_t main___registryView__lookup(uint64_t rax, uint64_t rbx) {
    uint8_t v23;
    uint64_t v24, v40;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    while (v1 - 0xb8 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 0x58) = v4;
        *(uint64_t*)(v1 + 0x60) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_51e13a + 0x58);
        v5 = *(uint64_t*)(unknown_rsp_51e13a + 0x60);
        v1 = unknown_rsp_51e13a;
        v2 = unknown_r14_51e13a;
        v3 = unknown_rbp_51e13a;
    }
    uint64_t v6 = v1 - 8;
    *(uint64_t*)v6 = v3;
    uint64_t v7 = v1 - 0x148;
    *(uint64_t*)v7 = v6;
    uint64_t v9;
    uint64_t v8 = sub_462810(v4, v5, &rbx=v9) /* arguments inferred */;
    if (*(uint8_t*)v8 == 0) return 0;
    uint64_t v10 = v1 + 0x58;
    *(uint64_t*)v10 = v8;
    uint64_t v11 = v1 + 0x60;
    *(uint64_t*)v11 = v9;
    *(uint64_t*)v7 = *(uint64_t*)v7;
    uint64_t v13;
    uint64_t v12 = sub_462810(v8, &rbx=v13) /* arguments inferred */;
    uint64_t v14 = *(uint64_t*)v7;
    uint64_t v15 = runtime_mapaccess2_faststr(&g_541e80, *(uint64_t*)(v12 + 0x18), *(uint64_t*)(v13 + 8), *(uint64_t*)(v13 + 0x10)) /* arguments inferred */;
    *(uint64_t*)v7 = v14;
    uint64_t v16 = sub_462b7a(v15) /* arguments inferred */;
    *(uint64_t*)v7 = *(uint64_t*)v7;
    uint8_t v18;
    uint64_t v17 = sub_462b7a(v16, &rbx=v18) /* arguments inferred */;
    uint64_t v19 = *(uint64_t*)v7;
    if (v18 != 0) {
        *(uint64_t*)v7 = v19;
        sub_462b7a(v17) /* arguments inferred */;
        return 1;
    }
    struct s_51dcc0_1 *v20 = (struct s_51dcc0_1 *)*(uint64_t*)v11;
    uint16_t *v21 = v20->field_18;
    uint64_t v22 = v20->field_20;
    if ((int64_t)v22 > 4) {
        if (v22 != 5) {
            if (v22 != 6) {
                if (v22 != 7) {
                    v23 = 0;
                    v24 = 0;
                } else if (*(uint32_t*)v21 != 0x63746361) {
                L_51deb4:
                    if (*(uint32_t*)v21 != 0x74616863 || v21[2] != 0x7061 || *(uint8_t*)(v21 + 3 /* 6 bytes */) != 0x70) {
                        if (*(uint32_t*)v21 != 0x65746167 || v21[2] != 0x6177 || *(uint8_t*)(v21 + 3 /* 6 bytes */) != 0x79) {
                            v23 = 0;
                            v24 = 0;
                        } else {
                            v23 = 1;
                            v24 = 1;
                        }
                    } else {
                        v23 = 1;
                        v24 = 3;
                    }
                } else if (v21[2] != 0x646f) {
                    if (*(uint32_t*)v21 != 0x74616863 || v21[2] != 0x7061 || *(uint8_t*)(v21 + 3 /* 6 bytes */) != 0x70) {
                        if (*(uint32_t*)v21 != 0x65746167 || v21[2] != 0x6177 || *(uint8_t*)(v21 + 3 /* 6 bytes */) != 0x79) {
                            v23 = 0;
                            v24 = 0;
                        } else {
                            v23 = 1;
                            v24 = 1;
                        }
                    } else {
                        v23 = 1;
                        v24 = 3;
                    }
                } else if (*(uint8_t*)(v21 + 3 /* 6 bytes */) != 0x65) {
                    goto L_51deb4;
                } else {
                    v23 = 1;
                    v24 = 0xa;
                }
            } else {
                if (*(uint32_t*)v21 != 0x6170616d || v21[2] != 0x7070) {
                    v23 = 0;
                    v24 = 0;
                } else {
                    v23 = 1;
                    v24 = 2;
                }
            }
        } else {
            if (*(uint32_t*)v21 != 0x676d6264 || *(uint8_t*)(v21 + 2 /* 4 bytes */) != 0x72) {
                v23 = 0;
                v24 = 0;
            } else {
                v23 = 1;
                v24 = 4;
            }
        }
    } else if (v22 != 2) {
        if (v22 != 4) {
            v23 = 0;
            v24 = 0;
        } else if (*(uint32_t*)v21 != 0x656d6167) {
            if (*(uint32_t*)v21 != 0x6d616574) {
                v23 = 0;
                v24 = 0;
            } else {
                v23 = 1;
                v24 = 7;
            }
        } else {
            v23 = 1;
            v24 = 6;
        }
    } else if (*v21 != 0x6d67) {
        v23 = 0;
        v24 = 0;
    } else {
        v23 = 1;
        v24 = 5;
    }
    if (v23 == 0) {
        *(uint64_t*)v7 = v19;
        sub_462810(v24) /* arguments inferred */;
        return 0;
    }
    uint8_t v25 = v24;
    uint64_t v26 = v1 - 0x113;
    *(uint8_t*)v26 = v25;
    uint64_t v27 = v1 - 0x111;
    *(uint8_t*)v27 = v25;
    uint64_t v28 = runtime_mapaccess1(&g_541f40, *(uint64_t*)(*(uint64_t*)v10 + 0x20), v27) /* arguments inferred */;
    uint64_t v29 = *(uint64_t*)(v28 + 8);
    uint64_t v30 = *(uint64_t*)v28;
    if (v29 == 0) {
        *(uint64_t*)v7 = v19;
        sub_462810(v28) /* arguments inferred */;
        return 0;
    }
    uint64_t v31 = v1 - 0x108;
    *(uint64_t*)v31 = v29;
    uint32_t *v32 = *(uint32_t **)v11;
    uint64_t v33 = 0;
    while (true) {
        uint64_t v34 = v1 - 0x110;
        *(uint64_t*)v34 = v33;
        uint64_t v35 = v1 - 0x100;
        *(uint64_t*)v35 = v30;
        *(uint64_t*)v7 = v19;
        v28 = sub_462b7a(v33) /* arguments inferred */;
        v19 = *(uint64_t*)v7;
        uint32_t v36 = v32[0xa];
        if (v36 == 0) {
            uint64_t v37 = v1 - 0x112;
            *(uint8_t*)v37 = *(uint8_t*)v26;
            v28 = runtime_mapaccess1(&g_541f40, *(uint64_t*)(*(uint64_t*)v10 + 0x20), v37) /* arguments inferred */;
            if (*(uint64_t*)(v28 + 8) == 1) {
                *(uint64_t*)v7 = v19;
                sub_462b7a(v28) /* arguments inferred */;
                return 1;
            }
        } else {
            uint32_t *v38 = *(uint32_t **)(v1 - 0xd0);
            uint64_t v39 = *(uint64_t*)(v1 - 0xc8);
            v40 = 0;
            while ((int64_t)v40 < (int64_t)v39) {
                if (v38[v40] == v36) {
                    *(uint64_t*)v7 = v19;
                    sub_462b7a(v28) /* arguments inferred */;
                    return 1;
                }
                v40 = v40 + 1;
            }
        }
        v33 = *(uint64_t*)v34 + 1;
        if ((int64_t)*(uint64_t*)v31 <= (int64_t)v33) {
            *(uint64_t*)v7 = v19;
            sub_462810(v28) /* arguments inferred */;
            return 0;
        }
        v30 = *(uint64_t*)v35 + 0x50;
        v32 = *(uint32_t **)v11;
    }
}
