
void func_81a0c0(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                undefined8 param_5,undefined8 param_6,undefined8 param_7,undefined8 param_8,
                undefined8 param_9)

{
  uint uVar1;
  undefined1 *puVar2;
  undefined1 *extraout_RAX;
  undefined1 *extraout_RAX_00;
  undefined1 *extraout_RAX_01;
  uint extraout_RCX;
  uint extraout_RCX_00;
  uint extraout_RCX_01;
  uint extraout_RCX_02;
  uint extraout_RCX_03;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int extraout_RBX;
  int extraout_RBX_00;
  int extraout_RBX_01;
  uint uVar7;
  int unaff_R14;
  undefined1 auVar8 [16];
  undefined1 auVar9 [16];
  undefined8 uStack0000000000000008;
  undefined8 uStack0000000000000018;
  undefined8 uStack0000000000000028;
  undefined8 uStack0000000000000030;
  undefined8 uStack0000000000000038;
  undefined8 uStack0000000000000040;
  undefined8 uStack0000000000000048;
  undefined1 auStack_88 [128];
  
  uStack0000000000000008 = param_1;
  uStack0000000000000018 = param_3;
  uStack0000000000000028 = param_5;
  uStack0000000000000030 = param_6;
  uStack0000000000000038 = param_7;
  uStack0000000000000040 = param_8;
  uStack0000000000000048 = param_9;
  while (auStack_88 + 0x80 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  auVar8 = func_0x00805240();
  iVar5 = auVar8._8_8_;
  auVar9 = func_0x00805240(uStack0000000000000028,uStack0000000000000030,uStack0000000000000038,
                           uStack0000000000000040);
  iVar6 = auVar9._8_8_;
  uVar3 = iVar6 + iVar5 + 6;
  puVar2 = (undefined1 *)func_0x0044af40(&UNK_00c42ea0,0);
  if (uVar3 == 0) {
    func_0x0044b020(&UNK_00c42ea0,puVar2,0,0,1);
    iVar4 = extraout_RBX + 1;
    puVar2 = extraout_RAX;
    uVar3 = extraout_RCX;
  }
  else {
    iVar4 = 1;
  }
  *puVar2 = 3;
  uVar7 = iVar4 + 2;
  if (uVar3 < uVar7) {
    func_0x0044b020(&UNK_00c42ea0,puVar2,iVar4);
    uVar7 = extraout_RBX_00 + 2;
    puVar2 = extraout_RAX_00;
    uVar3 = extraout_RCX_00;
  }
  puVar2[iVar4] = 0;
  puVar2[iVar4 + 1] = auVar8[8];
  uVar1 = uVar7 + iVar5;
  if (uVar3 < uVar1) {
    puVar2 = (undefined1 *)func_0x0044b020(&UNK_00c42ea0,puVar2,uVar7,uVar3,uVar1);
    uVar3 = extraout_RCX_01;
  }
  func_0x00465cc0(puVar2 + uVar7,auVar8._0_8_,iVar5);
  uVar7 = iVar5 + uVar7 + 2;
  if (uVar3 < uVar7) {
    func_0x0044b020(&UNK_00c42ea0,puVar2,uVar1);
    uVar7 = extraout_RBX_01 + 2;
    puVar2 = extraout_RAX_01;
    uVar3 = extraout_RCX_02;
  }
  puVar2[uVar1] = 1;
  puVar2[uVar1 + 1] = auVar9[8];
  uVar1 = uVar7 + iVar6;
  if (uVar3 < uVar1) {
    puVar2 = (undefined1 *)func_0x0044b020(&UNK_00c42ea0,puVar2,uVar7,uVar3,uVar1);
    uVar3 = extraout_RCX_03;
  }
  func_0x00465cc0(puVar2 + uVar7,auVar9._0_8_,iVar6);
  if (uVar3 < iVar6 + uVar7 + 3) {
    puVar2 = (undefined1 *)func_0x0044b020(&UNK_00c42ea0,puVar2,uVar1);
  }
  puVar2[uVar1] = 2;
  puVar2[uVar1 + 1] = (char)uStack0000000000000048;
  puVar2[uVar1 + 2] = (char)((uint)uStack0000000000000048 >> 8);
  return;
}

