
undefined1  [24]
func_8140c0(undefined2 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,int param_5)

{
  uint uVar1;
  undefined2 uVar2;
  undefined8 uVar3;
  undefined2 *puVar4;
  undefined2 *extraout_RAX;
  undefined2 *extraout_RAX_00;
  undefined2 *extraout_RAX_01;
  uint extraout_RCX;
  uint extraout_RCX_00;
  uint extraout_RCX_01;
  uint extraout_RCX_02;
  uint extraout_RCX_03;
  uint extraout_RCX_04;
  int iVar6;
  undefined1 auVar5 [24];
  int extraout_RBX;
  int extraout_RBX_00;
  int extraout_RBX_01;
  uint uVar7;
  uint uVar8;
  int unaff_R14;
  undefined1 uStack0000000000000000;
  undefined2 uStack0000000000000008;
  undefined8 uStack0000000000000010;
  undefined8 uStack0000000000000018;
  undefined8 uStack0000000000000020;
  int iStack0000000000000028;
  
  uStack0000000000000018 = param_3;
  uStack0000000000000010 = param_2;
  iStack0000000000000028 = param_5;
  uStack0000000000000020 = param_4;
  uStack0000000000000008 = param_1;
  while (&uStack0000000000000000 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  uVar8 = iStack0000000000000028 + 0xc;
  puVar4 = (undefined2 *)func_0x0044af40(&UNK_00c42ea0,0,uVar8);
  uVar2 = uStack0000000000000008;
  if (uVar8 < 2) {
    puVar4 = (undefined2 *)func_0x0044b020(&UNK_00c42ea0,puVar4,0,uVar8,2);
    uVar8 = extraout_RCX;
  }
  *puVar4 = uVar2;
  if (uVar8 < 3) {
    func_0x0044b020(&UNK_00c42ea0,puVar4,2,uVar8,3);
    iVar6 = extraout_RBX + 1;
    puVar4 = extraout_RAX;
    uVar8 = extraout_RCX_00;
  }
  else {
    iVar6 = 3;
  }
  uVar3 = uStack0000000000000018;
  *(char *)(puVar4 + 1) = (char)uStack0000000000000010;
  uVar1 = iVar6 + 8;
  if (uVar8 < uVar1) {
    puVar4 = (undefined2 *)func_0x0044b020(&UNK_00c42ea0,puVar4,iVar6,uVar8,uVar1);
    uVar8 = extraout_RCX_01;
  }
  *(undefined8 *)((int)puVar4 + iVar6) = uVar3;
  if (iStack0000000000000028 < 0xff) {
    uVar7 = iVar6 + 9;
    if (uVar8 < uVar7) {
      func_0x0044b020(&UNK_00c42ea0,puVar4,uVar1);
      uVar7 = extraout_RBX_00 + 1;
      puVar4 = extraout_RAX_00;
      uVar8 = extraout_RCX_02;
    }
    *(char *)(iVar6 + 8 + (int)puVar4) = (char)iStack0000000000000028;
  }
  else {
    uVar7 = iVar6 + 0xc;
    if (uVar8 < uVar7) {
      func_0x0044b020(&UNK_00c42ea0,puVar4,uVar1);
      uVar7 = extraout_RBX_01 + 4;
      puVar4 = extraout_RAX_01;
      uVar8 = extraout_RCX_03;
    }
    *(undefined1 *)(iVar6 + 8 + (int)puVar4) = 0xff;
    *(char *)(iVar6 + 9 + (int)puVar4) = (char)((uint)iStack0000000000000028 >> 0x10);
    *(char *)(iVar6 + 10 + (int)puVar4) = (char)((uint)iStack0000000000000028 >> 8);
    *(char *)(iVar6 + 0xb + (int)puVar4) = (char)iStack0000000000000028;
  }
  uVar1 = uVar7 + iStack0000000000000028;
  if (uVar8 < uVar1) {
    puVar4 = (undefined2 *)func_0x0044b020(&UNK_00c42ea0,puVar4,uVar7,uVar8,uVar1);
    uVar8 = extraout_RCX_04;
  }
  func_0x00465cc0((int)puVar4 + uVar7,uStack0000000000000020,iStack0000000000000028);
  auVar5._8_8_ = uVar1;
  auVar5._0_8_ = puVar4;
  auVar5._16_8_ = uVar8;
  return auVar5;
}

