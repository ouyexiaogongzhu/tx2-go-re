
undefined1  [16]
func_805ae0(int param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,undefined8 param_5,
           undefined8 param_6,undefined8 param_7)

{
  byte bVar1;
  byte *pbVar2;
  byte *extraout_RAX;
  byte *extraout_RAX_00;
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
  undefined8 uStack0000000000000020;
  undefined8 uStack0000000000000030;
  
  uStack0000000000000020 = param_4;
  uStack0000000000000030 = param_6;
  while (&uStack0000000000000000 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  if (param_1 < 1) {
    bVar1 = 0;
  }
  else if (param_1 == 1) {
    bVar1 = 1;
  }
  else {
    bVar1 = 2;
  }
  if (bVar1 == 0) {
    auVar7._0_8_ = func_0x0040d440(&UNK_00c45360);
    auVar7._8_8_ = 1;
    return auVar7;
  }
  auVar7 = func_0x00805240(uStack0000000000000020,param_5,uStack0000000000000030,param_7);
  auVar7._8_8_ = auVar7._8_8_;
  uVar6 = auVar7._8_8_ + 5;
  pbVar2 = (byte *)func_0x0044af40(&UNK_00c42ea0,0);
  if (uVar6 == 0) {
    func_0x0044b020(&UNK_00c42ea0,pbVar2,0,0,1);
    iVar3 = extraout_RBX + 1;
    pbVar2 = extraout_RAX;
    uVar6 = extraout_RCX;
  }
  else {
    iVar3 = 1;
  }
  *pbVar2 = bVar1;
  uVar4 = iVar3 + 2;
  if (uVar6 < uVar4) {
    func_0x0044b020(&UNK_00c42ea0,pbVar2,iVar3);
    uVar4 = extraout_RBX_00 + 2;
    pbVar2 = extraout_RAX_00;
    uVar6 = extraout_RCX_00;
  }
  pbVar2[iVar3] = 0;
  pbVar2[iVar3 + 1] = auVar7[8];
  uVar5 = uVar4 + auVar7._8_8_;
  if (uVar6 < uVar5) {
    pbVar2 = (byte *)func_0x0044b020(&UNK_00c42ea0,pbVar2,uVar4,uVar6,uVar5,bVar1);
    uVar6 = extraout_RCX_01;
  }
  func_0x00465cc0(pbVar2 + uVar4,auVar7._0_8_,auVar7._8_8_);
  if (1 < bVar1) {
    uVar4 = uVar4 + auVar7._8_8_ + 3;
    if (uVar6 < uVar4) {
      auVar7 = func_0x0044b020(&UNK_00c42ea0,pbVar2,uVar5);
      pbVar2 = auVar7._0_8_;
      uVar4 = auVar7._8_8_ + 3;
    }
    pbVar2[uVar5] = 1;
    pbVar2[uVar5 + 1] = (byte)param_3;
    pbVar2[uVar5 + 2] = (byte)((uint)param_3 >> 8);
    uVar5 = uVar4;
  }
  auVar8._8_8_ = uVar5;
  auVar8._0_8_ = pbVar2;
  return auVar8;
}

