
void func_9b0720(undefined8 *param_1,int param_2,undefined8 param_3,undefined8 param_4)

{
  int iVar1;
  undefined8 uVar2;
  char extraout_BL;
  int unaff_R14;
  undefined1 auVar3 [16];
  undefined8 *puStack0000000000000008;
  int iStack0000000000000010;
  undefined8 uStack0000000000000018;
  undefined8 uStack0000000000000020;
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
  uStack0000000000000020 = param_4;
  while (&uStack_30 <= *(undefined8 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  if (iStack0000000000000010 == 0) {
    return;
  }
  iVar1 = func_0x00af7480(puStack0000000000000008,*(undefined8 *)(iStack0000000000000010 + 0xc0),
                          *(undefined8 *)(iStack0000000000000010 + 200));
  if ((extraout_BL == '\0') || (iVar1 == 0)) {
    uStack_60 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_68 = &UNK_00c42c20;
    auVar3 = func_0x004cc9c0(&UNK_00d17caa,0x3a,&puStack_68,1,1);
    func_0x00530e00(*puStack0000000000000008,auVar3._0_8_,auVar3._8_8_);
    return;
  }
  if (tx2_internal_config_ConsignEnabled == '\0') {
    uStack_60 = func_0x0040ab80(*(undefined8 *)(iVar1 + 0x50),*(undefined8 *)(iVar1 + 0x58));
    puStack_68 = &UNK_00c42c20;
    auVar3 = func_0x004cc9c0(&UNK_00d285df,0x4e,&puStack_68,1,1);
    func_0x00530e00(*puStack0000000000000008,auVar3._0_8_,auVar3._8_8_);
    return;
  }
  auVar3 = func_0x009ade20(puStack0000000000000008,iStack0000000000000010,iVar1);
  uVar2 = func_0x009ad3a0(puStack0000000000000008,iStack0000000000000010,iVar1,&UNK_00cd96bb,0xc);
  func_0x00465630();
  uStack_50 = func_0x0040ab80(*(undefined8 *)(iVar1 + 0x50),*(undefined8 *)(iVar1 + 0x58));
  puStack_58 = &UNK_00c42c20;
  uStack_40 = func_0x0040ab00(uStack0000000000000020);
  puStack_48 = &UNK_00c42360;
  uStack_30 = func_0x0040ab00(uVar2);
  puStack_38 = &UNK_00c42360;
  uStack_20 = func_0x0040ab00(auVar3._0_8_);
  puStack_28 = &UNK_00c42360;
  uStack_10 = func_0x0040ab00(auVar3._8_8_);
  puStack_18 = &UNK_00c42360;
  auVar3 = func_0x004cc9c0(&UNK_00d47828,0x7a,&puStack_58,5,5);
  func_0x00530e00(*puStack0000000000000008,auVar3._0_8_,auVar3._8_8_);
  return;
}

