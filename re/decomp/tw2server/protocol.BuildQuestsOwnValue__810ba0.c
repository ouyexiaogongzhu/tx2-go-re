
void func_810ba0(int param_1,int param_2)

{
  undefined8 uVar1;
  undefined1 *puVar2;
  undefined1 *extraout_RAX;
  undefined1 *extraout_RAX_00;
  uint extraout_RCX;
  int iVar3;
  uint extraout_RCX_00;
  uint uVar4;
  int extraout_RBX;
  int extraout_RBX_00;
  uint uVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  int unaff_R14;
  undefined1 uStack0000000000000000;
  int iStack0000000000000008;
  int iStack0000000000000010;
  
  iStack0000000000000008 = param_1;
  iStack0000000000000010 = param_2;
  while (&uStack0000000000000000 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  uVar6 = iStack0000000000000010 * 4 + 4;
  puVar2 = (undefined1 *)func_0x0044af40(&UNK_00c42ea0,0);
  if (uVar6 < 4) {
    func_0x0044b020(&UNK_00c42ea0,puVar2,0,uVar6,4);
    uVar4 = extraout_RBX + 4;
    puVar2 = extraout_RAX;
    uVar6 = extraout_RCX;
  }
  else {
    uVar4 = 4;
  }
  *puVar2 = (char)iStack0000000000000010;
  *(undefined2 *)(puVar2 + 1) = 0;
  puVar2[3] = 0;
  iVar7 = iStack0000000000000010;
  iVar8 = iStack0000000000000008;
  for (iVar3 = 0; iVar3 < iVar7; iVar3 = iVar3 + 1) {
    uVar1 = *(undefined8 *)(iVar8 + iVar3 * 8);
    uVar5 = uVar4 + 4;
    if (uVar6 < uVar5) {
      func_0x0044b020(&UNK_00c42ea0,puVar2,uVar4);
      uVar5 = extraout_RBX_00 + 4;
      puVar2 = extraout_RAX_00;
      uVar6 = extraout_RCX_00;
      iVar7 = iStack0000000000000010;
      iVar8 = iStack0000000000000008;
    }
    puVar2[uVar4] = (char)uVar1;
    puVar2[uVar4 + 1] = (char)((uint)uVar1 >> 8);
    puVar2[uVar4 + 2] = (char)((uint)uVar1 >> 0x10);
    puVar2[uVar4 + 3] = (char)((uint)uVar1 >> 0x18);
    uVar4 = uVar5;
  }
  return;
}

