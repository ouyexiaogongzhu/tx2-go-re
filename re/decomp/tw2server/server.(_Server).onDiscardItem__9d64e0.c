
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_9d64e0(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                undefined8 param_5)

{
  undefined8 uVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  uint uVar4;
  char cVar5;
  undefined8 extraout_RAX;
  int iVar6;
  undefined8 extraout_RAX_00;
  uint uVar7;
  int iVar8;
  undefined8 uVar9;
  int iVar10;
  undefined8 extraout_RAX_01;
  undefined8 extraout_RCX;
  undefined8 extraout_RCX_00;
  undefined8 extraout_RCX_01;
  int extraout_RCX_02;
  uint extraout_RCX_03;
  int iVar11;
  uint extraout_RCX_04;
  int iVar12;
  undefined8 extraout_RCX_05;
  char extraout_BL;
  char extraout_BL_00;
  undefined8 extraout_RBX;
  undefined8 extraout_RBX_00;
  uint extraout_RBX_01;
  uint extraout_RBX_02;
  undefined8 extraout_RBX_03;
  undefined1 *puVar13;
  undefined1 *unaff_RBP;
  undefined8 extraout_RSI;
  undefined8 extraout_RSI_00;
  undefined8 uVar14;
  undefined8 extraout_RSI_01;
  undefined8 extraout_RSI_02;
  uint uVar15;
  undefined8 extraout_RSI_03;
  char extraout_DIL;
  undefined8 extraout_RDI;
  undefined8 uVar16;
  undefined8 extraout_RDI_00;
  undefined8 extraout_RDI_01;
  undefined8 extraout_RDI_02;
  undefined8 extraout_R8;
  uint uVar17;
  uint extraout_R8_00;
  int extraout_R8_01;
  uint uVar18;
  uint extraout_R8_02;
  undefined8 extraout_R9;
  int extraout_R11;
  undefined8 extraout_R11_00;
  int iVar19;
  int unaff_R14;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar20 [16];
  
code_r0x009d64e0:
  puVar13 = (undefined1 *)register0x00000020;
  if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -0x1b0)) {
    *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
    unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
    *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
    *(undefined8 *)((int)register0x00000020 + 0x10) = param_2;
    *(undefined8 *)((int)register0x00000020 + 8) = param_1;
    *(undefined8 *)((int)register0x00000020 + -0x238) = 0x9d652f;
    func_0x009d59e0(param_3,param_4,param_5);
    if (extraout_DIL == '\0') {
      *(undefined8 *)((int)register0x00000020 + -0x100) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0xf8) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0x238) = 0x9d6755;
      uVar9 = func_0x0040ab80(extraout_RSI,extraout_R8);
      *(undefined **)((int)register0x00000020 + -0x100) = &UNK_00c42c20;
      *(undefined8 *)((int)register0x00000020 + -0xf8) = uVar9;
      *(undefined8 *)((int)register0x00000020 + -0x238) = 0x9d678d;
      auVar20 = func_0x004cc9c0(&UNK_00d135a9,0x35,(undefined1 *)((int)register0x00000020 + -0x100),
                                1,1);
      uVar9 = **(undefined8 **)((int)register0x00000020 + 8);
      *(undefined8 *)((int)register0x00000020 + -0x238) = 0x9d67ac;
      func_0x00530e00(uVar9,auVar20._0_8_,auVar20._8_8_);
      return;
    }
    *(undefined8 *)((int)register0x00000020 + -0x188) = extraout_RAX;
    *(undefined8 *)((int)register0x00000020 + -400) = extraout_RBX;
    *(undefined8 *)((int)register0x00000020 + -0x178) = extraout_RCX;
    *(undefined8 *)((int)register0x00000020 + -0x198) = extraout_R8;
    *(undefined8 *)((int)register0x00000020 + -0x138) = extraout_RSI;
    uVar9 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xc0);
    uVar14 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 200);
    *(undefined8 *)((int)register0x00000020 + -0x238) = 0x9d6585;
    iVar6 = func_0x00af7480(*(undefined8 *)((int)register0x00000020 + 8),uVar9,uVar14);
    if ((extraout_BL == '\0') || (iVar6 == 0)) {
      *(undefined8 *)((int)register0x00000020 + -0xf0) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0xe8) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0xe0) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0xd8) = in_XMM15_Qb;
      uVar9 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xc0);
      uVar14 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 200);
      *(undefined8 *)((int)register0x00000020 + -0x238) = 0x9d66ae;
      uVar9 = func_0x0040ab80(uVar9,uVar14);
      *(undefined **)((int)register0x00000020 + -0xf0) = &UNK_00c42c20;
      *(undefined8 *)((int)register0x00000020 + -0xe8) = uVar9;
      *(undefined8 *)((int)register0x00000020 + -0x238) = 0x9d66da;
      uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x138),
                              *(undefined8 *)((int)register0x00000020 + -0x198));
      *(undefined **)((int)register0x00000020 + -0xe0) = &UNK_00c42c20;
      *(undefined8 *)((int)register0x00000020 + -0xd8) = uVar9;
      *(undefined8 *)((int)register0x00000020 + -0x238) = 0x9d6712;
      auVar20 = func_0x004cc9c0(&UNK_00d1bbf8,0x3f,(undefined1 *)((int)register0x00000020 + -0xf0),2
                                ,2);
      uVar9 = **(undefined8 **)((int)register0x00000020 + 8);
      *(undefined8 *)((int)register0x00000020 + -0x238) = 0x9d6731;
      func_0x00530e00(uVar9,auVar20._0_8_,auVar20._8_8_);
      return;
    }
    if (tx2_internal_config_DiscardEnabled == '\0') {
      *(undefined8 *)((int)register0x00000020 + -0xf0) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0xe8) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0xe0) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0xd8) = in_XMM15_Qb;
      uVar9 = *(undefined8 *)(iVar6 + 0x50);
      uVar14 = *(undefined8 *)(iVar6 + 0x58);
      *(undefined8 *)((int)register0x00000020 + -0x238) = 0x9d65ee;
      uVar9 = func_0x0040ab80(uVar9,uVar14);
      *(undefined **)((int)register0x00000020 + -0xf0) = &UNK_00c42c20;
      *(undefined8 *)((int)register0x00000020 + -0xe8) = uVar9;
      *(undefined8 *)((int)register0x00000020 + -0x238) = 0x9d661a;
      uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x138),
                              *(undefined8 *)((int)register0x00000020 + -0x198));
      *(undefined **)((int)register0x00000020 + -0xe0) = &UNK_00c42c20;
      *(undefined8 *)((int)register0x00000020 + -0xd8) = uVar9;
      *(undefined8 *)((int)register0x00000020 + -0x238) = 0x9d6652;
      auVar20 = func_0x004cc9c0(&UNK_00d2a925,0x50,(undefined1 *)((int)register0x00000020 + -0xf0),2
                                ,2);
      uVar9 = **(undefined8 **)((int)register0x00000020 + 8);
      *(undefined8 *)((int)register0x00000020 + -0x238) = 0x9d6671;
      func_0x00530e00(uVar9,auVar20._0_8_,auVar20._8_8_);
      return;
    }
    iVar11 = *(int *)(iVar6 + 0x2e0);
    uVar7 = *(uint *)(iVar6 + 0x2e8);
    uVar9 = *(undefined8 *)(iVar6 + 0x2f0);
    for (uVar17 = 0; (int)uVar17 < (int)uVar7; uVar17 = uVar17 + 1) {
      if ((*(int *)(uVar17 * 0x58 + iVar11) == *(int *)((int)register0x00000020 + -0x188)) &&
         (*(int *)(uVar17 * 0x58 + 8 + iVar11) == *(int *)((int)register0x00000020 + -400)))
      goto LAB_009d67e5;
    }
    uVar17 = 0xffffffffffffffff;
LAB_009d67e5:
    *(int *)((int)register0x00000020 + -0x118) = iVar6;
    if ((int)uVar17 < 0) {
      uVar14 = 0;
LAB_009d6809:
      *(undefined8 *)((int)register0x00000020 + -0x158) = uVar14;
      *(undefined8 *)((int)register0x00000020 + -0x238) = 0x9d6825;
      cVar5 = func_0x009d5f80(iVar11,uVar7,uVar9,*(int *)((int)register0x00000020 + -0x188),
                              *(int *)((int)register0x00000020 + -400),
                              *(undefined8 *)((int)register0x00000020 + -0x178));
      *(undefined8 *)((int)register0x00000020 + -0x128) = extraout_RDI;
      *(undefined8 *)((int)register0x00000020 + -0x170) = extraout_RSI_00;
      if (cVar5 == '\0') {
        *(undefined8 *)((int)register0x00000020 + -0xd0) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -200) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0xc0) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0xb8) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0xb0) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0xa8) = in_XMM15_Qb;
        uVar9 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x118) + 0x50);
        uVar14 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x118) + 0x58);
        *(undefined8 *)((int)register0x00000020 + -0x238) = 0x9d68e5;
        uVar9 = func_0x0040ab80(uVar9,uVar14);
        *(undefined **)((int)register0x00000020 + -0xd0) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -200) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -0x238) = 0x9d6911;
        uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x128),
                                *(undefined8 *)((int)register0x00000020 + -0x170));
        *(undefined **)((int)register0x00000020 + -0xc0) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0xb8) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -0x238) = 0x9d693d;
        uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x138),
                                *(undefined8 *)((int)register0x00000020 + -0x198));
        *(undefined **)((int)register0x00000020 + -0xb0) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0xa8) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -0x238) = 0x9d6975;
        auVar20 = func_0x004cc9c0(&UNK_00cfa966,0x1f,(undefined1 *)((int)register0x00000020 + -0xd0)
                                  ,3,3);
        uVar9 = **(undefined8 **)((int)register0x00000020 + 8);
        *(undefined8 *)((int)register0x00000020 + -0x238) = 0x9d6994;
        func_0x00530e00(uVar9,auVar20._0_8_,auVar20._8_8_);
        return;
      }
      iVar6 = *(int *)((int)register0x00000020 + -0x118);
      *(int *)((int)register0x00000020 + -0x108) = iVar6 + 0x2e0;
      if (extraout_BL_00 == '\0') {
        iVar11 = *(int *)(iVar6 + 0x2e0);
        uVar7 = *(uint *)(iVar6 + 0x2e8);
        uVar9 = *(undefined8 *)(iVar6 + 0x2f0);
        iVar19 = *(int *)((int)register0x00000020 + -400);
        iVar10 = *(int *)((int)register0x00000020 + -0x188);
        uVar17 = 0;
        goto LAB_009d69aa;
      }
      iVar12 = *(int *)(iVar6 + 0x2e8);
      iVar10 = *(int *)(iVar6 + 0x2e0);
      uVar9 = *(undefined8 *)(iVar6 + 0x2f0);
      iVar11 = *(int *)((int)register0x00000020 + -400);
      iVar19 = *(int *)((int)register0x00000020 + -0x188);
      for (iVar8 = 0; iVar8 < iVar12; iVar8 = iVar8 + 1) {
        if ((*(int *)(iVar8 * 0x58 + iVar10) == iVar19) &&
           (*(int *)(iVar8 * 0x58 + 8 + iVar10) == iVar11)) goto LAB_009d6d6e;
LAB_009d6d45:
      }
      iVar8 = -1;
LAB_009d6d6e:
      if (iVar8 < 0) goto LAB_009d6f6d;
      *(int *)((int)register0x00000020 + -0x1a0) = iVar8;
      *(undefined8 *)((int)register0x00000020 + -0x160) = uVar9;
      *(int *)((int)register0x00000020 + -0x168) = iVar12;
      *(int *)((int)register0x00000020 + -0x120) = iVar10;
      *(undefined8 *)((int)register0x00000020 + -0x238) = 0x9d6da5;
      uVar9 = func_0x0044af40(&UNK_00caf5e0,0);
      uVar7 = *(uint *)((int)register0x00000020 + -0x1a0);
      if (uVar7 <= *(uint *)((int)register0x00000020 + -0x160)) {
        uVar17 = *(uint *)((int)register0x00000020 + -0x168);
        if (uVar17 < uVar7) {
          *(undefined8 *)((int)register0x00000020 + -0x238) = 0x9d6ddf;
          uVar9 = func_0x0044b020(&UNK_00caf5e0,uVar9,0,uVar17,uVar7);
          uVar7 = *(uint *)((int)register0x00000020 + -0x1a0);
          uVar17 = extraout_RCX_03;
        }
        *(uint *)((int)register0x00000020 + -0x180) = uVar17;
        *(undefined8 *)((int)register0x00000020 + -0x130) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -0x238) = 0x9d6e14;
        func_0x00413960(&UNK_00caf5e0,uVar9,uVar7,*(undefined8 *)((int)register0x00000020 + -0x120),
                        uVar7);
        uVar17 = *(uint *)((int)register0x00000020 + -0x1a0);
        uVar7 = uVar17 + 1;
        uVar4 = *(uint *)((int)register0x00000020 + -0x168);
        if (uVar7 <= uVar4) {
          uVar15 = uVar4 - 1;
          *(uint *)((int)register0x00000020 + -0x1b0) = uVar15;
          uVar18 = uVar17 * 0x58;
          iVar11 = uVar4 - uVar17;
          iVar6 = (uVar18 + 0x58 &
                  (int)-((*(int *)((int)register0x00000020 + -0x160) - uVar17) + -1) >> 0x3f) +
                  *(int *)((int)register0x00000020 + -0x120);
          uVar7 = *(uint *)((int)register0x00000020 + -0x180);
          if (uVar7 < uVar15) {
            *(int *)((int)register0x00000020 + -0x110) = iVar6;
            *(uint *)((int)register0x00000020 + -0x148) = uVar18;
            *(int *)((int)register0x00000020 + -0x150) = iVar11;
            *(undefined8 *)((int)register0x00000020 + -0x238) = 0x9d6eb5;
            iVar10 = func_0x0044b020(&UNK_00caf5e0,*(undefined8 *)((int)register0x00000020 + -0x130)
                                     ,uVar17,uVar7);
            uVar15 = *(uint *)((int)register0x00000020 + -0x1b0);
            iVar6 = *(int *)((int)register0x00000020 + -0x110);
            uVar18 = *(uint *)((int)register0x00000020 + -0x148);
            uVar17 = *(uint *)((int)register0x00000020 + -0x1a0);
            iVar11 = *(int *)((int)register0x00000020 + -0x150);
            uVar7 = extraout_RCX_04;
          }
          else {
            iVar10 = *(int *)((int)register0x00000020 + -0x130);
          }
          if (uVar17 <= uVar15) {
            *(int *)((int)register0x00000020 + -0x140) = iVar10;
            *(uint *)((int)register0x00000020 + -0x1a8) = uVar7;
            *(undefined8 *)((int)register0x00000020 + -0x238) = 0x9d6f25;
            func_0x00413960(&UNK_00caf5e0,iVar10 + ((int)(uVar17 - uVar7) >> 0x3f & uVar18),
                            iVar11 + -1);
            iVar6 = *(int *)((int)register0x00000020 + -0x118);
            iVar19 = *(int *)((int)register0x00000020 + -0x188);
            iVar10 = *(int *)((int)register0x00000020 + -0x140);
            uVar9 = *(undefined8 *)((int)register0x00000020 + -0x1a8);
            iVar12 = *(int *)((int)register0x00000020 + -0x1b0);
LAB_009d6f6d:
            *(int *)(iVar6 + 0x2e8) = iVar12;
            *(undefined8 *)(iVar6 + 0x2f0) = uVar9;
            if (_runtime_writeBarrier == 0) {
              *(int *)(iVar6 + 0x2e0) = iVar10;
            }
            else {
              *(undefined8 *)((int)register0x00000020 + -0x238) = 0x9d6f95;
              func_0x00465020();
            }
            *(undefined8 *)((int)register0x00000020 + -0x230) = in_XMM15_Qa;
            *(undefined8 *)((int)register0x00000020 + -0x228) = in_XMM15_Qb;
            *(undefined1 **)((int)register0x00000020 + -0x240) = unaff_RBP;
            *(undefined8 *)((int)register0x00000020 + -0x238) = 0x9d6fb2;
            func_0x00465630();
            *(int *)((int)register0x00000020 + -0x230) = iVar19;
            *(undefined8 *)((int)register0x00000020 + -0x228) = extraout_R11_00;
            *(undefined8 *)((int)register0x00000020 + -0x220) =
                 *(undefined8 *)((int)register0x00000020 + -0x158);
            *(undefined8 *)((int)register0x00000020 + -0x238) = 0x9d6ff0;
            func_0x00a23a80(*(undefined8 *)((int)register0x00000020 + 8),
                            *(undefined8 *)((int)register0x00000020 + 0x10),iVar6,&UNK_00cd5c1b,9);
            iVar6 = *(int *)((int)register0x00000020 + -0x118);
            uVar14 = *(undefined8 *)((int)register0x00000020 + -0x170);
            uVar16 = *(undefined8 *)((int)register0x00000020 + -0x128);
            goto LAB_009d6b9d;
          }
          *(undefined8 *)((int)register0x00000020 + -0x238) = 0x9d7015;
          func_0x00465400(uVar17,iVar10,uVar15,iVar6);
        }
        *(undefined8 *)((int)register0x00000020 + -0x238) = 0x9d701d;
        func_0x00465400(uVar7);
      }
      *(undefined8 *)((int)register0x00000020 + -0x238) = 0x9d7025;
      func_0x004653c0();
      uVar7 = extraout_RBX_02;
      uVar17 = extraout_R8_02;
    }
    else if (uVar17 < uVar7) {
      uVar14 = *(undefined8 *)(uVar17 * 0x58 + 0x10 + iVar11);
      goto LAB_009d6809;
    }
    puVar13 = (undefined1 *)((int)register0x00000020 + -0x230);
    *(undefined8 *)((int)register0x00000020 + -0x238) = 0x9d7030;
    func_0x00465340(uVar17,uVar7,uVar7);
    param_1 = extraout_RAX_01;
    param_3 = extraout_RCX_05;
    param_2 = extraout_RBX_03;
    param_5 = extraout_RSI_03;
    param_4 = extraout_RDI_02;
  }
  *(undefined8 *)(puVar13 + 8) = param_1;
  *(undefined8 *)(puVar13 + 0x10) = param_2;
  *(undefined8 *)(puVar13 + 0x18) = param_3;
  *(undefined8 *)(puVar13 + 0x20) = param_4;
  *(undefined8 *)(puVar13 + 0x28) = param_5;
  *(undefined8 *)(puVar13 + -8) = 0x9d704f;
  func_0x00462c60();
  param_1 = *(undefined8 *)(puVar13 + 8);
  param_2 = *(undefined8 *)(puVar13 + 0x10);
  param_3 = *(undefined8 *)(puVar13 + 0x18);
  param_4 = *(undefined8 *)(puVar13 + 0x20);
  param_5 = *(undefined8 *)(puVar13 + 0x28);
  register0x00000020 = (BADSPACEBASE *)puVar13;
  goto code_r0x009d64e0;
LAB_009d69aa:
  if ((int)uVar7 <= (int)uVar17) goto LAB_009d69cb;
  if ((*(int *)(uVar17 * 0x58 + iVar11) == iVar10) &&
     (*(int *)(uVar17 * 0x58 + 8 + iVar11) == iVar19)) goto LAB_009d69d5;
  uVar17 = uVar17 + 1;
  goto LAB_009d69aa;
LAB_009d69cb:
  uVar17 = 0xffffffffffffffff;
LAB_009d69d5:
  uVar14 = extraout_RSI_00;
  uVar16 = extraout_RDI;
  if (-1 < (int)uVar17) {
    if (uVar7 <= uVar17) goto LAB_009d6d3a;
    iVar6 = uVar17 * 0x58;
    uVar14 = *(undefined8 *)(iVar6 + 0x10 + iVar11);
    uVar16 = *(undefined8 *)(iVar11 + 0x20 + iVar6);
    uVar2 = *(undefined8 *)(iVar11 + 0x28 + iVar6);
    uVar3 = *(undefined8 *)(iVar11 + 0x30 + iVar6);
    uVar1 = *(undefined8 *)(iVar11 + 0x38 + iVar6);
    *(undefined8 *)((int)register0x00000020 + -0x230) = in_XMM15_Qa;
    *(undefined8 *)((int)register0x00000020 + -0x228) = in_XMM15_Qb;
    *(undefined8 *)((int)register0x00000020 + -0x228) = in_XMM15_Qa;
    *(undefined8 *)((int)register0x00000020 + -0x220) = in_XMM15_Qb;
    *(undefined8 *)((int)register0x00000020 + -0x218) = in_XMM15_Qa;
    *(undefined8 *)((int)register0x00000020 + -0x210) = in_XMM15_Qb;
    *(undefined8 *)((int)register0x00000020 + -0x208) = in_XMM15_Qa;
    *(undefined8 *)((int)register0x00000020 + -0x200) = in_XMM15_Qb;
    *(undefined8 *)((int)register0x00000020 + -0x230) = uVar16;
    *(undefined8 *)((int)register0x00000020 + -0x228) = uVar2;
    *(undefined8 *)((int)register0x00000020 + -0x220) = uVar3;
    *(undefined8 *)((int)register0x00000020 + -0x218) = uVar1;
    *(undefined8 *)((int)register0x00000020 + -0x238) = 0x9d6a45;
    func_0x009de5c0(iVar11,uVar7,uVar9,iVar10,iVar19,uVar14,extraout_RCX_00);
    iVar6 = *(int *)((int)register0x00000020 + -0x118);
    *(undefined8 *)(iVar6 + 0x2e8) = extraout_RBX_00;
    *(undefined8 *)(iVar6 + 0x2f0) = extraout_RCX_01;
    if (_runtime_writeBarrier == 0) {
      *(undefined8 *)(iVar6 + 0x2e0) = extraout_RAX_00;
    }
    else {
      *(undefined8 *)((int)register0x00000020 + -0x238) = 0x9d6a7a;
      func_0x00464ea0();
    }
    uVar14 = *(undefined8 *)((int)register0x00000020 + -0x170);
    uVar16 = *(undefined8 *)((int)register0x00000020 + -0x128);
    iVar19 = *(int *)((int)register0x00000020 + -400);
    iVar10 = *(int *)((int)register0x00000020 + -0x188);
  }
  iVar11 = *(int *)(iVar6 + 0x2e0);
  for (uVar7 = 0; (int)uVar7 < (int)*(uint *)(iVar6 + 0x2e8); uVar7 = uVar7 + 1) {
    if ((*(int *)(uVar7 * 0x58 + iVar11) == iVar10) &&
       (*(int *)(uVar7 * 0x58 + 8 + iVar11) == iVar19)) goto LAB_009d6ae0;
  }
  uVar7 = 0xffffffffffffffff;
LAB_009d6ae0:
  if (-1 < (int)uVar7) {
    if (*(uint *)(iVar6 + 0x2e8) <= uVar7) {
      *(undefined8 *)((int)register0x00000020 + -0x238) = 0x9d6d3a;
      func_0x00465340();
      uVar7 = extraout_RBX_01;
      uVar17 = extraout_R8_00;
LAB_009d6d3a:
      *(undefined8 *)((int)register0x00000020 + -0x238) = 0x9d6d45;
      iVar8 = func_0x00465340(uVar17,uVar7,uVar7);
      iVar12 = extraout_RCX_02;
      iVar10 = extraout_R8_01;
      uVar9 = extraout_R9;
      iVar11 = extraout_R11;
      goto LAB_009d6d45;
    }
    *(undefined8 *)((int)register0x00000020 + -0x60) = *(undefined8 *)(uVar7 * 0x58 + iVar11);
    *(undefined1 **)((int)register0x00000020 + -0x240) = unaff_RBP;
    *(undefined8 *)((int)register0x00000020 + -0x238) = 0x9d6b2f;
    func_0x0046599a();
    *(undefined8 *)((int)register0x00000020 + -0x230) =
         *(undefined8 *)((int)register0x00000020 + -0x60);
    *(undefined8 *)((int)register0x00000020 + -0x240) =
         *(undefined8 *)((int)register0x00000020 + -0x240);
    *(undefined8 *)((int)register0x00000020 + -0x238) = 0x9d6b5b;
    func_0x0046599a();
    *(undefined8 *)((int)register0x00000020 + -0x238) = 0x9d6b85;
    func_0x00a22860(*(undefined8 *)((int)register0x00000020 + 8),
                    *(undefined8 *)((int)register0x00000020 + 0x10),iVar6,&UNK_00cef66c,0x18);
    iVar6 = *(int *)((int)register0x00000020 + -0x118);
    uVar14 = *(undefined8 *)((int)register0x00000020 + -0x170);
    uVar16 = *(undefined8 *)((int)register0x00000020 + -0x128);
  }
LAB_009d6b9d:
  iVar11 = *(int *)(*(int *)((int)register0x00000020 + 0x10) + 0xd0);
  if (0 < iVar11) {
    uVar9 = *(undefined8 *)(*(int *)((int)register0x00000020 + 8) + 8);
    uVar14 = *(undefined8 *)(iVar6 + 0x2e0);
    uVar16 = *(undefined8 *)(iVar6 + 0x2e8);
    uVar2 = *(undefined8 *)(iVar6 + 0x2f0);
    *(undefined8 *)((int)register0x00000020 + -0x238) = 0x9d6bd7;
    auVar20 = func_0x007880c0(uVar9,iVar11,uVar14,uVar16,uVar2);
    uVar14 = extraout_RSI_01;
    uVar16 = extraout_RDI_00;
    if (auVar20._0_8_ != 0) {
      uVar9 = **(undefined8 **)((int)register0x00000020 + 8);
      *(undefined8 *)((int)register0x00000020 + -0x238) = 0x9d6c05;
      func_0x00530f60(uVar9,&UNK_00cf8cad,0x1e,auVar20._0_8_,auVar20._8_8_);
      uVar14 = extraout_RSI_02;
      uVar16 = extraout_RDI_01;
    }
    iVar6 = *(int *)((int)register0x00000020 + -0x118);
  }
  uVar9 = *(undefined8 *)(iVar6 + 0x2e8);
  *(undefined8 *)((int)register0x00000020 + -0x148) = uVar9;
  *(undefined8 *)((int)register0x00000020 + -0xa0) = in_XMM15_Qa;
  *(undefined8 *)((int)register0x00000020 + -0x98) = in_XMM15_Qb;
  *(undefined8 *)((int)register0x00000020 + -0x90) = in_XMM15_Qa;
  *(undefined8 *)((int)register0x00000020 + -0x88) = in_XMM15_Qb;
  *(undefined8 *)((int)register0x00000020 + -0x80) = in_XMM15_Qa;
  *(undefined8 *)((int)register0x00000020 + -0x78) = in_XMM15_Qb;
  *(undefined8 *)((int)register0x00000020 + -0x70) = in_XMM15_Qa;
  *(undefined8 *)((int)register0x00000020 + -0x68) = in_XMM15_Qb;
  uVar2 = *(undefined8 *)(iVar6 + 0x50);
  uVar3 = *(undefined8 *)(iVar6 + 0x58);
  *(undefined8 *)((int)register0x00000020 + -0x238) = 0x9d6c4d;
  uVar9 = func_0x0040ab80(uVar2,uVar3,uVar9,uVar16,uVar14);
  *(undefined **)((int)register0x00000020 + -0xa0) = &UNK_00c42c20;
  *(undefined8 *)((int)register0x00000020 + -0x98) = uVar9;
  *(undefined8 *)((int)register0x00000020 + -0x238) = 0x9d6c79;
  uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x128),
                          *(undefined8 *)((int)register0x00000020 + -0x170));
  *(undefined **)((int)register0x00000020 + -0x90) = &UNK_00c42c20;
  *(undefined8 *)((int)register0x00000020 + -0x88) = uVar9;
  *(undefined8 *)((int)register0x00000020 + -0x238) = 0x9d6c9d;
  uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x148));
  *(undefined **)((int)register0x00000020 + -0x80) = &UNK_00c42360;
  *(undefined8 *)((int)register0x00000020 + -0x78) = uVar9;
  *(undefined8 *)((int)register0x00000020 + -0x238) = 0x9d6cc9;
  uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x138),
                          *(undefined8 *)((int)register0x00000020 + -0x198));
  *(undefined **)((int)register0x00000020 + -0x70) = &UNK_00c42c20;
  *(undefined8 *)((int)register0x00000020 + -0x68) = uVar9;
  *(undefined8 *)((int)register0x00000020 + -0x238) = 0x9d6d05;
  auVar20 = func_0x004cc9c0(&UNK_00d12988,0x34,(undefined1 *)((int)register0x00000020 + -0xa0),4,4);
  uVar9 = **(undefined8 **)((int)register0x00000020 + 8);
  *(undefined8 *)((int)register0x00000020 + -0x238) = 0x9d6d25;
  func_0x00530e00(uVar9,auVar20._0_8_,auVar20._8_8_);
  return;
}

