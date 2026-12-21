
/* WARNING: Removing unreachable block (ram,0x008158c2) */

void func_815840(undefined4 param_1)

{
  uint *extraout_RAX;
  uint *puVar1;
  uint extraout_RCX;
  uint extraout_RCX_00;
  uint uVar2;
  int extraout_RBX;
  byte in_SIL;
  uint uVar3;
  int extraout_RDI;
  undefined1 in_R8B;
  undefined8 in_R9;
  undefined8 in_R10;
  int unaff_R14;
  undefined1 auVar4 [16];
  undefined1 uStack0000000000000028;
  undefined1 uStack_65;
  undefined4 uStack_64;
  undefined4 uStack_5e;
  undefined2 uStack_5a;
  int iStack_58;
  int iStack_50;
  uint uStack_48;
  uint uStack_40;
  uint auStack_38 [2];
  undefined1 *puStack_28;
  uint *puStack_20;
  undefined8 uStack_18;
  undefined8 uStack_10;
  
  uStack0000000000000028 = in_R8B;
  while (&puStack_28 <= *(undefined1 ***)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  puStack_20 = auStack_38;
  iStack_50 = 8;
  uStack_48 = 0x10;
  auStack_38[0] = (uint)in_SIL;
  uStack_5e = 0x715d0280;
  uStack_5a = 0x2e00;
  uStack_64 = param_1;
  uStack_18 = in_R9;
  uStack_10 = in_R10;
  auVar4 = func_0x007eeda0(&uStack_5e,6);
  if (extraout_RDI != 0) {
    uStack_65 = 0;
    auVar4._8_8_ = 1;
    auVar4._0_8_ = &uStack_65;
  }
  iStack_58 = auVar4._8_8_;
  uStack_40 = iStack_50 + iStack_58;
  if (uStack_48 < uStack_40) {
    puStack_28 = auVar4._0_8_;
    puStack_20 = (uint *)func_0x0044b020(&UNK_00c42ea0,puStack_20);
    auVar4._8_8_ = iStack_58;
    auVar4._0_8_ = puStack_28;
    uStack_48 = extraout_RCX;
  }
  iStack_58 = auVar4._8_8_;
  func_0x00465cc0((int)puStack_20 + iStack_50,auVar4._0_8_,iStack_58);
  uVar3 = iStack_50 + iStack_58 + 1;
  if (uStack_48 < uVar3) {
    func_0x0044b020(&UNK_00c42ea0,puStack_20,uStack_40);
    uVar3 = extraout_RBX + 1;
    puVar1 = extraout_RAX;
    uVar2 = extraout_RCX_00;
  }
  else {
    puVar1 = puStack_20;
    uVar2 = uStack_48;
  }
  *(undefined1 *)((int)puVar1 + uStack_40) = uStack0000000000000028;
  func_803a60(0xffffff84,uStack_64,puVar1,uVar3,uVar2,uStack_18,uStack_10);
  return;
}

