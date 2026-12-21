
void func_80a3c0(int param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                undefined8 param_5,undefined8 param_6,undefined8 param_7)

{
  byte bVar1;
  byte *pbVar2;
  byte *extraout_RAX;
  byte *extraout_RAX_00;
  byte *extraout_RAX_01;
  uint extraout_RCX;
  uint extraout_RCX_00;
  uint extraout_RCX_01;
  uint extraout_RCX_02;
  int iVar3;
  uint uVar4;
  int iVar5;
  int extraout_RBX;
  int extraout_RBX_00;
  int extraout_RBX_01;
  uint uVar6;
  uint uVar7;
  int unaff_R14;
  undefined1 auVar8 [16];
  undefined8 uStack0000000000000020;
  undefined8 uStack0000000000000030;
  undefined1 auStack_88 [128];
  
  uStack0000000000000020 = param_4;
  uStack0000000000000030 = param_6;
  while (auStack_88 + 0x80 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  if (param_1 < 1) {
    bVar1 = 0;
  }
  else if (param_1 == 1) {
    bVar1 = 1;
  }
  else if (param_1 == 2) {
    bVar1 = 2;
  }
  else {
    bVar1 = 3;
  }
  if (bVar1 == 0) {
    func_0x0040d440(&UNK_00c45360);
    return;
  }
  auVar8 = func_0x00805240(uStack0000000000000020,param_5,uStack0000000000000030,param_7);
  iVar5 = auVar8._8_8_;
  uVar7 = iVar5 + 7;
  pbVar2 = (byte *)func_0x0044af40(&UNK_00c42ea0,0);
  if (uVar7 == 0) {
    func_0x0044b020(&UNK_00c42ea0,pbVar2,0,0,1);
    iVar3 = extraout_RBX + 1;
    pbVar2 = extraout_RAX;
    uVar7 = extraout_RCX;
  }
  else {
    iVar3 = 1;
  }
  *pbVar2 = bVar1;
  uVar6 = iVar3 + 3;
  if (uVar7 < uVar6) {
    func_0x0044b020(&UNK_00c42ea0,pbVar2,iVar3);
    uVar6 = extraout_RBX_00 + 3;
    pbVar2 = extraout_RAX_00;
    uVar7 = extraout_RCX_00;
  }
  pbVar2[iVar3] = 0;
  pbVar2[iVar3 + 1] = (byte)param_3;
  pbVar2[iVar3 + 2] = (byte)((uint)param_3 >> 8);
  if (1 < bVar1) {
    uVar4 = uVar6 + 2;
    if (uVar7 < uVar4) {
      func_0x0044b020(&UNK_00c42ea0,pbVar2,uVar6,uVar7,uVar4);
      uVar4 = extraout_RBX_01 + 2;
      pbVar2 = extraout_RAX_01;
      uVar7 = extraout_RCX_01;
    }
    pbVar2[uVar6] = 1;
    pbVar2[uVar6 + 1] = auVar8[8];
    uVar6 = uVar4 + iVar5;
    if (uVar7 < uVar6) {
      pbVar2 = (byte *)func_0x0044b020(&UNK_00c42ea0,pbVar2,uVar4,uVar7,uVar6,bVar1);
      uVar7 = extraout_RCX_02;
    }
    func_0x00465cc0(pbVar2 + uVar4,auVar8._0_8_,iVar5);
  }
  if (2 < bVar1) {
    if (uVar7 < uVar6 + 2) {
      pbVar2 = (byte *)func_0x0044b020(&UNK_00c42ea0,pbVar2,uVar6,uVar7,uVar6 + 2);
    }
    pbVar2[uVar6] = 2;
    pbVar2[uVar6 + 1] = 0;
  }
  return;
}

