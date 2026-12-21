
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_9b5e00(undefined8 *param_1,int param_2,int param_3,undefined4 param_4,int param_5,
                int param_6,undefined8 param_7)

{
  char cVar1;
  int extraout_RAX;
  int extraout_RAX_00;
  uint uVar2;
  undefined8 extraout_RAX_01;
  undefined8 extraout_RAX_02;
  undefined8 extraout_RAX_03;
  int *extraout_RAX_04;
  int *extraout_RAX_05;
  int *piVar3;
  undefined8 uVar4;
  int extraout_RAX_06;
  undefined8 extraout_RCX;
  undefined8 extraout_RCX_00;
  int *extraout_RCX_01;
  undefined8 extraout_RCX_02;
  undefined8 extraout_RCX_03;
  undefined8 extraout_RCX_04;
  int *extraout_RCX_05;
  int extraout_RCX_06;
  int iVar5;
  int extraout_RCX_07;
  int extraout_RCX_08;
  int *extraout_RCX_09;
  undefined8 extraout_RBX;
  int extraout_RBX_00;
  int extraout_RBX_01;
  undefined8 extraout_RBX_02;
  undefined8 extraout_RBX_03;
  undefined8 extraout_RBX_04;
  int *extraout_RBX_05;
  int *extraout_RBX_06;
  int *piVar6;
  int extraout_RBX_07;
  int extraout_RBX_08;
  int *extraout_RSI;
  int *extraout_RSI_00;
  int iVar7;
  int iVar8;
  int *extraout_RDI;
  int iVar9;
  undefined8 extraout_R8;
  undefined8 extraout_R8_00;
  undefined8 extraout_R8_01;
  undefined8 extraout_R8_02;
  undefined8 extraout_R8_03;
  undefined8 extraout_R8_04;
  undefined8 *extraout_R9;
  undefined8 *extraout_R9_00;
  undefined8 *puVar10;
  undefined8 *extraout_R9_01;
  int extraout_R10;
  undefined8 extraout_R10_00;
  undefined8 uVar11;
  undefined8 extraout_R10_01;
  int *extraout_R11;
  int *extraout_R11_00;
  int extraout_R11_01;
  int iVar12;
  int extraout_R11_02;
  int *piVar13;
  int *piVar14;
  int unaff_R14;
  int *in_R15;
  undefined1 auVar15 [16];
  undefined8 *puStack0000000000000008;
  int iStack0000000000000028;
  int iStack0000000000000030;
  undefined8 uStack_430;
  int iStack_428;
  undefined8 uStack_420;
  undefined8 uStack_418;
  undefined8 uStack_410;
  int *piStack_408;
  int iStack_400;
  int iStack_3f8;
  int *piStack_3f0;
  undefined8 uStack_3e8;
  undefined8 uStack_3e0;
  int iStack_3d8;
  int *piStack_3d0;
  int iStack_3c8;
  uint uStack_3c0;
  uint uStack_3b8;
  uint uStack_3b0;
  undefined8 uStack_3a8;
  undefined8 uStack_3a0;
  undefined8 *puStack_398;
  int iStack_390;
  int iStack_388;
  int *piStack_380;
  int iStack_378;
  int *piStack_370;
  undefined8 uStack_368;
  undefined8 uStack_360;
  undefined8 uStack_358;
  undefined8 uStack_350;
  undefined *puStack_348;
  undefined8 uStack_340;
  undefined *puStack_338;
  undefined8 uStack_330;
  undefined *puStack_328;
  undefined8 uStack_320;
  undefined *puStack_318;
  undefined8 uStack_310;
  undefined *puStack_308;
  undefined8 uStack_300;
  undefined *puStack_2f8;
  undefined8 uStack_2f0;
  undefined *puStack_2e8;
  undefined8 uStack_2e0;
  undefined *puStack_2d8;
  undefined8 uStack_2d0;
  undefined *puStack_2c8;
  undefined8 uStack_2c0;
  undefined *puStack_2b8;
  undefined8 uStack_2b0;
  int iStack_2a8;
  int aiStack_2a0 [10];
  int iStack_250;
  int aiStack_248 [10];
  int iStack_1f8;
  int aiStack_1f0 [10];
  int iStack_1a0;
  int iStack_198;
  undefined *puStack_148;
  undefined8 uStack_140;
  undefined *puStack_138;
  undefined8 uStack_130;
  undefined *puStack_128;
  undefined8 uStack_120;
  undefined *puStack_118;
  undefined8 uStack_110;
  undefined *puStack_108;
  undefined8 uStack_100;
  undefined *puStack_f8;
  undefined8 uStack_f0;
  undefined *puStack_e8;
  undefined8 uStack_e0;
  undefined *puStack_d8;
  undefined8 uStack_d0;
  undefined *puStack_c8;
  undefined8 uStack_c0;
  undefined *puStack_b8;
  undefined8 uStack_b0;
  undefined *puStack_a8;
  undefined8 uStack_a0;
  undefined *puStack_98;
  undefined8 uStack_90;
  undefined *puStack_88;
  undefined8 uStack_80;
  undefined *puStack_78;
  undefined8 uStack_70;
  undefined *puStack_68;
  undefined8 uStack_60;
  undefined *puStack_58;
  undefined *puStack_50;
  undefined *puStack_48;
  undefined *puStack_40;
  undefined *puStack_38;
  undefined *puStack_30;
  undefined *puStack_28;
  undefined8 uStack_20;
  undefined *puStack_18;
  undefined8 uStack_10;
  
  puStack0000000000000008 = param_1;
  iStack0000000000000028 = param_5;
  iStack0000000000000030 = param_6;
  while (piVar13 = &uStack_430, piVar13 <= *(int **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  uStack_430._4_4_ = param_4;
  if (param_3 == 0) {
    auVar15 = func_0x009b8180(iStack0000000000000028,iStack0000000000000030,param_7);
    uStack_3b0 = auVar15._8_8_;
    uStack_350 = auVar15._0_8_;
    uStack_320 = func_0x0040aa80(uStack_430._4_4_);
    puStack_328 = &UNK_00c423e0;
    uStack_310 = func_0x0040ab00(iStack0000000000000030);
    puStack_318 = &UNK_00c42360;
    uStack_300 = func_0x0040ab80(uStack_350,uStack_3b0);
    puStack_308 = &UNK_00c42c20;
    auVar15 = func_0x004cc9c0(&UNK_00d2ab05,0x50,&puStack_328,3,3);
    func_0x00530e00(*puStack0000000000000008,auVar15._0_8_,auVar15._8_8_);
    return;
  }
  if (iStack0000000000000030 < 7) {
    auVar15 = func_0x009b8180(iStack0000000000000028,iStack0000000000000030,param_7);
    uStack_3b0 = auVar15._8_8_;
    uStack_350 = auVar15._0_8_;
    uStack_320 = func_0x0040aa80(uStack_430._4_4_);
    puStack_328 = &UNK_00c423e0;
    uStack_310 = func_0x0040ab00(iStack0000000000000030);
    puStack_318 = &UNK_00c42360;
    uStack_300 = func_0x0040ab80(uStack_350,uStack_3b0);
    puStack_308 = &UNK_00c42c20;
    auVar15 = func_0x004cc9c0(&UNK_00d4a15b,0x7f,&puStack_328,3,3);
    func_0x00530e00(*puStack0000000000000008,auVar15._0_8_,auVar15._8_8_);
    return;
  }
  uStack_3b0 = (uint)*(byte *)(iStack0000000000000028 + 4);
  uStack_3c0 = (uint)*(byte *)(iStack0000000000000028 + 5);
  uStack_3b8 = (uint)*(byte *)(iStack0000000000000028 + 6);
  if (*(int *)(param_3 + 0xe8) <= (int)uStack_3b0) {
    uStack_3b8 = *(undefined8 *)(param_3 + 0xe8);
    uStack_320 = func_0x0040aa80(param_4);
    puStack_328 = &UNK_00c423e0;
    uStack_310 = func_0x0040ab00(uStack_3b0);
    puStack_318 = &UNK_00c42360;
    uStack_300 = func_0x0040ab00(uStack_3b8);
    puStack_308 = &UNK_00c42360;
    auVar15 = func_0x004cc9c0(&UNK_00d5b2e8,0xb9,&puStack_328,3,3);
    func_0x00530e00(*puStack0000000000000008,auVar15._0_8_,auVar15._8_8_);
    return;
  }
  puStack_398 = *(undefined8 **)(*(int *)(param_3 + 0xe0) + uStack_3b0 * 8);
  if (puStack_398 == (undefined8 *)0x0) {
    uStack_340 = func_0x0040aa80(param_4);
    puStack_348 = &UNK_00c423e0;
    uStack_330 = func_0x0040ab00(uStack_3b0);
    puStack_338 = &UNK_00c42360;
    auVar15 = func_0x004cc9c0(&UNK_00d38f6e,0x61,&puStack_348,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar15._0_8_,auVar15._8_8_);
    return;
  }
  iStack_388 = func_0x009870a0();
  if (iStack_388 == 0) {
    uStack_340 = func_0x0040aa80(uStack_430._4_4_);
    puStack_348 = &UNK_00c423e0;
    uStack_330 = func_0x0040ab00(uStack_3b0);
    puStack_338 = &UNK_00c42360;
    auVar15 = func_0x004cc9c0(&UNK_00d2796a,0x4d,&puStack_348,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar15._0_8_,auVar15._8_8_);
    return;
  }
  cVar1 = func_0x00a1d040(puStack0000000000000008,param_2,iStack_388,&UNK_00cd96f7,0xc);
  if (cVar1 != '\0') {
    return;
  }
  auVar15 = func_0x0044eaa0(0,&UNK_00cdc1c8,0xe,&UNK_00cd96f7,0xc);
  func_0x00a75080(puStack0000000000000008,param_2,iStack_388,auVar15._0_8_,auVar15._8_8_);
  cVar1 = func_0x009b8980(puStack0000000000000008,iStack_388,param_3);
  if (cVar1 == '\0') {
    uStack_420 = extraout_RCX;
    uStack_3a8 = extraout_RBX;
    func_0x0046562b();
    uStack_140 = func_0x0040aa80(uStack_430._4_4_);
    puStack_148 = &UNK_00c423e0;
    uStack_130 = func_0x0040ab00(uStack_3b0);
    puStack_138 = &UNK_00c42360;
    uStack_120 = func_0x0040ab80(*(undefined8 *)(iStack_388 + 0x50),
                                 *(undefined8 *)(iStack_388 + 0x58));
    puStack_128 = &UNK_00c42c20;
    uStack_110 = func_0x0040ab80(uStack_3a8,uStack_420);
    puStack_118 = &UNK_00c42c20;
    uStack_100 = func_0x0040aa80(*(undefined4 *)(param_3 + 0x108));
    puStack_108 = &UNK_00c423e0;
    uStack_f0 = func_0x0040ab00(*(undefined8 *)(param_3 + 0x110));
    puStack_f8 = &UNK_00c42e60;
    auVar15 = func_0x004cc9c0(&UNK_00d41e06,0x6f,&puStack_148,6,6);
    func_0x00530e00(*puStack0000000000000008,auVar15._0_8_,auVar15._8_8_);
    return;
  }
  func_0x00a218c0(*(undefined8 *)(iStack_388 + 0x2e0),*(undefined8 *)(iStack_388 + 0x2e8),
                  *(undefined8 *)(iStack_388 + 0x2f0),*puStack_398,puStack_398[1]);
  iVar9 = iStack_388;
  if (extraout_RSI == (int *)0x0) {
    auVar15 = func_0x007e6680(*puStack_398);
    uStack_3b8 = auVar15._8_8_;
    uStack_350 = auVar15._0_8_;
    func_0x00465630();
    uStack_2f0 = func_0x0040ab80(puStack_398[6],puStack_398[7]);
    puStack_2f8 = &UNK_00c42c20;
    uStack_2e0 = func_0x0040ab80(*(undefined8 *)(iStack_388 + 0x50),
                                 *(undefined8 *)(iStack_388 + 0x58));
    puStack_2e8 = &UNK_00c42c20;
    uStack_2d0 = func_0x0040ab00(*puStack_398);
    puStack_2d8 = &UNK_00c42360;
    uStack_2c0 = func_0x0040ab80(uStack_350,uStack_3b8);
    puStack_2c8 = &UNK_00c42c20;
    uStack_2b0 = func_0x0040ab00(uStack_3b0);
    puStack_2b8 = &UNK_00c42360;
    auVar15 = func_0x004cc9c0(&UNK_00d2c9d1,0x52,&puStack_2f8,5,5);
    func_0x00530e00(*puStack0000000000000008,auVar15._0_8_,auVar15._8_8_);
    return;
  }
  *(int *)(iStack_388 + 0x2e8) = extraout_RBX_00;
  *(undefined8 *)(iStack_388 + 0x2f0) = extraout_RCX_00;
  if (_runtime_writeBarrier == 0) {
    *(int *)(iStack_388 + 0x2e0) = extraout_RAX;
    iVar8 = extraout_RAX;
    iVar5 = extraout_RBX_00;
    piStack_3f0 = extraout_RSI;
    piVar3 = extraout_RDI;
    uVar4 = extraout_R8;
  }
  else {
    func_0x00464ea0(extraout_RAX,extraout_RBX_00,extraout_RDI,iStack_388 + 0x2e0);
    iVar8 = extraout_RAX_00;
    iVar5 = extraout_RBX_01;
    piStack_3f0 = extraout_RSI_00;
    piVar3 = extraout_RCX_01;
    uVar4 = extraout_R8_00;
  }
  puVar10 = puStack_398;
  if (0 < (int)puStack_398[2]) {
    piVar14 = piVar3;
    while( true ) {
      iStack_1f8 = *piVar14;
      piVar13 = piVar14 + 1;
      func_0x0046599a(iVar8,iVar5,piVar3,aiStack_1f0,piVar13);
      for (iVar8 = 0; iVar8 < extraout_RBX_08; iVar8 = iVar8 + 1) {
        piVar13 = (int *)(iVar8 * 0x58);
        if ((iStack_1f8 == *(int *)((int)piVar13 + extraout_RAX_06)) &&
           (aiStack_1f0[0] == *(int *)((int)piVar13 + extraout_RAX_06 + 8))) {
          *(undefined8 *)(extraout_RAX_06 + 0x20 + (int)piVar13) = extraout_R10_01;
        }
      }
      piVar3 = extraout_RCX_09;
      if ((int)piStack_3f0 <= extraout_R11_02 + 1) break;
      piVar14 = piVar14 + 0xb;
      iVar8 = extraout_RAX_06;
      iVar5 = extraout_RBX_08;
    }
    uVar4 = extraout_R8_04;
    puVar10 = extraout_R9_01;
    in_R15 = piStack_3f0;
  }
  iVar8 = puVar10[4];
  uStack_3e8 = uVar4;
  piStack_380 = piVar3;
  if (iVar8 != 0) {
    iStack_390 = *(int *)(iVar9 + 0x2e0);
    piVar13 = *(int **)(iVar9 + 0x2e8);
    iVar5 = 0;
    in_R15 = piVar3;
    piStack_408 = piVar13;
    iStack_3f8 = iVar8;
    uStack_358 = puVar10[3];
    while( true ) {
      iStack_250 = *in_R15;
      iStack_3c8 = iVar5;
      piStack_370 = in_R15;
      func_0x0046599a(piVar3,iVar5,iVar8,aiStack_248,in_R15 + 1,uVar4);
      piVar3 = extraout_RAX_05;
      iVar8 = extraout_RCX_07;
      iVar5 = extraout_RBX_07;
      uVar4 = extraout_R8_03;
      puVar10 = extraout_R9_00;
      uVar11 = extraout_R10_00;
      iVar12 = extraout_R11_01;
      for (iVar7 = 0; iVar7 < (int)piVar13; iVar7 = iVar7 + 1) {
        piVar14 = (int *)(iVar7 * 0x58);
        if (iStack_250 == *(int *)((int)piVar14 + iVar12)) {
          if (aiStack_248[0] == *(int *)((int)piVar14 + iVar12 + 8)) {
            iStack_400 = iVar7;
            piStack_3d0 = piVar14;
            uVar4 = func_0x0044ade0(&UNK_00c79500,iVar8,iVar8,uVar11);
            *(int *)(iStack_390 + 0x30 + (int)piStack_3d0) = iStack_3f8;
            *(int *)(iStack_390 + 0x38 + (int)piStack_3d0) = iStack_3f8;
            if (_runtime_writeBarrier == 0) {
              *(undefined8 *)(iStack_390 + 0x28 + (int)piStack_3d0) = uVar4;
              iVar8 = iStack_3f8;
            }
            else {
              func_0x00464ea0();
              iVar8 = extraout_RCX_08;
            }
            piVar3 = piStack_380;
            iVar9 = iStack_388;
            iVar5 = iStack_3c8;
            iVar7 = iStack_400;
            uVar4 = uStack_3e8;
            puVar10 = puStack_398;
            uVar11 = uStack_358;
            iVar12 = iStack_390;
            piVar13 = piStack_408;
            in_R15 = piStack_370;
          }
        }
      }
      iVar5 = iVar5 + 1;
      if ((int)piStack_3f0 <= iVar5) break;
      in_R15 = in_R15 + 0xb;
    }
  }
  piVar14 = *(int **)(iVar9 + 0x2e0);
  if (*(int *)(iVar9 + 0x2e8) == 0) goto LAB_009b67b4;
  piVar13 = (int *)0x0;
  piVar6 = piStack_3f0;
  iStack_3c8 = *(int *)(iVar9 + 0x2e8);
  do {
    iStack_2a8 = *piVar14;
    piStack_3d0 = piVar13;
    piStack_370 = piVar14;
    func_0x0046599a(piVar13,piVar6,piVar3,aiStack_2a0,piVar14 + 1,uVar4);
    iVar8 = 0;
    piVar13 = extraout_RCX_05;
    in_R15 = extraout_RCX_05;
    while( true ) {
      iStack_1a0 = *piVar13;
      func_0x0046599a();
      piVar13 = extraout_RAX_04;
      iVar5 = extraout_RCX_06;
      piVar6 = extraout_RBX_06;
      uVar4 = extraout_R8_02;
      puVar10 = extraout_R9;
      iVar7 = extraout_R10;
      piVar14 = extraout_R11_00;
      if (iStack_1a0 == iStack_2a8) {
        piVar13 = extraout_RAX_04;
        iVar5 = extraout_RCX_06;
        piVar6 = extraout_RBX_06;
        uVar4 = extraout_R8_02;
        puVar10 = extraout_R9;
        iVar7 = extraout_R10;
        piVar14 = extraout_R11_00;
        if (iStack_198 == aiStack_2a0[0]) {
          iStack_3d8 = iVar8;
          iStack_378 = extraout_RCX_06;
          func_0x0046599a();
          func_0x00a22860(puStack0000000000000008,param_2,iVar9,&UNK_00cd9643,0xc);
          piVar13 = piStack_3d0;
          iVar5 = iStack_378;
          iVar9 = iStack_388;
          piVar6 = piStack_3f0;
          uVar4 = uStack_3e8;
          puVar10 = puStack_398;
          iVar7 = iStack_3c8;
          piVar14 = piStack_370;
          iVar8 = iStack_3d8;
          in_R15 = piStack_380;
        }
      }
      iVar8 = iVar8 + 1;
      if ((int)piVar6 <= iVar8) break;
      piVar13 = (int *)(iVar5 + 0x58);
    }
    piVar13 = (int *)((int)piVar13 + 1);
    piVar3 = in_R15;
    if (iVar7 <= (int)piVar13) {
LAB_009b67b4:
      auVar15 = func_0x007e6680(*puVar10);
      func_0x009acd80(puStack0000000000000008,param_2,iStack_388,auVar15._0_8_,auVar15._8_8_);
      iVar9 = *(int *)(param_3 + 0xe0);
      uVar2 = *(uint *)(param_3 + 0xe8);
      if (uStack_3b0 < uVar2) {
        if (_runtime_writeBarrier == 0) {
          *(undefined8 *)(iVar9 + uStack_3b0 * 8) = 0;
          uVar2 = uStack_3b0;
        }
        else {
          uVar2 = func_0x00464fc0();
        }
        func_0x0080f3a0(uStack_430._4_4_,uVar2,0,0);
        func_0x00978500(puStack0000000000000008,extraout_RAX_01,extraout_RBX_02,extraout_RCX_02,
                        param_2);
        uStack_418 = extraout_RBX_03;
        uStack_410 = extraout_RCX_03;
        uStack_3a0 = extraout_RAX_02;
        auVar15 = func_0x007e6680(*puStack_398);
        iStack_3c8 = auVar15._8_8_;
        uStack_350 = auVar15._0_8_;
        auVar15 = func_0x009da7c0(puStack_398[3],puStack_398[4],puStack_398[5]);
        piStack_3d0 = auVar15._8_8_;
        uStack_360 = auVar15._0_8_;
        func_0x009b7f60(piStack_380,piStack_3f0,uStack_3e8);
        iStack_428 = 0;
        for (iVar9 = 0; iVar9 < *(int *)(param_3 + 0xe8); iVar9 = iVar9 + 1) {
          if (*(int *)(*(int *)(param_3 + 0xe0) + iVar9 * 8) != 0) {
            iStack_428 = iStack_428 + 1;
          }
        }
        uStack_3e0 = extraout_RBX_04;
        iStack_3d8 = extraout_RCX_04;
        uStack_368 = extraout_RAX_03;
        func_0x004655fd();
        uStack_e0 = func_0x0040ab80(puStack_398[6],puStack_398[7]);
        puStack_e8 = &UNK_00c42c20;
        uStack_d0 = func_0x0040ab80(*(undefined8 *)(iStack_388 + 0x50),
                                    *(undefined8 *)(iStack_388 + 0x58));
        puStack_d8 = &UNK_00c42c20;
        uStack_c0 = func_0x0040aa80(uStack_430._4_4_);
        puStack_c8 = &UNK_00c423e0;
        uStack_b0 = func_0x0040ab00(uStack_3b0);
        puStack_b8 = &UNK_00c42360;
        uStack_a0 = func_0x0040ab00(*puStack_398);
        puStack_a8 = &UNK_00c42360;
        uStack_90 = func_0x0040ab80(uStack_350,iStack_3c8);
        puStack_98 = &UNK_00c42c20;
        uStack_80 = func_0x0040ab00(puStack_398[2]);
        puStack_88 = &UNK_00c42360;
        uStack_70 = func_0x0040ab80(uStack_360,piStack_3d0);
        puStack_78 = &UNK_00c42c20;
        uStack_60 = func_0x0040ac20(uStack_368,uStack_3e0,iStack_3d8);
        puStack_68 = &UNK_00c3e500;
        puStack_58 = &UNK_00c42ea0;
        puStack_50 = &runtime_staticuint64s + uStack_3c0 * 8;
        puStack_48 = &UNK_00c42ea0;
        puStack_40 = &runtime_staticuint64s + uStack_3b8 * 8;
        puStack_38 = &UNK_00c42ea0;
        puStack_30 = &runtime_staticuint64s + (uint)tx2_internal_config_LootRemoveItemMsgID * 8;
        uStack_20 = func_0x0040ab00(uStack_3b0);
        puStack_28 = &UNK_00c42360;
        uStack_10 = func_0x0040ab00(iStack_428);
        puStack_18 = &UNK_00c42360;
        auVar15 = func_0x004cc9c0(&UNK_00d5718a,0xa9,&puStack_e8,0xe,0xe);
        func_0x0096a500(puStack0000000000000008,uStack_3a0,uStack_418,uStack_410,
                        *(undefined8 *)(param_2 + 0x28),auVar15._0_8_,auVar15._8_8_,0);
        iVar9 = 0;
        for (iVar8 = 0; iVar8 < *(int *)(param_3 + 0xe8); iVar8 = iVar8 + 1) {
          if (*(int *)(*(int *)(param_3 + 0xe0) + iVar8 * 8) != 0) {
            iVar9 = iVar9 + 1;
          }
        }
        if (iVar9 == 0) {
          func_0x009b4e20(puStack0000000000000008,param_2,uStack_430._4_4_,1,&UNK_00cf5145,0x1b);
        }
        if (0 < *(int *)(param_2 + 0xd0)) {
          auVar15 = func_0x007880c0(puStack0000000000000008[1],*(int *)(param_2 + 0xd0),
                                    *(undefined8 *)(iStack_388 + 0x2e0),
                                    *(undefined8 *)(iStack_388 + 0x2e8),
                                    *(undefined8 *)(iStack_388 + 0x2f0));
          if (auVar15._0_8_ != 0) {
            func_0x00530f60(*puStack0000000000000008,&UNK_00cebf1c,0x16,auVar15._0_8_,auVar15._8_8_)
            ;
          }
        }
        return;
      }
      func_0x00465340(uStack_3b0,uVar2,uVar2);
      piVar6 = extraout_RBX_05;
      uVar4 = extraout_R8_01;
      piVar14 = extraout_R11;
      piVar3 = in_R15;
    }
    piVar14 = piVar14 + 0xb;
  } while( true );
}

