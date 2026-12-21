
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_afd2c0(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined4 param_4,
                undefined8 param_5,undefined8 param_6,undefined8 param_7)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  int *piVar5;
  uint uVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  int iVar9;
  undefined8 extraout_RAX;
  undefined8 uVar10;
  int extraout_RAX_00;
  undefined8 extraout_RAX_01;
  undefined8 extraout_RCX;
  undefined8 *extraout_RCX_00;
  int extraout_RCX_01;
  undefined8 extraout_RCX_02;
  uint uVar11;
  int iVar12;
  char extraout_BL;
  undefined8 extraout_RBX;
  int extraout_RBX_00;
  int extraout_RBX_01;
  undefined8 extraout_RBX_02;
  undefined1 *unaff_RBP;
  int iVar13;
  int extraout_RSI;
  int extraout_RSI_00;
  int extraout_RSI_01;
  undefined8 extraout_RSI_02;
  undefined8 extraout_RSI_03;
  undefined4 extraout_EDI;
  uint uVar14;
  undefined8 *extraout_RDI;
  undefined8 *extraout_RDI_00;
  undefined8 *puVar15;
  undefined8 extraout_R8;
  undefined8 extraout_R8_00;
  int extraout_R8_01;
  undefined8 extraout_R8_02;
  undefined8 extraout_R9;
  uint extraout_R10;
  uint uVar16;
  int unaff_R14;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar17 [16];
  
  do {
    if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -0x308)) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(undefined4 *)((int)register0x00000020 + -0x304) = param_4;
      *(undefined8 *)((int)register0x00000020 + 0x38) = param_7;
      *(undefined8 *)((int)register0x00000020 + 0x30) = param_6;
      *(undefined8 *)((int)register0x00000020 + 0x28) = param_5;
      *(undefined8 *)((int)register0x00000020 + 0x10) = param_2;
      *(undefined8 *)((int)register0x00000020 + 8) = param_1;
      *(undefined8 *)((int)register0x00000020 + -0x2c0) = param_3;
      *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafd328;
      iVar9 = func_0x00afa140(param_3);
      if ((((iVar9 != 0) && (piVar5 = *(int **)(iVar9 + 0x90), *(int *)(iVar9 + 0x98) == 0xb)) &&
          (*piVar5 == 0x73614d6c6c696b53)) &&
         (((short)piVar5[1] == 0x6574 && (*(char *)((int)piVar5 + 10) == 'r')))) {
        *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafd392;
        func_0x00b132a0(*(undefined8 *)((int)register0x00000020 + 8),
                        *(undefined8 *)((int)register0x00000020 + 0x10),iVar9,
                        *(undefined4 *)((int)register0x00000020 + -0x304),
                        *(undefined8 *)((int)register0x00000020 + 0x28),
                        *(undefined8 *)((int)register0x00000020 + 0x30),
                        *(undefined8 *)((int)register0x00000020 + 0x38));
        return;
      }
      *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafd3af;
      auVar17 = func_0x00afa140(*(undefined8 *)((int)register0x00000020 + -0x2c0));
      iVar9 = auVar17._8_8_;
      if ((auVar17._0_8_ == 0) || (iVar9 == 0)) {
        return;
      }
      uVar6 = *(uint *)((int)register0x00000020 + 0x30);
      uVar11 = uVar6 - 9;
      if (8 < uVar11) {
        *(undefined8 *)((int)register0x00000020 + -600) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x250) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x248) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x240) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x238) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x230) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafd428;
        uVar10 = func_0x0040ab00(uVar6);
        *(undefined **)((int)register0x00000020 + -600) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x250) = uVar10;
        *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafd45c;
        uVar10 = func_0x0040ac20(*(undefined8 *)((int)register0x00000020 + 0x28),
                                 *(undefined8 *)((int)register0x00000020 + 0x30),
                                 *(undefined8 *)((int)register0x00000020 + 0x38));
        *(undefined **)((int)register0x00000020 + -0x248) = &UNK_00c40180;
        *(undefined8 *)((int)register0x00000020 + -0x240) = uVar10;
        uVar10 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 200);
        uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xc0);
        *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafd48e;
        uVar10 = func_0x0040ab80(uVar7,uVar10);
        *(undefined **)((int)register0x00000020 + -0x238) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x230) = uVar10;
        *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafd4c6;
        auVar17 = func_0x004cc9c0(&UNK_00d28801,0x4e,(undefined1 *)((int)register0x00000020 + -600),
                                  3,3);
        uVar10 = **(undefined8 **)((int)register0x00000020 + 8);
        *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafd4e5;
        func_0x00530e00(uVar10,auVar17._0_8_,auVar17._8_8_);
        return;
      }
      iVar12 = *(int *)((int)register0x00000020 + 0x28);
      bVar1 = *(byte *)(iVar12 + 4);
      bVar2 = *(byte *)(iVar12 + 5);
      uVar16 = uVar6 - 2;
      if (5 < uVar16) {
        uVar14 = 0;
        for (; -1 < (int)uVar11; uVar11 = uVar11 - 1) {
          uVar14 = uVar14 << 8 | (uint)*(byte *)(iVar12 + 6 + uVar11);
        }
        if (uVar16 < uVar6) {
          *(uint *)((int)register0x00000020 + -0x2c8) = (uint)bVar2;
          if (uVar14 == 0) {
            uVar14 = 1;
          }
          bVar3 = *(byte *)((uVar6 - 2) + iVar12);
          bVar4 = *(byte *)((uVar6 - 1) + iVar12);
          iVar13 = (uint)bVar1 * 0x30 + (uint)bVar2;
          iVar12 = *(int *)(iVar9 + 0x50);
          if (*(int *)(iVar9 + 0x58) <= iVar13) {
            *(undefined8 *)((int)register0x00000020 + -0x2d0) = *(undefined8 *)(iVar9 + 0x58);
            *(undefined1 **)((int)register0x00000020 + -0x398) = unaff_RBP;
            *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafda14;
            func_0x00465630();
            *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafda25;
            uVar10 = func_0x0040ab00(extraout_R8_00);
            *(undefined **)((int)register0x00000020 + -0x228) = &UNK_00c42360;
            *(undefined8 *)((int)register0x00000020 + -0x220) = uVar10;
            *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafda49;
            uVar10 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x2c8));
            *(undefined **)((int)register0x00000020 + -0x218) = &UNK_00c42360;
            *(undefined8 *)((int)register0x00000020 + -0x210) = uVar10;
            *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafda6d;
            uVar10 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x2d0));
            *(undefined **)((int)register0x00000020 + -0x208) = &UNK_00c42360;
            *(undefined8 *)((int)register0x00000020 + -0x200) = uVar10;
            *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafda91;
            uVar10 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x2c0));
            *(undefined **)((int)register0x00000020 + -0x1f8) = &UNK_00c42360;
            *(undefined8 *)((int)register0x00000020 + -0x1f0) = uVar10;
            uVar10 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 200);
            uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xc0);
            *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafdac5;
            uVar10 = func_0x0040ab80(uVar7,uVar10);
            *(undefined **)((int)register0x00000020 + -0x1e8) = &UNK_00c42c20;
            *(undefined8 *)((int)register0x00000020 + -0x1e0) = uVar10;
            *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafdafd;
            auVar17 = func_0x004cc9c0(&UNK_00d3c05a,0x66,
                                      (undefined1 *)((int)register0x00000020 + -0x228),5,5);
            uVar10 = **(undefined8 **)((int)register0x00000020 + 8);
            *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafdb1c;
            func_0x00530e00(uVar10,auVar17._0_8_,auVar17._8_8_);
            return;
          }
          *(int *)((int)register0x00000020 + -0x2b8) = auVar17._0_8_;
          *(uint *)((int)register0x00000020 + -0x2c8) = (uint)bVar4;
          *(uint *)((int)register0x00000020 + -0x2d0) = (uint)bVar3;
          *(uint *)((int)register0x00000020 + -0x2e8) = uVar14;
          *(undefined8 *)((int)register0x00000020 + -0x2f8) = *(undefined8 *)(iVar12 + iVar13 * 8);
          *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafd59b;
          iVar9 = func_0x007e8160();
          if (iVar9 == 0) {
            *(undefined8 *)((int)register0x00000020 + -0x278) = in_XMM15_Qa;
            *(undefined8 *)((int)register0x00000020 + -0x270) = in_XMM15_Qb;
            *(undefined8 *)((int)register0x00000020 + -0x268) = in_XMM15_Qa;
            *(undefined8 *)((int)register0x00000020 + -0x260) = in_XMM15_Qb;
            *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafd954;
            uVar10 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x2f8));
            *(undefined **)((int)register0x00000020 + -0x278) = &UNK_00c42360;
            *(undefined8 *)((int)register0x00000020 + -0x270) = uVar10;
            uVar10 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xc0);
            uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 200);
            *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafd986;
            uVar10 = func_0x0040ab80(uVar10,uVar7);
            *(undefined **)((int)register0x00000020 + -0x268) = &UNK_00c42c20;
            *(undefined8 *)((int)register0x00000020 + -0x260) = uVar10;
            *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafd9be;
            auVar17 = func_0x004cc9c0(&UNK_00d1f593,0x44,
                                      (undefined1 *)((int)register0x00000020 + -0x278),2,2);
            uVar10 = **(undefined8 **)((int)register0x00000020 + 8);
            *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafd9dd;
            func_0x00530e00(uVar10,auVar17._0_8_,auVar17._8_8_);
            return;
          }
          *(int *)((int)register0x00000020 + -0x2b0) = iVar9;
          uVar10 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xc0);
          uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 200);
          *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafd5d4;
          iVar9 = func_0x00af7480(*(undefined8 *)((int)register0x00000020 + 8),uVar10,uVar7);
          if ((extraout_BL == '\0') || (iVar9 == 0)) {
            *(undefined8 *)((int)register0x00000020 + -0x288) = in_XMM15_Qa;
            *(undefined8 *)((int)register0x00000020 + -0x280) = in_XMM15_Qb;
            uVar10 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xc0);
            uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 200);
            *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafd8c9;
            uVar10 = func_0x0040ab80(uVar10,uVar7);
            *(undefined **)((int)register0x00000020 + -0x288) = &UNK_00c42c20;
            *(undefined8 *)((int)register0x00000020 + -0x280) = uVar10;
            *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafd905;
            auVar17 = func_0x004cc9c0(&UNK_00d1445a,0x36,
                                      (undefined1 *)((int)register0x00000020 + -0x288),1,1);
            uVar10 = **(undefined8 **)((int)register0x00000020 + 8);
            *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafd925;
            func_0x00530e00(uVar10,auVar17._0_8_,auVar17._8_8_);
            return;
          }
          *(int *)((int)register0x00000020 + -0x2a8) = iVar9;
          iVar12 = *(int *)(*(int *)((int)register0x00000020 + -0x2b0) + 0x28);
          *(int *)((int)register0x00000020 + -0x300) =
               iVar12 * *(int *)((int)register0x00000020 + -0x2e8);
          if (*(int *)(iVar9 + 0x148) < iVar12 * *(int *)((int)register0x00000020 + -0x2e8)) {
            *(undefined1 **)((int)register0x00000020 + -0x398) = unaff_RBP;
            *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafd670;
            func_0x0046562b();
            *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafd67c;
            uVar10 = func_0x0040ab00(extraout_R8);
            *(undefined **)((int)register0x00000020 + -0x128) = &UNK_00c42360;
            *(undefined8 *)((int)register0x00000020 + -0x120) = uVar10;
            uVar10 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x2a8) + 0x148);
            *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafd6a7;
            uVar10 = func_0x0040ab00(uVar10);
            *(undefined **)((int)register0x00000020 + -0x118) = &UNK_00c42360;
            *(undefined8 *)((int)register0x00000020 + -0x110) = uVar10;
            *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafd6cb;
            uVar10 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x2f8));
            *(undefined **)((int)register0x00000020 + -0x108) = &UNK_00c42360;
            *(undefined8 *)((int)register0x00000020 + -0x100) = uVar10;
            *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafd6ef;
            uVar10 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x2e8));
            *(undefined **)((int)register0x00000020 + -0xf8) = &UNK_00c42360;
            *(undefined8 *)((int)register0x00000020 + -0xf0) = uVar10;
            *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafd713;
            uVar10 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x2c0));
            *(undefined **)((int)register0x00000020 + -0xe8) = &UNK_00c42360;
            *(undefined8 *)((int)register0x00000020 + -0xe0) = uVar10;
            uVar10 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 200);
            uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xc0);
            *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafd745;
            uVar10 = func_0x0040ab80(uVar7,uVar10);
            *(undefined **)((int)register0x00000020 + -0xd8) = &UNK_00c42c20;
            *(undefined8 *)((int)register0x00000020 + -0xd0) = uVar10;
            *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafd77d;
            auVar17 = func_0x004cc9c0(&UNK_00d3b6e1,0x65,
                                      (undefined1 *)((int)register0x00000020 + -0x128),6,6);
            uVar10 = **(undefined8 **)((int)register0x00000020 + 8);
            *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafd79c;
            func_0x00530e00(uVar10,auVar17._0_8_,auVar17._8_8_);
            *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafd7a9;
            auVar17 = func_0x007e6680(*(undefined8 *)((int)register0x00000020 + -0x2f8));
            *(int *)((int)register0x00000020 + -0x290) = auVar17._0_8_;
            *(int *)((int)register0x00000020 + -0x2c0) = auVar17._8_8_;
            *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafd7c6;
            auVar17 = func_0x00afe520(*(undefined8 *)((int)register0x00000020 + -0x300));
            *(int *)((int)register0x00000020 + -0x298) = auVar17._0_8_;
            *(int *)((int)register0x00000020 + -0x2c8) = auVar17._8_8_;
            *(undefined8 *)((int)register0x00000020 + -0x278) = in_XMM15_Qa;
            *(undefined8 *)((int)register0x00000020 + -0x270) = in_XMM15_Qb;
            *(undefined8 *)((int)register0x00000020 + -0x268) = in_XMM15_Qa;
            *(undefined8 *)((int)register0x00000020 + -0x260) = in_XMM15_Qb;
            *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafd7fd;
            uVar10 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x290),
                                     *(undefined8 *)((int)register0x00000020 + -0x2c0));
            *(undefined **)((int)register0x00000020 + -0x278) = &UNK_00c42c20;
            *(undefined8 *)((int)register0x00000020 + -0x270) = uVar10;
            *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafd829;
            uVar10 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x298),
                                     *(undefined8 *)((int)register0x00000020 + -0x2c8));
            *(undefined **)((int)register0x00000020 + -0x268) = &UNK_00c42c20;
            *(undefined8 *)((int)register0x00000020 + -0x260) = uVar10;
            *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafd865;
            auVar17 = func_0x004cc9c0(&UNK_00cfdffd,0x21,
                                      (undefined1 *)((int)register0x00000020 + -0x278),2,2);
            *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafd895;
            func_0x00ae7be0(*(undefined8 *)((int)register0x00000020 + 8),
                            *(undefined8 *)((int)register0x00000020 + 0x10),
                            *(undefined8 *)((int)register0x00000020 + -0x2a8),auVar17._0_8_,
                            auVar17._8_8_,&UNK_00cebf06,0x16);
            return;
          }
          uVar10 = *(undefined8 *)(iVar9 + 0x2e0);
          uVar7 = *(undefined8 *)(iVar9 + 0x2e8);
          uVar8 = *(undefined8 *)(iVar9 + 0x2f0);
          *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafd63f;
          func_0x00a218c0(uVar10,uVar7,uVar8,*(undefined8 *)((int)register0x00000020 + -0x2f8));
          if (extraout_RSI == 0) {
            iVar9 = 0;
          }
          else {
            iVar12 = 0;
            iVar9 = 0;
            iVar13 = extraout_RSI;
            puVar15 = extraout_RDI;
            while( true ) {
              *(undefined8 *)((int)register0x00000020 + -0x180) = *puVar15;
              *(undefined1 **)((int)register0x00000020 + -0x398) = unaff_RBP;
              *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafe1f1;
              func_0x0046599a(iVar12,puVar15,iVar9,(undefined1 *)((int)register0x00000020 + -0x178),
                              puVar15 + 1,iVar13);
              unaff_RBP = *(undefined1 **)((int)register0x00000020 + -0x398);
              iVar12 = extraout_RAX_00 + 1;
              iVar9 = extraout_RCX_01 + *(int *)((int)register0x00000020 + -0x168);
              if (extraout_R8_01 <= iVar12) break;
              puVar15 = (undefined8 *)(extraout_RBX_00 + 0x58);
              iVar13 = extraout_R8_01;
            }
          }
          if (iVar9 < *(int *)((int)register0x00000020 + -0x2e8)) {
            *(int *)((int)register0x00000020 + -0x2f0) = iVar9;
            *(undefined1 **)((int)register0x00000020 + -0x398) = unaff_RBP;
            *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafdbf3;
            func_0x00465630();
            *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafdbff;
            uVar10 = func_0x0040ab00(extraout_RSI_02);
            *(undefined **)((int)register0x00000020 + -0x228) = &UNK_00c42360;
            *(undefined8 *)((int)register0x00000020 + -0x220) = uVar10;
            *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafdc25;
            uVar10 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x2f0));
            *(undefined **)((int)register0x00000020 + -0x218) = &UNK_00c42360;
            *(undefined8 *)((int)register0x00000020 + -0x210) = uVar10;
            *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafdc49;
            uVar10 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x2f8));
            *(undefined **)((int)register0x00000020 + -0x208) = &UNK_00c42360;
            *(undefined8 *)((int)register0x00000020 + -0x200) = uVar10;
            *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafdc6d;
            uVar10 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x2c0));
            *(undefined **)((int)register0x00000020 + -0x1f8) = &UNK_00c42360;
            *(undefined8 *)((int)register0x00000020 + -0x1f0) = uVar10;
            uVar10 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xc0);
            uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 200);
            *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafdc9f;
            uVar10 = func_0x0040ab80(uVar10,uVar7);
            *(undefined **)((int)register0x00000020 + -0x1e8) = &UNK_00c42c20;
            *(undefined8 *)((int)register0x00000020 + -0x1e0) = uVar10;
            *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafdcd7;
            auVar17 = func_0x004cc9c0(&UNK_00d4c1cd,0x84,
                                      (undefined1 *)((int)register0x00000020 + -0x228),5,5);
            uVar10 = **(undefined8 **)((int)register0x00000020 + 8);
            *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafdcf6;
            func_0x00530e00(uVar10,auVar17._0_8_,auVar17._8_8_);
            *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafdd2c;
            func_0x00ae7be0(*(undefined8 *)((int)register0x00000020 + 8),
                            *(undefined8 *)((int)register0x00000020 + 0x10),
                            *(undefined8 *)((int)register0x00000020 + -0x2a8),&UNK_00ce9eae,0x15,
                            &UNK_00ce57e3,0x13);
            return;
          }
          iVar9 = *(int *)((int)register0x00000020 + -0x2a8);
          uVar10 = *(undefined8 *)(iVar9 + 0x2e0);
          uVar7 = *(undefined8 *)(iVar9 + 0x2e8);
          uVar8 = *(undefined8 *)(iVar9 + 0x2f0);
          *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafdb67;
          func_0x00a218c0(uVar10,uVar7,uVar8,*(undefined8 *)((int)register0x00000020 + -0x2f8));
          iVar9 = *(int *)((int)register0x00000020 + -0x2a8);
          *(undefined8 *)(iVar9 + 0x2e8) = extraout_RBX;
          *(undefined8 *)(iVar9 + 0x2f0) = extraout_RCX;
          if (_runtime_writeBarrier == 0) {
            *(undefined8 *)(iVar9 + 0x2e0) = extraout_RAX;
            iVar12 = extraout_RSI_00;
            puVar15 = extraout_RDI_00;
          }
          else {
            *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafdba5;
            func_0x00464ea0(extraout_RAX,extraout_RBX,extraout_RDI_00,iVar9 + 0x2e0);
            iVar12 = extraout_RSI_01;
            puVar15 = extraout_RCX_00;
          }
          *(int *)((int)register0x00000020 + -0x2e0) = iVar12;
          *(int *)(iVar9 + 0x148) =
               *(int *)(iVar9 + 0x148) - *(int *)((int)register0x00000020 + -0x300);
          if (iVar12 != 0) {
            iVar12 = 0;
            while( true ) {
              *(int *)((int)register0x00000020 + -0x2d8) = iVar12;
              *(undefined8 **)((int)register0x00000020 + -0x2a0) = puVar15;
              *(undefined8 *)((int)register0x00000020 + -0x1d8) = *puVar15;
              *(undefined1 **)((int)register0x00000020 + -0x398) = unaff_RBP;
              *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafe137;
              func_0x0046599a();
              *(undefined8 *)((int)register0x00000020 + -0x388) =
                   *(undefined8 *)((int)register0x00000020 + -0x1d8);
              *(undefined8 *)((int)register0x00000020 + -0x398) =
                   *(undefined8 *)((int)register0x00000020 + -0x398);
              *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafe16f;
              func_0x0046599a();
              unaff_RBP = *(undefined1 **)((int)register0x00000020 + -0x398);
              *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafe197;
              func_0x00a22860(*(undefined8 *)((int)register0x00000020 + 8),
                              *(undefined8 *)((int)register0x00000020 + 0x10),iVar9,&UNK_00cd2e0d,6)
              ;
              iVar12 = *(int *)((int)register0x00000020 + -0x2d8) + 1;
              if (*(int *)((int)register0x00000020 + -0x2e0) <= iVar12) break;
              puVar15 = (undefined8 *)(*(int *)((int)register0x00000020 + -0x2a0) + 0x58);
              iVar9 = *(int *)((int)register0x00000020 + -0x2a8);
            }
          }
          *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafdd49;
          auVar17 = func_0x007e6680(*(undefined8 *)((int)register0x00000020 + -0x2f8));
          *(int *)((int)register0x00000020 + -0x290) = auVar17._0_8_;
          *(int *)((int)register0x00000020 + -0x2d8) = auVar17._8_8_;
          *(undefined1 **)((int)register0x00000020 + -0x398) = unaff_RBP;
          *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafdd70;
          func_0x0046560b();
          uVar10 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x2a8) + 0x50);
          uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x2a8) + 0x58);
          *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafdd8f;
          uVar10 = func_0x0040ab80(uVar10,uVar7);
          *(undefined **)((int)register0x00000020 + -200) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0xc0) = uVar10;
          *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafddb3;
          uVar10 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x2f8));
          *(undefined **)((int)register0x00000020 + -0xb8) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0xb0) = uVar10;
          *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafdddf;
          uVar10 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x290),
                                   *(undefined8 *)((int)register0x00000020 + -0x2d8));
          *(undefined **)((int)register0x00000020 + -0xa8) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0xa0) = uVar10;
          *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafde05;
          uVar10 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x2e8));
          *(undefined **)((int)register0x00000020 + -0x98) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x90) = uVar10;
          uVar10 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x2b0) + 0x28);
          *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafde2d;
          uVar10 = func_0x0040ab00(uVar10);
          *(undefined **)((int)register0x00000020 + -0x88) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x80) = uVar10;
          *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafde51;
          uVar10 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x300));
          *(undefined **)((int)register0x00000020 + -0x78) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x70) = uVar10;
          uVar10 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x2a8) + 0x148);
          *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafde7c;
          uVar10 = func_0x0040ab00(uVar10);
          *(undefined **)((int)register0x00000020 + -0x68) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x60) = uVar10;
          *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafdea5;
          uVar10 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x2e0));
          *(undefined **)((int)register0x00000020 + -0x58) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x50) = uVar10;
          *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafdec9;
          uVar10 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x2d0));
          *(undefined **)((int)register0x00000020 + -0x48) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x40) = uVar10;
          *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafdeed;
          uVar10 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x2c8));
          *(undefined **)((int)register0x00000020 + -0x38) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x30) = uVar10;
          *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafdf11;
          uVar10 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x2c0));
          *(undefined **)((int)register0x00000020 + -0x28) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x20) = uVar10;
          uVar10 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x2b8) + 0x48);
          uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x2b8) + 0x40);
          *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafdf3d;
          uVar10 = func_0x0040ab80(uVar7,uVar10);
          *(undefined **)((int)register0x00000020 + -0x18) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x10) = uVar10;
          *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafdf75;
          auVar17 = func_0x004cc9c0(&UNK_00d4d5ab,0x88,
                                    (undefined1 *)((int)register0x00000020 + -200),0xc,0xc);
          uVar10 = **(undefined8 **)((int)register0x00000020 + 8);
          *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafdf94;
          func_0x00530e00(uVar10,auVar17._0_8_,auVar17._8_8_);
          *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafdfa5;
          auVar17 = func_0x007e6680(*(undefined8 *)((int)register0x00000020 + -0x2f8));
          *(int *)((int)register0x00000020 + -0x290) = auVar17._0_8_;
          *(int *)((int)register0x00000020 + -0x2c0) = auVar17._8_8_;
          *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafdfc5;
          auVar17 = func_0x00afe520(*(undefined8 *)((int)register0x00000020 + -0x300));
          *(int *)((int)register0x00000020 + -0x298) = auVar17._0_8_;
          *(int *)((int)register0x00000020 + -0x2c8) = auVar17._8_8_;
          *(undefined8 *)((int)register0x00000020 + -600) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x250) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x248) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x240) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x238) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x230) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafe005;
          uVar10 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x290),
                                   *(undefined8 *)((int)register0x00000020 + -0x2c0));
          *(undefined **)((int)register0x00000020 + -600) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x250) = uVar10;
          *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafe029;
          uVar10 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x2e8));
          *(undefined **)((int)register0x00000020 + -0x248) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x240) = uVar10;
          *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafe055;
          uVar10 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x298),
                                   *(undefined8 *)((int)register0x00000020 + -0x2c8));
          *(undefined **)((int)register0x00000020 + -0x238) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x230) = uVar10;
          *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafe08d;
          auVar17 = func_0x004cc9c0(&UNK_00cf7994,0x1d,
                                    (undefined1 *)((int)register0x00000020 + -600),3,3);
          *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafe0bd;
          func_0x00ae7be0(*(undefined8 *)((int)register0x00000020 + 8),
                          *(undefined8 *)((int)register0x00000020 + 0x10),
                          *(undefined8 *)((int)register0x00000020 + -0x2a8),auVar17._0_8_,
                          auVar17._8_8_,&UNK_00cebeda,0x16);
          *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafe0da;
          func_0x00afe280(*(undefined8 *)((int)register0x00000020 + 8),
                          *(undefined8 *)((int)register0x00000020 + 0x10),
                          *(undefined8 *)((int)register0x00000020 + -0x2a8));
          return;
        }
        *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafe216;
        func_0x00465340(uVar16);
        iVar9 = extraout_RBX_01;
        uVar16 = extraout_R10;
      }
      *(undefined8 *)((int)register0x00000020 + -0x390) = 0xafe225;
      func_0x00465400(6,iVar9,uVar16);
      register0x00000020 = (BADSPACEBASE *)((int)register0x00000020 + -0x388);
      param_1 = extraout_RAX_01;
      param_3 = extraout_RCX_02;
      param_2 = extraout_RBX_02;
      param_5 = extraout_RSI_03;
      param_6 = extraout_R8_02;
      param_7 = extraout_R9;
      param_4 = extraout_EDI;
    }
    *(undefined8 *)((int)register0x00000020 + 8) = param_1;
    *(undefined8 *)((int)register0x00000020 + 0x10) = param_2;
    *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
    *(undefined4 *)((int)register0x00000020 + 0x20) = param_4;
    *(undefined8 *)((int)register0x00000020 + 0x28) = param_5;
    *(undefined8 *)((int)register0x00000020 + 0x30) = param_6;
    *(undefined8 *)((int)register0x00000020 + 0x38) = param_7;
    *(undefined8 *)((int)register0x00000020 + -8) = 0xafe24d;
    func_0x00462c60();
    param_1 = *(undefined8 *)((int)register0x00000020 + 8);
    param_2 = *(undefined8 *)((int)register0x00000020 + 0x10);
    param_3 = *(undefined8 *)((int)register0x00000020 + 0x18);
    param_4 = *(undefined4 *)((int)register0x00000020 + 0x20);
    param_5 = *(undefined8 *)((int)register0x00000020 + 0x28);
    param_6 = *(undefined8 *)((int)register0x00000020 + 0x30);
    param_7 = *(undefined8 *)((int)register0x00000020 + 0x38);
  } while( true );
}

