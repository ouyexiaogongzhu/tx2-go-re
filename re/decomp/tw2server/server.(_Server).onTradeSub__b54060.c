
void func_b54060(undefined8 param_1,int param_2,int param_3,undefined8 param_4,int param_5,
                undefined8 param_6)

{
  byte bVar1;
  uint uVar2;
  undefined8 uVar3;
  int iVar4;
  undefined8 uVar5;
  undefined8 extraout_RAX;
  int extraout_RCX;
  int iVar6;
  undefined *puVar7;
  int iVar8;
  int iVar9;
  int extraout_RBX;
  int extraout_RBX_00;
  undefined1 *unaff_RBP;
  int extraout_RSI;
  uint uVar10;
  uint extraout_RDI;
  undefined8 extraout_RDI_00;
  undefined8 extraout_R8;
  int unaff_R14;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar11 [16];
  
  do {
    if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -0x58)) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(undefined8 *)((int)register0x00000020 + 0x20) = param_4;
      *(undefined8 *)((int)register0x00000020 + 8) = param_1;
      *(int *)((int)register0x00000020 + 0x18) = param_3;
      if (tx2_internal_config_TradeEnabled == '\0') {
        if (param_2 == 0) {
          uVar5 = 5;
          puVar7 = &UNK_00cd1a13;
        }
        else {
          puVar7 = *(undefined **)(param_2 + 0xc0);
          uVar5 = *(undefined8 *)(param_2 + 200);
        }
        *(undefined8 *)((int)register0x00000020 + -0x68) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x60) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x58) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x50) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0xe0) = 0xb54125;
        uVar5 = func_0x0040ab80(puVar7,uVar5);
        *(undefined **)((int)register0x00000020 + -0x68) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x60) = uVar5;
        *(undefined8 *)((int)register0x00000020 + -0xe0) = 0xb54145;
        uVar5 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + 0x18));
        *(undefined **)((int)register0x00000020 + -0x58) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x50) = uVar5;
        *(undefined8 *)((int)register0x00000020 + -0xe0) = 0xb5417a;
        auVar11 = func_0x004cc9c0(&UNK_00d21d1f,0x47,(undefined1 *)((int)register0x00000020 + -0x68)
                                  ,2,2);
        uVar5 = **(undefined8 **)((int)register0x00000020 + 8);
        *(undefined8 *)((int)register0x00000020 + -0xe0) = 0xb54199;
        func_0x00530e00(uVar5,auVar11._0_8_,auVar11._8_8_);
        return;
      }
      *(undefined8 *)((int)register0x00000020 + 0x20) = param_4;
      *(int *)((int)register0x00000020 + 0x28) = param_5;
      if (param_2 == 0) {
        iVar9 = 0;
        iVar8 = 0;
      }
      else {
        *(int *)((int)register0x00000020 + 0x10) = param_2;
        *(undefined8 *)((int)register0x00000020 + 0x30) = param_6;
        *(undefined8 *)((int)register0x00000020 + -0xe0) = 0xb540da;
        auVar11 = func_0x00af80a0();
        iVar8 = *(int *)((int)register0x00000020 + 0x10);
        for (iVar6 = 0; iVar6 < auVar11._8_8_; iVar6 = iVar6 + 1) {
          iVar9 = *(int *)(auVar11._0_8_ + iVar6 * 8);
          if (*(int *)(iVar9 + 0x10) == iVar8) {
            param_1 = *(undefined8 *)((int)register0x00000020 + 8);
            param_5 = *(int *)((int)register0x00000020 + 0x28);
            param_4 = *(undefined8 *)((int)register0x00000020 + 0x20);
            param_6 = *(undefined8 *)((int)register0x00000020 + 0x30);
            param_3 = *(int *)((int)register0x00000020 + 0x18);
            goto LAB_00b54216;
          }
        }
        param_1 = *(undefined8 *)((int)register0x00000020 + 8);
        param_5 = *(int *)((int)register0x00000020 + 0x28);
        param_4 = *(undefined8 *)((int)register0x00000020 + 0x20);
        param_6 = *(undefined8 *)((int)register0x00000020 + 0x30);
        iVar9 = 0;
        param_3 = *(int *)((int)register0x00000020 + 0x18);
      }
LAB_00b54216:
      if (iVar9 == 0) {
        if (iVar8 == 0) {
          uVar5 = 5;
          puVar7 = &UNK_00cd1a13;
        }
        else {
          puVar7 = *(undefined **)(iVar8 + 0xc0);
          uVar5 = *(undefined8 *)(iVar8 + 200);
        }
        *(undefined8 *)((int)register0x00000020 + -0x98) = uVar5;
        *(undefined **)((int)register0x00000020 + -0x78) = puVar7;
        *(undefined8 *)((int)register0x00000020 + -0x68) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x60) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x58) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x50) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0xe0) = 0xb5441c;
        uVar5 = func_0x0040ab00(param_3);
        *(undefined **)((int)register0x00000020 + -0x68) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x60) = uVar5;
        *(undefined8 *)((int)register0x00000020 + -0xe0) = 0xb5443c;
        uVar5 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x78),
                                *(undefined8 *)((int)register0x00000020 + -0x98));
        *(undefined **)((int)register0x00000020 + -0x58) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x50) = uVar5;
        *(undefined8 *)((int)register0x00000020 + -0xe0) = 0xb54471;
        auVar11 = func_0x004cc9c0(&UNK_00d14316,0x36,(undefined1 *)((int)register0x00000020 + -0x68)
                                  ,2,2);
        uVar5 = **(undefined8 **)((int)register0x00000020 + 8);
        *(undefined8 *)((int)register0x00000020 + -0xe0) = 0xb54490;
        func_0x00530e00(uVar5,auVar11._0_8_,auVar11._8_8_);
        return;
      }
      if (0x6f < param_3) {
        if (param_3 < 0x73) {
          if (param_3 == 0x70) {
            *(undefined8 *)((int)register0x00000020 + -0xe0) = 0xb5438d;
            func_0x00b585a0(param_1,iVar9);
          }
          else if (param_3 == 0x71) {
            *(undefined8 *)((int)register0x00000020 + -0xe0) = 0xb54365;
            func_0x00b56340(param_1,iVar9,param_4,param_5,param_6);
          }
          else {
            *(undefined8 *)((int)register0x00000020 + -0xe0) = 0xb5437b;
            func_0x00b57420(param_1,iVar9,param_4,param_5,param_6);
          }
        }
        else if (param_3 == 0x73) {
          *(undefined8 *)((int)register0x00000020 + -0xe0) = 0xb543d5;
          func_0x00b58d00(param_1,iVar9);
        }
        else if (param_3 == 0x74) {
          *(undefined8 *)((int)register0x00000020 + -0xe0) = 0xb543c8;
          func_0x00b591a0(param_1,iVar9,param_4,param_5,param_6);
        }
        else if (param_3 == 0x75) {
          *(undefined8 *)((int)register0x00000020 + -0xe0) = 0xb543b2;
          func_0x00b56060(param_1,iVar9);
        }
        return;
      }
      if (0x6c < param_3) {
        if (param_3 == 0x6d) {
          *(undefined8 *)((int)register0x00000020 + -0xe0) = 0xb54336;
          func_0x00b55160(param_1,iVar9,param_4,param_5,param_6);
          return;
        }
        if (param_3 == 0x6e) {
          *(undefined8 *)((int)register0x00000020 + -0xe0) = 0xb54305;
          func_0x00b55d40(param_1,iVar9,param_4,param_5,param_6,&UNK_00cd7f70,0xb);
          return;
        }
        *(undefined8 *)((int)register0x00000020 + -0xe0) = 0xb5431b;
        func_0x00b581e0(param_1,iVar9,param_4,param_5,param_6);
        return;
      }
      if (param_3 != 0x6a) {
        if (param_3 == 0x6b) {
          *(undefined8 *)((int)register0x00000020 + -0xe0) = 0xb542cf;
          func_0x00b55d40(param_1,iVar9,param_4,param_5,param_6,&UNK_00cd5b31,9);
          return;
        }
        if (param_3 == 0x6c) {
          *(undefined8 *)((int)register0x00000020 + -0xe0) = 0xb542ac;
          func_0x00b54680(param_1,iVar9,param_4,param_5,param_6);
          return;
        }
        return;
      }
      *(int *)((int)register0x00000020 + -0x70) = iVar9;
      if (0x18 < param_5) {
        param_5 = 0x18;
      }
      *(int *)((int)register0x00000020 + -0x90) = param_5;
      param_5 = param_5 << 1;
      *(int *)((int)register0x00000020 + -0x88) = param_5;
      *(undefined8 *)((int)register0x00000020 + -0xe0) = 0xb5426f;
      iVar4 = func_0x0044af40(&UNK_00c42ea0,param_5,param_5);
      iVar8 = *(int *)((int)register0x00000020 + -0x90);
      uVar2 = *(uint *)((int)register0x00000020 + -0x88);
      iVar6 = *(int *)((int)register0x00000020 + 0x20);
      iVar9 = 0;
      uVar10 = 0;
      while( true ) {
        if (iVar8 <= iVar9) {
          *(undefined8 *)((int)register0x00000020 + -0xe0) = 0xb54517;
          auVar11 = func_0x0044ee40(0,iVar4,uVar2);
          *(int *)((int)register0x00000020 + -0x80) = auVar11._0_8_;
          *(int *)((int)register0x00000020 + -0xa0) = auVar11._8_8_;
          *(undefined8 *)((int)register0x00000020 + -0x48) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x40) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x38) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x30) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x28) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x20) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x18) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x10) = in_XMM15_Qb;
          uVar5 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x70) + 0x50);
          uVar3 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x70) + 0x58);
          *(undefined8 *)((int)register0x00000020 + -0xe0) = 0xb5455d;
          uVar5 = func_0x0040ab80(uVar5,uVar3);
          *(undefined **)((int)register0x00000020 + -0x48) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x40) = uVar5;
          *(undefined **)((int)register0x00000020 + -0x38) = &UNK_00c42360;
          *(undefined **)((int)register0x00000020 + -0x30) = &UNK_010100e8;
          *(undefined8 *)((int)register0x00000020 + -0xe0) = 0xb5459f;
          uVar5 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + 0x28));
          *(undefined **)((int)register0x00000020 + -0x28) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x20) = uVar5;
          *(undefined8 *)((int)register0x00000020 + -0xe0) = 0xb545c5;
          uVar5 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x80),
                                  *(undefined8 *)((int)register0x00000020 + -0xa0));
          *(undefined **)((int)register0x00000020 + -0x18) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x10) = uVar5;
          *(undefined8 *)((int)register0x00000020 + -0xe0) = 0xb545fd;
          auVar11 = func_0x004cc9c0(&UNK_00d30da5,0x57,
                                    (undefined1 *)((int)register0x00000020 + -0x48),4,4);
          uVar5 = **(undefined8 **)((int)register0x00000020 + 8);
          *(undefined8 *)((int)register0x00000020 + -0xe0) = 0xb54616;
          func_0x00530e00(uVar5,auVar11._0_8_,auVar11._8_8_);
          return;
        }
        bVar1 = *(byte *)(iVar6 + iVar9);
        if (uVar2 <= uVar10) goto LAB_00b54626;
        *(undefined *)(iVar4 + uVar10) = (&UNK_00cde343)[bVar1 >> 4];
        if (uVar2 <= uVar10 + 1) break;
        *(undefined *)(uVar10 + 1 + iVar4) = (&UNK_00cde343)[bVar1 & 0xf];
        iVar9 = iVar9 + 1;
        uVar10 = uVar10 + 2;
      }
      *(undefined8 *)((int)register0x00000020 + -0xe0) = 0xb54626;
      func_0x00465340(uVar10 + 1,iVar9,uVar2);
      iVar9 = extraout_RBX;
      uVar10 = extraout_RDI;
LAB_00b54626:
      *(undefined8 *)((int)register0x00000020 + -0xe0) = 0xb54631;
      func_0x00465340(uVar10,iVar9,uVar2);
      register0x00000020 = (BADSPACEBASE *)((int)register0x00000020 + -0xd8);
      param_1 = extraout_RAX;
      param_3 = extraout_RCX;
      param_2 = extraout_RBX_00;
      param_5 = extraout_RSI;
      param_4 = extraout_RDI_00;
      param_6 = extraout_R8;
    }
    *(undefined8 *)((int)register0x00000020 + 8) = param_1;
    *(int *)((int)register0x00000020 + 0x10) = param_2;
    *(int *)((int)register0x00000020 + 0x18) = param_3;
    *(undefined8 *)((int)register0x00000020 + 0x20) = param_4;
    *(int *)((int)register0x00000020 + 0x28) = param_5;
    *(undefined8 *)((int)register0x00000020 + 0x30) = param_6;
    *(undefined8 *)((int)register0x00000020 + -8) = 0xb54655;
    func_0x00462c60();
    param_1 = *(undefined8 *)((int)register0x00000020 + 8);
    param_2 = *(int *)((int)register0x00000020 + 0x10);
    param_3 = *(int *)((int)register0x00000020 + 0x18);
    param_4 = *(undefined8 *)((int)register0x00000020 + 0x20);
    param_5 = *(int *)((int)register0x00000020 + 0x28);
    param_6 = *(undefined8 *)((int)register0x00000020 + 0x30);
  } while( true );
}

