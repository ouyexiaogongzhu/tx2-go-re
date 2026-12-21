
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_80a6c0(undefined4 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                undefined8 param_5,undefined8 param_6,undefined8 param_7,undefined8 param_8,
                undefined8 param_9,undefined8 param_10,undefined8 param_11)

{
  undefined1 *extraout_RAX;
  undefined1 *extraout_RAX_00;
  uint extraout_RCX;
  uint extraout_RCX_00;
  uint extraout_RCX_01;
  uint extraout_RCX_02;
  int extraout_RBX;
  int extraout_RBX_00;
  uint uVar1;
  int extraout_RDI;
  uint uVar2;
  int unaff_R14;
  undefined1 auVar3 [16];
  undefined8 uStack0000000000000020;
  undefined8 uStack0000000000000028;
  undefined8 uStack0000000000000030;
  undefined8 uStack0000000000000038;
  undefined8 uStack0000000000000048;
  undefined1 uStack_55;
  undefined4 uStack_54;
  int iStack_50;
  int iStack_48;
  uint uStack_40;
  uint uStack_38;
  uint uStack_30;
  undefined8 uStack_28;
  undefined8 uStack_20;
  undefined1 *puStack_18;
  undefined8 uStack_10;
  
  uStack0000000000000028 = param_3;
  uStack0000000000000020 = param_2;
  uStack0000000000000038 = param_5;
  uStack0000000000000030 = param_4;
  uStack0000000000000048 = param_7;
  while (&puStack_18 <= *(undefined1 ***)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  uStack_54 = param_1;
  uStack_10 = param_9;
  auVar3 = func_0x00805240(uStack0000000000000038,param_6,uStack0000000000000048,param_8);
  iStack_48 = auVar3._8_8_;
  uStack_20 = auVar3._0_8_;
  func_0x00806d80(uStack_10);
  auVar3 = func_0x007eeda0();
  if (extraout_RDI != 0) {
    uStack_55 = 0;
    auVar3._8_8_ = 1;
    auVar3._0_8_ = &uStack_55;
  }
  iStack_50 = auVar3._8_8_;
  uStack_28 = auVar3._0_8_;
  uStack_38 = iStack_50 + iStack_48 + 4;
  puStack_18 = (undefined1 *)func_0x0044af40(&UNK_00c42ea0,0);
  if (uStack_38 < 3) {
    func_0x0044b020(&UNK_00c42ea0,puStack_18,0,uStack_38,3);
    uStack_40 = extraout_RBX + 3;
    puStack_18 = extraout_RAX;
    uVar2 = extraout_RCX;
  }
  else {
    uStack_40 = 3;
    uVar2 = uStack_38;
  }
  *puStack_18 = (char)uStack0000000000000020;
  puStack_18[1] = (char)uStack0000000000000028;
  puStack_18[2] = (char)uStack0000000000000030;
  uVar1 = uStack_40 + 1;
  if (uVar2 < uVar1) {
    func_0x0044b020(&UNK_00c42ea0,puStack_18,uStack_40);
    uVar1 = extraout_RBX_00 + 1;
    puStack_18 = extraout_RAX_00;
    uVar2 = extraout_RCX_00;
  }
  puStack_18[uStack_40] = (char)iStack_48;
  uStack_40 = uVar1 + iStack_48;
  if (uVar2 < uStack_40) {
    uStack_30 = uVar1;
    puStack_18 = (undefined1 *)func_0x0044b020(&UNK_00c42ea0,puStack_18,uVar1,uVar2,uStack_40);
    uVar1 = uStack_30;
    uVar2 = extraout_RCX_01;
  }
  uStack_38 = uVar2;
  func_0x00465cc0(puStack_18 + uVar1,uStack_20,iStack_48);
  uStack_30 = iStack_50 + uStack_40;
  if (uStack_38 < uStack_30) {
    puStack_18 = (undefined1 *)func_0x0044b020(&UNK_00c42ea0,puStack_18);
    uStack_38 = extraout_RCX_02;
  }
  func_0x00465cc0(puStack_18 + uStack_40,uStack_28,iStack_50);
  if (_tx2_internal_config_DakCMStationMapSubIdx < 0) {
    func_803a60(tx2_internal_config_DakCMStationMapMsgID,uStack_54,puStack_18,uStack_30,uStack_38,
                param_10,param_11);
    return;
  }
  func_803bc0(tx2_internal_config_DakCMStationMapMsgID,uStack_54,
              _tx2_internal_config_DakCMStationMapSubIdx,puStack_18,uStack_30,uStack_38,param_10,
              param_11);
  return;
}


INFO  REPORT: Save succeeded for processed file: /tw2server.exe (HeadlessAnalyzer)  