
void func_b12980(undefined8 param_1,int param_2,undefined8 param_3,undefined4 param_4,int param_5,
                int param_6,undefined8 param_7)

{
  undefined8 *puVar1;
  byte bVar2;
  undefined8 uVar3;
  uint uVar4;
  undefined1 uVar5;
  int iVar6;
  int iVar7;
  int extraout_RAX;
  undefined8 uVar8;
  undefined8 extraout_RAX_00;
  undefined8 extraout_RCX;
  int iVar9;
  int extraout_RCX_00;
  undefined *puVar10;
  undefined8 extraout_RCX_01;
  uint uVar11;
  char extraout_BL;
  undefined8 extraout_RBX;
  int extraout_RBX_00;
  int iVar12;
  int extraout_RBX_01;
  int extraout_RBX_02;
  undefined1 *unaff_RBP;
  undefined8 extraout_RSI;
  int extraout_RSI_00;
  int extraout_RSI_01;
  undefined4 extraout_EDI;
  undefined8 extraout_RDI;
  uint extraout_RDI_00;
  uint uVar13;
  uint extraout_RDI_01;
  undefined8 extraout_R8;
  int extraout_R8_00;
  undefined1 extraout_R9B;
  undefined8 extraout_R9;
  undefined8 extraout_R9_00;
  int unaff_R14;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar14 [16];
  
  do {
    if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -0x238)) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(int *)((int)register0x00000020 + 0x28) = param_5;
      *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
      *(int *)((int)register0x00000020 + 0x10) = param_2;
      *(undefined8 *)((int)register0x00000020 + 8) = param_1;
      if (param_6 == 6) {
        *(undefined4 *)((int)register0x00000020 + -0x264) = param_4;
        *(uint *)((int)register0x00000020 + -0x228) = (uint)*(byte *)(param_5 + 4);
        *(uint *)((int)register0x00000020 + -0x230) = (uint)*(byte *)(param_5 + 5);
        uVar8 = *(undefined8 *)(param_2 + 0xc0);
        uVar3 = *(undefined8 *)(param_2 + 200);
        *(undefined8 *)((int)register0x00000020 + -0x2c0) = 0xb12a65;
        iVar7 = func_0x00af7480(param_1,uVar8,uVar3);
        if ((extraout_BL == '\0') || (iVar7 == 0)) {
          uVar8 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xc0);
          uVar3 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 200);
          *(undefined8 *)((int)register0x00000020 + -0x200) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x1f8) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x2c0) = 0xb12d65;
          uVar8 = func_0x0040ab80(uVar8,uVar3);
          *(undefined **)((int)register0x00000020 + -0x200) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x1f8) = uVar8;
          *(undefined8 *)((int)register0x00000020 + -0x2c0) = 0xb12d9d;
          auVar14 = func_0x004cc9c0(&UNK_00d18a6e,0x3b,
                                    (undefined1 *)((int)register0x00000020 + -0x200),1,1);
          uVar8 = **(undefined8 **)((int)register0x00000020 + 8);
          *(undefined8 *)((int)register0x00000020 + -0x2c0) = 0xb12dbc;
          func_0x00530e00(uVar8,auVar14._0_8_,auVar14._8_8_);
          return;
        }
        *(int *)((int)register0x00000020 + -0x208) = iVar7;
        *(undefined8 *)((int)register0x00000020 + -0x2c0) = 0xb12a9d;
        uVar5 = func_0x00b12260(iVar7 + 0x340,*(undefined8 *)((int)register0x00000020 + -0x228),
                                *(undefined8 *)((int)register0x00000020 + -0x230));
        *(undefined1 *)((int)register0x00000020 + -0x198) = uVar5;
        *(undefined8 *)((int)register0x00000020 + -400) = extraout_RBX;
        *(undefined8 *)((int)register0x00000020 + -0x188) = extraout_RCX;
        *(undefined8 *)((int)register0x00000020 + -0x180) = extraout_RDI;
        *(undefined8 *)((int)register0x00000020 + -0x178) = extraout_RSI;
        *(undefined8 *)((int)register0x00000020 + -0x170) = extraout_R8;
        *(undefined8 *)((int)register0x00000020 + -0x168) = extraout_R9;
        uVar11 = *(uint *)((int)register0x00000020 + -0x198);
        *(uint *)((int)register0x00000020 + -0x1d0) = uVar11;
        *(undefined8 *)((int)register0x00000020 + -0x1c8) =
             *(undefined8 *)((int)register0x00000020 + -400);
        *(undefined8 *)((int)register0x00000020 + -0x1c0) =
             *(undefined8 *)((int)register0x00000020 + -0x188);
        *(undefined8 *)((int)register0x00000020 + -0x1b8) =
             *(undefined8 *)((int)register0x00000020 + -0x180);
        *(undefined8 *)((int)register0x00000020 + -0x1b0) =
             *(undefined8 *)((int)register0x00000020 + -0x178);
        *(undefined4 *)((int)register0x00000020 + -0x1a8) =
             *(undefined4 *)((int)register0x00000020 + -0x170);
        *(undefined4 *)((int)register0x00000020 + -0x1a4) =
             *(undefined4 *)((int)register0x00000020 + -0x16c);
        *(undefined4 *)((int)register0x00000020 + -0x1a0) =
             *(undefined4 *)((int)register0x00000020 + -0x168);
        *(undefined4 *)((int)register0x00000020 + -0x19c) =
             *(undefined4 *)((int)register0x00000020 + -0x164);
        if (*(char *)((int)register0x00000020 + -0x1d0) == '\0') {
          *(undefined8 *)((int)register0x00000020 + -0x220) =
               *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xc0);
          *(undefined8 *)((int)register0x00000020 + -0x260) =
               *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 200);
          *(undefined8 *)((int)register0x00000020 + -0x160) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x158) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x150) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x148) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x140) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x138) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x130) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x128) = in_XMM15_Qb;
          uVar8 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x208) + 0x50);
          uVar3 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x208) + 0x58);
          *(undefined8 *)((int)register0x00000020 + -0x2c0) = 0xb12c18;
          uVar8 = func_0x0040ab80(uVar8,uVar3);
          *(undefined **)((int)register0x00000020 + -0x160) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x158) = uVar8;
          *(undefined8 *)((int)register0x00000020 + -0x2c0) = 0xb12c45;
          uVar8 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x1b8),
                                  *(undefined8 *)((int)register0x00000020 + -0x1b0));
          *(undefined **)((int)register0x00000020 + -0x150) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x148) = uVar8;
          uVar8 = **(undefined8 **)((int)register0x00000020 + 0x18);
          *(undefined8 *)((int)register0x00000020 + -0x2c0) = 0xb12c6c;
          uVar8 = func_0x0040ab00(uVar8);
          *(undefined **)((int)register0x00000020 + -0x140) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x138) = uVar8;
          *(undefined8 *)((int)register0x00000020 + -0x2c0) = 0xb12c95;
          uVar8 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x220),
                                  *(undefined8 *)((int)register0x00000020 + -0x260));
          *(undefined **)((int)register0x00000020 + -0x130) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x128) = uVar8;
          *(undefined8 *)((int)register0x00000020 + -0x2c0) = 0xb12ccd;
          auVar14 = func_0x004cc9c0(&UNK_00d14568,0x36,
                                    (undefined1 *)((int)register0x00000020 + -0x160),4,4);
          uVar8 = **(undefined8 **)((int)register0x00000020 + 8);
          *(undefined8 *)((int)register0x00000020 + -0x2c0) = 0xb12cec;
          func_0x00530e00(uVar8,auVar14._0_8_,auVar14._8_8_);
          if (*(int *)((int)register0x00000020 + -0x1a0) != 0) {
            *(undefined8 *)((int)register0x00000020 + -0x2c0) = 0xb12d2f;
            func_0x00ae7be0(*(undefined8 *)((int)register0x00000020 + 8),
                            *(undefined8 *)((int)register0x00000020 + 0x10),
                            *(undefined8 *)((int)register0x00000020 + -0x208),
                            *(undefined8 *)((int)register0x00000020 + -0x1a8),
                            *(int *)((int)register0x00000020 + -0x1a0),&UNK_00cdfbf3,0x10);
          }
          return;
        }
        uVar13 = *(uint *)((int)register0x00000020 + -0x228);
        auVar14._8_8_ = extraout_RBX;
        auVar14._0_8_ = uVar13;
        if (uVar13 < 6) {
          uVar11 = *(uint *)((int)register0x00000020 + -0x208);
          uVar4 = *(uint *)((int)register0x00000020 + -0x230);
          if (uVar4 < 2) {
            puVar1 = (undefined8 *)(uVar11 + uVar13 * 0x20 + 0x340 + uVar4 * 0x10);
            *puVar1 = in_XMM15_Qa;
            puVar1[1] = in_XMM15_Qb;
            *(undefined8 *)((int)register0x00000020 + -0xd0) = *(undefined8 *)(uVar11 + 0x340);
            *(undefined1 **)((int)register0x00000020 + -0x2c8) = unaff_RBP;
            *(undefined8 *)((int)register0x00000020 + -0x2c0) = 0xb12baf;
            func_0x00465938();
            iVar9 = 0;
            for (iVar7 = 0; iVar7 < 6; iVar7 = iVar7 + 1) {
              for (iVar6 = 0; iVar6 < 2; iVar6 = iVar6 + 1) {
                if ((*(int *)((int)register0x00000020 + iVar6 * 0x10 + iVar7 * 0x20 + -0xd0) != 0)
                   || (*(int *)((int)register0x00000020 + iVar6 * 0x10 + iVar7 * 0x20 + -200) != 0))
                {
                  iVar9 = iVar9 + 1;
                }
              }
            }
            *(int *)((int)register0x00000020 + -0x248) = iVar9;
            *(undefined8 *)((int)register0x00000020 + -0x2c8) =
                 *(undefined8 *)((int)register0x00000020 + -0x2c8);
            *(undefined8 *)((int)register0x00000020 + -0x2c0) = 0xb12e0f;
            func_0x00465630();
            uVar8 = *(undefined8 *)(uVar11 + 0x50);
            uVar3 = *(undefined8 *)(uVar11 + 0x58);
            *(undefined8 *)((int)register0x00000020 + -0x2c0) = 0xb12e25;
            uVar8 = func_0x0040ab80(uVar8,uVar3);
            *(undefined **)((int)register0x00000020 + -0x120) = &UNK_00c42c20;
            *(undefined8 *)((int)register0x00000020 + -0x118) = uVar8;
            *(undefined8 *)((int)register0x00000020 + -0x2c0) = 0xb12e51;
            uVar8 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x1b8),
                                    *(undefined8 *)((int)register0x00000020 + -0x1b0));
            *(undefined **)((int)register0x00000020 + -0x110) = &UNK_00c42c20;
            *(undefined8 *)((int)register0x00000020 + -0x108) = uVar8;
            *(undefined8 *)((int)register0x00000020 + -0x2c0) = 0xb12e72;
            uVar8 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x248));
            *(undefined **)((int)register0x00000020 + -0x100) = &UNK_00c42360;
            *(undefined8 *)((int)register0x00000020 + -0xf8) = uVar8;
            uVar8 = **(undefined8 **)((int)register0x00000020 + 0x18);
            *(undefined8 *)((int)register0x00000020 + -0x2c0) = 0xb12e99;
            uVar8 = func_0x0040ab00(uVar8);
            *(undefined **)((int)register0x00000020 + -0xf0) = &UNK_00c42360;
            *(undefined8 *)((int)register0x00000020 + -0xe8) = uVar8;
            uVar8 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x18) + 0x40);
            uVar3 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x18) + 0x48);
            *(undefined8 *)((int)register0x00000020 + -0x2c0) = 0xb12ec5;
            uVar8 = func_0x0040ab80(uVar8,uVar3);
            *(undefined **)((int)register0x00000020 + -0xe0) = &UNK_00c42c20;
            *(undefined8 *)((int)register0x00000020 + -0xd8) = uVar8;
            *(undefined8 *)((int)register0x00000020 + -0x2c0) = 0xb12efd;
            auVar14 = func_0x004cc9c0(&UNK_00d1f54f,0x44,
                                      (undefined1 *)((int)register0x00000020 + -0x120),5,5);
            uVar8 = **(undefined8 **)((int)register0x00000020 + 8);
            *(undefined8 *)((int)register0x00000020 + -0x2c0) = 0xb12f1c;
            func_0x00530e00(uVar8,auVar14._0_8_,auVar14._8_8_);
            *(undefined8 *)((int)register0x00000020 + -0x1f0) = in_XMM15_Qa;
            *(undefined8 *)((int)register0x00000020 + -0x1e8) = in_XMM15_Qb;
            *(undefined8 *)((int)register0x00000020 + -0x1e0) = in_XMM15_Qa;
            *(undefined8 *)((int)register0x00000020 + -0x1d8) = in_XMM15_Qb;
            *(undefined8 *)((int)register0x00000020 + -0x2c0) = 0xb12f3b;
            uVar8 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x1c8));
            *(undefined **)((int)register0x00000020 + -0x1f0) = &UNK_00c42360;
            *(undefined8 *)((int)register0x00000020 + -0x1e8) = uVar8;
            *(undefined8 *)((int)register0x00000020 + -0x2c0) = 0xb12f5f;
            uVar8 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x1c0));
            *(undefined **)((int)register0x00000020 + -0x1e0) = &UNK_00c42360;
            *(undefined8 *)((int)register0x00000020 + -0x1d8) = uVar8;
            *(undefined8 *)((int)register0x00000020 + -0x2c0) = 0xb12f97;
            auVar14 = func_0x004cc9c0(&UNK_00cefdbc,0x18,
                                      (undefined1 *)((int)register0x00000020 + -0x1f0),2,2);
            *(undefined8 *)((int)register0x00000020 + -0x238) = 0;
            *(undefined8 *)((int)register0x00000020 + -0x238) =
                 *(undefined8 *)((int)register0x00000020 + -0x1c8);
            *(undefined1 (*) [16])((int)register0x00000020 + -0x2b8) = auVar14;
            *(undefined8 *)((int)register0x00000020 + -0x2c0) = 0xb12ff6;
            func_0x00b13d00(*(undefined8 *)((int)register0x00000020 + 8),
                            *(undefined8 *)((int)register0x00000020 + 0x10),
                            *(undefined8 *)((int)register0x00000020 + -0x208),
                            (undefined1 *)((int)register0x00000020 + -0x238),1,1,
                            *(undefined8 *)((int)register0x00000020 + 0x18),
                            *(undefined4 *)((int)register0x00000020 + -0x264));
            return;
          }
          *(undefined8 *)((int)register0x00000020 + -0x2c0) = 0xb13054;
          auVar14 = func_0x00465340(uVar4,extraout_RBX,2);
        }
        *(undefined8 *)((int)register0x00000020 + -0x2c0) = 0xb1305e;
        func_0x00465340(auVar14._0_8_,auVar14._8_8_,6);
        iVar6 = extraout_RAX;
        iVar7 = extraout_RCX_00;
        iVar12 = extraout_RBX_00;
        iVar9 = extraout_RSI_00;
        uVar13 = extraout_RDI_00;
        uVar5 = extraout_R9B;
        goto LAB_00b1305e;
      }
      *(int *)((int)register0x00000020 + 0x28) = param_5;
      *(int *)((int)register0x00000020 + 0x30) = param_6;
      if (0x18 < param_6) {
        param_6 = 0x18;
      }
      *(int *)((int)register0x00000020 + -0x240) = param_6;
      *(int *)((int)register0x00000020 + -0x228) = param_6 << 1;
      *(undefined8 *)((int)register0x00000020 + -0x2c0) = 0xb12a12;
      iVar6 = func_0x0044af40(&UNK_00c42ea0,param_6 << 1);
      iVar7 = *(int *)((int)register0x00000020 + -0x240);
      uVar11 = *(uint *)((int)register0x00000020 + -0x228);
      iVar9 = *(int *)((int)register0x00000020 + 0x28);
      iVar12 = 0;
      uVar13 = 0;
      while( true ) {
        if (iVar7 <= iVar12) {
          *(undefined8 *)((int)register0x00000020 + -0x2c0) = 0xb130bc;
          auVar14 = func_0x0044ee40(0,iVar6,uVar11);
          *(int *)((int)register0x00000020 + -0x210) = auVar14._0_8_;
          *(int *)((int)register0x00000020 + -0x250) = auVar14._8_8_;
          iVar7 = *(int *)((int)register0x00000020 + 0x10);
          if (iVar7 == 0) {
            uVar8 = 5;
            puVar10 = &UNK_00cd1a13;
          }
          else {
            puVar10 = *(undefined **)(iVar7 + 0xc0);
            uVar8 = *(undefined8 *)(iVar7 + 200);
          }
          *(undefined8 *)((int)register0x00000020 + -600) = uVar8;
          *(undefined **)((int)register0x00000020 + -0x218) = puVar10;
          *(undefined1 **)((int)register0x00000020 + -0x2c8) = unaff_RBP;
          *(undefined8 *)((int)register0x00000020 + -0x2c0) = 0xb1311a;
          func_0x00465630();
          *(undefined8 *)((int)register0x00000020 + -0x2c0) = 0xb1312b;
          uVar8 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + 0x30));
          *(undefined **)((int)register0x00000020 + -0x120) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x118) = uVar8;
          *(undefined **)((int)register0x00000020 + -0x110) = &UNK_00c42360;
          *(undefined **)((int)register0x00000020 + -0x108) = &UNK_0100fe00;
          *(undefined8 *)((int)register0x00000020 + -0x2c0) = 0xb1316b;
          uVar8 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x210),
                                  *(undefined8 *)((int)register0x00000020 + -0x250));
          *(undefined **)((int)register0x00000020 + -0x100) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0xf8) = uVar8;
          uVar8 = **(undefined8 **)((int)register0x00000020 + 0x18);
          *(undefined8 *)((int)register0x00000020 + -0x2c0) = 0xb13192;
          uVar8 = func_0x0040ab00(uVar8);
          *(undefined **)((int)register0x00000020 + -0xf0) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0xe8) = uVar8;
          *(undefined8 *)((int)register0x00000020 + -0x2c0) = 0xb131bb;
          uVar8 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x218),
                                  *(undefined8 *)((int)register0x00000020 + -600));
          *(undefined **)((int)register0x00000020 + -0xe0) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0xd8) = uVar8;
          *(undefined8 *)((int)register0x00000020 + -0x2c0) = 0xb131f3;
          auVar14 = func_0x004cc9c0(&UNK_00d385f9,0x60,
                                    (undefined1 *)((int)register0x00000020 + -0x120),5,5);
          uVar8 = **(undefined8 **)((int)register0x00000020 + 8);
          *(undefined8 *)((int)register0x00000020 + -0x2c0) = 0xb13212;
          func_0x00530e00(uVar8,auVar14._0_8_,auVar14._8_8_);
          return;
        }
        bVar2 = *(byte *)(iVar9 + iVar12);
        if (uVar11 <= uVar13) goto LAB_00b1322d;
        *(undefined *)(iVar6 + uVar13) = (&UNK_00cde343)[bVar2 >> 4];
        uVar5 = (&UNK_00cde343)[bVar2 & 0xf];
        if (uVar11 <= uVar13 + 1) break;
LAB_00b1305e:
        *(undefined1 *)(uVar13 + 1 + iVar6) = uVar5;
        iVar12 = iVar12 + 1;
        uVar13 = uVar13 + 2;
      }
      *(undefined8 *)((int)register0x00000020 + -0x2c0) = 0xb1322d;
      func_0x00465340(uVar13 + 1,iVar12,uVar11);
      iVar12 = extraout_RBX_01;
      uVar13 = extraout_RDI_01;
LAB_00b1322d:
      *(undefined8 *)((int)register0x00000020 + -0x2c0) = 0xb13238;
      func_0x00465340(uVar13,iVar12,uVar11);
      register0x00000020 = (BADSPACEBASE *)((int)register0x00000020 + -0x2b8);
      param_1 = extraout_RAX_00;
      param_3 = extraout_RCX_01;
      param_2 = extraout_RBX_02;
      param_5 = extraout_RSI_01;
      param_6 = extraout_R8_00;
      param_7 = extraout_R9_00;
      param_4 = extraout_EDI;
    }
    *(undefined8 *)((int)register0x00000020 + 8) = param_1;
    *(int *)((int)register0x00000020 + 0x10) = param_2;
    *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
    *(undefined4 *)((int)register0x00000020 + 0x20) = param_4;
    *(int *)((int)register0x00000020 + 0x28) = param_5;
    *(int *)((int)register0x00000020 + 0x30) = param_6;
    *(undefined8 *)((int)register0x00000020 + 0x38) = param_7;
    *(undefined8 *)((int)register0x00000020 + -8) = 0xb13265;
    func_0x00462c60();
    param_1 = *(undefined8 *)((int)register0x00000020 + 8);
    param_2 = *(int *)((int)register0x00000020 + 0x10);
    param_3 = *(undefined8 *)((int)register0x00000020 + 0x18);
    param_4 = *(undefined4 *)((int)register0x00000020 + 0x20);
    param_5 = *(int *)((int)register0x00000020 + 0x28);
    param_6 = *(int *)((int)register0x00000020 + 0x30);
    param_7 = *(undefined8 *)((int)register0x00000020 + 0x38);
  } while( true );
}

