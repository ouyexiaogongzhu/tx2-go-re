
undefined1  [56] func_81ea20(undefined8 param_1,undefined8 param_2)

{
  uint uVar1;
  undefined8 uVar7;
  int iVar8;
  int iVar2;
  uint uVar3;
  int extraout_RAX;
  undefined8 uVar4;
  int extraout_RAX_00;
  uint extraout_RCX;
  int iVar6;
  uint extraout_RCX_00;
  uint uVar9;
  int extraout_RBX;
  int extraout_RBX_00;
  undefined1 *puVar10;
  undefined1 *unaff_RBP;
  uint uVar11;
  undefined1 auVar5 [56];
  int iVar12;
  undefined8 *puVar13;
  int unaff_R14;
  int in_GS_OFFSET;
  undefined1 auVar14 [16];
  
code_r0x0081ea20:
  auVar14._8_8_ = param_2;
  auVar14._0_8_ = param_1;
  puVar10 = (undefined1 *)register0x00000020;
  if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -0x68)) {
    *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
    unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
    *(undefined8 *)((int)register0x00000020 + 8) = param_1;
    *(undefined8 *)((int)register0x00000020 + -0xf0) = 0x81ea53;
    auVar14 = func_0x004df1c0();
    if (auVar14._8_8_ == 0) {
      return ZEXT856(0);
    }
    *(undefined8 *)((int)register0x00000020 + -0xf0) = 0x81ea72;
    auVar14 = func_0x004dcb20(auVar14._0_8_,auVar14._8_8_,&UNK_00cd071a,1,0,0xffffffffffffffff);
    puVar13 = auVar14._0_8_;
    puVar10 = (undefined1 *)((int)register0x00000020 + -0xe8);
    if (auVar14._8_8_ == 0) {
      uVar1 = 0;
      uVar3 = 0;
      iVar2 = 0;
      uVar9 = 0;
      uVar11 = 0;
      iVar12 = 0;
LAB_0081eac5:
      if ((uVar1 == 0) && (uVar9 == 0)) {
        return ZEXT856(0);
      }
      auVar5._8_8_ = uVar1;
      auVar5._0_8_ = iVar2;
      auVar5._16_8_ = uVar3;
      auVar5._24_8_ = iVar12;
      auVar5._32_8_ = uVar9;
      auVar5._40_8_ = uVar11;
      auVar5._48_8_ = 1;
      return auVar5;
    }
    *(int *)((int)register0x00000020 + -0xa8) = auVar14._8_8_;
    iVar8 = 0;
    uVar3 = 0;
    uVar1 = 0;
    iVar2 = 0;
    uVar11 = 0;
    uVar9 = 0;
    iVar12 = 0;
    do {
      *(int *)((int)register0x00000020 + -0x90) = iVar8;
      *(undefined8 **)((int)register0x00000020 + -0x10) = puVar13;
      *(uint *)((int)register0x00000020 + -0x38) = uVar11;
      *(uint *)((int)register0x00000020 + -0x40) = uVar9;
      *(uint *)((int)register0x00000020 + -0x48) = uVar3;
      *(int *)((int)register0x00000020 + -0x18) = iVar12;
      *(uint *)((int)register0x00000020 + -0x50) = uVar1;
      *(int *)((int)register0x00000020 + -0x20) = iVar2;
      uVar4 = *puVar13;
      uVar7 = puVar13[1];
      *(undefined8 *)((int)register0x00000020 + -0xf0) = 0x81eb7b;
      auVar14 = func_0x004df1c0(uVar4,uVar7);
      if (auVar14._8_8_ == 0) {
        return ZEXT856(0);
      }
      *(int *)((int)register0x00000020 + -0x88) = auVar14._8_8_;
      *(int *)((int)register0x00000020 + -0x30) = auVar14._0_8_;
      *(undefined1 (*) [16])((int)register0x00000020 + -0xe8) = auVar14;
      *(undefined1 *)((int)register0x00000020 + -0xd8) = 0x2a;
      *(undefined8 *)((int)register0x00000020 + -0xf0) = 0x81eba9;
      func_0x00402ec0();
      unaff_R14 = **(int **)(in_GS_OFFSET + 0x28);
      uVar3 = *(uint *)((int)register0x00000020 + -0xd0);
      if ((int)uVar3 < 0) {
        uVar4 = *(undefined8 *)((int)register0x00000020 + -0x88);
        uVar7 = *(undefined8 *)((int)register0x00000020 + -0x30);
        iVar2 = 1;
      }
      else {
        if (*(uint *)((int)register0x00000020 + -0x88) < uVar3) goto LAB_0081eea5;
        *(uint *)((int)register0x00000020 + -0xa0) = uVar3;
        *(undefined8 *)((int)register0x00000020 + -0xf0) = 0x81ebee;
        auVar14 = func_0x004df1c0(*(undefined8 *)((int)register0x00000020 + -0x30),uVar3);
        uVar3 = *(int *)((int)register0x00000020 + -0xa0) + 1;
        uVar1 = *(uint *)((int)register0x00000020 + -0x88);
        if (uVar1 < uVar3) goto LAB_0081ee98;
        *(int *)((int)register0x00000020 + -0x68) = auVar14._8_8_;
        *(int *)((int)register0x00000020 + -0x28) = auVar14._0_8_;
        iVar2 = (uVar1 - *(int *)((int)register0x00000020 + -0xa0)) + -1;
        *(undefined8 *)((int)register0x00000020 + -0xf0) = 0x81ec45;
        func_0x004df1c0(*(int *)((int)register0x00000020 + -0x30) + (uVar3 & -iVar2 >> 0x3f),iVar2);
        *(undefined8 *)((int)register0x00000020 + -0xf0) = 0x81ec4a;
        auVar14 = func_0x00473200();
        iVar2 = auVar14._0_8_;
        if ((auVar14._8_8_ != 0) || (iVar2 < 1)) {
          return ZEXT856(0);
        }
        uVar4 = *(undefined8 *)((int)register0x00000020 + -0x68);
        uVar7 = *(undefined8 *)((int)register0x00000020 + -0x28);
      }
      *(int *)((int)register0x00000020 + -0x70) = iVar2;
      *(undefined8 *)((int)register0x00000020 + -0xf0) = 0x81ec90;
      auVar14 = func_0x00473200(uVar7,uVar4);
      uVar4 = auVar14._0_8_;
      if (auVar14._8_8_ != 0) {
        return ZEXT856(0);
      }
      *(undefined8 *)((int)register0x00000020 + -0x98) = uVar4;
      iVar8 = *(int *)((int)register0x00000020 + -0x90);
      if (iVar8 == 0) {
        iVar12 = *(int *)((int)register0x00000020 + -0x70);
        iVar2 = *(int *)((int)register0x00000020 + -0x20);
        uVar3 = *(uint *)((int)register0x00000020 + -0x48);
        uVar1 = *(uint *)((int)register0x00000020 + -0x50);
        for (iVar6 = 0; iVar6 < iVar12; iVar6 = iVar6 + 1) {
          uVar11 = uVar1 + 1;
          if (uVar3 < uVar11) {
            *(uint *)((int)register0x00000020 + -0x60) = uVar1;
            *(int *)((int)register0x00000020 + -0x78) = iVar6;
            *(undefined8 *)((int)register0x00000020 + -0xf0) = 0x81ee4a;
            func_0x0044b020(&UNK_00c42360,iVar2,uVar1,uVar3,uVar11);
            uVar11 = extraout_RBX_00 + 1;
            iVar8 = *(int *)((int)register0x00000020 + -0x90);
            uVar1 = *(uint *)((int)register0x00000020 + -0x60);
            iVar12 = *(int *)((int)register0x00000020 + -0x70);
            uVar4 = *(undefined8 *)((int)register0x00000020 + -0x98);
            iVar6 = *(int *)((int)register0x00000020 + -0x78);
            iVar2 = extraout_RAX_00;
            uVar3 = extraout_RCX_00;
          }
          *(undefined8 *)(iVar2 + uVar1 * 8) = uVar4;
          uVar1 = uVar11;
        }
        uVar11 = *(uint *)((int)register0x00000020 + -0x38);
        uVar9 = *(uint *)((int)register0x00000020 + -0x40);
        iVar12 = *(int *)((int)register0x00000020 + -0x18);
      }
      else {
        iVar2 = *(int *)((int)register0x00000020 + -0x70);
        iVar12 = *(int *)((int)register0x00000020 + -0x18);
        uVar11 = *(uint *)((int)register0x00000020 + -0x38);
        uVar9 = *(uint *)((int)register0x00000020 + -0x40);
        for (iVar6 = 0; iVar6 < iVar2; iVar6 = iVar6 + 1) {
          uVar3 = uVar9 + 1;
          if (uVar11 < uVar3) {
            *(int *)((int)register0x00000020 + -0x80) = iVar6;
            *(uint *)((int)register0x00000020 + -0x58) = uVar9;
            *(undefined8 *)((int)register0x00000020 + -0xf0) = 0x81edc7;
            func_0x0044b020(&UNK_00c42360,iVar12,uVar9,uVar11);
            uVar3 = extraout_RBX + 1;
            iVar8 = *(int *)((int)register0x00000020 + -0x90);
            uVar9 = *(uint *)((int)register0x00000020 + -0x58);
            iVar2 = *(int *)((int)register0x00000020 + -0x70);
            uVar4 = *(undefined8 *)((int)register0x00000020 + -0x98);
            iVar6 = *(int *)((int)register0x00000020 + -0x80);
            uVar11 = extraout_RCX;
            iVar12 = extraout_RAX;
          }
          *(undefined8 *)(iVar12 + uVar9 * 8) = uVar4;
          uVar9 = uVar3;
        }
        uVar3 = *(uint *)((int)register0x00000020 + -0x48);
        uVar1 = *(uint *)((int)register0x00000020 + -0x50);
        iVar2 = *(int *)((int)register0x00000020 + -0x20);
      }
      iVar8 = iVar8 + 1;
      if (*(int *)((int)register0x00000020 + -0xa8) <= iVar8) goto LAB_0081eac5;
      puVar13 = (undefined8 *)(*(int *)((int)register0x00000020 + -0x10) + 0x10);
    } while( true );
  }
  goto LAB_0081eeab;
LAB_0081ee98:
  *(undefined8 *)((int)register0x00000020 + -0xf0) = 0x81eea5;
  func_0x00465400(uVar3,auVar14._8_8_,uVar1);
LAB_0081eea5:
  *(undefined8 *)((int)register0x00000020 + -0xf0) = 0x81eeaa;
  auVar14 = func_0x00465380();
LAB_0081eeab:
  *(undefined1 (*) [16])(puVar10 + 8) = auVar14;
  *(undefined8 *)(puVar10 + -8) = 0x81eeba;
  func_0x00462c60();
  param_1 = *(undefined8 *)(puVar10 + 8);
  param_2 = *(undefined8 *)(puVar10 + 0x10);
  register0x00000020 = (BADSPACEBASE *)puVar10;
  goto code_r0x0081ea20;
}

