
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_80b820(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined1 param_4,
                undefined8 param_5,undefined8 param_6,undefined8 param_7,undefined8 param_8,
                undefined8 param_9)

{
  undefined8 extraout_RCX;
  int extraout_RDI;
  int unaff_R14;
  undefined8 in_XMM15_Qb;
  undefined1 auVar1 [16];
  undefined8 uStack0000000000000020;
  undefined1 uStack_55;
  undefined4 uStack_54;
  int iStack_50;
  uint uStack_48;
  undefined8 uStack_40;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined1 uStack_30;
  undefined7 uStack_2f;
  undefined8 uStack_28;
  undefined4 *puStack_20;
  undefined8 uStack_18;
  undefined8 uStack_10;
  
  uStack0000000000000020 = param_5;
  while( true ) {
    if (*(undefined8 **)(unaff_R14 + 0x10) < &uStack_18) break;
    func_0x00462c60();
  }
  _uStack_38 = CONCAT44(param_3,param_2);
  _uStack_30 = CONCAT71((int7)((uint)in_XMM15_Qb >> 8),param_4);
  uStack_54 = param_1;
  uStack_18 = param_9;
  uStack_10 = param_8;
  func_0x0080b000(uStack0000000000000020,param_6,param_7);
  auVar1 = func_0x007eeda0();
  if (extraout_RDI != 0) {
    uStack_55 = 0;
    auVar1._8_8_ = 1;
    auVar1._0_8_ = &uStack_55;
  }
  uStack_48 = auVar1._8_8_ + 9;
  if (uStack_48 < 0x11) {
    puStack_20 = &uStack_38;
    uStack_40 = 0x10;
  }
  else {
    iStack_50 = auVar1._8_8_;
    uStack_28 = auVar1._0_8_;
    puStack_20 = (undefined4 *)func_0x0044b020(&UNK_00c42ea0,&uStack_38);
    auVar1._8_8_ = iStack_50;
    auVar1._0_8_ = uStack_28;
    uStack_40 = extraout_RCX;
  }
  func_0x00465cc0((int)puStack_20 + 9,auVar1._0_8_,auVar1._8_8_);
  func_0x0080d040(tx2_internal_config_AvatarCMNpcDialog2MsgID,
                  _tx2_internal_config_AvatarCMNpcDialog2SubIdx,uStack_54,puStack_20,uStack_48,
                  uStack_40,uStack_10,uStack_18);
  return;
}

