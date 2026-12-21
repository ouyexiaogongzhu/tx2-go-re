
void func_9efd20(undefined8 *param_1,int param_2,undefined8 param_3,undefined8 param_4,
                undefined8 param_5,int param_6)

{
  undefined8 uVar1;
  undefined8 uVar2;
  int iVar3;
  char cVar4;
  undefined8 extraout_RAX;
  int iVar5;
  int *piVar6;
  undefined4 extraout_ECX;
  int iVar7;
  char extraout_BL;
  undefined8 extraout_RBX;
  char extraout_SIL;
  int unaff_R14;
  undefined1 auVar8 [16];
  undefined1 auVar9 [16];
  undefined8 *puStack0000000000000008;
  undefined8 uStack0000000000000018;
  undefined8 uStack0000000000000020;
  undefined8 uStack0000000000000028;
  int iStack0000000000000030;
  int iStack_d0;
  undefined8 uStack_c8;
  undefined8 uStack_c0;
  int iStack_b8;
  int *piStack_b0;
  undefined8 uStack_a8;
  int iStack_a0;
  int iStack_98;
  undefined8 uStack_90;
  undefined *puStack_88;
  undefined8 uStack_80;
  undefined *puStack_78;
  undefined8 uStack_70;
  undefined *puStack_68;
  undefined8 uStack_60;
  undefined *puStack_58;
  undefined8 uStack_50;
  undefined *puStack_48;
  undefined8 uStack_40;
  undefined *puStack_38;
  undefined8 uStack_30;
  undefined *puStack_28;
  undefined8 uStack_20;
  undefined *puStack_18;
  undefined8 uStack_10;
  
  puStack0000000000000008 = param_1;
  uStack0000000000000018 = param_3;
  uStack0000000000000028 = param_5;
  uStack0000000000000020 = param_4;
  iStack0000000000000030 = param_6;
  while (&iStack_d0 <= *(int **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  if (param_2 == 0) {
    return;
  }
  iStack_b8 = func_0x00af7480(puStack0000000000000008,*(undefined8 *)(param_2 + 0xc0),
                              *(undefined8 *)(param_2 + 200));
  if ((extraout_BL == '\0') || (iStack_b8 == 0)) {
    return;
  }
  func_0x009eada0(uStack0000000000000018,uStack0000000000000020,uStack0000000000000028);
  uStack_c0 = extraout_RAX;
  iVar5 = func_0x009eaf40(puStack0000000000000008,extraout_RAX,extraout_RBX,extraout_ECX);
  if (iVar5 == 0) {
    iStack_a0 = iVar5;
    auVar8 = func_0x009ec040(puStack0000000000000008,*(undefined8 *)(iStack_b8 + 0x50),
                             *(undefined8 *)(iStack_b8 + 0x58));
    if (extraout_SIL == '\0') {
      iVar5 = iStack_a0;
    }
    else if (auVar8._8_8_ == 0) {
      iVar5 = 0;
    }
    else {
      uStack_90 = auVar8._0_8_;
      auVar9 = func_0x00af80a0(puStack0000000000000008);
      iVar5 = auVar9._0_8_;
      iStack_98 = iVar5;
      for (iVar7 = 0; iVar7 < auVar9._8_8_; iVar7 = iVar7 + 1) {
        iVar3 = *(int *)(iVar5 + iVar7 * 8);
        if (auVar8._8_8_ == *(int *)(iVar3 + 0x58)) {
          iStack_d0 = iVar3;
          cVar4 = func_0x004029c0(*(undefined8 *)(iVar3 + 0x50),uStack_90,*(int *)(iVar3 + 0x58));
          if (cVar4 != '\0') {
            iVar5 = iStack_d0;
            goto code_r0x009efea0;
          }
          iVar5 = iStack_98;
        }
      }
      iVar5 = 0;
    }
  }
code_r0x009efea0:
  if (iVar5 == 0) {
    if (iStack0000000000000030 == 1) {
      auVar9._8_8_ = 6;
      auVar9._0_8_ = &UNK_00cd3011;
    }
    else if (iStack0000000000000030 == 2) {
      auVar9._8_8_ = 6;
      auVar9._0_8_ = &UNK_00cd3077;
    }
    else if (iStack0000000000000030 == 3) {
      auVar9._8_8_ = 0xc;
      auVar9._0_8_ = &UNK_00cd94ff;
    }
    else {
      uStack_80 = func_0x0040ab00();
      puStack_88 = &UNK_00c42360;
      auVar9 = func_0x004cc9c0(&UNK_00cd3e2d,7,&puStack_88,1,1);
    }
    uStack_40 = func_0x0040ab80(*(undefined8 *)(iStack_b8 + 0x50),*(undefined8 *)(iStack_b8 + 0x58))
    ;
    puStack_48 = &UNK_00c42c20;
    uStack_30 = func_0x0040ab80(auVar9._0_8_,auVar9._8_8_);
    puStack_38 = &UNK_00c42c20;
    uStack_20 = func_0x0040ab80(uStack_c0,extraout_RBX);
    puStack_28 = &UNK_00c42c20;
    uStack_10 = func_0x0040aa80(extraout_ECX);
    puStack_18 = &UNK_00c423e0;
    auVar8 = func_0x004cc9c0(&UNK_00d4b169,0x82,&puStack_48,4,4);
    func_0x00530e00(*puStack0000000000000008,auVar8._0_8_,auVar8._8_8_);
    func_0x009ebde0(puStack0000000000000008,iStack_b8,&UNK_00cfdb7a,0x21);
    return;
  }
  uStack_c8 = *(undefined8 *)(iStack_b8 + 0x50);
  uVar1 = *(undefined8 *)(iStack_b8 + 0x58);
  uStack_a8 = *(undefined8 *)(iVar5 + 0x50);
  uVar2 = *(undefined8 *)(iVar5 + 0x58);
  iStack_a0 = iVar5;
  piVar6 = (int *)func_0x00412360(&UNK_00c5ac80,puStack0000000000000008[0x24]);
  piVar6 = (int *)*piVar6;
  if (piVar6 != (int *)0x0) {
    piStack_b0 = piVar6;
    func_0x00412f60(&UNK_00c5b580,piVar6,uStack_a8,uVar2);
    if (*piStack_b0 == 0) {
      func_0x00412f60(&UNK_00c5ac80,puStack0000000000000008[0x24],uStack_c8,uVar1);
    }
  }
  uStack_80 = func_0x0040ab80(*(undefined8 *)(iStack_b8 + 0x50),*(undefined8 *)(iStack_b8 + 0x58));
  puStack_88 = &UNK_00c42c20;
  auVar8 = func_0x004cc9c0(&UNK_00cfc35f,0x21,&puStack_88,1,1);
  func_0x009ebde0(puStack0000000000000008,iStack_a0,auVar8._0_8_,auVar8._8_8_);
  if (iStack0000000000000030 == 1) {
    auVar8._8_8_ = 6;
    auVar8._0_8_ = &UNK_00cd3011;
  }
  else if (iStack0000000000000030 == 2) {
    auVar8._8_8_ = 6;
    auVar8._0_8_ = &UNK_00cd3077;
  }
  else if (iStack0000000000000030 == 3) {
    auVar8._8_8_ = 0xc;
    auVar8._0_8_ = &UNK_00cd94ff;
  }
  else {
    uStack_80 = func_0x0040ab00();
    puStack_88 = &UNK_00c42360;
    auVar8 = func_0x004cc9c0(&UNK_00cd3e2d,7,&puStack_88,1,1);
  }
  uStack_70 = func_0x0040ab80(*(undefined8 *)(iStack_b8 + 0x50),*(undefined8 *)(iStack_b8 + 0x58));
  puStack_78 = &UNK_00c42c20;
  uStack_60 = func_0x0040ab80(*(undefined8 *)(iStack_a0 + 0x50),*(undefined8 *)(iStack_a0 + 0x58));
  puStack_68 = &UNK_00c42c20;
  uStack_50 = func_0x0040ab80(auVar8._0_8_,auVar8._8_8_);
  puStack_58 = &UNK_00c42c20;
  auVar8 = func_0x004cc9c0(&UNK_00d195a5,0x3c,&puStack_78,3,3);
  func_0x00530e00(*puStack0000000000000008,auVar8._0_8_,auVar8._8_8_);
  return;
}

