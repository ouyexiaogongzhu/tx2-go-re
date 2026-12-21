
void func_a5f020(undefined8 *param_1,int param_2,int param_3,int param_4)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined8 uVar3;
  int iVar4;
  int extraout_RAX;
  uint uVar5;
  int iVar6;
  uint extraout_RCX;
  int iVar7;
  char extraout_BL;
  undefined8 uVar8;
  int iVar9;
  int extraout_RBX;
  uint uVar10;
  uint uVar11;
  int unaff_R14;
  undefined1 auVar12 [16];
  undefined1 auVar13 [16];
  undefined8 *puStack0000000000000008;
  int iStack0000000000000010;
  int iStack0000000000000018;
  int iStack0000000000000020;
  undefined4 *puStack_90;
  undefined8 uStack_88;
  int iStack_80;
  undefined *puStack_78;
  undefined *puStack_70;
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
  iStack0000000000000018 = param_3;
  iStack0000000000000010 = param_2;
  iStack0000000000000020 = param_4;
  while (&puStack_90 <= *(undefined4 ***)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  puStack_78 = &UNK_00c42360;
  puStack_70 = &UNK_0100ffe0;
  auVar12 = func_0x004cc9c0(&UNK_00cfb5b5,0x20,&puStack_78,1);
  uVar8 = auVar12._8_8_;
  uVar3 = auVar12._0_8_;
  if (iStack0000000000000010 == 0) {
    return;
  }
  iStack_80 = func_0x00af7480(puStack0000000000000008,*(undefined8 *)(iStack0000000000000010 + 0xc0)
                              ,*(undefined8 *)(iStack0000000000000010 + 200));
  if ((extraout_BL == '\0') || (iStack_80 == 0)) {
    uStack_60 = func_0x0040ab80(uVar3,uVar8);
    puStack_68 = &UNK_00c42c20;
    uStack_50 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_58 = &UNK_00c42c20;
    auVar12 = func_0x004cc9c0(&UNK_00d117f9,0x33,&puStack_68,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar12._0_8_,auVar12._8_8_);
    return;
  }
  if (iStack0000000000000020 != 0) {
    uVar5 = iStack0000000000000020 << 1;
    iVar4 = func_0x0044af40(&UNK_00c42ea0,0);
    iVar6 = iStack0000000000000020;
    iVar7 = iStack0000000000000018;
    uVar10 = 0;
    for (iVar9 = 0; iVar9 < iVar6; iVar9 = iVar9 + 1) {
      uVar11 = uVar10 + 2;
      uVar1 = (&UNK_00cde343)[*(byte *)(iVar7 + iVar9) >> 4];
      uVar2 = (&UNK_00cde343)[*(byte *)(iVar7 + iVar9) & 0xf];
      if (uVar5 < uVar11) {
        func_0x0044b020(&UNK_00c42ea0,iVar4,uVar10,uVar5,uVar11);
        uVar11 = extraout_RBX + 2;
        iVar4 = extraout_RAX;
        iVar6 = iStack0000000000000020;
        iVar7 = iStack0000000000000018;
        uVar5 = extraout_RCX;
      }
      *(undefined1 *)(iVar4 + uVar10) = uVar1;
      *(undefined1 *)(iVar4 + 1 + uVar10) = uVar2;
      uVar10 = uVar11;
    }
    auVar12 = func_0x0044ee40(0,iVar4,uVar10);
    uStack_40 = func_0x0040ab80(uVar3,uVar8);
    puStack_48 = &UNK_00c42c20;
    uStack_30 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_38 = &UNK_00c42c20;
    uStack_20 = func_0x0040ab00(iStack0000000000000020);
    puStack_28 = &UNK_00c42360;
    uStack_10 = func_0x0040ab80(auVar12._0_8_,auVar12._8_8_);
    puStack_18 = &UNK_00c42c20;
    auVar12 = func_0x004cc9c0(&UNK_00d24683,0x4a,&puStack_48,4,4);
    func_0x00530e00(*puStack0000000000000008,auVar12._0_8_,auVar12._8_8_);
  }
  puStack_90 = (undefined4 *)func_0x00a5ef20(puStack0000000000000008,iStack0000000000000010);
  if (puStack_90 == (undefined4 *)0x0) {
    uStack_60 = func_0x0040ab80(uVar3,uVar8);
    puStack_68 = &UNK_00c42c20;
    uStack_50 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_58 = &UNK_00c42c20;
    auVar12 = func_0x004cc9c0(&UNK_00d24639,0x4a,&puStack_68,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar12._0_8_,auVar12._8_8_);
    func_0x00ae7be0(puStack0000000000000008,iStack0000000000000010,iStack_80,&UNK_00cf1a20,0x1a,
                    &UNK_00cedbf1,0x17);
    return;
  }
  auVar12 = *(undefined1 (*) [16])(puStack_90 + 0x2a);
  if (*(int *)(puStack_90 + 0x2c) == 0) {
    auVar12 = func_0x00b08d20(*(undefined8 *)(puStack_90 + 6));
  }
  uStack_88 = auVar12._0_8_;
  func_0x00a5bcc0(puStack0000000000000008,puStack_90,&UNK_00d0016d,0x23);
  uStack_40 = func_0x0040ab80(uVar3,uVar8);
  puStack_48 = &UNK_00c42c20;
  uStack_30 = func_0x0040ab80(*(undefined8 *)(iStack_80 + 0x50),*(undefined8 *)(iStack_80 + 0x58));
  puStack_38 = &UNK_00c42c20;
  uStack_20 = func_0x0040ab80(uStack_88,auVar12._8_8_);
  puStack_28 = &UNK_00c42c20;
  uStack_10 = func_0x0040aa80(*puStack_90);
  puStack_18 = &UNK_00c423e0;
  auVar13 = func_0x004cc9c0(&UNK_00d20deb,0x46,&puStack_48,4,4);
  func_0x00530e00(*puStack0000000000000008,auVar13._0_8_,auVar13._8_8_);
  puStack_70 = (undefined *)func_0x0040ab80(uStack_88,auVar12._8_8_);
  puStack_78 = &UNK_00c42c20;
  auVar12 = func_0x004cc9c0(&UNK_00cea226,0x16,&puStack_78,1,1);
  func_0x00ae7be0(puStack0000000000000008,iStack0000000000000010,iStack_80,auVar12._0_8_,
                  auVar12._8_8_,&UNK_00cedbf1,0x17);
  return;
}

