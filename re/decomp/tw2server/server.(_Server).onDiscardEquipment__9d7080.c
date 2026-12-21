
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_9d7080(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                undefined8 param_5)

{
  undefined8 uVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  undefined8 extraout_RAX;
  undefined8 extraout_RCX;
  uint extraout_RCX_00;
  int iVar8;
  uint extraout_RCX_01;
  int extraout_RCX_02;
  undefined8 extraout_RCX_03;
  char extraout_BL;
  char extraout_BL_00;
  uint uVar9;
  uint extraout_RBX;
  undefined8 extraout_RBX_00;
  undefined1 *puVar10;
  undefined1 *unaff_RBP;
  uint uVar11;
  undefined8 extraout_RSI;
  undefined8 extraout_RDI;
  undefined8 extraout_RDI_00;
  uint uVar12;
  int iVar13;
  int extraout_R8;
  int iVar14;
  int unaff_R14;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar15 [16];
  
  do {
    puVar10 = (undefined1 *)register0x00000020;
    if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -0x110)) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
      *(undefined8 *)((int)register0x00000020 + 8) = param_1;
      *(undefined8 *)((int)register0x00000020 + 0x10) = param_2;
      *(undefined8 *)((int)register0x00000020 + -0x198) = 0x9d70cf;
      uVar4 = func_0x009d5da0(param_3,param_4,param_5);
      if (extraout_BL == '\0') {
        *(undefined8 *)((int)register0x00000020 + -200) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0xc0) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x198) = 0x9d72c9;
        uVar4 = func_0x0040ab80(extraout_RCX,extraout_RDI);
        *(undefined **)((int)register0x00000020 + -200) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0xc0) = uVar4;
        *(undefined8 *)((int)register0x00000020 + -0x198) = 0x9d7305;
        auVar15 = func_0x004cc9c0(&UNK_00d135de,0x35,(undefined1 *)((int)register0x00000020 + -200),
                                  1,1);
        uVar4 = **(undefined8 **)((int)register0x00000020 + 8);
        *(undefined8 *)((int)register0x00000020 + -0x198) = 0x9d7325;
        func_0x00530e00(uVar4,auVar15._0_8_,auVar15._8_8_);
        return;
      }
      *(undefined8 *)((int)register0x00000020 + -0x140) = uVar4;
      *(undefined8 *)((int)register0x00000020 + -0xf8) = extraout_RCX;
      *(undefined8 *)((int)register0x00000020 + -0x148) = extraout_RDI;
      uVar4 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xc0);
      uVar1 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 200);
      *(undefined8 *)((int)register0x00000020 + -0x198) = 0x9d710c;
      iVar5 = func_0x00af7480(*(undefined8 *)((int)register0x00000020 + 8),uVar4,uVar1);
      if ((extraout_BL_00 == '\0') || (iVar5 == 0)) {
        *(undefined8 *)((int)register0x00000020 + -0xb8) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0xb0) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0xa8) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0xa0) = in_XMM15_Qb;
        uVar4 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xc0);
        uVar1 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 200);
        *(undefined8 *)((int)register0x00000020 + -0x198) = 0x9d7225;
        uVar4 = func_0x0040ab80(uVar4,uVar1);
        *(undefined **)((int)register0x00000020 + -0xb8) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0xb0) = uVar4;
        *(undefined8 *)((int)register0x00000020 + -0x198) = 0x9d724e;
        uVar4 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0xf8),
                                *(undefined8 *)((int)register0x00000020 + -0x148));
        *(undefined **)((int)register0x00000020 + -0xa8) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0xa0) = uVar4;
        *(undefined8 *)((int)register0x00000020 + -0x198) = 0x9d7286;
        auVar15 = func_0x004cc9c0(&UNK_00d1bc37,0x3f,(undefined1 *)((int)register0x00000020 + -0xb8)
                                  ,2,2);
        uVar4 = **(undefined8 **)((int)register0x00000020 + 8);
        *(undefined8 *)((int)register0x00000020 + -0x198) = 0x9d72a5;
        func_0x00530e00(uVar4,auVar15._0_8_,auVar15._8_8_);
        return;
      }
      if (tx2_internal_config_DiscardEnabled == '\0') {
        *(undefined8 *)((int)register0x00000020 + -0xb8) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0xb0) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0xa8) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0xa0) = in_XMM15_Qb;
        uVar4 = *(undefined8 *)(iVar5 + 0x50);
        uVar1 = *(undefined8 *)(iVar5 + 0x58);
        *(undefined8 *)((int)register0x00000020 + -0x198) = 0x9d7167;
        uVar4 = func_0x0040ab80(uVar4,uVar1);
        *(undefined **)((int)register0x00000020 + -0xb8) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0xb0) = uVar4;
        *(undefined8 *)((int)register0x00000020 + -0x198) = 0x9d7190;
        uVar4 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0xf8),
                                *(undefined8 *)((int)register0x00000020 + -0x148));
        *(undefined **)((int)register0x00000020 + -0xa8) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0xa0) = uVar4;
        *(undefined8 *)((int)register0x00000020 + -0x198) = 0x9d71c8;
        auVar15 = func_0x004cc9c0(&UNK_00d2a975,0x50,(undefined1 *)((int)register0x00000020 + -0xb8)
                                  ,2,2);
        uVar4 = **(undefined8 **)((int)register0x00000020 + 8);
        *(undefined8 *)((int)register0x00000020 + -0x198) = 0x9d71e7;
        func_0x00530e00(uVar4,auVar15._0_8_,auVar15._8_8_);
        return;
      }
      iVar8 = *(int *)(iVar5 + 0x300);
      for (uVar9 = 0; (int)uVar9 < (int)*(uint *)(iVar5 + 0x308); uVar9 = uVar9 + 1) {
        if (*(int *)(uVar9 * 0x58 + iVar8) == *(int *)((int)register0x00000020 + -0x140))
        goto LAB_009d7353;
      }
      uVar9 = 0xffffffffffffffff;
LAB_009d7353:
      if ((int)uVar9 < 0) {
        *(undefined8 *)((int)register0x00000020 + -0x98) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x90) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x88) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x80) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x78) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x70) = in_XMM15_Qb;
        uVar4 = *(undefined8 *)(iVar5 + 0x50);
        uVar1 = *(undefined8 *)(iVar5 + 0x58);
        *(undefined8 *)((int)register0x00000020 + -0x198) = 0x9d73da;
        uVar4 = func_0x0040ab80(uVar4,uVar1);
        *(undefined **)((int)register0x00000020 + -0x98) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x90) = uVar4;
        *(undefined8 *)((int)register0x00000020 + -0x198) = 0x9d73fb;
        uVar4 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x140));
        *(undefined **)((int)register0x00000020 + -0x88) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x80) = uVar4;
        *(undefined8 *)((int)register0x00000020 + -0x198) = 0x9d7425;
        uVar4 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0xf8),
                                *(undefined8 *)((int)register0x00000020 + -0x148));
        *(undefined **)((int)register0x00000020 + -0x78) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x70) = uVar4;
        *(undefined8 *)((int)register0x00000020 + -0x198) = 0x9d745d;
        auVar15 = func_0x004cc9c0(&UNK_00d32c40,0x59,(undefined1 *)((int)register0x00000020 + -0x98)
                                  ,3,3);
        uVar4 = **(undefined8 **)((int)register0x00000020 + 8);
        *(undefined8 *)((int)register0x00000020 + -0x198) = 0x9d747c;
        func_0x00530e00(uVar4,auVar15._0_8_,auVar15._8_8_);
        return;
      }
      if (uVar9 < *(uint *)(iVar5 + 0x308)) {
        *(int *)((int)register0x00000020 + -0xd8) = iVar5;
        *(undefined8 *)((int)register0x00000020 + -0x128) =
             *(undefined8 *)(iVar8 + 8 + uVar9 * 0x58);
        *(undefined8 *)((int)register0x00000020 + -0x198) = 0x9d7385;
        auVar15 = func_0x007e6680();
        iVar5 = *(int *)((int)register0x00000020 + -0xd8);
        iVar8 = *(int *)(iVar5 + 0x308);
        iVar6 = *(int *)(iVar5 + 0x300);
        uVar4 = *(undefined8 *)(iVar5 + 0x310);
        iVar13 = *(int *)((int)register0x00000020 + -0x140);
        for (iVar14 = 0; iVar14 < iVar8; iVar14 = iVar14 + 1) {
          if (*(int *)(iVar14 * 0x58 + iVar6) == iVar13) goto LAB_009d74ae;
        }
        iVar14 = -1;
LAB_009d74ae:
        *(int *)((int)register0x00000020 + -0x130) = auVar15._8_8_;
        *(int *)((int)register0x00000020 + -0xe8) = auVar15._0_8_;
        if (iVar14 < 0) {
LAB_009d7676:
          *(int *)(iVar5 + 0x308) = iVar8;
          *(undefined8 *)(iVar5 + 0x310) = uVar4;
          if (_runtime_writeBarrier == 0) {
            *(int *)(iVar5 + 0x300) = iVar6;
          }
          else {
            *(undefined8 *)((int)register0x00000020 + -0x198) = 0x9d76a5;
            func_0x00465000(auVar15._0_8_,auVar15._8_8_,iVar5,iVar5 + 0x300);
            iVar5 = extraout_RCX_02;
            iVar13 = extraout_R8;
          }
          *(undefined8 *)((int)register0x00000020 + -0x198) = 0x9d76ca;
          func_0x009e1da0(*(undefined8 *)((int)register0x00000020 + 8),
                          *(undefined8 *)((int)register0x00000020 + 0x10),iVar5,iVar13,&UNK_00cd5c1b
                          ,9);
          iVar5 = *(int *)((int)register0x00000020 + 0x10);
          iVar8 = *(int *)(iVar5 + 0xd0);
          if (0 < iVar8) {
            uVar4 = *(undefined8 *)(*(int *)((int)register0x00000020 + 8) + 8);
            iVar5 = *(int *)((int)register0x00000020 + -0xd8);
            uVar1 = *(undefined8 *)(iVar5 + 0x300);
            uVar2 = *(undefined8 *)(iVar5 + 0x308);
            uVar3 = *(undefined8 *)(iVar5 + 0x310);
            *(undefined8 *)((int)register0x00000020 + -0x198) = 0x9d770f;
            auVar15 = func_0x007881c0(uVar4,iVar8,uVar1,uVar2,uVar3);
            if (auVar15._0_8_ != 0) {
              uVar4 = **(undefined8 **)((int)register0x00000020 + 8);
              *(undefined8 *)((int)register0x00000020 + -0x198) = 0x9d7739;
              func_0x00530f60(uVar4,&UNK_00cf8ccb,0x1e,auVar15._0_8_,auVar15._8_8_);
            }
            iVar5 = *(int *)((int)register0x00000020 + 0x10);
          }
          *(undefined8 *)((int)register0x00000020 + -0x198) = 0x9d7765;
          func_0x00947480(*(undefined8 *)((int)register0x00000020 + 8),iVar5,
                          *(undefined8 *)((int)register0x00000020 + -0xd8),&UNK_00ce782d,0x14);
          *(undefined8 *)((int)register0x00000020 + -0x198) = 0x9d7791;
          func_0x009dcee0(*(undefined8 *)((int)register0x00000020 + 8),
                          *(undefined8 *)((int)register0x00000020 + 0x10),
                          *(undefined8 *)((int)register0x00000020 + -0xd8),&UNK_00ce7841,0x14,0);
          iVar5 = *(int *)((int)register0x00000020 + -0xd8);
          *(undefined8 *)((int)register0x00000020 + -0x108) = *(undefined8 *)(iVar5 + 0x308);
          *(undefined1 **)((int)register0x00000020 + -0x1a0) = unaff_RBP;
          *(undefined8 *)((int)register0x00000020 + -0x198) = 0x9d77cf;
          func_0x0046562b();
          uVar4 = *(undefined8 *)(iVar5 + 0x50);
          uVar1 = *(undefined8 *)(iVar5 + 0x58);
          *(undefined8 *)((int)register0x00000020 + -0x198) = 0x9d77e5;
          uVar4 = func_0x0040ab80(uVar4,uVar1);
          *(undefined **)((int)register0x00000020 + -0x68) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x60) = uVar4;
          *(undefined8 *)((int)register0x00000020 + -0x198) = 0x9d7806;
          uVar4 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x140));
          *(undefined **)((int)register0x00000020 + -0x58) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x50) = uVar4;
          *(undefined8 *)((int)register0x00000020 + -0x198) = 0x9d7827;
          uVar4 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x128));
          *(undefined **)((int)register0x00000020 + -0x48) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x40) = uVar4;
          *(undefined8 *)((int)register0x00000020 + -0x198) = 0x9d7850;
          uVar4 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0xe8),
                                  *(undefined8 *)((int)register0x00000020 + -0x130));
          *(undefined **)((int)register0x00000020 + -0x38) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x30) = uVar4;
          *(undefined8 *)((int)register0x00000020 + -0x198) = 0x9d7874;
          uVar4 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x108));
          *(undefined **)((int)register0x00000020 + -0x28) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x20) = uVar4;
          *(undefined8 *)((int)register0x00000020 + -0x198) = 0x9d789d;
          uVar4 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0xf8),
                                  *(undefined8 *)((int)register0x00000020 + -0x148));
          *(undefined **)((int)register0x00000020 + -0x18) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x10) = uVar4;
          *(undefined8 *)((int)register0x00000020 + -0x198) = 0x9d78d5;
          auVar15 = func_0x004cc9c0(&UNK_00d301cf,0x56,
                                    (undefined1 *)((int)register0x00000020 + -0x68),6,6);
          uVar4 = **(undefined8 **)((int)register0x00000020 + 8);
          *(undefined8 *)((int)register0x00000020 + -0x198) = 0x9d78ee;
          func_0x00530e00(uVar4,auVar15._0_8_,auVar15._8_8_);
          return;
        }
        *(int *)((int)register0x00000020 + -0x150) = iVar14;
        *(undefined8 *)((int)register0x00000020 + -0x118) = uVar4;
        *(int *)((int)register0x00000020 + -0x120) = iVar8;
        *(int *)((int)register0x00000020 + -0xe0) = iVar6;
        *(undefined8 *)((int)register0x00000020 + -0x198) = 0x9d74f1;
        uVar4 = func_0x0044af40(&UNK_00caf4a0,0,iVar8);
        uVar9 = *(uint *)((int)register0x00000020 + -0x150);
        if (uVar9 <= *(uint *)((int)register0x00000020 + -0x118)) {
          uVar7 = *(uint *)((int)register0x00000020 + -0x120);
          if (uVar7 < uVar9) {
            *(undefined8 *)((int)register0x00000020 + -0x198) = 0x9d7527;
            uVar4 = func_0x0044b020(&UNK_00caf4a0,uVar4,0,uVar7,uVar9);
            uVar9 = *(uint *)((int)register0x00000020 + -0x150);
            uVar7 = extraout_RCX_00;
          }
          *(uint *)((int)register0x00000020 + -0x138) = uVar7;
          *(undefined8 *)((int)register0x00000020 + -0xf0) = uVar4;
          *(undefined8 *)((int)register0x00000020 + -0x198) = 0x9d7556;
          func_0x00413960(&UNK_00caf4a0,uVar4,uVar9,*(undefined8 *)((int)register0x00000020 + -0xe0)
                          ,uVar9);
          uVar7 = *(uint *)((int)register0x00000020 + -0x150);
          uVar9 = uVar7 + 1;
          uVar12 = *(uint *)((int)register0x00000020 + -0x120);
          if (uVar9 <= uVar12) {
            uVar11 = uVar12 - 1;
            *(uint *)((int)register0x00000020 + -0x160) = uVar11;
            iVar8 = uVar12 - uVar7;
            uVar12 = uVar7 * 0x58;
            iVar5 = (uVar12 + 0x58 &
                    (int)-((*(int *)((int)register0x00000020 + -0x118) - uVar7) + -1) >> 0x3f) +
                    *(int *)((int)register0x00000020 + -0xe0);
            uVar9 = *(uint *)((int)register0x00000020 + -0x138);
            if (uVar9 < uVar11) {
              *(uint *)((int)register0x00000020 + -0x108) = uVar12;
              *(int *)((int)register0x00000020 + -0x110) = iVar8;
              *(int *)((int)register0x00000020 + -0xd0) = iVar5;
              *(undefined8 *)((int)register0x00000020 + -0x198) = 0x9d75e8;
              iVar6 = func_0x0044b020(&UNK_00caf4a0,*(undefined8 *)((int)register0x00000020 + -0xf0)
                                      ,uVar7,uVar9);
              uVar11 = *(uint *)((int)register0x00000020 + -0x160);
              iVar5 = *(int *)((int)register0x00000020 + -0xd0);
              uVar12 = *(uint *)((int)register0x00000020 + -0x108);
              uVar7 = *(uint *)((int)register0x00000020 + -0x150);
              iVar8 = *(int *)((int)register0x00000020 + -0x110);
              uVar9 = extraout_RCX_01;
            }
            else {
              iVar6 = *(int *)((int)register0x00000020 + -0xf0);
            }
            if (uVar7 <= uVar11) {
              *(uint *)((int)register0x00000020 + -0x158) = uVar9;
              *(int *)((int)register0x00000020 + -0x100) = iVar6;
              *(undefined8 *)((int)register0x00000020 + -0x198) = 0x9d764a;
              func_0x00413960(&UNK_00caf4a0,iVar6 + ((int)(uVar7 - uVar9) >> 0x3f & uVar12),
                              iVar8 + -1);
              iVar5 = *(int *)((int)register0x00000020 + -0xd8);
              auVar15._8_8_ = *(undefined8 *)((int)register0x00000020 + -0x130);
              auVar15._0_8_ = *(undefined8 *)((int)register0x00000020 + -0xe8);
              iVar13 = *(int *)((int)register0x00000020 + -0x140);
              iVar6 = *(int *)((int)register0x00000020 + -0x100);
              uVar4 = *(undefined8 *)((int)register0x00000020 + -0x158);
              iVar8 = *(int *)((int)register0x00000020 + -0x160);
              goto LAB_009d7676;
            }
            *(undefined8 *)((int)register0x00000020 + -0x198) = 0x9d7906;
            func_0x00465400(uVar7,iVar6,uVar11,iVar5);
          }
          *(undefined8 *)((int)register0x00000020 + -0x198) = 0x9d790e;
          func_0x00465400(uVar9);
        }
        *(undefined8 *)((int)register0x00000020 + -0x198) = 0x9d7913;
        func_0x004653c0();
        uVar9 = extraout_RBX;
      }
      puVar10 = (undefined1 *)((int)register0x00000020 + -400);
      *(undefined8 *)((int)register0x00000020 + -0x198) = 0x9d791b;
      func_0x00465340(uVar9);
      param_1 = extraout_RAX;
      param_3 = extraout_RCX_03;
      param_2 = extraout_RBX_00;
      param_5 = extraout_RSI;
      param_4 = extraout_RDI_00;
    }
    *(undefined8 *)(puVar10 + 8) = param_1;
    *(undefined8 *)(puVar10 + 0x10) = param_2;
    *(undefined8 *)(puVar10 + 0x18) = param_3;
    *(undefined8 *)(puVar10 + 0x20) = param_4;
    *(undefined8 *)(puVar10 + 0x28) = param_5;
    *(undefined8 *)(puVar10 + -8) = 0x9d793a;
    func_0x00462c60();
    param_1 = *(undefined8 *)(puVar10 + 8);
    param_2 = *(undefined8 *)(puVar10 + 0x10);
    param_3 = *(undefined8 *)(puVar10 + 0x18);
    param_4 = *(undefined8 *)(puVar10 + 0x20);
    param_5 = *(undefined8 *)(puVar10 + 0x28);
    register0x00000020 = (BADSPACEBASE *)puVar10;
  } while( true );
}

