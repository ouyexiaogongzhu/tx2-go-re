
undefined1  [24]
func_8117c0(undefined4 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
           undefined8 param_5,undefined8 param_6,undefined4 param_7,undefined4 param_8,
           undefined2 param_9,undefined2 param_10)

{
  undefined4 uVar1;
  undefined1 *puVar2;
  undefined1 *extraout_RAX;
  undefined1 *extraout_RAX_00;
  undefined1 *extraout_RAX_01;
  undefined1 *extraout_RAX_02;
  undefined1 *extraout_RAX_03;
  undefined1 *extraout_RAX_04;
  undefined1 *extraout_RAX_05;
  undefined1 *extraout_RAX_06;
  undefined1 *extraout_RAX_07;
  undefined1 *extraout_RAX_08;
  undefined1 *extraout_RAX_09;
  undefined1 *extraout_RAX_10;
  undefined1 *extraout_RAX_11;
  int iVar4;
  uint extraout_RCX;
  uint extraout_RCX_00;
  uint extraout_RCX_01;
  uint extraout_RCX_02;
  uint extraout_RCX_03;
  uint extraout_RCX_04;
  uint extraout_RCX_05;
  uint extraout_RCX_06;
  uint extraout_RCX_07;
  uint extraout_RCX_08;
  uint extraout_RCX_09;
  uint extraout_RCX_10;
  uint extraout_RCX_11;
  uint extraout_RCX_12;
  uint extraout_RCX_13;
  uint extraout_RCX_14;
  uint extraout_RCX_15;
  uint extraout_RCX_16;
  uint extraout_RCX_17;
  uint uVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  undefined1 auVar3 [24];
  int iVar9;
  int extraout_RBX;
  int extraout_RBX_00;
  int extraout_RBX_01;
  int extraout_RBX_02;
  int extraout_RBX_03;
  int extraout_RBX_04;
  int extraout_RBX_05;
  int extraout_RBX_06;
  int extraout_RBX_07;
  int extraout_RBX_08;
  int extraout_RBX_09;
  int extraout_RBX_10;
  int extraout_RBX_11;
  uint uVar10;
  int unaff_R14;
  undefined1 auVar11 [16];
  undefined1 auVar12 [16];
  undefined4 uStack0000000000000010;
  undefined8 uStack0000000000000018;
  undefined8 uStack0000000000000028;
  undefined8 uStack0000000000000030;
  undefined8 uStack0000000000000038;
  undefined4 uStack0000000000000040;
  undefined4 uStack0000000000000044;
  undefined2 uStack0000000000000048;
  undefined8 uStack_18;
  undefined1 *puStack_10;
  
  uStack0000000000000018 = param_2;
  uStack0000000000000030 = param_5;
  uStack0000000000000028 = param_4;
  uStack0000000000000038 = param_6;
  uStack0000000000000010 = param_1;
  uStack0000000000000040 = param_7;
  uStack0000000000000044 = param_8;
  uStack0000000000000048 = param_9;
  while( true ) {
    if (*(undefined8 **)(unaff_R14 + 0x10) < &uStack_18) break;
    func_0x00462c60();
  }
  auVar11 = func_766620(uStack0000000000000018,param_3);
  iVar4 = auVar11._8_8_;
  auVar12 = func_766620(uStack0000000000000028,uStack0000000000000030);
  iVar9 = auVar12._8_8_;
  uStack_18 = auVar12._0_8_;
  if (0xff < iVar4) {
    iVar4 = 0xff;
  }
  if (0xff < iVar9) {
    iVar9 = 0xff;
  }
  uVar5 = iVar4 + iVar9 + 0x1e;
  puVar2 = (undefined1 *)func_0x0044af40(&UNK_00c42ea0,0,uVar5);
  if (uVar5 == 0) {
    func_0x0044b020(&UNK_00c42ea0,puVar2,0,0,1);
    iVar6 = extraout_RBX + 1;
    puVar2 = extraout_RAX;
    uVar5 = extraout_RCX;
  }
  else {
    iVar6 = 1;
  }
  *puVar2 = 10;
  uVar7 = iVar6 + 2;
  if (uVar5 < uVar7) {
    func_0x0044b020(&UNK_00c42ea0,puVar2,iVar6);
    uVar7 = extraout_RBX_00 + 2;
    puVar2 = extraout_RAX_00;
    uVar5 = extraout_RCX_00;
  }
  puVar2[iVar6] = 1;
  puVar2[iVar6 + 1] = (char)uStack0000000000000038;
  uVar8 = uVar7 + 1;
  if (uVar5 < uVar8) {
    func_0x0044b020(&UNK_00c42ea0,puVar2,uVar7,uVar5,uVar8);
    uVar8 = extraout_RBX_01 + 1;
    puVar2 = extraout_RAX_01;
    uVar5 = extraout_RCX_01;
  }
  uVar1 = uStack0000000000000044;
  puVar2[uVar7] = 3;
  uVar7 = uVar8 + 4;
  if (uVar5 < uVar7) {
    puVar2 = (undefined1 *)func_0x0044b020(&UNK_00c42ea0,puVar2,uVar8,uVar5,uVar7);
    uVar5 = extraout_RCX_02;
  }
  *(undefined4 *)(puVar2 + uVar8) = uVar1;
  uVar10 = uVar8 + 5;
  if (uVar5 < uVar10) {
    func_0x0044b020(&UNK_00c42ea0,puVar2,uVar7);
    uVar10 = extraout_RBX_02 + 1;
    puVar2 = extraout_RAX_02;
    uVar5 = extraout_RCX_03;
  }
  puVar2[uVar8 + 4] = 0x13;
  uVar7 = uVar10 + 2;
  if (uVar5 < uVar7) {
    func_0x0044b020(&UNK_00c42ea0,puVar2,uVar10,uVar5,uVar7);
    uVar7 = extraout_RBX_03 + 2;
    puVar2 = extraout_RAX_03;
    uVar5 = extraout_RCX_04;
  }
  *(undefined2 *)(puVar2 + uVar10) = uStack0000000000000048;
  uVar8 = uVar7 + 1;
  if (uVar5 < uVar8) {
    func_0x0044b020(&UNK_00c42ea0,puVar2,uVar7);
    uVar8 = extraout_RBX_04 + 1;
    puVar2 = extraout_RAX_04;
    uVar5 = extraout_RCX_05;
  }
  puVar2[uVar7] = 0x14;
  uVar7 = uVar8 + 2;
  if (uVar5 < uVar7) {
    func_0x0044b020(&UNK_00c42ea0,puVar2,uVar8,uVar5,uVar7);
    uVar7 = extraout_RBX_05 + 2;
    puVar2 = extraout_RAX_05;
    uVar5 = extraout_RCX_06;
  }
  *(undefined2 *)(puVar2 + uVar8) = param_10;
  uVar8 = uVar7 + 2;
  if (uVar5 < uVar8) {
    func_0x0044b020(&UNK_00c42ea0,puVar2,uVar7);
    uVar8 = extraout_RBX_06 + 2;
    puVar2 = extraout_RAX_06;
    uVar5 = extraout_RCX_07;
  }
  puVar2[uVar7] = 0x15;
  puVar2[uVar7 + 1] = 1;
  uVar7 = uVar8 + 1;
  if (uVar5 < uVar7) {
    func_0x0044b020(&UNK_00c42ea0,puVar2,uVar8,uVar5,uVar7);
    uVar7 = extraout_RBX_07 + 1;
    puVar2 = extraout_RAX_07;
    uVar5 = extraout_RCX_08;
  }
  uVar1 = uStack0000000000000040;
  puVar2[uVar8] = 0x16;
  uVar8 = uVar7 + 4;
  if (uVar5 < uVar8) {
    puVar2 = (undefined1 *)func_0x0044b020(&UNK_00c42ea0,puVar2,uVar7,uVar5,uVar8);
    uVar5 = extraout_RCX_09;
  }
  *(undefined4 *)(puVar2 + uVar7) = uVar1;
  uVar10 = uVar7 + 5;
  if (uVar5 < uVar10) {
    func_0x0044b020(&UNK_00c42ea0,puVar2,uVar8);
    uVar10 = extraout_RBX_08 + 1;
    puVar2 = extraout_RAX_08;
    uVar5 = extraout_RCX_10;
  }
  puVar2[uVar7 + 4] = 0x17;
  uVar7 = uVar10 + 4;
  if (uVar5 < uVar7) {
    puVar2 = (undefined1 *)func_0x0044b020(&UNK_00c42ea0,puVar2,uVar10,uVar5,uVar7);
    uVar5 = extraout_RCX_11;
  }
  *(undefined4 *)(puVar2 + uVar10) = 0;
  uVar8 = uVar10 + 5;
  if (uVar5 < uVar8) {
    func_0x0044b020(&UNK_00c42ea0,puVar2,uVar7,uVar5,uVar8);
    uVar8 = extraout_RBX_09 + 1;
    puVar2 = extraout_RAX_09;
    uVar5 = extraout_RCX_12;
  }
  uVar1 = uStack0000000000000010;
  puVar2[uVar10 + 4] = 0x18;
  uVar7 = uVar8 + 4;
  if (uVar5 < uVar7) {
    puVar2 = (undefined1 *)func_0x0044b020(&UNK_00c42ea0,puVar2,uVar8,uVar5,uVar7);
    uVar5 = extraout_RCX_13;
  }
  *(undefined4 *)(puVar2 + uVar8) = uVar1;
  uVar10 = uVar8 + 6;
  if (uVar5 < uVar10) {
    func_0x0044b020(&UNK_00c42ea0,puVar2,uVar7);
    uVar10 = extraout_RBX_10 + 2;
    puVar2 = extraout_RAX_10;
    uVar5 = extraout_RCX_14;
  }
  puVar2[uVar8 + 4] = 0x19;
  puVar2[uVar8 + 5] = (char)iVar4;
  uVar7 = iVar4 + uVar10;
  if (uVar5 < uVar7) {
    puVar2 = (undefined1 *)func_0x0044b020(&UNK_00c42ea0,puVar2,uVar10,uVar5,uVar7);
    uVar5 = extraout_RCX_15;
  }
  puStack_10 = puVar2;
  func_0x00465cc0(puVar2 + uVar10,auVar11._0_8_,iVar4);
  uVar8 = iVar4 + uVar10 + 2;
  if (uVar5 < uVar8) {
    func_0x0044b020(&UNK_00c42ea0,puStack_10,uVar7);
    uVar8 = extraout_RBX_11 + 2;
    puVar2 = extraout_RAX_11;
    uVar5 = extraout_RCX_16;
  }
  else {
    puVar2 = puStack_10;
  }
  puVar2[uVar7] = 0x1a;
  puVar2[uVar7 + 1] = (char)iVar9;
  uVar7 = iVar9 + uVar8;
  if (uVar5 < uVar7) {
    puVar2 = (undefined1 *)func_0x0044b020(&UNK_00c42ea0,puVar2,uVar8,uVar5,uVar7);
    uVar5 = extraout_RCX_17;
  }
  puStack_10 = puVar2;
  func_0x00465cc0(puVar2 + uVar8,uStack_18,iVar9);
  auVar3._8_8_ = uVar7;
  auVar3._0_8_ = puStack_10;
  auVar3._16_8_ = uVar5;
  return auVar3;
}

