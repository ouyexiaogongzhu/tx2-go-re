
undefined1  [64] func_a793a0(int param_1,int param_2,int param_3)

{
  byte bVar1;
  char cVar2;
  byte bVar3;
  byte bVar4;
  undefined8 uVar5;
  undefined8 extraout_RAX;
  uint uVar10;
  undefined8 extraout_RCX;
  uint uVar11;
  undefined1 auVar6 [64];
  uint extraout_RCX_00;
  undefined8 extraout_RBX;
  undefined8 extraout_RBX_00;
  undefined8 uVar12;
  undefined1 auVar7 [64];
  undefined1 auVar8 [64];
  undefined1 auVar9 [64];
  int unaff_R14;
  undefined1 auVar13 [16];
  int iStack0000000000000008;
  undefined *puStack_e8;
  undefined8 uStack_e0;
  undefined *puStack_d8;
  undefined8 uStack_d0;
  undefined *puStack_c8;
  undefined8 uStack_c0;
  undefined *puStack_b8;
  undefined8 uStack_b0;
  undefined *puStack_a8;
  undefined8 uStack_a0;
  undefined *puStack_98;
  undefined *puStack_90;
  undefined *puStack_88;
  undefined *puStack_80;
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
  
  iStack0000000000000008 = param_1;
  while (&puStack_c8 <= *(undefined ***)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  if (param_2 < 5) {
    uStack_e0 = func_0x0040ab00(param_2);
    puStack_e8 = &UNK_00c42360;
    auVar13 = func_0x004cc9c0(&UNK_00d02c29,0x25,&puStack_e8,1,1);
    auVar9._0_48_ = ZEXT848(0);
    auVar9._48_8_ = auVar13._0_8_;
    auVar9._56_8_ = auVar13._8_8_;
    return auVar9;
  }
  uVar11 = param_2 - 5U & -((param_3 - param_2) + 5) >> 0x3f;
  uVar10 = CONCAT71(0,*(byte *)(iStack0000000000000008 + uVar11));
  bVar1 = *(byte *)(iStack0000000000000008 + 1 + uVar11);
  cVar2 = *(char *)(iStack0000000000000008 + 2 + uVar11);
  bVar3 = *(byte *)(iStack0000000000000008 + 3 + uVar11);
  bVar4 = *(byte *)(iStack0000000000000008 + 4 + uVar11);
  if ((((3 < uVar10) || (3 < bVar3)) || (0x17 < bVar1)) || (0x17 < bVar4)) {
    func_0x0046562b();
    uStack_d0 = func_0x0040ab00(extraout_RCX);
    puStack_d8 = &UNK_00c42360;
    uStack_c0 = func_0x0040ab00(bVar3);
    puStack_c8 = &UNK_00c42360;
    uStack_b0 = func_0x0040ab00(bVar1);
    puStack_b8 = &UNK_00c42360;
    uStack_a0 = func_0x0040ab00(bVar4);
    puStack_a8 = &UNK_00c42360;
    puStack_98 = &UNK_00c42360;
    puStack_90 = &UNK_0100fc38;
    puStack_88 = &UNK_00c42360;
    puStack_80 = &UNK_0100fca8;
    auVar13 = func_0x004cc9c0(&UNK_00d1b224,0x3e,&puStack_d8,6,6);
    auVar6._0_48_ = ZEXT848(0);
    auVar6._48_8_ = auVar13._0_8_;
    auVar6._56_8_ = auVar13._8_8_;
    return auVar6;
  }
  if (cVar2 == '\0') {
    uStack_e0 = func_0x0040ab00(0);
    puStack_e8 = &UNK_00c42360;
    auVar13 = func_0x004cc9c0(&UNK_00d0d5a3,0x2f,&puStack_e8,1,1);
    auVar8._0_48_ = ZEXT848(0);
    auVar8._48_8_ = auVar13._0_8_;
    auVar8._56_8_ = auVar13._8_8_;
    return auVar8;
  }
  if (param_2 == 9) {
    uVar5 = 0;
    uVar12 = 0;
    uVar11 = uVar10;
  }
  else {
    uStack_e0 = func_0x0040ab00(param_2);
    puStack_e8 = &UNK_00c42360;
    func_0x004cc9c0(&UNK_00d15761,0x37,&puStack_e8,1,1);
    uVar5 = extraout_RBX;
    uVar11 = extraout_RCX_00;
    uVar12 = extraout_RAX;
  }
  func_0x00465626(uVar5,param_2,uVar11,&puStack_88);
  uStack_70 = func_0x0040ab00(extraout_RBX_00);
  puStack_78 = &UNK_00c42360;
  uStack_60 = func_0x0040ab00(uVar10);
  puStack_68 = &UNK_00c42360;
  uStack_50 = func_0x0040ab00(bVar1);
  puStack_58 = &UNK_00c42360;
  uStack_40 = func_0x0040ab00(cVar2);
  puStack_48 = &UNK_00c42360;
  uStack_30 = func_0x0040ab00(bVar3);
  puStack_38 = &UNK_00c42360;
  uStack_20 = func_0x0040ab00(bVar4);
  puStack_28 = &UNK_00c42360;
  uStack_10 = func_0x0040ab80(uVar12,uVar5);
  puStack_18 = &UNK_00c42c20;
  auVar13 = func_0x004cc9c0(&UNK_00d136b2,0x35,&puStack_78,7,7);
  auVar7[8] = bVar1;
  auVar7._0_8_ = uVar10;
  auVar7._9_7_ = 0;
  auVar7[0x10] = cVar2;
  auVar7._17_7_ = 0;
  auVar7[0x18] = bVar3;
  auVar7._25_7_ = 0;
  auVar7[0x20] = bVar4;
  auVar7._33_7_ = 0;
  auVar7._40_8_ = 1;
  auVar7._48_8_ = auVar13._0_8_;
  auVar7._56_8_ = auVar13._8_8_;
  return auVar7;
}

