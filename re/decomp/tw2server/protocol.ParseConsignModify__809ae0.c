
void func_809ae0(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  byte bVar1;
  int iVar2;
  undefined8 extraout_RAX;
  int iVar3;
  int iVar4;
  undefined8 uVar5;
  undefined8 extraout_RAX_00;
  uint extraout_RCX;
  undefined8 extraout_RCX_00;
  uint extraout_RBX;
  uint uVar6;
  int iVar7;
  undefined8 extraout_RBX_00;
  int extraout_RBX_01;
  int extraout_RBX_02;
  undefined8 extraout_RBX_03;
  undefined1 *puVar8;
  undefined8 unaff_RBP;
  uint extraout_RSI;
  uint extraout_RSI_00;
  uint uVar9;
  uint extraout_RDI;
  uint uVar10;
  uint extraout_R8;
  uint extraout_R8_00;
  int unaff_R14;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar11 [16];
  
code_r0x00809ae0:
  puVar8 = (undefined1 *)register0x00000020;
  if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -0x40)) {
    *(undefined8 *)((int)register0x00000020 + -8) = unaff_RBP;
    *(undefined8 *)((int)register0x00000020 + 0x58) = param_1;
    *(undefined1 **)((int)register0x00000020 + -0xd0) = (undefined1 *)((int)register0x00000020 + -8)
    ;
    *(undefined8 *)((int)register0x00000020 + -200) = 0x809b2f;
    func_0x00465630();
    unaff_RBP = *(undefined8 *)((int)register0x00000020 + -0xd0);
    uVar6 = extraout_RBX;
    if (0x40 < (int)extraout_RBX) {
      uVar6 = 0x40;
    }
    auVar11._8_8_ = uVar6;
    auVar11._0_8_ = extraout_RAX;
    if (uVar6 <= extraout_RCX) {
      *(uint *)((int)register0x00000020 + -0x98) = uVar6;
      *(uint *)((int)register0x00000020 + 0x68) = extraout_RCX;
      *(uint *)((int)register0x00000020 + -0x70) = extraout_RBX;
      *(undefined8 *)((int)register0x00000020 + 0x58) = extraout_RAX;
      *(uint *)((int)register0x00000020 + -0x78) = uVar6 << 1;
      *(undefined8 *)((int)register0x00000020 + -200) = 0x809b85;
      iVar3 = func_0x0044af40(&UNK_00c42ea0,uVar6 << 1);
      iVar4 = *(int *)((int)register0x00000020 + -0x98);
      uVar6 = *(uint *)((int)register0x00000020 + -0x78);
      iVar2 = *(int *)((int)register0x00000020 + 0x58);
      uVar9 = 0;
      for (iVar7 = 0; iVar7 < iVar4; iVar7 = iVar7 + 1) {
        bVar1 = *(byte *)(iVar2 + iVar7);
        if (uVar6 <= uVar9) goto LAB_00809e9b;
        *(undefined *)(iVar3 + uVar9) = (&UNK_00cde343)[bVar1 >> 4];
        uVar10 = uVar9 + 1;
        if (uVar6 <= uVar10) goto LAB_00809e90;
        *(undefined *)(uVar9 + 1 + iVar3) = (&UNK_00cde343)[bVar1 & 0xf];
        uVar9 = uVar9 + 2;
      }
      *(undefined8 *)((int)register0x00000020 + -200) = 0x809bfc;
      func_0x0044ee40(0,iVar3,uVar6);
      *(undefined8 *)((int)register0x00000020 + -0xd0) = unaff_RBP;
      *(undefined8 *)((int)register0x00000020 + -200) = 0x809c14;
      auVar11 = func_0x00465630();
      uVar5 = auVar11._8_8_;
      unaff_RBP = *(undefined8 *)((int)register0x00000020 + -0xd0);
      *(undefined1 (*) [16])((int)register0x00000020 + -0x20) = auVar11;
      *(undefined8 *)((int)register0x00000020 + -0x10) = 0xffffffffffffffff;
      *(undefined8 *)((int)register0x00000020 + -0x68) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0x60) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0x60) = 4;
      uVar6 = *(uint *)((int)register0x00000020 + 0x58);
      uVar9 = *(uint *)((int)register0x00000020 + -0x70);
      iVar4 = 0;
      do {
        if (1 < iVar4) {
          *(undefined8 *)((int)register0x00000020 + -0xd0) = unaff_RBP;
          *(undefined8 *)((int)register0x00000020 + -200) = 0x809e4f;
          func_0x0046599a();
          return;
        }
        iVar2 = *(int *)((int)register0x00000020 + iVar4 * 8 + -0x68);
        if (iVar2 + 0xd <= (int)uVar9) {
          uVar10 = iVar2 + 8;
          if (uVar9 <= uVar10) goto LAB_00809e85;
          uVar10 = (uint)*(byte *)(iVar2 + 8 + uVar6);
          if (uVar9 == uVar10 + iVar2 + 0xd) goto code_r0x00809ca5;
        }
        iVar4 = iVar4 + 1;
      } while( true );
    }
    goto LAB_00809ea6;
  }
  goto LAB_00809eb2;
code_r0x00809ca5:
  *(uint *)((int)register0x00000020 + -0x78) = uVar10;
  *(int *)((int)register0x00000020 + -0x90) = iVar2;
  *(uint *)((int)register0x00000020 + -0x80) = uVar10 + iVar2;
  *(undefined8 *)((int)register0x00000020 + -200) = 0x809cc7;
  uVar5 = func_0x008099c0(uVar6,uVar9,*(undefined8 *)((int)register0x00000020 + 0x68));
  *(undefined8 *)((int)register0x00000020 + -0x48) = uVar5;
  *(undefined8 *)((int)register0x00000020 + -200) = 0x809cd6;
  auVar11 = func_0x00477b60(uVar5,10);
  *(undefined8 *)((int)register0x00000020 + -200) = 0x809cef;
  auVar11 = func_0x0044eaa0(0,&UNK_0100ff18,1,auVar11._0_8_,auVar11._8_8_);
  *(undefined1 (*) [16])((int)register0x00000020 + -0x58) = auVar11;
  iVar4 = *(int *)((int)register0x00000020 + -0x90);
  uVar9 = *(int *)((int)register0x00000020 + -0x78) + iVar4 + 9;
  uVar6 = *(uint *)((int)register0x00000020 + 0x68);
  if (uVar9 <= uVar6) {
    if (iVar4 + 9U <= uVar9) {
      *(uint *)((int)register0x00000020 + -0x88) = uVar9;
      iVar2 = (uVar6 - iVar4) + -9;
      *(undefined8 *)((int)register0x00000020 + -200) = 0x809d55;
      auVar11 = func_7663c0((iVar4 + 9U & -iVar2 >> 0x3f) + *(int *)((int)register0x00000020 + 0x58)
                            ,*(int *)((int)register0x00000020 + -0x78),iVar2);
      *(undefined1 (*) [16])((int)register0x00000020 + -0x40) = auVar11;
      uVar6 = *(uint *)((int)register0x00000020 + -0x70);
      if (*(uint *)((int)register0x00000020 + -0x88) < uVar6) {
        iVar4 = *(int *)((int)register0x00000020 + -0x90);
        iVar2 = *(int *)((int)register0x00000020 + -0x78);
        if (iVar2 + iVar4 + 10U < uVar6) {
          if (iVar2 + iVar4 + 0xbU < uVar6) {
            if (iVar2 + iVar4 + 0xcU < uVar6) {
              *(uint *)((int)register0x00000020 + -0x30) =
                   (uint)*(dword *)(*(int *)((int)register0x00000020 + -0x80) + 9 +
                                   *(int *)((int)register0x00000020 + 0x58));
              *(undefined1 *)((int)register0x00000020 + -0x28) = 1;
              *(int *)((int)register0x00000020 + -0x10) = iVar4;
              *(undefined8 *)((int)register0x00000020 + -0xd0) = unaff_RBP;
              *(undefined8 *)((int)register0x00000020 + -200) = 0x809e0f;
              func_0x0046599a();
              return;
            }
            *(undefined8 *)((int)register0x00000020 + -200) = 0x809e68;
            func_0x00465340();
          }
          *(undefined8 *)((int)register0x00000020 + -200) = 0x809e6d;
          func_0x00465340();
        }
        *(undefined8 *)((int)register0x00000020 + -200) = 0x809e72;
        func_0x00465340();
      }
      *(undefined8 *)((int)register0x00000020 + -200) = 0x809e77;
      func_0x00465340();
    }
    *(undefined8 *)((int)register0x00000020 + -200) = 0x809e7c;
    func_0x00465400();
    uVar6 = extraout_RSI;
  }
  *(undefined8 *)((int)register0x00000020 + -200) = 0x809e85;
  func_0x004653c0();
  uVar5 = extraout_RBX_00;
  uVar9 = extraout_RSI_00;
  uVar10 = extraout_R8;
LAB_00809e85:
  *(undefined8 *)((int)register0x00000020 + -200) = 0x809e90;
  func_0x00465340(uVar10,uVar5,uVar9);
  iVar7 = extraout_RBX_01;
  uVar10 = extraout_R8_00;
LAB_00809e90:
  *(undefined8 *)((int)register0x00000020 + -200) = 0x809e9b;
  func_0x00465340(uVar10,iVar7,uVar6);
  iVar7 = extraout_RBX_02;
  uVar9 = extraout_RDI;
LAB_00809e9b:
  *(undefined8 *)((int)register0x00000020 + -200) = 0x809ea6;
  auVar11 = func_0x00465340(uVar9,iVar7,uVar6);
LAB_00809ea6:
  puVar8 = (undefined1 *)((int)register0x00000020 + -0xc0);
  *(undefined8 *)((int)register0x00000020 + -200) = 0x809eb1;
  func_0x004653c0(auVar11._0_8_,auVar11._8_8_,auVar11._8_8_);
  param_1 = extraout_RAX_00;
  param_3 = extraout_RCX_00;
  param_2 = extraout_RBX_03;
LAB_00809eb2:
  *(undefined8 *)(puVar8 + 0x58) = param_1;
  *(undefined8 *)(puVar8 + 0x60) = param_2;
  *(undefined8 *)(puVar8 + 0x68) = param_3;
  *(undefined8 *)(puVar8 + -8) = 0x809ec6;
  func_0x00462c60();
  param_1 = *(undefined8 *)(puVar8 + 0x58);
  param_2 = *(undefined8 *)(puVar8 + 0x60);
  param_3 = *(undefined8 *)(puVar8 + 0x68);
  register0x00000020 = (BADSPACEBASE *)puVar8;
  goto code_r0x00809ae0;
}

