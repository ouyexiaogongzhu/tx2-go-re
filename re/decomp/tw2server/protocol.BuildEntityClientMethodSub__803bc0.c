
void func_803bc0(undefined1 param_1,undefined4 param_2,undefined8 param_3,undefined8 param_4,
                int param_5,undefined8 param_6,undefined8 param_7,undefined8 param_8)

{
  uint uVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  undefined4 *extraout_RAX;
  uint extraout_RCX;
  uint extraout_RCX_00;
  uint extraout_RCX_01;
  int iVar4;
  int extraout_RBX;
  uint uVar5;
  int unaff_R14;
  undefined1 uStack0000000000000000;
  undefined4 uStack000000000000000c;
  undefined8 uStack0000000000000010;
  undefined8 uStack0000000000000018;
  int iStack0000000000000020;
  
  uStack0000000000000010 = param_3;
  iStack0000000000000020 = param_5;
  uStack0000000000000018 = param_4;
  uStack000000000000000c = param_2;
  while( true ) {
    if (*(undefined1 **)(unaff_R14 + 0x10) < &uStack0000000000000000) break;
    func_0x00462c60();
  }
  uVar5 = iStack0000000000000020 + 5;
  puVar3 = (undefined4 *)func_0x0044af40(&UNK_00c42ea0,0,uVar5);
  uVar2 = uStack000000000000000c;
  if (uVar5 < 4) {
    puVar3 = (undefined4 *)func_0x0044b020(&UNK_00c42ea0,puVar3,0,uVar5,4);
    uVar5 = extraout_RCX;
  }
  *puVar3 = uVar2;
  if (uVar5 < 5) {
    func_0x0044b020(&UNK_00c42ea0,puVar3,4,uVar5,5);
    iVar4 = extraout_RBX + 1;
    puVar3 = extraout_RAX;
    uVar5 = extraout_RCX_00;
  }
  else {
    iVar4 = 5;
  }
  *(char *)(puVar3 + 1) = (char)uStack0000000000000010;
  uVar1 = iVar4 + iStack0000000000000020;
  if (uVar5 < uVar1) {
    puVar3 = (undefined4 *)func_0x0044b020(&UNK_00c42ea0,puVar3,iVar4);
    uVar5 = extraout_RCX_01;
  }
  func_0x00465cc0(iVar4 + (int)puVar3,uStack0000000000000018,iStack0000000000000020);
  func_7fe100(param_1,puVar3,uVar1,uVar5,param_7,param_8);
  return;
}

