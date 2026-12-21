
void func_a7bec0(undefined8 *param_1,int param_2,undefined8 param_3,undefined8 param_4,
                undefined8 param_5)

{
  int iVar1;
  int iVar2;
  char extraout_CL;
  char extraout_BL;
  int iVar3;
  undefined8 extraout_RSI;
  undefined8 extraout_RDI;
  int unaff_R14;
  undefined1 auVar4 [16];
  undefined1 auVar5 [16];
  undefined8 *puStack0000000000000008;
  int iStack0000000000000010;
  undefined8 uStack0000000000000018;
  undefined8 uStack0000000000000020;
  undefined8 uStack0000000000000028;
  undefined *puStack_a8;
  undefined8 uStack_a0;
  undefined *puStack_98;
  undefined *puStack_90;
  undefined *puStack_88;
  undefined8 uStack_80;
  undefined *puStack_78;
  undefined8 uStack_70;
  undefined *puStack_68;
  undefined *puStack_60;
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
  uStack0000000000000028 = param_5;
  uStack0000000000000020 = param_4;
  while (&puStack_78 <= *(undefined ***)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  if (iStack0000000000000010 == 0) {
    return;
  }
  iVar1 = func_0x00af7480(puStack0000000000000008,*(undefined8 *)(iStack0000000000000010 + 0xc0),
                          *(undefined8 *)(iStack0000000000000010 + 200));
  if ((extraout_BL == '\0') || (iVar1 == 0)) {
    puStack_98 = &UNK_00c42360;
    puStack_90 = &UNK_0100fe50;
    uStack_80 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_88 = &UNK_00c42c20;
    auVar4 = func_0x004cc9c0(&UNK_00d1c92a,0x40,&puStack_98,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar4._0_8_,auVar4._8_8_);
    return;
  }
  auVar4 = func_0x00a7b800(uStack0000000000000018,uStack0000000000000020,uStack0000000000000028);
  iVar3 = auVar4._8_8_;
  iVar2 = auVar4._0_8_;
  if (extraout_CL == '\0') {
    uStack_70 = func_0x0040ab80(*(undefined8 *)(iVar1 + 0x50),*(undefined8 *)(iVar1 + 0x58));
    puStack_78 = &UNK_00c42c20;
    puStack_68 = &UNK_00c42360;
    puStack_60 = &UNK_0100fe50;
    uStack_50 = func_0x0040ab80(extraout_RDI,extraout_RSI);
    puStack_58 = &UNK_00c42c20;
    auVar4 = func_0x004cc9c0(&UNK_00d1b034,0x3e,&puStack_78,3,3);
    func_0x00530e00(*puStack0000000000000008,auVar4._0_8_,auVar4._8_8_);
    return;
  }
  uStack_a0 = func_0x0040ab00();
  puStack_a8 = &UNK_00c42360;
  auVar5 = func_0x004cc9c0(&UNK_00cde00a,0xf,&puStack_a8,1,1);
  func_0x00a75080(puStack0000000000000008,iStack0000000000000010,iVar1,auVar5._0_8_,auVar5._8_8_);
  auVar5 = func_0x004c3000(&UNK_00cdea53,0x10);
  if ((((auVar5._8_8_ == 1) && (*auVar5._0_8_ == '0')) && (*(int *)(iVar1 + 0x448) == iVar2)) &&
     (*(int *)(iVar1 + 0x450) == iVar3)) {
    uStack_40 = func_0x0040ab80(*(undefined8 *)(iVar1 + 0x50),*(undefined8 *)(iVar1 + 0x58));
    puStack_48 = &UNK_00c42c20;
    uStack_30 = func_0x0040ab00(iVar2);
    puStack_38 = &UNK_00c42360;
    uStack_20 = func_0x0040ab00(iVar3);
    puStack_28 = &UNK_00c42360;
    uStack_10 = func_0x0040ab80(extraout_RDI,extraout_RSI);
    puStack_18 = &UNK_00c42c20;
    auVar4 = func_0x004cc9c0(&UNK_00d3da71,0x68,&puStack_48,4,4);
    func_0x00530e00(*puStack0000000000000008,auVar4._0_8_,auVar4._8_8_);
    return;
  }
  *(undefined1 (*) [16])(iVar1 + 0x448) = auVar4;
  uStack_40 = func_0x0040ab80(*(undefined8 *)(iVar1 + 0x50),*(undefined8 *)(iVar1 + 0x58));
  puStack_48 = &UNK_00c42c20;
  uStack_30 = func_0x0040ab00(iVar2);
  puStack_38 = &UNK_00c42360;
  uStack_20 = func_0x0040ab00(iVar3);
  puStack_28 = &UNK_00c42360;
  uStack_10 = func_0x0040ab80(extraout_RDI,extraout_RSI);
  puStack_18 = &UNK_00c42c20;
  auVar4 = func_0x004cc9c0(&UNK_00d0640c,0x28,&puStack_48,4,4);
  func_0x00530e00(*puStack0000000000000008,auVar4._0_8_,auVar4._8_8_);
  func_0x00a7c480(puStack0000000000000008,iVar1,iVar2,iVar3);
  return;
}

