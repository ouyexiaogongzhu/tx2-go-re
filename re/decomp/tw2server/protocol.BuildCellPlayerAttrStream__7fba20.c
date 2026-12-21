
undefined1  [40] func_7fba20(void)

{
  undefined8 extraout_RAX;
  undefined1 *puVar1;
  undefined1 *extraout_RAX_00;
  undefined1 *extraout_RAX_01;
  undefined1 *extraout_RAX_02;
  undefined1 *extraout_RAX_03;
  undefined8 extraout_RCX;
  uint extraout_RCX_00;
  int iVar6;
  int extraout_RBX;
  int extraout_RBX_00;
  undefined1 auVar2 [40];
  int iVar5;
  uint extraout_RCX_01;
  uint extraout_RCX_02;
  uint extraout_RCX_03;
  int extraout_RBX_01;
  int extraout_RBX_02;
  int extraout_RBX_03;
  int extraout_RBX_04;
  int extraout_RBX_05;
  int extraout_RBX_06;
  undefined1 auVar3 [40];
  undefined1 auVar4 [40];
  undefined8 extraout_RSI;
  uint uVar7;
  int extraout_RDI;
  uint uVar8;
  int iVar9;
  undefined4 uVar10;
  undefined8 uVar11;
  int unaff_R14;
  undefined1 auVar12 [16];
  undefined8 in_stack_00000008;
  int in_stack_00000048;
  undefined8 in_stack_000000b8;
  undefined8 in_stack_000000c0;
  undefined8 in_stack_000000c8;
  int in_stack_00000168;
  int in_stack_00000170;
  int in_stack_00000180;
  int in_stack_00000188;
  undefined1 auStack_5f8 [604];
  undefined4 uStack_39c;
  int iStack_398;
  int iStack_390;
  uint uStack_388;
  uint uStack_380;
  uint uStack_378;
  uint uStack_370;
  int iStack_368;
  undefined8 uStack_360;
  int iStack_358;
  int iStack_350;
  int iStack_348;
  int iStack_340;
  undefined8 uStack_338;
  int iStack_330;
  int iStack_328;
  int iStack_320;
  int iStack_318;
  int iStack_310;
  undefined8 uStack_308;
  undefined *puStack_300;
  undefined8 uStack_2f8;
  undefined *puStack_2f0;
  undefined8 uStack_2e8;
  undefined8 uStack_2e0;
  undefined8 uStack_e8;
  undefined8 uStack_e0;
  undefined8 uStack_d8;
  
  while (auStack_5f8 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  func_0x0046576a();
  func_7eff60();
  if (extraout_RDI != 0) {
    auVar2._0_24_ = ZEXT824(0);
    auVar2._24_8_ = extraout_RDI;
    auVar2._32_8_ = extraout_RSI;
    return auVar2;
  }
  iStack_340 = extraout_RBX;
  uStack_338 = extraout_RCX;
  uStack_308 = extraout_RAX;
  iStack_330 = func_0x007fc040();
  iStack_320 = in_stack_00000048;
  iStack_368 = in_stack_00000170;
  iStack_318 = in_stack_00000168;
  uStack_370 = in_stack_00000170 * 4 + 4;
  puVar1 = (undefined1 *)func_0x0044af40(&UNK_00c42ea0,0,uStack_370);
  if (uStack_370 < 4) {
    func_0x0044b020(&UNK_00c42ea0,puVar1,0,uStack_370,4);
    uStack_380 = extraout_RBX_00 + 4;
    puVar1 = extraout_RAX_00;
    uVar8 = extraout_RCX_00;
  }
  else {
    uStack_380 = 4;
    uVar8 = uStack_370;
  }
  *puVar1 = (char)iStack_368;
  *(undefined2 *)(puVar1 + 1) = 0;
  puVar1[3] = 0;
  iVar6 = iStack_368;
  iVar9 = iStack_318;
  for (iVar5 = 0; iVar5 < iVar6; iVar5 = iVar5 + 1) {
    uVar11 = *(undefined8 *)(iVar9 + iVar5 * 8);
    uVar7 = uStack_380 + 4;
    if (uVar8 < uVar7) {
      uStack_360 = uVar11;
      iStack_328 = iVar5;
      func_0x0044b020(&UNK_00c42ea0,puVar1,uStack_380);
      uVar7 = extraout_RBX_01 + 4;
      puVar1 = extraout_RAX_01;
      iVar5 = iStack_328;
      uVar8 = extraout_RCX_01;
      iVar6 = iStack_368;
      iVar9 = iStack_318;
      uVar11 = uStack_360;
    }
    puVar1[uStack_380] = (char)uVar11;
    puVar1[uStack_380 + 1] = (char)((uint)uVar11 >> 8);
    puVar1[uStack_380 + 2] = (char)((uint)uVar11 >> 0x10);
    puVar1[uStack_380 + 3] = (char)((uint)uVar11 >> 0x18);
    uStack_380 = uVar7;
  }
  iStack_348 = in_stack_00000188;
  iStack_310 = in_stack_00000180;
  uStack_378 = in_stack_00000188 * 4 + 4;
  puVar1 = (undefined1 *)func_0x0044af40(&UNK_00c42ea0,0);
  if (uStack_378 < 4) {
    func_0x0044b020(&UNK_00c42ea0,puVar1,0,uStack_378,4);
    uStack_388 = extraout_RBX_02 + 4;
    puVar1 = extraout_RAX_02;
    uVar8 = extraout_RCX_02;
  }
  else {
    uStack_388 = 4;
    uVar8 = uStack_378;
  }
  *puVar1 = (char)iStack_348;
  *(undefined2 *)(puVar1 + 1) = 0;
  puVar1[3] = 0;
  iVar6 = iStack_348;
  iVar9 = iStack_310;
  for (iVar5 = 0; iVar5 < iVar6; iVar5 = iVar5 + 1) {
    uVar10 = *(undefined4 *)(iVar9 + iVar5 * 4);
    uVar7 = uStack_388 + 4;
    if (uVar8 < uVar7) {
      uStack_39c = uVar10;
      iStack_328 = iVar5;
      func_0x0044b020(&UNK_00c42ea0,puVar1,uStack_388);
      uVar7 = extraout_RBX_03 + 4;
      puVar1 = extraout_RAX_03;
      iVar5 = iStack_328;
      uVar8 = extraout_RCX_03;
      iVar6 = iStack_348;
      iVar9 = iStack_310;
      uVar10 = uStack_39c;
    }
    *(undefined4 *)(puVar1 + uStack_388) = uVar10;
    uStack_388 = uVar7;
  }
  func_0x0046576a();
  func_0x007ef5c0();
  uStack_2e0 = in_stack_00000008;
  iStack_328 = extraout_RBX_04;
  func_0x0046576a();
  func_0x007ef280(uStack_e8,uStack_e0,uStack_d8);
  iStack_398 = extraout_RBX_05;
  func_0x00465938();
  auVar12 = func_0x007efc20();
  iVar5 = auVar12._0_8_;
  if (auVar12._8_8_ == 0) {
    iStack_350 = 4;
  }
  else {
    iVar6 = 0;
    iStack_350 = 4;
    while( true ) {
      iVar6 = iVar6 + 1;
      iStack_350 = iStack_350 + *(int *)(iVar5 + 8);
      if (auVar12._8_8_ <= iVar6) break;
      iVar5 = iVar5 + 0x18;
    }
  }
  func_0x0046560b();
  auVar12 = func_0x007efc20();
  iVar5 = auVar12._0_8_;
  if (auVar12._8_8_ == 0) {
    iStack_358 = 4;
  }
  else {
    iVar6 = 0;
    iStack_358 = 4;
    while( true ) {
      iVar6 = iVar6 + 1;
      iStack_358 = iStack_358 + *(int *)(iVar5 + 8);
      if (auVar12._8_8_ <= iVar6) break;
      iVar5 = iVar5 + 0x18;
    }
  }
  func_0x00817ec0(in_stack_000000b8,in_stack_000000c0,in_stack_000000c8);
  iStack_390 = ((iStack_330 + iStack_320 + uStack_380 + uStack_388 + iStack_328 + iStack_398 +
                iStack_350) - iStack_358) + extraout_RBX_06 + -0x14;
  if (iStack_340 != iStack_390) {
    uStack_2f8 = func_0x0040ab00();
    puStack_300 = &UNK_00c42360;
    uStack_2e8 = func_0x0040ab00(iStack_390);
    puStack_2f0 = &UNK_00c42360;
    auVar12 = func_0x004c9b40(&UNK_00d0760b,0x29,&puStack_300,2,2);
    auVar4._0_24_ = ZEXT824(0);
    auVar4._24_8_ = auVar12._0_8_;
    auVar4._32_8_ = auVar12._8_8_;
    return auVar4;
  }
  func_0x0046576a();
  auVar12 = func_0x007fca20();
  if (auVar12._0_8_ == 0) {
    return ZEXT2440(CONCAT816(uStack_338,CONCAT88(iStack_340,uStack_308)));
  }
  auVar3._0_24_ = ZEXT824(0);
  auVar3._24_8_ = auVar12._0_8_;
  auVar3._32_8_ = auVar12._8_8_;
  return auVar3;
}

