
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_814d00(undefined4 param_1,undefined8 param_2,undefined8 param_3,undefined1 param_4,
                undefined8 param_5,undefined8 param_6,undefined8 param_7,undefined8 param_8,
                undefined8 param_9,undefined1 param_10,undefined8 param_11,undefined8 param_12,
                undefined4 param_13,undefined8 param_14,undefined8 param_15,undefined1 param_16)

{
  uint extraout_RCX;
  uint extraout_RCX_00;
  int extraout_RDI;
  int extraout_RDI_00;
  int unaff_R14;
  undefined8 in_XMM15_Qa;
  undefined1 auVar1 [16];
  undefined1 auVar2 [16];
  undefined8 uStack0000000000000040;
  undefined8 uStack0000000000000048;
  undefined8 uStack0000000000000050;
  undefined8 in_stack_00000058;
  undefined8 in_stack_00000060;
  undefined1 uStack_8e;
  undefined1 uStack_8d;
  undefined4 uStack_8c;
  int iStack_88;
  int iStack_80;
  uint uStack_78;
  uint uStack_70;
  uint uStack_68;
  undefined2 uStack_60;
  undefined1 uStack_5e;
  undefined1 uStack_5d;
  undefined4 uStack_5c;
  undefined1 auStack_48 [24];
  undefined8 uStack_30;
  undefined8 uStack_28;
  undefined2 *puStack_20;
  undefined8 uStack_18;
  undefined8 uStack_10;
  
  uStack0000000000000040 = param_5;
  uStack0000000000000048 = param_6;
  uStack0000000000000050 = param_7;
  uStack_10 = param_8;
  uStack_18 = param_9;
  uStack_8c = param_1;
  while (auStack_48 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    param_13 = uStack_8c;
    param_14 = param_2;
    param_15 = param_3;
    param_16 = param_4;
    in_stack_00000058 = uStack_10;
    in_stack_00000060 = uStack_18;
    func_0x00462c60();
    param_3 = param_15;
    param_2 = param_14;
    uStack_10 = in_stack_00000058;
    uStack_18 = in_stack_00000060;
    param_4 = param_16;
    uStack_8c = param_13;
  }
  uStack_5c = (undefined4)((uint)in_XMM15_Qa >> 0x20);
  _uStack_60 = CONCAT13((char)param_3,CONCAT12(param_4,(short)param_2));
  func_0x00814fa0(&param_10,3,3);
  auVar1 = func_0x007eeda0();
  if (extraout_RDI != 0) {
    uStack_8d = 0;
    auVar1._8_8_ = 1;
    auVar1._0_8_ = &uStack_8d;
  }
  uStack_78 = auVar1._8_8_ + 4;
  if (uStack_78 < 0x31) {
    uStack_70 = 0x30;
    puStack_20 = &uStack_60;
  }
  else {
    iStack_80 = auVar1._8_8_;
    uStack_28 = auVar1._0_8_;
    puStack_20 = (undefined2 *)func_0x0044b020(&UNK_00c42ea0,&uStack_60);
    auVar1._8_8_ = iStack_80;
    auVar1._0_8_ = uStack_28;
    uStack_70 = extraout_RCX;
  }
  func_0x00465cc0(puStack_20 + 2,auVar1._0_8_,auVar1._8_8_);
  func_0x00814fa0(uStack0000000000000040,uStack0000000000000048,uStack0000000000000050);
  auVar2 = func_0x007eeda0();
  if (extraout_RDI_00 != 0) {
    uStack_8e = 0;
    auVar2._8_8_ = 1;
    auVar2._0_8_ = &uStack_8e;
  }
  uStack_68 = auVar2._8_8_ + uStack_78;
  if (uStack_70 < uStack_68) {
    iStack_88 = auVar2._8_8_;
    uStack_30 = auVar2._0_8_;
    puStack_20 = (undefined2 *)func_0x0044b020(&UNK_00c42ea0,puStack_20);
    auVar2._8_8_ = iStack_88;
    auVar2._0_8_ = uStack_30;
    uStack_70 = extraout_RCX_00;
  }
  func_0x00465cc0(uStack_78 + (int)puStack_20,auVar2._0_8_,auVar2._8_8_);
  func_803bc0(tx2_internal_config_AvatarSkillsUpdateMsgID,uStack_8c,
              _tx2_internal_config_AvatarSkillsUpdateSubIdx,puStack_20,uStack_68,uStack_70,uStack_10
              ,uStack_18);
  return;
}

