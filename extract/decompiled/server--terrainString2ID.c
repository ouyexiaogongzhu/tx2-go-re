// assumes: go_internal_amd64 at 4 calls with inferred arguments
uint64_t tx2_internal_server_terrainString2ID(uint64_t rax, uint64_t rbx) {
    bool v14;
    uint32_t v20, v22, v26, v28, v30, v35;
    uint64_t v13, v18, v19, v21, v23, v24, v25, v27, v29, v31, v32, v33, v34;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_b50000 + 8);
        v5 = *(uint64_t*)(unknown_rsp_b50000 + 0x10);
        v1 = unknown_rsp_b50000;
        v2 = unknown_r14_b50000;
        v3 = unknown_rbp_b50000;
    }
    uint64_t v6 = v1 - 0x48;
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 8) = v4;
    uint64_t v8;
    uint64_t v7 = runtime_stringtoslicebyte(v1 - 0x28, v4, v5, &rbx=v8) /* arguments inferred */;
    uint32_t v9 = 0xf4fa8928;
    uint64_t v10 = 0;
    uint32_t v11 = 0x37a8470e;
    uint32_t v12 = 0x7758b42b;
    while (true) {
        *(uint32_t*)(v1 - 0x2c) = 0;
        v13 = 0;
        while (true) {
            v14 = (int64_t)v13 >= 4;
            if (v14) break;
            uint64_t v15 = v10 + v13;
            if ((int64_t)v8 <= (int64_t)v15) break;
            if (v8 <= v15) {
                runtime_panicIndex(v15) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            if (*(uint8_t*)(v7 + v15) == 0) break;
            *(uint8_t*)(v6 + v13 + 0x1c) = *(uint8_t*)(v7 + v15);
            v13 = v13 + 1;
        }
        uint32_t v16 = v9;
        uint32_t v17 = __rotate_left32(v16, 1);
        v9 = v17;
        v18 = v17 ^ 0x267b0b11;
        if (v13 == 0) {
            v19 = v11 ^ 0x9be74448;
            v20 = v12 ^ 0x9be74448;
            v21 = (((uint32_t)(v18 + v19) | 0x804021) & 0x7dfefbff) * (uint64_t)v20;
            v22 = v21 >> 0x20;
            v23 = ((v22 >> 0x1f) & 1) + ((uint32_t)v21 + (uint64_t)(v22 << 1));
            v24 = ((((uint32_t)v18 + v20) | 0x2040801) & 0xbfef7fdf) * v19;
            v25 = (v24 >> 0x20) + (uint32_t)v24 + ((uint32_t)(v24 >> 0x20) != 0);
            v26 = __rotate_left32(v9, 1) ^ 0x267b0b11;
            v27 = ((uint32_t)v25 + (v25 > 0xffffffff)) ^ 0x66f42c48;
            v28 = (v23 > 0xffffffff ? (uint32_t)(v23 + 2) : (uint32_t)v23) ^ 0x66f42c48;
            v29 = (((uint32_t)(v27 + v26) | 0x804021) & 0x7dfefbff) * (uint64_t)v28;
            v30 = v29 >> 0x20;
            v31 = (uint32_t)v29 + (uint64_t)(v30 << 1) + ((v30 >> 0x1f) & 1);
            v32 = (((v28 + v26) | 0x2040801) & 0xbfef7fdf) * v27;
            v33 = (uint32_t)v32 + (v32 >> 0x20) + ((uint32_t)(v32 >> 0x20) != 0);
            return (v31 > 0xffffffff ? (uint32_t)(v31 + 2) : (uint32_t)v31) ^ ((uint32_t)v33 + (v33 > 0xffffffff));
        }
        v34 = v13 - 1;
        v35 = 0;
        while ((int64_t)v34 >= 0) {
            if (v34 >= 4) {
                runtime_panicIndex(v34) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            v35 = (v35 << 8) | *(uint8_t*)(v6 + v34 + 0x1c);
            v34 = v34 - 1;
        }
        uint32_t v36 = v35;
        uint64_t v37 = v11 ^ v36;
        uint64_t v38 = v36 ^ v12;
        uint64_t v39 = (((uint32_t)(v37 + v18) | 0x804021) & 0x7dfefbff) * v38;
        uint32_t v40 = v39 >> 0x20;
        uint64_t v41 = ((v40 >> 0x1f) & 1) + ((uint32_t)v39 + (uint64_t)(v40 << 1));
        v12 = (uint64_t)(v41 > 0xffffffff ? (uint32_t)(v41 + 2) : (uint32_t)v41);
        uint64_t v42 = (((uint32_t)(v38 + v18) | 0x2040801) & 0xbfef7fdf) * v37;
        uint64_t v43 = (uint32_t)v42 + (v42 >> 0x20) + ((uint32_t)(v42 >> 0x20) != 0);
        v11 = (uint32_t)v43 + (v43 > 0xffffffff);
        if (!v14) {
            uint32_t v44 = __rotate_left32(v16, 2);
            v9 = v44;
            v18 = v44 ^ 0x267b0b11;
            v19 = v11 ^ 0x9be74448;
            v20 = v12 ^ 0x9be74448;
            v21 = (((uint32_t)(v18 + v19) | 0x804021) & 0x7dfefbff) * (uint64_t)v20;
            v22 = v21 >> 0x20;
            v23 = ((v22 >> 0x1f) & 1) + ((uint32_t)v21 + (uint64_t)(v22 << 1));
            v24 = ((((uint32_t)v18 + v20) | 0x2040801) & 0xbfef7fdf) * v19;
            v25 = (v24 >> 0x20) + (uint32_t)v24 + ((uint32_t)(v24 >> 0x20) != 0);
            v26 = __rotate_left32(v9, 1) ^ 0x267b0b11;
            v27 = ((uint32_t)v25 + (v25 > 0xffffffff)) ^ 0x66f42c48;
            v28 = (v23 > 0xffffffff ? (uint32_t)(v23 + 2) : (uint32_t)v23) ^ 0x66f42c48;
            v29 = (((uint32_t)(v27 + v26) | 0x804021) & 0x7dfefbff) * (uint64_t)v28;
            v30 = v29 >> 0x20;
            v31 = (uint32_t)v29 + (uint64_t)(v30 << 1) + ((v30 >> 0x1f) & 1);
            v32 = (((v28 + v26) | 0x2040801) & 0xbfef7fdf) * v27;
            v33 = (uint32_t)v32 + (v32 >> 0x20) + ((uint32_t)(v32 >> 0x20) != 0);
            return (v31 > 0xffffffff ? (uint32_t)(v31 + 2) : (uint32_t)v31) ^ ((uint32_t)v33 + (v33 > 0xffffffff));
        }
        v10 = v10 + 4;
    }
}
