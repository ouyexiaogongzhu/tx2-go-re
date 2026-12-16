// assumes: go_internal_amd64 at 3 calls with inferred arguments; the return value is not shown: every call in the image (2 sites) overwrites the result registers before reading them
void main_clearPID(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rcx;
    uint64_t v6 = rbx;
    uint64_t v7 = rdi;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v6;
        *(uint64_t*)(v1 + 0x18) = v5;
        *(uint64_t*)(v1 + 0x20) = v7;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_524028 + 8);
        v6 = *(uint64_t*)(unknown_rsp_524028 + 0x10);
        v5 = *(uint64_t*)(unknown_rsp_524028 + 0x18);
        v7 = *(uint64_t*)(unknown_rsp_524028 + 0x20);
        v1 = unknown_rsp_524028;
        v2 = unknown_r14_524028;
        v3 = unknown_rbp_524028;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 8) = v4;
    *(uint64_t*)(v1 + 0x18) = v5;
    uint64_t v8 = main_pidFile(v4, v6, v5, v7) /* arguments inferred */;
    os_Remove(v8) /* arguments inferred */;
}
