
/* WARNING: Removing unreachable block (ram,0x009f0c3f) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_9f03e0(undefined8 param_1,int param_2,undefined8 param_3,undefined8 param_4,
                undefined8 param_5)

{
  undefined8 uVar1;
  char cVar2;
  int iVar4;
  undefined8 extraout_RAX;
  int iVar5;
  uint uVar6;
  undefined8 uVar7;
  byte bVar3;
  undefined8 extraout_RAX_00;
  undefined8 extraout_RAX_01;
  undefined8 uVar8;
  uint uVar9;
  undefined8 extraout_RAX_02;
  undefined4 extraout_ECX;
  uint uVar10;
  int iVar11;
  uint extraout_RCX;
  undefined8 extraout_RCX_00;
  undefined8 extraout_RCX_01;
  undefined8 extraout_RCX_02;
  undefined *puVar12;
  uint extraout_RCX_03;
  uint extraout_RCX_04;
  uint extraout_RCX_05;
  undefined8 extraout_RCX_06;
  int iVar13;
  char extraout_BL;
  undefined8 extraout_RBX;
  undefined8 extraout_RBX_00;
  undefined8 extraout_RBX_01;
  int extraout_RBX_02;
  int extraout_RBX_03;
  int extraout_RBX_04;
  int extraout_RBX_05;
  int extraout_RBX_06;
  int extraout_RBX_07;
  undefined1 *puVar14;
  undefined1 *unaff_RBP;
  undefined8 extraout_RSI;
  undefined8 extraout_RSI_00;
  undefined8 extraout_RSI_01;
  undefined8 extraout_RSI_02;
  undefined8 extraout_RSI_03;
  uint uVar15;
  undefined8 extraout_RSI_04;
  undefined8 extraout_RSI_05;
  uint extraout_RSI_06;
  undefined8 extraout_RSI_07;
  char extraout_DIL;
  undefined8 extraout_RDI;
  int extraout_R8;
  int extraout_R8_00;
  uint uVar16;
  uint extraout_R9;
  uint extraout_R9_00;
  int iVar17;
  uint extraout_R10;
  uint uVar18;
  int unaff_R14;
  bool bVar19;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar20 [16];
  undefined1 auVar21 [16];
  undefined1 auVar22 [16];
  
  do {
    puVar14 = (undefined1 *)register0x00000020;
    if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -0x1e0)) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
      if (param_2 == 0) {
        return;
      }
      *(undefined8 *)((int)register0x00000020 + 8) = param_1;
      *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
      *(undefined8 *)((int)register0x00000020 + 0x28) = param_5;
      *(undefined8 *)((int)register0x00000020 + 0x20) = param_4;
      uVar7 = *(undefined8 *)(param_2 + 0xc0);
      uVar8 = *(undefined8 *)(param_2 + 200);
      *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f0450;
      iVar4 = func_0x00af7480(param_1,uVar7,uVar8);
      if ((extraout_BL == '\0') || (iVar4 == 0)) {
        return;
      }
      *(int *)((int)register0x00000020 + -0x1a8) = iVar4;
      *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f048e;
      func_0x009eada0(*(undefined8 *)((int)register0x00000020 + 0x18),
                      *(undefined8 *)((int)register0x00000020 + 0x20),
                      *(undefined8 *)((int)register0x00000020 + 0x28));
      if (extraout_DIL == '\0') {
        *(undefined8 *)((int)register0x00000020 + -0x160) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x158) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x150) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x148) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x140) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x138) = in_XMM15_Qb;
        uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x1a8) + 0x50);
        uVar8 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x1a8) + 0x58);
        *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f053d;
        uVar7 = func_0x0040ab80(uVar7,uVar8);
        *(undefined **)((int)register0x00000020 + -0x160) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x158) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f0565;
        uVar7 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + 0x20));
        *(undefined **)((int)register0x00000020 + -0x150) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x148) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f0599;
        uVar7 = func_0x0040ac20(*(undefined8 *)((int)register0x00000020 + 0x18),
                                *(undefined8 *)((int)register0x00000020 + 0x20),
                                *(undefined8 *)((int)register0x00000020 + 0x28));
        *(undefined **)((int)register0x00000020 + -0x140) = &UNK_00c40180;
        *(undefined8 *)((int)register0x00000020 + -0x138) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f05d1;
        auVar20 = func_0x004cc9c0(&UNK_00d22bed,0x48,
                                  (undefined1 *)((int)register0x00000020 + -0x160),3,3);
        uVar7 = **(undefined8 **)((int)register0x00000020 + 8);
        *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f05f0;
        func_0x00530e00(uVar7,auVar20._0_8_,auVar20._8_8_);
        return;
      }
      *(undefined8 *)((int)register0x00000020 + -0x208) = extraout_RBX;
      *(undefined8 *)((int)register0x00000020 + -0x1b0) = extraout_RAX;
      *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f04b5;
      iVar5 = func_0x009eaf40(*(undefined8 *)((int)register0x00000020 + 8),extraout_RAX,extraout_RBX
                              ,extraout_ECX);
      puVar14 = (undefined1 *)((int)register0x00000020 + -0x260);
      iVar4 = *(int *)((int)register0x00000020 + -0x208);
      if ((iVar4 == 0) && (iVar5 != 0)) {
        uVar7 = *(undefined8 *)(iVar5 + 0x50);
        iVar4 = *(int *)(iVar5 + 0x58);
      }
      else {
        uVar7 = *(undefined8 *)((int)register0x00000020 + -0x1b0);
      }
      *(int *)((int)register0x00000020 + -0x1c8) = iVar5;
      *(int *)((int)register0x00000020 + -0x208) = iVar4;
      *(undefined8 *)((int)register0x00000020 + -0x1b0) = uVar7;
      iVar13 = *(int *)((int)register0x00000020 + -0x1a8);
      iVar5 = *(int *)(iVar13 + 0x430);
      *(int *)((int)register0x00000020 + -0x1d0) = iVar5;
      uVar10 = 0;
      while( true ) {
        bVar19 = SBORROW8(uVar10,iVar5);
        iVar11 = uVar10 - iVar5;
        if (iVar5 <= (int)uVar10) break;
        uVar18 = *(uint *)(iVar13 + 0x430);
        if (uVar18 <= uVar10) goto LAB_009f115d;
        iVar17 = uVar10 * 0x60;
        iVar11 = *(int *)(*(int *)(iVar13 + 0x428) + 8 + iVar17);
        uVar8 = *(undefined8 *)(*(int *)(iVar13 + 0x428) + iVar17);
        if (iVar4 == iVar11) {
          *(uint *)((int)register0x00000020 + -0x1f8) = uVar10;
          *(int *)((int)register0x00000020 + -0x1d8) = iVar17;
          *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f067a;
          cVar2 = func_0x004029c0(uVar8,uVar7,iVar11);
          if (cVar2 != '\0') {
            iVar4 = *(int *)((int)register0x00000020 + -0x1a8);
            uVar10 = *(uint *)(iVar4 + 0x438);
            uVar18 = *(uint *)(iVar4 + 0x430);
            iVar5 = *(int *)(iVar4 + 0x428);
            uVar6 = *(uint *)((int)register0x00000020 + -0x1f8);
            auVar20._8_8_ = iVar5;
            auVar20._0_8_ = uVar6;
            if (uVar10 < uVar6) goto LAB_009f1155;
            uVar9 = uVar6 + 1;
            if (uVar18 < uVar9) goto LAB_009f114d;
            uVar9 = uVar18 - 1;
            *(uint *)((int)register0x00000020 + -0x1e0) = uVar9;
            uVar15 = *(uint *)((int)register0x00000020 + -0x1d8);
            iVar11 = uVar18 - uVar6;
            iVar13 = ((int)-((uVar10 - uVar6) + -1) >> 0x3f & uVar15 + 0x60) + iVar5;
            if (uVar10 < uVar9) {
              *(int *)((int)register0x00000020 + -0x198) = iVar13;
              *(int *)((int)register0x00000020 + -0x1e8) = iVar11;
              *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f073b;
              iVar5 = func_0x0044b020(&UNK_00cb4580,iVar5,uVar6);
              iVar13 = *(int *)((int)register0x00000020 + -0x198);
              uVar9 = *(uint *)((int)register0x00000020 + -0x1e0);
              iVar4 = *(int *)((int)register0x00000020 + -0x1a8);
              uVar15 = *(uint *)((int)register0x00000020 + -0x1d8);
              uVar6 = *(uint *)((int)register0x00000020 + -0x1f8);
              iVar11 = *(int *)((int)register0x00000020 + -0x1e8);
              uVar10 = extraout_RCX;
            }
            auVar22._8_8_ = iVar5;
            auVar22._0_8_ = uVar6;
            if (uVar9 < uVar6) goto LAB_009f1145;
            *(int *)((int)register0x00000020 + -0x198) = iVar5;
            *(uint *)((int)register0x00000020 + -0x1d8) = uVar10;
            *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f07ab;
            func_0x00413960(&UNK_00cb4580,iVar5 + ((int)(uVar6 - uVar10) >> 0x3f & uVar15),
                            iVar11 + -1,iVar13,iVar11 + -1,iVar4);
            iVar4 = *(int *)((int)register0x00000020 + -0x1a8);
            *(undefined8 *)(iVar4 + 0x430) = *(undefined8 *)((int)register0x00000020 + -0x1e0);
            *(undefined8 *)(iVar4 + 0x438) = *(undefined8 *)((int)register0x00000020 + -0x1d8);
            if (_runtime_writeBarrier == 0) {
              *(undefined8 *)(iVar4 + 0x428) = *(undefined8 *)((int)register0x00000020 + -0x198);
              bVar19 = SBORROW8(*(int *)((int)register0x00000020 + -0x1f8),
                                *(int *)((int)register0x00000020 + -0x1d0));
              iVar11 = *(int *)((int)register0x00000020 + -0x1f8) -
                       *(int *)((int)register0x00000020 + -0x1d0);
            }
            else {
              *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f080f;
              func_0x00464fc0();
              bVar19 = SBORROW8(*(int *)((int)register0x00000020 + -0x1f8),
                                *(int *)((int)register0x00000020 + -0x1d0));
              iVar11 = *(int *)((int)register0x00000020 + -0x1f8) -
                       *(int *)((int)register0x00000020 + -0x1d0);
            }
            iVar13 = *(int *)((int)register0x00000020 + -0x1a8);
            break;
          }
          uVar10 = *(uint *)((int)register0x00000020 + -0x1f8);
          uVar7 = *(undefined8 *)((int)register0x00000020 + -0x1b0);
          iVar4 = *(int *)((int)register0x00000020 + -0x208);
          iVar13 = *(int *)((int)register0x00000020 + -0x1a8);
          iVar5 = *(int *)((int)register0x00000020 + -0x1d0);
        }
        uVar10 = uVar10 + 1;
      }
      if (bVar19 == iVar11 < 0) {
        *(undefined8 *)((int)register0x00000020 + -0x180) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x178) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x170) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x168) = in_XMM15_Qb;
        uVar7 = *(undefined8 *)(iVar13 + 0x50);
        uVar8 = *(undefined8 *)(iVar13 + 0x58);
        *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f0865;
        uVar7 = func_0x0040ab80(uVar7,uVar8);
        *(undefined **)((int)register0x00000020 + -0x180) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x178) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f088e;
        uVar7 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x1b0),
                                *(undefined8 *)((int)register0x00000020 + -0x208));
        *(undefined **)((int)register0x00000020 + -0x170) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x168) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f08c6;
        auVar20 = func_0x004cc9c0(&UNK_00d30077,0x56,
                                  (undefined1 *)((int)register0x00000020 + -0x180),2,2);
        uVar7 = **(undefined8 **)((int)register0x00000020 + 8);
        *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f08e5;
        func_0x00530e00(uVar7,auVar20._0_8_,auVar20._8_8_);
        iVar13 = *(int *)((int)register0x00000020 + -0x1a8);
      }
      *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f0909;
      func_0x009ec240(*(undefined8 *)((int)register0x00000020 + 8),iVar13,&UNK_00cd5d44,9);
      *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f091b;
      func_0x00766620(*(undefined8 *)((int)register0x00000020 + -0x1b0),
                      *(undefined8 *)((int)register0x00000020 + -0x208));
      *(undefined8 *)((int)register0x00000020 + -0xe8) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0xe0) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0xe0) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0xd8) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0xd0) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -200) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0xc0) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0xb8) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0xb0) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0xa8) = in_XMM15_Qb;
      *(undefined1 *)((int)register0x00000020 + -0xe8) = 0x73;
      *(undefined8 *)((int)register0x00000020 + -0xd8) = extraout_RAX_00;
      *(undefined8 *)((int)register0x00000020 + -0xd0) = extraout_RBX_00;
      *(undefined8 *)((int)register0x00000020 + -200) = extraout_RCX_00;
      *(undefined8 *)((int)register0x00000020 + -0xa0) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0x98) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0x98) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0x90) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0x88) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0x80) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0x78) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0x70) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0x68) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0x60) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0xa0) =
           *(undefined8 *)((int)register0x00000020 + -0xe8);
      *(undefined8 *)((int)register0x00000020 + -0x98) =
           *(undefined8 *)((int)register0x00000020 + -0xe0);
      *(undefined8 *)((int)register0x00000020 + -0x90) =
           *(undefined8 *)((int)register0x00000020 + -0xd8);
      *(undefined8 *)((int)register0x00000020 + -0x88) =
           *(undefined8 *)((int)register0x00000020 + -0xd0);
      *(undefined8 *)((int)register0x00000020 + -0x80) =
           *(undefined8 *)((int)register0x00000020 + -200);
      *(undefined8 *)((int)register0x00000020 + -0x78) =
           *(undefined8 *)((int)register0x00000020 + -0xc0);
      *(undefined8 *)((int)register0x00000020 + -0x70) =
           *(undefined8 *)((int)register0x00000020 + -0xb8);
      *(undefined4 *)((int)register0x00000020 + -0x68) =
           *(undefined4 *)((int)register0x00000020 + -0xb0);
      *(undefined4 *)((int)register0x00000020 + -100) =
           *(undefined4 *)((int)register0x00000020 + -0xac);
      *(undefined4 *)((int)register0x00000020 + -0x60) =
           *(undefined4 *)((int)register0x00000020 + -0xa8);
      *(undefined4 *)((int)register0x00000020 + -0x5c) =
           *(undefined4 *)((int)register0x00000020 + -0xa4);
      uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x1a8) + 0x10);
      *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f0a14;
      bVar3 = func_0x009eb220(*(undefined8 *)((int)register0x00000020 + 8),uVar7,
                              *(int *)((int)register0x00000020 + -0x1a8),0x29,
                              (undefined1 *)((int)register0x00000020 + -0xa0),1,1);
      iVar4 = *(int *)((int)register0x00000020 + -0x1c8);
      uVar7 = extraout_RSI;
      if (iVar4 == 0) {
        bVar19 = false;
LAB_009f0a60:
        uVar10 = (uint)bVar3;
        if (bVar19) {
          *(uint *)((int)register0x00000020 + -0x218) = uVar10;
          *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f0a8d;
          func_0x009ec240(*(undefined8 *)((int)register0x00000020 + 8),iVar4,&UNK_00cd997f,0xc);
          uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x1a8) + 0x50);
          uVar8 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x1a8) + 0x58);
          *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f0aa5;
          func_0x00766620(uVar7,uVar8);
          *(undefined8 *)((int)register0x00000020 + -0x130) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x128) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x128) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x120) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x118) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x110) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x108) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x100) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0xf8) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0xf0) = in_XMM15_Qb;
          *(undefined1 *)((int)register0x00000020 + -0x130) = 0x73;
          *(undefined8 *)((int)register0x00000020 + -0x120) = extraout_RAX_01;
          *(undefined8 *)((int)register0x00000020 + -0x118) = extraout_RBX_01;
          *(undefined8 *)((int)register0x00000020 + -0x110) = extraout_RCX_01;
          *(undefined8 *)((int)register0x00000020 + -0xa0) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x98) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x98) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x90) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x88) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x80) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x78) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x70) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x68) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x60) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0xa0) =
               *(undefined8 *)((int)register0x00000020 + -0x130);
          *(undefined8 *)((int)register0x00000020 + -0x98) =
               *(undefined8 *)((int)register0x00000020 + -0x128);
          *(undefined8 *)((int)register0x00000020 + -0x90) =
               *(undefined8 *)((int)register0x00000020 + -0x120);
          *(undefined8 *)((int)register0x00000020 + -0x88) =
               *(undefined8 *)((int)register0x00000020 + -0x118);
          *(undefined8 *)((int)register0x00000020 + -0x80) =
               *(undefined8 *)((int)register0x00000020 + -0x110);
          *(undefined8 *)((int)register0x00000020 + -0x78) =
               *(undefined8 *)((int)register0x00000020 + -0x108);
          *(undefined8 *)((int)register0x00000020 + -0x70) =
               *(undefined8 *)((int)register0x00000020 + -0x100);
          *(undefined4 *)((int)register0x00000020 + -0x68) =
               *(undefined4 *)((int)register0x00000020 + -0xf8);
          *(undefined4 *)((int)register0x00000020 + -100) =
               *(undefined4 *)((int)register0x00000020 + -0xf4);
          *(undefined4 *)((int)register0x00000020 + -0x60) =
               *(undefined4 *)((int)register0x00000020 + -0xf0);
          *(undefined4 *)((int)register0x00000020 + -0x5c) =
               *(undefined4 *)((int)register0x00000020 + -0xec);
          uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x1c8) + 0x10);
          *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f0b9e;
          cVar2 = func_0x009eb220(*(undefined8 *)((int)register0x00000020 + 8),uVar7,
                                  *(int *)((int)register0x00000020 + -0x1c8),0x29,
                                  (undefined1 *)((int)register0x00000020 + -0xa0),1,1);
          if (cVar2 == '\0') {
            iVar4 = *(int *)((int)register0x00000020 + -0x1c8);
            uVar10 = *(uint *)((int)register0x00000020 + -0x218);
          }
          else {
            uVar10 = *(int *)((int)register0x00000020 + -0x218) + 1;
            iVar4 = *(int *)((int)register0x00000020 + -0x1c8);
          }
          uVar7 = extraout_RSI_00;
        }
        *(uint *)((int)register0x00000020 + -0x218) = uVar10;
        if (iVar4 == 0) {
          iVar5 = *(int *)((int)register0x00000020 + 8);
          iVar13 = *(int *)(iVar5 + 8);
          if (iVar13 != 0) {
            uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x1a8) + 0x50);
            uVar8 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x1a8) + 0x58);
            *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f0c1a;
            cVar2 = func_0x00780cc0(iVar13,*(undefined8 *)((int)register0x00000020 + -0x1b0),
                                    *(undefined8 *)((int)register0x00000020 + -0x208),uVar7,uVar8);
            if (extraout_RBX_02 == 0) {
              iVar4 = 0;
              uVar7 = extraout_RSI_01;
              iVar5 = extraout_R8;
              if (cVar2 == '\0') {
                uVar8 = 0x3c;
                puVar12 = &UNK_00d19929;
              }
              else {
                uVar8 = 0x3f;
                puVar12 = &UNK_00d1bf2b;
              }
            }
            else {
              *(int *)((int)register0x00000020 + -0x1f0) = extraout_RBX_02;
              *(undefined8 *)((int)register0x00000020 + -400) = in_XMM15_Qa;
              *(undefined8 *)((int)register0x00000020 + -0x188) = in_XMM15_Qb;
              uVar7 = *(undefined8 *)(extraout_RBX_02 + 8);
              *(undefined8 *)((int)register0x00000020 + -0x1a0) = extraout_RCX_02;
              *(undefined8 *)((int)register0x00000020 + -400) = uVar7;
              *(undefined8 *)((int)register0x00000020 + -0x188) = extraout_RCX_02;
              *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f0c7b;
              auVar20 = func_0x004cc9c0(&UNK_00cf305e,0x1a,
                                        (undefined1 *)((int)register0x00000020 + -400),1,1);
              *(int *)((int)register0x00000020 + -0x1c0) = auVar20._0_8_;
              *(int *)((int)register0x00000020 + -0x220) = auVar20._8_8_;
              *(undefined8 *)((int)register0x00000020 + -0x160) = in_XMM15_Qa;
              *(undefined8 *)((int)register0x00000020 + -0x158) = in_XMM15_Qb;
              *(undefined8 *)((int)register0x00000020 + -0x150) = in_XMM15_Qa;
              *(undefined8 *)((int)register0x00000020 + -0x148) = in_XMM15_Qb;
              *(undefined8 *)((int)register0x00000020 + -0x140) = in_XMM15_Qa;
              *(undefined8 *)((int)register0x00000020 + -0x138) = in_XMM15_Qb;
              uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x1a8) + 0x50);
              uVar8 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x1a8) + 0x58);
              *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f0cbe;
              uVar7 = func_0x0040ab80(uVar7,uVar8);
              *(undefined **)((int)register0x00000020 + -0x160) = &UNK_00c42c20;
              *(undefined8 *)((int)register0x00000020 + -0x158) = uVar7;
              *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f0ce7;
              uVar7 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x1b0),
                                      *(undefined8 *)((int)register0x00000020 + -0x208));
              *(undefined **)((int)register0x00000020 + -0x150) = &UNK_00c42c20;
              *(undefined8 *)((int)register0x00000020 + -0x148) = uVar7;
              uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x1a8) + 0x58);
              uVar8 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x1a8) + 0x50);
              *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f0d13;
              uVar7 = func_0x0040ab80(uVar8,uVar7);
              *(undefined **)((int)register0x00000020 + -0x140) = &UNK_00c42c20;
              *(undefined8 *)((int)register0x00000020 + -0x138) = uVar7;
              *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f0d4b;
              auVar20 = func_0x004cc9c0(&UNK_00d31ebd,0x58,
                                        (undefined1 *)((int)register0x00000020 + -0x160),3,3);
              uVar7 = **(undefined8 **)((int)register0x00000020 + 8);
              *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f0d71;
              func_0x00530f60(uVar7,auVar20._0_8_,auVar20._8_8_,
                              *(undefined8 *)((int)register0x00000020 + -0x1f0),
                              *(undefined8 *)((int)register0x00000020 + -0x1a0));
              uVar8 = *(undefined8 *)((int)register0x00000020 + -0x220);
              puVar12 = *(undefined **)((int)register0x00000020 + -0x1c0);
              iVar4 = extraout_RBX_03;
              uVar7 = extraout_RSI_02;
              iVar5 = extraout_R8_00;
            }
            goto LAB_009f0da0;
          }
        }
        else {
          iVar5 = *(int *)((int)register0x00000020 + 8);
        }
        uVar8 = 0;
        puVar12 = (undefined *)0x0;
LAB_009f0da0:
        *(undefined8 *)((int)register0x00000020 + -0x220) = uVar8;
        *(undefined **)((int)register0x00000020 + -0x1c0) = puVar12;
        *(undefined1 **)((int)register0x00000020 + -0x270) = unaff_RBP;
        *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f0dcf;
        func_0x00465630(uVar8,iVar4,puVar12,(undefined1 *)((int)register0x00000020 + -0x88),uVar7,
                        iVar5);
        uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x1a8) + 0x50);
        uVar8 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x1a8) + 0x58);
        *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f0deb;
        uVar7 = func_0x0040ab80(uVar7,uVar8);
        *(undefined **)((int)register0x00000020 + -0x58) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x50) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f0e14;
        uVar7 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x1b0),
                                *(undefined8 *)((int)register0x00000020 + -0x208));
        *(undefined **)((int)register0x00000020 + -0x48) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x40) = uVar7;
        *(undefined **)((int)register0x00000020 + -0x38) = &UNK_00c40d60;
        *(undefined **)((int)register0x00000020 + -0x30) =
             &runtime_staticuint64s + (uint)(*(int *)((int)register0x00000020 + -0x1c8) != 0) * 8;
        *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f0e68;
        uVar7 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x218));
        *(undefined **)((int)register0x00000020 + -0x28) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x20) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f0e91;
        uVar7 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x1c0),
                                *(undefined8 *)((int)register0x00000020 + -0x220));
        *(undefined **)((int)register0x00000020 + -0x18) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x10) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f0ec9;
        auVar20 = func_0x004cc9c0(&UNK_00d28543,0x4e,(undefined1 *)((int)register0x00000020 + -0x58)
                                  ,5,5);
        uVar7 = **(undefined8 **)((int)register0x00000020 + 8);
        *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f0ee8;
        func_0x00530e00(uVar7,auVar20._0_8_,auVar20._8_8_);
        return;
      }
      *(byte *)((int)register0x00000020 + -0x221) = bVar3;
      uVar8 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x1a8) + 0x50);
      *(undefined8 *)((int)register0x00000020 + -0x1b8) = uVar8;
      iVar5 = *(int *)(*(int *)((int)register0x00000020 + -0x1a8) + 0x58);
      *(int *)((int)register0x00000020 + -0x210) = iVar5;
      iVar13 = *(int *)(iVar4 + 0x430);
      *(int *)((int)register0x00000020 + -0x1d0) = iVar13;
      uVar10 = 0;
LAB_009f0f00:
      bVar19 = SBORROW8(uVar10,iVar13);
      iVar11 = uVar10 - iVar13;
      if (iVar13 <= (int)uVar10) {
LAB_009f1116:
        bVar19 = bVar19 != iVar11 < 0;
        goto LAB_009f0a60;
      }
      uVar18 = *(uint *)(iVar4 + 0x430);
      if (uVar18 <= uVar10) goto LAB_009f1136;
      uVar18 = uVar10 * 0x60;
      iVar11 = *(int *)(*(int *)(iVar4 + 0x428) + 8 + uVar18);
      uVar1 = *(undefined8 *)(*(int *)(iVar4 + 0x428) + uVar18);
      if (iVar11 != iVar5) {
LAB_009f0ef8:
        uVar10 = uVar10 + 1;
        goto LAB_009f0f00;
      }
      *(uint *)((int)register0x00000020 + -0x200) = uVar10;
      *(uint *)((int)register0x00000020 + -0x1d8) = uVar18;
      *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f0f5a;
      cVar2 = func_0x004029c0(uVar1,uVar8,iVar11);
      if (cVar2 == '\0') {
        bVar3 = *(byte *)((int)register0x00000020 + -0x221);
        uVar10 = *(uint *)((int)register0x00000020 + -0x200);
        iVar4 = *(int *)((int)register0x00000020 + -0x1c8);
        uVar8 = *(undefined8 *)((int)register0x00000020 + -0x1b8);
        iVar5 = *(int *)((int)register0x00000020 + -0x210);
        iVar13 = *(int *)((int)register0x00000020 + -0x1d0);
        uVar7 = extraout_RSI_03;
        goto LAB_009f0ef8;
      }
      iVar4 = *(int *)((int)register0x00000020 + -0x1c8);
      uVar10 = *(uint *)(iVar4 + 0x438);
      uVar6 = *(uint *)(iVar4 + 0x430);
      iVar5 = *(int *)(iVar4 + 0x428);
      uVar9 = *(uint *)((int)register0x00000020 + -0x200);
      auVar21._8_8_ = iVar5;
      auVar21._0_8_ = uVar9;
      if (uVar9 <= uVar10) {
        uVar15 = uVar9 + 1;
        if (uVar15 <= uVar6) {
          uVar15 = uVar6 - 1;
          *(uint *)((int)register0x00000020 + -0x1e0) = uVar15;
          uVar16 = *(uint *)((int)register0x00000020 + -0x1d8);
          iVar11 = uVar6 - uVar9;
          iVar13 = ((int)-((uVar10 - uVar9) + -1) >> 0x3f & uVar16 + 0x60) + iVar5;
          if (uVar10 < uVar15) {
            *(int *)((int)register0x00000020 + -0x198) = iVar13;
            *(int *)((int)register0x00000020 + -0x1e8) = iVar11;
            *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f1025;
            iVar5 = func_0x0044b020(&UNK_00cb4580,iVar5,uVar9);
            iVar13 = *(int *)((int)register0x00000020 + -0x198);
            uVar15 = *(uint *)((int)register0x00000020 + -0x1e0);
            iVar4 = *(int *)((int)register0x00000020 + -0x1c8);
            uVar16 = *(uint *)((int)register0x00000020 + -0x1d8);
            uVar9 = *(uint *)((int)register0x00000020 + -0x200);
            iVar11 = *(int *)((int)register0x00000020 + -0x1e8);
            uVar10 = extraout_RCX_03;
          }
          if (uVar9 <= uVar15) {
            *(uint *)((int)register0x00000020 + -0x1d8) = uVar10;
            *(int *)((int)register0x00000020 + -0x198) = iVar5;
            *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f1095;
            func_0x00413960(&UNK_00cb4580,iVar5 + ((int)(uVar9 - uVar10) >> 0x3f & uVar16),
                            iVar11 + -1,iVar13);
            iVar4 = *(int *)((int)register0x00000020 + -0x1c8);
            *(undefined8 *)(iVar4 + 0x430) = *(undefined8 *)((int)register0x00000020 + -0x1e0);
            *(undefined8 *)(iVar4 + 0x438) = *(undefined8 *)((int)register0x00000020 + -0x1d8);
            if (_runtime_writeBarrier == 0) {
              *(undefined8 *)(iVar4 + 0x428) = *(undefined8 *)((int)register0x00000020 + -0x198);
              bVar19 = SBORROW8(*(int *)((int)register0x00000020 + -0x200),
                                *(int *)((int)register0x00000020 + -0x1d0));
              iVar11 = *(int *)((int)register0x00000020 + -0x200) -
                       *(int *)((int)register0x00000020 + -0x1d0);
              uVar7 = extraout_RSI_04;
            }
            else {
              *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f10f9;
              func_0x00464fc0();
              bVar19 = SBORROW8(*(int *)((int)register0x00000020 + -0x200),
                                *(int *)((int)register0x00000020 + -0x1d0));
              iVar11 = *(int *)((int)register0x00000020 + -0x200) -
                       *(int *)((int)register0x00000020 + -0x1d0);
              iVar4 = extraout_RBX_04;
              uVar7 = extraout_RSI_05;
            }
            bVar3 = *(byte *)((int)register0x00000020 + -0x221);
            goto LAB_009f1116;
          }
          *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f1126;
          func_0x00465400(uVar9,iVar5,uVar15,uVar10,uVar15,iVar4);
          uVar15 = extraout_R9;
        }
        *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f112e;
        auVar21 = func_0x00465400(uVar15);
      }
      *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f1136;
      func_0x004653c0(auVar21._0_8_,auVar21._8_8_,auVar21._0_8_);
      uVar10 = extraout_RCX_04;
      iVar4 = extraout_RBX_05;
LAB_009f1136:
      *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f1145;
      auVar22 = func_0x00465340(uVar10,iVar4,uVar18);
      uVar9 = extraout_RSI_06;
LAB_009f1145:
      *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f114d;
      func_0x00465400(auVar22._0_8_,auVar22._8_8_,uVar9);
      uVar9 = extraout_R9_00;
LAB_009f114d:
      *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f1155;
      auVar20 = func_0x00465400(uVar9);
LAB_009f1155:
      *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f115d;
      func_0x004653c0(auVar20._0_8_,auVar20._8_8_,auVar20._0_8_);
      uVar10 = extraout_RCX_05;
      iVar4 = extraout_RBX_06;
      uVar18 = extraout_R10;
LAB_009f115d:
      *(undefined8 *)((int)register0x00000020 + -0x268) = 0x9f1168;
      func_0x00465340(uVar10,iVar4,uVar18);
      param_1 = extraout_RAX_02;
      param_3 = extraout_RCX_06;
      param_2 = extraout_RBX_07;
      param_5 = extraout_RSI_07;
      param_4 = extraout_RDI;
    }
    *(undefined8 *)(puVar14 + 8) = param_1;
    *(int *)(puVar14 + 0x10) = param_2;
    *(undefined8 *)(puVar14 + 0x18) = param_3;
    *(undefined8 *)(puVar14 + 0x20) = param_4;
    *(undefined8 *)(puVar14 + 0x28) = param_5;
    *(undefined8 *)(puVar14 + -8) = 0x9f1187;
    func_0x00462c60();
    param_1 = *(undefined8 *)(puVar14 + 8);
    param_2 = *(int *)(puVar14 + 0x10);
    param_3 = *(undefined8 *)(puVar14 + 0x18);
    param_4 = *(undefined8 *)(puVar14 + 0x20);
    param_5 = *(undefined8 *)(puVar14 + 0x28);
    register0x00000020 = (BADSPACEBASE *)puVar14;
  } while( true );
}

