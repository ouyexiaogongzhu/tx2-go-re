
undefined1  [40] func_a7b800(byte *param_1,int param_2,uint param_3)

{
  byte bVar1;
  int iVar2;
  int extraout_RAX;
  int extraout_RAX_00;
  undefined8 uVar3;
  byte *extraout_RAX_01;
  uint extraout_RCX_01;
  int iVar12;
  int extraout_RBX_03;
  int extraout_RBX_04;
  int extraout_RBX_05;
  undefined1 auVar4 [40];
  undefined1 auVar5 [40];
  undefined1 auVar6 [40];
  undefined1 auVar7 [40];
  int extraout_RCX;
  int extraout_RBX;
  int extraout_RBX_00;
  undefined1 auVar8 [40];
  int extraout_RCX_00;
  int iVar10;
  uint uVar11;
  int extraout_RBX_01;
  int extraout_RBX_02;
  int iVar13;
  undefined1 auVar9 [40];
  undefined1 *unaff_RBP;
  undefined8 extraout_RSI;
  int extraout_RSI_00;
  int extraout_RSI_01;
  undefined8 extraout_RSI_02;
  uint extraout_RSI_03;
  int extraout_RDI;
  uint extraout_RDI_00;
  uint extraout_RDI_01;
  uint extraout_RDI_02;
  uint extraout_RDI_03;
  uint uVar14;
  uint extraout_RDI_04;
  undefined1 extraout_R9B;
  undefined1 uVar15;
  undefined1 extraout_R9B_00;
  int unaff_R14;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar16 [16];
  
  do {
    auVar16._8_8_ = param_2;
    auVar16._0_8_ = param_1;
    if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -0x88)) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(byte **)((int)register0x00000020 + 8) = param_1;
      if (param_2 == 0) {
        auVar6._0_24_ = ZEXT824(0);
        auVar6._24_8_ = &UNK_00d1a3a4;
        auVar6._32_8_ = 0x3d;
        return auVar6;
      }
      uVar11 = (uint)*param_1;
      if (uVar11 == 0) {
        auVar5._0_24_ = ZEXT824(0);
        auVar5._24_8_ = &UNK_00cfcc44;
        auVar5._32_8_ = 0x21;
        return auVar5;
      }
      uVar14 = uVar11 + 1;
      if (param_2 < (int)uVar14) {
        *(int *)((int)register0x00000020 + 0x10) = param_2;
        *(undefined8 *)((int)register0x00000020 + -0x78) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x70) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x68) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x60) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x110) = 0xa7ba07;
        uVar3 = func_0x0040ab00(uVar11);
        *(undefined **)((int)register0x00000020 + -0x78) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x70) = uVar3;
        *(undefined8 *)((int)register0x00000020 + -0x110) = 0xa7ba2f;
        uVar3 = func_0x0040ab00(*(int *)((int)register0x00000020 + 0x10) + -1);
        *(undefined **)((int)register0x00000020 + -0x68) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x60) = uVar3;
        *(undefined8 *)((int)register0x00000020 + -0x110) = 0xa7ba67;
        auVar16 = func_0x004cc9c0(&UNK_00d0d5d2,0x2f,(undefined1 *)((int)register0x00000020 + -0x78)
                                  ,2,2);
        auVar4._0_24_ = ZEXT824(0);
        auVar4._24_8_ = auVar16._0_8_;
        auVar4._32_8_ = auVar16._8_8_;
        return auVar4;
      }
      if (uVar14 <= param_3) {
        uVar3 = 0;
        if (uVar14 != 0) {
          *(uint *)((int)register0x00000020 + -0xb0) = uVar11;
          *(byte **)((int)register0x00000020 + -0x90) =
               param_1 + ((dword)((int)-(param_3 - 1) >> 0x3f) & 1);
          *(undefined8 *)((int)register0x00000020 + -0x110) = 0xa7b897;
          auVar16 = func_8125e0(param_1 + ((dword)((int)-(param_3 - 1) >> 0x3f) & 1),uVar11,
                                param_3 - 1,4);
          iVar12 = auVar16._8_8_;
          if (extraout_RDI != 0) {
            *(undefined8 *)((int)register0x00000020 + -0x98) = extraout_RSI;
            *(int *)((int)register0x00000020 + -0xd0) = extraout_RDI;
            iVar12 = *(int *)((int)register0x00000020 + -0xb0) << 1;
            *(int *)((int)register0x00000020 + -0xb8) = iVar12;
            *(undefined8 *)((int)register0x00000020 + -0x110) = 0xa7b9c7;
            iVar13 = func_0x0044af40(&UNK_00c42ea0,iVar12,iVar12);
            iVar12 = *(int *)((int)register0x00000020 + -0xb0);
            uVar11 = *(uint *)((int)register0x00000020 + -0xb8);
            iVar10 = *(int *)((int)register0x00000020 + -0x90);
            iVar2 = 0;
            uVar14 = 0;
            break;
          }
          if (iVar12 == 0) {
            iVar12 = *(int *)((int)register0x00000020 + -0xb0) << 1;
            *(int *)((int)register0x00000020 + -0xb8) = iVar12;
            *(undefined8 *)((int)register0x00000020 + -0x110) = 0xa7b985;
            iVar2 = func_0x0044af40(&UNK_00c42ea0,iVar12,iVar12);
            iVar12 = *(int *)((int)register0x00000020 + -0xb0);
            uVar11 = *(uint *)((int)register0x00000020 + -0xb8);
            iVar10 = *(int *)((int)register0x00000020 + -0x90);
            iVar13 = 0;
            uVar14 = 0;
            goto LAB_00a7bbe8;
          }
          if (iVar12 < 2) {
            uVar3 = 0;
          }
          else {
            uVar3 = auVar16._0_8_[1];
          }
          *(undefined8 *)((int)register0x00000020 + -0xc0) = *auVar16._0_8_;
          *(undefined8 *)((int)register0x00000020 + -200) = uVar3;
          if (iVar12 < 3) {
            auVar16 = ZEXT816(0);
          }
          else {
            *(undefined8 *)((int)register0x00000020 + -0x88) = in_XMM15_Qa;
            *(undefined8 *)((int)register0x00000020 + -0x80) = in_XMM15_Qb;
            *(undefined8 *)((int)register0x00000020 + -0x110) = 0xa7b8ea;
            uVar3 = func_0x0040ab00(iVar12);
            *(undefined **)((int)register0x00000020 + -0x88) = &UNK_00c42360;
            *(undefined8 *)((int)register0x00000020 + -0x80) = uVar3;
            *(undefined8 *)((int)register0x00000020 + -0x110) = 0xa7b925;
            auVar16 = func_0x004cc9c0(&UNK_00d14934,0x36,
                                      (undefined1 *)((int)register0x00000020 + -0x88),1,1);
          }
          *(int *)((int)register0x00000020 + -0xd8) = auVar16._8_8_;
          *(int *)((int)register0x00000020 + -0xa0) = auVar16._0_8_;
          *(int *)((int)register0x00000020 + -0xb8) = *(int *)((int)register0x00000020 + -0xb0) << 1
          ;
          *(undefined8 *)((int)register0x00000020 + -0x110) = 0xa7b94b;
          iVar2 = func_0x0044af40(&UNK_00c42ea0,*(int *)((int)register0x00000020 + -0xb0) << 1);
          uVar11 = *(uint *)((int)register0x00000020 + -0xb8);
          iVar12 = *(int *)((int)register0x00000020 + -0x90);
          iVar10 = *(int *)((int)register0x00000020 + -0xb0);
          iVar13 = 0;
          uVar14 = 0;
          while( true ) {
            if (iVar10 <= iVar13) {
              *(undefined8 *)((int)register0x00000020 + -0x110) = 0xa7bd17;
              auVar16 = func_0x0044ee40(0,iVar2,uVar11);
              *(int *)((int)register0x00000020 + -0xa8) = auVar16._0_8_;
              *(int *)((int)register0x00000020 + -0xe0) = auVar16._8_8_;
              *(undefined1 **)((int)register0x00000020 + -0x118) = unaff_RBP;
              *(undefined8 *)((int)register0x00000020 + -0x110) = 0xa7bd4f;
              func_0x00465630();
              *(undefined8 *)((int)register0x00000020 + -0x110) = 0xa7bd5d;
              uVar3 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0xb0));
              *(undefined **)((int)register0x00000020 + -0x58) = &UNK_00c42360;
              *(undefined8 *)((int)register0x00000020 + -0x50) = uVar3;
              *(undefined8 *)((int)register0x00000020 + -0x110) = 0xa7bd85;
              uVar3 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0xa8),
                                      *(undefined8 *)((int)register0x00000020 + -0xe0));
              *(undefined **)((int)register0x00000020 + -0x48) = &UNK_00c42c20;
              *(undefined8 *)((int)register0x00000020 + -0x40) = uVar3;
              *(undefined8 *)((int)register0x00000020 + -0x110) = 0xa7bda6;
              uVar3 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0xc0));
              *(undefined **)((int)register0x00000020 + -0x38) = &UNK_00c42360;
              *(undefined8 *)((int)register0x00000020 + -0x30) = uVar3;
              *(undefined8 *)((int)register0x00000020 + -0x110) = 0xa7bdc7;
              uVar3 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -200));
              *(undefined **)((int)register0x00000020 + -0x28) = &UNK_00c42360;
              *(undefined8 *)((int)register0x00000020 + -0x20) = uVar3;
              *(undefined8 *)((int)register0x00000020 + -0x110) = 0xa7bded;
              uVar3 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0xa0),
                                      *(undefined8 *)((int)register0x00000020 + -0xd8));
              *(undefined **)((int)register0x00000020 + -0x18) = &UNK_00c42c20;
              *(undefined8 *)((int)register0x00000020 + -0x10) = uVar3;
              *(undefined8 *)((int)register0x00000020 + -0x110) = 0xa7be25;
              auVar16 = func_0x004cc9c0(&UNK_00d09260,0x2b,
                                        (undefined1 *)((int)register0x00000020 + -0x58),5,5);
              auVar9._8_8_ = *(undefined8 *)((int)register0x00000020 + -200);
              auVar9._0_8_ = *(undefined8 *)((int)register0x00000020 + -0xc0);
              auVar9._16_8_ = 1;
              auVar9._24_8_ = auVar16._0_8_;
              auVar9._32_8_ = auVar16._8_8_;
              return auVar9;
            }
            bVar1 = *(byte *)(iVar12 + iVar13);
            if (uVar11 <= uVar14) goto LAB_00a7be55;
            *(undefined *)(iVar2 + uVar14) = (&UNK_00cde343)[bVar1 >> 4];
            uVar15 = (&UNK_00cde343)[bVar1 & 0xf];
            if (uVar11 <= uVar14 + 1) break;
LAB_00a7bcb0:
            *(undefined1 *)(uVar14 + 1 + iVar2) = uVar15;
            iVar13 = iVar13 + 1;
            uVar14 = uVar14 + 2;
          }
          *(undefined8 *)((int)register0x00000020 + -0x110) = 0xa7be55;
          func_0x00465340(uVar14 + 1,iVar13,uVar11);
          iVar13 = extraout_RBX_03;
          uVar14 = extraout_RDI_04;
LAB_00a7be55:
          *(undefined8 *)((int)register0x00000020 + -0x110) = 0xa7be65;
          func_0x00465340(uVar14,iVar13,uVar11);
          param_2 = extraout_RBX_04;
          uVar3 = extraout_RSI_02;
        }
        *(undefined8 *)((int)register0x00000020 + -0x110) = 0xa7be72;
        auVar16 = func_0x00465400(1,param_2,uVar3);
        uVar14 = extraout_RSI_03;
      }
      *(undefined8 *)((int)register0x00000020 + -0x110) = 0xa7be7d;
      func_0x004653c0(auVar16._0_8_,auVar16._8_8_,uVar14);
      register0x00000020 = (BADSPACEBASE *)((int)register0x00000020 + -0x108);
      param_1 = extraout_RAX_01;
      param_3 = extraout_RCX_01;
      param_2 = extraout_RBX_05;
    }
    *(byte **)((int)register0x00000020 + 8) = param_1;
    *(int *)((int)register0x00000020 + 0x10) = param_2;
    *(uint *)((int)register0x00000020 + 0x18) = param_3;
    *(undefined8 *)((int)register0x00000020 + -8) = 0xa7be92;
    func_0x00462c60();
    param_1 = *(byte **)((int)register0x00000020 + 8);
    param_2 = *(int *)((int)register0x00000020 + 0x10);
    param_3 = *(uint *)((int)register0x00000020 + 0x18);
  } while( true );
LAB_00a7bad6:
  if (iVar12 <= iVar2) {
    *(undefined8 *)((int)register0x00000020 + -0x110) = 0xa7bb32;
    func_0x0044ee40(0,iVar13,uVar11);
    *(undefined8 *)((int)register0x00000020 + -0x78) = in_XMM15_Qa;
    *(undefined8 *)((int)register0x00000020 + -0x70) = in_XMM15_Qb;
    *(undefined8 *)((int)register0x00000020 + -0x68) = in_XMM15_Qa;
    *(undefined8 *)((int)register0x00000020 + -0x60) = in_XMM15_Qb;
    if (*(int *)((int)register0x00000020 + -0xd0) == 0) {
      uVar3 = 0;
    }
    else {
      uVar3 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0xd0) + 8);
    }
    *(undefined8 *)((int)register0x00000020 + -0x78) = uVar3;
    *(undefined8 *)((int)register0x00000020 + -0x70) =
         *(undefined8 *)((int)register0x00000020 + -0x98);
    *(undefined8 *)((int)register0x00000020 + -0x110) = 0xa7bb71;
    uVar3 = func_0x0040ab80();
    *(undefined **)((int)register0x00000020 + -0x68) = &UNK_00c42c20;
    *(undefined8 *)((int)register0x00000020 + -0x60) = uVar3;
    *(undefined8 *)((int)register0x00000020 + -0x110) = 0xa7bba9;
    auVar16 = func_0x004cc9c0(&UNK_00d0f8b0,0x31,(undefined1 *)((int)register0x00000020 + -0x78),2,2
                             );
    auVar7._0_24_ = ZEXT824(0);
    auVar7._24_8_ = auVar16._0_8_;
    auVar7._32_8_ = auVar16._8_8_;
    return auVar7;
  }
  bVar1 = *(byte *)(iVar10 + iVar2);
  if (uVar11 <= uVar14) {
LAB_00a7bbd1:
    *(undefined8 *)((int)register0x00000020 + -0x110) = 0xa7bbdc;
    func_0x00465340(uVar14,iVar2,uVar11);
    iVar2 = extraout_RAX;
    iVar12 = extraout_RCX;
    iVar13 = extraout_RBX_00;
    iVar10 = extraout_RSI_00;
    uVar14 = extraout_RDI_01;
    uVar15 = extraout_R9B;
    goto LAB_00a7bbdc;
  }
  *(undefined *)(iVar13 + uVar14) = (&UNK_00cde343)[bVar1 >> 4];
  if (uVar11 <= uVar14 + 1) {
    *(undefined8 *)((int)register0x00000020 + -0x110) = 0xa7bbd1;
    func_0x00465340(uVar14 + 1,iVar2,uVar11);
    iVar2 = extraout_RBX;
    uVar14 = extraout_RDI_00;
    goto LAB_00a7bbd1;
  }
  *(undefined *)(uVar14 + 1 + iVar13) = (&UNK_00cde343)[bVar1 & 0xf];
  iVar2 = iVar2 + 1;
  uVar14 = uVar14 + 2;
  goto LAB_00a7bad6;
LAB_00a7bbe8:
  if (iVar12 <= iVar13) {
    *(undefined8 *)((int)register0x00000020 + -0x110) = 0xa7bc37;
    func_0x0044ee40(0,iVar2,uVar11);
    *(undefined8 *)((int)register0x00000020 + -0x88) = in_XMM15_Qa;
    *(undefined8 *)((int)register0x00000020 + -0x80) = in_XMM15_Qb;
    *(undefined8 *)((int)register0x00000020 + -0x110) = 0xa7bc45;
    uVar3 = func_0x0040ab80();
    *(undefined **)((int)register0x00000020 + -0x88) = &UNK_00c42c20;
    *(undefined8 *)((int)register0x00000020 + -0x80) = uVar3;
    *(undefined8 *)((int)register0x00000020 + -0x110) = 0xa7bc7d;
    auVar16 = func_0x004cc9c0(&UNK_00d0d630,0x2f,(undefined1 *)((int)register0x00000020 + -0x88),1,1
                             );
    auVar8._0_24_ = ZEXT824(0);
    auVar8._24_8_ = auVar16._0_8_;
    auVar8._32_8_ = auVar16._8_8_;
    return auVar8;
  }
  bVar1 = *(byte *)(iVar10 + iVar13);
  if (uVar11 <= uVar14) {
LAB_00a7bca5:
    *(undefined8 *)((int)register0x00000020 + -0x110) = 0xa7bcb0;
    func_0x00465340(uVar14,iVar13,uVar11);
    iVar2 = extraout_RAX_00;
    iVar10 = extraout_RCX_00;
    iVar13 = extraout_RBX_02;
    iVar12 = extraout_RSI_01;
    uVar14 = extraout_RDI_03;
    uVar15 = extraout_R9B_00;
    goto LAB_00a7bcb0;
  }
  *(undefined *)(iVar2 + uVar14) = (&UNK_00cde343)[bVar1 >> 4];
  uVar15 = (&UNK_00cde343)[bVar1 & 0xf];
  if (uVar11 <= uVar14 + 1) {
    *(undefined8 *)((int)register0x00000020 + -0x110) = 0xa7bca5;
    func_0x00465340(uVar14 + 1,iVar13,uVar11);
    iVar13 = extraout_RBX_01;
    uVar14 = extraout_RDI_02;
    goto LAB_00a7bca5;
  }
LAB_00a7bbdc:
  *(undefined1 *)(uVar14 + 1 + iVar2) = uVar15;
  iVar13 = iVar13 + 1;
  uVar14 = uVar14 + 2;
  goto LAB_00a7bbe8;
}

