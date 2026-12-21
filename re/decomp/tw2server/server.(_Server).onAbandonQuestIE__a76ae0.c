
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_a76ae0(undefined8 param_1,int param_2,ushort *param_3,int param_4,undefined8 param_5)

{
  uint uVar1;
  undefined8 uVar2;
  uint uVar3;
  undefined8 uVar4;
  char cVar5;
  int iVar6;
  undefined8 uVar7;
  undefined8 extraout_RAX;
  undefined8 extraout_RCX;
  int iVar8;
  uint extraout_RCX_00;
  ushort *extraout_RCX_01;
  char extraout_BL;
  undefined8 extraout_RBX;
  int extraout_RBX_00;
  undefined1 *unaff_RBP;
  undefined8 extraout_RSI;
  uint uVar9;
  uint extraout_RSI_00;
  undefined8 extraout_RSI_01;
  undefined8 extraout_RDI;
  int extraout_RDI_00;
  uint uVar10;
  int iVar11;
  int unaff_R14;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar12 [16];
  
  do {
    if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -0x178)) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(ushort **)((int)register0x00000020 + 0x18) = param_3;
      if (param_2 == 0) {
        return;
      }
      *(undefined8 *)((int)register0x00000020 + 8) = param_1;
      if (param_4 < 2) {
        *(int *)((int)register0x00000020 + 0x20) = param_4;
        *(undefined8 *)((int)register0x00000020 + -0xf8) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0xf0) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0xe8) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0xe0) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0xd8) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0xd0) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -200) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0xc0) = in_XMM15_Qb;
        uVar7 = *(undefined8 *)(param_2 + 0xc0);
        uVar2 = *(undefined8 *)(param_2 + 200);
        *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa76f57;
        uVar7 = func_0x0040ab80(uVar7,uVar2);
        *(undefined **)((int)register0x00000020 + -0xf8) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0xf0) = uVar7;
        *(undefined **)((int)register0x00000020 + -0xe8) = &UNK_00c42360;
        *(undefined **)((int)register0x00000020 + -0xe0) = &UNK_0100fff0;
        *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa76f99;
        uVar7 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + 0x20));
        *(undefined **)((int)register0x00000020 + -0xd8) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0xd0) = uVar7;
        *(undefined **)((int)register0x00000020 + -200) = &UNK_00c42360;
        *(undefined **)((int)register0x00000020 + -0xc0) = &UNK_0100fbe0;
        *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa76fe8;
        auVar12 = func_0x004cc9c0(&UNK_00d4fc28,0x90,(undefined1 *)((int)register0x00000020 + -0xf8)
                                  ,4,4);
        uVar7 = **(undefined8 **)((int)register0x00000020 + 8);
        *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa77007;
        func_0x00530e00(uVar7,auVar12._0_8_,auVar12._8_8_);
        return;
      }
      *(int *)((int)register0x00000020 + 0x10) = param_2;
      *(uint *)((int)register0x00000020 + -0x188) = (uint)*param_3;
      *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa76b45;
      auVar12 = func_0x0081b060();
      *(int *)((int)register0x00000020 + -0x178) = auVar12._0_8_;
      *(int *)((int)register0x00000020 + -0x1b0) = auVar12._8_8_;
      uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xc0);
      uVar2 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 200);
      *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa76b7b;
      iVar6 = func_0x00af7480(*(undefined8 *)((int)register0x00000020 + 8),uVar7,uVar2);
      if ((extraout_BL == '\0') || (iVar6 == 0)) {
        *(undefined8 *)((int)register0x00000020 + -0x148) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x140) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x138) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x130) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa76e88;
        uVar7 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x188));
        *(undefined **)((int)register0x00000020 + -0x148) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x140) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa76eb1;
        uVar7 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x178),
                                *(undefined8 *)((int)register0x00000020 + -0x1b0));
        *(undefined **)((int)register0x00000020 + -0x138) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x130) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa76ee9;
        auVar12 = func_0x004cc9c0(&UNK_00d22d55,0x48,
                                  (undefined1 *)((int)register0x00000020 + -0x148),2,2);
        uVar7 = **(undefined8 **)((int)register0x00000020 + 8);
        *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa76f08;
        func_0x00530e00(uVar7,auVar12._0_8_,auVar12._8_8_);
        return;
      }
      *(int *)((int)register0x00000020 + -0x168) = iVar6;
      uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xc0);
      uVar2 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 200);
      *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa76bc5;
      cVar5 = func_0x00a764e0(*(undefined8 *)((int)register0x00000020 + 8),iVar6,uVar7,uVar2,
                              *(undefined8 *)((int)register0x00000020 + -0x188));
      if (cVar5 == '\0') {
        *(undefined8 *)((int)register0x00000020 + -0x1a8) = extraout_RSI;
        *(undefined8 *)((int)register0x00000020 + -0x170) = extraout_RDI;
        *(undefined8 *)((int)register0x00000020 + -0x1b8) = extraout_RCX;
        *(undefined8 *)((int)register0x00000020 + -0x180) = extraout_RBX;
        *(undefined1 **)((int)register0x00000020 + -0x208) = unaff_RBP;
        *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa76c2f;
        func_0x00465630();
        uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x168) + 0x50);
        uVar2 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x168) + 0x58);
        *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa76c48;
        uVar7 = func_0x0040ab80(uVar7,uVar2);
        *(undefined **)((int)register0x00000020 + -0xb8) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0xb0) = uVar7;
        uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x168) + 0x18);
        *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa76c70;
        uVar7 = func_0x0040ab00(uVar7);
        *(undefined **)((int)register0x00000020 + -0xa8) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0xa0) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa76c91;
        uVar7 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x188));
        *(undefined **)((int)register0x00000020 + -0x98) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x90) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa76cba;
        uVar7 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x178),
                                *(undefined8 *)((int)register0x00000020 + -0x1b0));
        *(undefined **)((int)register0x00000020 + -0x88) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x80) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa76ce5;
        uVar7 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x180),
                                *(undefined8 *)((int)register0x00000020 + -0x1b8));
        *(undefined **)((int)register0x00000020 + -0x78) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x70) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa76d1d;
        auVar12 = func_0x004cc9c0(&UNK_00d2d61d,0x53,(undefined1 *)((int)register0x00000020 + -0xb8)
                                  ,5,5);
        uVar7 = **(undefined8 **)((int)register0x00000020 + 8);
        *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa76d3c;
        func_0x00530e00(uVar7,auVar12._0_8_,auVar12._8_8_);
        *(undefined8 *)((int)register0x00000020 + -0x128) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x120) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x118) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x110) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x108) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x100) = in_XMM15_Qb;
        uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x168) + 0x50);
        uVar2 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x168) + 0x58);
        *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa76d6c;
        uVar7 = func_0x0040ab80(uVar7,uVar2);
        *(undefined **)((int)register0x00000020 + -0x128) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x120) = uVar7;
        iVar6 = *(int *)((int)register0x00000020 + -0x168);
        uVar7 = *(undefined8 *)(iVar6 + 0xe8);
        uVar2 = *(undefined8 *)(iVar6 + 0xf0);
        uVar4 = *(undefined8 *)(iVar6 + 0xe0);
        *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa76da8;
        uVar7 = func_0x0040ac20(uVar4,uVar7,uVar2);
        *(undefined **)((int)register0x00000020 + -0x118) = &UNK_00c3d4c0;
        *(undefined8 *)((int)register0x00000020 + -0x110) = uVar7;
        *(undefined **)((int)register0x00000020 + -0x108) = &UNK_00c42360;
        *(undefined **)((int)register0x00000020 + -0x100) = &UNK_0100ff20;
        *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa76dfe;
        auVar12 = func_0x004cc9c0(&UNK_00d354fc,0x5c,
                                  (undefined1 *)((int)register0x00000020 + -0x128),3,3);
        *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa76e25;
        func_0x00a75540(*(undefined8 *)((int)register0x00000020 + 8),
                        *(undefined8 *)((int)register0x00000020 + 0x10),
                        *(undefined8 *)((int)register0x00000020 + -0x168),auVar12._0_8_,
                        auVar12._8_8_);
        *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa76e5c;
        func_0x00ae7be0(*(undefined8 *)((int)register0x00000020 + 8),
                        *(undefined8 *)((int)register0x00000020 + 0x10),
                        *(undefined8 *)((int)register0x00000020 + -0x168),
                        *(undefined8 *)((int)register0x00000020 + -0x170),
                        *(undefined8 *)((int)register0x00000020 + -0x1a8),&UNK_00cf1749,0x19);
        return;
      }
      for (iVar6 = 0; iVar6 < *(int *)(*(int *)((int)register0x00000020 + -0x168) + 0xe8);
          iVar6 = iVar6 + 1) {
        if (*(int *)(*(int *)(*(int *)((int)register0x00000020 + -0x168) + 0xe0) + iVar6 * 8) ==
            *(int *)((int)register0x00000020 + -0x188)) goto LAB_00a77041;
      }
      iVar6 = -1;
LAB_00a77041:
      *(int *)((int)register0x00000020 + -0x1c0) = iVar6;
      uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xc0);
      uVar2 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 200);
      *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa77065;
      uVar7 = func_0x009a33c0(uVar7,uVar2);
      iVar6 = *(int *)((int)register0x00000020 + -0x168);
      uVar10 = *(uint *)(iVar6 + 0xf0);
      uVar3 = *(uint *)(iVar6 + 0xe8);
      iVar6 = *(int *)(iVar6 + 0xe0);
      auVar12._8_8_ = iVar6;
      auVar12._0_8_ = uVar7;
      uVar9 = *(uint *)((int)register0x00000020 + -0x1c0);
      if (uVar9 <= uVar10) {
        if (uVar9 + 1 <= uVar3) {
          uVar1 = uVar3 - 1;
          *(uint *)((int)register0x00000020 + -400) = uVar1;
          iVar8 = uVar3 - uVar9;
          iVar11 = iVar6 + ((uVar9 + 1) * 8 & (int)-((uVar10 - uVar9) + -1) >> 0x3f);
          if (uVar10 < uVar1) {
            *(int *)((int)register0x00000020 + -0x160) = iVar11;
            *(int *)((int)register0x00000020 + -0x198) = iVar8;
            *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa770ec;
            iVar6 = func_0x0044b020(&UNK_00c42360,iVar6,uVar9,uVar10,uVar1);
            uVar9 = *(uint *)((int)register0x00000020 + -0x1c0);
            iVar11 = *(int *)((int)register0x00000020 + -0x160);
            iVar8 = *(int *)((int)register0x00000020 + -0x198);
            uVar10 = extraout_RCX_00;
          }
          *(uint *)((int)register0x00000020 + -0x198) = uVar10;
          *(int *)((int)register0x00000020 + -0x160) = iVar6;
          *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa77125;
          auVar12 = func_0x00465cc0(iVar6 + uVar9 * 8,iVar11,(iVar8 + -1) * 8);
          iVar6 = *(int *)((int)register0x00000020 + -0x168);
          *(undefined8 *)(iVar6 + 0xe8) = *(undefined8 *)((int)register0x00000020 + -400);
          *(undefined8 *)(iVar6 + 0xf0) = *(undefined8 *)((int)register0x00000020 + -0x198);
          if (_runtime_writeBarrier == 0) {
            *(undefined8 *)(iVar6 + 0xe0) = *(undefined8 *)((int)register0x00000020 + -0x160);
          }
          else {
            *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa77173;
            func_0x00464fa0(auVar12._0_8_,auVar12._8_8_,
                            *(undefined8 *)((int)register0x00000020 + -0x160),iVar6 + 0xe0);
          }
          *(undefined8 *)((int)register0x00000020 + -0x158) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x150) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa77186;
          uVar7 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x188));
          *(undefined **)((int)register0x00000020 + -0x158) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x150) = uVar7;
          *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa771be;
          auVar12 = func_0x004cc9c0(&UNK_00ce5809,0x13,
                                    (undefined1 *)((int)register0x00000020 + -0x158),1,1);
          iVar6 = *(int *)((int)register0x00000020 + 0x10);
          uVar7 = *(undefined8 *)(iVar6 + 0xc0);
          uVar2 = *(undefined8 *)(iVar6 + 200);
          *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa771f2;
          uVar7 = func_0x00a75b40(*(undefined8 *)((int)register0x00000020 + 8),iVar6,uVar7,uVar2,
                                  *(undefined8 *)((int)register0x00000020 + -0x188),auVar12._0_8_,
                                  auVar12._8_8_);
          *(undefined8 *)((int)register0x00000020 + -0x1a0) = uVar7;
          *(undefined8 *)((int)register0x00000020 + -0xf8) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0xf0) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0xe8) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0xe0) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0xd8) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0xd0) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -200) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0xc0) = in_XMM15_Qb;
          uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x168) + 0x50);
          uVar2 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x168) + 0x58);
          *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa77233;
          uVar7 = func_0x0040ab80(uVar7,uVar2);
          *(undefined **)((int)register0x00000020 + -0xf8) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0xf0) = uVar7;
          iVar6 = *(int *)((int)register0x00000020 + -0x168);
          uVar7 = *(undefined8 *)(iVar6 + 0xe8);
          uVar2 = *(undefined8 *)(iVar6 + 0xf0);
          uVar4 = *(undefined8 *)(iVar6 + 0xe0);
          *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa7726f;
          uVar7 = func_0x0040ac20(uVar4,uVar7,uVar2);
          *(undefined **)((int)register0x00000020 + -0xe8) = &UNK_00c3d4c0;
          *(undefined8 *)((int)register0x00000020 + -0xe0) = uVar7;
          *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa77290;
          uVar7 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x188));
          *(undefined **)((int)register0x00000020 + -0xd8) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0xd0) = uVar7;
          *(undefined **)((int)register0x00000020 + -200) = &UNK_00c42360;
          *(undefined **)((int)register0x00000020 + -0xc0) = &UNK_0100ff20;
          *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa772df;
          auVar12 = func_0x004cc9c0(&UNK_00d287b3,0x4e,
                                    (undefined1 *)((int)register0x00000020 + -0xf8),4,4);
          *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa77305;
          func_0x00a75540(*(undefined8 *)((int)register0x00000020 + 8),
                          *(undefined8 *)((int)register0x00000020 + 0x10),
                          *(undefined8 *)((int)register0x00000020 + -0x168),auVar12._0_8_,
                          auVar12._8_8_);
          *(undefined8 *)((int)register0x00000020 + -0x148) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x140) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x138) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x130) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa77325;
          uVar7 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x188));
          *(undefined **)((int)register0x00000020 + -0x148) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x140) = uVar7;
          *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa7734e;
          uVar7 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x178),
                                  *(undefined8 *)((int)register0x00000020 + -0x1b0));
          *(undefined **)((int)register0x00000020 + -0x138) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x130) = uVar7;
          *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa77386;
          auVar12 = func_0x004cc9c0(&UNK_00ce58ed,0x13,
                                    (undefined1 *)((int)register0x00000020 + -0x148),2,2);
          *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa773a9;
          func_0x00a76760(*(undefined8 *)((int)register0x00000020 + 8),
                          *(undefined8 *)((int)register0x00000020 + 0x10),
                          *(undefined8 *)((int)register0x00000020 + -0x168),auVar12._0_8_,
                          auVar12._8_8_);
          *(undefined8 *)((int)register0x00000020 + -0x148) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x140) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x138) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x130) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa773c5;
          uVar7 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x188));
          *(undefined **)((int)register0x00000020 + -0x148) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x140) = uVar7;
          *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa773ee;
          uVar7 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x178),
                                  *(undefined8 *)((int)register0x00000020 + -0x1b0));
          *(undefined **)((int)register0x00000020 + -0x138) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x130) = uVar7;
          *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa77426;
          auVar12 = func_0x004cc9c0(&UNK_00ce58ed,0x13,
                                    (undefined1 *)((int)register0x00000020 + -0x148),2,2);
          *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa77446;
          func_0x00a1e680(*(undefined8 *)((int)register0x00000020 + 8),
                          *(undefined8 *)((int)register0x00000020 + -0x168),
                          *(undefined8 *)((int)register0x00000020 + -0x188),auVar12._0_8_,
                          auVar12._8_8_);
          *(undefined1 **)((int)register0x00000020 + -0x208) = unaff_RBP;
          *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa7746f;
          func_0x0046562b();
          uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x168) + 0x50);
          uVar2 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x168) + 0x58);
          *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa77488;
          uVar7 = func_0x0040ab80(uVar7,uVar2);
          *(undefined **)((int)register0x00000020 + -0x68) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x60) = uVar7;
          uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x168) + 0x18);
          *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa774b0;
          uVar7 = func_0x0040ab00(uVar7);
          *(undefined **)((int)register0x00000020 + -0x58) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x50) = uVar7;
          *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa774d1;
          uVar7 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x188));
          *(undefined **)((int)register0x00000020 + -0x48) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x40) = uVar7;
          *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa774fa;
          uVar7 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x178),
                                  *(undefined8 *)((int)register0x00000020 + -0x1b0));
          *(undefined **)((int)register0x00000020 + -0x38) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x30) = uVar7;
          iVar6 = *(int *)((int)register0x00000020 + -0x168);
          uVar7 = *(undefined8 *)(iVar6 + 0xe0);
          uVar2 = *(undefined8 *)(iVar6 + 0xe8);
          uVar4 = *(undefined8 *)(iVar6 + 0xf0);
          *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa77536;
          uVar7 = func_0x0040ac20(uVar7,uVar2,uVar4);
          *(undefined **)((int)register0x00000020 + -0x28) = &UNK_00c3d4c0;
          *(undefined8 *)((int)register0x00000020 + -0x20) = uVar7;
          *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa77557;
          uVar7 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x1a0));
          *(undefined **)((int)register0x00000020 + -0x18) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x10) = uVar7;
          *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa7758f;
          auVar12 = func_0x004cc9c0(&UNK_00d48d45,0x7c,
                                    (undefined1 *)((int)register0x00000020 + -0x68),6,6);
          uVar7 = **(undefined8 **)((int)register0x00000020 + 8);
          *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa775ae;
          func_0x00530e00(uVar7,auVar12._0_8_,auVar12._8_8_);
          *(undefined8 *)((int)register0x00000020 + -0x158) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x150) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa775c9;
          uVar7 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x178),
                                  *(undefined8 *)((int)register0x00000020 + -0x1b0));
          *(undefined **)((int)register0x00000020 + -0x158) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x150) = uVar7;
          *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa77605;
          auVar12 = func_0x004cc9c0(&UNK_00ceddbd,0x17,
                                    (undefined1 *)((int)register0x00000020 + -0x158),1,1);
          *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa77635;
          func_0x00ae7be0(*(undefined8 *)((int)register0x00000020 + 8),
                          *(undefined8 *)((int)register0x00000020 + 0x10),
                          *(undefined8 *)((int)register0x00000020 + -0x168),auVar12._0_8_,
                          auVar12._8_8_,&UNK_00cf1730,0x19);
          return;
        }
        *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa7764a;
        auVar12 = func_0x00465400();
        uVar9 = extraout_RSI_00;
      }
      *(undefined8 *)((int)register0x00000020 + -0x200) = 0xa77655;
      func_0x004653c0(auVar12._0_8_,auVar12._8_8_,uVar9);
      register0x00000020 = (BADSPACEBASE *)((int)register0x00000020 + -0x1f8);
      param_1 = extraout_RAX;
      param_3 = extraout_RCX_01;
      param_2 = extraout_RBX_00;
      param_5 = extraout_RSI_01;
      param_4 = extraout_RDI_00;
    }
    *(undefined8 *)((int)register0x00000020 + 8) = param_1;
    *(int *)((int)register0x00000020 + 0x10) = param_2;
    *(ushort **)((int)register0x00000020 + 0x18) = param_3;
    *(int *)((int)register0x00000020 + 0x20) = param_4;
    *(undefined8 *)((int)register0x00000020 + 0x28) = param_5;
    *(undefined8 *)((int)register0x00000020 + -8) = 0xa77674;
    func_0x00462c60();
    param_1 = *(undefined8 *)((int)register0x00000020 + 8);
    param_2 = *(int *)((int)register0x00000020 + 0x10);
    param_3 = *(ushort **)((int)register0x00000020 + 0x18);
    param_4 = *(int *)((int)register0x00000020 + 0x20);
    param_5 = *(undefined8 *)((int)register0x00000020 + 0x28);
  } while( true );
}

