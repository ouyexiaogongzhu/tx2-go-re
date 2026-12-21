
undefined1  [40] func_afea80(int param_1,uint param_2,undefined8 param_3)

{
  undefined8 uVar1;
  int extraout_RAX;
  uint uVar5;
  undefined8 extraout_RCX;
  uint extraout_RBX;
  undefined1 auVar2 [40];
  undefined1 auVar3 [40];
  undefined1 auVar4 [40];
  undefined1 *unaff_RBP;
  int unaff_R14;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar6 [16];
  
  do {
    if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -0x50)) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(int *)((int)register0x00000020 + 8) = param_1;
      if ((int)param_2 < 2) {
        *(undefined8 *)((int)register0x00000020 + -0x88) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x80) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0xd8) = 0xafecf7;
        uVar1 = func_0x0040ab00(param_2);
        *(undefined **)((int)register0x00000020 + -0x88) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x80) = uVar1;
        *(undefined8 *)((int)register0x00000020 + -0xd8) = 0xafed26;
        auVar6 = func_0x004cc9c0(&UNK_00d03d1f,0x26,(undefined1 *)((int)register0x00000020 + -0x88),
                                 1,1);
        auVar4._0_24_ = ZEXT824(0);
        auVar4._24_8_ = auVar6._0_8_;
        auVar4._32_8_ = auVar6._8_8_;
        return auVar4;
      }
      if (param_2 - 2 < param_2) {
        *(uint *)((int)register0x00000020 + 0x10) = param_2;
        uVar5 = (uint)*(byte *)((param_2 - 2) + param_1);
        if (2 < uVar5) {
          *(undefined8 *)((int)register0x00000020 + -0x78) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x70) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x68) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x60) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x58) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x50) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0xd8) = 0xafec6c;
          uVar1 = func_0x0040ab00(uVar5);
          *(undefined **)((int)register0x00000020 + -0x78) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x70) = uVar1;
          *(undefined8 *)((int)register0x00000020 + -0xd8) = 0xafec8a;
          uVar1 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + 0x10));
          *(undefined **)((int)register0x00000020 + -0x68) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x60) = uVar1;
          *(undefined **)((int)register0x00000020 + -0x58) = &UNK_00c42360;
          *(undefined **)((int)register0x00000020 + -0x50) = &UNK_0100fbe8;
          *(undefined8 *)((int)register0x00000020 + -0xd8) = 0xafeccd;
          auVar6 = func_0x004cc9c0(&UNK_00d0d3fc,0x2f,
                                   (undefined1 *)((int)register0x00000020 + -0x78),3,3);
          auVar3._0_24_ = ZEXT824(0);
          auVar3._24_8_ = auVar6._0_8_;
          auVar3._32_8_ = auVar6._8_8_;
          return auVar3;
        }
        *(uint *)((int)register0x00000020 + -0x98) = (uint)*(byte *)((param_2 - 1) + param_1);
        *(uint *)((int)register0x00000020 + -0xa0) = uVar5;
        if (param_2 == 6) {
          auVar6 = ZEXT816(0);
          uVar1 = 6;
        }
        else {
          *(undefined8 *)((int)register0x00000020 + -0x88) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x80) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0xd8) = 0xafeb10;
          uVar1 = func_0x0040ab00(param_2);
          *(undefined **)((int)register0x00000020 + -0x88) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x80) = uVar1;
          *(undefined8 *)((int)register0x00000020 + -0xd8) = 0xafeb3f;
          auVar6 = func_0x004cc9c0(&UNK_00d1b2de,0x3e,
                                   (undefined1 *)((int)register0x00000020 + -0x88),1,1);
          uVar1 = *(undefined8 *)((int)register0x00000020 + 0x10);
        }
        *(int *)((int)register0x00000020 + -0x90) = auVar6._0_8_;
        *(int *)((int)register0x00000020 + -0xa8) = auVar6._8_8_;
        *(undefined8 *)((int)register0x00000020 + -0x48) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x40) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x38) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x30) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x28) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x20) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x18) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x10) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0xd8) = 0xafeb85;
        uVar1 = func_0x0040ab00(uVar1);
        *(undefined **)((int)register0x00000020 + -0x48) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x40) = uVar1;
        *(undefined8 *)((int)register0x00000020 + -0xd8) = 0xafeba6;
        uVar1 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0xa0));
        *(undefined **)((int)register0x00000020 + -0x38) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x30) = uVar1;
        *(undefined8 *)((int)register0x00000020 + -0xd8) = 0xafebc7;
        uVar1 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x98));
        *(undefined **)((int)register0x00000020 + -0x28) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x20) = uVar1;
        *(undefined8 *)((int)register0x00000020 + -0xd8) = 0xafebed;
        uVar1 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x90),
                                *(undefined8 *)((int)register0x00000020 + -0xa8));
        *(undefined **)((int)register0x00000020 + -0x18) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x10) = uVar1;
        *(undefined8 *)((int)register0x00000020 + -0xd8) = 0xafec25;
        auVar6 = func_0x004cc9c0(&UNK_00d014e7,0x24,(undefined1 *)((int)register0x00000020 + -0x48),
                                 4,4);
        auVar2._8_8_ = CONCAT71((int7)((uint)*(int *)((int)register0x00000020 + -0x98) >> 8),
                                *(int *)((int)register0x00000020 + -0x98) != 0) & 0xffffffff;
        auVar2._0_8_ = *(undefined8 *)((int)register0x00000020 + -0xa0);
        auVar2._16_8_ = 1;
        auVar2._24_8_ = auVar6._0_8_;
        auVar2._32_8_ = auVar6._8_8_;
        return auVar2;
      }
      *(undefined8 *)((int)register0x00000020 + -0xd8) = 0xafed4d;
      func_0x00465340(param_2 - 2,param_2,param_2);
      register0x00000020 = (BADSPACEBASE *)((int)register0x00000020 + -0xd0);
      param_1 = extraout_RAX;
      param_3 = extraout_RCX;
      param_2 = extraout_RBX;
    }
    *(int *)((int)register0x00000020 + 8) = param_1;
    *(uint *)((int)register0x00000020 + 0x10) = param_2;
    *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
    *(undefined8 *)((int)register0x00000020 + -8) = 0xafed65;
    func_0x00462c60();
    param_1 = *(int *)((int)register0x00000020 + 8);
    param_2 = *(uint *)((int)register0x00000020 + 0x10);
    param_3 = *(undefined8 *)((int)register0x00000020 + 0x18);
  } while( true );
}

