
undefined1  [40] func_b01720(int param_1,uint param_2,undefined8 param_3)

{
  undefined8 uVar1;
  int extraout_RAX;
  uint uVar5;
  undefined8 extraout_RCX;
  undefined8 extraout_RCX_00;
  uint uVar6;
  uint extraout_RBX;
  undefined1 auVar2 [40];
  undefined1 auVar3 [40];
  undefined1 auVar4 [40];
  undefined1 *unaff_RBP;
  int unaff_R14;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar7 [16];
  
  do {
    if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -0x70)) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(int *)((int)register0x00000020 + 8) = param_1;
      if ((int)param_2 < 2) {
        *(undefined8 *)((int)register0x00000020 + -0xa8) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0xa0) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0xf8) = 0xb019d0;
        uVar1 = func_0x0040ab00(param_2);
        *(undefined **)((int)register0x00000020 + -0xa8) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0xa0) = uVar1;
        *(undefined8 *)((int)register0x00000020 + -0xf8) = 0xb019ff;
        auVar7 = func_0x004cc9c0(&UNK_00d074ec,0x29,(undefined1 *)((int)register0x00000020 + -0xa8),
                                 1,1);
        auVar4._0_24_ = ZEXT824(0);
        auVar4._24_8_ = auVar7._0_8_;
        auVar4._32_8_ = auVar7._8_8_;
        return auVar4;
      }
      if (param_2 - 2 < param_2) {
        *(uint *)((int)register0x00000020 + 0x10) = param_2;
        uVar5 = (uint)*(byte *)((param_2 - 2) + param_1);
        uVar6 = (uint)*(byte *)((param_2 - 1) + param_1);
        *(uint *)((int)register0x00000020 + -0xb8) = uVar6;
        if ((3 < uVar5) || (0x17 < uVar6)) {
          *(undefined1 **)((int)register0x00000020 + -0x100) = unaff_RBP;
          *(undefined8 *)((int)register0x00000020 + -0xf8) = 0xb017af;
          func_0x00465630();
          *(undefined8 *)((int)register0x00000020 + -0xf8) = 0xb017bb;
          uVar1 = func_0x0040ab00(extraout_RCX);
          *(undefined **)((int)register0x00000020 + -0x58) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x50) = uVar1;
          *(undefined **)((int)register0x00000020 + -0x48) = &UNK_00c42360;
          *(undefined **)((int)register0x00000020 + -0x40) = &UNK_0100fc38;
          *(undefined8 *)((int)register0x00000020 + -0xf8) = 0xb017f3;
          uVar1 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0xb8));
          *(undefined **)((int)register0x00000020 + -0x38) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x30) = uVar1;
          *(undefined **)((int)register0x00000020 + -0x28) = &UNK_00c42360;
          *(undefined **)((int)register0x00000020 + -0x20) = &UNK_0100fca8;
          *(undefined8 *)((int)register0x00000020 + -0xf8) = 0xb0182e;
          uVar1 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + 0x10));
          *(undefined **)((int)register0x00000020 + -0x18) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x10) = uVar1;
          *(undefined8 *)((int)register0x00000020 + -0xf8) = 0xb01866;
          auVar7 = func_0x004cc9c0(&UNK_00d12c60,0x34,
                                   (undefined1 *)((int)register0x00000020 + -0x58),5,5);
          auVar2._0_24_ = ZEXT824(0);
          auVar2._24_8_ = auVar7._0_8_;
          auVar2._32_8_ = auVar7._8_8_;
          return auVar2;
        }
        *(uint *)((int)register0x00000020 + -0xc0) = uVar5;
        if (param_2 == 6) {
          auVar7 = ZEXT816(0);
          uVar1 = 6;
        }
        else {
          *(undefined8 *)((int)register0x00000020 + -0xa8) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0xa0) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0xf8) = 0xb018a5;
          uVar1 = func_0x0040ab00(param_2);
          *(undefined **)((int)register0x00000020 + -0xa8) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0xa0) = uVar1;
          *(undefined8 *)((int)register0x00000020 + -0xf8) = 0xb018d4;
          auVar7 = func_0x004cc9c0(&UNK_00d198ed,0x3c,
                                   (undefined1 *)((int)register0x00000020 + -0xa8),1,1);
          uVar1 = *(undefined8 *)((int)register0x00000020 + 0x10);
        }
        *(int *)((int)register0x00000020 + -200) = auVar7._8_8_;
        *(int *)((int)register0x00000020 + -0xb0) = auVar7._0_8_;
        *(undefined8 *)((int)register0x00000020 + -0x98) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x90) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x88) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x80) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x78) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x70) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x68) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x60) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0xf8) = 0xb0190f;
        uVar1 = func_0x0040ab00(uVar1);
        *(undefined **)((int)register0x00000020 + -0x98) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x90) = uVar1;
        *(undefined8 *)((int)register0x00000020 + -0xf8) = 0xb0192a;
        uVar1 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0xc0));
        *(undefined **)((int)register0x00000020 + -0x88) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x80) = uVar1;
        *(undefined8 *)((int)register0x00000020 + -0xf8) = 0xb01945;
        uVar1 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0xb8));
        *(undefined **)((int)register0x00000020 + -0x78) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x70) = uVar1;
        *(undefined8 *)((int)register0x00000020 + -0xf8) = 0xb01968;
        uVar1 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0xb0),
                                *(undefined8 *)((int)register0x00000020 + -200));
        *(undefined **)((int)register0x00000020 + -0x68) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x60) = uVar1;
        *(undefined8 *)((int)register0x00000020 + -0xf8) = 0xb0199d;
        auVar7 = func_0x004cc9c0(&UNK_00d02d07,0x25,(undefined1 *)((int)register0x00000020 + -0x98),
                                 4,4);
        auVar3._16_8_ = 1;
        auVar3._0_16_ = *(undefined1 (*) [16])((int)register0x00000020 + -0xc0);
        auVar3._24_8_ = auVar7._0_8_;
        auVar3._32_8_ = auVar7._8_8_;
        return auVar3;
      }
      *(undefined8 *)((int)register0x00000020 + -0xf8) = 0xb01a27;
      func_0x00465340(param_2 - 2,param_2,param_2);
      register0x00000020 = (BADSPACEBASE *)((int)register0x00000020 + -0xf0);
      param_1 = extraout_RAX;
      param_3 = extraout_RCX_00;
      param_2 = extraout_RBX;
    }
    *(int *)((int)register0x00000020 + 8) = param_1;
    *(uint *)((int)register0x00000020 + 0x10) = param_2;
    *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
    *(undefined8 *)((int)register0x00000020 + -8) = 0xb01a3c;
    func_0x00462c60();
    param_1 = *(int *)((int)register0x00000020 + 8);
    param_2 = *(uint *)((int)register0x00000020 + 0x10);
    param_3 = *(undefined8 *)((int)register0x00000020 + 0x18);
  } while( true );
}

