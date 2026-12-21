
undefined1  [16]
func_818900(int param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,undefined8 param_5,
           undefined8 param_6)

{
  byte *pbVar1;
  byte *extraout_RAX;
  byte *extraout_RAX_00;
  byte bVar2;
  uint extraout_RCX;
  uint extraout_RCX_00;
  uint extraout_RCX_01;
  int iVar3;
  int extraout_RBX;
  int extraout_RBX_00;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  int unaff_R14;
  undefined1 auVar7 [16];
  undefined1 auVar8 [16];
  undefined1 uStack0000000000000000;
  int iStack0000000000000008;
  undefined8 uStack0000000000000018;
  undefined8 uStack0000000000000028;
  
  iStack0000000000000008 = param_1;
  uStack0000000000000018 = param_3;
  uStack0000000000000028 = param_5;
  while (&uStack0000000000000000 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  auVar7 = func_0x00805240(uStack0000000000000018,param_4,uStack0000000000000028,param_6);
  auVar7._8_8_ = auVar7._8_8_;
  if (iStack0000000000000008 < 1) {
    bVar2 = 0;
  }
  else if (iStack0000000000000008 == 1) {
    bVar2 = 1;
  }
  else {
    bVar2 = 2;
  }
  if (bVar2 == 0) {
    auVar7._0_8_ = func_0x0040d440(&UNK_00c45360);
    auVar7._8_8_ = 1;
    return auVar7;
  }
  uVar6 = auVar7._8_8_ + 4;
  pbVar1 = (byte *)func_0x0044af40(&UNK_00c42ea0,0);
  if (uVar6 == 0) {
    func_0x0044b020(&UNK_00c42ea0,pbVar1,0,0,1);
    iVar3 = extraout_RBX + 1;
    pbVar1 = extraout_RAX;
    uVar6 = extraout_RCX;
  }
  else {
    iVar3 = 1;
  }
  *pbVar1 = bVar2;
  uVar4 = iVar3 + 2;
  if (uVar6 < uVar4) {
    func_0x0044b020(&UNK_00c42ea0,pbVar1,iVar3);
    uVar4 = extraout_RBX_00 + 2;
    pbVar1 = extraout_RAX_00;
    uVar6 = extraout_RCX_00;
  }
  pbVar1[iVar3] = 0;
  pbVar1[iVar3 + 1] = auVar7[8];
  uVar5 = uVar4 + auVar7._8_8_;
  if (uVar6 < uVar5) {
    pbVar1 = (byte *)func_0x0044b020(&UNK_00c42ea0,pbVar1,uVar4,uVar6,uVar5,bVar2);
    uVar6 = extraout_RCX_01;
  }
  func_0x00465cc0(pbVar1 + uVar4,auVar7._0_8_,auVar7._8_8_);
  if (1 < bVar2) {
    uVar4 = uVar4 + auVar7._8_8_ + 2;
    if (uVar6 < uVar4) {
      auVar7 = func_0x0044b020(&UNK_00c42ea0,pbVar1,uVar5);
      pbVar1 = auVar7._0_8_;
      uVar4 = auVar7._8_8_ + 2;
    }
    pbVar1[uVar5] = 1;
    pbVar1[uVar5 + 1] = 0;
    uVar5 = uVar4;
  }
  auVar8._8_8_ = uVar5;
  auVar8._0_8_ = pbVar1;
  return auVar8;
}

