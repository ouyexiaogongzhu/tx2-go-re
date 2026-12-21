
void func_b132a0(undefined8 param_1,int param_2,undefined8 param_3,undefined4 param_4,
                undefined8 param_5,int param_6,undefined8 param_7)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined8 uVar4;
  byte *pbVar5;
  undefined1 *puVar6;
  int extraout_RAX;
  undefined8 uVar7;
  undefined8 extraout_RAX_00;
  int iVar8;
  undefined8 uVar9;
  uint extraout_RCX;
  undefined *puVar10;
  undefined8 extraout_RCX_00;
  byte bVar11;
  char extraout_BL;
  int extraout_RBX;
  int iVar12;
  int extraout_RBX_00;
  int extraout_RBX_01;
  undefined1 *unaff_RBP;
  uint uVar13;
  undefined8 extraout_RSI;
  undefined4 extraout_EDI;
  uint uVar14;
  uint extraout_RDI;
  int extraout_R8;
  int iVar15;
  undefined8 extraout_R9;
  undefined8 *puVar16;
  int unaff_R14;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar17 [16];
  
  do {
    if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -0x340)) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(undefined8 *)((int)register0x00000020 + 0x28) = param_5;
      *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
      *(int *)((int)register0x00000020 + 0x10) = param_2;
      *(undefined8 *)((int)register0x00000020 + 8) = param_1;
      if (param_6 == 4) {
        *(undefined4 *)((int)register0x00000020 + -0x36c) = param_4;
        uVar7 = *(undefined8 *)(param_2 + 0xc0);
        uVar4 = *(undefined8 *)(param_2 + 200);
        *(undefined8 *)((int)register0x00000020 + -0x3c8) = 0xb13371;
        iVar3 = func_0x00af7480(param_1,uVar7,uVar4);
        if ((extraout_BL == '\0') || (iVar3 == 0)) {
          uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xc0);
          uVar4 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 200);
          *(undefined8 *)((int)register0x00000020 + -0x2b8) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x2b0) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x3c8) = 0xb133e5;
          uVar7 = func_0x0040ab80(uVar7,uVar4);
          *(undefined **)((int)register0x00000020 + -0x2b8) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x2b0) = uVar7;
          *(undefined8 *)((int)register0x00000020 + -0x3c8) = 0xb1341d;
          auVar17 = func_0x004cc9c0(&UNK_00d18a33,0x3b,
                                    (undefined1 *)((int)register0x00000020 + -0x2b8),1,1);
          uVar7 = **(undefined8 **)((int)register0x00000020 + 8);
          *(undefined8 *)((int)register0x00000020 + -0x3c8) = 0xb1343c;
          func_0x00530e00(uVar7,auVar17._0_8_,auVar17._8_8_);
          return;
        }
        *(undefined8 *)((int)register0x00000020 + -0xd0) = *(undefined8 *)(iVar3 + 0x340);
        *(int *)((int)register0x00000020 + -0x2c0) = iVar3 + 0x348;
        *(undefined1 **)((int)register0x00000020 + -0x3d0) = unaff_RBP;
        *(undefined8 *)((int)register0x00000020 + -0x3c8) = 0xb133af;
        iVar3 = func_0x00465938();
        uVar7 = *(undefined8 *)((int)register0x00000020 + -0x3d0);
        iVar12 = 0;
        for (iVar8 = 0; iVar8 < 6; iVar8 = iVar8 + 1) {
          for (iVar2 = 0; iVar2 < 2; iVar2 = iVar2 + 1) {
            iVar15 = iVar8 * 0x20 + -0xd0;
            if ((*(int *)((int)register0x00000020 + iVar2 * 0x10 + iVar15) != 0) ||
               (*(int *)((int)register0x00000020 + iVar2 * 0x10 + 8 + iVar15) != 0)) {
              iVar12 = iVar12 + 1;
            }
          }
        }
        *(int *)((int)register0x00000020 + -0x2e0) = iVar3;
        if (iVar12 == 0) {
          *(undefined8 *)((int)register0x00000020 + -0x308) =
               *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xc0);
          *(undefined8 *)((int)register0x00000020 + -0x368) =
               *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 200);
          *(undefined8 *)((int)register0x00000020 + -0x278) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x270) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x268) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x260) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -600) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x250) = in_XMM15_Qb;
          uVar7 = *(undefined8 *)(iVar3 + 0x50);
          uVar4 = *(undefined8 *)(iVar3 + 0x58);
          *(undefined8 *)((int)register0x00000020 + -0x3c8) = 0xb13556;
          uVar7 = func_0x0040ab80(uVar7,uVar4);
          *(undefined **)((int)register0x00000020 + -0x278) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x270) = uVar7;
          uVar7 = **(undefined8 **)((int)register0x00000020 + 0x18);
          *(undefined8 *)((int)register0x00000020 + -0x3c8) = 0xb1357d;
          uVar7 = func_0x0040ab00(uVar7);
          *(undefined **)((int)register0x00000020 + -0x268) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x260) = uVar7;
          *(undefined8 *)((int)register0x00000020 + -0x3c8) = 0xb135a6;
          uVar7 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x308),
                                  *(undefined8 *)((int)register0x00000020 + -0x368));
          *(undefined **)((int)register0x00000020 + -600) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x250) = uVar7;
          *(undefined8 *)((int)register0x00000020 + -0x3c8) = 0xb135de;
          auVar17 = func_0x004cc9c0(&UNK_00d2576b,0x4b,
                                    (undefined1 *)((int)register0x00000020 + -0x278),3,3);
          uVar7 = **(undefined8 **)((int)register0x00000020 + 8);
          *(undefined8 *)((int)register0x00000020 + -0x3c8) = 0xb135fd;
          func_0x00530e00(uVar7,auVar17._0_8_,auVar17._8_8_);
          *(undefined8 *)((int)register0x00000020 + -0x3c8) = 0xb13633;
          func_0x00ae7be0(*(undefined8 *)((int)register0x00000020 + 8),
                          *(undefined8 *)((int)register0x00000020 + 0x10),
                          *(undefined8 *)((int)register0x00000020 + -0x2e0),&UNK_00cf8e6f,0x1e,
                          &UNK_00cdfc03,0x10);
          return;
        }
        *(undefined8 *)((int)register0x00000020 + -0x3c8) = 0xb13485;
        uVar4 = func_0x0044af40(&UNK_00c42360,0,0xc);
        *(undefined8 *)((int)register0x00000020 + -0x2c8) = uVar4;
        *(undefined8 *)((int)register0x00000020 + -0x2a8) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x2a0) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x298) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x290) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x288) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x280) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x3c8) = 0xb134c5;
        func_0x0040e000(&UNK_00c58940,0xc,(undefined1 *)((int)register0x00000020 + -0x2a8));
        iVar3 = *(int *)((int)register0x00000020 + -0x2e0);
        *(undefined8 *)((int)register0x00000020 + -0x198) = *(undefined8 *)(iVar3 + 0x340);
        *(undefined8 *)((int)register0x00000020 + -0x3d0) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x3c8) = 0xb134fb;
        uVar4 = func_0x00465938();
        uVar7 = *(undefined8 *)((int)register0x00000020 + -0x3d0);
        iVar8 = 0;
        for (iVar12 = 0; iVar12 < 6; iVar12 = iVar12 + 1) {
          for (iVar2 = 0; iVar2 < 2; iVar2 = iVar2 + 1) {
            iVar15 = iVar12 * 0x20 + -0x198;
            if ((*(int *)((int)register0x00000020 + iVar2 * 0x10 + iVar15) != 0) ||
               (*(int *)((int)register0x00000020 + iVar2 * 0x10 + 8 + iVar15) != 0)) {
              iVar8 = iVar8 + 1;
            }
          }
        }
        *(undefined8 *)((int)register0x00000020 + -0x2f0) = uVar4;
        *(int *)((int)register0x00000020 + -0x348) = iVar8;
        iVar12 = *(int *)((int)register0x00000020 + -0x2c8);
        uVar13 = 0;
        uVar14 = 0xc;
        for (iVar2 = 0; iVar2 < 6; iVar2 = iVar2 + 1) {
          *(int *)((int)register0x00000020 + -0x350) = iVar2;
          for (iVar15 = 0; iVar15 < 2; iVar15 = iVar15 + 1) {
            *(uint *)((int)register0x00000020 + -0x310) = uVar13;
            *(uint *)((int)register0x00000020 + -0x318) = uVar14;
            *(int *)((int)register0x00000020 + -0x2d0) = iVar12;
            *(int *)((int)register0x00000020 + -0x328) = iVar15;
            iVar1 = iVar3 + iVar2 * 0x20 + 0x340;
            puVar16 = (undefined8 *)(iVar1 + iVar15 * 0x10);
            *(undefined8 **)((int)register0x00000020 + -0x2d8) = puVar16;
            iVar1 = *(int *)(iVar1 + iVar15 * 0x10);
            *(int *)((int)register0x00000020 + -0x330) = iVar1;
            if (iVar1 == 0) {
              bVar11 = 0;
              uVar9 = 0;
            }
            else {
              *(undefined8 *)((int)register0x00000020 + -0x3c8) = 0xb13939;
              pbVar5 = (byte *)func_0x004111e0(&UNK_00c58940,uVar4);
              bVar11 = *pbVar5 ^ 1;
              uVar4 = *(undefined8 *)((int)register0x00000020 + -0x2f0);
              uVar9 = *(undefined8 *)((int)register0x00000020 + -0x330);
              iVar8 = *(int *)((int)register0x00000020 + -0x348);
              iVar12 = *(int *)((int)register0x00000020 + -0x2d0);
              uVar13 = *(uint *)((int)register0x00000020 + -0x310);
              uVar14 = *(uint *)((int)register0x00000020 + -0x318);
              iVar2 = *(int *)((int)register0x00000020 + -0x350);
              iVar15 = *(int *)((int)register0x00000020 + -0x328);
              puVar16 = *(undefined8 **)((int)register0x00000020 + -0x2d8);
              iVar3 = *(int *)((int)register0x00000020 + -0x2e0);
            }
            if (bVar11 != 0) {
              *(undefined8 *)((int)register0x00000020 + -0x3c8) = 0xb139a5;
              puVar6 = (undefined1 *)func_0x00411520(&UNK_00c58940,uVar4,uVar9);
              *puVar6 = 1;
              iVar3 = *(int *)((int)register0x00000020 + -0x310);
              uVar13 = iVar3 + 1;
              uVar14 = *(uint *)((int)register0x00000020 + -0x318);
              if (uVar14 < uVar13) {
                *(undefined8 *)((int)register0x00000020 + -0x3c8) = 0xb139e5;
                func_0x0044b020(&UNK_00c42360,*(undefined8 *)((int)register0x00000020 + -0x2d0));
                uVar13 = extraout_RBX + 1;
                iVar3 = *(int *)((int)register0x00000020 + -0x310);
                iVar12 = extraout_RAX;
                uVar14 = extraout_RCX;
              }
              else {
                iVar12 = *(int *)((int)register0x00000020 + -0x2d0);
              }
              *(undefined8 *)(iVar12 + iVar3 * 8) =
                   *(undefined8 *)((int)register0x00000020 + -0x330);
              iVar3 = *(int *)((int)register0x00000020 + -0x2e0);
              iVar8 = *(int *)((int)register0x00000020 + -0x348);
              iVar2 = *(int *)((int)register0x00000020 + -0x350);
              iVar15 = *(int *)((int)register0x00000020 + -0x328);
              puVar16 = *(undefined8 **)((int)register0x00000020 + -0x2d8);
              uVar4 = *(undefined8 *)((int)register0x00000020 + -0x2f0);
            }
            *puVar16 = in_XMM15_Qa;
            puVar16[1] = in_XMM15_Qb;
          }
        }
        *(int *)((int)register0x00000020 + -0x2e8) = iVar12;
        *(uint *)((int)register0x00000020 + -0x338) = uVar14;
        *(uint *)((int)register0x00000020 + -0x340) = uVar13;
        *(undefined8 *)((int)register0x00000020 + -0x3d0) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x3c8) = 0xb136cf;
        func_0x0046562b(uVar4,iVar8,iVar2,(undefined1 *)((int)register0x00000020 + -0x218));
        uVar7 = *(undefined8 *)(iVar3 + 0x50);
        uVar4 = *(undefined8 *)(iVar3 + 0x58);
        *(undefined8 *)((int)register0x00000020 + -0x3c8) = 0xb136e5;
        uVar7 = func_0x0040ab80(uVar7,uVar4);
        *(undefined **)((int)register0x00000020 + -0x1f8) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x1f0) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x3c8) = 0xb13706;
        uVar7 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x348));
        *(undefined **)((int)register0x00000020 + -0x1e8) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x1e0) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x3c8) = 0xb1372a;
        uVar7 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x340));
        *(undefined **)((int)register0x00000020 + -0x1d8) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x1d0) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x3c8) = 0xb1375e;
        uVar7 = func_0x0040ac20(*(undefined8 *)((int)register0x00000020 + -0x2e8),
                                *(undefined8 *)((int)register0x00000020 + -0x340),
                                *(undefined8 *)((int)register0x00000020 + -0x338));
        *(undefined **)((int)register0x00000020 + -0x1c8) = &UNK_00c3d4c0;
        *(undefined8 *)((int)register0x00000020 + -0x1c0) = uVar7;
        uVar7 = **(undefined8 **)((int)register0x00000020 + 0x18);
        *(undefined8 *)((int)register0x00000020 + -0x3c8) = 0xb13785;
        uVar7 = func_0x0040ab00(uVar7);
        *(undefined **)((int)register0x00000020 + -0x1b8) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x1b0) = uVar7;
        uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x18) + 0x48);
        uVar4 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x18) + 0x40);
        *(undefined8 *)((int)register0x00000020 + -0x3c8) = 0xb137b1;
        uVar7 = func_0x0040ab80(uVar4,uVar7);
        *(undefined **)((int)register0x00000020 + -0x1a8) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x1a0) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x3c8) = 0xb137e9;
        auVar17 = func_0x004cc9c0(&UNK_00d310b4,0x57,
                                  (undefined1 *)((int)register0x00000020 + -0x1f8),6,6);
        uVar7 = **(undefined8 **)((int)register0x00000020 + 8);
        *(undefined8 *)((int)register0x00000020 + -0x3c8) = 0xb13808;
        func_0x00530e00(uVar7,auVar17._0_8_,auVar17._8_8_);
        *(undefined8 *)((int)register0x00000020 + -0x2b8) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x2b0) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x3c8) = 0xb1381b;
        uVar7 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x348));
        *(undefined **)((int)register0x00000020 + -0x2b8) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x2b0) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x3c8) = 0xb13853;
        auVar17 = func_0x004cc9c0(&UNK_00cef7a4,0x18,
                                  (undefined1 *)((int)register0x00000020 + -0x2b8),1,1);
        *(undefined1 (*) [16])((int)register0x00000020 + -0x3c0) = auVar17;
        *(undefined8 *)((int)register0x00000020 + -0x3c8) = 0xb1389e;
        func_0x00b13d00(*(undefined8 *)((int)register0x00000020 + 8),
                        *(undefined8 *)((int)register0x00000020 + 0x10),
                        *(undefined8 *)((int)register0x00000020 + -0x2e0),
                        *(undefined8 *)((int)register0x00000020 + -0x2e8),
                        *(undefined8 *)((int)register0x00000020 + -0x340),
                        *(undefined8 *)((int)register0x00000020 + -0x338),
                        *(undefined8 *)((int)register0x00000020 + 0x18),
                        *(undefined4 *)((int)register0x00000020 + -0x36c));
        return;
      }
      *(undefined8 *)((int)register0x00000020 + 0x28) = param_5;
      *(int *)((int)register0x00000020 + 0x30) = param_6;
      if (0x18 < param_6) {
        param_6 = 0x18;
      }
      *(int *)((int)register0x00000020 + -800) = param_6;
      *(int *)((int)register0x00000020 + -0x310) = param_6 << 1;
      *(undefined8 *)((int)register0x00000020 + -0x3c8) = 0xb13335;
      iVar2 = func_0x0044af40(&UNK_00c42ea0,param_6 << 1);
      iVar3 = *(int *)((int)register0x00000020 + -800);
      uVar13 = *(uint *)((int)register0x00000020 + -0x310);
      iVar8 = *(int *)((int)register0x00000020 + 0x28);
      iVar12 = 0;
      uVar14 = 0;
      while( true ) {
        if (iVar3 <= iVar12) {
          *(undefined8 *)((int)register0x00000020 + -0x3c8) = 0xb13b17;
          auVar17 = func_0x0044ee40(0,iVar2,uVar13);
          *(int *)((int)register0x00000020 + -0x2f8) = auVar17._0_8_;
          *(int *)((int)register0x00000020 + -0x358) = auVar17._8_8_;
          iVar3 = *(int *)((int)register0x00000020 + 0x10);
          if (iVar3 == 0) {
            uVar7 = 5;
            puVar10 = &UNK_00cd1a13;
          }
          else {
            puVar10 = *(undefined **)(iVar3 + 0xc0);
            uVar7 = *(undefined8 *)(iVar3 + 200);
          }
          *(undefined8 *)((int)register0x00000020 + -0x360) = uVar7;
          *(undefined **)((int)register0x00000020 + -0x300) = puVar10;
          *(undefined1 **)((int)register0x00000020 + -0x3d0) = unaff_RBP;
          *(undefined8 *)((int)register0x00000020 + -0x3c8) = 0xb13b76;
          func_0x00465630();
          *(undefined8 *)((int)register0x00000020 + -0x3c8) = 0xb13b87;
          uVar7 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + 0x30));
          *(undefined **)((int)register0x00000020 + -0x248) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x240) = uVar7;
          *(undefined **)((int)register0x00000020 + -0x238) = &UNK_00c42360;
          *(undefined **)((int)register0x00000020 + -0x230) = &UNK_0100fc38;
          *(undefined8 *)((int)register0x00000020 + -0x3c8) = 0xb13bc7;
          uVar7 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x2f8),
                                  *(undefined8 *)((int)register0x00000020 + -0x358));
          *(undefined **)((int)register0x00000020 + -0x228) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x220) = uVar7;
          uVar7 = **(undefined8 **)((int)register0x00000020 + 0x18);
          *(undefined8 *)((int)register0x00000020 + -0x3c8) = 0xb13bee;
          uVar7 = func_0x0040ab00(uVar7);
          *(undefined **)((int)register0x00000020 + -0x218) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x210) = uVar7;
          *(undefined8 *)((int)register0x00000020 + -0x3c8) = 0xb13c17;
          uVar7 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x300),
                                  *(undefined8 *)((int)register0x00000020 + -0x360));
          *(undefined **)((int)register0x00000020 + -0x208) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x200) = uVar7;
          *(undefined8 *)((int)register0x00000020 + -0x3c8) = 0xb13c4f;
          auVar17 = func_0x004cc9c0(&UNK_00d38599,0x60,
                                    (undefined1 *)((int)register0x00000020 + -0x248),5,5);
          uVar7 = **(undefined8 **)((int)register0x00000020 + 8);
          *(undefined8 *)((int)register0x00000020 + -0x3c8) = 0xb13c6e;
          func_0x00530e00(uVar7,auVar17._0_8_,auVar17._8_8_);
          return;
        }
        bVar11 = *(byte *)(iVar8 + iVar12);
        if (uVar13 <= uVar14) goto LAB_00b13c89;
        *(undefined *)(iVar2 + uVar14) = (&UNK_00cde343)[bVar11 >> 4];
        if (uVar13 <= uVar14 + 1) break;
        *(undefined *)(uVar14 + 1 + iVar2) = (&UNK_00cde343)[bVar11 & 0xf];
        iVar12 = iVar12 + 1;
        uVar14 = uVar14 + 2;
      }
      *(undefined8 *)((int)register0x00000020 + -0x3c8) = 0xb13c89;
      func_0x00465340(uVar14 + 1,iVar12,uVar13);
      iVar12 = extraout_RBX_00;
      uVar14 = extraout_RDI;
LAB_00b13c89:
      *(undefined8 *)((int)register0x00000020 + -0x3c8) = 0xb13c94;
      func_0x00465340(uVar14,iVar12,uVar13);
      register0x00000020 = (BADSPACEBASE *)((int)register0x00000020 + -0x3c0);
      param_1 = extraout_RAX_00;
      param_3 = extraout_RCX_00;
      param_2 = extraout_RBX_01;
      param_5 = extraout_RSI;
      param_6 = extraout_R8;
      param_7 = extraout_R9;
      param_4 = extraout_EDI;
    }
    *(undefined8 *)((int)register0x00000020 + 8) = param_1;
    *(int *)((int)register0x00000020 + 0x10) = param_2;
    *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
    *(undefined4 *)((int)register0x00000020 + 0x20) = param_4;
    *(undefined8 *)((int)register0x00000020 + 0x28) = param_5;
    *(int *)((int)register0x00000020 + 0x30) = param_6;
    *(undefined8 *)((int)register0x00000020 + 0x38) = param_7;
    *(undefined8 *)((int)register0x00000020 + -8) = 0xb13cbc;
    func_0x00462c60();
    param_1 = *(undefined8 *)((int)register0x00000020 + 8);
    param_2 = *(int *)((int)register0x00000020 + 0x10);
    param_3 = *(undefined8 *)((int)register0x00000020 + 0x18);
    param_4 = *(undefined4 *)((int)register0x00000020 + 0x20);
    param_5 = *(undefined8 *)((int)register0x00000020 + 0x28);
    param_6 = *(int *)((int)register0x00000020 + 0x30);
    param_7 = *(undefined8 *)((int)register0x00000020 + 0x38);
  } while( true );
}

