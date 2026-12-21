
undefined1  [24] func_94e100(int param_1,int param_2,int param_3)

{
  uint uVar1;
  undefined1 auVar2 [24];
  undefined8 uVar3;
  int extraout_RAX;
  uint uVar5;
  int iVar6;
  int extraout_RCX;
  undefined1 auVar4 [24];
  int extraout_RBX;
  undefined1 *unaff_RBP;
  int unaff_R14;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar7 [16];
  
  do {
    if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -0x60)) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(int *)((int)register0x00000020 + 0x38) = param_1;
      *(undefined8 *)((int)register0x00000020 + 8) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + 0x10) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + 0x18) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + 0x20) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + 0x28) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + 0x30) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0x98) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0x90) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0x88) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0x80) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0x78) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0x70) = in_XMM15_Qb;
      if (param_2 < 6) {
        *(undefined8 *)((int)register0x00000020 + -0x58) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x50) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0xe8) = 0x94e199;
        uVar3 = func_0x0040ab00(param_2);
        *(undefined **)((int)register0x00000020 + -0x58) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x50) = uVar3;
        *(undefined8 *)((int)register0x00000020 + -0xe8) = 0x94e1d1;
        auVar7 = func_0x004cc9c0(&UNK_00d0a6cb,0x2c,(undefined1 *)((int)register0x00000020 + -0x58),
                                 1,1);
        *(undefined8 *)((int)register0x00000020 + 8) =
             *(undefined8 *)((int)register0x00000020 + -0x98);
        *(undefined8 *)((int)register0x00000020 + 0x10) =
             *(undefined8 *)((int)register0x00000020 + -0x90);
        *(undefined8 *)((int)register0x00000020 + 0x18) =
             *(undefined8 *)((int)register0x00000020 + -0x88);
        *(undefined8 *)((int)register0x00000020 + 0x20) =
             *(undefined8 *)((int)register0x00000020 + -0x80);
        *(undefined8 *)((int)register0x00000020 + 0x28) =
             *(undefined8 *)((int)register0x00000020 + -0x78);
        *(undefined8 *)((int)register0x00000020 + 0x30) =
             *(undefined8 *)((int)register0x00000020 + -0x70);
        auVar2._16_8_ = 0;
        auVar2._0_16_ = auVar7;
        return auVar2 << 0x40;
      }
      uVar1 = param_2 - 6;
      uVar5 = 0;
      while( true ) {
        if (5 < (int)uVar5) {
          *(int *)((int)register0x00000020 + 0x38) = param_1;
          *(int *)((int)register0x00000020 + -0xa0) = param_3;
          *(int *)((int)register0x00000020 + 0x40) = param_2;
          if (param_2 == 6) {
            auVar7._8_8_ = 0x18;
            auVar7._0_8_ = &UNK_00cefb1c;
            goto LAB_0094e25f;
          }
          iVar6 = 0;
          goto LAB_0094e3ca;
        }
        if (5 < uVar5) break;
        *(uint *)((int)register0x00000020 + uVar5 * 8 + -0x98) =
             (uint)*(byte *)((-((param_3 - param_2) + 6) >> 0x3f & uVar1) + param_1 + uVar5);
        uVar5 = uVar5 + 1;
      }
      *(undefined8 *)((int)register0x00000020 + -0xe8) = 0x94e488;
      func_0x00465340(uVar5,param_2,6);
      register0x00000020 = (BADSPACEBASE *)((int)register0x00000020 + -0xe0);
      param_1 = extraout_RAX;
      param_3 = extraout_RCX;
      param_2 = extraout_RBX;
    }
    *(int *)((int)register0x00000020 + 0x38) = param_1;
    *(int *)((int)register0x00000020 + 0x40) = param_2;
    *(int *)((int)register0x00000020 + 0x48) = param_3;
    *(undefined8 *)((int)register0x00000020 + -8) = 0x94e49d;
    func_0x00462c60();
    param_1 = *(int *)((int)register0x00000020 + 0x38);
    param_2 = *(int *)((int)register0x00000020 + 0x40);
    param_3 = *(int *)((int)register0x00000020 + 0x48);
  } while( true );
LAB_0094e3ca:
  if ((int)uVar1 <= iVar6) {
    *(undefined8 *)((int)register0x00000020 + -0x58) = in_XMM15_Qa;
    *(undefined8 *)((int)register0x00000020 + -0x50) = in_XMM15_Qb;
    *(undefined8 *)((int)register0x00000020 + -0xe8) = 0x94e438;
    uVar3 = func_0x0040ab00(uVar1);
    *(undefined **)((int)register0x00000020 + -0x58) = &UNK_00c42360;
    *(undefined8 *)((int)register0x00000020 + -0x50) = uVar3;
    *(undefined8 *)((int)register0x00000020 + -0xe8) = 0x94e470;
    auVar7 = func_0x004cc9c0(&UNK_00cedcee,0x17,(undefined1 *)((int)register0x00000020 + -0x58),1,1)
    ;
LAB_0094e25f:
    *(int *)((int)register0x00000020 + -0xb0) = auVar7._8_8_;
    *(int *)((int)register0x00000020 + -0x68) = auVar7._0_8_;
    *(undefined8 *)((int)register0x00000020 + -0xe0) =
         *(undefined8 *)((int)register0x00000020 + -0x98);
    *(undefined8 *)((int)register0x00000020 + -0xd8) =
         *(undefined8 *)((int)register0x00000020 + -0x90);
    *(undefined8 *)((int)register0x00000020 + -0xd0) =
         *(undefined8 *)((int)register0x00000020 + -0x88);
    *(undefined8 *)((int)register0x00000020 + -200) =
         *(undefined8 *)((int)register0x00000020 + -0x80);
    *(undefined4 *)((int)register0x00000020 + -0xc0) =
         *(undefined4 *)((int)register0x00000020 + -0x78);
    *(undefined4 *)((int)register0x00000020 + -0xbc) =
         *(undefined4 *)((int)register0x00000020 + -0x74);
    *(undefined4 *)((int)register0x00000020 + -0xb8) =
         *(undefined4 *)((int)register0x00000020 + -0x70);
    *(undefined4 *)((int)register0x00000020 + -0xb4) =
         *(undefined4 *)((int)register0x00000020 + -0x6c);
    *(undefined8 *)((int)register0x00000020 + -0xe8) = 0x94e28b;
    auVar7 = func_0x0051ef00();
    *(int *)((int)register0x00000020 + -0x60) = auVar7._0_8_;
    *(int *)((int)register0x00000020 + -0xa8) = auVar7._8_8_;
    *(undefined8 *)((int)register0x00000020 + -0x48) = in_XMM15_Qa;
    *(undefined8 *)((int)register0x00000020 + -0x40) = in_XMM15_Qb;
    *(undefined8 *)((int)register0x00000020 + -0x38) = in_XMM15_Qa;
    *(undefined8 *)((int)register0x00000020 + -0x30) = in_XMM15_Qb;
    *(undefined8 *)((int)register0x00000020 + -0x28) = in_XMM15_Qa;
    *(undefined8 *)((int)register0x00000020 + -0x20) = in_XMM15_Qb;
    *(undefined8 *)((int)register0x00000020 + -0x18) = in_XMM15_Qa;
    *(undefined8 *)((int)register0x00000020 + -0x10) = in_XMM15_Qb;
    *(undefined8 *)((int)register0x00000020 + -0xe8) = 0x94e2d6;
    uVar3 = func_0x0040ac20(*(undefined8 *)((int)register0x00000020 + 0x38),
                            *(undefined8 *)((int)register0x00000020 + 0x40),
                            *(undefined8 *)((int)register0x00000020 + -0xa0));
    *(undefined **)((int)register0x00000020 + -0x48) = &UNK_00c40180;
    *(undefined8 *)((int)register0x00000020 + -0x40) = uVar3;
    *(undefined8 *)((int)register0x00000020 + -0xe8) = 0x94e2fa;
    uVar3 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + 0x40));
    *(undefined **)((int)register0x00000020 + -0x38) = &UNK_00c42360;
    *(undefined8 *)((int)register0x00000020 + -0x30) = uVar3;
    *(undefined8 *)((int)register0x00000020 + -0xe8) = 0x94e325;
    uVar3 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x60),
                            *(undefined8 *)((int)register0x00000020 + -0xa8));
    *(undefined **)((int)register0x00000020 + -0x28) = &UNK_00c42c20;
    *(undefined8 *)((int)register0x00000020 + -0x20) = uVar3;
    *(undefined8 *)((int)register0x00000020 + -0xe8) = 0x94e34b;
    uVar3 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x68),
                            *(undefined8 *)((int)register0x00000020 + -0xb0));
    *(undefined **)((int)register0x00000020 + -0x18) = &UNK_00c42c20;
    *(undefined8 *)((int)register0x00000020 + -0x10) = uVar3;
    *(undefined8 *)((int)register0x00000020 + -0xe8) = 0x94e385;
    auVar7 = func_0x004cc9c0(&UNK_00d001b3,0x23,(undefined1 *)((int)register0x00000020 + -0x48),4,4)
    ;
    *(undefined8 *)((int)register0x00000020 + 8) = *(undefined8 *)((int)register0x00000020 + -0x98);
    *(undefined8 *)((int)register0x00000020 + 0x10) =
         *(undefined8 *)((int)register0x00000020 + -0x90);
    *(undefined8 *)((int)register0x00000020 + 0x18) =
         *(undefined8 *)((int)register0x00000020 + -0x88);
    *(undefined8 *)((int)register0x00000020 + 0x20) =
         *(undefined8 *)((int)register0x00000020 + -0x80);
    *(undefined8 *)((int)register0x00000020 + 0x28) =
         *(undefined8 *)((int)register0x00000020 + -0x78);
    *(undefined8 *)((int)register0x00000020 + 0x30) =
         *(undefined8 *)((int)register0x00000020 + -0x70);
    auVar4._8_8_ = auVar7._0_8_;
    auVar4._0_8_ = 1;
    auVar4._16_8_ = auVar7._8_8_;
    return auVar4;
  }
  if (*(char *)(param_1 + iVar6) != '\0') {
    *(undefined8 *)((int)register0x00000020 + -0x58) = in_XMM15_Qa;
    *(undefined8 *)((int)register0x00000020 + -0x50) = in_XMM15_Qb;
    *(undefined8 *)((int)register0x00000020 + -0xe8) = 0x94e3e9;
    uVar3 = func_0x0040ab00(uVar1);
    *(undefined **)((int)register0x00000020 + -0x58) = &UNK_00c42360;
    *(undefined8 *)((int)register0x00000020 + -0x50) = uVar3;
    *(undefined8 *)((int)register0x00000020 + -0xe8) = 0x94e425;
    auVar7 = func_0x004cc9c0(&UNK_00cf8ff5,0x1e,(undefined1 *)((int)register0x00000020 + -0x58),1,1)
    ;
    goto LAB_0094e25f;
  }
  iVar6 = iVar6 + 1;
  goto LAB_0094e3ca;
}

