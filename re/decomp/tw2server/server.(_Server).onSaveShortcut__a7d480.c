
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_a7d480(undefined8 param_1,int param_2,undefined8 param_3,undefined8 param_4,
                undefined8 param_5)

{
  byte bVar1;
  int iVar2;
  undefined8 extraout_RAX;
  undefined8 extraout_RAX_00;
  int iVar3;
  undefined8 uVar4;
  undefined8 extraout_RAX_01;
  uint extraout_RCX;
  uint extraout_RCX_00;
  uint uVar5;
  int iVar6;
  undefined8 extraout_RCX_01;
  char extraout_BL;
  uint extraout_RBX;
  uint extraout_RBX_00;
  uint uVar7;
  int iVar8;
  int extraout_RBX_01;
  int extraout_RBX_02;
  undefined1 *unaff_RBP;
  undefined8 extraout_RSI;
  undefined8 extraout_RSI_00;
  undefined8 uVar9;
  undefined8 extraout_RSI_01;
  char extraout_DIL;
  uint extraout_RDI;
  undefined8 extraout_RDI_00;
  undefined8 extraout_R8;
  undefined8 extraout_R8_00;
  undefined8 uVar10;
  int extraout_R9;
  int unaff_R14;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar11 [16];
  
  do {
    if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -0x70)) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
      if (param_2 == 0) {
        return;
      }
      *(int *)((int)register0x00000020 + 0x10) = param_2;
      *(undefined8 *)((int)register0x00000020 + 0x28) = param_5;
      *(undefined8 *)((int)register0x00000020 + 0x20) = param_4;
      *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
      *(undefined8 *)((int)register0x00000020 + 8) = param_1;
      uVar4 = *(undefined8 *)(param_2 + 0xc0);
      uVar9 = *(undefined8 *)(param_2 + 200);
      *(undefined8 *)((int)register0x00000020 + -0xf8) = 0xa7d4f5;
      iVar2 = func_0x00af7480(param_1,uVar4,uVar9);
      if ((extraout_BL == '\0') || (iVar2 == 0)) {
        *(undefined8 *)((int)register0x00000020 + -0x78) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x70) = in_XMM15_Qb;
        uVar4 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xc0);
        uVar9 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 200);
        *(undefined8 *)((int)register0x00000020 + -0xf8) = 0xa7d71a;
        uVar4 = func_0x0040ab80(uVar4,uVar9);
        *(undefined **)((int)register0x00000020 + -0x78) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x70) = uVar4;
        *(undefined8 *)((int)register0x00000020 + -0xf8) = 0xa7d74c;
        auVar11 = func_0x004cc9c0(&UNK_00d1a17f,0x3d,(undefined1 *)((int)register0x00000020 + -0x78)
                                  ,1,1);
        uVar4 = **(undefined8 **)((int)register0x00000020 + 8);
        *(undefined8 *)((int)register0x00000020 + -0xf8) = 0xa7d76b;
        func_0x00530e00(uVar4,auVar11._0_8_,auVar11._8_8_);
        return;
      }
      *(int *)((int)register0x00000020 + -0x80) = iVar2;
      *(undefined8 *)((int)register0x00000020 + -0xf8) = 0xa7d52b;
      func_0x00a7d080(*(undefined8 *)((int)register0x00000020 + 0x18),
                      *(undefined8 *)((int)register0x00000020 + 0x20),
                      *(undefined8 *)((int)register0x00000020 + 0x28));
      *(undefined8 *)((int)register0x00000020 + -0x90) = extraout_RSI;
      *(undefined8 *)((int)register0x00000020 + -0xb8) = extraout_R8;
      if (extraout_DIL == '\0') {
        *(undefined8 *)((int)register0x00000020 + -0x68) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x60) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x58) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x50) = in_XMM15_Qb;
        uVar4 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x80) + 0x50);
        uVar9 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x80) + 0x58);
        *(undefined8 *)((int)register0x00000020 + -0xf8) = 0xa7d66c;
        uVar4 = func_0x0040ab80(uVar4,uVar9);
        *(undefined **)((int)register0x00000020 + -0x68) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x60) = uVar4;
        *(undefined8 *)((int)register0x00000020 + -0xf8) = 0xa7d692;
        uVar4 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x90),
                                *(undefined8 *)((int)register0x00000020 + -0xb8));
        *(undefined **)((int)register0x00000020 + -0x58) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x50) = uVar4;
        *(undefined8 *)((int)register0x00000020 + -0xf8) = 0xa7d6ca;
        auVar11 = func_0x004cc9c0(&UNK_00d1890c,0x3b,(undefined1 *)((int)register0x00000020 + -0x68)
                                  ,2,2);
        uVar4 = **(undefined8 **)((int)register0x00000020 + 8);
        *(undefined8 *)((int)register0x00000020 + -0xf8) = 0xa7d6e9;
        func_0x00530e00(uVar4,auVar11._0_8_,auVar11._8_8_);
        return;
      }
      iVar2 = *(int *)((int)register0x00000020 + -0x80);
      *(uint *)(iVar2 + 0x410) = extraout_RBX;
      *(uint *)(iVar2 + 0x418) = extraout_RCX;
      if (_runtime_writeBarrier == 0) {
        *(undefined8 *)(iVar2 + 0x408) = extraout_RAX;
        uVar4 = extraout_RAX;
        uVar5 = extraout_RCX;
        uVar7 = extraout_RBX;
        uVar9 = extraout_RSI;
        uVar10 = extraout_R8;
      }
      else {
        *(undefined8 *)((int)register0x00000020 + -0xf8) = 0xa7d56f;
        func_0x00464ea0();
        uVar4 = extraout_RAX_00;
        uVar5 = extraout_RCX_00;
        uVar7 = extraout_RBX_00;
        uVar9 = extraout_RSI_00;
        uVar10 = extraout_R8_00;
        iVar2 = extraout_R9;
      }
      *(undefined8 *)((int)register0x00000020 + -0x88) = uVar4;
      *(uint *)((int)register0x00000020 + -0xb0) = uVar7;
      iVar6 = *(int *)(*(int *)((int)register0x00000020 + 0x10) + 0xd0);
      if (0 < iVar6) {
        *(uint *)((int)register0x00000020 + -0xa8) = uVar5;
        uVar9 = *(undefined8 *)(*(int *)((int)register0x00000020 + 8) + 8);
        *(undefined8 *)((int)register0x00000020 + -0xf8) = 0xa7d5b2;
        auVar11 = func_0x007886a0(uVar9,iVar6,uVar4,uVar7,uVar5);
        if (auVar11._0_8_ != 0) {
          uVar4 = **(undefined8 **)((int)register0x00000020 + 8);
          *(undefined8 *)((int)register0x00000020 + -0xf8) = 0xa7d5dc;
          func_0x00530f60(uVar4,&UNK_00cf449d,0x1b,auVar11._0_8_,auVar11._8_8_);
        }
        uVar4 = *(undefined8 *)((int)register0x00000020 + -0x88);
        uVar5 = *(uint *)((int)register0x00000020 + -0xa8);
        uVar7 = *(uint *)((int)register0x00000020 + -0xb0);
        uVar9 = *(undefined8 *)((int)register0x00000020 + -0x90);
        uVar10 = *(undefined8 *)((int)register0x00000020 + -0xb8);
        iVar2 = *(int *)((int)register0x00000020 + -0x80);
      }
      if (0xc < (int)uVar7) {
        uVar7 = 0xc;
      }
      auVar11._8_8_ = uVar7;
      auVar11._0_8_ = uVar4;
      if (uVar7 <= uVar5) {
        *(uint *)((int)register0x00000020 + -0xc0) = uVar7;
        iVar6 = uVar7 << 1;
        *(int *)((int)register0x00000020 + -0xa0) = iVar6;
        *(undefined8 *)((int)register0x00000020 + -0xf8) = 0xa7d62f;
        iVar3 = func_0x0044af40(&UNK_00c42ea0,iVar6,iVar6,0xc,uVar9,uVar10,iVar2);
        iVar2 = *(int *)((int)register0x00000020 + -0xc0);
        uVar5 = *(uint *)((int)register0x00000020 + -0xa0);
        iVar6 = *(int *)((int)register0x00000020 + -0x88);
        iVar8 = 0;
        uVar7 = 0;
        while( true ) {
          if (iVar2 <= iVar8) {
            *(undefined8 *)((int)register0x00000020 + -0xf8) = 0xa7d7f2;
            auVar11 = func_0x0044ee40(0,iVar3,uVar5);
            *(int *)((int)register0x00000020 + -0x98) = auVar11._0_8_;
            *(int *)((int)register0x00000020 + -200) = auVar11._8_8_;
            *(undefined8 *)((int)register0x00000020 + -0x48) = in_XMM15_Qa;
            *(undefined8 *)((int)register0x00000020 + -0x40) = in_XMM15_Qb;
            *(undefined8 *)((int)register0x00000020 + -0x38) = in_XMM15_Qa;
            *(undefined8 *)((int)register0x00000020 + -0x30) = in_XMM15_Qb;
            *(undefined8 *)((int)register0x00000020 + -0x28) = in_XMM15_Qa;
            *(undefined8 *)((int)register0x00000020 + -0x20) = in_XMM15_Qb;
            *(undefined8 *)((int)register0x00000020 + -0x18) = in_XMM15_Qa;
            *(undefined8 *)((int)register0x00000020 + -0x10) = in_XMM15_Qb;
            uVar4 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x80) + 0x50);
            uVar9 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x80) + 0x58);
            *(undefined8 *)((int)register0x00000020 + -0xf8) = 0xa7d838;
            uVar4 = func_0x0040ab80(uVar4,uVar9);
            *(undefined **)((int)register0x00000020 + -0x48) = &UNK_00c42c20;
            *(undefined8 *)((int)register0x00000020 + -0x40) = uVar4;
            *(undefined8 *)((int)register0x00000020 + -0xf8) = 0xa7d859;
            uVar4 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0xb0));
            *(undefined **)((int)register0x00000020 + -0x38) = &UNK_00c42360;
            *(undefined8 *)((int)register0x00000020 + -0x30) = uVar4;
            *(undefined8 *)((int)register0x00000020 + -0xf8) = 0xa7d87f;
            uVar4 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x98),
                                    *(undefined8 *)((int)register0x00000020 + -200));
            *(undefined **)((int)register0x00000020 + -0x28) = &UNK_00c42c20;
            *(undefined8 *)((int)register0x00000020 + -0x20) = uVar4;
            *(undefined8 *)((int)register0x00000020 + -0xf8) = 0xa7d8a5;
            uVar4 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x90),
                                    *(undefined8 *)((int)register0x00000020 + -0xb8));
            *(undefined **)((int)register0x00000020 + -0x18) = &UNK_00c42c20;
            *(undefined8 *)((int)register0x00000020 + -0x10) = uVar4;
            *(undefined8 *)((int)register0x00000020 + -0xf8) = 0xa7d8dd;
            auVar11 = func_0x004cc9c0(&UNK_00d20d19,0x46,
                                      (undefined1 *)((int)register0x00000020 + -0x48),4,4);
            uVar4 = **(undefined8 **)((int)register0x00000020 + 8);
            *(undefined8 *)((int)register0x00000020 + -0xf8) = 0xa7d8f6;
            func_0x00530e00(uVar4,auVar11._0_8_,auVar11._8_8_);
            return;
          }
          bVar1 = *(byte *)(iVar8 + iVar6);
          if (uVar5 <= uVar7) goto LAB_00a7d911;
          *(undefined *)(iVar3 + uVar7) = (&UNK_00cde343)[bVar1 >> 4];
          if (uVar5 <= uVar7 + 1) break;
          *(undefined *)(uVar7 + 1 + iVar3) = (&UNK_00cde343)[bVar1 & 0xf];
          iVar8 = iVar8 + 1;
          uVar7 = uVar7 + 2;
        }
        *(undefined8 *)((int)register0x00000020 + -0xf8) = 0xa7d911;
        func_0x00465340(uVar7 + 1,iVar8,uVar5);
        iVar8 = extraout_RBX_01;
        uVar7 = extraout_RDI;
LAB_00a7d911:
        *(undefined8 *)((int)register0x00000020 + -0xf8) = 0xa7d91c;
        auVar11 = func_0x00465340(uVar7,iVar8,uVar5);
      }
      *(undefined8 *)((int)register0x00000020 + -0xf8) = 0xa7d927;
      func_0x004653c0(auVar11._0_8_,auVar11._8_8_,auVar11._8_8_);
      register0x00000020 = (BADSPACEBASE *)((int)register0x00000020 + -0xf0);
      param_1 = extraout_RAX_01;
      param_3 = extraout_RCX_01;
      param_2 = extraout_RBX_02;
      param_5 = extraout_RSI_01;
      param_4 = extraout_RDI_00;
    }
    *(undefined8 *)((int)register0x00000020 + 8) = param_1;
    *(int *)((int)register0x00000020 + 0x10) = param_2;
    *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
    *(undefined8 *)((int)register0x00000020 + 0x20) = param_4;
    *(undefined8 *)((int)register0x00000020 + 0x28) = param_5;
    *(undefined8 *)((int)register0x00000020 + -8) = 0xa7d946;
    func_0x00462c60();
    param_1 = *(undefined8 *)((int)register0x00000020 + 8);
    param_2 = *(int *)((int)register0x00000020 + 0x10);
    param_3 = *(undefined8 *)((int)register0x00000020 + 0x18);
    param_4 = *(undefined8 *)((int)register0x00000020 + 0x20);
    param_5 = *(undefined8 *)((int)register0x00000020 + 0x28);
  } while( true );
}

