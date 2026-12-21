
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_806740(undefined4 param_1,undefined2 param_2,undefined2 param_3,undefined8 param_4,
                undefined8 param_5,undefined8 param_6)

{
  undefined8 extraout_RCX;
  int extraout_RDI;
  int unaff_R14;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar1 [16];
  undefined1 uStack_5d;
  undefined4 uStack_5c;
  int iStack_58;
  uint uStack_50;
  undefined8 uStack_48;
  undefined2 uStack_3d;
  undefined2 uStack_3b;
  undefined1 uStack_39;
  undefined3 uStack_38;
  undefined5 uStack_35;
  undefined3 uStack_30;
  undefined5 uStack_2d;
  undefined8 uStack_28;
  undefined2 *puStack_20;
  undefined8 uStack_18;
  undefined8 uStack_10;
  
  while( true ) {
    if (*(undefined8 **)(unaff_R14 + 0x10) < &uStack_18) break;
    func_0x00462c60();
  }
  uStack_39 = (undefined1)((uint)in_XMM15_Qa >> 0x20);
  uStack_38 = (undefined3)in_XMM15_Qa;
  uStack_35 = (undefined5)((uint)in_XMM15_Qa >> 0x18);
  uStack_30 = (undefined3)in_XMM15_Qb;
  uStack_2d = (undefined5)((uint)in_XMM15_Qb >> 0x18);
  uStack_5c = param_1;
  uStack_3d = param_2;
  uStack_3b = param_3;
  uStack_18 = param_6;
  uStack_10 = param_5;
  func_0x00806d80(param_4);
  auVar1 = func_0x007eeda0();
  if (extraout_RDI != 0) {
    uStack_5d = 0;
    auVar1._8_8_ = 1;
    auVar1._0_8_ = &uStack_5d;
  }
  uStack_50 = auVar1._8_8_ + 4;
  if (uStack_50 < 0x16) {
    puStack_20 = &uStack_3d;
    uStack_48 = 0x15;
  }
  else {
    iStack_58 = auVar1._8_8_;
    uStack_28 = auVar1._0_8_;
    puStack_20 = (undefined2 *)func_0x0044b020(&UNK_00c42ea0,&uStack_3d,4,0x15);
    auVar1._8_8_ = iStack_58;
    auVar1._0_8_ = uStack_28;
    uStack_48 = extraout_RCX;
  }
  func_0x00465cc0(puStack_20 + 2,auVar1._0_8_,auVar1._8_8_);
  func_803bc0(tx2_internal_config_AvatarQuestDataUpdateMsgID,uStack_5c,
              _tx2_internal_config_AvatarQuestDataUpdateSubIdx,puStack_20,uStack_50,uStack_48,
              uStack_10,uStack_18);
  return;
}

