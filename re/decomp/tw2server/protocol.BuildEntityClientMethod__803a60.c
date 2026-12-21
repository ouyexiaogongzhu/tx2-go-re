
void func_803a60(undefined1 param_1,undefined4 param_2,undefined8 param_3,int param_4,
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
  undefined4 uStack000000000000000c;
  undefined8 uStack0000000000000010;
  int iStack0000000000000018;
  
  uStack0000000000000010 = param_3;
  iStack0000000000000018 = param_4;
  uStack000000000000000c = param_2;
  while( true ) {
    if (*(undefined1 **)(unaff_R14 + 0x10) < &uStack0000000000000000) break;
    func_0x00462c60();
  }
  uVar1 = iStack0000000000000018 + 4;
  puVar3 = (undefined4 *)func_0x0044af40(&UNK_00c42ea0,0,uVar1);
  uVar2 = uStack000000000000000c;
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
  func_0x00465cc0(puVar3 + 1,uStack0000000000000010,iStack0000000000000018);
  func_7fe100(param_1,puVar3,uVar1,uVar4,param_6,param_7);
  return;
}

