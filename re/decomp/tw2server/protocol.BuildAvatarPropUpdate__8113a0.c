
void func_8113a0(undefined4 param_1,undefined8 param_2,undefined8 param_3,int param_4,
                undefined8 param_5,undefined8 param_6,undefined8 param_7)

{
  uint uVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  uint extraout_RCX;
  uint extraout_RCX_00;
  uint uVar4;
  int unaff_R14;
  undefined1 uStack0000000000000000;
  undefined4 uStack0000000000000008;
  undefined8 uStack0000000000000010;
  undefined8 uStack0000000000000018;
  int iStack0000000000000020;
  
  uStack0000000000000018 = param_3;
  uStack0000000000000010 = param_2;
  iStack0000000000000020 = param_4;
  uStack0000000000000008 = param_1;
  while (&uStack0000000000000000 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  uVar1 = iStack0000000000000020 + 4;
  puVar3 = (undefined4 *)func_0x0044af40(&UNK_00c42ea0,0,uVar1);
  uVar2 = uStack0000000000000008;
  if (uVar1 < 4) {
    puVar3 = (undefined4 *)func_0x0044b020(&UNK_00c42ea0,puVar3,0,uVar1,4);
    uVar4 = extraout_RCX;
  }
  else {
    uVar4 = uVar1;
  }
  *puVar3 = uVar2;
  if (uVar4 < uVar1) {
    puVar3 = (undefined4 *)func_0x0044b020(&UNK_00c42ea0,puVar3,4,uVar4,uVar1);
    uVar4 = extraout_RCX_00;
  }
  func_0x00465cc0(puVar3 + 1,uStack0000000000000018,iStack0000000000000020);
  func_7fe100((sdword)uStack0000000000000010 + -0x40,puVar3,uVar1,uVar4,param_6,param_7);
  return;
}

