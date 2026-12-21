
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_806420(undefined4 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                undefined8 param_5,undefined8 param_6,undefined8 param_7)

{
  undefined1 *puVar1;
  undefined1 *extraout_RAX;
  uint extraout_RCX;
  uint extraout_RCX_00;
  int iVar2;
  int extraout_RBX;
  int extraout_RDI;
  uint uVar3;
  int unaff_R14;
  undefined1 auVar4 [16];
  undefined8 uStack0000000000000010;
  undefined8 uStack0000000000000018;
  undefined1 uStack_4d;
  undefined4 uStack_4c;
  int iStack_48;
  uint uStack_40;
  uint uStack_38;
  int iStack_30;
  undefined8 uStack_28;
  undefined1 *puStack_20;
  undefined8 uStack_18;
  undefined8 uStack_10;
  
  uStack0000000000000018 = param_3;
  uStack0000000000000010 = param_2;
  while (&uStack_10 <= *(undefined8 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  uStack_4c = param_1;
  uStack_18 = param_6;
  uStack_10 = param_7;
  func_0x00805e20(uStack0000000000000018,param_4,param_5);
  auVar4 = func_0x007eeda0();
  if (extraout_RDI != 0) {
    uStack_4d = 0;
    auVar4._8_8_ = 1;
    auVar4._0_8_ = &uStack_4d;
  }
  iStack_48 = auVar4._8_8_;
  uStack_28 = auVar4._0_8_;
  uStack_38 = iStack_48 + 1;
  puVar1 = (undefined1 *)func_0x0044af40(&UNK_00c42ea0,0);
  if (uStack_38 == 0) {
    func_0x0044b020(&UNK_00c42ea0,puVar1,0,0,1);
    iVar2 = extraout_RBX + 1;
    puVar1 = extraout_RAX;
    uVar3 = extraout_RCX;
  }
  else {
    iVar2 = 1;
    uVar3 = uStack_38;
  }
  *puVar1 = (char)uStack0000000000000010;
  uStack_40 = iVar2 + iStack_48;
  if (uVar3 < uStack_40) {
    iStack_30 = iVar2;
    puVar1 = (undefined1 *)func_0x0044b020(&UNK_00c42ea0,puVar1,iVar2);
    iVar2 = iStack_30;
    uVar3 = extraout_RCX_00;
  }
  uStack_38 = uVar3;
  puStack_20 = puVar1;
  func_0x00465cc0(puVar1 + iVar2,uStack_28,iStack_48);
  if (_tx2_internal_config_BoatCMStationMapSubIdx < 0) {
    func_803a60(tx2_internal_config_BoatCMStationMapMsgID,uStack_4c,puStack_20,uStack_40,uStack_38,
                uStack_18,uStack_10);
    return;
  }
  func_803bc0(tx2_internal_config_BoatCMStationMapMsgID,uStack_4c,
              _tx2_internal_config_BoatCMStationMapSubIdx,puStack_20,uStack_40,uStack_38,uStack_18,
              uStack_10);
  return;
}

