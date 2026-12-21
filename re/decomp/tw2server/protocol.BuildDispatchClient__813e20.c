
void func_813e20(undefined4 param_1,undefined8 param_2,undefined8 param_3,int param_4,
                undefined8 param_5,undefined8 param_6,undefined8 param_7)

{
  undefined1 *extraout_RAX;
  uint extraout_RCX;
  uint extraout_RCX_00;
  int extraout_RBX;
  int extraout_RDI;
  int unaff_R14;
  undefined1 auVar1 [16];
  undefined8 uStack0000000000000010;
  undefined8 uStack0000000000000018;
  int iStack0000000000000020;
  undefined8 uStack0000000000000028;
  undefined1 uStack_4d;
  undefined4 uStack_4c;
  int iStack_48;
  int iStack_40;
  uint uStack_38;
  uint uStack_30;
  undefined8 uStack_28;
  undefined1 *puStack_20;
  undefined8 uStack_18;
  undefined8 uStack_10;
  
  uStack0000000000000018 = param_3;
  uStack0000000000000010 = param_2;
  uStack0000000000000028 = param_5;
  iStack0000000000000020 = param_4;
  while (&uStack_10 <= *(undefined8 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  uStack_38 = iStack0000000000000020 + 3;
  uStack_4c = param_1;
  uStack_18 = param_6;
  uStack_10 = param_7;
  puStack_20 = (undefined1 *)func_0x0044af40(&UNK_00c42ea0,0,uStack_38);
  if (uStack_38 < 2) {
    func_0x0044b020(&UNK_00c42ea0,puStack_20,0,uStack_38,2);
    iStack_40 = extraout_RBX + 2;
    puStack_20 = extraout_RAX;
    uStack_38 = extraout_RCX;
  }
  else {
    iStack_40 = 2;
  }
  *puStack_20 = (char)uStack0000000000000010;
  puStack_20[1] = (char)((uint)uStack0000000000000010 >> 8);
  auVar1 = func_0x007eeda0(uStack0000000000000018,iStack0000000000000020,uStack0000000000000028);
  if (extraout_RDI != 0) {
    uStack_4d = 0;
    auVar1._8_8_ = 1;
    auVar1._0_8_ = &uStack_4d;
  }
  uStack_30 = iStack_40 + auVar1._8_8_;
  if (uStack_38 < uStack_30) {
    iStack_48 = auVar1._8_8_;
    uStack_28 = auVar1._0_8_;
    puStack_20 = (undefined1 *)func_0x0044b020(&UNK_00c42ea0,puStack_20);
    auVar1._8_8_ = iStack_48;
    auVar1._0_8_ = uStack_28;
    uStack_38 = extraout_RCX_00;
  }
  func_0x00465cc0(puStack_20 + iStack_40,auVar1._0_8_,auVar1._8_8_);
  func_803a60(tx2_internal_config_AvatarDispatchClientMsgID,uStack_4c,puStack_20,uStack_30,uStack_38
              ,uStack_18,uStack_10);
  return;
}

