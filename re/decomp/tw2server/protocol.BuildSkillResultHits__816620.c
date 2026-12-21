
void func_816620(undefined4 param_1,undefined4 param_2,undefined8 param_3,undefined8 param_4,
                undefined8 param_5,undefined1 param_6,undefined8 param_7,int param_8,
                undefined8 param_9,undefined8 param_10,undefined8 param_11)

{
  undefined4 *extraout_RAX;
  undefined4 *extraout_RAX_00;
  undefined4 *extraout_RAX_01;
  undefined4 *extraout_RAX_02;
  undefined4 *puVar1;
  uint extraout_RCX;
  uint extraout_RCX_00;
  uint extraout_RCX_01;
  uint extraout_RCX_02;
  uint extraout_RCX_03;
  uint extraout_RCX_04;
  uint uVar2;
  uint uVar3;
  int extraout_RBX;
  int extraout_RBX_00;
  int extraout_RBX_01;
  int extraout_RBX_02;
  uint uVar4;
  int extraout_RDI;
  int unaff_R14;
  undefined1 auVar5 [16];
  undefined4 uStack000000000000001c;
  undefined8 uStack0000000000000020;
  undefined8 uStack0000000000000028;
  undefined8 uStack0000000000000030;
  undefined1 uStack0000000000000038;
  undefined8 uStack0000000000000040;
  int iStack0000000000000048;
  undefined8 uStack0000000000000050;
  undefined1 uStack_41;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  int iStack_38;
  uint uStack_30;
  uint uStack_28;
  uint uStack_20;
  undefined8 uStack_18;
  undefined8 uStack_10;
  
  uStack0000000000000020 = param_3;
  uStack0000000000000030 = param_5;
  uStack0000000000000028 = param_4;
  uStack0000000000000040 = param_7;
  iStack0000000000000048 = param_8;
  uStack0000000000000050 = param_9;
  uStack000000000000001c = param_2;
  uStack0000000000000038 = param_6;
  while ((int)register0x00000020 - 8U <= *(uint *)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  uStack_28 = iStack0000000000000048 * 0x14 + 9;
  uStack_40 = param_1;
  uStack_10 = (undefined4 *)func_0x0044af40(&UNK_00c42ea0,0,uStack_28);
  uStack_3c = uStack000000000000001c;
  uVar4 = uStack_28;
  if (uStack_28 < 4) {
    uStack_10 = (undefined4 *)func_0x0044b020(&UNK_00c42ea0,uStack_10,0,uStack_28,4);
    uVar4 = extraout_RCX;
  }
  *uStack_10 = uStack_3c;
  if (uVar4 < 6) {
    func_0x0044b020(&UNK_00c42ea0,uStack_10,4,uVar4,6);
    uStack_30 = extraout_RBX + 2;
    uStack_10 = extraout_RAX;
    uVar4 = extraout_RCX_00;
  }
  else {
    uStack_30 = 6;
  }
  *(char *)(uStack_10 + 1) = (char)uStack0000000000000020;
  *(char *)((int)uStack_10 + 5) = (char)((uint)uStack0000000000000020 >> 8);
  uVar2 = uStack_30 + 1;
  if (uVar4 < uVar2) {
    func_0x0044b020(&UNK_00c42ea0,uStack_10,uStack_30);
    uVar2 = extraout_RBX_00 + 1;
    uStack_10 = extraout_RAX_00;
    uVar4 = extraout_RCX_01;
  }
  *(char *)((int)uStack_10 + uStack_30) = (char)uStack0000000000000028;
  uVar3 = uVar2 + 1;
  uStack_30 = uVar2;
  if (uVar4 < uVar3) {
    func_0x0044b020(&UNK_00c42ea0,uStack_10,uVar2,uVar4,uVar3);
    uVar3 = extraout_RBX_01 + 1;
    uStack_10 = extraout_RAX_01;
    uVar4 = extraout_RCX_02;
  }
  *(char *)((int)uStack_10 + uStack_30) = (char)uStack0000000000000030;
  uStack_30 = uVar3;
  uStack_28 = uVar4;
  func_0x00816360(uStack0000000000000040,iStack0000000000000048,uStack0000000000000050);
  auVar5 = func_0x007eeda0();
  if (extraout_RDI != 0) {
    uStack_41 = 0;
    auVar5._8_8_ = 1;
    auVar5._0_8_ = &uStack_41;
  }
  iStack_38 = auVar5._8_8_;
  uStack_20 = uStack_30 + iStack_38;
  if (uStack_28 < uStack_20) {
    uStack_18 = auVar5._0_8_;
    uStack_10 = (undefined4 *)func_0x0044b020(&UNK_00c42ea0,uStack_10);
    auVar5._8_8_ = iStack_38;
    auVar5._0_8_ = uStack_18;
    uStack_28 = extraout_RCX_03;
  }
  iStack_38 = auVar5._8_8_;
  func_0x00465cc0((int)uStack_10 + uStack_30,auVar5._0_8_,iStack_38);
  uVar4 = uStack_30 + iStack_38 + 1;
  if (uStack_28 < uVar4) {
    func_0x0044b020(&UNK_00c42ea0,uStack_10,uStack_20);
    uVar4 = extraout_RBX_02 + 1;
    puVar1 = extraout_RAX_02;
    uVar2 = extraout_RCX_04;
  }
  else {
    puVar1 = uStack_10;
    uVar2 = uStack_28;
  }
  *(undefined1 *)((int)puVar1 + uStack_20) = uStack0000000000000038;
  func_803a60(0xffffff84,uStack_40,puVar1,uVar4,uVar2,param_10,param_11);
  return;
}

