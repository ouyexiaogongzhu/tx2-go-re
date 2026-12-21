
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_80cec0(undefined4 param_1,undefined1 param_2,undefined1 param_3,undefined8 param_4,
                undefined8 param_5,undefined8 param_6)

{
  undefined8 extraout_RCX;
  int extraout_RDI;
  int unaff_R14;
  undefined8 in_XMM15_Qa;
  undefined1 auVar1 [16];
  undefined1 uStack_55;
  undefined4 uStack_54;
  int iStack_50;
  uint uStack_48;
  undefined8 uStack_40;
  undefined1 uStack_38;
  undefined1 uStack_37;
  undefined6 uStack_36;
  undefined8 uStack_28;
  undefined1 *puStack_20;
  undefined8 uStack_18;
  undefined8 uStack_10;
  
  while (&uStack_18 <= *(undefined8 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  uStack_36 = (undefined6)((uint)in_XMM15_Qa >> 0x10);
  _uStack_38 = CONCAT11(param_3,param_2);
  uStack_54 = param_1;
  uStack_18 = param_5;
  uStack_10 = param_6;
  func_0x00806d80(param_4);
  auVar1 = func_0x007eeda0();
  if (extraout_RDI != 0) {
    uStack_55 = 0;
    auVar1._8_8_ = 1;
    auVar1._0_8_ = &uStack_55;
  }
  uStack_48 = auVar1._8_8_ + 2;
  if (uStack_48 < 0x11) {
    puStack_20 = &uStack_38;
    uStack_40 = 0x10;
  }
  else {
    iStack_50 = auVar1._8_8_;
    uStack_28 = auVar1._0_8_;
    puStack_20 = (undefined1 *)func_0x0044b020(&UNK_00c42ea0,&uStack_38,2,0x10);
    auVar1._8_8_ = iStack_50;
    auVar1._0_8_ = uStack_28;
    uStack_40 = extraout_RCX;
  }
  func_0x00465cc0(puStack_20 + 2,auVar1._0_8_,auVar1._8_8_);
  func_0x0080d040(tx2_internal_config_DakCMStationCorpusMsgID,
                  _tx2_internal_config_DakCMStationCorpusSubIdx,uStack_54,puStack_20,uStack_48,
                  uStack_40,uStack_18,uStack_10);
  return;
}

