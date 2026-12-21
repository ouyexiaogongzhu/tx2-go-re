
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_80cc00(double param_1,undefined4 param_2,undefined8 param_3,undefined8 param_4,
                undefined8 param_5,int param_6,undefined8 param_7,undefined8 param_8,
                undefined8 param_9)

{
  undefined1 *puVar1;
  undefined1 *extraout_RAX;
  uint extraout_RCX;
  uint extraout_RCX_00;
  uint extraout_RCX_01;
  int extraout_RBX;
  uint uVar2;
  int extraout_RDI;
  int unaff_R14;
  undefined1 auVar3 [16];
  undefined8 uStack0000000000000010;
  undefined8 uStack0000000000000018;
  double dStack0000000000000020;
  undefined8 uStack0000000000000028;
  int iStack0000000000000030;
  undefined8 uStack0000000000000038;
  undefined1 uStack_59;
  float fStack_58;
  undefined4 uStack_54;
  int iStack_50;
  int iStack_48;
  uint uStack_40;
  uint uStack_38;
  uint uStack_30;
  undefined8 uStack_28;
  undefined1 *puStack_20;
  undefined8 uStack_18;
  undefined8 uStack_10;
  
  uStack0000000000000018 = param_4;
  uStack0000000000000010 = param_3;
  iStack0000000000000030 = param_6;
  uStack0000000000000028 = param_5;
  uStack0000000000000038 = param_7;
  dStack0000000000000020 = param_1;
  while (&puStack_20 <= *(undefined1 ***)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  uStack_40 = iStack0000000000000030 * 0x14 + 0x10;
  uStack_54 = param_2;
  uStack_18 = param_9;
  uStack_10 = param_8;
  puVar1 = (undefined1 *)func_0x0044af40(&UNK_00c42ea0,0,uStack_40);
  if (uStack_40 < 2) {
    func_0x0044b020(&UNK_00c42ea0,puVar1,0,uStack_40,2);
    iStack_48 = extraout_RBX + 2;
    puVar1 = extraout_RAX;
    uVar2 = extraout_RCX;
  }
  else {
    iStack_48 = 2;
    uVar2 = uStack_40;
  }
  *puVar1 = (char)uStack0000000000000010;
  puVar1[1] = (char)uStack0000000000000018;
  fStack_58 = (float)dStack0000000000000020;
  uStack_30 = iStack_48 + 4;
  if (uVar2 < uStack_30) {
    puVar1 = (undefined1 *)func_0x0044b020(&UNK_00c42ea0,puVar1,iStack_48);
    uVar2 = extraout_RCX_00;
  }
  *(float *)(puVar1 + iStack_48) = fStack_58;
  uStack_40 = uVar2;
  puStack_20 = puVar1;
  func_0x0080bfe0(uStack0000000000000028,iStack0000000000000030,uStack0000000000000038);
  auVar3 = func_0x007eeda0();
  if (extraout_RDI != 0) {
    uStack_59 = 0;
    auVar3._8_8_ = 1;
    auVar3._0_8_ = &uStack_59;
  }
  uStack_38 = iStack_48 + auVar3._8_8_ + 4;
  if (uStack_40 < uStack_38) {
    iStack_50 = auVar3._8_8_;
    uStack_28 = auVar3._0_8_;
    puStack_20 = (undefined1 *)func_0x0044b020(&UNK_00c42ea0,puStack_20,uStack_30);
    auVar3._8_8_ = iStack_50;
    auVar3._0_8_ = uStack_28;
    uStack_40 = extraout_RCX_01;
  }
  func_0x00465cc0(puStack_20 + iStack_48 + 4,auVar3._0_8_,auVar3._8_8_);
  func_0x0080d040(tx2_internal_config_DakCMStationIncomeMsgID,
                  _tx2_internal_config_DakCMStationIncomeSubIdx,uStack_54,puStack_20,uStack_38,
                  uStack_40,uStack_10,uStack_18);
  return;
}

