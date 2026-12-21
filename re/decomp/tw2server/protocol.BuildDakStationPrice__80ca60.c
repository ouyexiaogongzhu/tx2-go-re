
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_80ca60(double param_1,undefined4 param_2,undefined1 param_3,undefined1 param_4,
                undefined8 param_5,undefined8 param_6,undefined8 param_7)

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
  float fStack_38;
  undefined1 uStack_34;
  undefined1 uStack_33;
  undefined2 uStack_32;
  undefined8 uStack_28;
  float *pfStack_20;
  undefined8 uStack_18;
  undefined8 uStack_10;
  
  while (&uStack_18 <= *(undefined8 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  uStack_32 = (undefined2)((uint)in_XMM15_Qa >> 0x30);
  _fStack_38 = CONCAT15(param_4,CONCAT14(param_3,(float)param_1));
  uStack_54 = param_2;
  uStack_18 = param_7;
  uStack_10 = param_6;
  func_0x00806d80(param_5);
  auVar1 = func_0x007eeda0();
  if (extraout_RDI != 0) {
    uStack_55 = 0;
    auVar1._8_8_ = 1;
    auVar1._0_8_ = &uStack_55;
  }
  uStack_48 = auVar1._8_8_ + 6;
  if (uStack_48 < 0x11) {
    pfStack_20 = &fStack_38;
    uStack_40 = 0x10;
  }
  else {
    iStack_50 = auVar1._8_8_;
    uStack_28 = auVar1._0_8_;
    pfStack_20 = (float *)func_0x0044b020(&UNK_00c42ea0,&fStack_38,6,0x10);
    auVar1._8_8_ = iStack_50;
    auVar1._0_8_ = uStack_28;
    uStack_40 = extraout_RCX;
  }
  func_0x00465cc0((int)pfStack_20 + 6,auVar1._0_8_,auVar1._8_8_);
  func_0x0080d040(tx2_internal_config_DakCMStationPriceMsgID,
                  _tx2_internal_config_DakCMStationPriceSubIdx,uStack_54,pfStack_20,uStack_48,
                  uStack_40,uStack_10,uStack_18);
  return;
}

