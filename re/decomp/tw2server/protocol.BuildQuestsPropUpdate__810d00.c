
void func_810d00(undefined4 param_1,int param_2,int param_3,undefined8 param_4,undefined8 param_5,
                undefined8 param_6)

{
  undefined8 uVar1;
  undefined4 uVar2;
  undefined1 *puVar3;
  undefined1 *extraout_RAX;
  undefined1 *extraout_RAX_00;
  undefined4 *puVar4;
  uint uVar5;
  uint extraout_RCX;
  int iVar6;
  uint extraout_RCX_00;
  uint extraout_RCX_01;
  uint extraout_RCX_02;
  uint uVar7;
  int extraout_RBX;
  int extraout_RBX_00;
  uint uVar8;
  int iVar9;
  int iVar10;
  int unaff_R14;
  undefined4 uStack0000000000000008;
  int iStack0000000000000010;
  int iStack0000000000000018;
  undefined4 *puStack_20;
  undefined8 uStack_18;
  undefined8 uStack_10;
  
  iStack0000000000000018 = param_3;
  iStack0000000000000010 = param_2;
  uStack0000000000000008 = param_1;
  while (&puStack_20 <= *(undefined4 ***)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  uVar5 = iStack0000000000000018 * 4 + 4;
  uStack_18 = param_5;
  uStack_10 = param_6;
  puVar3 = (undefined1 *)func_0x0044af40(&UNK_00c42ea0,0);
  if (uVar5 < 4) {
    func_0x0044b020(&UNK_00c42ea0,puVar3,0,uVar5,4);
    uVar7 = extraout_RBX + 4;
    puVar3 = extraout_RAX;
    uVar5 = extraout_RCX;
  }
  else {
    uVar7 = 4;
  }
  *puVar3 = (char)iStack0000000000000018;
  *(undefined2 *)(puVar3 + 1) = 0;
  puVar3[3] = 0;
  iVar9 = iStack0000000000000018;
  iVar10 = iStack0000000000000010;
  for (iVar6 = 0; iVar6 < iVar9; iVar6 = iVar6 + 1) {
    uVar1 = *(undefined8 *)(iVar10 + iVar6 * 8);
    uVar8 = uVar7 + 4;
    if (uVar5 < uVar8) {
      func_0x0044b020(&UNK_00c42ea0,puVar3,uVar7);
      uVar8 = extraout_RBX_00 + 4;
      puVar3 = extraout_RAX_00;
      uVar5 = extraout_RCX_00;
      iVar9 = iStack0000000000000018;
      iVar10 = iStack0000000000000010;
    }
    puVar3[uVar7] = (char)uVar1;
    puVar3[uVar7 + 1] = (char)((uint)uVar1 >> 8);
    puVar3[uVar7 + 2] = (char)((uint)uVar1 >> 0x10);
    puVar3[uVar7 + 3] = (char)((uint)uVar1 >> 0x18);
    uVar7 = uVar8;
  }
  uVar5 = uVar7 + 4;
  puVar4 = (undefined4 *)func_0x0044af40(&UNK_00c42ea0,0);
  uVar2 = uStack0000000000000008;
  if (uVar5 < 4) {
    puVar4 = (undefined4 *)func_0x0044b020(&UNK_00c42ea0,puVar4,0,uVar5,4);
    uVar8 = extraout_RCX_01;
  }
  else {
    uVar8 = uVar5;
  }
  *puVar4 = uVar2;
  if (uVar8 < uVar5) {
    puVar4 = (undefined4 *)func_0x0044b020(&UNK_00c42ea0,puVar4,4,uVar8,uVar5);
    uVar8 = extraout_RCX_02;
  }
  puStack_20 = puVar4;
  func_0x00465cc0(puVar4 + 1,puVar3,uVar7);
  func_7fe100(0xfffffff1,puStack_20,uVar5,uVar8,uStack_18,uStack_10);
  return;
}

