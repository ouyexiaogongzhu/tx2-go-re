
void func_a80620(undefined8 param_1,int param_2,undefined8 param_3,undefined8 param_4,
                undefined8 param_5)

{
  byte bVar1;
  undefined8 uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined8 uVar7;
  undefined8 extraout_RAX;
  undefined8 extraout_RCX;
  char extraout_BL;
  int iVar8;
  int extraout_RBX;
  int extraout_RBX_00;
  undefined1 *unaff_RBP;
  undefined8 extraout_RSI;
  uint uVar9;
  uint extraout_RDI;
  undefined8 extraout_RDI_00;
  int unaff_R14;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar10 [16];
  
  do {
    if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -0x30)) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
      if (param_2 == 0) {
        return;
      }
      *(undefined8 *)((int)register0x00000020 + 0x20) = param_4;
      *(undefined8 *)((int)register0x00000020 + 8) = param_1;
      *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
      *(int *)((int)register0x00000020 + 0x10) = param_2;
      uVar7 = *(undefined8 *)(param_2 + 0xc0);
      uVar2 = *(undefined8 *)(param_2 + 200);
      *(undefined8 *)((int)register0x00000020 + -0xb8) = 0xa8068d;
      iVar5 = func_0x00af7480(param_1,uVar7,uVar2);
      if ((extraout_BL == '\0') || (iVar5 == 0)) {
        *(undefined8 *)((int)register0x00000020 + -0x58) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x50) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x48) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x40) = in_XMM15_Qb;
        *(undefined **)((int)register0x00000020 + -0x58) = &UNK_00c42360;
        *(undefined **)((int)register0x00000020 + -0x50) = &UNK_0100fe48;
        uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 200);
        uVar2 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xc0);
        *(undefined8 *)((int)register0x00000020 + -0xb8) = 0xa80725;
        uVar7 = func_0x0040ab80(uVar2,uVar7);
        *(undefined **)((int)register0x00000020 + -0x48) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x40) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0xb8) = 0xa80754;
        auVar10 = func_0x004cc9c0(&UNK_00d1c82a,0x40,(undefined1 *)((int)register0x00000020 + -0x58)
                                  ,2,2);
        uVar7 = **(undefined8 **)((int)register0x00000020 + 8);
        *(undefined8 *)((int)register0x00000020 + -0xb8) = 0xa80773;
        func_0x00530e00(uVar7,auVar10._0_8_,auVar10._8_8_);
        return;
      }
      *(int *)((int)register0x00000020 + -0x70) = iVar5;
      if (*(int *)((int)register0x00000020 + 0x20) == 0) {
LAB_00a80793:
        if (*(sdword *)(iVar5 + 0x444) == 0) {
          *(undefined8 *)((int)register0x00000020 + -0x68) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x60) = in_XMM15_Qb;
          uVar7 = *(undefined8 *)(iVar5 + 0x50);
          uVar2 = *(undefined8 *)(iVar5 + 0x58);
          *(undefined8 *)((int)register0x00000020 + -0xb8) = 0xa807b2;
          uVar7 = func_0x0040ab80(uVar7,uVar2);
          *(undefined **)((int)register0x00000020 + -0x68) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x60) = uVar7;
          *(undefined8 *)((int)register0x00000020 + -0xb8) = 0xa807e5;
          auVar10 = func_0x004cc9c0(&UNK_00d21df4,0x47,
                                    (undefined1 *)((int)register0x00000020 + -0x68),1,1);
          uVar7 = **(undefined8 **)((int)register0x00000020 + 8);
          *(undefined8 *)((int)register0x00000020 + -0xb8) = 0xa80805;
          func_0x00530e00(uVar7,auVar10._0_8_,auVar10._8_8_);
          return;
        }
        *(undefined8 *)((int)register0x00000020 + -0x68) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x60) = in_XMM15_Qb;
        *(undefined **)((int)register0x00000020 + -0x68) = &UNK_00c42360;
        *(undefined **)((int)register0x00000020 + -0x60) = &UNK_0100fe48;
        *(undefined8 *)((int)register0x00000020 + -0xb8) = 0xa80851;
        auVar10 = func_0x004cc9c0(&UNK_00cfa013,0x1f,(undefined1 *)((int)register0x00000020 + -0x68)
                                  ,1,1);
        *(undefined8 *)((int)register0x00000020 + -0xb8) = 0xa80871;
        func_0x00a80c40(*(undefined8 *)((int)register0x00000020 + 8),
                        *(undefined8 *)((int)register0x00000020 + 0x10),
                        *(undefined8 *)((int)register0x00000020 + -0x70),auVar10._0_8_,auVar10._8_8_
                       );
        return;
      }
      iVar5 = *(int *)((int)register0x00000020 + 0x20) << 1;
      *(int *)((int)register0x00000020 + -0x80) = iVar5;
      *(undefined8 *)((int)register0x00000020 + -0xb8) = 0xa806c6;
      iVar6 = func_0x0044af40(&UNK_00c42ea0,iVar5,iVar5);
      iVar5 = *(int *)((int)register0x00000020 + 0x20);
      uVar3 = *(uint *)((int)register0x00000020 + -0x80);
      iVar4 = *(int *)((int)register0x00000020 + 0x18);
      iVar8 = 0;
      uVar9 = 0;
      while( true ) {
        if (iVar5 <= iVar8) {
          *(undefined8 *)((int)register0x00000020 + -0xb8) = 0xa808df;
          auVar10 = func_0x0044ee40(0,iVar6,uVar3);
          *(int *)((int)register0x00000020 + -0x78) = auVar10._0_8_;
          *(int *)((int)register0x00000020 + -0x88) = auVar10._8_8_;
          *(undefined8 *)((int)register0x00000020 + -0x38) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x30) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x28) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x20) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x18) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x10) = in_XMM15_Qb;
          uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x70) + 0x50);
          uVar2 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x70) + 0x58);
          *(undefined8 *)((int)register0x00000020 + -0xb8) = 0xa80919;
          uVar7 = func_0x0040ab80(uVar7,uVar2);
          *(undefined **)((int)register0x00000020 + -0x38) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x30) = uVar7;
          *(undefined8 *)((int)register0x00000020 + -0xb8) = 0xa8093a;
          uVar7 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + 0x20));
          *(undefined **)((int)register0x00000020 + -0x28) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x20) = uVar7;
          *(undefined8 *)((int)register0x00000020 + -0xb8) = 0xa80965;
          uVar7 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x78),
                                  *(undefined8 *)((int)register0x00000020 + -0x88));
          *(undefined **)((int)register0x00000020 + -0x18) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x10) = uVar7;
          *(undefined8 *)((int)register0x00000020 + -0xb8) = 0xa8099a;
          auVar10 = func_0x004cc9c0(&UNK_00d2c6ef,0x52,
                                    (undefined1 *)((int)register0x00000020 + -0x38),3,3);
          uVar7 = **(undefined8 **)((int)register0x00000020 + 8);
          *(undefined8 *)((int)register0x00000020 + -0xb8) = 0xa809b3;
          func_0x00530e00(uVar7,auVar10._0_8_,auVar10._8_8_);
          iVar5 = *(int *)((int)register0x00000020 + -0x70);
          goto LAB_00a80793;
        }
        bVar1 = *(byte *)(iVar4 + iVar8);
        if (uVar3 <= uVar9) goto LAB_00a809c8;
        *(undefined *)(iVar6 + uVar9) = (&UNK_00cde343)[bVar1 >> 4];
        if (uVar3 <= uVar9 + 1) break;
        *(undefined *)(uVar9 + 1 + iVar6) = (&UNK_00cde343)[bVar1 & 0xf];
        iVar8 = iVar8 + 1;
        uVar9 = uVar9 + 2;
      }
      *(undefined8 *)((int)register0x00000020 + -0xb8) = 0xa809c8;
      func_0x00465340(uVar9 + 1,iVar8,uVar3);
      iVar8 = extraout_RBX;
      uVar9 = extraout_RDI;
LAB_00a809c8:
      *(undefined8 *)((int)register0x00000020 + -0xb8) = 0xa809d3;
      func_0x00465340(uVar9,iVar8,uVar3);
      register0x00000020 = (BADSPACEBASE *)((int)register0x00000020 + -0xb0);
      param_1 = extraout_RAX;
      param_3 = extraout_RCX;
      param_2 = extraout_RBX_00;
      param_5 = extraout_RSI;
      param_4 = extraout_RDI_00;
    }
    *(undefined8 *)((int)register0x00000020 + 8) = param_1;
    *(int *)((int)register0x00000020 + 0x10) = param_2;
    *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
    *(undefined8 *)((int)register0x00000020 + 0x20) = param_4;
    *(undefined8 *)((int)register0x00000020 + 0x28) = param_5;
    *(undefined8 *)((int)register0x00000020 + -8) = 0xa809f2;
    func_0x00462c60();
    param_1 = *(undefined8 *)((int)register0x00000020 + 8);
    param_2 = *(int *)((int)register0x00000020 + 0x10);
    param_3 = *(undefined8 *)((int)register0x00000020 + 0x18);
    param_4 = *(undefined8 *)((int)register0x00000020 + 0x20);
    param_5 = *(undefined8 *)((int)register0x00000020 + 0x28);
  } while( true );
}

