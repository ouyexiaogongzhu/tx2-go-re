
undefined1  [24]
func_7fe440(undefined1 param_1,undefined8 param_2,int param_3,undefined8 param_4,undefined4 *param_5
           ,undefined4 *param_6)

{
  uint uVar1;
  undefined2 *puVar2;
  undefined2 *extraout_RAX;
  undefined2 *extraout_RAX_00;
  undefined1 *puVar3;
  undefined1 *extraout_RAX_01;
  uint extraout_RCX;
  uint extraout_RCX_00;
  uint extraout_RCX_01;
  uint extraout_RCX_02;
  uint extraout_RCX_03;
  undefined4 uVar6;
  int iVar7;
  undefined1 auVar4 [24];
  uint extraout_RCX_04;
  uint extraout_RCX_05;
  undefined1 auVar5 [24];
  int extraout_RBX;
  int extraout_RBX_00;
  int extraout_RBX_01;
  uint uVar8;
  uint uVar9;
  int unaff_R14;
  undefined1 uStack0000000000000008;
  undefined8 uStack0000000000000010;
  int iStack0000000000000018;
  undefined1 auStack_88 [128];
  
  iStack0000000000000018 = param_3;
  uStack0000000000000010 = param_2;
  uStack0000000000000008 = param_1;
  while (auStack_88 + 0x80 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  if (param_5 == (undefined4 *)0x0) {
    uVar9 = iStack0000000000000018 + 2;
    puVar3 = (undefined1 *)func_0x0044af40(&UNK_00c42ea0,0,uVar9);
    if (uVar9 < 2) {
      func_0x0044b020(&UNK_00c42ea0,puVar3,0,uVar9,2);
      iVar7 = extraout_RBX_01 + 2;
      puVar3 = extraout_RAX_01;
      uVar9 = extraout_RCX_04;
    }
    else {
      iVar7 = 2;
    }
    *puVar3 = 0;
    puVar3[1] = uStack0000000000000008;
    uVar1 = iStack0000000000000018 + iVar7;
    if (uVar9 < uVar1) {
      puVar3 = (undefined1 *)func_0x0044b020(&UNK_00c42ea0,puVar3,iVar7);
      uVar9 = extraout_RCX_05;
    }
    func_0x00465cc0(puVar3 + iVar7,uStack0000000000000010,iStack0000000000000018);
    auVar5._8_8_ = uVar1;
    auVar5._0_8_ = puVar3;
    auVar5._16_8_ = uVar9;
    return auVar5;
  }
  uVar9 = iStack0000000000000018 + 0xb;
  puVar2 = (undefined2 *)func_0x0044af40(&UNK_00c42ea0,0,uVar9);
  if (uVar9 < 2) {
    func_0x0044b020(&UNK_00c42ea0,puVar2,0,uVar9,2);
    iVar7 = extraout_RBX + 2;
    puVar2 = extraout_RAX;
    uVar9 = extraout_RCX;
  }
  else {
    iVar7 = 2;
  }
  *puVar2 = 0x1b8;
  uVar6 = *param_5;
  uVar1 = iVar7 + 4;
  if (uVar9 < uVar1) {
    puVar2 = (undefined2 *)func_0x0044b020(&UNK_00c42ea0,puVar2,iVar7,uVar9,uVar1);
    uVar9 = extraout_RCX_00;
  }
  *(undefined4 *)((int)puVar2 + iVar7) = uVar6;
  uVar8 = iVar7 + 5;
  if (uVar9 < uVar8) {
    func_0x0044b020(&UNK_00c42ea0,puVar2,uVar1);
    uVar8 = extraout_RBX_00 + 1;
    puVar2 = extraout_RAX_00;
    uVar9 = extraout_RCX_01;
  }
  *(undefined1 *)(iVar7 + 4 + (int)puVar2) = uStack0000000000000008;
  uVar1 = iStack0000000000000018 + uVar8;
  if (uVar9 < uVar1) {
    puVar2 = (undefined2 *)func_0x0044b020(&UNK_00c42ea0,puVar2,uVar8,uVar9,uVar1);
    uVar9 = extraout_RCX_02;
  }
  func_0x00465cc0(uVar8 + (int)puVar2,uStack0000000000000010,iStack0000000000000018);
  if (param_6 == (undefined4 *)0x0) {
    uVar6 = 0;
  }
  else {
    uVar6 = *param_6;
  }
  uVar8 = iStack0000000000000018 + uVar8 + 4;
  if (uVar9 < uVar8) {
    puVar2 = (undefined2 *)func_0x0044b020(&UNK_00c42ea0,puVar2,uVar1,uVar9,uVar8);
    uVar9 = extraout_RCX_03;
  }
  *(undefined4 *)((int)puVar2 + uVar1) = uVar6;
  auVar4._8_8_ = uVar8;
  auVar4._0_8_ = puVar2;
  auVar4._16_8_ = uVar9;
  return auVar4;
}

