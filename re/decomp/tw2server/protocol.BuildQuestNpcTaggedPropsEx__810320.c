
undefined1  [24]
func_810320(undefined2 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
           undefined8 param_5,undefined8 param_6,undefined8 param_7,undefined8 param_8,
           undefined8 param_9)

{
  undefined1 *puVar1;
  undefined1 *extraout_RAX;
  undefined1 *extraout_RAX_00;
  undefined1 *extraout_RAX_01;
  undefined1 *extraout_RAX_02;
  undefined1 *extraout_RAX_03;
  uint extraout_RCX;
  uint extraout_RCX_00;
  uint extraout_RCX_01;
  uint extraout_RCX_02;
  uint extraout_RCX_03;
  uint extraout_RCX_04;
  uint extraout_RCX_05;
  uint uVar3;
  int iVar4;
  uint uVar5;
  undefined1 auVar2 [24];
  int iVar6;
  int iVar7;
  int extraout_RBX;
  int extraout_RBX_00;
  int extraout_RBX_01;
  int extraout_RBX_02;
  int extraout_RBX_03;
  uint uVar8;
  int unaff_R14;
  undefined1 auVar9 [16];
  undefined1 auVar10 [16];
  undefined2 uStack0000000000000008;
  undefined8 uStack0000000000000010;
  undefined8 uStack0000000000000020;
  undefined8 uStack0000000000000030;
  undefined8 uStack0000000000000038;
  undefined8 uStack0000000000000040;
  undefined8 uStack0000000000000048;
  undefined1 auStack_88 [128];
  
  uStack0000000000000010 = param_2;
  uStack0000000000000020 = param_4;
  uStack0000000000000030 = param_6;
  uStack0000000000000038 = param_7;
  uStack0000000000000040 = param_8;
  uStack0000000000000048 = param_9;
  uStack0000000000000008 = param_1;
  while (auStack_88 + 0x80 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  auVar9 = func_0x00810640(uStack0000000000000010,param_3,uStack0000000000000020,param_5);
  iVar6 = auVar9._8_8_;
  auVar10 = func_0x00810640(uStack0000000000000030,uStack0000000000000038,uStack0000000000000040,
                            uStack0000000000000048);
  iVar7 = auVar10._8_8_;
  uVar3 = iVar7 + iVar6 + 7;
  puVar1 = (undefined1 *)func_0x0044af40(&UNK_00c42ea0,0);
  if (uVar3 == 0) {
    func_0x0044b020(&UNK_00c42ea0,puVar1,0,0,1);
    iVar4 = extraout_RBX + 1;
    puVar1 = extraout_RAX;
    uVar3 = extraout_RCX;
  }
  else {
    iVar4 = 1;
  }
  *puVar1 = 3;
  uVar8 = iVar4 + 1;
  if (uVar3 < uVar8) {
    func_0x0044b020(&UNK_00c42ea0,puVar1,iVar4);
    uVar8 = extraout_RBX_00 + 1;
    puVar1 = extraout_RAX_00;
    uVar3 = extraout_RCX_00;
  }
  puVar1[iVar4] = 0;
  uVar5 = uVar8 + 2;
  if (uVar3 < uVar5) {
    func_0x0044b020(&UNK_00c42ea0,puVar1,uVar8,uVar3,uVar5);
    uVar5 = extraout_RBX_01 + 2;
    puVar1 = extraout_RAX_01;
    uVar3 = extraout_RCX_01;
  }
  *(undefined2 *)(puVar1 + uVar8) = uStack0000000000000008;
  uVar8 = uVar5 + 2;
  if (uVar3 < uVar8) {
    func_0x0044b020(&UNK_00c42ea0,puVar1,uVar5);
    uVar8 = extraout_RBX_02 + 2;
    puVar1 = extraout_RAX_02;
    uVar3 = extraout_RCX_02;
  }
  puVar1[uVar5] = 1;
  puVar1[uVar5 + 1] = auVar9[8];
  uVar5 = uVar8 + iVar6;
  if (uVar3 < uVar5) {
    puVar1 = (undefined1 *)func_0x0044b020(&UNK_00c42ea0,puVar1,uVar8,uVar3,uVar5);
    uVar3 = extraout_RCX_03;
  }
  func_0x00465cc0(puVar1 + uVar8,auVar9._0_8_,iVar6);
  uVar8 = iVar6 + uVar8 + 2;
  if (uVar3 < uVar8) {
    func_0x0044b020(&UNK_00c42ea0,puVar1,uVar5);
    uVar8 = extraout_RBX_03 + 2;
    puVar1 = extraout_RAX_03;
    uVar3 = extraout_RCX_04;
  }
  puVar1[uVar5] = 2;
  puVar1[uVar5 + 1] = auVar10[8];
  uVar5 = uVar8 + iVar7;
  if (uVar3 < uVar5) {
    puVar1 = (undefined1 *)func_0x0044b020(&UNK_00c42ea0,puVar1,uVar8,uVar3,uVar5);
    uVar3 = extraout_RCX_05;
  }
  func_0x00465cc0(puVar1 + uVar8,auVar10._0_8_,iVar7);
  auVar2._8_8_ = uVar5;
  auVar2._0_8_ = puVar1;
  auVar2._16_8_ = uVar3;
  return auVar2;
}

