
void func_8123a0(undefined4 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                undefined8 param_5)

{
  uint extraout_RCX;
  uint extraout_RCX_00;
  int extraout_RDI;
  int extraout_RDI_00;
  int unaff_R14;
  undefined8 in_XMM15_Qa;
  undefined1 auVar1 [16];
  undefined1 auVar2 [16];
  undefined1 uStack_7a;
  undefined1 uStack_79;
  undefined4 uStack_78;
  undefined4 uStack_74;
  int iStack_70;
  int iStack_68;
  uint uStack_60;
  uint uStack_58;
  uint uStack_50;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined1 auStack_38 [8];
  undefined8 uStack_30;
  undefined8 uStack_28;
  undefined4 *puStack_20;
  undefined8 uStack_18;
  undefined8 uStack_10;
  
  while (auStack_38 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  uStack_78 = 2;
  _uStack_48 = CONCAT44((sdword)((uint)in_XMM15_Qa >> 0x20),2);
  uStack_74 = param_1;
  uStack_50 = param_3;
  uStack_18 = param_4;
  uStack_10 = param_5;
  func_0x00811ea0(param_2);
  auVar1 = func_0x007eeda0();
  if (extraout_RDI != 0) {
    uStack_79 = 0;
    auVar1._8_8_ = 1;
    auVar1._0_8_ = &uStack_79;
  }
  iStack_68 = auVar1._8_8_;
  uStack_60 = iStack_68 + 4;
  if (uStack_60 < 0x19) {
    uStack_58 = 0x18;
    puStack_20 = &uStack_48;
  }
  else {
    uStack_28 = auVar1._0_8_;
    puStack_20 = (undefined4 *)func_0x0044b020(&UNK_00c42ea0,&uStack_48,4,0x18);
    auVar1._8_8_ = iStack_68;
    auVar1._0_8_ = uStack_28;
    uStack_58 = extraout_RCX;
  }
  iStack_68 = auVar1._8_8_;
  func_0x00465cc0(puStack_20 + 1,auVar1._0_8_,iStack_68);
  func_0x00811ea0(uStack_50);
  auVar2 = func_0x007eeda0();
  if (extraout_RDI_00 != 0) {
    uStack_7a = 0;
    auVar2._8_8_ = 1;
    auVar2._0_8_ = &uStack_7a;
  }
  uStack_50 = iStack_68 + auVar2._8_8_ + 4;
  if (uStack_58 < uStack_50) {
    iStack_70 = auVar2._8_8_;
    uStack_30 = auVar2._0_8_;
    puStack_20 = (undefined4 *)func_0x0044b020(&UNK_00c42ea0,puStack_20,uStack_60);
    auVar2._8_8_ = iStack_70;
    auVar2._0_8_ = uStack_30;
    uStack_58 = extraout_RCX_00;
  }
  func_0x00465cc0((int)puStack_20 + iStack_68 + 4,auVar2._0_8_,auVar2._8_8_);
  func_801480(uStack_74,0x30,puStack_20,uStack_50,uStack_58,uStack_18,uStack_10);
  return;
}

