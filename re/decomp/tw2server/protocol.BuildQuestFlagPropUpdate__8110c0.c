
void func_8110c0(undefined4 param_1,int param_2,int param_3,undefined8 param_4,undefined8 param_5,
                undefined8 param_6)

{
  undefined4 uVar1;
  undefined1 *puVar2;
  undefined1 *extraout_RAX;
  undefined1 *extraout_RAX_00;
  undefined4 *puVar3;
  uint uVar4;
  uint extraout_RCX;
  int iVar5;
  uint extraout_RCX_00;
  uint extraout_RCX_01;
  uint extraout_RCX_02;
  uint uVar6;
  int extraout_RBX;
  int extraout_RBX_00;
  uint uVar7;
  int iVar8;
  int iVar9;
  int unaff_R14;
  undefined4 uStack0000000000000008;
  int iStack0000000000000010;
  int iStack0000000000000018;
  undefined8 uStack_18;
  undefined8 uStack_10;
  
  iStack0000000000000018 = param_3;
  iStack0000000000000010 = param_2;
  uStack0000000000000008 = param_1;
  while (&uStack_18 <= *(undefined8 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  uVar4 = iStack0000000000000018 * 4 + 4;
  uStack_18 = param_5;
  uStack_10 = param_6;
  puVar2 = (undefined1 *)func_0x0044af40(&UNK_00c42ea0,0);
  if (uVar4 < 4) {
    func_0x0044b020(&UNK_00c42ea0,puVar2,0,uVar4,4);
    uVar6 = extraout_RBX + 4;
    puVar2 = extraout_RAX;
    uVar4 = extraout_RCX;
  }
  else {
    uVar6 = 4;
  }
  *puVar2 = (char)iStack0000000000000018;
  *(undefined2 *)(puVar2 + 1) = 0;
  puVar2[3] = 0;
  iVar8 = iStack0000000000000018;
  iVar9 = iStack0000000000000010;
  for (iVar5 = 0; iVar5 < iVar8; iVar5 = iVar5 + 1) {
    uVar1 = *(undefined4 *)(iVar9 + iVar5 * 4);
    uVar7 = uVar6 + 4;
    if (uVar4 < uVar7) {
      func_0x0044b020(&UNK_00c42ea0,puVar2,uVar6);
      uVar7 = extraout_RBX_00 + 4;
      puVar2 = extraout_RAX_00;
      uVar4 = extraout_RCX_00;
      iVar8 = iStack0000000000000018;
      iVar9 = iStack0000000000000010;
    }
    *(undefined4 *)(puVar2 + uVar6) = uVar1;
    uVar6 = uVar7;
  }
  uVar4 = uVar6 + 4;
  puVar3 = (undefined4 *)func_0x0044af40(&UNK_00c42ea0,0);
  uVar1 = uStack0000000000000008;
  if (uVar4 < 4) {
    puVar3 = (undefined4 *)func_0x0044b020(&UNK_00c42ea0,puVar3,0,uVar4,4);
    uVar7 = extraout_RCX_01;
  }
  else {
    uVar7 = uVar4;
  }
  *puVar3 = uVar1;
  if (uVar7 < uVar4) {
    puVar3 = (undefined4 *)func_0x0044b020(&UNK_00c42ea0,puVar3,4,uVar7,uVar4);
    uVar7 = extraout_RCX_02;
  }
  func_0x00465cc0(puVar3 + 1,puVar2,uVar6);
  func_7fe100(0xfffffff2,puVar3,uVar4,uVar7,uStack_18,uStack_10);
  return;
}

