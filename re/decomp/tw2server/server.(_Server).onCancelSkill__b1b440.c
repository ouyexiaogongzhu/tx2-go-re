
void func_b1b440(undefined8 *param_1,int param_2,undefined8 param_3,int param_4)

{
  undefined8 uVar1;
  int iVar2;
  int iVar3;
  undefined8 uVar4;
  char extraout_BL;
  char extraout_BL_00;
  int unaff_R14;
  undefined1 auVar5 [16];
  undefined1 auVar6 [16];
  undefined8 *puStack0000000000000008;
  int iStack0000000000000010;
  undefined8 uStack0000000000000018;
  int iStack0000000000000020;
  undefined *puStack_108;
  undefined8 uStack_100;
  undefined *puStack_f8;
  undefined *puStack_f0;
  undefined *puStack_e8;
  undefined *puStack_e0;
  undefined *puStack_d8;
  undefined8 uStack_d0;
  undefined *puStack_c8;
  undefined8 uStack_c0;
  undefined *puStack_b8;
  undefined8 uStack_b0;
  undefined *puStack_a8;
  undefined8 uStack_a0;
  undefined *puStack_98;
  undefined8 uStack_90;
  undefined *puStack_88;
  undefined8 uStack_80;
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
  uStack0000000000000018 = param_3;
  iStack0000000000000010 = param_2;
  iStack0000000000000020 = param_4;
  while (&puStack_f8 <= *(undefined ***)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  if (iStack0000000000000010 == 0) {
    return;
  }
  iVar2 = func_0x00af7480(puStack0000000000000008,*(undefined8 *)(iStack0000000000000010 + 0xc0),
                          *(undefined8 *)(iStack0000000000000010 + 200));
  if ((extraout_BL == '\0') || (iVar2 == 0)) {
    uStack_100 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                 *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_108 = &UNK_00c42c20;
    puStack_f8 = &UNK_00c42360;
    puStack_f0 = &UNK_0100fff0;
    puStack_e0 = (undefined *)func_0x0040ab00(iStack0000000000000020 + 5);
    puStack_e8 = &UNK_00c42360;
    auVar5 = func_0x004cc9c0(&UNK_00d431af,0x71,&puStack_108,3,3);
    func_0x00530e00(*puStack0000000000000008,auVar5._0_8_,auVar5._8_8_);
    return;
  }
  uVar1 = *(undefined8 *)(iVar2 + 0x18);
  iVar3 = func_0x00b16960(uVar1);
  uStack_100 = func_0x0040ab80(*(undefined8 *)(iVar2 + 0x50),*(undefined8 *)(iVar2 + 0x58));
  puStack_108 = &UNK_00c42c20;
  puStack_f0 = (undefined *)func_0x0040aa80(uVar1);
  puStack_f8 = &UNK_00c423e0;
  puStack_e8 = &UNK_00c42360;
  puStack_e0 = &UNK_0100fe40;
  auVar5 = func_0x004cc9c0(&UNK_00d584e2,0xae,&puStack_108,3,3);
  auVar5 = func_0x00b19da0(puStack0000000000000008,iVar2,auVar5._0_8_,auVar5._8_8_,&UNK_00dc0cd8);
  if ((extraout_BL_00 == '\0') || (iVar3 == 0)) {
    uStack_d0 = func_0x0040ab80(*(undefined8 *)(iVar2 + 0x50),*(undefined8 *)(iVar2 + 0x58));
    puStack_d8 = &UNK_00c42c20;
    uStack_c0 = func_0x0040aa80(uVar1);
    puStack_c8 = &UNK_00c423e0;
    uStack_b0 = func_0x0040ab00(auVar5._0_8_);
    puStack_b8 = &UNK_00c42360;
    uStack_a0 = func_0x0040ab00(auVar5._8_8_);
    puStack_a8 = &UNK_00c42360;
    auVar5 = func_0x004cc9c0(&UNK_00d5eae4,0xcc,&puStack_d8,4,4);
    func_0x00530e00(*puStack0000000000000008,auVar5._0_8_,auVar5._8_8_);
    return;
  }
  auVar6 = func_0x00a24020(*(undefined8 *)(iVar3 + 0x10));
  uVar4 = func_0x004b2c40(*(undefined8 *)(iVar3 + 0x20),*(undefined8 *)(iVar3 + 0x28),
                          *(undefined8 *)(iVar3 + 0x30));
  uVar4 = func_0x004b2860(uVar4,1000000);
  func_0x00465619();
  uStack_90 = func_0x0040ab80(*(undefined8 *)(iVar2 + 0x50),*(undefined8 *)(iVar2 + 0x58));
  puStack_98 = &UNK_00c42c20;
  uStack_80 = func_0x0040aa80(uVar1);
  puStack_88 = &UNK_00c423e0;
  puStack_78 = &UNK_00c42360;
  puStack_70 = &UNK_01010088;
  uStack_60 = func_0x0040ab80(auVar6._0_8_,auVar6._8_8_);
  puStack_68 = &UNK_00c42c20;
  uStack_50 = func_0x0040aa80(*(undefined4 *)(iVar3 + 8));
  puStack_58 = &UNK_00c423e0;
  uStack_40 = func_0x0040ab00(uVar4);
  puStack_48 = &UNK_00c9d680;
  uStack_30 = func_0x0040ab00(*(int *)(iVar3 + 0x18) * 1000000);
  puStack_38 = &UNK_00c9d680;
  uStack_20 = func_0x0040ab00(auVar5._0_8_);
  puStack_28 = &UNK_00c42360;
  uStack_10 = func_0x0040ab00(auVar5._8_8_);
  puStack_18 = &UNK_00c42360;
  auVar5 = func_0x004cc9c0(&UNK_00d66fe8,0x13d,&puStack_98,9,9);
  func_0x00530e00(*puStack0000000000000008,auVar5._0_8_,auVar5._8_8_);
  return;
}

